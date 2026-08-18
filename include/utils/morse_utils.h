#pragma once

#include <Arduino.h>
#include "constants.h"

inline String getMorseString(uint16_t code) {
  if (code <= 1)
    return "";
  String result = "";
  int msb = 15;
  while (msb >= 0 && !(code & (1 << msb))) {
    msb--;
  }
  for (int i = msb - 1; i >= 0; i--) {
    if (code & (1 << i)) {
      result += "-";
    } else {
      result += ".";
    }
  }
  return result;
}

inline const char *lookupSingleMorse(uint16_t code) {
  for (size_t i = 0; i < MORSE_COUNT; i++) {
    if (code == MORSE_TABLE[i].code)
      return MORSE_TABLE[i].output;
  }
  return nullptr;
}

inline String morseToText(uint16_t code) {
  if (code <= 1)
    return "";
  const char *out = lookupSingleMorse(code);
  if (out != nullptr) {
    return String(out);
  }
  return "";
}
