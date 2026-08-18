#include "screens/editor.h"
#include "constants.h"
#include "context.h"
#include "utils/display_utils.h"
#include "utils/morse_utils.h"

void EditorDisplay::handleKey(int keyIndex) {
  AppContext &ctx = AppContext::getInstance();
  ctx.codeAccum = (ctx.codeAccum << 1) | (keyIndex == 0 ? 0 : 1);
  update(ctx.decodedMsg, ctx.codeAccum);
}

void EditorDisplay::begin() { oled.begin(); }

void EditorDisplay::blink() {
  AppContext &ctx = AppContext::getInstance();

  if (ctx.appState != STATE_EDITOR) {
    return;
  }

  bool currentCursorState = (millis() / 500) % 2 == 0;
  if (currentCursorState != lastCursorState) {
    lastCursorState = currentCursorState;
    update(ctx.decodedMsg, ctx.codeAccum);
  }
}

void EditorDisplay::update(const String &decodedMsg, uint16_t codeAccum) {
  oled.clearBuffer();

  // Set typical monospaced terminal font
  oled.setFont(u8g2_font_5x7_tf);

  // Word wrap decodedMsg into lines using the shared utility
  std::vector<String> lines;
  wrapText(decodedMsg, CHARS_PER_LINE, lines);
  int lineCount = lines.size();

  // Keep only the latest visible lines
  int startLine = 0;
  if (lineCount > MAX_VISIBLE_LINES) {
    startLine = lineCount - MAX_VISIBLE_LINES;
  }

  // Render visible lines and cursor using the shared utility
  drawTextLines(oled, lines, startLine, MAX_VISIBLE_LINES, 7, 0, lineCount - 1);

  if (lineCount == 0) {
    if ((millis() / 500) % 2 == 0) {
      oled.drawStr(0, 6, "_");
    }
  }

  // 1px horizontal separator line
  oled.drawHLine(0, 53, 128);

  // Raw Morse input buffer at the bottom
  oled.drawStr(0, 62, getMorseString(codeAccum).c_str());

  oled.sendBuffer();
}
