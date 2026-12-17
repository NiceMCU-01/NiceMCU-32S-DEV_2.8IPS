#pragma once
#include "BoardConfig.h"

namespace ui {
enum Tab : uint8_t { Home, IO, WiFi, SD };
enum Dirty : uint8_t { None = 0, Header = 1, Card = 2, Nav = 4, All = 7 };
enum class Touch { Idle, Down, Up, Fault };

struct Point { int16_t x, y; };
struct Rect {
  int x, y, w, h;
  bool contains(Point p) const {
    return p.x >= x && p.x < x + w && p.y >= y && p.y < y + h;
  }
};

constexpr Rect cardArea{13, 51, 214, 193};
constexpr Rect backlightLink{20, 170, 200, 40};
constexpr Rect chooser(int i) {
  return {25 + (i % 2) * 98, 124 + (i / 2) * 48, 92, 42};
}
constexpr int navCenter(int i) { return 37 + (i * 166 + 1) / 3; }

struct State {
  Tab tab = Home;
  int page = 0;
  int level = board::lastLevel;
  bool badge = false;
  bool touchOk = true;
  Touch contact = Touch::Idle;
  Point lastTouch{};
  bool pwmOk = true;
  uint32_t uptime = 0, freeHeap = 0, flashBytes = 0;
  int brightness() const { return board::levels[level]; }
  const char *touchLabel() const {
    switch (contact) {
      case Touch::Down: return "DOWN";
      case Touch::Up: return "UP";
      case Touch::Fault: return "ERR";
      default: return "WAIT";
    }
  }
  bool onControl() const { return tab == IO && page == 1; }
};

class Controller {
 public:
  State state;
  void button(bool down, uint32_t now);
  void touch(Touch type, Point p, uint32_t now);
  void tick(uint32_t now);
  bool takeBrightnessChange();
  uint8_t takeDirty();
  void invalidate(uint8_t parts) { dirty |= parts; }
 private:
  uint8_t dirty = All;
  bool levelPending = false;
  uint32_t badgeAt = 0;
  int rawKey = -1, stableKey = -1;
  bool armed = false, keyDown = false;
  uint32_t rawAt = 0, pressAt = 0;
  bool tracking = false, cancelled = false, moved = false;
  Point start{}, last{};
  uint32_t touchedAt = 0;
  void selectLevel(int index, uint32_t now);
  void tap(Point p, uint32_t now);
  void changePage(int page);
};
}  // namespace ui
