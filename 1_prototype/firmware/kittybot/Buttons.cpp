#include "Buttons.h"
#include "config.h"

namespace {
const uint8_t PINS[3] = {PIN_BTN_START, PIN_BTN_MODE, PIN_BTN_STOP};
bool down[3] = {}, lastRaw[3] = {}, longSent = false;
uint32_t changed[3] = {}, pressed[3] = {};
Button event = Button::None;

void emit(Button b) {
  if (event != Button::Stop) event = b;  // Stop is never overwritten
}
}  // namespace

void Buttons::begin() {
  for (uint8_t p : PINS) pinMode(p, INPUT_PULLUP);
}

void Buttons::update(uint32_t now) {
  for (uint8_t i = 0; i < 3; i++) {
    bool raw = digitalRead(PINS[i]) == LOW;
    if (raw != lastRaw[i]) {
      lastRaw[i] = raw;
      changed[i] = now;
    }
    if (raw != down[i] && now - changed[i] >= BTN_DEBOUNCE_MS) {
      down[i] = raw;
      if (raw) {
        pressed[i] = now;
        if (i == 1) longSent = false;
        if (i == 2) emit(Button::Stop);
      } else {
        if (i == 0) emit(Button::Start);
        if (i == 1 && !longSent) emit(Button::Mode);
      }
    }
  }
  if (down[1] && !longSent && now - pressed[1] >= BTN_LONG_MS) {
    longSent = true;
    emit(Button::ModeLong);
  }
}

Button Buttons::take() {
  Button b = event;
  event = Button::None;
  return b;
}

bool Buttons::isDown(uint8_t index) { return down[index]; }
