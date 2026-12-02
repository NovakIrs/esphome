# HLK-LD2410S report parsing reference code (summary)

- **Vendor:** Shenzhen Hi-Link Electronic Co., Ltd.
- **Source:** <https://h.hlktech.com/download/HLK-LD2410S-24G/2/>, archive `HLK-LD2410S上报解析参考代码.zip`
  ("HLK-LD2410S report parsing reference code" [translated]), server date 2024-09-12, downloaded 2026-11-29,
  sha256 `e9fdf9a01885cb742fa9fb901d05fca9e32caacd6fafca80e6b05b4998626f56` (see
  [SHA256SUMS-hlktech.com-2026-11-29](../../hlk-tools/SHA256SUMS-hlktech.com-2026-11-29)). Original archive:
  extracted to [HLK-LD2410S_report_parsing_reference_code/](../../hlk-tools/HLK-LD2410S_report_parsing_reference_code/)
  (file names translated to English).
- This is a summary written while analysing the code, not a vendor document. Code is quoted exactly.

## What it is

An STM32F10x example (`main.c`, `Serial.c`, `Serial.h`) that reads the module's reports on one UART and prints
them on another. It only parses reports; it sends no commands, so it says nothing about thresholds on the wire.

## Frame detection (`Serial.c`, `parseData()`)

A byte state machine: a `0x6E` first byte starts a minimal report, `F4 F3 F2 F1` starts a standard report.

## Minimal report (`main.c`)

```c
if (Serial_RxPacket[0] == 0x00 || Serial_RxPacket[0] == 0x01)      // NoTarget
else if (Serial_RxPacket[0] == 0x02 || Serial_RxPacket[0] == 0x03) // MovingTarget
uint16_t Target_distance = Serial_RxPacket[1] + (Serial_RxPacket[2] << 8);
```

## Standard report: energy per gate in dB

```c
for (int i = 0, j = 0; i < 63; j++)
{
    uint32_t power = Serial_RxPacket[8 + i] + (Serial_RxPacket[9 + i] << 8) + (Serial_RxPacket[10 + i] << 16) + (Serial_RxPacket[11 + i] << 24);
    int power_2410s = log10(power) * 10;
    HLK_2410s.RadarPower_2410s.Gate[j] = power_2410s;
    i = i + 4;
}
```

The 16 energy values are little-endian `uint32` and the vendor turns them into dB with `10 * log10(value)`,
truncated to an integer. A value of 0 is not handled (`log10(0)`). Target state is at byte 3 and the distance at
bytes 4–5 of the stored packet (the packet buffer starts after the frame header).
