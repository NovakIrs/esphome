#pragma once

#include "esphome/core/component.h"
#include "esphome/core/defines.h"
#include "esphome/core/frame_reader.h"
#include "esphome/core/helpers.h"
#include "esphome/components/uart/uart.h"
#ifdef USE_BINARY_SENSOR
#include "esphome/components/binary_sensor/binary_sensor.h"
#endif
#ifdef USE_SENSOR
#include "esphome/components/sensor/sensor.h"
#endif
#include "esphome/components/ld24xx/ld24xx.h"
#ifdef USE_LD2410S_VERSION
#include "esphome/components/text_sensor/text_sensor.h"
#endif
#if defined(USE_NUMBER) && defined(USE_LD2410S_PARAMETERS)
#include "esphome/components/number/number.h"
#endif
#if defined(USE_SELECT) && defined(USE_LD2410S_PARAMETERS)
#include "esphome/components/select/select.h"
#endif
#if defined(USE_SWITCH) && defined(USE_LD2410S_STANDARD_OUTPUT)
#include "esphome/components/switch/switch.h"
#endif

namespace esphome::ld2410s {

// Largest frame read here is the standard data frame: 4 header + 2 length + payload + 4 footer
static constexpr size_t RX_BUFFER_SIZE = 96;
static_assert(RX_BUFFER_SIZE <= 255, "frame lengths are kept in a byte");
// Minimal output: header, state, distance low, distance high, footer
using ShortDataFrameFormat = FrameFormat<FrameHeader<0x6E>, FrameFixedLength<5>>;

/// The module's common parameters, in the order the parameter read answers them
enum class Parameter : uint8_t {
  PARAMETER_MAX_DISTANCE,
  PARAMETER_MIN_DISTANCE,
  PARAMETER_NO_DELAY,
  PARAMETER_STATUS_FREQUENCY,
  PARAMETER_DISTANCE_FREQUENCY,
  PARAMETER_RESPONSE_SPEED,
  PARAMETER_COUNT,
};
static constexpr uint8_t PARAMETER_COUNT = static_cast<uint8_t>(Parameter::PARAMETER_COUNT);
// Response speed values, in the order of the select's options (Normal, Fast)
static constexpr uint8_t RESPONSE_SPEEDS[] PROGMEM = {5, 10};
static constexpr uint8_t RESPONSE_SPEED_COUNT = sizeof(RESPONSE_SPEEDS);
#ifdef USE_LD2410S_STANDARD_OUTPUT
// Distance gates of 0.7 m the module reports energy and takes thresholds for
static constexpr uint8_t GATE_COUNT = 16;
#endif
#ifdef USE_LD2410S_ENERGY_LIMITS
// Standard frames whose energy the limits look at together
static constexpr uint8_t ENERGY_HISTORY = 10;
#endif

/// Configuration work loop() runs, each in its own configuration-mode session; lower values go first
enum class Work : uint8_t {
#ifdef USE_LD2410S_PARAMETERS
  WORK_PARAMETERS,
#endif
#ifdef USE_LD2410S_STANDARD_OUTPUT
  WORK_OUTPUT_MODE,
#endif
};

class LD2410SComponent final : public Component, public uart::UARTDevice {
#ifdef USE_BINARY_SENSOR
  SUB_BINARY_SENSOR(target)
#endif
#ifdef USE_SENSOR
  SUB_SENSOR_WITH_DEDUP(distance, uint16_t)
#endif
#ifdef USE_LD2410S_VERSION
  SUB_TEXT_SENSOR(version)
#endif
#if defined(USE_SELECT) && defined(USE_LD2410S_PARAMETERS)
  SUB_SELECT(response_speed)
#endif
#if defined(USE_SWITCH) && defined(USE_LD2410S_STANDARD_OUTPUT)
  SUB_SWITCH(standard_output)
#endif

 public:
  void setup() override { this->status_set_warning(); }  // cleared once the module acknowledged the init sequence
  void loop() override;
  void dump_config() override;

  /// Store a parameter in the module's units; loop() then writes all of them to the module.
  /// Returns false, and changes nothing, until the module's own values have been read.
#ifdef USE_LD2410S_PARAMETERS
  bool set_parameter(Parameter parameter, uint8_t value);
#ifdef USE_NUMBER
  void set_number(Parameter parameter, number::Number *number) {
    this->numbers_[static_cast<uint8_t>(parameter)] = number;
  }
  /// Writes the number's parameter and publishes the step the module got.
  void control_number(number::Number *number, float value);
#endif
#ifdef USE_SELECT
  void control_response_speed(select::Select *select, size_t index);
#endif
#endif
#if defined(USE_SENSOR) && defined(USE_LD2410S_STANDARD_OUTPUT)
  void set_energy_sensor(uint8_t gate, sensor::Sensor *sensor) { this->energy_sensors_[gate] = sensor; }
#endif
#if defined(USE_SENSOR) && defined(USE_LD2410S_ENERGY_LIMITS)
  void set_energy_min_sensor(uint8_t gate, sensor::Sensor *sensor) { this->energy_min_sensors_[gate] = sensor; }
  void set_energy_max_sensor(uint8_t gate, sensor::Sensor *sensor) { this->energy_max_sensors_[gate] = sensor; }
#endif
#ifdef USE_LD2410S_STANDARD_OUTPUT
  /// Switches between minimal frames and standard frames that carry the energy of every gate.
  void set_standard_output(bool standard);
#endif

