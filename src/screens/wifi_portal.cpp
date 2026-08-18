#include "screens/wifi_portal.h"
#include "context.h"
#include "core/wifi_manager.h"

void WiFiPortalDisplay::handleKey(int keyIndex) {
  AppContext &ctx = AppContext::getInstance();
  stopWebServer();
  ctx.decodedMsg = ctx.storageManager.loadTodayRecord();
  ctx.appState = STATE_EDITOR;
  ctx.registerKeyHandler(&ctx.editorDisplay);
  ctx.editorDisplay.update(ctx.decodedMsg, ctx.codeAccum);
  ctx.buzzer.trigger(LETTER_SPACE_FREQ, 150);
}

void WiFiPortalDisplay::drawSetupPortal(const char *apSSID,
                                        const char *ipAddress) {
  oled.clearBuffer();

  // Header
  oled.setFont(u8g2_font_5x7_tf);
  oled.drawStr(24, 8, "Wi-Fi Config");
  oled.drawHLine(0, 11, 128);

  // Info lines
  oled.drawStr(0, 22, "Connect to AP:");
  oled.drawStr(10, 31, apSSID);

  oled.drawStr(0, 42, "Browser URL:");
  oled.drawStr(10, 51, ipAddress);

  // Skip note
  oled.drawStr(8, 63, "* Click key to skip *");

  oled.sendBuffer();
}

void WiFiPortalDisplay::drawStatus(const char *title, const char *subtitle) {
  oled.clearBuffer();
  oled.setFont(u8g2_font_5x7_tf);

  int titleWidth = oled.getStrWidth(title);
  int subtitleWidth = oled.getStrWidth(subtitle);

  oled.drawStr((128 - titleWidth) / 2, 28, title);
  oled.drawStr((128 - subtitleWidth) / 2, 44, subtitle);

  oled.sendBuffer();
}
