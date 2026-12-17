// NiceMCU-32S-DEV_2.8IPS | Factory UI 2.0.2 | Arduino ESP32 3.x
// Select ESP32 Dev Module. This sketch uses only the ESP32 board package.
#include <Arduino.h>
#include "FactoryUI.h"
#include "Hardware.h"

ui::Controller controls;
bool busStarted = false;

void reportStatus() {
  const auto &s = controls.state;
  Serial.printf("[FactoryUI] tab=%d page=%d light=%d%% pwm=%d duty=%lu hz=%lu touch=%d boot=%d lcd_io=%d uptime=%lu contact=%s x=%d y=%d\n",
                int(s.tab), s.page, s.brightness(), s.pwmOk,
                s.pwmOk ? (unsigned long)ledcRead(board::backlight) : 0UL,
                s.pwmOk ? (unsigned long)ledcReadFreq(board::backlight) : 0UL,
                s.touchOk, digitalRead(board::boot), hardware::displayReady(), (unsigned long)s.uptime,
                s.touchLabel(), s.lastTouch.x, s.lastTouch.y);
}

void setup() {
  Serial.begin(115200);
  Serial.println("NiceMCU Factory UI 2.0.2 | Arduino | ? = status");
  pinMode(board::boot, INPUT_PULLUP);
  auto &s = controls.state;
  s.pwmOk = hardware::beginLight();
  hardware::beginDisplay();
  busStarted = hardware::beginTouch();
  ui::Point probe{};
  s.contact = busStarted ? hardware::readTouch(probe) : ui::Touch::Fault;
  s.touchOk = s.contact != ui::Touch::Fault;
  if (s.contact == ui::Touch::Down) s.lastTouch = probe;
  s.flashBytes = ESP.getFlashChipSize();
  s.freeHeap = ESP.getFreeHeap();
  ui::render(s, controls.takeDirty(), hardware::sendStrip);
  reportStatus();
}

void loop() {
  static uint32_t touchAt = 0, secondAt = 0, retryAt = 0;
  static uint8_t failures = 0;
  const uint32_t now = millis();
  bool report = false;
  auto &s = controls.state;
  controls.button(digitalRead(board::boot) == LOW, now);
  if (!busStarted && now - retryAt >= 2000) {
    retryAt = now;
    busStarted = hardware::beginTouch();
  }
  if (busStarted && now - touchAt >= (s.touchOk ? 10U : 40U)) {
    touchAt = now;
    ui::Point pt{};
    const auto event = hardware::readTouch(pt);
    const bool wasOK = s.touchOk;
    if (event == ui::Touch::Fault) {
      if (failures < 8) ++failures;
      if (failures == 8) s.touchOk = false;
    } else {
      failures = 0;
      s.touchOk = true;
    }
    if (wasOK != s.touchOk) controls.invalidate(ui::Header);
    const auto tab = s.tab;
    const int page = s.page;
    const auto previous = s.contact;
    controls.touch(event, pt, now);
    report = previous != s.contact || tab != s.tab || page != s.page || wasOK != s.touchOk;
  }

  if (now - secondAt >= 1000) {
    const uint32_t seconds = (now - secondAt) / 1000;
    secondAt += seconds * 1000;
    s.uptime += seconds;
    s.freeHeap = ESP.getFreeHeap();
    if (s.tab == ui::Home && s.page == 1) controls.invalidate(ui::Card);
  }
  controls.tick(now);
  if (controls.takeBrightnessChange()) {
    s.pwmOk = hardware::setLight(s.brightness());
    if (!s.pwmOk) s.level = board::lastLevel;
    report = true;
  }
  const uint8_t parts = controls.takeDirty();
  if (parts) ui::render(s, parts, hardware::sendStrip);
  // LEDC latches the new duty on the next 400 Hz period (2.5 ms).
  delay(report ? 4 : 3);
  if (Serial.available() && Serial.read() == '?') report = true;
  if (report) reportStatus();
}
