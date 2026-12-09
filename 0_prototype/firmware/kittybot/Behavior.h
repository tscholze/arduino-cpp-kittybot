#pragma once
#include <Arduino.h>

// Verhalten der Katze als Zustandsautomat (nicht blockierend).
//
//   Aufwachen → Sitzen ──Hand vor die Schnauze──→ Freuen → Streunen
//   Streunen ──Hindernis──→ Ausweichen → Streunen
//   Streunen ──alle 15–40 s──→ Umschauen → Streunen
//   Streunen ──nach 3 min──→ Schlafen ──Hand──→ Freuen → Streunen
namespace Behavior {
void begin(uint32_t now);
void update(uint32_t now);

void sit();
void roam();
void nap();
void manual(char cmd);  // 'w' vor, 's' zurück, 'a' links, 'd' rechts, 'q' stopp
void changeSpeed(int deltaPercent);
void printStatus(Print &out);
}  // namespace Behavior
