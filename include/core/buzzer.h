#pragma once

#include "constants.h"
#include <Arduino.h>

struct Buzzer {
  unsigned long stopMillis = 0;
  bool active = false;
  unsigned int secondFreq = 0;
  unsigned long secondDuration = 0;
  unsigned long secondStartMillis = 0;

  void begin() {
    pinMode(BUZZER_PIN, OUTPUT);
    digitalWrite(BUZZER_PIN, LOW);
  }

  void trigger(unsigned int frequency, unsigned long duration) {
    tone(BUZZER_PIN, frequency);
    stopMillis = millis() + duration;
    active = true;
  }

  void triggerDouble(unsigned int frequency, unsigned long duration) {
    trigger(frequency, duration);
    secondFreq = frequency;
    secondDuration = duration;
    secondStartMillis = millis() + (duration * 2);
  }

  void update(bool dotDown, bool dashDown) {
    if (dotDown && !lastDotDown) {
      trigger(SIDETONE_FREQ, BEEP_DOT_MS);
    } else if (dashDown && !lastDashDown) {
      trigger(SIDETONE_FREQ, BEEP_DASH_MS);
    }
    lastDotDown = dotDown;
    lastDashDown = dashDown;

    if (active && millis() >= stopMillis) {
      noTone(BUZZER_PIN);
      active = false;
    }
    if (secondStartMillis > 0 && millis() >= secondStartMillis) {
      trigger(secondFreq, secondDuration);
      secondStartMillis = 0;
    }
  }

private:
  bool lastDotDown = false;
  bool lastDashDown = false;
};
