// KittyBot – Firmware für ELEGOO UNO R3 + L293D-Motorshield
//
// Benötigte Bibliotheken (Arduino-Bibliotheksverwalter):
//   - Adafruit Motor Shield library  (v1, AFMotor.h)
//   - Adafruit NeoPixel
//   - Servo (ist bei der Arduino-IDE dabei)
//
// Alle Einstellungen stehen in config.h. Bedienung und Tests: siehe ../README.md (Deutsch: ../README_De.md)
//
// Copyright (c) 2026 Tobias Scholze – MIT-Lizenz, siehe ../LICENSE
// SPDX-License-Identifier: MIT

#include "config.h"
#include "Behavior.h"
#include "Console.h"
#include "Drive.h"
#include "Eyes.h"
#include "Sonar.h"
#include "Tail.h"

void setup() {
  randomSeed(analogRead(PIN_RANDOM) ^ micros());
  Console::begin();
  Drive::begin();
  Eyes::begin();
  Sonar::begin();
  Tail::begin();
  Behavior::begin(millis());
}

void loop() {
  uint32_t now = millis();
  Console::update();
  Sonar::update(now);
  Behavior::update(now);
  Drive::update(now);
  Tail::update(now);
  Eyes::update(now);
}
