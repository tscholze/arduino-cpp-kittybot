#pragma once
#include <Arduino.h>

enum class Mood : uint8_t { Off, Normal, Happy, Surprised, Sleepy };

// Eyes: 2 NeoPixel rings chained on one pin (LED 0–7 left, 8–15 right).
// Each ring shows the iris; a bright glint shows the gaze direction,
// a "lid" hides LEDs from the top (blink, sleepy) or bottom (happy ^ ^).
namespace Eyes {
void begin();
void update(uint32_t now);  // redraws at most every 20 ms and only on changes
void setMood(Mood m);
Mood mood();
// side: +1 = the cat looks to its left (to the right seen from the front), -1 = to its right
// up:   +1 = up, -1 = down. (0, 0) = straight ahead
void look(float side, float up);
void blink();
void setAutoBlink(bool on);
void showLedOrder();  // test: LED 0 red, LED 1 green, LED 2 blue, 4 s per eye (blocks)
}  // namespace Eyes
