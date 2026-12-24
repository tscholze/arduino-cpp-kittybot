#include "Touch.h"
#include "config.h"

namespace {
bool lastRaw = false, petting_ = false;
uint32_t changed = 0;
}  // namespace

void Touch::begin() { pinMode(PIN_TOUCH, INPUT_PULLDOWN); }

void Touch::update(uint32_t now) {
  bool raw = digitalRead(PIN_TOUCH) == HIGH;
  if (raw != lastRaw) {
    lastRaw = raw;
    changed = now;
  }
  if (raw != petting_ && now - changed >= TOUCH_HOLD_MS) petting_ = raw;
}

bool Touch::petting() { return petting_; }
