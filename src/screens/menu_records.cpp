#include "screens/menu_records.h"
#include "context.h"
#include "screens/menu.h"
#include "utils/display_utils.h"

void RecordsDisplay::handleKey(int keyIndex) {
  AppContext &ctx = AppContext::getInstance();
  if (ctx.appState == STATE_RECORDS_LIST) {
    if (keyIndex == 0) { // Dot key
      ctx.selectedRecordDateIndex =
          (ctx.selectedRecordDateIndex + 1) % (ctx.recordDatesCount + 1);
      if (ctx.selectedRecordDateIndex >= ctx.recordDatesScrollIndex + 4) {
        ctx.recordDatesScrollIndex = ctx.selectedRecordDateIndex - 3;
      } else if (ctx.selectedRecordDateIndex < ctx.recordDatesScrollIndex) {
        ctx.recordDatesScrollIndex = ctx.selectedRecordDateIndex;
      }
      drawList(ctx.recordDates, ctx.selectedRecordDateIndex,
               ctx.recordDatesScrollIndex, LittleFS.totalBytes(),
               LittleFS.usedBytes());
      ctx.buzzer.trigger(SIDETONE_FREQ, 50);
    } else if (keyIndex == 1) {               // Dash key
      if (ctx.selectedRecordDateIndex == 0) { // Go Back
        ctx.appState = STATE_MENU;
        ctx.registerKeyHandler(&ctx.menuDisplay);
        ctx.selectedMenuIndex = 0;
        ctx.menuDisplay.update(ctx.selectedMenuIndex);
        ctx.buzzer.trigger(LETTER_SPACE_FREQ, 80);
      } else {
        ctx.recordContentCount = ctx.storageManager.getFileContent(
            ctx.recordDates[ctx.selectedRecordDateIndex - 1].dateStr,
            ctx.recordContent);
        ctx.recordContentScrollIndex = 0;
        ctx.appState = STATE_RECORD_DETAIL;
        drawDetail(ctx.recordDates[ctx.selectedRecordDateIndex - 1].dateStr,
                   ctx.recordContent, ctx.recordContentScrollIndex);
        ctx.buzzer.trigger(LETTER_SPACE_FREQ, 80);
      }
    }
  } else if (ctx.appState == STATE_RECORD_DETAIL) {
    if (keyIndex == 0) { // Dot key
      if (ctx.recordContentCount > 6) {
        ctx.recordContentScrollIndex = (ctx.recordContentScrollIndex + 1);
        if (ctx.recordContentScrollIndex + 6 > ctx.recordContentCount) {
          ctx.recordContentScrollIndex = 0;
        }
      }
      drawDetail(ctx.recordDates[ctx.selectedRecordDateIndex - 1].dateStr,
                 ctx.recordContent, ctx.recordContentScrollIndex);
      ctx.buzzer.trigger(SIDETONE_FREQ, 50);
    } else if (keyIndex == 1) { // Dash key
      ctx.appState = STATE_RECORDS_LIST;
      drawList(ctx.recordDates, ctx.selectedRecordDateIndex,
               ctx.recordDatesScrollIndex, LittleFS.totalBytes(),
               LittleFS.usedBytes());
      ctx.buzzer.trigger(LETTER_SPACE_FREQ, 80);
    }
  }
}

String RecordsDisplay::formatSize(size_t bytes) {
  if (bytes < 1024) {
    return String(bytes) + "B";
  } else {
    return String((float)bytes / 1024.0, 1) + "K";
  }
}

void RecordsDisplay::drawList(const std::vector<RecordFileEntry> &dates,
                              int selectedIndex, int scrollIndex,
                              size_t totalBytes, size_t usedBytes) {
  oled.clearBuffer();

  int dateCount = dates.size();

  // Draw Disk Progress Bar at the top (y = 0 to 11)
  float usedPct = 0.0f;
  if (totalBytes > 0) {
    usedPct = (float)usedBytes / totalBytes;
  }

  // Print disk stats text: e.g. "12K/2M"
  char diskBuf[64];
  snprintf(diskBuf, sizeof(diskBuf), "%s/%s", formatSize(usedBytes).c_str(),
           formatSize(totalBytes).c_str());
  oled.setFont(u8g2_font_5x7_tf);
  int statsWidth = oled.getStrWidth(diskBuf);

  // Calculate dynamic bar width with a clean 8px gap
  int barWidth = 120 - statsWidth - 8;
  if (barWidth < 10)
    barWidth = 10;

  // Draw bar outline
  oled.drawFrame(4, 2, barWidth, 6);
  // Draw filled bar
  int filledWidth = (int)(barWidth * usedPct);
  if (filledWidth > barWidth)
    filledWidth = barWidth;
  if (filledWidth > 0) {
    oled.drawBox(4, 2, filledWidth, 6);
  }

  // Right-align disk stats
  oled.drawStr(124 - statsWidth, 8, diskBuf);

  // Separator line
  oled.drawHLine(0, 11, 128);

  // Draw scrollable list starting from y = 12
  const int VISIBLE_ITEMS = 4;
  for (int i = 0; i < VISIBLE_ITEMS; i++) {
    int itemIdx = scrollIndex + i;
    if (itemIdx >= dateCount + 1)
      break;

    int y = 12 + i * 13;

    // Selection pointer
    if (itemIdx == selectedIndex) {
      oled.setFont(u8g2_font_5x7_tf);
      oled.drawStr(4, y + 10, ">");
    }

    // Draw Icon and text
    if (itemIdx == 0) {
      oled.setFont(u8g2_font_open_iconic_all_1x_t);
      oled.drawGlyph(16, y + 10, 74); // circle left arrow

      oled.setFont(u8g2_font_5x7_tf);
      oled.drawStr(30, y + 10, "Go Back");
    } else {
      oled.setFont(u8g2_font_open_iconic_all_1x_t);
      oled.drawGlyph(16, y + 10, 171); // folder

      // Date text
      oled.setFont(u8g2_font_5x7_tf);
      oled.drawStr(30, y + 10, dates[itemIdx - 1].dateStr.c_str());

      // Size text (right-aligned)
      String sizeStr = formatSize(dates[itemIdx - 1].size);
      int sizeWidth = oled.getStrWidth(sizeStr.c_str());
      oled.drawStr(124 - sizeWidth, y + 10, sizeStr.c_str());
    }
  }

  oled.sendBuffer();
}

void RecordsDisplay::drawDetail(const String &dateStr,
                                const std::vector<String> &records,
                                int scrollIndex) {
  oled.clearBuffer();

  // Header date
  oled.setFont(u8g2_font_5x7_tf);
  oled.drawStr(0, 6, dateStr.c_str());
  oled.drawHLine(0, 8, 128);

  // Render record lines using shared utility (7 lines, 7px spacing, starting at y=10)
  const int VISIBLE_LINES = 7;
  drawTextLines(oled, records, scrollIndex, VISIBLE_LINES, 7, 10);

  oled.sendBuffer();
}
