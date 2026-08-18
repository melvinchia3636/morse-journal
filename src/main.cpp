#include "constants.h"
#include "context.h"
#include "core/keys.h"
#include "core/send.h"
#include "core/wifi_manager.h"
#include <Arduino.h>
#include <Wire.h>

void setup() {
  Serial.begin(115200);
  pinMode(DOT_PIN, INPUT_PULLUP);
  pinMode(DASH_PIN, INPUT_PULLUP);

  AppContext &ctx = AppContext::getInstance();
  ctx.buzzer.begin();

  Wire.begin(6, 7); // SDA = 6, SCL = 7
  ctx.editorDisplay.begin();

  ctx.storageManager.begin();

  initWiFi();
}

void loop() {
  AppContext &ctx = AppContext::getInstance();

  handleKeys();
  handleWiFi();
  handleSend();
  ctx.buzzer.update(ctx.debouncedDown[0], ctx.debouncedDown[1]);
  ctx.editorDisplay.blink();
}
