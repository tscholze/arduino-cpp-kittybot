#pragma once
#include <Arduino.h>

// HC-SR04 in the snout. Pings every 60 ms, the echo is timed by interrupt (never blocks).
// Median of the last 3 values.
namespace Sonar {
void begin();
void update(uint32_t now);
uint16_t cm();   // filtered distance, SONAR_FAR = clear
uint16_t raw();  // last single measurement
bool ok();       // false: the sensor does not answer. "Clear" means nothing then!
}  // namespace Sonar
