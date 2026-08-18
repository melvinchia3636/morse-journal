#pragma once

#include <Arduino.h>
#include "constants.h"
#include "utils/morse_utils.h"
#include "context.h"

inline void handleSend() {
  AppContext &ctx = AppContext::getInstance();
  if (ctx.appState != STATE_EDITOR) return;

  static bool bothLast = false;
  static unsigned long bothSince = 0;
  static unsigned long lastTapTime = 0;
  static int tapCount = 0;
  const unsigned long TAP_TIMEOUT_MS = 250;

  static bool bothActive = false;
  static unsigned long bothActiveStart = 0;

  unsigned long now = millis();
  bool rawBoth = ctx.debouncedDown[0] && ctx.debouncedDown[1];

  if (rawBoth) {
    if (bothActiveStart == 0) {
      bothActiveStart = now;
    }
    if ((now - bothActiveStart) >= OVERLAP_THRESHOLD_MS) {
      bothActive = true;
    }
  } else {
    bothActiveStart = 0;
    bothActive = false;
  }

  bool both = bothActive;

  if (both && !bothLast) {
    bothSince = now;
  }

  // 1. Process release of both keys
  if (!both && bothLast) {
    unsigned long holdDuration = now - bothSince;
    if (holdDuration >= HOLD_CLEAR_MS) {
      ctx.appState = STATE_MENU;
      ctx.registerKeyHandler(&ctx.menuDisplay);
      ctx.selectedMenuIndex = 0;
      ctx.menuDisplay.update(ctx.selectedMenuIndex);
      ctx.buzzer.trigger(LETTER_SPACE_FREQ, 200);
      tapCount = 0; // Cancel any pending taps
    } else if (holdDuration < HOLD_SEND_MS) {
      tapCount++;
      lastTapTime = now;
    }
  }

  // 2. Process pending tap timeout
  if (tapCount > 0 && (now - lastTapTime >= TAP_TIMEOUT_MS)) {
    if (tapCount == 1) {
      if (ctx.codeAccum > 1) {
        String out = morseToText(ctx.codeAccum);
        if (out.length() > 0) {
          ctx.decodedMsg += out;
          ctx.codeAccum = 1;
          ctx.storageManager.saveTodayRecord(ctx.decodedMsg);
          ctx.buzzer.trigger(LETTER_SPACE_FREQ, BEEP_SPACE_MS);
        } else {
          // Undecodable: play error beep and leave codeAccum alone
          ctx.buzzer.trigger(ERROR_FREQ, BEEP_ERROR_MS);
        }
      } else {
        // Empty buffer letter space trigger
        ctx.buzzer.trigger(LETTER_SPACE_FREQ, BEEP_SPACE_MS);
      }
      ctx.editorDisplay.update(ctx.decodedMsg, ctx.codeAccum);
    } else if (tapCount == 2) {
      if (ctx.codeAccum == 1) {
        ctx.decodedMsg += " ";
        ctx.storageManager.saveTodayRecord(ctx.decodedMsg);
        ctx.buzzer.trigger(WORD_SPACE_FREQ, BEEP_SPACE_MS);
      } else {
        ctx.buzzer.trigger(ERROR_FREQ, BEEP_ERROR_MS);
      }
      ctx.editorDisplay.update(ctx.decodedMsg, ctx.codeAccum);
    } else if (tapCount >= 3) {
      if (ctx.codeAccum > 1) {
        ctx.codeAccum = ctx.codeAccum >> 1;
        ctx.buzzer.triggerDouble(BACKSPACE_FREQ, BEEP_BACKSPACE_MS);
      } else if (ctx.decodedMsg.length() > 0) {
        ctx.decodedMsg.remove(ctx.decodedMsg.length() - 1);
        ctx.storageManager.saveTodayRecord(ctx.decodedMsg);
        ctx.buzzer.triggerDouble(BACKSPACE_FREQ, BEEP_BACKSPACE_MS);
      }
      ctx.editorDisplay.update(ctx.decodedMsg, ctx.codeAccum);
    }
    tapCount = 0;
  }

  bothLast = both;
}
