#pragma once
#include <Arduino.h>

// TTP223B under the top of the head. Don't touch it during power-on, it calibrates itself then.
namespace Touch {
void begin();
void update(uint32_t now);
bool petting();  // a hand is on the head
}  // namespace Touch
