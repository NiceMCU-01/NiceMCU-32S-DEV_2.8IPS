#pragma once
#include <stdint.h>

// NiceMCU-32S-DEV_2.8IPS, original ESP32 (not the C5 or T5).
namespace board {
constexpr int width = 240, height = 320;
constexpr int mosi = 13, sclk = 14, cs = 15, dc = 12;
// The LCD and touch controller share EN_RST with the ESP32 module's EN pin.
constexpr int startupPulse = 2;  // GPIO2 pulse retained from the original sketch.
constexpr uint32_t spiHz = 24000000;
constexpr int sda = 33, scl = 32, touchIrq = 36;
constexpr uint8_t touchAddress = 0x15;
constexpr int backlight = 25, boot = 0;
constexpr uint32_t pwmHz = 400;
constexpr uint8_t levels[] = {25, 57, 75, 100};
constexpr int lastLevel = sizeof(levels) / sizeof(levels[0]) - 1;
constexpr uint32_t debounceMs = 35, holdMs = 1200, badgeMs = 1500;
}  // namespace board
