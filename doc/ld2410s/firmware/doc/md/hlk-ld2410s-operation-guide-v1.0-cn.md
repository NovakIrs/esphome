# HLK-LD2410S Operation Guide 1.0 (Chinese edition) — differences from the English edition

| | |
| --- | --- |
| Title (as printed) | HLK-LD2410S 使用教程 (HLK-LD2410S usage tutorial) |
| Vendor | Not printed in the document (no logo, header or company name); Shenzhen Hi-Link Electronic Co., Ltd. by source |
| Version | 1.0 (from the file name only; no version or date is printed in the document) |
| Date | Not printed; PDF metadata: created 2024-08-20 with WPS |
| Source file name | `HLK-LD2410S使用教程1.0.pdf` (15 PDF pages: 2 pages of title and table of contents, 13 numbered pages) |
| Source | <https://h.hlktech.com/download/HLK-LD2410S-24G/2/> |
| Downloaded | 29. 11. 2026 |
| sha256 | `378bf78ddc441f5ec8a6ab5b022d02787be104605951fa9b8944a1d86dd3ed71` |
| Local copy | [../raw/HLK-LD2410S使用教程1.0.pdf](<../raw/HLK-LD2410S使用教程1.0.pdf>) |
| English edition | [hlk-ld2410s-operation-guide-v1.0.md](hlk-ld2410s-operation-guide-v1.0.md) (source `../raw/HLK-LD2410S_Operation_Guide-1.0.pdf`, 17 PDF pages) |

This is **not** a full translation. It lists only where the Chinese edition differs from the English edition. Content
that is the same in both editions is in the English conversion linked above. Chinese text is quoted as printed,
followed by an English translation by the converter; a translation the converter is not sure of is marked
[uncertain]. "CN p. N" is the printed page number of the Chinese edition (PDF page N + 2); "EN p. N" is the printed
page number of the English edition (PDF page N + 3).

## Contents

