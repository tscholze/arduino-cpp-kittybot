#pragma once
#include <Arduino.h>

enum class TailMode : uint8_t { Rest, Sway, Wag, WagFast, Hold };

// Tail on the SG90. Moves in a sine wave; at rest the servo is switched off
// (no humming, no twitching, less current).
namespace Tail {
void begin();
void update(uint32_t now);
void setMode(TailMode m);
TailMode mode();
void holdCenter();  // hold the centre, for fitting the horn
void sweepTest();   // one full swing each way (blocks ~4 s)
}  // namespace Tail
