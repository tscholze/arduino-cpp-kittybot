#pragma once
#include <Arduino.h>

// Antrieb: zwei TT-Motoren am L293D-Shield (M3 links, M4 rechts).
// Geschwindigkeiten -255 … 255, positiv = vorwärts.
namespace Drive {
void begin();
void update(uint32_t now);         // sanftes Beschleunigen, alle 10 ms
void set(int left, int right);     // Zielwerte, werden angefahren
void stop();                       // sanft auf 0
void halt();                       // sofort aus
void runRaw(int left, int right);  // sofort, ohne Rampe (für Tests)
int left();
int right();
}  // namespace Drive
