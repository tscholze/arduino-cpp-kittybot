#pragma once
#include <Arduino.h>

enum class TailMode : uint8_t { Rest, Sway, Wag, WagFast, Hold, Sweep };

// Tail on the SG90. Moves in a sine wave; at rest the servo is switched off
// (no humming, less current).
namespace Tail {
void begin();
void update(uint32_t now);
void setMode(TailMode m);
TailMode mode();
void holdCenter();  // hold the centre, for fitting the horn
void sweepTest();   // one slow full swing each way (~4 s), then back to rest
}  // namespace Tail
