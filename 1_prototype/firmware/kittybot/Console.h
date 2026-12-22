#pragma once
#include <Arduino.h>

// Commands via the serial monitor (115200 baud), list with 'h'.
namespace Console {
void begin();
void update();
}  // namespace Console
