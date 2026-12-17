#pragma once
#include "Controls.h"

namespace ui {
// RGB565 in native byte order. The receiver consumes each strip synchronously.
using Sink = void (*)(int y, int rows, uint16_t *pixels);
void render(const State &state, uint8_t parts, Sink send);
}  // namespace ui
