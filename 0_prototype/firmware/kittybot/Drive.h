#pragma once
#include <Arduino.h>

// Drive: two TT motors on the L293D shield (M3 left, M4 right).
// Speeds -255 … 255, positive = forward.
namespace Drive {
void begin();
void update(uint32_t now);         // smooth acceleration, every 10 ms
void set(int left, int right);     // target values, ramped towards
void stop();                       // smoothly to 0
void halt();                       // off at once
void runRaw(int left, int right);  // at once, without ramp (for tests)
int left();
int right();
}  // namespace Drive
