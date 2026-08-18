#pragma once

struct KeyHandler {
  virtual void handleKey(int keyIndex) = 0;
  virtual ~KeyHandler() {}
};
