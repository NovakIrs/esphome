# Hi-Link HLK-LD2410S_TOOL 1.3.0.1 — how the Windows tool talks to the module

Reverse engineering of Hi-Link's configuration tool for the LD2410S (`HLK-LD2410S_TOOL.exe` 1.3.0.1 English, the
version for firmware 1.1.1): what it sends, in which order, with which values, and how it reads the answers. Written
on 4 Dec 2026 from a Ghidra 12.2 decompilation and the logs Hi-Link left in the tool's folder. Nothing here was
tried with the tool on a module.

## Contents

- [1. Summary](#1-summary)
- [2. Sources and markers](#2-sources-and-markers)
- [3. What the tool is made of](#3-what-the-tool-is-made-of)
- [4. Frame layer](#4-frame-layer)
  - [4.1. Serial port](#41-serial-port)
  - [4.2. Command frame and ACK check](#42-command-frame-and-ack-check)
  - [4.3. Errors](#43-errors)
  - [4.4. Configuration mode: enter and leave](#44-configuration-mode-enter-and-leave)
- [5. Commands the tool uses](#5-commands-the-tool-uses)
- [6. What each button sends](#6-what-each-button-sends)
  - [6.1. Connect](#61-connect)
  - [6.2. Read Config.](#62-read-config)
  - [6.3. Write Config.](#63-write-config)
  - [6.4. Reset](#64-reset)
  - [6.5. Gen. Threshold (calibration)](#65-gen-threshold-calibration)
  - [6.6. Start / Stop (real-time display)](#66-start--stop-real-time-display)
  - [6.7. Save Config.](#67-save-config)
  - [6.8. Limits the dialog enforces](#68-limits-the-dialog-enforces)
- [7. Firmware upgrade](#7-firmware-upgrade)
  - [7.1. Firmware information](#71-firmware-information)
  - [7.2. Download](#72-download)
  - [7.3. What this says about 0x64 and the bootloader](#73-what-this-says-about-0x64-and-the-bootloader)
- [8. Online update](#8-online-update)
- [9. Hi-Link's own logs](#9-hi-links-own-logs)
- [10. Differences from our documentation and consequences](#10-differences-from-our-documentation-and-consequences)
- [11. Files and how to reproduce](#11-files-and-how-to-reproduce)

## 1. Summary

- The tool is native C++ (MSVC, x64; MFC dialogs plus duilib for the upgrade page). The protocol code is not
  LD2410S-specific: it is Iclegend's generic radar SDK (`ICLM_*.dll`, class `CRadarProtocolDevice`), which also
  drives other Iclegend chips and boards. The LD2410S part is a handful of functions named
  `RadarOperatorConfig_*` in the exe.
- It uses only the documented frame format (`FD FC FB FA` … `04 03 02 01`) at 115200 baud, one command at a time,
  and accepts an ACK only if its command word is the sent command + `0x100`.
- It enters configuration mode with **two** `0xFF` frames (value `02 00`) 150 ms apart, so the first one may be
  swallowed by the module's wake-up. It leaves with `0xFE` and then waits 100 ms.
- Commands used: `0x0000`, `0x0011`, `0x0009`, `0x0070`/`0x0071`, `0x0072`/`0x0073`, `0x0074` (Reset only),
  `0x0076`/`0x0077`, `0x007A`, `0x00FE`, `0x00FF`, and for the upgrade `0x0060`, `0x0061`, `0x0062`, `0x0063`,
  `0x0064`, `0x0065`. Never used: `0x0001`, `0x0002`, `0x0010`, `0x0012`, `0x0075`, `0x0078`, `0x0079`, report
  type 2.
- **"Reset" does not restore the firmware's factory state** ([6.4](#64-reset)): it writes the documented
  parameters, the factory trigger array and the seven undocumented parameters correctly, but its own confirm (`0x74`)
  and hold (`0x76`) tables, which differ from the firmware's, and it never writes the still array (`0x78`).
- **The upgrade protocol is now known** ([7](#7-firmware-upgrade)): `0x64` without waiting for an ACK, 2 s pause,
  reopen the port, `0x60` must answer 1 ("BootLoader"), `0x62` announces partition, size and checksum, `0x63` sends
  the image in numbered packets with a checksum each. So after `0x64` the module is expected to come up in the
  bootloader within 2 s and wait for an image.
- The real-time display uses only the standard report (type 1) and computes `dB = 20·log10(⌊E/100⌋)`, the same scale
  the firmware compares, not the `10·log10` of Hi-Link's Operation Guide.

## 2. Sources and markers

| Marker | Meaning |
| --- | --- |
| no marker | read in the decompiled tool (Ghidra pseudo-C, checked against the disassembly where the pseudo-C was unclear) |
| **[log]** | seen in Hi-Link's logs in the tool's `Log/` folder ([9](#9-hi-links-own-logs)) |
| **[UI]** | from the tool's dialog and string resources |
| **[inf]** | inference, not read directly |

Addresses are virtual addresses in `HLK-LD2410S_TOOL.exe` (`0x1400…`) or `ICLM_DataProcess.dll` (`0x1800…`); the
named functions are in [decompiled/hlk_tool_protocol.c](decompiled/hlk_tool_protocol.c). Numbers in frames are
little-endian, as in [../ld2410s.md](../ld2410s.md).

## 3. What the tool is made of

The tool is in [../firmware/hlk-tools/HLK-LD2410S_TOOL_1.3.0.1_English/](../firmware/hlk-tools/HLK-LD2410S_TOOL_1.3.0.1_English/)
(the same exe, byte for byte, is in `HLK-LD2410S_host_tool/HLK-LD2410S_TOOL_1.3.0.1_for_new_firmware_1.1.1/`).

| File | Content |
| --- | --- |
| `HLK-LD2410S_TOOL.exe` (4.4 MB) | the application: MFC main dialog (resource 2000), calibration dialog (3500), duilib upgrade page; MFC and the C runtime are linked in |
| `ICLM_DataProcess.dll` | Iclegend's radar SDK: device classes (`CRadarDevice_Serial`, `_LibUSB`, `_USBAdapter`, `_DevFB2`, `_DevFB4`, `_NetClient`, `_File`, `_Emulator`), the protocol class `CRadarProtocolDevice` (commands for several chip families: Banyan, Sunflower, Euphratic, FPGA boards), signal processing (FFT, CFAR, gestures, vital signs) not used by this tool |
| `ICLM_Common.dll` | serial port (`CSerialUtil`: open, read, write, `WriteOnePacket`), HTTP download |
| `ICLM_Upgrade.dll` | online update client ([8](#8-online-update)) |
| `ICLM_DlgResource.dll` | resources for the SDK's own dialogs (not used by this analysis; the tool's dialogs and strings are in the exe) |
| `duilib.dll` | UI library for the upgrade page (`Skin/*/Download/Download_FW.xml`) |
| `appConfig.xml` | settings the tool saves ([6.7](#67-save-config)): baud rate 115200, language, last parameter values, path of the last image |
| `Log/` | 38 logs from Hi-Link's own computer, January–June 2024 ([9](#9-hi-links-own-logs)) |

All binaries export C++ names, so classes and many methods are named; the GUI handlers are not.

## 4. Frame layer

### 4.1. Serial port

`ICLM_Interface_RadarDevice_Serial_OpenByPortNum(port, baud, 2, …)` opens `\\.\COMn` with the baud rate from
`appConfig.xml` (115200) [log]. Other line settings (8N1) were not checked in `CSerialUtil`. A write has a 100 ms
timeout; the input buffer is cleared before every command (`CRadarProtocolDevice_Transact` 0x1800919F0).

### 4.2. Command frame and ACK check

`CRadarProtocolDevice_Transact` (0x1800919F0) is the only way a command goes out:

```text
FD FC FB FA | len u16 | cmd u16 | payload (len − 2 bytes) | 04 03 02 01
```

It then reads exactly 6 bytes (header + length) within the command's timeout, checks the header, reads `len + 4`
bytes, checks the tail, and checks that the first word is `cmd + 0x100`. Only then the command-specific parser runs.
There is no search for the header: a byte or a report frame that arrives before the ACK makes the command fail with
`0xA002`.

ACK status (`CheckCmdAckData_RetCode` 0x18008DD20): the first word of the ACK data, `0` = success (for protocol
version 0 the success value is 1). Other values are passed back as the error.

Payload builders:

| Kind | Payload | Used for |
| --- | --- | --- |
| SetParameter (0x180091FB0) | N × `{u16 word, u32 value}` | `0x70`, `0x72`, `0x74`, `0x76`, `0x7A` |
| GetParameter (0x180091850) | N × `{u16 word}`; ACK: status, then N × `u32`; the ACK must hold exactly N values (`(len − 2) / 4`) | `0x71`, `0x73`, `0x77` |
| SendCommand (0x1800917B0) | raw bytes, command-specific parser | `0x09`, `0x60`–`0x65` |
| SendCommand_NoCheckAck (0x180091E20) | raw bytes, no read | `0x64` |

Timeouts: 2000 ms for configuration commands, 3500 ms for `0x60`, `0x61`, `0x63`, `0x65`, 10 000 ms for `0x62`.
The tool waits for each ACK before the next command; in the logs the commands of one sequence are 105–135 ms apart
[log].

### 4.3. Errors

| Code | Meaning |
| --- | --- |
| `0xA001` | fewer bytes than expected arrived within the timeout |
| `0xA002` | wrong header, wrong tail, or ACK for another command |
| `0xA004` | ACK too short, or wrong number of values |
| `0xA005` | no device, or the write did not send the whole frame |
| `0xA006` | the device object is not a protocol device |

The log line is `CRadarProtocolDevice::<method>: CMDID(0x%04X) failed with:%04X`; Hi-Link's logs contain 18 failed
`0x00FF` with `A002` and 4 with `A001` [log]. `A002` fits a report frame arriving before the ACK (the module sends
reports until it is in configuration mode), `A001` a module that did not answer in time [inf].

### 4.4. Configuration mode: enter and leave

`StartCmdMode(device, 2, 150)` (`CRadarDevice_Serial_StartCmdMode` 0x180033A30):

1. `OpenCmdMode` without retries: `0xFF` with value `02 00`:
   `FD FC FB FA 04 00 FF 00 02 00 04 03 02 01`.
2. Clear the input for 150 ms.
3. `OpenCmdMode` again with retries: the same frame, and on failure up to three more attempts. The retry loop is
   written to try the other protocol versions (3, 1, 0) but sends the requested value 2 each time.

The ACK parser reads the protocol version and the buffer size and keeps the buffer size, limited to 32–1024, as the
largest frame it will send. Every session in the logs prints `protocol version = 3, send_recv buffer size = 128`
twice, once per `0xFF` [log], so the module answers the value 2 with protocol version 3.

The first `0xFF` is what wakes a sleeping module (the module answers it with its unrequested `0xFF` ACK, see
[../ld2410s.md §4.1.4](../ld2410s.md#414-configuration-mode)); the second one is then answered normally [inf]. This is
the same "send `0xFF` twice" rule the reference document gives for the session after a restart.

`StopCmdMode` (`CRadarProtocolDevice_CloseCmdMode` 0x18008E0F0): `0xFE` without payload, then 100 ms pause.

Every button opens its own session and closes it at the end; nothing stays in configuration mode between actions.

## 5. Commands the tool uses

| Command | Payload sent | ACK data read | Where |
| --- | --- | --- | --- |
| `0x00FF` enable configuration | value `02 00` | status, protocol version, buffer size | every session |
| `0x00FE` end configuration | — | status | every session |
| `0x0000` read version | — | status, u16 `0x8000`, u16 `0`, major, minor, patch; shown as `v1.1.1_32768.0` [log] | Connect |
| `0x0011` read serial number | — | status, u16 length, text (`12345678` [log]) | Connect |
| `0x0071` read parameters | 6 words: `0x0A`, `0x05`, `0x0B`, `0x02`, `0x0C`, `0x06` | status, 6 × u32 | Connect, Read Config. |
| `0x0070` write parameters | the same 6 words in the same order (nearest gate first); or the 7 undocumented ones ([6.4](#64-reset)) | status | Write Config., Reset |
| `0x0073` read trigger | words 0–15 | status, 16 × u32 | Connect, Read Config., after calibration |
| `0x0072` write trigger | words 0–15 | status | Write Config., Reset |
| `0x0077` read hold | words 0–15 | status, 16 × u32 | Connect, Read Config., after calibration |
| `0x0076` write hold | words 0–15 | status | Write Config., Reset (twice) |
| `0x0074` write confirm | words 0–15, fixed values | status | Reset only |
| `0x0009` calibration | u16 trigger factor, u16 hold factor, u16 scan time (s) | status | Gen. Threshold |
| `0x007A` output mode | word `0x0000` = 1 (standard) or 0 (minimal) | status | Start / Stop |
| `0x0060` mode query | — | status, u16 mode | upgrade |
| `0x0065` device ID | — | status, u32 | upgrade |
| `0x0061` partitions | — | status, u32 bit mask | upgrade |
| `0x0064` jump to bootloader | — | not read | upgrade |
| `0x0062` start download | u32 partition mask, u32 size, u32 checksum | status, u16 packet size | upgrade, bootloader |
| `0x0063` image packet | u32 index, u32 checksum, data | status | upgrade, bootloader |

`0x0010` (write serial number) exists in the SDK (`CRadarProtocolDevice_WriteSerialNumber` 0x18008E370) but the exe
does not call it. The SDK also has generic register commands for other Iclegend chips; the exe does not use them
either.

Value conversions in `RadarOperatorConfig_*` (0x1400258B0 … 0x140025F30):

| Word | Tool field | Conversion |
| --- | --- | --- |
| `0x0A` nearest gate, `0x05` farthest gate | range min / max in metres | gate = metres / 0.7, limited to 16 on write; metres = gate × 0.7 on read |
| `0x0B` response speed, `0x02` status reporting frequency, `0x0C` distance reporting frequency | Hz | value = Hz × 10 |
| `0x06` no-presence time | s | unchanged |
| thresholds | dB | unchanged, 16 values |

## 6. What each button sends

Button IDs and captions are from dialog resource 2000 [UI]; handlers from the dialog's MFC message map at file
offset `0x24DE00`.

### 6.1. Connect

`MainDlg_Connect` (0x140022300), in one session [log: 2024-01-20 14:27:02]:

```text
0xFF, 0xFF → 0x0000 → 0x0011 → 0x0071 (6 words) → 0x0073 → 0x0077 → 0xFE
```

### 6.2. Read Config.

ID 2002, `MainDlg_OnReadConfig` (0x140023A80): `0xFF`×2 → `0x0071` (6 words) → `0x0073` → `0x0077` → `0xFE`.

### 6.3. Write Config.

ID 2003, `MainDlg_OnWriteConfig` (0x140023DB0): takes the dialog values, then
`0xFF`×2 → `0x0070` (6 words) → `0x0072` → `0x0076` → `0xFE`. Three flash saves on the module. The confirm and
still arrays and the undocumented parameters are not touched.

### 6.4. Reset

ID 2001 ("Reset", Chinese "重置"), `MainDlg_OnReset` (0x140023410). No confirmation. It loads the tool's defaults
(`Config_LoadDefaults` 0x140025800) into the dialog and then, in one session:

1. `0x0070` with the 6 documented parameters: nearest gate 0, farthest gate 12, response speed 5, status reporting
   frequency 40, distance reporting frequency 5, no-presence time 40.
2. `0x0072` trigger: 48 42 36 34 32 31 31 31 31 31 31 31 31 31 31 31.
3. `0x0076` hold (the tool's default table): 45 42 33 32 28 28 28 28 28 28 28 28 28 28 28 28.
4. `0x0070` with 7 undocumented parameters ("WritePrivConfig"): `0x01` = 4, `0x03` = 2, `0x04` = 2, `0x07` = 6,
   `0x08` = 1, `0x09` = 1, `0x0D` = 120.
5. `0x0074` ("WriteAppearThreshold"): 51 50 30 28 25 25 25 25 25 25 25 25 25 22 22 22.
6. `0x0076` again ("WriteMotionThreshold"): 52 49 26 25 25 21 22 24 23 22 21 21 20 21 21 20, which replaces step 3.
7. `0xFE`.

Hi-Link's logs show exactly this order, with the six writes about 132 ms apart [log: 2024-03-04 16:47:38, 16:49:50,
16:50:03; 2024-06-05 16:01:37]. Six flash saves per Reset.

Result on the module, compared with the firmware's factory values ([../ld2410s.md §5.1](../ld2410s.md#51-values)):

| | After the tool's Reset | Firmware factory value | Same? |
| --- | --- | --- | --- |
| 6 documented parameters | 0, 12, 5, 40, 5, 40 | the same | yes |
| 7 undocumented parameters | 4, 2, 2, 6, 1, 1, 120 | the same | yes |
| trigger `0x72` | 48 42 36 34 32 31… | 48 42 36 34 32 31… | yes |
| confirm `0x74` | 51 50 30 28 25 … 25 22 22 22 | 43 40 35 35 33 33 30… | no |
| hold `0x76` | 52 49 26 25 25 21 22 24 23 22 21 21 20 21 21 20 | 45 42 36 33 32 28 28… | no |
| still `0x78` | not written (keeps the old values) | 42 38 29 28 28 25… | no |
| state lock, output mode | not written | 0, minimal | — |

The tool's confirm and hold tables look like the result of one calibration (uneven far-gate values), and the hold
table equals the hold values saved in the bundled `appConfig.xml` [inf]. The tool's own default hold table (step 3)
also differs from the firmware's on gates 2–4 (33 32 28 against 36 33 32).

### 6.5. Gen. Threshold (calibration)

ID 2004, `MainDlg_OnGenThreshold` (0x1400241E0) opens the calibration dialog (resource 3500) with trigger factor
2, hold factor 1 and scan time 120 s. Its worker thread "SensingGenerate" (`SensingGenerator_Thread` 0x1400177D0):

1. `0xFF`×2 → `0x0009` with `{u16 trigger factor, u16 hold factor, u16 scan time}` → `0xFE`. The `0xFE` is what
   starts the calibration ([../ld2410s.md §2.8](../ld2410s.md#28-calibration)).
2. Reads the UART and looks for `F4 F3 F2 F1 03 00 03 pp pp F8 F7 F6 F5`; logs and shows the progress `pp pp`
   ("process=%d" in the logs, 1242 lines [log]).
3. When the dialog closes with OK: `0xFF`×2 → `0x0073` → `0x0077` → `0xFE`, and the dialog shows the new trigger and
   hold arrays.

The confirm and still factors, the absence check length (`0x04`, `0x09`, `0x07`) and the confirm and still arrays
are neither shown nor set.

### 6.6. Start / Stop (real-time display)

`Realtime_Thread` (0x14001BE80):

- Start: `0xFF`×2 → `0x007A` with word `0x0000` = 1 → `0xFE`, then reads the UART continuously.
- It accepts only frames `F4 F3 F2 F1` with length `0x46` (the standard report) and a correct tail; other frames,
  including minimal reports and calibration progress, are skipped. A wrong tail is logged as "Tailer TAG Invalid!".
- `Realtime_ParseStandardReport` (0x1400200B0): data byte 0 must be 1; state = byte 1, distance = u16 at 2; for each
  gate it reads only the **low 16 bits** of the u32 energy and computes `dB = 20·log10(⌊E / 100⌋)` for `E > 100`,
  otherwise 0 (`log10` is the statically linked C runtime function [inf]). Energies of 65 536 or more therefore wrap.
- Stop: `0xFF`×2 → `0x007A` = 0 → `0xFE`.
- Optionally the raw stream is saved as `RadarData_<date>.dat` and can be replayed.

The current shown in the display ("Estimated average operating current") is computed from fixed values in
`appConfig.xml` (`CurrentDetectValueMA`, `CurrentLPValueMA`, …), not measured [UI].

### 6.7. Save Config.

ID 2005 (0x1400243D0) writes the dialog values to `appConfig.xml` (`<ParamSetting>`). Nothing is sent to the module.

### 6.8. Limits the dialog enforces

- Response speed: only two radio buttons, "Normal" = 0.5 Hz (`5`) and "Fast" = 1.0 Hz (`10`) [UI].
- Distance reporting frequency: 0.5–8.0 Hz in steps of 0.5 [UI].
- Status reporting frequency: 0.5–8.0 Hz, but the list is rebuilt to hold only whole multiples of the selected
  distance reporting frequency (`MainDlg_FillStatusFreqCombo` 0x140025380). So the tool cannot set the distance
  frequency above the status frequency or a status frequency that is not a multiple of it.
- Range (edit boxes 2010 and 2011, checked on every change, 0x140022C00 and 0x140023010): min 0 to 8.4 − 0.7 =
  7.7 m, max 0.7 to 8.4 m, min and max in different gates and at least half a gate apart ("Range Min Value Must <=
  %.2f", "Range Max Value Must <= 8.4", "Range Value Max - Min  Must >= %.2f"). So the tool writes nearest gate 0–11
  and farthest gate 1–12; the write function would also limit both to 16.
- Thresholds: the boxes are labelled "Trigger Threshold(10~95 dB)" and "Hold Threshold(10~95 dB)" [UI], but no code
  checks the range; "Write Config." sends the integer read from each box.
- Writes the nearest gate before the farthest gate.

## 7. Firmware upgrade

The upgrade page (duilib) runs in the thread "Download". It is the only place where `0x60`–`0x65` are used.

### 7.1. Firmware information

`Download_GetFirmwareInfo` (0x140019560; its progress line is "Obtaining firmware information" [UI]):

1. Open the port, `0xFF`×2.
2. `0x0060` (3500 ms). The value names the running code: 1 "BootLoader", 2 "App0", 4 "App1", other "Unknown"
   (shown as "Current Firmware: …"). Firmware 1.1.1 answers 2 ([../ld2410s.md §4.3.9](../ld2410s.md#439-firmware-update-iap)),
   so the application calls itself App0.
3. `0x0065`, shown as "Device ID: 0x%x".
4. `0x0061`: every set bit `n` of the u32 adds "App`n`" to the partition list; firmware 1.1.1 answers 1, so the list
   holds only App0.
5. If the module is not in the bootloader: `0xFE`. Close the port.

### 7.2. Download

`Download_Run` (0x140019BF0), with the selected image file and partition:

1. Checksum of the image: the sum of all bytes, plus `0xFF` for each byte needed to pad the size to a multiple of 4
   (shown as "Checksum: 0x%08x").
2. If the module is not in the bootloader: `0xFF`×2, `0x0064` **without reading an ACK**, wait 2000 ms, reopen the
   port, `0x0060`. If the answer is not 1 ("BootLoader"), it stops with "Software-Reset Failed!".
3. `0x0062` (timeout 10 s): `{u32 1 << partition, u32 image size, u32 checksum}`. The ACK value (u16) is the largest
   packet the bootloader accepts; it must be above 20 ("Each pack must be more than 20 byte"). The long timeout
   suggests that the bootloader erases the partition here [inf].
4. `0x0063` for each packet (timeout 3500 ms): `{u32 packet index from 0, u32 checksum of the packet data, data}`.
   Data per packet = ACK value − 20 bytes; the last packet is padded with `0xFF` to a multiple of 4 and the padding
   counts in its checksum (`Download_BuildPacket` 0x14001AA60). A failed packet stops the download ("Failed to
   download, serial no.: %d, error code: %d"); there is no retry.
5. After the last packet: "Download successful!", close the port. No command starts the new application; the
   bootloader must do that by itself [inf].

All bootloader commands use the same frame format and ACK rules as the application ([4.2](#42-command-frame-and-ack-check)).
Hi-Link's log of one download [log: 2024-01-20 14:29:36] shows the port reopened 2.1 s after the start and the
transfer finished about 13 s later (the log does not name the image).

### 7.3. What this says about 0x64 and the bootloader

Open question O1 of the firmware analysis ("does the bootloader start the application after `0x64`",
[../firmware/LD2410S-firmware-analysis.md §19](../firmware/LD2410S-firmware-analysis.md)) gets a partial answer:
the tool **requires** that, 2 s after `0x64`, the module answers `0x0060` with 1. So after `0x64` the module runs
the bootloader and waits for an image, at least for the first seconds. Whether the bootloader falls back to the
application after a timeout without an image is still unknown; it is not in the tool. `0x64` stays unsafe on a
module that cannot be power-cycled or flashed.

The application firmware has only `0x60`, `0x61`, `0x64` and `0x65`; `0x62` and `0x63` are bootloader commands
(the bootloader at 0x08000000–0x08002BFF is not in the image we have).

## 8. Online update

The exe imports `ICLM_Upgrade_Logon`, `_GetVersionInfo`, `_HasNewerVersion`, `_GetHistoryVersion`,
`_CompareVersion` and `_DownloadFile` from `ICLM_Upgrade.dll`. The only server address in the binaries is
`http://192.168.160.24:8090`, a private network address, so the online update can only work inside Hi-Link's or
Iclegend's network [inf]. Not analysed further.

## 9. Hi-Link's own logs

`Log/XenD106L_TOOL_<date>.log` (38 files, 20 Jan – 13 Jun 2024) were left in the archive from Hi-Link's computer;
the copy in `HLK-LD2410S_host_tool/HLK-LD2410S_TOOL_1.3.0.1_for_new_firmware_1.1.1/` has 45 (to 20 Aug 2024), the
older tool copies more ([../firmware/doc/md/hlk-ld2410s-tool-artifacts.md](../firmware/doc/md/hlk-ld2410s-tool-artifacts.md)).
"XenD106L" is Iclegend's ICL1112-based presence detection product, and the tool is Iclegend's "ICL_XenD106L_Tool"
with Hi-Link's name ([../hardware/radar/md/iclegend-product-brochure-2026.10.md](../hardware/radar/md/iclegend-product-brochure-2026.10.md)).
They contain no frames, only the tool's messages, but they confirm the
sequences in [6](#6-what-each-button-sends):

- firmware versions seen: `v0.0.3`, `v1.0.1`, `v1.1.1`, all with device type 32768; serial number `12345678`
  (once `FFFFFFFF`);
- every session: two `0xFF` ACKs with protocol version 3 and buffer size 128;
- Reset used four times in March and June 2024 ([6.4](#64-reset)); calibration with progress lines; one firmware
  download ([7.2](#72-download));
- failures: `0x00FF` 18 × `A002` and 4 × `A001`, `0x0000` 2 × `A002` and 3 × `A001`, `0x007A` 2 × `A001`,
  `0x0071` 1 × `A004`.

The SDK can also log every frame in hex (`ICLM_Interface_RadarCtrl_EnableDumpProtocolBuffer`, lines `%s_Send:` and
`%s_Recv:`); the exe does not turn it on.

## 10. Differences from our documentation and consequences

| # | Topic | Our documentation | The tool |
| --- | --- | --- | --- |
| T1 | Reset | [../ld2410s.md §5.2](../ld2410s.md#52-how-to-restore-them) method 1 says it is "what Hi-Link's tool Reset does for the documented values" | true only for the documented parameters, the 7 undocumented ones and the trigger array; confirm and hold get other values and still is not written ([6.4](#64-reset)) |
| T2 | IAP sequence | [../ld2410s.md §4.3.9](../ld2410s.md#439-firmware-update-iap): "most likely" `0xFF`, `0x60`, `0x65`, `0x61`, `0x64` | confirmed for the information page; the download itself is `0x64` → 2 s → `0x60` = 1 → `0x62` → `0x63`… ([7](#7-firmware-upgrade)) |
| T3 | `0x60` value | "ready query, answers 2" | mode: 1 BootLoader, 2 App0, 4 App1 |
| T4 | `0x61` value | "probably the running partition" | bit mask of the partitions offered for download |
| T5 | `0x64` (O1) | unknown whether the bootloader waits | the tool expects the bootloader to answer within 2 s ([7.3](#73-what-this-says-about-0x64-and-the-bootloader)) |
| T6 | dB scale | the module compares `20·log10(E/100 + 0.001)`; Operation Guide uses `10·log10` (D19) | the tool uses `20·log10(⌊E/100⌋)`: same scale as the module, which supports D19 |
| T7 | `0xFF` value | documented value `01 00` | the tool sends `02 00`; the module answers it like `01 00` [log] |

These rows were carried into [../ld2410s.md](../ld2410s.md) (§4.3.2, §4.3.9, §5.2, D19, D25), the firmware
analysis (§9.3, O1, O9) and [../improvements.md](../improvements.md) §3 (what not to use) on 4 Dec 2026. For T7 the firmware code
shows that any non-zero `0xFF` value gives ACKs with status, so `02 00` behaves like `01 00`.

For the ESPHome component: the tool's habits (nearest gate before farthest gate, status frequency a whole multiple of
the distance frequency, `0xFF` at the start of a session, one command at a time) are in v3 of
[../ld2410s-plan.md](../ld2410s-plan.md), and the factory reset with the firmware's own values (not the tool's Reset)
in v4.

## 11. Files and how to reproduce

```text
hlk-tool/
├── HLK-LD2410S-tool-analysis.md   ← this document
├── decompiled/
│   ├── hlk_tool_protocol.c        37 functions that talk to the module (exe and ICLM_DataProcess.dll), named
│   └── full/                      whole Ghidra output, 13 764 functions, about 20 MB:
│                                  <binary>.c (pseudo-C, address order, Ghidra names) and
│                                  <binary>.functions.tsv (address, size, name, calling convention) for
│                                  HLK-LD2410S_TOOL.exe, ICLM_DataProcess.dll, ICLM_Common.dll, ICLM_Upgrade.dll
└── tools/
    ├── DecompileAll.java          Ghidra headless post-script: pseudo-C of every function + function list
    ├── DumpVtables.java           Ghidra headless script: entries of the vftables whose class matches a regex
    ├── extract_functions.py       copies and renames the functions listed in it from the full output
    └── pe_resources.py            dumps string tables and dialogs (control IDs, captions) of a PE file
```

The addresses in this document can be looked up in `decompiled/full/`. To regenerate it (Ghidra 12.2, JDK 25):

```bash
T=../firmware/hlk-tools/HLK-LD2410S_TOOL_1.3.0.1_English
analyzeHeadless /tmp/hlk-proj hlk -import "$T/HLK-LD2410S_TOOL.exe" "$T/ICLM_DataProcess.dll" \
  "$T/ICLM_Common.dll" "$T/ICLM_Upgrade.dll" -overwrite -scriptPath tools -postScript DecompileAll.java decompiled/full
python3 tools/extract_functions.py decompiled/full decompiled/hlk_tool_protocol.c
python3 tools/pe_resources.py "$T/HLK-LD2410S_TOOL.exe" dialogs 1033
python3 tools/pe_resources.py "$T/HLK-LD2410S_TOOL.exe" strings 1033
```

To check a sequence on a module, the SDK's frame dump or a serial sniffer between the tool and a USB-UART adapter
would show the real frames; that has not been done.
