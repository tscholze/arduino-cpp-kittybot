#pragma once
#include <Arduino.h>

enum class Mood : uint8_t { Off, Normal, Happy, Surprised, Sleepy };

// Augen: 2 NeoPixel-Ringe hintereinander an einem Pin (LED 0–7 links, 8–15 rechts).
// Jeder Ring zeigt die Iris; ein heller Lichtpunkt zeigt die Blickrichtung,
// ein „Lid“ blendet LEDs von oben (Blinzeln, müde) oder unten (fröhlich ^ ^) aus.
namespace Eyes {
void begin();
void update(uint32_t now);  // zeichnet höchstens alle 20 ms und nur bei Änderungen
void setMood(Mood m);
Mood mood();
// side: +1 = die Katze schaut nach links (von vorn gesehen nach rechts), -1 = nach rechts
// up:   +1 = nach oben, -1 = nach unten. (0, 0) = geradeaus
void look(float side, float up);
void blink();
void setAutoBlink(bool on);
void showLedOrder();  // Test: LED 0 rot, LED 1 grün, LED 2 blau, je Auge 4 s (blockiert)
}  // namespace Eyes
