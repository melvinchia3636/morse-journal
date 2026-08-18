#include "screens/menu.h"
#include "context.h"
#include "screens/editor.h"

class GoBackItem final : public MenuItem {
public:
  GoBackItem() : MenuItem("Go Back", 74, 2) {}

  void onSelect(AppContext &ctx) override {
    ctx.appState = STATE_EDITOR;
    ctx.registerKeyHandler(&ctx.editorDisplay);
    ctx.editorDisplay.update(ctx.decodedMsg, ctx.codeAccum);
    ctx.buzzer.trigger(LETTER_SPACE_FREQ, 80);
  }
};

static GoBackItem g_GoBackItem;
