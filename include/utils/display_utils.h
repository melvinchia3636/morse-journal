#pragma once

#include <Arduino.h>
#include <U8g2lib.h>
#include <vector>

inline void wrapText(const String &text, int limit, std::vector<String> &lines) {
  lines.clear();
  int msgLen = text.length();
  int startIdx = 0;

  if (msgLen == 0) {
    return;
  }

  while (startIdx < msgLen) {
    int nextNewline = text.indexOf('\n', startIdx);
    int endParagraph = (nextNewline == -1) ? msgLen : nextNewline;
    String paragraph = text.substring(startIdx, endParagraph);

    int pLen = paragraph.length();
    int pStart = 0;

    if (pLen == 0) {
      lines.push_back("");
    } else {
      while (pStart < pLen) {
        if (pLen - pStart <= limit) {
          lines.push_back(paragraph.substring(pStart));
          break;
        }

        int endIdx = pStart + limit;
        int spaceIdx = -1;
        for (int j = endIdx; j > pStart; j--) {
          if (paragraph[j] == ' ') {
            spaceIdx = j;
            break;
          }
        }

        if (spaceIdx != -1) {
          lines.push_back(paragraph.substring(pStart, spaceIdx));
          pStart = spaceIdx + 1;
        } else {
          lines.push_back(paragraph.substring(pStart, endIdx));
          pStart = endIdx;
        }
      }
    }

    if (nextNewline == -1) {
      break;
    }
    startIdx = nextNewline + 1;
    // Special case: if the text ends with a newline, push an empty line
    if (startIdx == msgLen) {
      lines.push_back("");
    }
  }
}

inline void drawTextLines(U8G2 &oled, const std::vector<String> &lines, int startLine, int maxLines, int lineHeight, int startY, int cursorIdx = -1, int charWidth = 5) {
  int printCount = 0;
  int totalLines = lines.size();
  for (int i = startLine; i < totalLines && printCount < maxLines; i++) {
    int y = startY + printCount * lineHeight;
    int baselineY = y + lineHeight - 1;
    oled.drawStr(0, baselineY, lines[i].c_str());
    if (i == cursorIdx) {
      if ((millis() / 500) % 2 == 0) {
        int cursorX = lines[i].length() * charWidth;
        oled.drawStr(cursorX, baselineY, "_");
      }
    }
    printCount++;
  }
}
