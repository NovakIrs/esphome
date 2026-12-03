# Rd-03L_V2 - Reliability Test Report (2026.04.10)

| | |
|---|---|
| Vendor | Shenzhen Ai-Thinker Technology Co., Ltd. (published on its documentation server); the report form carries the logo "B&T 博安通" on every page |
| Title (as printed) | Reliability Test Report |
| Version (as printed) | Form Number: B&T-QR-QA-139, Version: B1, Retention Period: 3 Years |
| Date (as printed) | Test Date: 2025.04.17-2025.04.28 (file name date 2026-04-10) |
| Copyright (as printed) | none printed |
| Source file | [Rd-03L_V2_Reliability_Test_Report-en-2026.04.10.pdf](../raw/Rd-03L_V2_Reliability_Test_Report-en-2026.04.10.pdf) (11 pages) |
| Downloaded | 2026-12-03 from <https://aithinker-static.oss-cn-shenzhen.aliyuncs.com/docs/Public%20Document%20Center/Radar/rd-03/Rd-03L_V2/Reliability/Rd-03L_V2%20Reliability-20260410.pdf> |
| File sha256 | `d6a8e59cd87bb0c9794f64e3fa7b0b118f11030292e635ad7d5ded4cb75d9208` |
| Content of this file | Environmental reliability tests of the Rd-03L_V2 (ICL1112-based radar module): storage, operation, power cycling, damp heat and thermal shock, 6 samples each, all PASS |

Converted to Markdown from the vendor PDF; content unchanged except formatting. The B&T logo in the page header and
the form-number footer on every page were removed. Lines starting with "> Note (converter):" were added by the
converter and are not part of the vendor document.

> Note (converter): the "Test Data" cells contain screenshots of a Windows radar test tool (six instances, one per
> sample, each with a distance/energy plot and a red time plot). At the size printed in the PDF, the tool text is not
> readable; the screenshots only show that each sample was running. The temperature profile charts are partly vector
> drawing in the PDF: where the extracted image lacks the axis labels, the caption lists the labels printed on the
> page.

## Contents

