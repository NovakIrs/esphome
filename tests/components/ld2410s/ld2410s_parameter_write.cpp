#include <algorithm>
#include <cstdint>
#include <vector>
#include <gtest/gtest.h>
#include "esphome/components/ld2410s/ld2410s.h"
#include "esphome/components/text_sensor/text_sensor.h"
#include "esphome/components/uart/uart_component.h"
#include "esphome/core/application.h"

#if !defined(USE_LD2410S_PARAMETERS) || !defined(USE_LD2410S_VERSION)
#error "tests/components/ld2410s/number/__init__.py must define the LD2410S features"
#endif

namespace esphome::ld2410s::testing {

// Vectors, so EXPECT_EQ prints both command lists on a mismatch
static const std::vector<uint16_t> INIT_COMMANDS = {0x00FF, 0x0000, 0x0071,
#ifdef USE_LD2410S_THRESHOLDS
                                                    0x0073, 0x0077,
#endif
                                                    0x007A, 0x00FE};
static const std::vector<uint16_t> WRITE_COMMANDS = {0x00FF, 0x0070, 0x00FE};
static const std::vector<uint16_t> CONFIG_MODE_ON = {0x00FF};
static constexpr uint32_t STEP_MS = 300;
// 0x0070 frame: 4 header + 2 length + 2 command + 6 * (2 key + 4 value) + 4 footer
static constexpr size_t WRITE_FRAME_SIZE = 48;
static constexpr size_t MAX_DISTANCE_VALUE_POS = 10;
static constexpr size_t NO_DELAY_VALUE_POS = 22;
// Init far from the wrap, across it, and ending just before it: nine 300 ms passes put the last
// acknowledgement at 0xFFFFFF00, so the gap itself crosses the wrap
static constexpr uint32_t START_FAR_FROM_WRAP = 1000;
static constexpr uint32_t START_ACROSS_WRAP = 0xFFFFFC00;
static constexpr uint32_t START_GAP_ACROSS_WRAP = 0xFFFFF474;

// Acknowledges every command in the layout ld2410s.cpp parses; a fixture, not a hardware claim
class FakeUART : public uart::UARTComponent {
 public:
  void write_array(const uint8_t *data, size_t len) override {
    const uint16_t command = static_cast<uint16_t>(data[6] | (data[7] << 8));
    this->commands.push_back(command);
    this->frames.emplace_back(data, data + len);
    std::vector<uint8_t> payload = {data[6], static_cast<uint8_t>(data[7] | 0x01), 0x00, 0x00};
    if (command == 0x0071)  // six 32-bit values, each within a byte
      payload.insert(payload.end(), {8, 0, 0, 0, 1, 0, 0, 0, 10, 0, 0, 0, 20, 0, 0, 0, 20, 0, 0, 0, 5, 0, 0, 0});
    if (command == 0x0000) {  // device type and three version words
      payload.insert(payload.end(), size_t{4}, uint8_t{0});
      for (uint8_t part : this->firmware)
        payload.insert(payload.end(), {part, 0});
    }
    if (command == 0x0073 || command == 0x0077) {  // 16 gate thresholds: trigger 50 + gate, hold 40 + gate
      for (uint8_t gate = 0; gate < 16; gate++)
        payload.insert(payload.end(), {static_cast<uint8_t>((command == 0x0073 ? 50 : 40) + gate), 0, 0, 0});
    }
    std::vector<uint8_t> frame = {0xFD, 0xFC, 0xFB, 0xFA, static_cast<uint8_t>(payload.size()), 0x00};
    frame.insert(frame.end(), payload.begin(), payload.end());
    frame.insert(frame.end(), {0x04, 0x03, 0x02, 0x01});
    this->queue(frame);
  }
  void queue(const std::vector<uint8_t> &bytes) { this->rx_.insert(this->rx_.end(), bytes.begin(), bytes.end()); }
  bool read_array(uint8_t *data, size_t len) override {
    if (this->rx_.size() - this->pos_ < len)
      return false;
    std::copy_n(this->rx_.begin() + this->pos_, len, data);
    this->pos_ += len;
    return true;
  }
  size_t available() override { return this->rx_.size() - this->pos_; }
  bool peek_byte(uint8_t *data) override { return false; }
  uart::UARTFlushResult flush() override { return uart::UARTFlushResult::UART_FLUSH_RESULT_SUCCESS; }
  void check_logger_conflict() override {}
#if defined(USE_ESP8266) || defined(USE_ESP32)
  void load_settings(bool dump_config) override {}
#endif

