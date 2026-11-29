#pragma once
#include <Arduino.h>

enum class TailMode : uint8_t { Rest, Sway, Wag, WagFast, Hold };

// Schwanz am SG90. Bewegt sich sinusförmig; in Ruhe wird der Servo abgeschaltet
// (kein Brummen, kein Zucken, weniger Strom).
namespace Tail {
void begin();
void update(uint32_t now);
void setMode(TailMode m);
TailMode mode();
void holdCenter();  // Mittelstellung halten, zum Aufstecken des Horns
void sweepTest();   // einmal ganz hin und her (blockiert ~4 s)
}  // namespace Tail
