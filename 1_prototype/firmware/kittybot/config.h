#pragma once
// KittyBot – all settings in one place.
// Pin assignment: still as in v0.1, see 0_prototype/wiring.md

#include <Arduino.h>

// Version of prototype 1 (hardware, docs and firmware together)
#define KITTYBOT_VERSION "0.2-dev"

// Language of the serial output: 0 = English (default), 1 = German.
// Only one language is compiled in, so this costs no memory.
#ifndef KITTYBOT_LANG_DE
#define KITTYBOT_LANG_DE 0
#endif
#if KITTYBOT_LANG_DE
#define TXT(en, de) de
#else
#define TXT(en, de) en
#endif

struct Rgb {
  uint8_t r, g, b;
};

// ---------- Pins ----------
const uint8_t PIN_EYES   = A0;  // DIN of the left eye (via 330 Ω), right eye hangs off its DOUT
const uint8_t PIN_TRIG   = A1;  // HC-SR04 TRIG
const uint8_t PIN_ECHO   = A2;  // HC-SR04 ECHO
const uint8_t PIN_TAIL   = 9;   // servo header SER1. Nothing twitches? Try 10 (clones swap them)
const uint8_t PIN_RANDOM = A3;  // leave open, its noise seeds the random generator

// ---------- Start ----------
// false: after power-on the cat sits and waits until you hold your hand in front of its snout.
// true:  it drives off right after waking up.
const bool AUTO_START = false;

// ---------- Motors (L293D: M3 = left, M4 = right) ----------
// Ports 1–4 possible. M1/M2 use Timer 2 (D3/D11), M3/M4 Timer 0 (D5/D6).
const uint8_t MOTOR_LEFT_PORT  = 3;
const uint8_t MOTOR_RIGHT_PORT = 4;
const bool MOTOR_INVERT_LEFT   = false;  // a wheel turns the wrong way: set to true (or swap the wires)
const bool MOTOR_INVERT_RIGHT  = false;
const uint8_t MOTOR_TRIM_LEFT  = 100;    // %. Cat pulls to the right: lower the left one
const uint8_t MOTOR_TRIM_RIGHT = 100;    // %. Cat pulls to the left: lower the right one

// Speed 0–255 (PWM). Behind the L293D the motors only get ~3–3.5 V.
const int SPEED_CRUISE = 200;  // open floor
const int SPEED_SLOW   = 140;  // close to an obstacle
const int SPEED_TURN   = 170;  // turning on the spot
const int SPEED_BACK   = 160;  // backing up
const int SPEED_MIN    = 100;  // below this the motors only hum
const int RAMP_STEP    = 12;   // acceleration: PWM steps per 10 ms

// ---------- Distances (cm) ----------
const uint16_t DIST_AVOID   = 22;  // closer: stop and avoid
const uint16_t DIST_SLOW    = 60;  // closer: slow down
const uint16_t DIST_CURIOUS = 40;  // while sitting: closer = curious, tail wags
const uint16_t DIST_HAND    = 10;  // hand in front of the snout
const uint16_t HAND_HOLD_MS = 800; // hold this long to wake/start the cat

// ---------- Times (ms) ----------
const uint16_t AVOID_STOP_MS  = 250;
const uint16_t AVOID_BACK_MS  = 450;
const uint16_t TURN_MIN_MS    = 350;
const uint16_t TURN_MAX_MS    = 800;
const uint16_t TURN_EXTRA_MS  = 700;     // extra when stuck in a corner
const uint32_t PAUSE_MIN_MS   = 15000;   // stop now and then and look around
const uint32_t PAUSE_MAX_MS   = 40000;
const uint32_t ROAM_MAX_MS    = 180000;  // after 3 min of roaming the cat takes a nap (saves battery)
const uint16_t MANUAL_MS      = 600;     // how long a manual command (w/a/s/d) drives

// ---------- Ultrasonic ----------
const uint16_t SONAR_INTERVAL_MS = 60;     // HC-SR04 needs ≥ 60 ms between two measurements
const uint32_t SONAR_TIMEOUT_US  = 15000;  // ≈ 2.5 m
const uint16_t SONAR_FAR         = 999;    // "nothing in sight"

// ---------- Eyes (2 × NeoPixel ring with 8 LEDs) ----------
const uint8_t EYE_LEDS       = 8;
const uint8_t EYE_BRIGHTNESS = 70;  // 0–255. ~27 %: the rings run on the UNO's 5V (USB, 500 mA). Not much higher, or 16 LEDs draw up to 1 A
// Position of LED 0 on each ring, seen from the front: degrees clockwise, 0 = top.
// Check with the eye test (command 'e'): LED 0 lights red, LED 1 green.
const int16_t EYE_LED0_ANGLE[2] = {0, 0};        // {left eye, right eye}
const bool    EYE_CLOCKWISE[2]  = {true, true};  // does red → green run clockwise?

const Rgb EYE_COLOR_NORMAL    = {110, 255, 20};   // cat green
const Rgb EYE_COLOR_GLINT     = {255, 255, 210};  // glint in the gaze direction
const Rgb EYE_COLOR_HAPPY     = {255, 70, 120};   // pink
const Rgb EYE_COLOR_SURPRISED = {255, 50, 0};     // orange-red
const Rgb EYE_COLOR_SLEEPY    = {40, 80, 255};    // blue

// ---------- Tail (SG90, optional) ----------
const bool    TAIL_ENABLED = true;  // false while only the servo dummy is fitted
const uint8_t TAIL_CENTER  = 90;    // centre position in degrees
const uint8_t TAIL_SWING   = 35;    // maximum swing ± degrees