 protected:
  /// Returns false for bytes that are not a real frame.
  bool handle_frame_(const uint8_t *frame, uint8_t len);
  /// Returns false for a data frame whose state byte is impossible, so it counts as dropped.
  bool handle_data_frame_(const uint8_t *payload, uint16_t len, bool standard);
  bool handle_command_ack_(const uint8_t *payload, uint16_t len);
#ifdef USE_LD2410S_PARAMETERS
  bool handle_parameters_(const uint8_t *values, uint16_t len);
#endif
#if defined(USE_SENSOR) && defined(USE_LD2410S_STANDARD_OUTPUT)
  void handle_energy_(const uint8_t *values, uint32_t now);
#endif
#if defined(USE_SENSOR) && defined(USE_LD2410S_ENERGY_LIMITS)
  /// Starts a new measurement: empty history, limits at their initial values.
  void reset_energy_limits_();
  /// Adds one gate's energy of a standard frame to its history and publishes the limits that moved.
  void add_energy_(uint8_t gate, uint8_t db);
#endif
  bool handle_version_(const uint8_t *values, uint16_t len);
  /// True once the module reported firmware 1.1.1 or newer, the version protocol V1.00 describes.
  bool firmware_supported_() const;
  void count_dropped_frame_() {
    if (this->dropped_frames_ < UINT8_MAX) {
      this->dropped_frames_++;
    }
  }
  void request_(Work work) { this->pending_ |= 1U << static_cast<uint8_t>(work); }
  void start_work_(Work work, uint32_t at);
  void start_sequence_(const uint16_t *sequence, uint8_t length, uint32_t now);
  void next_step_(uint32_t now);
  void restart_init_(uint32_t at);
  void run_sequence_(uint32_t now);
  uint16_t current_command_() const;
  void send_command_(uint16_t command);
  void publish_target_(bool target, uint16_t distance);
#ifdef USE_LD2410S_PARAMETERS
  void publish_parameters_();
#endif

#if defined(USE_NUMBER) && defined(USE_LD2410S_PARAMETERS)
  number::Number *numbers_[PARAMETER_COUNT]{};  // null for parameters without a number
#endif
#if defined(USE_SENSOR) && defined(USE_LD2410S_STANDARD_OUTPUT)
  sensor::Sensor *energy_sensors_[GATE_COUNT]{};  // null for gates without a sensor
#endif
#if defined(USE_SENSOR) && defined(USE_LD2410S_ENERGY_LIMITS)
  sensor::Sensor *energy_min_sensors_[GATE_COUNT]{};
  sensor::Sensor *energy_max_sensors_[GATE_COUNT]{};
#endif

  const uint16_t *sequence_{nullptr};  // PROGMEM; null while nothing is being sent
  uint32_t next_send_at_{0};
  uint32_t last_frame_at_{0};
  uint32_t last_rx_{0};
  uint16_t firmware_[3]{};  // major, minor, patch; 0.0.0 until the version read is answered
#ifdef USE_LD2410S_PARAMETERS
  uint8_t parameters_[PARAMETER_COUNT]{};  // all fit a byte: gates, seconds, tenths of a hertz, speed
#endif
#if defined(USE_SENSOR) && defined(USE_LD2410S_STANDARD_OUTPUT)
  uint32_t energy_max_[GATE_COUNT]{};  // raw, highest of the current window
  uint32_t energy_window_start_{0};
#endif
#if defined(USE_SENSOR) && defined(USE_LD2410S_ENERGY_LIMITS)
  uint8_t energy_history_[GATE_COUNT][ENERGY_HISTORY]{};  // last valid values of each gate in whole dB, rings
  // Lowest of the highest values of ENERGY_HISTORY valid values in a row (UINT8_MAX until known), and highest of
  // their lowest values (0 until known)
  uint8_t energy_limit_min_[GATE_COUNT]{};
  uint8_t energy_limit_max_[GATE_COUNT]{};
  uint8_t energy_history_pos_[GATE_COUNT]{};    // where the gate's next value goes
  uint8_t energy_history_count_[GATE_COUNT]{};  // values in the gate's history, up to ENERGY_HISTORY
#endif
  LengthFrameReader<RX_BUFFER_SIZE, ld24xx::CmdFrameFormat, ld24xx::DataFrameFormat, ShortDataFrameFormat> reader_;
  uint8_t sequence_len_{0};
  uint8_t step_{0};
  uint8_t step_timeouts_{0};
  uint8_t dropped_frames_{0};  // since the last accepted data frame, saturates at 255
  uint8_t pending_{0};         // one bit per Work, cleared when its sequence starts
  bool awaiting_ack_{false};
  bool init_done_{false};
#ifdef USE_LD2410S_PARAMETERS
  bool parameters_known_{false};  // the module answered the parameter read at least once
#endif
#ifdef USE_LD2410S_STANDARD_OUTPUT
  bool standard_output_{false};
#endif
};

}  // namespace esphome::ld2410s
