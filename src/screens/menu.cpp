#include "screens/menu.h"
#include "context.h"

void MenuDisplay::handleKey(int keyIndex) {
  AppContext &ctx = AppContext::getInstance();
  const auto &items = MenuItem::all();
  if (keyIndex == 0) { // Dot key
    ctx.selectedMenuIndex = (ctx.selectedMenuIndex + 1) % items.size();
    update(ctx.selectedMenuIndex);
    ctx.buzzer.trigger(SIDETONE_FREQ, 50);
  } else if (keyIndex == 1) { // Dash key
    items[ctx.selectedMenuIndex]->onSelect(ctx);
  }
}

void MenuDisplay::update(int selectedIndex) {
  oled.clearBuffer();

  const auto &items = MenuItem::all();

  for (size_t i = 0; i < items.size(); i++) {
    int y = 12 + i * 16;

    // Selection pointer
    if (i == (size_t)selectedIndex) {
      oled.setFont(u8g2_font_5x7_tf);
      oled.drawStr(4, y + 8, ">");
    }

    // Draw Icon using U8g2's open iconic font library
    oled.setFont(u8g2_font_open_iconic_all_1x_t);
    oled.drawGlyph(16, y + 8, items[i]->icon);

    // Text label
    oled.setFont(u8g2_font_5x7_tf);
    oled.drawStr(30, y + 8, items[i]->label);
  }

  oled.sendBuffer();
}
