// KittyBot – firmware for ESP32-S3-DevKitC-1 N16R8 + DRV8833
//
// Board package: esp32 by Espressif, 3.3.x
// Required libraries (Arduino Library Manager):
//   - LovyanGFX          (round displays and OLED)
//   - Adafruit NeoPixel  (light stick)
//
// All settings are in config.h. Usage and tests: see ../README.md (German: ../README_De.md)
//
// Copyright (c) 2026 Tobias Scholze – MIT License, see ../LICENSE
// SPDX-License-Identifier: MIT

#include "config.h"
#include "Behavior.h"
#include "Buttons.h"
#include "Console.h"
#include "Drive.h"
#include "Eyes.h"
#include "Lights.h"
#include "Sonar.h"
#include "Status.h"
#include "Tail.h"
#include "Touch.h"
#include "Web.h"

void setup() {
  Drive::begin();  // first, so the motors are off for sure
  Console::begin();
  Buttons::begin();
  Touch::begin();
  Lights::begin();
  Eyes::begin();
  Sonar::begin();
  Tail::begin();
  Behavior::begin(millis());
  Status::begin();
  Web::begin();
}

void loop() {
  uint32_t now = millis();
  Buttons::update(now);
  Touch::update(now);
  Console::update();
  Web::update(now);
  Sonar::update(now);
  Behavior::update(now);
  Drive::update(now);
  Tail::update(now);
  Lights::update(now);
  delay(1);  // gives the system a moment, everything above is timed by millis()
}
