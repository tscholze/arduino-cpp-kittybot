// KittyBot – firmware for ELEGOO UNO R3 + L293D motor shield
//
// Required libraries (Arduino Library Manager):
//   - Adafruit Motor Shield library  (v1, AFMotor.h)
//   - Adafruit NeoPixel
//   - Servo (comes with the Arduino IDE)
//
// All settings are in config.h. Usage and tests: see ../README.md (German: ../README_De.md)
//
// Copyright (c) 2026 Tobias Scholze – MIT License, see ../LICENSE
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
