#include "ld2410s.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include "esphome/core/application.h"
#include "esphome/core/hal.h"
#include "esphome/core/helpers.h"
#include "esphome/core/log.h"

namespace esphome::ld2410s {

ESPHOME_LOG_TAG(TAG, "ld2410s");

using ld24xx::CMD_FRAME_FOOTER;
using ld24xx::CMD_FRAME_HEADER;
static constexpr uint8_t SHORT_DATA_FRAME_FOOTER = 0x62;
using ld24xx::HEADER_FOOTER_SIZE;
// After the header and the two byte length
static constexpr uint8_t LONG_PAYLOAD_POS = ld24xx::PayloadLength::PAYLOAD_AT;

static constexpr uint16_t CMD_CONFIRMATION = 0x0100;  // set in the command word of an acknowledgement
static constexpr uint16_t CONFIG_MODE_START_CMD = 0x00FF;
static constexpr uint16_t CONFIG_MODE_START_VALUE = 0x0001;
static constexpr uint16_t CONFIG_MODE_END_CMD = 0x00FE;
static constexpr uint16_t VERSION_READ_CMD = 0x0000;
#ifdef USE_LD2410S_CALIBRATION
static constexpr uint16_t CALIBRATION_CMD = 0x0009;
#endif
static constexpr uint16_t PARAMETERS_WRITE_CMD = 0x0070;
static constexpr uint16_t PARAMETERS_READ_CMD = 0x0071;
#ifdef USE_LD2410S_THRESHOLDS
static constexpr uint16_t THRESHOLD_TRIGGER_WRITE_CMD = 0x0072;
static constexpr uint16_t THRESHOLD_TRIGGER_READ_CMD = 0x0073;
static constexpr uint16_t THRESHOLD_HOLD_WRITE_CMD = 0x0076;
static constexpr uint16_t THRESHOLD_HOLD_READ_CMD = 0x0077;
#ifdef USE_LD2410S_FACTORY_RESET
// Undocumented: thresholds of the module's "check" state (after a trigger) and "countdown" state (after the hold
// time), same format as 0x0072
static constexpr uint16_t THRESHOLD_CHECK_WRITE_CMD = 0x0074;
static constexpr uint16_t THRESHOLD_COUNTDOWN_WRITE_CMD = 0x0078;
#endif
#endif
static constexpr uint16_t OUTPUT_MODE_SWITCH_CMD = 0x007A;
// The output mode value is six bytes: all zero selects minimal frames, a 1 in the third byte standard frames
static constexpr uint8_t OUTPUT_MODE_SIZE = 6;
#ifdef USE_LD2410S_STANDARD_OUTPUT
static constexpr uint8_t OUTPUT_MODE_STANDARD_POS = 2;
#endif
// The parameter write carries a 16-bit key and a 32-bit value per parameter, the read only the keys
static constexpr uint8_t PARAMETER_KEY_SIZE = 2;
static constexpr uint8_t PARAMETER_VALUE_SIZE = 4;
static constexpr uint8_t PARAMETERS_WRITE_SIZE = PARAMETER_COUNT * (PARAMETER_KEY_SIZE + PARAMETER_VALUE_SIZE);
#ifdef USE_LD2410S_THRESHOLDS
// A threshold write uses the gate number as the key, so it is 16 key and value pairs
static constexpr uint8_t THRESHOLDS_WRITE_SIZE = GATE_COUNT * (PARAMETER_KEY_SIZE + PARAMETER_VALUE_SIZE);
static constexpr uint8_t CMD_FRAME_MAX_SIZE =
    LONG_PAYLOAD_POS + 2 + std::max(PARAMETERS_WRITE_SIZE, THRESHOLDS_WRITE_SIZE) + sizeof(CMD_FRAME_FOOTER);
#else
static constexpr uint8_t CMD_FRAME_MAX_SIZE = LONG_PAYLOAD_POS + 2 + PARAMETERS_WRITE_SIZE + sizeof(CMD_FRAME_FOOTER);
#endif
// Keys of the parameters, in Parameter order
#ifdef USE_LD2410S_PARAMETERS
static constexpr uint16_t PARAMETER_KEYS[] PROGMEM = {0x0005, 0x000A, 0x0006, 0x0002, 0x000C, 0x000B};
static_assert(sizeof(PARAMETER_KEYS) / sizeof(PARAMETER_KEYS[0]) == PARAMETER_COUNT, "one key per parameter");
#ifdef USE_NUMBER
// Module units to number units: 0.7 m gates, seconds, tenths of a hertz (number.py uses the same)
static constexpr float PARAMETER_SCALES[] PROGMEM = {0.7f, 0.7f, 1.0f, 0.1f, 0.1f, 1.0f};
static_assert(sizeof(PARAMETER_SCALES) / sizeof(PARAMETER_SCALES[0]) == PARAMETER_COUNT, "one scale per parameter");
#endif
#endif
#ifdef USE_LD2410S_FACTORY_RESET
// The values a module with firmware 1.1.1 came back with by itself, matching the vendor's user manual V1.04:
// gates 12 to 0 (8.4 m), 40 s, 4.0 Hz and 0.5 Hz reporting, normal response speed
static constexpr uint8_t DEFAULT_PARAMETERS[] PROGMEM = {12, 0, 40, 40, 5, 5};
static_assert(sizeof(DEFAULT_PARAMETERS) == PARAMETER_COUNT, "one default per parameter");
// Gate thresholds in dB from the firmware 1.1.1 binary (default table at 0x200000F0), which the module uses
// while its configuration flash is empty. Trigger and hold also match the user manual V1.04.
static constexpr uint8_t DEFAULT_THRESHOLDS[THRESHOLD_COUNT][GATE_COUNT] PROGMEM = {
    {48, 42, 36, 34, 32, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31},  // trigger, 0x0072
    {45, 42, 36, 33, 32, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28},  // hold, 0x0076
};
// The two undocumented sets from the same table; the component writes them only on a factory reset
static constexpr uint8_t DEFAULT_CHECK_THRESHOLDS[GATE_COUNT] PROGMEM = {43, 40, 35, 35, 33, 33, 30, 30,
                                                                         30, 30, 30, 30, 30, 30, 30, 30};  // 0x0074
static constexpr uint8_t DEFAULT_COUNTDOWN_THRESHOLDS[GATE_COUNT] PROGMEM = {42, 38, 29, 28, 28, 25, 25, 25,
                                                                             25, 25, 25, 25, 25, 25, 25, 25};  // 0x0078
// All four threshold sets and the parameters in one configuration-mode session
static constexpr uint16_t FACTORY_RESET_SEQUENCE[] PROGMEM = {
    CONFIG_MODE_START_CMD,    PARAMETERS_WRITE_CMD,          THRESHOLD_TRIGGER_WRITE_CMD, THRESHOLD_CHECK_WRITE_CMD,
    THRESHOLD_HOLD_WRITE_CMD, THRESHOLD_COUNTDOWN_WRITE_CMD, CONFIG_MODE_END_CMD};
#endif
// The version answer: 4 bytes device type, then major, minor and patch as 16-bit words
static constexpr uint8_t VERSION_TYPE_SIZE = 4;
static constexpr uint8_t VERSION_SIZE = VERSION_TYPE_SIZE + 3 * 2;
// Oldest firmware protocol V1.00 describes; older firmware has other gate threshold commands
static constexpr uint16_t MIN_FIRMWARE[] PROGMEM = {1, 1, 1};

// Everything the module needs at start: configuration mode on, read the version, read the parameters and
// thresholds when something uses them, pick the output mode, configuration mode off
static constexpr uint16_t INIT_SEQUENCE[] PROGMEM = {
    CONFIG_MODE_START_CMD,      VERSION_READ_CMD,
#ifdef USE_LD2410S_PARAMETERS
    PARAMETERS_READ_CMD,
#endif
#ifdef USE_LD2410S_THRESHOLDS
    THRESHOLD_TRIGGER_READ_CMD, THRESHOLD_HOLD_READ_CMD,
#endif
    OUTPUT_MODE_SWITCH_CMD,     CONFIG_MODE_END_CMD,
};
static constexpr uint8_t INIT_SEQUENCE_LENGTH = sizeof(INIT_SEQUENCE) / sizeof(INIT_SEQUENCE[0]);
#ifdef USE_LD2410S_PARAMETERS
static constexpr uint16_t WRITE_SEQUENCE[] PROGMEM = {CONFIG_MODE_START_CMD, PARAMETERS_WRITE_CMD, CONFIG_MODE_END_CMD};
#endif
#ifdef USE_LD2410S_THRESHOLDS
static constexpr uint16_t THRESHOLDS_WRITE_SEQUENCE[] PROGMEM = {CONFIG_MODE_START_CMD, THRESHOLD_TRIGGER_WRITE_CMD,
                                                                 THRESHOLD_HOLD_WRITE_CMD, CONFIG_MODE_END_CMD};
#endif
#ifdef USE_LD2410S_STANDARD_OUTPUT
static constexpr uint16_t OUTPUT_MODE_SEQUENCE[] PROGMEM = {CONFIG_MODE_START_CMD, OUTPUT_MODE_SWITCH_CMD,
                                                            CONFIG_MODE_END_CMD};
#endif
#ifdef USE_LD2410S_CALIBRATION
// The module answers the calibration command at once, leaves configuration mode, and then sends only
// progress frames until the scan is over
static constexpr uint16_t CALIBRATION_SEQUENCE[] PROGMEM = {CONFIG_MODE_START_CMD, CALIBRATION_CMD,
                                                            CONFIG_MODE_END_CMD};
static constexpr uint8_t CALIBRATION_DONE = 100;  // progress is in percent
// Progress frames come about every 260 ms; this long without one means the scan ended unseen
static constexpr uint32_t CALIBRATION_SILENCE_MS = 10000;
// A configuration-mode command sent right after the 100 % frame went unanswered and left the module silent
// until a power cycle, so the next command waits this long after that frame
static constexpr uint32_t CALIBRATION_SETTLE_MS = 5000;
#endif
#if defined(USE_LD2410S_CALIBRATION) && defined(USE_LD2410S_THRESHOLDS)
// The scan changes the gate thresholds, so they are read again once it is over
static constexpr uint16_t THRESHOLDS_READ_SEQUENCE[] PROGMEM = {CONFIG_MODE_START_CMD, THRESHOLD_TRIGGER_READ_CMD,
                                                                THRESHOLD_HOLD_READ_CMD, CONFIG_MODE_END_CMD};
#endif
static constexpr uint8_t STEP_MAX_TIMEOUTS = 2;
static constexpr uint32_t ACK_TIMEOUT_MS = 300;
static constexpr uint32_t COMMAND_GAP_MS = 300;     // pause after an acknowledgement before the next command
static constexpr uint32_t REINIT_PAUSE_MS = 15000;  // pause before starting over after the module stopped answering
static constexpr uint32_t LINK_TIMEOUT_MS = 5000;   // the module streams frames continuously; silence means it is gone

static constexpr uint8_t DATA_TYPE_STANDARD = 0x01;
#ifdef USE_LD2410S_CALIBRATION
static constexpr uint8_t DATA_TYPE_CALIBRATION = 0x03;
#endif
#if defined(USE_SENSOR) && defined(USE_LD2410S_STANDARD_OUTPUT)
// Standard frame payload: type, state, distance (2), 2 reserved bytes, then 16 energy values of 32 bits
static constexpr uint8_t ENERGY_POS = 6;
static constexpr uint8_t STANDARD_PAYLOAD_SIZE = ENERGY_POS + GATE_COUNT * 4;
// The energy sensors show the highest value of each window, so short peaks show without a state per frame
static constexpr uint32_t ENERGY_WINDOW_MS = 1000;
#endif

template<size_t N> static constexpr uint8_t sequence_length(const uint16_t (& /*sequence*/)[N]) { return N; }

void LD2410SComponent::dump_config() {
  ESP_LOGCONFIG(TAG, "LD2410S:");
#ifdef USE_BINARY_SENSOR
  LOG_BINARY_SENSOR("  ", "Has Target", this->target_binary_sensor_);
#endif
#ifdef USE_SENSOR
  LOG_SENSOR_WITH_DEDUP("  ", "Distance", this->distance_sensor_);
#endif
#ifdef USE_LD2410S_VERSION
  LOG_TEXT_SENSOR("  ", "Version", this->version_text_sensor_);
#endif
#if defined(USE_NUMBER) && defined(USE_LD2410S_PARAMETERS)
  for (auto *number : this->numbers_) {
    LOG_NUMBER("  ", "Setting", number);
  }
#endif
#if defined(USE_SELECT) && defined(USE_LD2410S_PARAMETERS)
  LOG_SELECT("  ", "Response Speed", this->response_speed_select_);
#endif
#if defined(USE_NUMBER) && defined(USE_LD2410S_THRESHOLD_NUMBERS)
  for (auto &table : this->threshold_numbers_) {
    for (auto *number : table) {
      LOG_NUMBER("  ", "Threshold", number);
    }
  }
#endif
#ifdef USE_LD2410S_CALIBRATION
  ESP_LOGCONFIG(TAG, "  Calibration: trigger factor %u, hold factor %u, scan time %u s", this->calibration_[0],
                this->calibration_[1], this->calibration_[2]);
#ifdef USE_SENSOR
  LOG_SENSOR_WITH_DEDUP("  ", "Calibration Progress", this->calibration_progress_sensor_);
#endif
#ifdef USE_BINARY_SENSOR
  LOG_BINARY_SENSOR("  ", "Calibration Running", this->calibration_running_binary_sensor_);
#endif
#endif
#if defined(USE_SENSOR) && defined(USE_LD2410S_STANDARD_OUTPUT)
  for (auto *sensor : this->energy_sensors_) {
    LOG_SENSOR("  ", "Energy", sensor);
  }
#endif
#if defined(USE_SWITCH) && defined(USE_LD2410S_STANDARD_OUTPUT)
  LOG_SWITCH("  ", "Standard Output", this->standard_output_switch_);
#endif
#if defined(USE_SENSOR) && defined(USE_LD2410S_ENERGY_LIMITS)
  for (uint8_t gate = 0; gate < GATE_COUNT; gate++) {
    LOG_SENSOR("  ", "Energy Min", this->energy_min_sensors_[gate]);
    LOG_SENSOR("  ", "Energy Max", this->energy_max_sensors_[gate]);
  }
#endif
}

void LD2410SComponent::loop() {
  const uint32_t now = App.get_loop_component_start_time();
  auto handler = [this](const uint8_t *frame, size_t len) { return this->handle_frame_(frame, len); };
  if (!this->read_frames<16>(this->reader_, handler, now, this->last_rx_)) {
    ESP_LOGV(TAG, "UART read failed");
  }
#ifdef USE_LD2410S_CALIBRATION
  if (this->calibrating_) {
    // After the 100 % frame the module still needs a moment; without it, progress just stopped
    const bool done = this->calibration_progress_ >= CALIBRATION_DONE;
    if (now - this->last_progress_at_ > (done ? CALIBRATION_SETTLE_MS : CALIBRATION_SILENCE_MS)) {
      if (!done)
        ESP_LOGW(TAG, "Calibration progress stopped at %u%%", this->calibration_progress_);
      this->finish_calibration_();
    }
  }
  // Commands sent during the scan could disturb it, so other work waits until it is over and settled
  const bool idle = !this->calibrating_;
#else
  const bool idle = true;
#endif
  if (this->sequence_ == nullptr) {
    if (!this->init_done_) {
#if defined(USE_SWITCH) && defined(USE_LD2410S_STANDARD_OUTPUT)
      // The switch has no setup() of its own; its restored state picks the mode the init sequence sends
      if (this->standard_output_switch_ != nullptr)
        this->standard_output_switch_->restore(false);
#endif
      this->start_sequence_(INIT_SEQUENCE, INIT_SEQUENCE_LENGTH, now);
    } else if (idle && this->pending_ != 0) {
      const uint8_t work = __builtin_ctz(this->pending_);
      this->pending_ &= ~(1U << work);
      // Keep the pause after the last acknowledgement; a start time further ahead than that is long past,
      // and after 2^31 ms the run_sequence_() check would read it as the future
      const bool in_gap = this->next_send_at_ - now <= COMMAND_GAP_MS;
      this->start_work_(static_cast<Work>(work), in_gap ? this->next_send_at_ : now);
    }
  }
  this->run_sequence_(now);
  // During the scan only progress frames arrive; its own timeout covers them stopping
  if (this->init_done_ && idle && now - this->last_frame_at_ > LINK_TIMEOUT_MS) {
    // The count tells real silence apart from frames that never parse (wrong baud rate or firmware)
    ESP_LOGW(TAG, "No data for %" PRIu32 " s (%u frames dropped), starting over", LINK_TIMEOUT_MS / 1000,
             this->dropped_frames_);
    this->dropped_frames_ = 0;
    this->restart_init_(now);
  }
}

#ifdef USE_LD2410S_PARAMETERS
bool LD2410SComponent::set_parameter(Parameter parameter, uint8_t value) {
  // All six are written together, so the other five must be the module's own values
  if (!this->init_done_) {
    ESP_LOGW(TAG, "Parameters not read yet, change ignored");
    return false;
  }
  if (!this->parameters_known_) {
    ESP_LOGW(TAG, "The module reported a parameter out of range, changes are disabled");
    return false;
  }
  this->parameters_[static_cast<uint8_t>(parameter)] = value;
  this->request_(Work::WORK_PARAMETERS);  // written by loop() once no sequence is running
  return true;
}

#ifdef USE_NUMBER
void LD2410SComponent::control_number(number::Number *number, float value) {
  for (uint8_t i = 0; i < PARAMETER_COUNT; i++) {
    if (this->numbers_[i] != number)
      continue;
    // Show the step the module got, not a value between two steps
    const uint8_t raw = lroundf(value / PARAMETER_SCALES[i]);  // the schema keeps every parameter within a byte
    if (this->set_parameter(static_cast<Parameter>(i), raw))
      number->publish_state(raw * PARAMETER_SCALES[i]);
    return;
  }
}
#endif

#ifdef USE_SELECT
void LD2410SComponent::control_response_speed(select::Select *select, size_t index) {
  if (this->set_parameter(Parameter::PARAMETER_RESPONSE_SPEED, progmem_read_byte(&RESPONSE_SPEEDS[index])))
    select->publish_state(index);
}
#endif
#endif

#if defined(USE_NUMBER) && defined(USE_LD2410S_THRESHOLD_NUMBERS)
void LD2410SComponent::control_threshold(number::Number *number, float value) {
  for (uint8_t table = 0; table < THRESHOLD_COUNT; table++) {
    for (uint8_t gate = 0; gate < GATE_COUNT; gate++) {
      if (this->threshold_numbers_[table][gate] != number)
        continue;
      // All 16 gates of a table are written together, so the others must be the module's own values
      if (!this->init_done_ || (this->thresholds_known_ & (1U << table)) == 0) {
        ESP_LOGW(TAG, "Thresholds not read yet, change ignored");
        return;
      }
#ifdef USE_LD2410S_CALIBRATION
      // The scan writes new thresholds; an edit now would be written over them with the old ones
      if (this->calibrating_) {
        ESP_LOGW(TAG, "Threshold change ignored while the calibration runs");
        this->publish_thresholds_(table);
        return;
      }
#endif
      this->thresholds_[table][gate] = lroundf(value);  // the schema keeps it within a byte
      this->request_(Work::WORK_THRESHOLDS);
      number->publish_state(this->thresholds_[table][gate]);
      return;
    }
  }
}
#endif

#ifdef USE_LD2410S_FACTORY_RESET
void LD2410SComponent::factory_reset() {
  if (!this->init_done_ || !this->firmware_supported_()) {
    ESP_LOGW(TAG, "Factory reset needs the module set up with firmware 1.1.1 or newer");
    return;
  }
#ifdef USE_LD2410S_CALIBRATION
  if (this->calibrating_) {
    ESP_LOGW(TAG, "Factory reset ignored while the calibration runs");
    return;
  }
#endif
  ESP_LOGI(TAG, "Writing the default parameters and thresholds");
  progmem_memcpy(this->parameters_, DEFAULT_PARAMETERS, sizeof(this->parameters_));
  progmem_memcpy(this->thresholds_, DEFAULT_THRESHOLDS, sizeof(this->thresholds_));
  this->parameters_known_ = true;
  this->thresholds_known_ = (1U << THRESHOLD_COUNT) - 1;
  this->request_(Work::WORK_FACTORY_RESET);
  this->publish_parameters_();
  for (uint8_t table = 0; table < THRESHOLD_COUNT; table++) {
    this->publish_thresholds_(table);
  }
}
#endif

#ifdef USE_LD2410S_CALIBRATION
void LD2410SComponent::start_calibration() {
  if (!this->init_done_ || !this->firmware_supported_()) {
    ESP_LOGW(TAG, "Calibration needs the module set up with firmware 1.1.1 or newer");
    return;
  }
  if (this->calibrating_ || this->sequence_ == CALIBRATION_SEQUENCE ||
      (this->pending_ & (1U << static_cast<uint8_t>(Work::WORK_CALIBRATION))) != 0) {
    ESP_LOGW(TAG, "Calibration already running");
    return;
  }
  ESP_LOGI(TAG, "Starting calibration, keep the area empty for %u s", this->calibration_[2]);
  this->request_(Work::WORK_CALIBRATION);
}

void LD2410SComponent::handle_calibration_progress_(uint16_t progress, uint32_t now) {
  ESP_LOGV(TAG, "Calibration progress %u%%", progress);
  if (this->calibrating_ ? this->calibration_progress_ >= CALIBRATION_DONE : progress >= CALIBRATION_DONE)
    return;  // the scan is over: the settle time runs from the first 100 % frame, and a late one starts nothing
  this->last_progress_at_ = now;
  this->calibration_progress_ = std::min<uint16_t>(progress, CALIBRATION_DONE);
  if (!this->calibrating_) {
    // Also covers a scan that was started before this boot
    this->calibrating_ = true;
#ifdef USE_BINARY_SENSOR
    PUBLISH_STATE(this->calibration_running_binary_sensor_, true);
#endif
  }
#ifdef USE_SENSOR
  SAFE_PUBLISH_SENSOR(this->calibration_progress_sensor_, this->calibration_progress_);
#endif
  if (this->calibration_progress_ >= CALIBRATION_DONE) {
    ESP_LOGI(TAG, "Calibration done");
#ifdef USE_BINARY_SENSOR
    PUBLISH_STATE(this->calibration_running_binary_sensor_, false);
#endif
  }
}

void LD2410SComponent::finish_calibration_() {
  this->calibrating_ = false;
#ifdef USE_BINARY_SENSOR
  PUBLISH_STATE(this->calibration_running_binary_sensor_, false);
#endif
#ifdef USE_LD2410S_THRESHOLDS
  this->request_(Work::WORK_THRESHOLDS_READ);
#endif
}
#endif

#ifdef USE_LD2410S_STANDARD_OUTPUT
void LD2410SComponent::set_standard_output(bool standard) {
  if (this->standard_output_ == standard)
    return;
  this->standard_output_ = standard;
#ifdef USE_SENSOR
  // A window starts over with every switch to standard output; minimal output has no energy at all
  memset(this->energy_max_, 0, sizeof(this->energy_max_));
  if (!standard) {
    for (auto *sensor : this->energy_sensors_) {
      PUBLISH_STATE(sensor, NAN);
    }
  }
#endif
#if defined(USE_SENSOR) && defined(USE_LD2410S_ENERGY_LIMITS)
  // Every switch to standard output starts a new measurement; minimal output has no limits
  this->reset_energy_limits_();
#endif
  // Before the module is set up, the init sequence sends the mode
  if (this->init_done_)
    this->request_(Work::WORK_OUTPUT_MODE);
}
#endif

void LD2410SComponent::restart_init_(uint32_t at) {
  this->init_done_ = false;
  this->status_set_warning();  // cleared again when the new init sequence is acknowledged
  // The module's own values count again once it is set up anew
  if (this->pending_ != 0) {
    ESP_LOGW(TAG, "Dropping the pending changes, the module's values are read back");
  }
  this->pending_ = 0;
#ifdef USE_LD2410S_PARAMETERS
  this->parameters_known_ = false;  // a refused value may sit in parameters_ until the read replaces it
#endif
#ifdef USE_LD2410S_THRESHOLDS
  this->thresholds_known_ = 0;
#endif
  this->start_sequence_(INIT_SEQUENCE, INIT_SEQUENCE_LENGTH, at);
}

void LD2410SComponent::start_work_(Work work, uint32_t at) {
  switch (work) {
#ifdef USE_LD2410S_FACTORY_RESET
    case Work::WORK_FACTORY_RESET:
      this->start_sequence_(FACTORY_RESET_SEQUENCE, sequence_length(FACTORY_RESET_SEQUENCE), at);
      break;
#endif
#ifdef USE_LD2410S_PARAMETERS
    case Work::WORK_PARAMETERS:
      this->start_sequence_(WRITE_SEQUENCE, sequence_length(WRITE_SEQUENCE), at);
      break;
#endif
#ifdef USE_LD2410S_THRESHOLDS
    case Work::WORK_THRESHOLDS:
      this->start_sequence_(THRESHOLDS_WRITE_SEQUENCE, sequence_length(THRESHOLDS_WRITE_SEQUENCE), at);
      break;
#endif
#ifdef USE_LD2410S_STANDARD_OUTPUT
    case Work::WORK_OUTPUT_MODE:
      this->start_sequence_(OUTPUT_MODE_SEQUENCE, sequence_length(OUTPUT_MODE_SEQUENCE), at);
      break;
#endif
#ifdef USE_LD2410S_CALIBRATION
    case Work::WORK_CALIBRATION:
      this->start_sequence_(CALIBRATION_SEQUENCE, sequence_length(CALIBRATION_SEQUENCE), at);
      break;
#endif
#if defined(USE_LD2410S_CALIBRATION) && defined(USE_LD2410S_THRESHOLDS)
    case Work::WORK_THRESHOLDS_READ:
      this->start_sequence_(THRESHOLDS_READ_SEQUENCE, sequence_length(THRESHOLDS_READ_SEQUENCE), at);
      break;
#endif
    default:
      break;
  }
}

#if defined(USE_LD2410S_THRESHOLDS) || defined(USE_LD2410S_CALIBRATION)
bool LD2410SComponent::command_allowed_(uint16_t command) const {
  switch (command) {
#ifdef USE_LD2410S_CALIBRATION
    case CALIBRATION_CMD:
#endif
#ifdef USE_LD2410S_THRESHOLDS
    case THRESHOLD_TRIGGER_READ_CMD:
    case THRESHOLD_TRIGGER_WRITE_CMD:
    case THRESHOLD_HOLD_READ_CMD:
    case THRESHOLD_HOLD_WRITE_CMD:
#endif
      // Older firmware has other threshold commands; reading their shorter answer would stall the init
      return this->firmware_supported_();
    default:
      return true;
  }
}
#endif

void LD2410SComponent::start_sequence_(const uint16_t *sequence, uint8_t length, uint32_t now) {
  this->sequence_ = sequence;
  this->sequence_len_ = length;
  this->step_ = 0;
  this->step_timeouts_ = 0;
  this->awaiting_ack_ = false;
  this->next_send_at_ = now;
}

uint16_t LD2410SComponent::current_command_() const { return progmem_read_uint16(&this->sequence_[this->step_]); }

void LD2410SComponent::run_sequence_(uint32_t now) {
  if (this->sequence_ == nullptr || static_cast<int32_t>(now - this->next_send_at_) < 0) {
    return;
  }
#ifdef USE_LD2410S_CALIBRATION
  // A command during the scan or right after it leaves the module silent until a power cycle; this also holds an
  // init sequence that started before the module reported a scan (after a reboot of this device)
  if (this->calibrating_ && this->sequence_ != CALIBRATION_SEQUENCE) {
    this->next_send_at_ = now + COMMAND_GAP_MS;
    return;
  }
#endif
  const uint16_t command = this->current_command_();
#if defined(USE_LD2410S_THRESHOLDS) || defined(USE_LD2410S_CALIBRATION)
  if (!this->awaiting_ack_ && !this->command_allowed_(command)) {
    ESP_LOGV(TAG, "Skipping command %04X, not in this firmware", command);
    this->next_step_(now);
    return;
  }
#endif
  if (this->awaiting_ack_) {
    if (++this->step_timeouts_ > STEP_MAX_TIMEOUTS) {
      ESP_LOGW(TAG, "No acknowledgement for command %04X, starting over in %" PRIu32 " s", command,
               REINIT_PAUSE_MS / 1000);
      // Leave configuration mode whatever state the module is in, then begin again
      this->send_command_(CONFIG_MODE_END_CMD);
      this->restart_init_(now + REINIT_PAUSE_MS);
      return;
    }
    ESP_LOGD(TAG, "No acknowledgement for command %04X, resending", command);
  }
  this->send_command_(command);
  this->awaiting_ack_ = true;
  this->next_send_at_ = now + ACK_TIMEOUT_MS;
}

void LD2410SComponent::send_command_(uint16_t command) {
  uint8_t frame[CMD_FRAME_MAX_SIZE];
  progmem_memcpy(frame, CMD_FRAME_HEADER, HEADER_FOOTER_SIZE);
  uint8_t pos = LONG_PAYLOAD_POS;
  put_le16(frame + pos, command);
  pos += 2;
  switch (command) {
    case OUTPUT_MODE_SWITCH_CMD:
      memset(&frame[pos], 0, OUTPUT_MODE_SIZE);
#ifdef USE_LD2410S_STANDARD_OUTPUT
      frame[pos + OUTPUT_MODE_STANDARD_POS] = this->standard_output_ ? 1 : 0;
#endif
      pos += OUTPUT_MODE_SIZE;
      break;
    case CONFIG_MODE_START_CMD:
      put_le16(frame + pos, CONFIG_MODE_START_VALUE);
      pos += 2;
      break;
#ifdef USE_LD2410S_CALIBRATION
    case CALIBRATION_CMD:
      for (uint16_t value : this->calibration_) {
        put_le16(frame + pos, value);
        pos += 2;
      }
      break;
#endif
#ifdef USE_LD2410S_PARAMETERS
    case PARAMETERS_READ_CMD:
    case PARAMETERS_WRITE_CMD:
      for (uint8_t i = 0; i < PARAMETER_COUNT; i++) {
        put_le16(frame + pos, progmem_read_uint16(&PARAMETER_KEYS[i]));
        pos += 2;
        if (command == PARAMETERS_WRITE_CMD) {
          put_le32(frame + pos, this->parameters_[i]);  // a 32-bit field on the wire
          pos += 4;
        }
      }
      break;
#endif
#ifdef USE_LD2410S_THRESHOLDS
    case THRESHOLD_TRIGGER_READ_CMD:
    case THRESHOLD_HOLD_READ_CMD:
    case THRESHOLD_TRIGGER_WRITE_CMD:
    case THRESHOLD_HOLD_WRITE_CMD: {
      const bool write = command == THRESHOLD_TRIGGER_WRITE_CMD || command == THRESHOLD_HOLD_WRITE_CMD;
      const uint8_t table = (command == THRESHOLD_TRIGGER_READ_CMD || command == THRESHOLD_TRIGGER_WRITE_CMD)
                                ? static_cast<uint8_t>(Threshold::THRESHOLD_TRIGGER)
                                : static_cast<uint8_t>(Threshold::THRESHOLD_HOLD);
      for (uint8_t gate = 0; gate < GATE_COUNT; gate++) {
        put_le16(frame + pos, gate);
        pos += 2;
        if (write) {
          put_le32(frame + pos, this->thresholds_[table][gate]);  // dB as a plain number, not 10^(dB/10)
          pos += 4;
        }
      }
      break;
    }
#endif
#ifdef USE_LD2410S_FACTORY_RESET
    case THRESHOLD_CHECK_WRITE_CMD:
    case THRESHOLD_COUNTDOWN_WRITE_CMD: {
      const uint8_t *defaults =
          command == THRESHOLD_CHECK_WRITE_CMD ? DEFAULT_CHECK_THRESHOLDS : DEFAULT_COUNTDOWN_THRESHOLDS;
      for (uint8_t gate = 0; gate < GATE_COUNT; gate++) {
        put_le16(frame + pos, gate);
        pos += 2;
        put_le32(frame + pos, progmem_read_byte(&defaults[gate]));
        pos += 4;
      }
      break;
    }
#endif
    default:
      break;
  }
  put_le16(frame + HEADER_FOOTER_SIZE, pos - LONG_PAYLOAD_POS);  // payload length
  progmem_memcpy(&frame[pos], CMD_FRAME_FOOTER, sizeof(CMD_FRAME_FOOTER));
  pos += sizeof(CMD_FRAME_FOOTER);
  this->write_array(frame, pos);
  ESP_LOGVV_HEX(TAG, frame, pos, CMD_FRAME_MAX_SIZE, "> %s");
}

bool LD2410SComponent::handle_frame_(const uint8_t *frame, uint8_t len) {
  ESP_LOGVV_HEX(TAG, frame, len, RX_BUFFER_SIZE, "< %s");
  const uint8_t type = frame[0];
  const bool short_frame = type == ShortDataFrameFormat::FIRST;
  if (short_frame ? frame[len - 1] != SHORT_DATA_FRAME_FOOTER : !ld24xx::has_footer(frame, len)) {
    ESP_LOGV_HEX(TAG, frame, len, RX_BUFFER_SIZE, "Footer does not match header: %s");
    this->count_dropped_frame_();
    return false;
  }
  const uint8_t payload_pos = short_frame ? 1 : LONG_PAYLOAD_POS;
  const uint8_t *payload = &frame[payload_pos];
  const uint16_t payload_len = len - payload_pos - (short_frame ? 1 : HEADER_FOOTER_SIZE);
  if (type == ld24xx::CmdFrameFormat::FIRST) {
    return this->handle_command_ack_(payload, payload_len);
  }
  if (!this->handle_data_frame_(payload, payload_len, type == ld24xx::DataFrameFormat::FIRST)) {
    this->count_dropped_frame_();
    return false;
  }
  this->last_frame_at_ = App.get_loop_component_start_time();
  this->dropped_frames_ = 0;
  return true;
}

bool LD2410SComponent::handle_data_frame_(const uint8_t *payload, uint16_t len, bool standard) {
  // Short frames carry [state][distance low][distance high]; standard frames put a type byte first. The
  // module sends standard frames in standard output mode, before the init sequence picks the mode, and as
  // calibration progress (type 3) while a scan runs, whatever the output mode
  const uint8_t *data = payload;
  if (standard) {
#ifdef USE_LD2410S_CALIBRATION
    if (len >= 3 && payload[0] == DATA_TYPE_CALIBRATION) {
      this->handle_calibration_progress_(encode_uint16(payload[2], payload[1]), App.get_loop_component_start_time());
      return true;
    }
#endif
    if (len < 4 || payload[0] != DATA_TYPE_STANDARD) {
      if (len >= 1) {
        ESP_LOGV(TAG, "Ignoring data frame type %02X", payload[0]);
      }
      return true;
    }
    data = payload + 1;
  }
  const uint8_t state = data[0];
  const uint16_t distance = encode_uint16(data[2], data[1]);
  // States 0 and 1 mean no target, 2 and 3 a target; anything else is line noise that happened to
  // carry the header and footer bytes
  if (state > 3) {
    ESP_LOGV(TAG, "Dropping frame with impossible state %u", state);
    return false;
  }
  this->publish_target_(state > 1, distance);
#if defined(USE_SENSOR) && defined(USE_LD2410S_STANDARD_OUTPUT)
  if (standard && len >= STANDARD_PAYLOAD_SIZE)
    this->handle_energy_(&payload[ENERGY_POS], App.get_loop_component_start_time());
#endif
  return true;
}

bool LD2410SComponent::handle_command_ack_(const uint8_t *payload, uint16_t len) {
  if (len < 4) {
    ESP_LOGV(TAG, "Acknowledgement too short (%u bytes)", len);
    return false;
  }
  const uint16_t command_word = encode_uint16(payload[1], payload[0]);
  const uint16_t ack = encode_uint16(payload[3], payload[2]);
  if (!this->awaiting_ack_) {
    ESP_LOGV(TAG, "Unexpected acknowledgement %04X", command_word);
    return true;
  }
  const uint16_t command = this->current_command_();
  if (command_word != (command | CMD_CONFIRMATION)) {
    ESP_LOGV(TAG, "Unexpected acknowledgement %04X", command_word);
    return true;
  }
#ifdef USE_LD2410S_FACTORY_RESET
  const bool write = command == PARAMETERS_WRITE_CMD || command == THRESHOLD_TRIGGER_WRITE_CMD ||
                     command == THRESHOLD_HOLD_WRITE_CMD || command == THRESHOLD_CHECK_WRITE_CMD ||
                     command == THRESHOLD_COUNTDOWN_WRITE_CMD;
#elif defined(USE_LD2410S_THRESHOLDS)
  const bool write =
      command == PARAMETERS_WRITE_CMD || command == THRESHOLD_TRIGGER_WRITE_CMD || command == THRESHOLD_HOLD_WRITE_CMD;
#else
  const bool write = command == PARAMETERS_WRITE_CMD;
#endif
  if (ack != 0 && write) {
    // Resending the same values would be rejected again; leave configuration mode and read the
    // module's own values back, which republishes them
    ESP_LOGW(TAG, "Module rejected the values of command %04X, ack %04X", command, ack);
    this->send_command_(CONFIG_MODE_END_CMD);
    this->restart_init_(App.get_loop_component_start_time() + COMMAND_GAP_MS);
    return true;
  }
  if (ack != 0) {
    // Leave the command pending so the timeout resends it
    ESP_LOGW(TAG, "Module rejected command %04X, ack %04X", command, ack);
    return true;
  }
  // A short answer leaves the read pending the same way, so init cannot finish without the values
#ifdef USE_LD2410S_PARAMETERS
  if (command == PARAMETERS_READ_CMD && !this->handle_parameters_(&payload[4], len - 4))
    return false;
#endif
  if (command == VERSION_READ_CMD && !this->handle_version_(&payload[4], len - 4))
    return false;
#ifdef USE_LD2410S_THRESHOLDS
  if (command == THRESHOLD_TRIGGER_READ_CMD &&
      !this->handle_thresholds_(static_cast<uint8_t>(Threshold::THRESHOLD_TRIGGER), &payload[4], len - 4))
    return false;
  if (command == THRESHOLD_HOLD_READ_CMD &&
      !this->handle_thresholds_(static_cast<uint8_t>(Threshold::THRESHOLD_HOLD), &payload[4], len - 4))
    return false;
#endif
  const uint32_t now = App.get_loop_component_start_time();
#ifdef USE_LD2410S_CALIBRATION
  if (command == CALIBRATION_CMD) {
    // Progress frames follow; the first one marks the scan as running
    this->handle_calibration_progress_(0, now);
  }
#endif
  this->next_step_(now);
  return true;
}

void LD2410SComponent::next_step_(uint32_t now) {
  this->awaiting_ack_ = false;
  this->step_timeouts_ = 0;
  this->next_send_at_ = now + COMMAND_GAP_MS;
  if (++this->step_ < this->sequence_len_) {
    return;
  }
  const bool was_init = this->sequence_ == INIT_SEQUENCE;
  this->sequence_ = nullptr;
  if (was_init) {
    ESP_LOGD(TAG, "Setup done");
    this->init_done_ = true;
    this->last_frame_at_ = now;
    this->status_clear_warning();
  }
}

#ifdef USE_LD2410S_PARAMETERS
// The answer lists the parameter values in key order, 32 bits each; returns false when it is cut short
bool LD2410SComponent::handle_parameters_(const uint8_t *values, uint16_t len) {
  if (len < PARAMETER_COUNT * PARAMETER_VALUE_SIZE) {
    ESP_LOGW(TAG, "Parameter answer too short (%u bytes)", len);
    return false;
  }
  // Every parameter must fit the low byte of its little-endian value; otherwise nothing is stored or
  // published and writes stay refused, so a cut-down value is never shown or sent back
  for (uint8_t i = 0; i < PARAMETER_COUNT; i++) {
    const uint8_t *v = &values[i * PARAMETER_VALUE_SIZE];
    if ((v[1] | v[2] | v[3]) != 0) {
      ESP_LOGW(TAG, "Parameter %u out of range: %" PRIu32 ", changes stay disabled", i,
               encode_uint32(v[3], v[2], v[1], v[0]));
      this->parameters_known_ = false;
#ifdef USE_NUMBER
      // A value a number showed before the module answered is not confirmed
      for (auto *number : this->numbers_) {
        PUBLISH_STATE(number, NAN);
      }
#endif
      return true;
    }
  }
  for (uint8_t i = 0; i < PARAMETER_COUNT; i++) {
    this->parameters_[i] = values[i * PARAMETER_VALUE_SIZE];
  }
  this->parameters_known_ = true;
  this->publish_parameters_();
  ESP_LOGD(TAG, "Parameters: gates %u to %u, no delay %u s, frequencies %u/%u dHz, response speed %u",
           this->parameters_[1], this->parameters_[0], this->parameters_[2], this->parameters_[3], this->parameters_[4],
           this->parameters_[5]);
  return true;
}
#endif

// Returns false when the answer is cut short
bool LD2410SComponent::handle_version_(const uint8_t *values, uint16_t len) {
  if (len < VERSION_SIZE) {
    ESP_LOGW(TAG, "Version answer too short (%u bytes)", len);
    return false;
  }
  const uint8_t *v = &values[VERSION_TYPE_SIZE];
  for (uint8_t i = 0; i < 3; i++) {
    this->firmware_[i] = encode_uint16(v[i * 2 + 1], v[i * 2]);
  }
  ESP_LOGD(TAG, "Firmware %u.%u.%u", this->firmware_[0], this->firmware_[1], this->firmware_[2]);
  if (!this->firmware_supported_()) {
    ESP_LOGW(TAG, "Firmware older than 1.1.1, only presence, distance and the common parameters are supported");
  }
#ifdef USE_LD2410S_VERSION
  char version[18];
  snprintf(version, sizeof(version), "%u.%u.%u", this->firmware_[0], this->firmware_[1], this->firmware_[2]);
  PUBLISH_STATE(this->version_text_sensor_, version);
#endif
  return true;
}

bool LD2410SComponent::firmware_supported_() const {
  for (uint8_t i = 0; i < 3; i++) {
    const uint16_t min = progmem_read_uint16(&MIN_FIRMWARE[i]);
    if (this->firmware_[i] != min)
      return this->firmware_[i] > min;
  }
  return true;
}

#ifdef USE_LD2410S_THRESHOLDS
// The answer lists the 16 gate values, 32 bits each; returns false when it is cut short
bool LD2410SComponent::handle_thresholds_(uint8_t table, const uint8_t *values, uint16_t len) {
  if (len < GATE_COUNT * PARAMETER_VALUE_SIZE) {
    ESP_LOGW(TAG, "Threshold answer too short (%u bytes)", len);
    return false;
  }
  // The values are dB (seen up to 100); like the parameters, one that does not fit a byte disables writes
  for (uint8_t gate = 0; gate < GATE_COUNT; gate++) {
    const uint8_t *v = &values[gate * PARAMETER_VALUE_SIZE];
    if ((v[1] | v[2] | v[3]) != 0) {
      ESP_LOGW(TAG, "Threshold of gate %u out of range: %" PRIu32 ", changes stay disabled", gate,
               encode_uint32(v[3], v[2], v[1], v[0]));
      this->thresholds_known_ &= ~(1U << table);
      return true;
    }
  }
  char text[GATE_COUNT * 4 + 1];
  size_t pos = 0;
  for (uint8_t gate = 0; gate < GATE_COUNT; gate++) {
    this->thresholds_[table][gate] = values[gate * PARAMETER_VALUE_SIZE];
    pos += snprintf(text + pos, sizeof(text) - pos, " %u", this->thresholds_[table][gate]);
  }
  ESP_LOGD(TAG, "%s thresholds:%s",
           table == static_cast<uint8_t>(Threshold::THRESHOLD_TRIGGER) ? LOG_STR_LITERAL("Trigger")
                                                                       : LOG_STR_LITERAL("Hold"),
           text);
  this->thresholds_known_ |= 1U << table;
  this->publish_thresholds_(table);
  return true;
}

void LD2410SComponent::publish_thresholds_(uint8_t table) {
#if defined(USE_NUMBER) && defined(USE_LD2410S_THRESHOLD_NUMBERS)
  for (uint8_t gate = 0; gate < GATE_COUNT; gate++) {
    PUBLISH_STATE(this->threshold_numbers_[table][gate], this->thresholds_[table][gate]);
  }
#endif
}
#endif

#if defined(USE_SENSOR) && defined(USE_LD2410S_STANDARD_OUTPUT)
// A raw gate energy in whole dB on the scale of the trigger and hold thresholds: the module compares
// 20 * log10(raw / 100 + 0.001) with them. Values up to 0 dB are shown as 0.
static uint8_t energy_to_db(uint32_t raw) {
  return static_cast<uint8_t>(std::max(0L, lroundf(20.0f * log10f(raw / 100.0f + 0.001f))));
}

// Energy of each gate as 32-bit raw values. The first frame after a window of at least ENERGY_WINDOW_MS publishes
// that window's highest value of each gate in whole dB.
void LD2410SComponent::handle_energy_(const uint8_t *values, uint32_t now) {
  // Standard frames already on the way when minimal output was chosen are not shown
  if (!this->standard_output_)
    return;
  if (now - this->energy_window_start_ >= ENERGY_WINDOW_MS) {
    for (uint8_t gate = 0; gate < GATE_COUNT; gate++) {
      const uint32_t energy = this->energy_max_[gate];
      if (energy != 0)  // zero: no frame in this window yet
        PUBLISH_STATE(this->energy_sensors_[gate], energy_to_db(energy));
    }
    memset(this->energy_max_, 0, sizeof(this->energy_max_));
    this->energy_window_start_ = now;
  }
  for (uint8_t gate = 0; gate < GATE_COUNT; gate++) {
    const uint8_t *v = &values[gate * 4];
    const uint32_t energy = encode_uint32(v[3], v[2], v[1], v[0]);
    this->energy_max_[gate] = std::max(this->energy_max_[gate], energy);
#ifdef USE_LD2410S_ENERGY_LIMITS
    if (energy != 0)  // zero: the gate's signal was cancelled out, no reading
      this->add_energy_(gate, energy_to_db(energy));
#endif
  }
}
#endif

#if defined(USE_SENSOR) && defined(USE_LD2410S_ENERGY_LIMITS)
void LD2410SComponent::reset_energy_limits_() {
  memset(this->energy_history_pos_, 0, sizeof(this->energy_history_pos_));
  memset(this->energy_history_count_, 0, sizeof(this->energy_history_count_));
  memset(this->energy_limit_min_, UINT8_MAX, sizeof(this->energy_limit_min_));
  memset(this->energy_limit_max_, 0, sizeof(this->energy_limit_max_));
  for (uint8_t gate = 0; gate < GATE_COUNT; gate++) {
    PUBLISH_STATE(this->energy_min_sensors_[gate], NAN);
    PUBLISH_STATE(this->energy_max_sensors_[gate], NAN);
  }
}

// Each gate keeps its last ENERGY_HISTORY valid values (a raw 0 never gets here). Once the history is full,
// energy_limit_min_ follows the quietest window (its lowest peak) and energy_limit_max_ the strongest level held for
// the whole window, so a short spike moves neither.
void LD2410SComponent::add_energy_(uint8_t gate, uint8_t db) {
  uint8_t *history = this->energy_history_[gate];
  uint8_t &pos = this->energy_history_pos_[gate];
  uint8_t &count = this->energy_history_count_[gate];
  history[pos] = db;
  pos = (pos + 1) % ENERGY_HISTORY;
  if (count < ENERGY_HISTORY && ++count < ENERGY_HISTORY)
    return;  // the first values only fill the history
  const auto [lowest, highest] = std::minmax_element(history, history + ENERGY_HISTORY);
  if (*highest < this->energy_limit_min_[gate]) {
    this->energy_limit_min_[gate] = *highest;
    PUBLISH_STATE(this->energy_min_sensors_[gate], *highest);
  }
  if (*lowest > this->energy_limit_max_[gate]) {
    this->energy_limit_max_[gate] = *lowest;
    PUBLISH_STATE(this->energy_max_sensors_[gate], *lowest);
  }
}
#endif

void LD2410SComponent::publish_target_(bool target, uint16_t distance) {
#ifdef USE_BINARY_SENSOR
  PUBLISH_STATE(this->target_binary_sensor_, target);
#endif
#ifdef USE_SENSOR
  // The module keeps reporting the last distance after the target left
  SAFE_PUBLISH_SENSOR(this->distance_sensor_, target ? distance : 0);
#endif
}

#ifdef USE_LD2410S_PARAMETERS
void LD2410SComponent::publish_parameters_() {
#ifdef USE_NUMBER
  for (uint8_t i = 0; i < PARAMETER_COUNT; i++) {
    PUBLISH_STATE(this->numbers_[i], this->parameters_[i] * PARAMETER_SCALES[i]);
  }
#endif
#ifdef USE_SELECT
  if (this->response_speed_select_ != nullptr) {
    const uint8_t speed = this->parameters_[static_cast<uint8_t>(Parameter::PARAMETER_RESPONSE_SPEED)];
    for (uint8_t i = 0; i < RESPONSE_SPEED_COUNT; i++) {
      if (progmem_read_byte(&RESPONSE_SPEEDS[i]) == speed) {
        this->response_speed_select_->publish_state(i);
        return;
      }
    }
    ESP_LOGV(TAG, "Unknown response speed %u", speed);
  }
#endif
}
#endif

}  // namespace esphome::ld2410s
