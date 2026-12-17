#include "Controls.h"
#include <stdlib.h>

namespace ui {
void Controller::selectLevel(int index, uint32_t now) {
  if (index < 0 || index > board::lastLevel) return;
  state.level = index;
  levelPending = true;
  state.badge = true;
  badgeAt = now;
  invalidate(Header);
  if (state.onControl()) invalidate(Card);
}

void Controller::button(bool down, uint32_t now) {
  // Wait for a stable release at startup. Never auto-repeat a held key.
  if (rawKey != int(down)) {
    rawKey = down;
    rawAt = now;
  }
  if (stableKey == rawKey || now - rawAt < board::debounceMs) return;
  stableKey = rawKey;
  if (down) {
    if (armed) {
      keyDown = true;
      pressAt = rawAt;
    }
  } else {
    armed = true;
    if (!keyDown) return;
    keyDown = false;
    const bool held = rawAt - pressAt >= board::holdMs;
    const int next = (held || state.level == 0) ? board::lastLevel : state.level - 1;
    selectLevel(next, now);
  }
}

void Controller::changePage(int page) {
  if (page != state.page && page >= 0 && page <= 1) {
    state.page = page;
    invalidate(Card);
  }
}

void Controller::tap(Point p, uint32_t now) {
  if (p.y >= 250) {
    // Split at the midpoints so the whole navigation strip is usable.
    state.tab = p.x < 65 ? Home : p.x < 120 ? IO : p.x < 175 ? WiFi : SD;
    state.page = 0;
    invalidate(Card | Nav);
    return;
  }
  if (!cardArea.contains(p)) return;
  if (p.y >= 216 && p.x >= 81 && p.x < 159) {
    changePage(p.x < 120 ? 0 : 1);
  } else if (state.tab == IO && state.page == 0 && backlightLink.contains(p)) {
    changePage(1);
  } else if (state.onControl()) {
    for (int i = 0; i <= board::lastLevel; ++i) {
      if (chooser(i).contains(p)) {
        selectLevel(i, now);
        return;
      }
    }
  }
}

void Controller::touch(Touch type, Point p, uint32_t now) {
  if (type == Touch::Idle) return;
  // The CST816D reports no position on release. Keep the last valid point
  // even when the gesture is cancelled or ends outside the original target.
  const bool changed = type == Touch::Down &&
                       (p.x != state.lastTouch.x || p.y != state.lastTouch.y);
  if (state.contact != type || changed) invalidate(Header);
  state.contact = type;
  if (type == Touch::Down) state.lastTouch = p;

  if (type == Touch::Fault) {
    tracking = false;
    cancelled = true; // A failed transaction must not turn into a tap.
    return;
  }
  if (type == Touch::Down) {
    if (cancelled) return;
    if (!tracking) {
      tracking = true;
      touchedAt = now;
      start = p;
      moved = false;
    }
    last = p;
    if (abs(last.x - start.x) > 10 || abs(last.y - start.y) > 10) moved = true;
    return;
  }
  cancelled = false;
  if (!tracking) return;
  tracking = false;
  const int dx = last.x - start.x, dy = last.y - start.y;
  if (cardArea.contains(start) && abs(dx) >= 32 && abs(dx) > abs(dy) * 2) {
    changePage(state.page + (dx < 0 ? 1 : -1));
  } else if (!moved && now - touchedAt < 750) {
    tap(start, now);
  }
}

void Controller::tick(uint32_t now) {
  if (state.badge && now - badgeAt >= board::badgeMs) {
    state.badge = false;
    invalidate(Header);
  }
}

bool Controller::takeBrightnessChange() {
  bool result = levelPending;
  levelPending = false;
  return result;
}

uint8_t Controller::takeDirty() {
  uint8_t result = dirty;
  dirty = None;
  return result;
}
}  // namespace ui
