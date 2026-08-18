#pragma once

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include "constants.h"
#include "core/storage.h"
#include "context.h"

inline void stopWebServer() {
  AppContext &ctx = AppContext::getInstance();
  if (ctx.wifiPortalActive) {
    ctx.server.stop();
    WiFi.softAPdisconnect(true);
    WiFi.mode(WIFI_STA);
    ctx.wifiPortalActive = false;
    Serial.println("AP Web Server stopped and AP disabled");
  }
}

inline void initWiFi() {
  AppContext &ctx = AppContext::getInstance();
  String ssid = "";
  String pass = "";
  bool hasSavedWiFi = ctx.storageManager.loadWiFi(ssid, pass);
  bool connected = false;

  if (hasSavedWiFi) {
    ctx.wifiPortalDisplay.drawStatus("Connecting...", ssid.c_str());
    Serial.printf("Connecting to saved Wi-Fi: %s\n", ssid.c_str());
    WiFi.begin(ssid.c_str(), pass.c_str());
    unsigned long startAttempt = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - startAttempt < 8000) {
      delay(100);
    }
    if (WiFi.status() == WL_CONNECTED) {
      connected = true;
      WiFi.softAPdisconnect(true);
      WiFi.mode(WIFI_STA);
      ctx.wifiPortalDisplay.drawStatus("Connected!", "Syncing time...");
      configTime(0, 0, NTP_SERVER);
      setenv("TZ", TZ_INFO, 1);
      tzset();
      delay(1500);
    } else {
      Serial.println("Wi-Fi connection timed out");
    }
  } else {
    Serial.println("No Wi-Fi credentials saved in storage");
  }

  if (!connected) {
    WiFi.mode(WIFI_AP);
    WiFi.softAP("Morse-Keyer-Setup");
    IPAddress myIP = WiFi.softAPIP();
    String ipStr = "http://" + myIP.toString();

    ctx.server.on("/", HTTP_GET, []() {
      String html = "<!DOCTYPE html><html><head><title>Wi-Fi Config</title>"
                    "<meta name='viewport' content='width=device-width, initial-scale=1'>"
                    "<style>body{font-family:sans-serif;margin:20px;background-color:#f0f0f0;}"
                    "h2{color:#333;}form{background:white;padding:20px;border-radius:8px;box-shadow:0 0 10px rgba(0,0,0,0.1);}"
                    "input{width:100%;padding:8px;margin:8px 0;border:1px solid #ccc;border-radius:4px;box-sizing:border-box;}"
                    "button{background:#4CAF50;color:white;border:none;padding:10px 15px;border-radius:4px;cursor:pointer;}</style>"
                    "</head><body><h2>Configure Morse Keyer Wi-Fi</h2>"
                    "<form action='/save' method='POST'>"
                    "<label>SSID:</label><input type='text' name='ssid' required placeholder='SSID'>"
                    "<label>Password:</label><input type='password' name='pass' placeholder='Password'>"
                    "<button type='submit'>Save and Restart</button></form></body></html>";
      AppContext::getInstance().server.send(200, "text/html", html);
    });

    ctx.server.on("/save", HTTP_POST, []() {
      AppContext &innerCtx = AppContext::getInstance();
      String reqSsid = innerCtx.server.arg("ssid");
      String reqPass = innerCtx.server.arg("pass");
      innerCtx.server.send(200, "text/html", "<!DOCTYPE html><html><body><h2>Saved! Restarting...</h2></body></html>");
      delay(1000);
      innerCtx.storageManager.saveWiFi(reqSsid, reqPass);
      ESP.restart();
    });

    ctx.server.begin();
    ctx.wifiPortalActive = true;
    ctx.appState = STATE_WIFI_PORTAL;
    ctx.registerKeyHandler(&ctx.wifiPortalDisplay);
    ctx.wifiPortalDisplay.drawSetupPortal("Morse-Keyer-Setup", ipStr.c_str());
  } else {
    ctx.decodedMsg = ctx.storageManager.loadTodayRecord();
    ctx.appState = STATE_EDITOR;
    ctx.registerKeyHandler(&ctx.editorDisplay);
    ctx.editorDisplay.update(ctx.decodedMsg, ctx.codeAccum);
  }
}

inline void handleWiFi() {
  AppContext &ctx = AppContext::getInstance();
  if (ctx.wifiPortalActive) {
    ctx.server.handleClient();
    
    // Automatically turn off AP portal and boot to editor after 3 minutes of inactivity
    if (millis() > 180000) {
      stopWebServer();
      ctx.decodedMsg = ctx.storageManager.loadTodayRecord();
      ctx.appState = STATE_EDITOR;
      ctx.registerKeyHandler(&ctx.editorDisplay);
      ctx.editorDisplay.update(ctx.decodedMsg, ctx.codeAccum);
    }
  }
}
