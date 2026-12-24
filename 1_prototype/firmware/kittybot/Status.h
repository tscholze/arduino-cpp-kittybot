#pragma once
#include <Arduino.h>

// Status display on the back: SSD1306 OLED, 128 × 64, I²C.
// Draws in its own low-priority task on core 0, because one picture takes ~25 ms over I²C.
namespace Status {
void begin();
void nextPage();   // cat → sensors → system
bool found();      // did the OLED answer?
float batteryV();  // 0 if BATTERY_ENABLED is false
}  // namespace Status
