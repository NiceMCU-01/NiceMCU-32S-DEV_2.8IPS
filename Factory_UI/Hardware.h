#pragma once
#include "Controls.h"

namespace hardware {
void beginDisplay();
bool displayReady();
void sendStrip(int y, int rows, uint16_t *pixels);
bool beginTouch();
ui::Touch readTouch(ui::Point &point);
bool beginLight();
bool setLight(int percent);
}  // namespace hardware
