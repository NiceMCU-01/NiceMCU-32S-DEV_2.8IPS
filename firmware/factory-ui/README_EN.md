# Factory UI 2.0.2 · Prebuilt Arduino firmware

[简体中文](README.md) · [Arduino source and controls](../../Factory_UI/README_EN.md)

For **NiceMCU-32S-DEV_2.8IPS** with ESP32 and 4 MB flash. [Download the merged image](./NiceMCU-32S-Factory-UI-v2.0.2.bin?raw=1).

> Back up your current firmware and data first. Writing this file at offset zero replaces the bootloader, partition table and application, and clears settings in the default NVS partition. Do not use the application offset.

1. Connect the board with a USB data cable. Close Serial Monitor and confirm the target port.
2. Select ESP32 in your flashing tool. Load only the BIN above at **0x0000** and use DIO, 40 MHz, 4 MB. A full erase is unnecessary.
3. After writing and verifying the file, release BOOT and press RST. The display starts at 100%. Press BOOT briefly to step through 75%, 57%, 25% and 100%. Hold for at least 1.2 seconds and release to restore 100%. You can also tap IO → Adjust to select a level.

For esptool 5.x, replace COM4 with your port and run these commands from the firmware directory.

```sh
esptool --chip esp32 --port COM4 write-flash 0x0000 NiceMCU-32S-Factory-UI-v2.0.2.bin
esptool --chip esp32 --port COM4 verify-flash 0x0000 NiceMCU-32S-Factory-UI-v2.0.2.bin
```

File SHA-256 is `218dd28eb52536c8036f08ef26e0a49d003e8247c1f0e3f0d26c6458c518cf95`.
