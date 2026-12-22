#pragma once
#include <Arduino.h>

// HC-SR04 in the snout. Measures every 60 ms, median of the last 3 values.
namespace Sonar {
void begin();
void update(uint32_t now);
uint16_t cm();           // filtered distance, SONAR_FAR = clear
uint16_t measureOnce();  // one raw measurement (blocks up to 15 ms)
}  // namespace Sonar
