#pragma once
#include <Arduino.h>

// The cat's behaviour as a state machine (non-blocking).
//
//   Wake → Sit ──hand in front of the snout──→ Happy → Roam
//   Roam ──obstacle──→ Avoid → Roam
//   Roam ──every 15–40 s──→ Pause (look around) → Roam
//   Roam ──after 3 min──→ Nap ──hand──→ Happy → Roam
//   any state ──petting──→ Petted → back to Roam or Sit
//   any state ──stop button──→ Stopped ──start button──→ Roam
//   driving ──sensor missing──→ NoSensor ──sensor back──→ Sit
//
// Buttons: Start = roam / sit, Mode = temper (calm, normal, wild), Mode long = next
// OLED page, Stop = motors off at once.
namespace Behavior {
void begin(uint32_t now);
void update(uint32_t now);

void sit();
void roam();
void nap();
void stop();  // like the stop button
// 'w' forward, 's' back, 'a' left, 'd' right, 'q' stop. Drives for ms, then stops by itself
void manual(char cmd, uint32_t ms);
bool stopped();        // the stop button was pressed
bool acceptsRemote();  // false: stopped or being petted, so ignore repeated drive commands
void changeSpeed(int deltaPercent);
int speed();  // %
void nextTemper();
const char *stateName();   // plain ASCII, also shown on the OLED
const char *temperName();
void printStatus(Print &out);
}  // namespace Behavior
