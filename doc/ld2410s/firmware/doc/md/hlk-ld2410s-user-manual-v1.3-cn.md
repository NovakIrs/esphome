# HLK-LD2410S Low-Power Human Presence Sensing Module — User manual (V1.3, Chinese edition): differences

| | |
| --- | --- |
| Title (as printed) | HLK-LD2410S 低功耗人体存在感应模组用户手册 (HLK-LD2410S low-power human presence sensing module user manual) |
| Vendor | 深圳市海凌科电子有限公司 (Shenzhen Hi-Link Electronic Co., Ltd.) |
| Version (as printed) | V1.3 |
| Revised date (as printed) | 2023-11-29 |
| Copyright (as printed) | 版权所有@深圳市海凌科电子有限公司 (Copyright @ Shenzhen Hi-Link Electronic Co., Ltd.) |
| Source file name | `HLK-LD2410S历史版本资料/HLK-LD2410S-用户手册-V1.3.pdf` (27 PDF pages: cover, 2 pages of table of contents, 23 numbered pages and the "Important statement" page, printed as page 24) inside the archive `HLK-LD2410S历史版本资料.zip` ("HLK-LD2410S historical version material"); stored as [HLK-LD2410S-用户手册-V1.3.pdf](../raw/HLK-LD2410S-用户手册-V1.3.pdf) |
| Downloaded | 2026-11-29 from <https://h.hlktech.com/download/HLK-LD2410S-24G/2/> |
| Archive sha256 | `82cb83756d2b46e08a3ccad831fad016bb2769ec4a709e6bf8b628e9402cc60b` (`HLK-LD2410S历史版本资料.zip`, listed in [SHA256SUMS-hlktech.com-2026-11-29](../../hlk-tools/SHA256SUMS-hlktech.com-2026-11-29)) |
| File sha256 | `6d94485165a54a8307e9de95e365ea0e18c1c55ef7930740449529d3793e11da` |

This is **not a full translation**. It records what edition and firmware the Chinese V1.3 manual describes, and every
content difference against:

- the English user manual (file named V1.3, printed V1.2, 2023-10-31), converted in
  [hlk-ld2410s-user-manual-v1.3.md](hlk-ld2410s-user-manual-v1.3.md), called **EN** below;
- the Chinese user manual V1.04 (2024-8-23), converted in
  [hlk-ld2410s-user-manual-v1.04-cn.md](hlk-ld2410s-user-manual-v1.04-cn.md), called **V1.04** below.

The Chinese V1.3 is called **CN 1.3**. Chinese quotes are from the PDF text layer; the English next to them is the
converter's translation [translated]. Page references are "p. N" = the printed page number ("第 N 页"); the PDF page is
N + 3 (PDF page 1 is the cover, PDF pages 2-3 the table of contents). Terminology follows the V1.04 conversion
(上位机 = host computer, 上位机工具 = host tool, 距离门 = distance gate, 触发门限 = trigger threshold, 保持门限 = hold
threshold, 信噪比 = SNR, 无人上报时间 = no-one reporting time). Uncertain translations are marked [uncertain].

## Table of contents

