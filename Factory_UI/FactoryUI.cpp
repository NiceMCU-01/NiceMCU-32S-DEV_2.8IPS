#include "FactoryUI.h"
#include "src/Fonts.h"
#include "src/Icons.h"
#include <stdio.h>
#include <stdlib.h>
#include <algorithm>

namespace ui {
namespace {
using Color = uint16_t;
constexpr Color rgb(uint32_t c) {
  return ((c >> 8) & 0xf800) | ((c >> 5) & 0x7e0) | ((c >> 3) & 0x1f);
}
constexpr Color ink = rgb(0x092B78), blue = rgb(0x0656D7);
constexpr Color white = 0xffff, pale = rgb(0xE8F1FF), muted = rgb(0x516583);
constexpr Color pageBg = rgb(0xF1F7FD), dotOff = rgb(0xC2D5F8);
constexpr int stripRows = 16;
alignas(4) Color buffer[board::width * stripRows];

Color mix(Color bg, Color fg, int a) {
  if (a == 0) return bg;
  if (a >= 15) return fg;
  const int b = 15 - a;
  return ((((fg >> 11) * a + (bg >> 11) * b + 7) / 15) << 11) |
         (((((fg >> 5) & 63) * a + ((bg >> 5) & 63) * b + 7) / 15) << 5) |
         (((fg & 31) * a + (bg & 31) * b + 7) / 15);
}

// The same coordinates are used for display strips and for the full canvas.
struct Canvas {
  int top, bottom;
  Color *line(int y) { return buffer + (y - top) * board::width; }

  void rect(Rect r, Color c, int radius = 0) {
    for (int y = std::max(top, r.y); y < std::min(bottom, r.y + r.h); ++y) {
      auto *row = line(y) + r.x;
      int dy = std::min(y - r.y, r.y + r.h - 1 - y);
      int pad = 0;
      if (dy < radius) {
        const int v = 2 * (radius - dy) - 1;
        const int inner = (2 * radius - 1) * (2 * radius - 1);
        for (; pad < radius; ++pad) {
          int u = 2 * (radius - pad) - 1;
          int d = u*u + v*v - inner;
          if (d <= 0) break;
          if (d < 8 * radius) {
            int a = 15 - d * 15 / (8 * radius);
            row[pad] = mix(row[pad], c, a);
            row[r.w-1-pad] = mix(row[r.w-1-pad], c, a);
          }
        }
      }
      std::fill(row + pad, row + r.w - pad, c);
    }
  }

  void mask(int x, int y, int w, int h, const uint8_t *data, Color c) {
    if (y >= bottom || y + h <= top) return;
    for (int j = std::max(y, top); j < std::min(bottom, y+h); ++j) {
      auto *row = line(j);
      for (int i = std::max(x, 0); i < std::min(x+w, board::width); ++i) {
        int idx = (j - y) * w + i - x;
        int alpha = (data[idx/2] >> ((idx & 1) ? 0 : 4)) & 15;
        if (alpha) row[i] = mix(row[i], c, alpha);
      }
    }
  }

  // Position text by its baseline. Quarter-pixel advances avoid cumulative drift.
  void text(int x, int baseline, const char *s, const font::Face &f = font::body,
            Color c = ink, int align = 0) {
    if (baseline + 6 < top || baseline - 20 >= bottom) return;
    int x4 = x * 4;
    if (align) {
      int width = 0;
      for (const char *p = s; *p; ++p)
        if (*p >= 32 && *p <= 126) width += f.glyphs[*p-32].advance4;
      x4 -= width * align / 2; // 1 = centered, 2 = right aligned
    }
    for (; *s; ++s) {
      if (*s < 32 || *s > 126) continue;
      const auto &g = f.glyphs[*s-32];
      mask((x4+2)/4 + g.x, baseline+g.y, g.width, g.height, f.coverage+g.offset, c);
      x4 += g.advance4;
    }
  }

  void row(int y, const char *label, const char *value, int x = 92) {
    text(26, y, label);
    text(x, y, value);
  }

  void header(const State &s) {
    rect({0,0,240,41}, blue);
    text(13, 27, "Factory UI", font::banner, white);
    const bool twoLines = s.badge || !s.pwmOk;
    char info[32];
    if (s.contact == Touch::Idle) {
      snprintf(info, sizeof(info), "T: WAIT");
    } else {
      snprintf(info, sizeof(info), "T: %s %03d,%03d",
               s.touchLabel(), s.lastTouch.x, s.lastTouch.y);
    }
    text(226, twoLines ? 16 : 25, info, font::body, white, 2);
    if (twoLines) {
      snprintf(info, sizeof(info), "BL  %d%%", s.brightness());
      text(226, 33, s.pwmOk ? info : "BL fixed", font::body, white, 2);
    }
  }

