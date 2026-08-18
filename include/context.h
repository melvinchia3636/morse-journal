#pragma once

#include <Arduino.h>
#include <vector>
#include <U8g2lib.h>
#include <WebServer.h>

#include "constants.h"
#include "core/storage.h"
#include "core/buzzer.h"
#include "screens/key_handler.h"
#include "screens/editor.h"
#include "screens/menu.h"
#include "screens/menu_records.h"
#include "screens/wifi_portal.h"

struct AppContext {
  U8G2_SSD1306_128X64_NONAME_F_HW_I2C display;
  EditorDisplay editorDisplay;
  MenuDisplay menuDisplay;
  RecordsDisplay recordsDisplay;
  WiFiPortalDisplay wifiPortalDisplay;
  StorageManager storageManager;
  Buzzer buzzer;
  WebServer server;

  // Global states
  bool wifiPortalActive;
  uint16_t codeAccum;
  bool debouncedDown[2];
  String decodedMsg;
  AppState appState;
  int selectedMenuIndex;

  std::vector<RecordFileEntry> recordDates;
  int recordDatesCount;
  int selectedRecordDateIndex;
  int recordDatesScrollIndex;
  std::vector<String> recordContent;
  int recordContentCount;
  int recordContentScrollIndex;

  // Key Event Delegate
  KeyHandler* activeKeyHandler;

  static AppContext& getInstance() {
    static AppContext instance;
    return instance;
  }

  void registerKeyHandler(KeyHandler* handler) {
    activeKeyHandler = handler;
  }

private:
  AppContext() 
    : display(U8G2_R0, /* reset=*/ U8X8_PIN_NONE),
      editorDisplay(display),
      menuDisplay(display),
      recordsDisplay(display),
      wifiPortalDisplay(display),
      server(80),
      wifiPortalActive(false),
      codeAccum(1),
      debouncedDown{false, false},
      decodedMsg(""),
      appState(STATE_EDITOR),
      selectedMenuIndex(0),
      recordDatesCount(0),
      selectedRecordDateIndex(0),
      recordDatesScrollIndex(0),
      recordContentCount(0),
      recordContentScrollIndex(0),
      activeKeyHandler(&editorDisplay)
  {}

  ~AppContext() {}
  AppContext(const AppContext&) = delete;
  AppContext& operator=(const AppContext&) = delete;
};