- [Summary](#summary)
- [Section and page map](#section-and-page-map)
- [Differences](#differences)
  - [D1. Document layout](#d1-document-layout)
  - [D2. Table of contents titles](#d2-table-of-contents-titles)
  - [D3. Section 2.3.2: both frequencies](#d3-section-232-both-frequencies)
  - [D4. Section 3.2.3: heading and answer](#d4-section-323-heading-and-answer)
  - [D5. Section 3.2.4: what a distance gate is](#d5-section-324-what-a-distance-gate-is)
  - [D6. Section 3.2.6: two names for one threshold](#d6-section-326-two-names-for-one-threshold)
  - [D7. Section 3.3.4: heading](#d7-section-334-heading)
  - [D8. Section 4.1.1: what happens after 120 s](#d8-section-411-what-happens-after-120-s)
  - [D9. Section 4.2: items 3 and 4](#d9-section-42-items-3-and-4)
  - [D10. Minor differences](#d10-minor-differences)
- [Errors shared by both editions](#errors-shared-by-both-editions)
- [Figures](#figures)

## Summary

The two editions are the same document. They have the same chapters and sections (1, 2.1 to 2.3.2, 3.1 to 3.5.4,
4.1.1 to 4.2), the same steps, commands, values, tables and examples, and the **same 27 figures**: every embedded
image in the Chinese PDF is byte-for-byte identical to one in the English PDF (compared by MD5 of the extracted JPEG
data). The screenshots in both editions therefore show the same tool versions (HLK-LD2410S_TOOL v1.2.0.15 and
v1.3.0.1, HLK-LD2420_TOOL v1.2.0.0, SSCOM V5.13.1) and the same values. No command, value, default or step exists in
only one edition.

Neither edition prints a version or a date. The Chinese PDF was created 2024-08-20, the English PDF 2026-04-24 (PDF
metadata).

The differences are layout ([D1](#d1-document-layout)) and places where the English translation changes or loses the
meaning of the Chinese text. The ones that matter for using the sensor are:

- 2.3.2: the Chinese says to set **both** reporting frequencies to 8 Hz ([D3](#d3-section-232-both-frequencies));
- 3.2.3: the question is why targets **inside** 1.4 m are still detected when the minimum gate is set to 1.4; the
  answer is that the minimum distance setting cannot fully mask the near range
  ([D4](#d4-section-323-heading-and-answer));
- 4.1.1: the generation parameters can stay at their defaults, and after 120 s the generated thresholds are applied
  automatically ([D8](#d8-section-411-what-happens-after-120-s));
- 4.2: items 3 and 4 are about the sensor **dropping** presence while someone is there, and **staying** occupied
  after everyone has left ([D9](#d9-section-42-items-3-and-4)).

## Section and page map

| Section | CN page | EN page |
| --- | --- | --- |
| Title / cover | PDF p. 1 (title above the table of contents) | PDF p. 1 (separate cover) |
| Table of contents | PDF p. 1-2 | PDF p. 2-3 |
| 1 Wiring, 2.1 | 1 | 1 |
| 2.2, 2.2.1 | 2 | 2 |
| 2.2.2, 2.3, 2.3.1 | 3 | 3 |
| 2.3.2 | 4 | 4 |
| 3, 3.1, 3.2, 3.2.1 | 5 | 5 |
| 3.2.2, 3.2.3, 3.2.4 | 6 | 6 |
| 3.2.5 | 6 | 7 |
| 3.2.6, 3.2.7, 3.3 | 7 | 7 |
| 3.3.1, 3.3.2 | 7 | 8 |
| 3.3.3 | 8 | 8-9 |
| 3.3.4, 3.4 | 8 | 9 |
| 3.5, 3.5.1 | 9 | 10 |
| 3.5.2, 3.5.3 | 10 | 11 |
| 3.5.4 | 11 | 12 |
| 4, 4.1, 4.1.1, 4.1.2 | 12 | 13 |
| 4.2 | 13 | 14 |

## Differences

### D1. Document layout

| Item | Chinese edition | English edition |
| --- | --- | --- |
| Cover | None; the title "HLK-LD2410S 使用教程" is printed at the top of the table of contents page | Separate cover page with the Hi-Link logo, "Shenzhen Hi-Link Electronic Co., Ltd." and "HLK-LD2410S Operation Guide" |
| Chapter numbering | Chinese numerals: "一. 接线教程", "二. 测试模块是否正常工作", "三. 注意事项及常见问题整理", "四. 调试参数" | "1." to "4." in the body, "I." to "IV." in the table of contents |
| Page numbers | 1 to 13 | 1 to 14 (section 3.3.3 is split over two pages) |
| Section 2.2.1 number | "2.2.1." | "2..2.1" (double dot) |
| Section 3.3.1 | The terms "触发门限" (trigger threshold) and "保持门限" (hold threshold) of the new tool are printed in red, and the old tool's terms in blue | No colour highlighting |

### D2. Table of contents titles

CN PDF p. 1-2 — EN PDF p. 2-3. The Chinese table of contents uses the same titles as the Chinese body. The English
table of contents differs from the English body in these places (the English conversion already notes some of them):

| Section | Chinese (as printed) | Translation | English table of contents |
| --- | --- | --- | --- |
| 3 | 注意事项及常见问题整理 | Notes and a collection of common problems | "Notes and Common Issues (" (stray bracket) |
| 3.2.2 | 为什么模块的探测距离是 8 米却能设置到 8.4 米？ | Why is the module's detection range 8 m, yet it can be set to 8.4 m? | "… be set to 8.4 meters when it is set to 8 meters?" ("set to" is not in the Chinese) |
| 3.4 | 如何 OTA 升级固件 | How to upgrade the firmware by OTA | "How to upgrade firmware" ("OTA" dropped; the body heading keeps it) |
| 4.1.2 | 使用串口指令自动生成门限 | Generate thresholds automatically with serial port commands | "Automatically generate threshold" ("with serial port commands" dropped; the body heading keeps it) |

### D3. Section 2.3.2: both frequencies

CN p. 4 — EN p. 4, section 2.3.2.

- Chinese: "简单测试雷达是否正常时，可以将最大检测距离设置为 0.7 米，目标消失延迟时间设置为 10s，频率都调整成 8HZ，响应速度调整成快速再去测试"
- Translation: "For a simple test of whether the radar works, you can set the maximum detection distance to 0.7 m, the
  target disappearance delay time to 10 s, **both frequencies** to 8 Hz and the response speed to fast, and then test."
- English edition: "… the frequency to 8 Hz …"

"频率都" means "the frequencies, all of them": the status reporting frequency and the distance reporting frequency.
The screenshot (identical in both editions) shows both set to 8.0 Hz.

### D4. Section 3.2.3: heading and answer

CN p. 6 — EN p. 6, section 3.2.3.

Heading:

- Chinese: "为什么最小距离门设置成 1.4，1.4 米内还能够被探测到？"
- Translation: "Why can a target within 1.4 m still be detected when the minimum distance gate is set to 1.4?"
- English edition body heading: "Why is the minimum distance threshold set to 1.4 meters? Can a distance of 1.4
  meters still be detected?" (the English table of contents has a correct version, see the English conversion)

Answer:

- Chinese: "一般设置都不建议设置最小距离门，默认保持为 0，因为模块探测距离可能有误差，并不能完全去屏蔽前面的探测距离。"
- Translation: "Setting a minimum distance gate is generally not recommended; keep the default of 0, because the
  module's distance measurement can have errors and **cannot completely mask the near detection range** (the range in
  front of the minimum distance)."
- English edition: "… and cannot completely block the detection distance of the preceding components."

"前面的探测距离" is the detection range in front (closer than the minimum distance); there are no "components" in the
Chinese.

### D5. Section 3.2.4: what a distance gate is

CN p. 6 — EN p. 6, section 3.2.4.

- Chinese: "简单的说就是一段距离，总共有 15 个距离门，一个距离门 0.7 米，共 10.5 米的距离"
- Translation: "Simply put, a distance gate is **a segment of distance**. There are 15 distance gates in total, each
  0.7 m, 10.5 m in total."
- English edition: "Simply put, it's a distance with a total of 15 distance gates."

The English sentence reads as if one distance contains 15 gates. The numbers (15 gates, 0.7 m, 10.5 m, 8 m, first 12
gates effective) are the same in both editions.

### D6. Section 3.2.6: two names for one threshold

CN p. 7 — EN p. 7, section 3.2.6.

- Chinese: "触发门限和触发信噪比门限是一样的，都是阈值，前期是因为 00-07 号距离门和 08-15 号门的参数设置范围不同，为了区分，就有两个解释，后面为了方便理解已经将两个解释统一为触发门限。保持保持门限和保持信噪比门限同理。"
- Translation: "The trigger threshold and the trigger signal-to-noise ratio threshold are the same thing; both are
  thresholds. Earlier, because distance gates 00-07 and gates 08-15 had different setting ranges, two names
  [uncertain: "解释", literally "explanations"] were used to tell them apart; **later**, for easier understanding, the two
  were unified as "trigger threshold". The same applies to the hold threshold and the hold signal-to-noise ratio
  threshold."
- English edition: "… Initially, there were two interpretations because the parameter setting ranges for distance
  gates 00-07 and 08-15 were different. To distinguish them, these two interpretations have now been unified as the
  trigger threshold for easier understanding. The hold-hold threshold and …"

The English joins "to distinguish them" to the unification, which says the opposite of the Chinese: the two names
existed to distinguish the gate groups, and were later merged. "保持保持门限" (hold hold threshold) is a duplicated word
in the Chinese too.

### D7. Section 3.3.4: heading

CN p. 8 — EN p. 9, section 3.3.4.

- Chinese: "无人上报时间是什么？？"
- Translation: "What is the no-one reporting time?" (the "无人上报时间" field of the host tool, the time after which
  the sensor reports that no one is present)
- English edition: "What is the time period when no one reports it?"

The body text is translated correctly in the English edition.

### D8. Section 4.1.1: what happens after 120 s

CN p. 12 — EN p. 13, section 4.1.1.

- Chinese: "保持探测范围内无人，开始生成自动门限，生成门限的参数默认不修改，120s 后参数生成会自动修改。"
- Translation [uncertain in detail]: "Keep the detection range free of people and start generating the automatic
  thresholds. The threshold generation parameters are left at their defaults (not changed); after 120 s the
  parameters are generated and are changed automatically."
- English edition: "The parameters for generating the threshold will not be modified by default, but will be
  automatically modified after 120 seconds."

The Chinese reads as two separate statements: (1) the user does not need to change the generation parameters
(trigger factor 2 dB, hold factor 1 dB, scan time 120 s, see the dialog in the screenshot); (2) when the 120 s scan
ends, the thresholds are generated and written automatically. The English joins them into one sentence that suggests
the generation parameters themselves change after 120 s.

### D9. Section 4.2: items 3 and 4

CN p. 13 — EN p. 14, section 4.2.

| Item | Chinese (as printed) | Translation | English edition |
| --- | --- | --- | --- |
| (1) | 容易误触时调高触发门限的值。 | When it triggers falsely easily, raise the trigger threshold. | "Increase the trigger threshold value if accidental activation is likely." (same meaning) |
| (2) | 难触发时，调低触发门限的值。 | When it is hard to trigger, lower the trigger threshold. | same meaning |
| (3) | 保持不住时可适当延长无人上报时间和调低保持门限的值 | When it **cannot hold the presence state** (drops to no-one while a person is still there), lengthen the no-one reporting time and lower the hold threshold as needed. | "If the situation cannot be maintained, the time for no one to report can be appropriately extended and the value of the maintenance threshold can be lowered." |
| (4) | 一直保持有人时可适当调高保持门限的值。 | When it **keeps reporting someone present** all the time (does not return to no-one), raise the hold threshold as needed. | "When there are always people present, the value of the holding threshold can be appropriately increased." |

In (3) and (4) the English edition loses the condition: (3) is about presence being lost too early, (4) is about the
sensor staying in the occupied state, not about people really being present. "Maintenance threshold" and "holding
threshold" are both "保持门限" (hold threshold).

### D10. Minor differences

None of these change the meaning.

| Place | Chinese edition | English edition |
| --- | --- | --- |
| CN p. 2 / EN p. 2, 2.2.1 log lines | "[16:36:10.082]收←◆…" ("收" = received) | "[16:36:10.082] Received ←◆…" and "[16:37:22.270] Receive ←◆…" |
| CN p. 5 / EN p. 5, 3.1 table | "V1.1.0 和 V1.0.1" | "Versions 1.1.0 and 1.0.1" |
| CN p. 5 / EN p. 5, 3.2 heading | "旧版上位机参数详解" (detailed explanation of the old host tool parameters) | body: "Detailed Explanation of Old Version Host Computer Parameters"; table of contents: "… Older Host Computer Parameters" |
| CN p. 7 / EN p. 7, 3.3 heading | "新版上位机参数详解" (detailed explanation of the new host tool parameters) | body: "New version of host computer parameter details"; table of contents: "Detailed Explanation of New Host Computer Parameters" |
| CN p. 11 / EN p. 12, 3.5.4 gate list | "9 号门能量值", "10 号门能量值" (energy value of gate 9, gate 10), same wording as the other gates | "Energy value of door #9", "door #10" |
| CN p. 12 / EN p. 13, 4.1.2 | "（关闭使能配置指令）" (close-the-enable-configuration command, that is, end configuration) | "(Disable enable configuration instructions)" |

## Errors shared by both editions

These are printed the same way in the Chinese edition, so the Chinese edition does not resolve them. Each is described
by a "Note (converter)" in the English conversion.

| Section (CN page / EN page) | Shared error |
| --- | --- |
| 2.2.1 (2 / 2) | The second example frame is `6E 00 00 00 62`, but the breakdown says "目标距离：23 00（35cm）" (target distance 23 00, 35 cm). |
| 3.2.4 (6 / 6) | "总共有 15 个距离门" (15 distance gates in total), while the tool and the standard frame use 16 gates (00-15). |
| 3.4 (8 / 9) | Heading says "OTA", but the procedure is a serial upgrade with the host tool. |
| 3.5.3 (10 / 11) | Heading "如何切换标准数据模式和解析标准数据？" (how to switch to standard data mode and parse standard data?), but the section only switches; parsing is in 3.5.4. |

## Figures

All 27 figures of the Chinese edition are identical (same JPEG data) to figures of the English edition, which the
English conversion already has in `img/operation_guide/`. No figure exists only in the Chinese edition, so none was
extracted. The only image in the English PDF that the Chinese PDF lacks is the Hi-Link logo on the English cover.
