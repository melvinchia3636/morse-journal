#pragma once

#include <Arduino.h>
#include <LittleFS.h>
#include <time.h>
#include <vector>
#include "constants.h"
#include "utils/display_utils.h"

struct RecordFileEntry {
  String dateStr;
  size_t size;
};

struct StorageManager {
  void begin() {
    if (!LittleFS.begin(true)) {
      Serial.println("An Error has occurred while mounting LittleFS");
      return;
    }
    Serial.println("LittleFS mounted successfully");
    
    if (!LittleFS.exists("/records")) {
      LittleFS.mkdir("/records");
    }
  }

  String getDateString() {
    time_t now;
    struct tm timeinfo;
    time(&now);
    localtime_r(&now, &timeinfo);
    char buf[64];
    strftime(buf, sizeof(buf), "%Y-%m-%d", &timeinfo);
    return String(buf);
  }

  String getTimeString() {
    time_t now;
    struct tm timeinfo;
    time(&now);
    localtime_r(&now, &timeinfo);
    char buf[64];
    strftime(buf, sizeof(buf), "%H:%M:%S", &timeinfo);
    return String(buf);
  }

  void saveTodayRecord(const String &msg) {
    String dateStr = getDateString();
    String filename = "/records/" + dateStr + ".txt";
    
    // If msg is empty, remove the file (clean session)
    if (msg.length() == 0) {
      if (LittleFS.exists(filename)) {
        LittleFS.remove(filename);
      }
      return;
    }

    File file = LittleFS.open(filename, FILE_WRITE);
    if (file) {
      file.print(msg);
      file.close();
    } else {
      Serial.println("Failed to open record file for writing");
    }
  }

  String loadTodayRecord() {
    String dateStr = getDateString();
    String filename = "/records/" + dateStr + ".txt";
    if (!LittleFS.exists(filename)) {
      return "";
    }
    File file = LittleFS.open(filename, FILE_READ);
    if (!file) {
      return "";
    }
    String content = file.readString();
    file.close();
    content.replace("\r", "");
    return content;
  }

  int getRecordFiles(std::vector<RecordFileEntry> &files) {
    files.clear();
    File root = LittleFS.open("/records");
    if (!root || !root.isDirectory()) {
      return 0;
    }
    
    File file = root.openNextFile();
    while (file) {
      if (!file.isDirectory()) {
        String name = file.name();
        size_t size = file.size();
        int lastSlash = name.lastIndexOf('/');
        if (lastSlash != -1) {
          name = name.substring(lastSlash + 1);
        }
        if (name.endsWith(".txt")) {
          name = name.substring(0, name.length() - 4);
        }
        RecordFileEntry entry;
        entry.dateStr = name;
        entry.size = size;
        files.push_back(entry);
      }
      file = root.openNextFile();
    }
    root.close();

    // Sort files in descending order (newest date first)
    for (size_t i = 0; i < files.size(); i++) {
      for (size_t j = i + 1; j < files.size(); j++) {
        if (files[i].dateStr < files[j].dateStr) {
          RecordFileEntry temp = files[i];
          files[i] = files[j];
          files[j] = temp;
        }
      }
    }
    return files.size();
  }

  int getFileContent(const String &dateStr, std::vector<String> &lines) {
    lines.clear();
    String filename = "/records/" + dateStr + ".txt";
    if (!LittleFS.exists(filename)) {
      return 0;
    }
    File file = LittleFS.open(filename, FILE_READ);
    if (!file) {
      return 0;
    }
    String content = file.readString();
    file.close();

    wrapText(content, CHARS_PER_LINE, lines);
    return lines.size();
  }

  void saveWiFi(const String &ssid, const String &pass) {
    File file = LittleFS.open("/wifi.txt", FILE_WRITE);
    if (file) {
      file.println(ssid);
      file.println(pass);
      file.close();
      Serial.println("Wi-Fi credentials saved to storage");
    } else {
      Serial.println("Failed to open /wifi.txt for writing");
    }
  }

  bool loadWiFi(String &ssid, String &pass) {
    if (!LittleFS.exists("/wifi.txt")) {
      return false;
    }
    File file = LittleFS.open("/wifi.txt", FILE_READ);
    if (!file) {
      return false;
    }
    ssid = file.readStringUntil('\n');
    ssid.trim();
    pass = file.readStringUntil('\n');
    pass.trim();
    file.close();
    return ssid.length() > 0;
  }
};
