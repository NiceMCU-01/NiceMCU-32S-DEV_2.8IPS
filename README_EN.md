# NiceMCU-32S-DEV_2.8IPS

[简体中文](README.md) · [Arduino sketch](Factory_UI/) · [Flashing guide](firmware/factory-ui/README_EN.md) · [Schematic](docs/NiceMCU-32S-2.8IPS_原理图V2.0.pdf)

**Factory UI v2.0.2** is an Arduino sketch for testing the 2.8-inch IPS touchscreen and backlight on this ESP32 board.

![Home, IO, WiFi and SD tabs in Factory UI, with sample readings](docs/images/factory-ui-v2.0.2.png)

## Touch and backlight

Swipe left or right on a card or tap the dots to change pages. As you drag, the top right shows `T: DOWN` and the current coordinates. Lift your finger and the label changes to `T: UP`, keeping the last position.

The backlight starts at 100% on power-up or reset (RST). Press **BOOT** briefly to cycle through 100% → 75% → 57% → 25% → 100%. To jump back to full brightness, hold BOOT for at least 1.2 seconds and release.

You can also tap **IO → Adjust** to pick a level. The percentage disappears after about 1.5 seconds. The brightness stays at the level you chose.

Swipe left on Home to see uptime, free heap and flash capacity. The WiFi and SD tabs are demos. The sketch never connects to a network or accesses the card.

## Upload with Arduino IDE

1. Extract the repository, keep the `Factory_UI` folder intact and open [Factory_UI.ino](Factory_UI/Factory_UI.ino) in Arduino IDE 2.x.
2. Install **esp32 by Espressif Systems 3.3.13** in Boards Manager. No additional libraries are needed.
3. Select **ESP32 Dev Module** and the serial port. Apply the settings below and click **Verify**. Back up your firmware and data before clicking **Upload**.

| Option | Setting |
| --- | --- |
| Flash Size | 4 MB |
| Flash Mode / Flash Frequency | DIO / 40 MHz |
| Partition Scheme | Default 4MB with spiffs |
| PSRAM | Disabled |
| Erase All Flash Before Sketch Upload | Disabled |

The sketch uses the Arduino-ESP32 3.x LEDC API and won't compile with 2.x. See the [setup and troubleshooting guide](Factory_UI/README_EN.md).

## Flash the prebuilt firmware

[Download Factory UI v2.0.2 (BIN)](firmware/factory-ui/NiceMCU-32S-Factory-UI-v2.0.2.bin?raw=1) · [Flashing steps and SHA-256](firmware/factory-ui/README_EN.md)

> **Back up the board first.** Write this merged image at `0x0000`. Do not use `0x10000`. Flashing replaces the bootloader, partition table and application, and clears settings in the default NVS partition.

## Hardware

- [Board schematic v2.0 (PDF)](docs/NiceMCU-32S-2.8IPS_原理图V2.0.pdf)
- [Board manual v2.0 (DOCX)](docs/NiceMCU_32S_2.8IPS产品手册V2.0.docx)
- [XH-32S module manual v2.0 (DOCX)](docs/SPARKLEIOT_XH-32S模组手册V2.0本.docx)
- [HS-CT28QV-A082-TPM display specification (PDF)](docs/DIY0159_HS-CT28QV-A082-TPM_%20SPEC.pdf)

| Component | ESP32 pins |
| --- | --- |
| ST7789 (240 × 320) | MOSI 13, SCLK 14, CS 15, DC 12 |
| CST816D (I²C address `0x15`) | SDA 33, SCL 32, INT 36 |
| Shared display and touch reset | `EN_RST`, connected to the module’s EN pin |
| ADC input | GPIO34, connected to the onboard voltage divider |
| Backlight | GPIO25, active-high 400 Hz PWM |
| BOOT | GPIO0, active low |

See [BoardConfig.h](Factory_UI/BoardConfig.h) for pin assignments. Set Serial Monitor to **115200** baud and send `?` to check the current page, brightness and touch status.

[MIT license](LICENSE) for the code · [SIL OFL 1.1](Factory_UI/OFL.txt) for the Montserrat glyphs.
