# HLK-LD2410S — The introduction of Updating Firmware (V1.1.1)

- **Vendor:** Shenzhen Hi-Link Electronic Co., Ltd.
- **Source:** [The_introduction_of_Updating_Firmware-en.doc](../raw/The_introduction_of_Updating_Firmware-en.doc), from the
  public Google Drive folder <https://drive.google.com/drive/folders/1wC8KC-DaNavNbpeVouZ1HdiBzZ9YrAcg>,
  archive `HLK-LD2410S-The introduction of Updating Firmware(V1.1.1).zip`.
- **Archive contents:** `HLK-LD2410S升级固件(V1.1.1)/` ("HLK-LD2410S firmware upgrade (V1.1.1)" [translated]) with
  `HLK-LD2410S(new_1.1.1).bin` (50944 bytes, firmware image, not converted) and
  `The introduction of Updating Firmware.doc` (converted below).
- Converted to Markdown from the vendor `.doc` file with `catdoc`; content unchanged except formatting. The tool reports
  "This was fast-saved 1 times. Some information is lost", and Figure 4-5 is not present in the text.

## 4.6. Updating Firmware

The "Update Firmware" page of the upper computer is shown in Figure 4-5.

*Figure 4-5 (not recoverable from the .doc file): the "Update Firmware" page of the host tool.*

> Note (conversion): the .doc does not contain Figure 4-5. The same figure from the User manual is shown below.

![Figure 4-5 Firmware upgrade page](img/user_manual/fig4-5_firmware_upgrade_page.png)

The steps to update the firmware of the millimeter wave sensor using the upper computer tool are as follows:

1. After connecting HLK-LD2410S to the upper computer tool, click the "Update Firmware" function button to switch to
   this function page;
2. Click the "Get Firmware Information" button, and both the ID information and firmware information of the current
   device will be displayed below and to the right of the button;
3. Click the "Select bin file path" button and choose the desired .bin file;
4. Click the "Burn" button to start updating the firmware. The information box on the right will display the download
   result in real time, and the bin file information and current download progress will be displayed below.

After the firmware upgrade is successful, the page prompt box will display "Download successful!". When the round
component upgrade fails, the corresponding error message will be displayed in the prompt box.
