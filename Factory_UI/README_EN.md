# NiceMCU Factory UI 2.0.2 · Arduino Edition

[简体中文](README.md)

For **NiceMCU-32S-DEV_2.8IPS**. The board starts on Device Information at **100%** brightness. No network or memory card is required. The brightness setting lasts until reset.

## Open in Arduino IDE

1. Keep the entire `Factory_UI` folder together, including the fonts and icons under `src`. Open [Factory_UI.ino](Factory_UI.ino).
2. In Arduino IDE 2.x, install **esp32 by Espressif Systems 3.3.13** in Boards Manager. If the package is missing, follow the [Espressif installation guide](https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html) to add the stable package index. No Library Manager downloads are required.
3. Choose the settings below from Tools. Connect a USB data cable and select the board's serial port.
4. Click **Verify**. To replace the firmware, back up your existing firmware and important data first, then click **Upload**. Release BOOT for normal startup.

| Option | Setting |
| --- | --- |
| Board | ESP32 Dev Module |
| Flash Size | 4 MB |
| Flash Mode / Flash Frequency | DIO / 40 MHz |
| Partition Scheme | Default 4MB with spiffs |
| PSRAM | Disabled |
| Erase All Flash Before Sketch Upload | Disabled |

This sketch uses the pin-based LEDC API from Arduino-ESP32 3.x. The 2.x API is incompatible. The ST7789 driver (`esp_lcd`), SPI master driver, Wire and the core APIs are included with the board package. Bitmap fonts are bundled.

## Try it

| Action | Result |
| --- | --- |
| Press and release BOOT briefly | Cycle through 100% → 75% → 57% → 25% → 100% |
| Hold BOOT for at least 1.2 seconds and release | Return to 100% without repeating while held |
| Tap IO, then Adjust | Select 25%, 57%, 75% or 100% directly. Blue marks the active level. |
| Tap Home, IO, WiFi or SD | Open the first page of that tab |
| Swipe left or right inside the card, or tap a page dot | Switch between the two pages. Swiping across a brightness button leaves the level unchanged. |

Every page shows touch status at the upper right. While you press or drag, `T: DOWN 123,045` tracks your X and Y coordinates. Lift your finger and `T: UP 123,045` keeps the last position. Before the first touch the display reads `T: UP 000,000`. From the top left, X increases to the right from 0 to 239 and Y increases downward from 0 to 319.

The values are PWM settings. There is no off position. The new brightness appears below the coordinates for about 1.5 seconds. The second Home page displays uptime, free heap and flash capacity. IO lists board pins and controls the backlight. WiFi and SD are layout demos only. The sketch does not connect to a network, mount a card or write to it.

## Pins and troubleshooting

- ST7789 portrait 240 × 320 uses MOSI 13, SCLK 14, CS 15 and DC 12.
- The display and touch controller share the `EN_RST` line, which connects to the module’s EN pin. On startup the sketch also drives GPIO2 low for 20 ms and then high. GPIO2 is separate from the reset line.
- CST816D uses I²C address `0x15`, SDA 33, SCL 32 and INT 36. The sketch polls for coordinates.
- GPIO34 connects to the onboard 3.3 V voltage divider. The `ADC` label on the IO tab identifies the pin. The sketch does not measure voltage.
- BOOT is active low on GPIO0 with 35 ms debounce. GPIO25 drives the backlight with active-high 400 Hz, 8-bit PWM.
- Open Serial Monitor at **115200** and send `?` for status. Tabs are numbered 0 to 3 from left to right, and pages start at 0. The `lcd_io=1` flag confirms the first frame was submitted and transferred without a reported SPI error. Check the actual image on the screen. The `touch=1` flag reports bus communication. The `duty` field reports timer counts. Check actual touch response and visible brightness on the display.
- Serial fields `contact`, `x` and `y` match the header. If `T: ERR` persists, use BOOT to adjust brightness and check the touch connection before resetting. If you see `BL fixed`, PWM setup or output failed and the sketch drove the pin high. For a blank screen, release BOOT, reset the board and check the model, serial log and power supply.

## Source files

[BoardConfig.h](BoardConfig.h) defines the pins and timing. [Hardware.cpp](Hardware.cpp) drives the display, touch controller and backlight. [Controls.cpp](Controls.cpp) handles button presses and gestures. [FactoryUI.cpp](FactoryUI.cpp) draws in strips of up to 16 rows and refreshes only the affected regions on a level change.

Code is covered by the [MIT license](LICENSE). The bundled Montserrat glyphs use the [SIL Open Font License 1.1](OFL.txt).
