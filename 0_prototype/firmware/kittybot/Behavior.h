#pragma once
#include <Arduino.h>

// The cat's behaviour as a state machine (non-blocking).
//
//   Wake → Sit ──hand in front of the snout──→ Happy → Roam
//   Roam ──obstacle──→ Avoid → Roam
//   Roam ──every 15–40 s──→ Pause (look around) → Roam
//   Roam ──after 3 min──→ Nap ──hand──→ Happy → Roam
namespace Behavior {
void begin(uint32_t now);
void update(uint32_t now);

void sit();
void roam();
void nap();
void manual(char cmd);  // 'w' forward, 's' back, 'a' left, 'd' right, 'q' stop
void changeSpeed(int deltaPercent);
void printStatus(Print &out);
}  // namespace Behavior