- [1. What this edition describes](#1-what-this-edition-describes)
- [2. Structure compared](#2-structure-compared)
- [3. Differences by section](#3-differences-by-section)
  - [3.1. Cover, table of contents, page footers](#31-cover-table-of-contents-page-footers)
  - [3.2. Section 1 (overview)](#32-section-1-overview)
  - [3.3. Section 2 (system description, power consumption)](#33-section-2-system-description-power-consumption)
  - [3.4. Section 3 (hardware)](#34-section-3-hardware)
  - [3.5. Section 4 (software, host tool)](#35-section-4-software-host-tool)
  - [3.6. Section 5 (communication protocol)](#36-section-5-communication-protocol)
  - [3.7. Sections 6-9 (installation, dimensions, precautions)](#37-sections-6-9-installation-dimensions-precautions)
  - [3.8. Section 10 (version history)](#38-section-10-version-history)
  - [3.9. Important statement and contact page](#39-important-statement-and-contact-page)
- [4. Figures compared](#4-figures-compared)
- [5. Summary](#5-summary)

## 1. What this edition describes

- **Edition.** Cover (PDF page 1): "版本：V1.3 修改日期：2023-11-29" ("Version: V1.3, revised date: 2023-11-29"). This
  is the real V1.3 edition: its version history (p. 23) ends with "1.3 2023/11/29 修改运动距离说明" ("1.3, 2023/11/29,
  modified the motion distance description"). The English file is named V1.3 but is the V1.2 text (2023-10-31) plus
  extra sections (see [section 2](#2-structure-compared)).
- **Firmware and protocol.** CN 1.3 describes the **old firmware protocol** (the same one as EN): trigger/hold
  thresholds for distance gates 0-7 (commands 0x7200/0x7300), separate trigger/hold SNR values for gates 8-15
  (0x7400/0x7500), general parameters 0x7000/0x7100, and a single report frame with state + distance + 34 reserved
  bytes. It has no automatic threshold command, no output-mode switch and no energy frames.
- **Tool screenshots.** All host tool screenshots are HLK-LD2410S_TOOL v1.2.0.15 connected to a sensor showing
  "Version: v1.1.0", except the three power screenshots, which show tool v1.2.0.14 and "Version: v0.9.3". These are the
  same image files as in EN. By the tool notice ([hlk-ld2410s-tool-notice-cn.md](hlk-ld2410s-tool-notice-cn.md)), tool
  v1.2.0.15 is for firmware 1.1.0 and 1.0.1. Nothing in CN 1.3 describes firmware 1.1.1 or tool v1.3.0.1.
- **Position between the other two.** By date CN 1.3 (2023-11-29) follows EN's V1.2 (2023-10-31). V1.04 (2024-8-23)
  renumbered the history (V1.04's "1.02, 2023/12/8" merges the V1.2 and V1.3 changes; see
  [section 3.8](#38-section-10-version-history)) and describes firmware 1.1.1 with tool v1.3.0.1.

## 2. Structure compared

| CN 1.3 (printed section, page) | EN (section) | V1.04 (section) |
| --- | --- | --- |
| 1 HLK-LD2410S概述 (overview), p. 1 | 1 | 1 |
| 2 系统描述 (system description), p. 2-3 | 2 | 2 |
| 3 / 3.1 硬件说明 / 硬件 LD2410S (hardware), p. 4 | 3 / 3.1 | 3 / 3.1 |
| 4 软件说明 (software), 4.1 固件配置 (firmware configuration), p. 5 | 4, 4.1 | 4, 4.1 |
| 4.2 上位机工具说明 (host tool description), p. 6 | 4.2 | 4.2 |
| 4.3 参数查看/设置 (view/set parameters), p. 7-8 | 4.3 | 4.3 |
| — (no such section) | 4.4 Parameter configuration operations | 4.4 |
| — (no such section) | 4.5 Generate an automatic threshold | 4.5 |
| 4.4 目标信息 (target information), p. 8-10 | 4.6 | 4.6 |
| 4.5 更新固件 (update firmware), p. 10 | 4.7 | 4.7 |
| — | 5 Installation and testing range (duplicate) | — |
| — | 6 Mechanical dimensions (duplicate) | — |
| 5 通信协议 (communication protocol), p. 11-18; heading 5.1 missing, 5.2, 5.3, 5.3.1-5.3.11 | 7, 7.1, 7.2, 7.3, 7.3.1-7.3.11 | — (no protocol chapter) |
| 6 安装与探测范围 (installation and detection range), p. 19 | 8 | 5 |
| 7 机械尺寸 (mechanical dimensions), p. 20 | 9 | 6 |
| 8 安装说明 (installation instructions), p. 21 | 10 | 7 |
| 9 注意事项 (precautions), p. 22 | 11 | 8 |
| 10 版本历史 (version history), p. 23 | 12 | 9 |
| 重要声明 (important statement), p. 24 | Statement | Important statement |
| — | Technical support and contact way | — |

The CN 1.3 printed table of contents matches its body, except that it has no entry 5.1 (the body has no 5.1 heading
either, see [section 3.6](#36-section-5-communication-protocol)). The EN printed table of contents has the CN 1.3
layout (4.4 "Target information", 4.5 "Update the firmware", no 4.6/4.7), which does not match the EN body; EN's body
looks like CN 1.3 with sections 4.4-4.5 and the duplicate sections 5-6 added [inference].

## 3. Differences by section

### 3.1. Cover, table of contents, page footers

- **Cover** (PDF page 1): same cover layout and module photo as V1.04 (identical image), printed "版本：V1.3 修改日期：
  2023-11-29"; V1.04 prints "V1.04, 2024-8-23", EN "V1.2, 2023-10-31".
- **Page count in the footer.** p. 1 says "第 1 页 共 27 页" ("page 1 of 27"); p. 2 to p. 23 say "共 23 页" ("of 23");
  the "Important statement" page says "第 24 页 共 23 页" ("page 24 of 23"). EN says "32 pages in total"; V1.04 says
  "共 17 页" consistently.
- **Table of contents** (PDF pages 2-3) lists 5.2 上报数据格式 (format of reported data, p. 11) right after 5 通信协议
  (p. 11), with no 5.1 entry; 重要声明 (important statement) is listed on p. 24.

### 3.2. Section 1 (overview)

- **Moving-target maximum distance, swapped between paragraph and feature list.**
  - CN 1.3 overview paragraph (p. 1): "HLK-LD2410S对运动人体的最远感应距离为 8 m" ("the farthest sensing distance of
    HLK-LD2410S for a moving human body is 8 m"). EN says **10 m** here; V1.04 says 8 m.
  - CN 1.3 feature list (p. 1): "运动人体感应最远距离 10 m" ("farthest sensing distance for a moving human body 10 m").
    EN says **8 m** here; V1.04 says **8 m**.
  - So CN 1.3 has 8 m / 10 m, EN 10 m / 8 m, V1.04 8 m / 8 m. The CN 1.3 history entry "修改运动距离说明" ("modified the
    motion distance description") refers to this change [inference].
- **Online upgrade feature.** CN 1.3: "支持 IAP 在线升级" ("supports IAP online upgrade"), as in V1.04; EN prints
  "Support API online upgrades" (EN typo, not a content difference).
- The rest of section 1 (application areas, other features, the incomplete sentence about thresholds and reporting
  frequencies) has the same content in all three.

### 3.3. Section 2 (system description, power consumption)

- **Table 2-1** (p. 2) is the same in CN 1.3, EN and V1.04: 24-24.25 GHz, 0.25 GHz bandwidth, 10 dBm EIRP, 3.0/3.3/3.6
  V, 20 × 20 mm², -40-85 °C, detection range 10 m moving / 4 m stationary (wall mounted at 1.5 m), average current
  0.04/0.12/0.6 mA "办公场景" ("office scene"), data refresh period 1/40/60 s "可配置" ("configurable"). CN 1.3 has the
  same typo "数据刷周期" (a character missing from "数据刷新周期", "data refresh period") as V1.04.
- **Power consumption of each parameter setting** ("各个参数设置的功耗", p. 2-3): CN 1.3 has the same three tool +
  power-meter screenshots as EN (tool v1.2.0.14, "Version: v0.9.3"), captioned "中等刷新率功耗:平均 349uA" ("medium
  refresh rate power consumption: average 349 uA"), "最高刷新率功耗：平均 446uA" ("highest refresh rate: average
  446 uA"), "最低刷新率功耗：平均 45uA" ("lowest refresh rate: average 45 uA"). V1.04 replaces them with a 12-row table
  of measured currents (68-644 uA) for different maximum distances and reporting frequencies.

### 3.4. Section 3 (hardware)

- **Tables 3-1 and 3-2** (p. 4): same content in all three. CN 1.3 labels the J2 pins "J2Pin1"-"J2Pin5", as V1.04;
  EN prints "J1Pin1"-"J1Pin5" in Table 3-2 (EN typo).
- **Figure 3-1**: the front photo is the same image in all three; the back photo (b) in CN 1.3 is the same image as in
  V1.04 and a different image file from EN (EN shows the same view; differences in the photo were not examined).

### 3.5. Section 4 (software, host tool)

- **Introduction** (p. 5): "用户也可以使用电池板供电" ("the user can also power it from a battery board"). EN translates
  电池板 as "panel"; same content. V1.04 same.
- **4.1 Step 3** (p. 5): CN 1.3 is a complete sentence ("…然后点击“打开串口”（或相同功能）按钮即可在工具界面的输出端查看当前
  传感器的检测结果", "…then click the 'Open serial port' (or equivalent) button to see the current detection result in
  the tool's output area"). In EN the sentence is split into a fragment; same content. V1.04 same.
- **4.2** (p. 6-7): same text as EN and V1.04 (default SN 12345678, three zones). The figures are the EN figures (tool
  v1.2.0.15, firmware v1.1.0, see [section 4](#4-figures-compared)); V1.04 shows tool v1.3.0.1, firmware v1.1.1.
- **4.3 Table 4-2** (p. 8), "上位机工具界面的参数解释" ("explanation of the host tool parameters"). CN 1.3 has 10 rows:

  | Parameter (CN 1.3) | Range CN 1.3 | Range EN | Range V1.04 |
  | --- | --- | --- | --- |
  | 最小检测距离 (minimum detection distance) | **0~11.20 m** | 0~8.4 m | 0~8.4 m |
  | 最大检测距离 (maximum detection distance) | **0~11.20 m** | 0~8.4 m | 0~8.4 m |
  | 状态上报频率 (status reporting frequency) | 0.5~8 Hz | 0.5~8 Hz | 0.5~8 Hz |
  | 距离上报频率 (distance reporting frequency) | 0.5~8 Hz | 0.5~8 Hz | 0.5~8 Hz |
  | 响应速度 (response speed) | 正常/快速 (normal/fast) | Normal/Fast | Normal/Fast |
  | 无人上报时间 (no-one reporting time) | **0~120 s** | 10~120 s | 10~120 s |
  | 触发门限 (trigger threshold) | 10~95 dB, "0~7 个距离门" (gates 0~7) | 10~95 dB, gates 0-7 | 10~95 dB, gates 0~15 |
  | 触发信噪比门限 (trigger SNR threshold) | **5~63 dB, "8~15 距离门" (gates 8~15)** | not listed | not listed (no SNR) |
  | 保持门限 (hold threshold) | 10~95 dB, gates 0~7 | 10~95 dB, gates 0-7 | 10~95 dB, gates 0~15 |
  | 保持信噪比门限 (hold SNR threshold) | **5~63 dB, gates 8~15** | not listed | not listed (no SNR) |

  The SNR rows read: "无人到有人状态时 8~15 距离门的信噪比相对门限" ("relative SNR threshold of gates 8~15 for the change
  from no-one to someone") and "检测人体微动和保持有人状态时 8~15 距离门的信噪比相对门限" ("relative SNR threshold of
  gates 8~15 for detecting human micro-motion and keeping the someone state"). CN 1.3's 0~11.20 m matches the 11.20 shown
  in the Figure 4-2(b) screenshot (16 gates × 0.7 m); EN's and V1.04's 0~8.4 m do not.
  The response speed function reads "传感器检测区域内无人到有人的反应速度" ("reaction speed from no-one to someone in the
  detection area"), as in V1.04.
- **4.3 "Reset" button** (p. 7): "点击“重置”按钮，上位机工具会将默认参数发送给传感器" ("click 'Reset'; the host tool sends
  the default parameters to the sensor"). Same as EN 4.3 and V1.04 4.3. CN 1.3 has no second, conflicting "Reset"
  description, because it has no section "Parameter configuration operations".
- **No "Parameter configuration operations" section and no "Generate automatic threshold" section.** EN 4.4/4.5 and
  V1.04 4.4/4.5 describe "Read/Write sensor settings", "Reset", "Save current configuration" (to appConfig.xml) and the
  automatic threshold window (trigger/hold generation coefficients, scan time). None of this is in CN 1.3, and its tool
  screenshots have no "Generate automatic thresholds" or "Save current configuration" buttons.
- **4.4 Target information** (p. 8-10; EN 4.6, V1.04 4.6):
  - Zones: "可以划分为四个区域 … a 目标结果显示区；b 功能按钮区；c 实时数据显示区；d 数据保存操作区" ("can be divided into
    four zones: a target result display zone; b function button zone; c real-time data display zone; d data saving
    operation zone"). Four zones, consistent with the figure and Table 4-3. EN and V1.04 say "four" but list five
    (adding "real-time energy value display" and splitting distance/state).
  - Figure reference: text says "如图 4-4 所示" and the caption is "图 4-4 上位机“目标信息”页面" ("Figure 4-4 host
    'Target information' page"), consistent. EN and V1.04 cite 4-4 but caption it 4-5.
  - **Table 4-3** (p. 9) has zones a-d only: a = 彩灯图标 (coloured lamp icon) and 目标信息文本框 (target information text
    box), b = 回放/停止 and 开始/停止 toggle buttons, c = "距离 VS 时间" ("Distance VS time") chart, d = 保存数据 (save
    data). It has **no "power vs distance gate" (energy per gate) row**, which EN has (with an empty zone cell) and V1.04
    has as zone c. The text box description is "显示有无人体目标及其运动状态，和人体与传感器间的直线距离（米）" ("shows
    whether there is a human target and its motion state, and the straight-line distance (m)"); V1.04 adds "the
    estimated average working current (mA)".
  - Lamp colours (all three): green no one, red someone, blue someone present and stationary ("蓝色表示有人且人体处于静止
    状态").
  - Step lists (p. 9-10): same steps as EN and V1.04. CN 1.3 introduces each list with a sentence ("使用上位机工具查看…的
    步骤如下", "the steps to view … with the host tool are") instead of EN's/V1.04's bold sub-headings. "Save data" step 2
    says "d 区保存数据的功能控件" ("the data saving controls in zone d"), which is consistent in CN 1.3 (zone d = save
    data); in V1.04 the same "zone d" wording conflicts with its zone e.
- **4.5 Update firmware** (p. 10; EN 4.7, V1.04 4.7): same four steps and closing sentence. The button is "烧录"
  ("flash", EN "Burn"). Figure "图 4-5 上位机固件升级页面" ("Figure 4-5 host firmware upgrade page") is the EN image
  (tool v1.2.0.15, "bin文件大小：47672 byte", "校验和：0x004377ed", "下载进度：18.53%"); the text reference "图 4-5" matches
  the caption. V1.04 shows tool v1.3.0.1 with 50800 bytes, 0x00489bed, 27.72% (captioned 4-6). See also
  [hlk-ld2410s-firmware-update-cn.md](hlk-ld2410s-firmware-update-cn.md).

### 3.6. Section 5 (communication protocol)

V1.04 has no protocol chapter; everything below is compared with EN section 7 only. CN 1.3 tables are numbered 5-1 to
5-4, which matches its chapter 5 (EN uses the same numbers in chapter 7).

- **Missing heading 5.1** (p. 11). The procedure list is printed as "1. 进入命令模式；2. 配置参数命令/获取参数命令；
  5.1. 3. 退出命令模式。" ("1. enter command mode; 2. configure-parameter / get-parameter commands; 5.1. 3. exit command
  mode"): the heading number 5.1 is attached to item 3 and there is no 5.1 title. EN has "7.1. Use commands to set
  parameters" as a heading with the three items under it.
- **Intro** (p. 11): "传感器串口默认波特率为 115200，1 停止位，无奇偶校验位" ("default baud rate 115200, 1 stop bit, no
  parity"); "数据通信使用小端格式" ("little-endian"). Same as EN.
- **Table 5-1 report format** (p. 11): "F4 F3 F2 F1 | 2 字节 | 1 字节（0/1 表示无人；2/3 表示有人）| 2 字节（单位：厘米）|
  34 字节 | F8 F7 F6 F5" (header, 2-byte length, 1-byte target state "0/1 no one, 2/3 someone", 2-byte distance in cm,
  34 reserved bytes, tail). Same as EN.
- **5.3.1 read firmware version 0x0000** (p. 11): same frames as EN, ACK `FD FC FB FA 0E 00 00 01 00 00 00 80 00 00 01 00
  01 00 00 00 04 03 02 01` (device type "设备型号" 00 00 00 80, version type "版本型号" 00 00, major 01 00, minor 01 00,
  patch 00 00).
- **5.3.2 enable configuration 0x00FF** (p. 12): same frames as EN (ACK protocol version `03 00`, buffer size `80 00`,
  while the text says "2 字节协议版本（0x0001）", "2-byte protocol version (0x0001)"). Differences: the ACK status column
  is named "使能成功" ("enable succeeded"; EN "Enable"), and the "发送数据：" ("Send data:") label is printed above the
  send table (EN prints the table above the label).
- **5.3.3 end configuration 0x00FE** (p. 12): **the frames are in the right order in CN 1.3.** Send: `FD FC FB FA 02 00
  FE 00 04 03 02 01`; ACK: `FD FC FB FA 04 00 FE 01 00 00 04 03 02 01`. EN has the two frames swapped (send frame with
  `FE 01` and an ACK field, ACK frame with `FE 00`).
- **5.3.4 write serial number 0x0010, 5.3.5 read serial number 0x0011** (p. 12-13): same frames as EN (SN example
  12345678 = `31 32 33 34 35 36 37 38`).
- **5.3.6 write general parameters 0x7000** (p. 13): same example frame as EN (length `26 00`; words 05 = 12, 0A = 0,
  06 = 40, 02 = 5, 0C = 5, 0B = 5). Field names: "探测最远距离门" (farthest detection gate), "探测最近距离门" (nearest
  detection gate), "无人延迟时间（秒）" (no-one delay time, s), "状态上报频次" (status reporting frequency), "距离上报频次"
  (distance reporting frequency), "响应速度" (response speed).
- **Table 5-2** (p. 14), titled "通用参的参数字与取值范围定义" (a character missing from "通用参数", "general
  parameter"): same content as EN, including the same errors: "触发刷新率 0B" (trigger refresh rate, word 0B) and
  "响应速度 0B" (response speed, word 0B), no word 02; "保持刷新率 0C" (hold refresh rate); ranges 05 1~16, 0A 0~16,
  "无人延迟时间 06 10 ~ 120 s" (no-one delay 10~120 s, while CN 1.3 Table 4-2 gives 0~120 s), refresh rates "0.5 ~ 8（0.5
  步进）" (0.5 step), response speed "5（正常）/10（快速）" (5 normal / 10 fast).
- **5.3.7 read general parameters 0x7100** (p. 14): same as EN, including "返回值：(4 字节参数字) * N" ("return value:
  (4-byte parameter word) * N", should be "parameter value") and the ACK length `1A 00`.
- **5.3.8 write thresholds 0x7200** (p. 14-15): "此命令用于配置传感器 0~7 距离门的触发和保持门限参数" ("configures the
  trigger and hold thresholds of distance gates 0~7"). Same frame as EN (length `62 00`), including the same
  inconsistency: the example text says gate 2 trigger = 34 ("2 距离门触发门限 = 34") but the frame sends `02 00 2E`
  (46). Table 5-3: words 0~7 trigger, 8~15 hold, same as EN.
- **5.3.9 read thresholds 0x7300** (p. 15-16): same frames as EN (ACK length `44 00`, gate 2 trigger `22` = 34).
- **5.3.10 write SNR 0x7400** (p. 16-17): "此命令用于配置传感器的触发和保持信噪比参数" ("configures the trigger and hold SNR
  parameters"). Same frame as EN (trigger SNR 15 = `0F`, hold SNR 9 = `09` for gates 8-15). Table 5-4: "触发信噪比（8~15
  距离门）0~7", "保持信噪比（8~15 距离门）8~15", same as EN.
- **5.3.11 read SNR 0x7500** (p. 17-18): same frames as EN. In the ACK header row CN 1.3 prints "第触发信噪比" (a stray
  "第" before "trigger SNR") for gate 12, and names the ACK columns "触发信噪比"/"保持信噪比" (trigger/hold SNR); EN's
  ACK field names say "Trigger threshold"/"Holding threshold".

### 3.7. Sections 6-9 (installation, dimensions, precautions)

- **6 Installation and detection range** (p. 19; EN 8, V1.04 5): same text as EN 8 and V1.04 5 ("法向 8 m、水平和俯仰
  方向夹角±60°的圆锥形空间", "a cone of 8 m in the normal direction and ±60° horizontally and vertically"; height
  1.5~2 m). Figure numbers 6-1, 6-2, 6-3 (V1.04 5-1 to 5-3). The figures are the V1.04 images (identical files); EN
  uses different image files of the same drawings.
- **7 Mechanical dimensions** (p. 20; EN 9, V1.04 6): "板厚为 1.2 mm，公差±10%" ("board thickness 1.2 mm, tolerance
  ±10%"). Same as both. Figure 7-1 is the V1.04 image.
- **8 Installation instructions** (p. 21; EN 10, V1.04 7) and **9 Precautions** (p. 22; EN 11, V1.04 8): same content
  as both (radome guide "《毫米波传感器天线罩设计指南_海凌科》", supply 3.0 V~3.6 V and no ripple peak within 100 kHz,
  maximum radial distance 8 m, ranging error ±0.35 m, target disappearance delay).

### 3.8. Section 10 (version history)

CN 1.3 (p. 23):

| Version | Date | Change (Chinese) | Change (English) |
| --- | --- | --- | --- |
| 1.00 | 2023/10/12 | 初版 | First edition |
| 1.1 | 2023/10/21 | 修改部分参数描述 | Modified the description of some parameters |
| 1.2 | 2023/10/31 | 修改连接图错误描述 | Modified the incorrect description of the connection diagram |
| 1.3 | 2023/11/29 | 修改运动距离说明 | Modified the motion distance description |

- EN has the first three rows (same dates and changes) and no 1.3 row.
- V1.04 numbers the same history differently: 1.00 (2023/10/12), **1.01** (2023/10/21, same change as CN 1.3's 1.1),
  **1.02 (2023/12/8)** "modified the incorrect description of the connection diagram, modified the description of the
  motion distance" (the CN 1.3 entries 1.2 and 1.3 merged, with a later date), then 1.03 (2024/01/18) and 1.04
  (2024/08/23). CN 1.3's 1.2 (2023/10/31) and 1.3 (2023/11/29) dates do not appear in V1.04.

### 3.9. Important statement and contact page

- **重要声明** (important statement, p. 24): same text as the EN "Statement" and the V1.04 "Important statement".
- CN 1.3 has **no "Technical support and contact way" page** (EN has one, V1.04 does not).

## 4. Figures compared

Images were compared by extracting them from the three PDFs; "same" means the same embedded image (identical or
near-identical pixels), not only the same subject.

| CN 1.3 figure (page) | Content | Same image as |
| --- | --- | --- |
| Cover (PDF p. 1) | Hi-Link logo, module photo | V1.04 cover (EN uses a different image) |
| Power screenshots (p. 2-3) | tool v1.2.0.14, firmware v0.9.3, 349 / 446 / 45 uA | EN (V1.04 has a table instead) |
| 3-1 (a), (b) (p. 4) | module front and back photos | (a) EN and V1.04; (b) V1.04 |
| 4-1 (p. 5) | wiring to USB-TTL adapter | EN and V1.04 |
| 4-2 (a), (b) (p. 6) | tool v1.2.0.15, firmware v1.1.0; (a) defaults 48/42/36/34/32/31/31/31 trigger, SNR 11, hold 45/42/36/33/32/28/28/28, SNR 10; (b) read values 50/46/34/32×5, SNR 15, hold 50/41/31/29×5, SNR 9, max distance 11.20 m | EN (V1.04: tool v1.3.0.1, 16 thresholds, no SNR) |
| 4-3 (p. 7) | "读取参数成功" ("parameters read successfully") pop-up | EN |
| 4-4 (p. 8) | target information page, zones a-d, tool v1.2.0.15 | EN Figure 4-5 (V1.04 Figure 4-5 has zones a-e and a "Power VS distance gate" chart) |
| 4-5 (p. 10) | firmware upgrade page, tool v1.2.0.15, 47672 byte, 0x004377ed, 18.53% | EN Figure 4-5 (V1.04 Figure 4-6: tool v1.3.0.1, 50800 byte, 0x00489bed, 27.72%) |
| 6-1, 6-2, 6-3 (p. 19) | orientation, wall-mount range (8 m), polar range chart | V1.04 5-1 to 5-3 |
| 7-1 (p. 20) | mechanical dimensions | V1.04 6-1 |

CN 1.3 has no threshold generation window (EN "Pic 4-4", V1.04 Figure 4-4).

## 5. Summary

- CN 1.3 is the Chinese V1.3 of 2023-11-29 for the **old firmware (1.0.x/1.1.0) protocol**: thresholds for gates
  0-7, SNR for gates 8-15, commands 0x7000-0x7500, no automatic threshold, no energy output. Of the Chinese user
  manuals in this folder, it is the only one with a protocol chapter.
- Compared with EN (printed V1.2): CN 1.3 has the V1.3 history row; swaps the 8 m / 10 m moving distance between
  overview and feature list; gives 0~11.20 m distance ranges, 0~120 s no-one time and the two SNR rows in Table 4-2;
  lacks EN 4.4 (configuration operations), 4.5 (automatic threshold), the duplicate sections 5-6 and the contact page;
  has a consistent four-zone target information page without the energy row; has the 0x00FE frames in the right order;
  misses the 5.1 heading. The protocol bytes are otherwise identical, including EN's errors (Table 5-2 word 0B twice,
  0x7100 length 1A, gate 2 value 34 vs 2E).
- Compared with V1.04: V1.04 drops the protocol chapter and the SNR thresholds, uses thresholds for all 16 gates,
  limits distances to 0~8.4 m, replaces the power screenshots with a table, adds configuration operations and
  automatic thresholds, adds the energy chart and estimated current to the target information page, shows tool
  v1.3.0.1 / firmware v1.1.1, and renumbers the version history (CN 1.3's 1.1-1.3 become 1.01-1.02).