  std::vector<uint16_t> commands;
  std::vector<std::vector<uint8_t>> frames;
  uint8_t firmware[3]{1, 1, 1};

 protected:
  std::vector<uint8_t> rx_;
  size_t pos_{0};
};

class LD2410SWriteTest : public ::testing::Test {
 public:
  LD2410SWriteTest() { this->radar_.set_uart_parent(&this->uart_); }

 protected:
  void loop_at_(uint32_t now) {
    LoopBlockingGuard guard{nullptr, nullptr, now};
    this->radar_.loop();
  }
  // Runs init until the configuration-mode-off acknowledgement is taken; returns the time it stopped at
  uint32_t run_init_(uint32_t now) {
    for (int pass = 0; pass < 20; pass++, now += STEP_MS) {
      this->loop_at_(now);
      if (!this->uart_.commands.empty() && this->uart_.commands.back() == 0x00FE && this->uart_.available() == 0)
        break;
    }
    return now;
  }
  // Runs init, then queues one change
  void finish_init_(uint32_t now) {
    now = this->run_init_(now);
    ASSERT_EQ(this->uart_.commands, INIT_COMMANDS);
    ASSERT_EQ(this->uart_.available(), 0u);
    ASSERT_TRUE(this->radar_.set_parameter(Parameter::PARAMETER_NO_DELAY, 30));
    this->acked_ = now;
    this->sent_ = this->uart_.commands.size();
  }
  // Loops every 300 ms with a short data frame before each pass, so the link check never restarts init
  std::vector<uint16_t> write_from_(uint32_t now, int passes) {
    for (int pass = 0; pass < passes; pass++, now += STEP_MS) {
      this->uart_.queue({0x6E, 0x02, 0x64, 0x00, 0x62});
      this->loop_at_(now);
    }
    return {this->uart_.commands.begin() + this->sent_, this->uart_.commands.end()};
  }
  void check_waits_for_gap_(uint32_t start, uint32_t elapsed) {
    this->finish_init_(start);
    if (::testing::Test::HasFatalFailure())
      return;
    EXPECT_TRUE(this->write_from_(this->acked_ + elapsed, 1).empty());
    EXPECT_EQ(this->write_from_(this->acked_ + STEP_MS, 1), CONFIG_MODE_ON);
    EXPECT_EQ(this->write_from_(this->acked_ + 2 * STEP_MS, 5), WRITE_COMMANDS);
  }
  void check_starts_on_first_pass_(uint32_t start, uint32_t elapsed) {
    this->finish_init_(start);
    if (::testing::Test::HasFatalFailure())
      return;
    const uint32_t now = this->acked_ + elapsed;
    EXPECT_EQ(this->write_from_(now, 1), CONFIG_MODE_ON);
    // The write, not a re-init (which would send 0000 next)
    ASSERT_EQ(this->write_from_(now + STEP_MS, 5), WRITE_COMMANDS);
    const auto &frame = this->uart_.frames[this->sent_ + 1];
    ASSERT_EQ(frame.size(), WRITE_FRAME_SIZE);
    EXPECT_EQ(frame[NO_DELAY_VALUE_POS], 30);
    EXPECT_EQ(frame[MAX_DISTANCE_VALUE_POS], 8);  // the module's own value, read during init
  }

