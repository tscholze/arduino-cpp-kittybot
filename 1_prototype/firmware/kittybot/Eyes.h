#pragma once
#include <Arduino.h>

enum class Mood : uint8_t { Off, Normal, Happy, Surprised, Sleepy };

// Eyes: 2 round GC9A01 displays on one SPI bus. A cyber iris with rotating
// segments and a cat's slit pupil; lids close from the top (blink, sleepy)
// or from the bottom (happy ^ ^).
// Draws in its own task on core 0. The functions below only set targets and never block.
namespace Eyes {
void begin();
void setMood(Mood m);
Mood mood();
// side: +1 = the cat looks to its left (to the right seen from the front), -1 = to its right
// up:   +1 = up, -1 = down. (0, 0) = straight ahead
void look(float side, float up);
void blink();
void setAutoBlink(bool on);
void showTest(bool on);  // test picture: L/R, arrow up, red/green/blue
float fps();
}  // namespace Eyes
