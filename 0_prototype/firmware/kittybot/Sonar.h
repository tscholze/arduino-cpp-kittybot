#pragma once
#include <Arduino.h>

// HC-SR04 in der Schnauze. Misst alle 60 ms, Median aus den letzten 3 Werten.
namespace Sonar {
void begin();
void update(uint32_t now);
uint16_t cm();           // gefilterter Abstand, SONAR_FAR = frei
uint16_t measureOnce();  // eine Rohmessung (blockiert bis zu 15 ms)
}  // namespace Sonar
