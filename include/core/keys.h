#pragma once

#include <Arduino.h>
#include "constants.h"
#include "context.h"

// Main keys input processing loop
inline void handleKeys() {
  AppContext &ctx = AppContext::getInstance();
  static bool wasDown[2] = {false, false};
  static bool sawBoth = false;
  static bool lastPhysState[2] = {false, false};
  static unsigned long lastStateChange[2] = {0, 0};
  static unsigned long bothDownStart = 0;

  int pins[2] = {DOT_PIN, DASH_PIN};
  unsigned long now = millis();

  for (int i = 0; i < 2; i++) {
    bool rawDown = (digitalRead(pins[i]) == LOW);
    if (rawDown != lastPhysState[i]) {
      lastPhysState[i] = rawDown;
      lastStateChange[i] = now;
    }
    if ((now - lastStateChange[i]) >= DEBOUNCE_MS) {
      ctx.debouncedDown[i] = rawDown;
    }
  }

  if (ctx.debouncedDown[0] && ctx.debouncedDown[1]) {
    if (bothDownStart == 0) {
      bothDownStart = now;
    }
    if ((now - bothDownStart) >= OVERLAP_THRESHOLD_MS) {
      sawBoth = true;
    }
  } else {
    bothDownStart = 0;
  }

  for (int i = 0; i < 2; i++) {
    if (ctx.debouncedDown[i] && !wasDown[i]) {
      wasDown[i] = true;
    } else if (!ctx.debouncedDown[i] && wasDown[i]) {
      if (!sawBoth) {
        if (ctx.activeKeyHandler != nullptr) {
          ctx.activeKeyHandler->handleKey(i);
        }
      }
      wasDown[i] = false;
    }
  }

  if (!wasDown[0] && !wasDown[1]) {
    sawBoth = false;
  }
}
