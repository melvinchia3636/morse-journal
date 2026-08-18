#pragma once

#include <Arduino.h>
#include <U8g2lib.h>
#include "key_handler.h"

struct EditorDisplay : public KeyHandler {
  U8G2 &oled;

  EditorDisplay(U8G2 &display) : oled(display) {}

  void handleKey(int keyIndex) override;
  void begin();
  void update(const String &decodedMsg, uint16_t codeAccum);
  void blink();

private:
  bool lastCursorState = false;
};
