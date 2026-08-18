#pragma once

#include <Arduino.h>
#include <U8g2lib.h>
#include <vector>
#include "core/storage.h"
#include "key_handler.h"

struct RecordsDisplay : public KeyHandler {
  U8G2 &oled;

  RecordsDisplay(U8G2 &display) : oled(display) {}

  void handleKey(int keyIndex) override;
  String formatSize(size_t bytes);
  void drawList(const std::vector<RecordFileEntry> &dates, int selectedIndex, int scrollIndex, size_t totalBytes, size_t usedBytes);
  void drawDetail(const String &dateStr, const std::vector<String> &records, int scrollIndex);
};
