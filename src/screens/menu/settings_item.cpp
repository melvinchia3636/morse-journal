#include "screens/menu.h"
#include "context.h"

class SettingsItem final : public MenuItem {
public:
  SettingsItem() : MenuItem("Settings", 282, 1) {}

  void onSelect(AppContext &ctx) override {
    Serial.println("Selected Menu Item: Settings");
    ctx.buzzer.trigger(SIDETONE_FREQ, 150);
  }
};

static SettingsItem g_SettingsItem;
