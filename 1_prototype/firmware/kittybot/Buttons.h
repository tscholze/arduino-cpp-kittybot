#pragma once
#include <Arduino.h>

enum class Button : uint8_t { None, Start, Mode, ModeLong, Stop };

// Three buttons on the back (to GND). Stop fires the moment it is pressed,
// Start and Mode when they are released.
namespace Buttons {
void begin();
void update(uint32_t now);
Button take();               // next event, None if there is none
bool isDown(uint8_t index);  // 0 = Start, 1 = Mode, 2 = Stop (for tests)
}  // namespace Buttons