- [Cover](#cover)
- [1. Inspection Standard](#1-inspection-standard)
- [2. Test Items](#2-test-items)
- [3. Test Preparation](#3-test-preparation)
- [4. Low Temperature Storage Test](#4-low-temperature-storage-test)
- [5. High Temperature Storage Test](#5-high-temperature-storage-test)
- [6. Low Temperature Operation Test](#6-low-temperature-operation-test)
- [7. High Temperature Operation Test](#7-high-temperature-operation-test)
- [8. AC Power On/Off Test with Temperature](#8-ac-power-onoff-test-with-temperature)
- [9. Alternating Hot and Humid Test](#9-alternating-hot-and-humid-test)
- [10. Thermal Shock Test](#10-thermal-shock-test)

## Cover

| | |
|---|---|
| Product Name: | Radar Series |
| Product Model: | Rd-03L_V2 |
| Test Date: | 2025.04.17-2025.04.28 |
| Tested by: | Dong Wenchao |
| Reviewed by: | An Sanchao |

## 1. Inspection Standard

| No. | Process Name | Inspection Item | Inspection Equipment | Sampling Level (Refer to GB/T 2828.1-2012) | Acceptable Quality Level: CR (Critical Defect) | MA (Major Defect) | MI (Minor Defect) |
|---|---|---|---|---|---|---|---|
| 1 | Reliability test | High/low temperature storage; high/room/low temperature power on/off; high/low temperature operation; alternating hot and humid; thermal shock | Constant temperature and humidity chamber | Normal single sampling, special inspection S-1 | 0 accept, 1 reject | 0 accept, 1 reject | 0 accept, 1 reject |

> Note (converter): in the PDF, "0 accept, 1 reject" is one merged cell under all three defect classes.

## 2. Test Items

| No. | Item | Test Conditions |
|---|---|---|
| 1 | Low temperature storage test | Test conditions: -40℃<br>Test duration: 8h<br>After a 1-hour soak at -40℃, perform a cold start test. |
| 2 | High temperature storage test | Test conditions: 100℃ + 93% RH<br>Test duration: 8h<br>After restoring to 85℃ and a 1-hour soak, perform a hot start test. |
| 3 | Low temperature operation test | Test conditions: -40℃<br>Test duration: 24h |
| 4 | High temperature operation test | Test conditions: 85℃ + 93% RH<br>Test duration: 24h |
| 5 | AC power on/off test with temperature | A) Temperature: -40℃<br>B) Temperature: 25℃ + 93% RH<br>C) Temperature: 85℃ + 93% RH<br>Cycle each condition 200 times, with 30s ON and 30s OFF |
| 6 | Alternating hot and humid test | A) Operate at 85℃ + 93% RH for 4h;<br>B) Operate at 25℃ + 93% RH for 4h;<br>Cycle steps A and B for a total of 2 cycles. |
| 7 | Thermal shock test | Test conditions: -40℃–100℃ + 93% RH, soak for 30min at each temperature<br>Temperature transition time: 50min for heating, 2h for cooling.<br>Test duration: 5 cycles |

## 3. Test Preparation

| No. | Item | Image/Attachment |
|---|---|---|
| 1 | Reliability documentation | Embedded Word file icon: "Rd-03L 模组 可靠性测试说明20231226.docx" ("Rd-03L module reliability test description 20231226.docx") |
| 2 | Test equipment | Figure 1 |
| 3 | Sample placement | Figure 2 |
| 4 | Test reason | New product reliability test (96010063) |

> Note (converter): the attached .docx is not part of the PDF.

![Test equipment](img/rd-03l-v2-reliability-test-report/Rd-03L_V2_Reliability_Test_Report-en-2026.04.10.pdf-2-0.png)

*Figure 1. Test equipment: a constant temperature and humidity chamber.*

![Sample placement](img/rd-03l-v2-reliability-test-report/Rd-03L_V2_Reliability_Test_Report-en-2026.04.10.pdf-2-1.png)

*Figure 2. Sample placement: six Rd-03L_V2 samples with wiring on a shelf inside the chamber.*

## 4. Low Temperature Storage Test

**Test Conditions:** Power-off test. Store the product at -40℃ for 8h, then perform a cold start test.

**Test Profile:** (red = Is Power Off, blue = Is Power On)

![Low temperature storage profile](img/rd-03l-v2-reliability-test-report/Rd-03L_V2_Reliability_Test_Report-en-2026.04.10.pdf-3-0.png)

*Figure 3. Low temperature storage profile: 25°C down to -40°C in 65 mins (power off), 8 hrs at -40°C (power off),
back to 25°C in 35 mins, then power on at 25°C.*

**Test Criteria:**

1. During the cold start test, the module functions normally. The waveforms and distance on the interface are
   changing, indicating the radar is working properly. Therefore, the module function is considered to be functional.
2. After the test, the product shows no visible damage such as shrinkage, peeling, or discoloration.

| Sample Quantity | Test Data | Test Results |
|---|---|---|
| 6PCS | Figure 4 | PASS |

![Low temperature storage test data](img/rd-03l-v2-reliability-test-report/Rd-03L_V2_Reliability_Test_Report-en-2026.04.10.pdf-4-0.png)

*Figure 4. Low temperature storage test data: test tool screenshots of the six samples.*

## 5. High Temperature Storage Test

**Test Conditions:** Power-off test. Store the product at 100℃ + 93% RH for 8h, then restore it to 85℃ + 93% RH
for a 1-hour soak, and perform a hot start test.

**Test Profile:** (red = Is Power Off, blue = Is Power On)

![High temperature storage profile](img/rd-03l-v2-reliability-test-report/Rd-03L_V2_Reliability_Test_Report-en-2026.04.10.pdf-4-1.png)

*Figure 5. High temperature storage profile (axis labels on the page: 100°C, 85°C, 25°C, 0°C; intervals 45mins, 8h,
15mins, 1hr, 30mins): 25°C up to 100°C in 45 mins, 8 h at 100°C, down to 85°C in 15 mins, 1 hr at 85°C (all power
off), then down to 25°C in 30 mins and power on.*

**Test Criteria:**

1. During the hot start test, the module functions normally. The waveforms and distance on the interface are
   changing, indicating the radar is working properly. Therefore, the module function is considered to be functional.
2. After the test, the product shows no visible damage such as shrinkage, peeling, or discoloration.

| Sample Quantity | Test Data | Test Results |
|---|---|---|
| 6PCS | Figure 6 | PASS |

![High temperature storage test data](img/rd-03l-v2-reliability-test-report/Rd-03L_V2_Reliability_Test_Report-en-2026.04.10.pdf-5-0.png)

*Figure 6. High temperature storage test data: test tool screenshots of the six samples.*

## 6. Low Temperature Operation Test

**Test Conditions:** Power-on test. Operate at -40℃ for 24h.

**Test Profile:** (red = Is Power Off, blue = Is Power On)

![Low temperature operation profile](img/rd-03l-v2-reliability-test-report/Rd-03L_V2_Reliability_Test_Report-en-2026.04.10.pdf-5-1.png)

*Figure 7. Low temperature operation profile (axis labels on the page: 25°C, 0°C, -40°C; intervals 60mins, 24h):
25°C down to -40°C in 60 mins (power off), 24 h at -40°C powered on, then power off.*

**Test Criteria:**

1. After connecting the module, the waveforms and distance on the interface are changing, thus the module function
   is considered to be functional.
2. After the test, the product shows no visible damage such as shrinkage, peeling, or discoloration.

| Sample Quantity | Test Data | Test Results |
|---|---|---|
| 6PCS | Figure 8 | PASS |

![Low temperature operation test data](img/rd-03l-v2-reliability-test-report/Rd-03L_V2_Reliability_Test_Report-en-2026.04.10.pdf-6-0.png)

*Figure 8. Low temperature operation test data: test tool screenshots of the six samples.*

## 7. High Temperature Operation Test

**Test Conditions:** Power-on test. Operate at 85℃ + 93% RH for 24h.

**Test Profile:** (red = Is Power Off, blue = Is Power On)

![High temperature operation profile](img/rd-03l-v2-reliability-test-report/Rd-03L_V2_Reliability_Test_Report-en-2026.04.10.pdf-6-1.png)

*Figure 9. High temperature operation profile (axis labels on the page: 85°C, 25°C, 0°C; intervals 60mins, 24h):
25°C up to 85°C in 60 mins (power off), 24 h at 85°C powered on, then power off and cool down.*

**Test Criteria:**

1. After connecting the module, the waveforms and distance on the interface are changing, indicating the radar is
   working properly. Therefore, the module function is considered to be functional.
2. After the test, the product shows no visible damage such as shrinkage, peeling, or discoloration.

| Sample Quantity | Test Data | Test Results |
|---|---|---|
| 6PCS | Figure 10 | PASS |

![High temperature operation test data](img/rd-03l-v2-reliability-test-report/Rd-03L_V2_Reliability_Test_Report-en-2026.04.10.pdf-7-0.png)

*Figure 10. High temperature operation test data: test tool screenshots of the six samples.*

## 8. AC Power On/Off Test with Temperature

**Test Conditions:**

1. Power on: 30s; power off: 30s.
2. Temperature: -40℃, 25℃ + 93% RH, 85℃ + 93% RH.
3. Cycle: Each test condition cycles 200 times.

**Test Profile:** (red = Is Power Off, blue = Is Power On)

![Power on/off profile](img/rd-03l-v2-reliability-test-report/Rd-03L_V2_Reliability_Test_Report-en-2026.04.10.pdf-7-1.png)

*Figure 11. Power on/off profile (labels on the page: Voltage, 1 cycle, Power on 0.5min, Power off 0.5min, "Power on
for function test"): one cycle is 0.5 min on and 0.5 min off; after the cycles the module is powered on for the
function test.*

**Test Criteria:**

1. After connecting the module, the waveforms and distance on the interface are changing, indicating the radar is
   working properly. Therefore, the module function is considered to be functional.
2. After the test, the product shows no visible damage such as shrinkage, peeling, or discoloration.

| Item | Sample Quantity | Test Data | Test Results |
|---|---|---|---|
| Power on/off at room temperature | 6PCS | Figure 12 | PASS |
| Power on/off at low temperature | 6PCS | Figure 13 | PASS |
| Power on/off at high temperature | 6PCS | Figure 14 | PASS |

![Power on/off at room temperature](img/rd-03l-v2-reliability-test-report/Rd-03L_V2_Reliability_Test_Report-en-2026.04.10.pdf-8-0.png)

*Figure 12. Power on/off at room temperature: test tool screenshots of the six samples.*

![Power on/off at low temperature](img/rd-03l-v2-reliability-test-report/Rd-03L_V2_Reliability_Test_Report-en-2026.04.10.pdf-8-1.png)

*Figure 13. Power on/off at low temperature: test tool screenshots of the six samples.*

![Power on/off at high temperature](img/rd-03l-v2-reliability-test-report/Rd-03L_V2_Reliability_Test_Report-en-2026.04.10.pdf-8-2.png)

*Figure 14. Power on/off at high temperature: test tool screenshots of the six samples.*

## 9. Alternating Hot and Humid Test

**Test Conditions:**

1. Operate at 85℃ + 93% RH for 4h;
2. Operate at 25℃ + 93% RH for 4h;

Cycle step 1 and step 2, a total of 2 cycles.

**Test Profile:** (red = Is Power Off, blue = Is Power On)

![Alternating hot and humid profile](img/rd-03l-v2-reliability-test-report/Rd-03L_V2_Reliability_Test_Report-en-2026.04.10.pdf-9-0.png)

*Figure 15. Alternating hot and humid profile (axis labels on the page: Temp. 100°C, 85°C, 25°C, 0°C; R.H 93%, 50%):
25°C/50% RH up to 85°C/93% RH in 30 mins (power off); one cycle = 4 hrs at 85°C, 1 hr down to 25°C, 4 hrs at 25°C,
30 mins up to 85°C (powered on, 93% RH); at the end 1 hr down to 25°C and 50% RH.*

**Test Criteria:**

1. After connecting the module, the waveforms and distance on the interface are changing, indicating the radar is
   working properly. Therefore, the module function is considered to be functional.
2. After the test, the product shows no visible damage such as shrinkage, peeling, or discoloration.

| Sample Quantity | Test Data | Test Results |
|---|---|---|
| 6PCS | Figure 16 | PASS |

![Alternating hot and humid test data](img/rd-03l-v2-reliability-test-report/Rd-03L_V2_Reliability_Test_Report-en-2026.04.10.pdf-9-1.png)

*Figure 16. Alternating hot and humid test data: test tool screenshots of the six samples.*

## 10. Thermal Shock Test

**Test Conditions:**

Power-off test. Temperature cycling between -40–100℃ + 93% RH, with a heating time of 50min and a cooling time of 2h.
Each stage is held for 30min, for a total of 5 cycles.

**Test Profile:**

![Thermal shock profile](img/rd-03l-v2-reliability-test-report/Rd-03L_V2_Reliability_Test_Report-en-2026.04.10.pdf-10-0.png)

*Figure 17. Thermal shock profile (red = Is Power Off, blue = Is Power On): 25°C up to 100°C in 30m, 30m at 100°C,
2h down to -40°C, 30m at -40°C, 50m up to 100°C (1 cycle), repeat 5 cycles; at the end 30m up to 25°C and 1 hr
powered on.*

**Test Criteria:**

1. After connecting the module, the waveforms and distance on the interface are changing, indicating the radar is
   working properly. Therefore, the module function is considered to be functional.
2. After the test, the product shows no visible damage such as shrinkage, peeling, or discoloration.

| Sample Quantity | Test Data | Test Results |
|---|---|---|
| 6PCS | Figure 18 | PASS |

![Thermal shock test data](img/rd-03l-v2-reliability-test-report/Rd-03L_V2_Reliability_Test_Report-en-2026.04.10.pdf-10-1.png)

*Figure 18. Thermal shock test data: test tool screenshots of the six samples.*
