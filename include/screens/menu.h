#pragma once

#include "key_handler.h"
#include <Arduino.h>
#include <U8g2lib.h>
#include <algorithm>
#include <vector>

struct AppContext;

struct MenuItem {
  const char *label;
  uint16_t icon;
  int index;

  MenuItem(const char *label, uint16_t icon, int index)
      : label(label), icon(icon), index(index) {
    registry().push_back(this);
  }

  virtual void onSelect(AppContext &ctx) = 0;
  virtual ~MenuItem() {}

  static std::vector<MenuItem *> &all() {
    auto &items = registry();
    std::sort(items.begin(), items.end(),
              [](MenuItem *a, MenuItem *b) { return a->index < b->index; });
    return items;
  }

private:
  static std::vector<MenuItem *> &registry() {
    static std::vector<MenuItem *> items;
    return items;
  }
};

struct MenuDisplay : public KeyHandler {
  U8G2 &oled;

  MenuDisplay(U8G2 &display) : oled(display) {}

  void handleKey(int keyIndex) override;
  void update(int selectedIndex);
};
