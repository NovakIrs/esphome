# HLK-LD2410S — Firmware upgrade instructions (Chinese edition)

| | |
| --- | --- |
| Title (file name) | `LD2410S固件升级说明.pdf` ("LD2410S firmware upgrade instructions"); the page itself has only the section heading "4.6. Update firmware" |
| Vendor | Shenzhen Hi-Link Electronic Co., Ltd. (from the archive; the page has no company name) |
| Version / date | none printed; PDF created 2024-01-20 (WPS Writer), zip entry dated 2024-01-20 14:43 |
| Source file name | `HLK-LD2410S升级固件(V1.1.1)/LD2410S固件升级说明.pdf` (1 PDF page, 54900 bytes) inside the archive `HLK-LD2410S升级固件(V1.1.1).zip` ("HLK-LD2410S firmware upgrade (V1.1.1)"); stored as [LD2410S_firmware_upgrade_instructions-zh.pdf](../raw/LD2410S_firmware_upgrade_instructions-zh.pdf) |
| Downloaded | 2026-11-29 from <https://h.hlktech.com/download/HLK-LD2410S-24G/2/> |
| Archive sha256 | `80b8a0b44b4b543cdc499d98a6ddfda758d3a38c70312ce3def2b1d046afde43` (`HLK-LD2410S_firmware_upgrade-V1.1.1.zip`, listed in [SHA256SUMS-hlktech.com-2026-11-29](../../hlk-tools/SHA256SUMS-hlktech.com-2026-11-29)) |
| File sha256 | `f6f7879e95c2ef830a0f9af30333700b2f9da35e2442ae9e701b298c0ad08199` |

The archive also contains `HLK-LD2410S(new_1.1.1).bin` (50944 bytes, the firmware image, not converted). The English
counterpart, from the Google Drive archive, is converted in
[hlk-ld2410s-firmware-update.md](hlk-ld2410s-firmware-update.md).

Translated from Chinese and converted to Markdown; content unchanged except translation and formatting. The PDF has no
text layer: the whole page (text and figure) is one embedded JPEG (743 × 585 pixels), so the text below was read from
the image. Lines starting with "> Note (converter):" were added by the converter and are not part of the vendor
document. The Chinese original is the page image in
[../raw/LD2410S_firmware_upgrade_instructions-zh.pdf](../raw/LD2410S_firmware_upgrade_instructions-zh.pdf).
Terminology follows the other Chinese conversions: the PC program is the "host computer" or "host tool", and writing
the firmware is "flash".

## 4.6. Update firmware

The host "Update firmware" page is shown in Figure 4-5. The steps to update the millimeter wave sensor firmware with the
host tool are:

Step 1. After connecting HLK-LD2410S to the host tool, click the "Update firmware" function button to switch to that
function page;

Step 2. Click the "Get firmware information" button; the ID information and firmware information of the current device
are shown both below the button and on the right;

Step 3. Click the "Select bin file path" button and choose the required .bin file;

Step 4. Click the "Flash" button to start updating the firmware; the message box on the right shows the download result
in real time, and the bin file information and the current download progress are shown below it.

![Figure 4-5 Host firmware upgrade page](img/firmware_update_zh/fig4-5_firmware_upgrade_page.png)

*Figure 4-5 Host firmware upgrade page: screenshot of HLK-LD2410S_TOOL (title bar read as
"HLK-LD2410S_TOOL(v1.3.0.1)" [low resolution, uncertain]) on the "Update firmware" page. Left button column:
"Parameter view/settings", "Target information", "Update firmware"; bottom left: Serial port COM12, Baud rate 115200,
"Refresh" and a greyed "Connect device" button. Left panel: "Get firmware information" button, "Currently running
firmware: App0", "Device ID: 0x41503430", "Select bin file path" and "Flash" buttons, and a blurred file path. Right
panel: "Clear messages" button and the log "Start getting firmware information", "Device ID: 0x41503430",
"Downloading. . . ."; below it "bin file size: 50800 byte", "Checksum: 0x00489bed", "Download progress: 27.72%" and a
progress bar. Values read from a low-resolution image.*

> Note (converter): the figure shows a bin file size of 50800 bytes, while the `HLK-LD2410S(new_1.1.1).bin` in the same
> archive is 50944 bytes, so the screenshot was not taken with that file (or the tool reports a different size; not
> checked). The same screenshot values (50800 byte, 0x00489bed, 27.72%) appear in the Chinese user manual V1.04,
> Figure 4-6 ([hlk-ld2410s-user-manual-v1.04-zh.md](hlk-ld2410s-user-manual-v1.04-zh.md), section 4.7).

After a successful firmware upgrade, the page's message box shows "Download succeeded!". When the firmware
upgrade fails, the message box shows the corresponding error message.

## Differences from the English .doc version (converter)

Compared with `The introduction of Updating Firmware.doc`, converted in
[hlk-ld2410s-firmware-update.md](hlk-ld2410s-firmware-update.md):

- **Same section and steps.** Both are a single section "4.6" with the same four steps and the same closing sentence;
  the English text reads as a translation of this Chinese text. There is no difference in the procedure.
- **Figure present.** The .doc does not contain Figure 4-5 (the English conversion substitutes the figure from the
  English user manual, which shows tool v1.2.0.15, "bin file size: 47672 byte", "Checksum: 0x004377ed"). This PDF
  contains Figure 4-5, showing tool v1.3.0.1 [uncertain, low resolution] with "bin file size: 50800 byte",
  "Checksum: 0x00489bed", "Download progress: 27.72%".
- **Failure sentence.** The .doc says "When the round component upgrade fails"; the Chinese says "when the firmware
  upgrade fails". The English wording is a mistranslation.
- **Button name.** The .doc calls the button "Burn"; the Chinese label literally means "burn-record" (the usual
  word for flashing). Same button.
- **Message text.** The .doc gives the success message as "Download successful!"; the Chinese text has the same
  meaning.
- **Format.** The .doc has a text layer (the conversion notes "fast-saved, some information is lost"); this PDF has
  no text layer and is a single page image.