  FakeUART uart_;
  LD2410SComponent radar_;
  uint32_t acked_{0};
  size_t sent_{0};
};

// Time since the last acknowledgement is inside the 300 ms gap: nothing is sent until it ends
class LD2410SGapTest : public LD2410SWriteTest {};
// Time since the last acknowledgement is at or past the gap end, up to the full 32-bit range
class LD2410SStartTest : public LD2410SWriteTest {};

TEST_F(LD2410SGapTest, FarFromWrapElapsed0) { this->check_waits_for_gap_(START_FAR_FROM_WRAP, 0); }
TEST_F(LD2410SGapTest, FarFromWrapElapsed100) { this->check_waits_for_gap_(START_FAR_FROM_WRAP, 100); }
TEST_F(LD2410SGapTest, FarFromWrapElapsed299) { this->check_waits_for_gap_(START_FAR_FROM_WRAP, 299); }
TEST_F(LD2410SGapTest, AcrossWrapElapsed0) { this->check_waits_for_gap_(START_ACROSS_WRAP, 0); }
TEST_F(LD2410SGapTest, AcrossWrapElapsed100) { this->check_waits_for_gap_(START_ACROSS_WRAP, 100); }
TEST_F(LD2410SGapTest, AcrossWrapElapsed299) { this->check_waits_for_gap_(START_ACROSS_WRAP, 299); }
TEST_F(LD2410SGapTest, GapAcrossWrapElapsed0) { this->check_waits_for_gap_(START_GAP_ACROSS_WRAP, 0); }
TEST_F(LD2410SGapTest, GapAcrossWrapElapsed100) { this->check_waits_for_gap_(START_GAP_ACROSS_WRAP, 100); }
TEST_F(LD2410SGapTest, GapAcrossWrapElapsed299) { this->check_waits_for_gap_(START_GAP_ACROSS_WRAP, 299); }

TEST_F(LD2410SStartTest, FarFromWrapGapEnd) { this->check_starts_on_first_pass_(START_FAR_FROM_WRAP, 300); }
TEST_F(LD2410SStartTest, FarFromWrapGapEndPlus1) { this->check_starts_on_first_pass_(START_FAR_FROM_WRAP, 301); }
TEST_F(LD2410SStartTest, FarFromWrapHalfRangeMinus1) {
  this->check_starts_on_first_pass_(START_FAR_FROM_WRAP, 0x8000012B);
}
TEST_F(LD2410SStartTest, FarFromWrapHalfRange) { this->check_starts_on_first_pass_(START_FAR_FROM_WRAP, 0x8000012C); }
TEST_F(LD2410SStartTest, FarFromWrapThreeQuarterRange) {
  this->check_starts_on_first_pass_(START_FAR_FROM_WRAP, 0xC0000000);
}
TEST_F(LD2410SStartTest, FarFromWrapFullRange) { this->check_starts_on_first_pass_(START_FAR_FROM_WRAP, 0xFFFFFFFF); }
TEST_F(LD2410SStartTest, AcrossWrapGapEnd) { this->check_starts_on_first_pass_(START_ACROSS_WRAP, 300); }
TEST_F(LD2410SStartTest, AcrossWrapGapEndPlus1) { this->check_starts_on_first_pass_(START_ACROSS_WRAP, 301); }
TEST_F(LD2410SStartTest, AcrossWrapHalfRangeMinus1) {
  this->check_starts_on_first_pass_(START_ACROSS_WRAP, 0x8000012B);
}
TEST_F(LD2410SStartTest, AcrossWrapHalfRange) { this->check_starts_on_first_pass_(START_ACROSS_WRAP, 0x8000012C); }
TEST_F(LD2410SStartTest, AcrossWrapThreeQuarterRange) {
  this->check_starts_on_first_pass_(START_ACROSS_WRAP, 0xC0000000);
}
TEST_F(LD2410SStartTest, AcrossWrapFullRange) { this->check_starts_on_first_pass_(START_ACROSS_WRAP, 0xFFFFFFFF); }
TEST_F(LD2410SStartTest, GapAcrossWrapGapEnd) { this->check_starts_on_first_pass_(START_GAP_ACROSS_WRAP, 300); }
TEST_F(LD2410SStartTest, GapAcrossWrapGapEndPlus1) { this->check_starts_on_first_pass_(START_GAP_ACROSS_WRAP, 301); }
TEST_F(LD2410SStartTest, GapAcrossWrapHalfRangeMinus1) {
  this->check_starts_on_first_pass_(START_GAP_ACROSS_WRAP, 0x8000012B);
}
TEST_F(LD2410SStartTest, GapAcrossWrapHalfRange) {
  this->check_starts_on_first_pass_(START_GAP_ACROSS_WRAP, 0x8000012C);
}
TEST_F(LD2410SStartTest, GapAcrossWrapThreeQuarterRange) {
  this->check_starts_on_first_pass_(START_GAP_ACROSS_WRAP, 0xC0000000);
}
TEST_F(LD2410SStartTest, GapAcrossWrapFullRange) {
  this->check_starts_on_first_pass_(START_GAP_ACROSS_WRAP, 0xFFFFFFFF);
}

// A short data frame inside a bad command frame inside a bad data frame is still read, so the link holds
TEST_F(LD2410SWriteTest, FrameInsideTwoNestedBadFramesKeepsTheLink) {
  const uint32_t now = this->run_init_(START_FAR_FROM_WRAP);
  ASSERT_EQ(this->uart_.commands, INIT_COMMANDS);
  ASSERT_FALSE(this->radar_.status_has_warning());
  std::vector<uint8_t> bytes = {0xF4, 0xF3, 0xF2, 0xF1, 0x20, 0x00, 0xFD, 0xFC, 0xFB, 0xFA, 0x07, 0x00};
  bytes.insert(bytes.end(), {0x6E, 0x02, 0x64, 0x00, 0x62});
  bytes.resize(42, 0x00);
  this->uart_.queue(bytes);
  this->loop_at_(now + 3000);
  this->loop_at_(now + 6000);
  EXPECT_FALSE(this->radar_.status_has_warning());
}

// Command frames put the first key at byte 8, then a 2-byte key and a 4-byte value per entry
static constexpr size_t value_pos(size_t entry) { return 8 + entry * 6 + 2; }

#ifdef USE_LD2410S_THRESHOLDS
// Firmware older than 1.1.1 has other threshold commands, so init skips the threshold reads
TEST_F(LD2410SWriteTest, OldFirmwareSkipsThresholdReads) {
  this->uart_.firmware[2] = 0;  // 1.1.0
  this->run_init_(START_FAR_FROM_WRAP);
  EXPECT_EQ(this->uart_.commands, (std::vector<uint16_t>{0x00FF, 0x0000, 0x0071, 0x007A, 0x00FE}));
  EXPECT_FALSE(this->radar_.status_has_warning());
}
#endif

#if defined(USE_LD2410S_THRESHOLD_NUMBERS) && defined(USE_NUMBER)
class TestNumber : public number::Number {
 protected:
  void control(float value) override {}
};

// A changed threshold writes both tables; every other gate keeps the value read during init
TEST_F(LD2410SWriteTest, ThresholdNumberWritesWholeTables) {
  TestNumber gate3_trigger;
  this->radar_.set_threshold_number(Threshold::THRESHOLD_TRIGGER, 3, &gate3_trigger);
  const uint32_t now = this->run_init_(START_FAR_FROM_WRAP);
  ASSERT_EQ(this->uart_.commands, INIT_COMMANDS);
  EXPECT_EQ(gate3_trigger.state, 53);
  this->sent_ = this->uart_.commands.size();
  this->radar_.control_threshold(&gate3_trigger, 70);
  ASSERT_EQ(this->write_from_(now + STEP_MS, 8), (std::vector<uint16_t>{0x00FF, 0x0072, 0x0076, 0x00FE}));
  const auto &trigger = this->uart_.frames[this->sent_ + 1];
  EXPECT_EQ(trigger[value_pos(3)], 70);
  EXPECT_EQ(trigger[value_pos(4)], 54);
  EXPECT_EQ(this->uart_.frames[this->sent_ + 2][value_pos(3)], 43);
  EXPECT_EQ(gate3_trigger.state, 70);
}
#endif

#ifdef USE_LD2410S_FACTORY_RESET
// The reset writes the firmware 1.1.1 defaults in one session: the parameters and all four threshold sets
TEST_F(LD2410SWriteTest, FactoryResetWritesDefaults) {
  const uint32_t now = this->run_init_(START_FAR_FROM_WRAP);
  ASSERT_EQ(this->uart_.commands, INIT_COMMANDS);
  this->sent_ = this->uart_.commands.size();
  this->radar_.factory_reset();
  ASSERT_EQ(this->write_from_(now + STEP_MS, 16),
            (std::vector<uint16_t>{0x00FF, 0x0070, 0x0072, 0x0074, 0x0076, 0x0078, 0x00FE}));
  const auto &parameters = this->uart_.frames[this->sent_ + 1];
  EXPECT_EQ(parameters[MAX_DISTANCE_VALUE_POS], 12);
  EXPECT_EQ(parameters[NO_DELAY_VALUE_POS], 40);
  const auto &trigger = this->uart_.frames[this->sent_ + 2];
  EXPECT_EQ(trigger[value_pos(0)], 48);
  EXPECT_EQ(trigger[value_pos(15)], 31);
  const auto &check = this->uart_.frames[this->sent_ + 3];
  EXPECT_EQ(check.size(), trigger.size());
  EXPECT_EQ(check[value_pos(0)], 43);
  EXPECT_EQ(check[value_pos(15)], 30);
  EXPECT_EQ(this->uart_.frames[this->sent_ + 4][value_pos(2)], 36);
  const auto &countdown = this->uart_.frames[this->sent_ + 5];
  EXPECT_EQ(countdown[value_pos(1)], 38);
  EXPECT_EQ(countdown[value_pos(15)], 25);
}

TEST_F(LD2410SWriteTest, FactoryResetNeedsFirmware111) {
  this->uart_.firmware[2] = 0;  // 1.1.0
  const uint32_t now = this->run_init_(START_FAR_FROM_WRAP);
  this->sent_ = this->uart_.commands.size();
  this->radar_.factory_reset();
  EXPECT_TRUE(this->write_from_(now + STEP_MS, 6).empty());
}
#endif

#ifdef USE_LD2410S_CALIBRATION
// The scan command carries the factors and the time; nothing is sent while progress frames arrive or
// for 5 s after the 100 % frame
TEST_F(LD2410SWriteTest, CalibrationWaitsForTheScan) {
  const uint32_t now = this->run_init_(START_FAR_FROM_WRAP);
  ASSERT_EQ(this->uart_.commands, INIT_COMMANDS);
  this->sent_ = this->uart_.commands.size();
  this->radar_.set_calibration(2, 1, 30);
  this->radar_.start_calibration();
  ASSERT_EQ(this->write_from_(now + STEP_MS, 6), (std::vector<uint16_t>{0x00FF, 0x0009, 0x00FE}));
  const auto &frame = this->uart_.frames[this->sent_ + 1];
  EXPECT_EQ(std::vector<uint8_t>(frame.begin() + 8, frame.begin() + 14),
            (std::vector<uint8_t>{0x02, 0x00, 0x01, 0x00, 0x1E, 0x00}));
  this->sent_ = this->uart_.commands.size();
  uint32_t at = now + 8 * STEP_MS;
  for (uint8_t progress = 0; progress <= 100; progress += 10, at += 260) {
    this->uart_.queue({0xF4, 0xF3, 0xF2, 0xF1, 0x03, 0x00, 0x03, progress, 0x00, 0xF8, 0xF7, 0xF6, 0xF5});
    this->loop_at_(at);
  }
  // Calibration started a second time while it runs is ignored, and nothing goes out during the settle time
  this->radar_.start_calibration();
  EXPECT_TRUE(this->write_from_(at + 1000, 3).empty());
#ifdef USE_LD2410S_THRESHOLDS
  // The scan changed the thresholds, so they are read again
  EXPECT_EQ(this->write_from_(at + 5300, 9), (std::vector<uint16_t>{0x00FF, 0x0073, 0x0077, 0x00FE}));
#else
  EXPECT_TRUE(this->write_from_(at + 5300, 6).empty());
#endif
}
#endif

#ifdef USE_LD2410S_STANDARD_OUTPUT
TEST_F(LD2410SWriteTest, StandardOutputSwitchesMode) {
  const uint32_t now = this->run_init_(START_FAR_FROM_WRAP);
  ASSERT_EQ(this->uart_.commands, INIT_COMMANDS);
  EXPECT_EQ(this->uart_.frames[INIT_COMMANDS.size() - 2][10], 0);  // init picks minimal output
  this->sent_ = this->uart_.commands.size();
  this->radar_.set_standard_output(true);
  ASSERT_EQ(this->write_from_(now + STEP_MS, 6), (std::vector<uint16_t>{0x00FF, 0x007A, 0x00FE}));
  EXPECT_EQ(this->uart_.frames[this->sent_ + 1][10], 1);
}
#endif

#ifdef USE_LD2410S_CALIBRATION
static void queue_progress(FakeUART &uart, uint8_t progress) {
  uart.queue({0xF4, 0xF3, 0xF2, 0xF1, 0x03, 0x00, 0x03, progress, 0x00, 0xF8, 0xF7, 0xF6, 0xF5});
}

// A second press before the module acknowledged the first scan starts nothing more
TEST_F(LD2410SWriteTest, CalibrationDoublePressRunsOnce) {
  const uint32_t now = this->run_init_(START_FAR_FROM_WRAP);
  this->sent_ = this->uart_.commands.size();
  this->radar_.start_calibration();
  this->write_from_(now + STEP_MS, 1);  // config mode on is sent
  this->radar_.start_calibration();
  ASSERT_EQ(this->write_from_(now + 2 * STEP_MS, 5), (std::vector<uint16_t>{0x00FF, 0x0009, 0x00FE}));
  uint32_t at = now + 8 * STEP_MS;
  for (uint8_t progress = 0; progress <= 100; progress += 50, at += 260) {
    queue_progress(this->uart_, progress);
    this->loop_at_(at);
  }
  this->sent_ = this->uart_.commands.size();
  const auto after = this->write_from_(at + 5300, 12);
  EXPECT_EQ(std::count(after.begin(), after.end(), 0x0009), 0);
}

// A 100 % frame after the scan was handled starts no new scan and blocks nothing
TEST_F(LD2410SWriteTest, LateFullProgressStartsNothing) {
  const uint32_t now = this->run_init_(START_FAR_FROM_WRAP);
  this->sent_ = this->uart_.commands.size();
  queue_progress(this->uart_, 100);
  this->loop_at_(now + STEP_MS);
  EXPECT_TRUE(this->write_from_(now + 2 * STEP_MS, 3).empty());
}
#endif

#if defined(USE_LD2410S_CALIBRATION) && defined(USE_LD2410S_THRESHOLD_NUMBERS) && defined(USE_NUMBER)
// An edit during the scan is refused, so the read after the scan keeps the new thresholds
TEST_F(LD2410SWriteTest, ThresholdEditDuringCalibrationIsRefused) {
  TestNumber gate3_trigger;
  this->radar_.set_threshold_number(Threshold::THRESHOLD_TRIGGER, 3, &gate3_trigger);
  const uint32_t now = this->run_init_(START_FAR_FROM_WRAP);
  this->sent_ = this->uart_.commands.size();
  this->radar_.start_calibration();
  this->write_from_(now + STEP_MS, 6);
  uint32_t at = now + 8 * STEP_MS;
  queue_progress(this->uart_, 10);
  this->loop_at_(at);
  this->radar_.control_threshold(&gate3_trigger, 70);
  EXPECT_EQ(gate3_trigger.state, 53);
  queue_progress(this->uart_, 100);
  this->loop_at_(at += 260);
  this->sent_ = this->uart_.commands.size();
  EXPECT_EQ(this->write_from_(at + 5300, 9), (std::vector<uint16_t>{0x00FF, 0x0073, 0x0077, 0x00FE}));
}
#endif

#if defined(USE_LD2410S_STANDARD_OUTPUT) && defined(USE_SENSOR)
// Each gate's sensor shows the highest energy of the last window in whole dB, on the module's threshold scale
// (20 * log10(raw / 100)); frames in minimal output are not shown
TEST_F(LD2410SWriteTest, StandardFramesPublishEnergyPerWindow) {
  sensor::Sensor gate0, gate15;
  this->radar_.set_energy_sensor(0, &gate0);
  this->radar_.set_energy_sensor(15, &gate15);
  const uint32_t now = this->run_init_(START_FAR_FROM_WRAP);
  auto standard_frame = [](uint32_t gate0, uint32_t others) {
    std::vector<uint8_t> frame = {0xF4, 0xF3, 0xF2, 0xF1, 0x46, 0x00, 0x01, 0x02, 0x64, 0x00, 0x00, 0x00};
    for (uint8_t gate = 0; gate < 16; gate++) {
      const uint32_t value = gate == 0 ? gate0 : others;
      frame.insert(frame.end(), {static_cast<uint8_t>(value), static_cast<uint8_t>(value >> 8),
                                 static_cast<uint8_t>(value >> 16), static_cast<uint8_t>(value >> 24)});
    }
    frame.insert(frame.end(), {0xF8, 0xF7, 0xF6, 0xF5});
    return frame;
  };
  auto frame_at = [&](uint32_t at, uint32_t gate0, uint32_t others) {
    this->uart_.queue(standard_frame(gate0, others));
    this->loop_at_(at);
  };
  frame_at(now + STEP_MS, 100000, 100);
  EXPECT_FALSE(gate0.has_state());  // still minimal output
  this->radar_.set_standard_output(true);
  const uint32_t start = now + 2 * STEP_MS;
  frame_at(start, 100000, 100);
  frame_at(start + 500, 1000, 1000);
  EXPECT_FALSE(gate0.has_state());   // the window is still open
  frame_at(start + 1000, 3162, 10);  // closes the window: highest of each gate
  EXPECT_FLOAT_EQ(gate0.state, 60.0f);
  EXPECT_FLOAT_EQ(gate15.state, 20.0f);
  frame_at(start + 2000, 100, 100);  // the next window only had 3162 (30 dB) and 10 (below 0 dB)
  EXPECT_FLOAT_EQ(gate0.state, 30.0f);
  EXPECT_FLOAT_EQ(gate15.state, 0.0f);
  this->radar_.set_standard_output(false);  // minimal output has no energy
  EXPECT_TRUE(std::isnan(gate0.state));
  EXPECT_TRUE(std::isnan(gate15.state));
}
#endif

#if defined(USE_LD2410S_ENERGY_LIMITS) && defined(USE_SENSOR)
// Limits come from the last 10 valid values: min is the lowest peak, max the highest level held by all 10
TEST_F(LD2410SWriteTest, StandardFramesTrackEnergyLimits) {
  sensor::Sensor low, high;
  this->radar_.set_energy_min_sensor(3, &low);
  this->radar_.set_energy_max_sensor(3, &high);
  uint32_t at = this->run_init_(START_FAR_FROM_WRAP);
  auto frames = [&](int count, uint32_t value) {  // the same raw energy on every gate
    for (int i = 0; i < count; i++) {
      std::vector<uint8_t> frame = {0xF4, 0xF3, 0xF2, 0xF1, 0x46, 0x00, 0x01, 0x02, 0x64, 0x00, 0x00, 0x00};
      for (uint8_t gate = 0; gate < 16; gate++) {
        frame.insert(frame.end(), {static_cast<uint8_t>(value), static_cast<uint8_t>(value >> 8),
                                   static_cast<uint8_t>(value >> 16), static_cast<uint8_t>(value >> 24)});
      }
      frame.insert(frame.end(), {0xF8, 0xF7, 0xF6, 0xF5});
      this->uart_.queue(frame);
      this->loop_at_(at += STEP_MS);
    }
  };
  this->radar_.set_standard_output(true);
  frames(9, 3162);  // 30 dB; the history is not full yet
  EXPECT_TRUE(std::isnan(low.state));
  EXPECT_TRUE(std::isnan(high.state));
  frames(1, 3162);
  EXPECT_FLOAT_EQ(low.state, 30.0f);
  EXPECT_FLOAT_EQ(high.state, 30.0f);
  frames(1, 100000);  // a 60 dB spike: neither limit moves
  EXPECT_FLOAT_EQ(low.state, 30.0f);
  EXPECT_FLOAT_EQ(high.state, 30.0f);
  frames(10, 0);  // a raw 0 is no reading: it does not enter the history
  EXPECT_FLOAT_EQ(low.state, 30.0f);
  EXPECT_FLOAT_EQ(high.state, 30.0f);
  frames(10, 10000);  // 40 dB held for 10 frames raises max
  EXPECT_FLOAT_EQ(low.state, 30.0f);
  EXPECT_FLOAT_EQ(high.state, 40.0f);
  frames(10, 1000);  // a quieter window (20 dB) lowers min
  EXPECT_FLOAT_EQ(low.state, 20.0f);
  EXPECT_FLOAT_EQ(high.state, 40.0f);
  this->radar_.set_standard_output(false);
  EXPECT_TRUE(std::isnan(low.state));
  this->radar_.set_standard_output(true);  // a new measurement
  frames(9, 10000);
  EXPECT_TRUE(std::isnan(high.state));
  frames(1, 10000);
  EXPECT_FLOAT_EQ(low.state, 40.0f);
  EXPECT_FLOAT_EQ(high.state, 40.0f);
}
#endif

}  // namespace esphome::ld2410s::testing