  void home(const State &s) {
    if (s.page == 0) {
      text(26, 78, "Device Information", font::heading);
      row(105, "Board", "NiceMCU-32S-DEV_", 87);
      text(87, 121, "2.8IPS");
      row(145, "GitHub", "NiceMCU-01", 87);
      row(170, "Display", "ST7789 240x320", 87);
      row(195, "Touch", "CST816D", 87);
      return;
    }
    text(26, 78, "System Status", font::heading);
    char value[32];
    const unsigned long t = s.uptime;
    snprintf(value, sizeof(value), "%02lu:%02lu:%02lu", t/3600, (t/60)%60, t%60);
    row(107, "Uptime", value);
    snprintf(value, sizeof(value), "%lu KB", (unsigned long)(s.freeHeap / 1024));
    row(135, "Heap", value);
    snprintf(value, sizeof(value), "%lu MB", (unsigned long)(s.flashBytes / 1048576));
    row(163, "Flash", value);
    row(191, "MCU", "ESP32");
  }

  void io(const State &s) {
    if (!s.page) {
      text(26, 78, "Board IO Map", font::heading);
      row(106, "RGB", "GPIO4/16/17");
      row(132, "BOOT", "GPIO0");
      row(158, "ADC", "GPIO34");
      rect(backlightLink, pale, 8);
      text(28, 195, "BL", font::body, blue);
      text(56, 195, "GPIO25", font::body, blue);
      text(209, 195, "Adjust  >", font::body, blue, 2);
      return;
    }
    text(26, 78, "Backlight Control", font::heading);
    text(26, 101, "Brightness", font::body, muted);
    char value[12];
    snprintf(value, sizeof(value), "%d%%", s.brightness());
    text(214, 101, value, font::body, blue, 2);
    rect({26,109,188,5}, pale, 2);
    rect({26,109,188*s.brightness()/100,5}, blue, 2);
    for (int i = 0; i <= board::lastLevel; ++i) {
      const auto r = chooser(i);
      const bool active = (i == s.level);
      rect(r, active ? blue : pale, 9);
      snprintf(value, sizeof(value), "%d%%", int(board::levels[i]));
      text(r.x+r.w/2, r.y+26, value, font::heading, active ? white : blue, 1);
    }
  }

  void wifi(int page) {
    if (page == 0) {
      text(26, 78, "Network Summary", font::heading);
      row(109, "Radio", "2.4 GHz");
      row(137, "WiFi", "802.11 b/g/n");
      row(165, "Mode", "Off");
      row(193, "Status", "Not started");
    } else {
      text(26, 78, "Connection Info", font::heading);
      row(109, "SSID", "N/A");
      row(137, "IP", "N/A");
      row(165, "RSSI", "N/A");
      text(26, 195, "Display demo only", font::body, muted);
    }
  }

  void sd(int page) {
    if (page == 0) {
      text(26, 78, "Storage Summary", font::heading);
      row(109, "Slot", "TF / MicroSD");
      row(137, "Bus", "SPI");
      row(165, "Mount", "Not started");
      row(193, "Status", "Not tested");
    } else {
      text(26, 78, "File System Status", font::heading);
      row(109, "Format", "N/A");
      row(137, "Total", "N/A");
      row(165, "Free", "N/A");
      text(26, 195, "Display demo only", font::body, muted);
    }
  }

  void card(const State &s) {
    rect({10,51,220,200}, rgb(0xEDF4FC), 14);
    rect({12,52,216,196}, rgb(0xE7F0FB), 12);
    rect(cardArea, white, 11);
    switch (s.tab) {
      case Home: home(s); break;
      case IO: io(s); break;
      case WiFi: wifi(s.page); break;
      case SD: sd(s.page); break;
    }
    rect({109,227,s.page ? 6 : 10,6}, s.page ? dotOff : blue, 3);
    rect({s.page ? 121 : 124,227,s.page ? 10 : 6,6}, s.page ? blue : dotOff, 3);
  }

  void nav(const State &s) {
    static const char *const names[] = {"Home","IO","WiFi","SD"};
    for (int i=0; i<4; ++i) {
      const int x = navCenter(i);
      bool chosen = int(s.tab) == i;
      if (chosen) rect({x-24,255,48,55}, blue, 11);
      mask(x-10, 263, 20, 20, icons::nav[i], chosen ? white : blue);
      text(x, 298, names[i], font::body, chosen ? white : ink, 1);
    }
  }
};

void region(const State &s, int start, int end, uint8_t part, Sink send) {
  for (int y = start; y < end; y += stripRows) {
    Canvas c{y, std::min(end,y+stripRows)};
    std::fill(buffer, buffer + (c.bottom-y)*board::width, pageBg);
    if (part == Header) c.header(s);
    if (part == Card) c.card(s);
    if (part == Nav) c.nav(s);
    send(y,c.bottom-y,buffer);
  }
}
} // namespace

void render(const State &s, uint8_t parts, Sink send) {
  if (parts & Header) region(s, 0, 41, Header, send);
  if (parts & Card) region(s, 41, 251, Card, send);
  if (parts & Nav) region(s, 251, 320, Nav, send);
}
} // namespace ui
