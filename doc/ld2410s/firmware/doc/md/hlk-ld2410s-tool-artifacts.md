# HLK-LD2410S host tool — what its config and log files reveal

- **Source:** public Google Drive folder <https://drive.google.com/drive/folders/1wC8KC-DaNavNbpeVouZ1HdiBzZ9YrAcg>,
  archive `HLK-LD2410S upper computer.zip` (extracted to [HLK-LD2410S_upper_computer/](../../hlk-tools/HLK-LD2410S_upper_computer/); its tool folders are
  identical to those in [HLK-LD2410S_host_tool/](../../hlk-tools/HLK-LD2410S_host_tool/) and are kept only there), folder
  `HLK-LD2410S上位机工具/HLK-LD2410S_TOOL_1.3.0.1（suitable to 1.1.1 firmware）/`
  ("HLK-LD2410S host computer tool" [translated]). An extracted copy of this v1.3.0.1 tool
  (same `HLK-LD2410S_TOOL.exe`) is in
  [HLK-LD2410S_TOOL_1.3.0.1_English/](../../hlk-tools/HLK-LD2410S_TOOL_1.3.0.1_English/).
- The archive holds a Windows program (`HLK-LD2410S_TOOL.exe` and DLLs, not converted), `appConfig.xml` and about 90
  log files `Log/XenD106L_TOOL_<date>.log` written by the vendor's own test sessions (2023-10 to 2024-08).
- This file is a summary written while analysing them, not a vendor document. Log lines are quoted exactly.

## 1. Firmware versions seen in the logs

`ReadVersion Return:` values, with the number of log lines:

| Version string      | Count |
|---------------------|------:|
| `v0.0.1_32768.0`    | 1     |
| `v0.0.3_32768.0`    | 15    |
| `v0.9.3_32768.0`    | 8     |
| `v1.0.1_32768.0`    | 39    |
| `v1.1.0_32768.0`    | 2     |
| `v1.1.1_32768.0`    | 60    |
| `v1.5.9_0.0`        | 1     |

## 2. Threshold commands change with the firmware

Operations the tool logged, grouped per log file by the firmware version it read
(`RadarOperatorConfig_` prefix removed):

| Firmware            | Threshold operations                                                         |
|---------------------|------------------------------------------------------------------------------|
| v0.9.3, v1.0.1      | `ReadTriggerSensing`, `ReadTriggerSNR`, `ReadHoldSensing`, `ReadHoldSNR` (+ `Write…`) |
| v1.0.1 (some logs), v0.0.x | `ReadTriggerThreshold`, `ReadHoldThreshold` (+ `Write…`)               |
| v1.1.1 (all logs)   | `ReadTriggerThreshold`, `ReadHoldThreshold` (+ `Write…`); some sessions also `WritePrivConfig`, `WriteAppearThreshold`, `WriteMotionThreshold` |

The logs were written by several tool builds over time, so the mixed v1.0.1 rows most likely reflect different tool
versions. On firmware v1.1.1 the tool never reads or writes a separate SNR table.

Example (v1.1.1):

```text
2024/08/02 16:16:25.591 [I]=> ReadVersion Return: v1.1.1_32768.0
2024/08/02 16:16:25.800 [I]=> RadarOperatorConfig_ReadDetectSetting, result: Success
2024/08/02 16:16:25.908 [I]=> RadarOperatorConfig_ReadTriggerThreshold, result: Success
2024/08/02 16:16:26.016 [I]=> RadarOperatorConfig_ReadHoldThreshold, result: Success
```

Example (older firmware):

```text
2024/01/11 16:18:53.790 => RadarOperatorConfig_ReadDetectSetting, result: Success
2024/01/11 16:18:53.809 => RadarOperatorConfig_ReadTriggerSensing, result: Success
2024/01/11 16:18:53.828 => RadarOperatorConfig_ReadTriggerSNR, result: Success
2024/01/11 16:18:53.847 => RadarOperatorConfig_ReadHoldSensing, result: Success
2024/01/11 16:18:53.866 => RadarOperatorConfig_ReadHoldSNR, result: Success
```

`WritePrivConfig`, `WriteAppearThreshold` and `WriteMotionThreshold` are not described in any of the vendor documents.
They are the last three steps of the tool's "Reset" button: `0x0070` with seven undocumented parameters, `0x0074` and a
second `0x0076`, with fixed values ([../../../hlk-tool/HLK-LD2410S-tool-analysis.md §6.4](../../../hlk-tool/HLK-LD2410S-tool-analysis.md#64-reset)).

## 3. Other observations

- The tool logs `protocol version = 3, send_recv buffer size = 128` after entering configuration mode.
- Entering configuration mode sometimes fails once with `CRadarProtocolDevice::OpenCmdMode: CMDID(0x00FF) failed
  with:A002` and works on the next try.
- The tool does not log the commands `0x0009` and `0x007A` by name. Calibrations show up as `process=<n>` lines
  (the calibration progress the tool reads; 546 in the logs of the 1.3.0.1 copy in `HLK-LD2410S_host_tool/`, none in
  the v1.2.0.15 copies), and every `Start Realtime data show.` line is a `0x007A` = 1 (standard report)
  ([../../../hlk-tool/HLK-LD2410S-tool-analysis.md §6.5, §6.6](../../../hlk-tool/HLK-LD2410S-tool-analysis.md#65-gen-threshold-calibration)).
- "XenD106L" in the log names is Iclegend's ICL1112-based presence detection product; the Hi-Link tool is a rebranded
  "ICL_XenD106L_Tool" ([iclegend-product-brochure-2026.10.md](../../../hardware/radar/md/iclegend-product-brochure-2026.10.md)).

## 4. `appConfig.xml`

The tool's saved settings from an older tool build (`HLK-LD2410S_TOOL(v1.2.0.15_20231018_1)` in the paths). It stores
gates 0–7 as `TriggerSensing` / `HoldSensing` and gates 8–15 as `TriggerSNR` / `HoldSNR`, matching the old split
described in the user manual V1.2:

| Setting                    | Value |
|----------------------------|-------|
| `RangeResolution`          | 0.70  |
| `DetectRangeMin`           | 0.00  |
| `DetectRangeMax`           | 8.40  |
| `ResponseFreq`             | 0.5   |
| `StateReportFreq`          | 4.0   |
| `RangeReportFreq`          | 0.5   |
| `ObjectDisappearReportTime`| 40    |
| `Gate0..7TriggerSensing`   | 34, 33, 36, 34, 32, 31, 31, 31 |
| `Gate8..15TriggerSNR`      | 11 (all) |
| `Gate0..7HoldSensing`      | 32, 31, 36, 33, 32, 28, 28, 28 |
| `Gate8..15HoldSNR`         | 10 (all) |

These are values someone saved in the tool, not documented factory defaults.
