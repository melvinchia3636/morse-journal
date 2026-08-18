#pragma once

#include <Arduino.h>
#include <U8g2lib.h>
#include "key_handler.h"

struct WiFiPortalDisplay : public KeyHandler {
  U8G2 &oled;

  WiFiPortalDisplay(U8G2 &display) : oled(display) {}

  void handleKey(int keyIndex) override;
  void drawSetupPortal(const char* apSSID, const char* ipAddress);
  void drawStatus(const char* title, const char* subtitle);
};
