#include "context.h"
#include "screens/menu.h"
#include "screens/menu_records.h"

class RecordsItem final : public MenuItem {
public:
  RecordsItem() : MenuItem("Records", 171, 0) {}

  void onSelect(AppContext &ctx) override {
    ctx.recordDatesCount = ctx.storageManager.getRecordFiles(ctx.recordDates);
    ctx.selectedRecordDateIndex = 0;
    ctx.recordDatesScrollIndex = 0;
    ctx.appState = STATE_RECORDS_LIST;
    ctx.registerKeyHandler(&ctx.recordsDisplay);
    ctx.recordsDisplay.drawList(ctx.recordDates, ctx.selectedRecordDateIndex,
                                ctx.recordDatesScrollIndex,
                                LittleFS.totalBytes(), LittleFS.usedBytes());
    ctx.buzzer.trigger(SIDETONE_FREQ, 150);
  }
};

static RecordsItem g_RecordsItem;
