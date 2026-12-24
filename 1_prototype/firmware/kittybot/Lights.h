#pragma once
#include <Arduino.h>

enum class LightMode : uint8_t { Off, Breathe, Scan, Alert, Love, Sleep, Error, Test };

// The glowing spine: WS2812 stick on the back.
namespace Lights {
void begin();
void update(uint32_t now);  // every 20 ms, sends only on changes
void setMode(LightMode m);
}  // namespace Lights
