#pragma once
// KittyBot – all settings in one place.
// Pin assignment: see ../../wiring.md

#include <Arduino.h>

// Version of prototype 1 (hardware, docs and firmware together)
#define KITTYBOT_VERSION "0.2-dev"

// Language of the serial output and the OLED: 0 = English (default), 1 = German.
// OLED texts must stay plain ASCII (its font has no umlauts).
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

// ---------- Pins (ESP32-S3-DevKitC-1 N16R8) ----------
// Never use: 0, 3, 45, 46 (boot), 19, 20 (USB), 26–37 (flash/PSRAM), 43, 44 (serial).
// Spare: 38 and 48; the on-board LED sits on one of them, depending on the board.

// Head cable (16-pin)
const uint8_t PIN_TFT_SCK   = 12;
const uint8_t PIN_TFT_MOSI  = 11;
const uint8_t PIN_TFT_DC    = 9;
const uint8_t PIN_TFT_RST   = 14;  // shared by both displays
const uint8_t PIN_TFT_CS[2] = {10, 13};  // {left eye, right eye}, from the cat's point of view
const uint8_t PIN_TFT_BL    = 21;  // backlight. Modules without a BL pin: leave it open
const uint8_t PIN_TOUCH     = 47;  // TTP223B, HIGH = touched
const uint8_t PIN_TRIG      = 2;
const uint8_t PIN_ECHO      = 42;  // through the 1 k / 2 k divider, the HC-SR04 sends 5 V!

// Back cable (10-pin)
const uint8_t PIN_SDA       = 17;
const uint8_t PIN_SCL       = 18;
const uint8_t PIN_LIGHTS    = 8;   // WS2812, through the 74AHCT125
const uint8_t PIN_BTN_START = 39;  // buttons connect to GND
const uint8_t PIN_BTN_MODE  = 40;
const uint8_t PIN_BTN_STOP  = 41;

// Main board
const uint8_t PIN_MOTOR_L[2]  = {4, 5};  // DRV8833 IN1, IN2
const uint8_t PIN_MOTOR_R[2]  = {6, 7};  // DRV8833 IN3, IN4
const uint8_t PIN_MOTOR_SLEEP = 15;      // DRV8833 nSLEEP (often labelled EEP or SLP), LOW = off
const uint8_t PIN_TAIL        = 16;
const uint8_t PIN_BATTERY     = 1;       // optional, see BATTERY_ENABLED

// PWM channels (LEDC). Channels 2n and 2n+1 share a timer, so different
// frequencies need different pairs.
const uint8_t PWM_CH_MOTOR     = 0;  // 0–3
const uint8_t PWM_CH_TAIL      = 4;
const uint8_t PWM_CH_BACKLIGHT = 6;

// ---------- Start ----------
// false: after power-on the cat sits and waits for the start button, a hand or petting.
// true:  it drives off right after waking up.
const bool AUTO_START = false;

// ---------- Motors ----------
const bool MOTOR_INVERT_LEFT   = false;  // a wheel turns the wrong way: set to true (or swap the wires)
const bool MOTOR_INVERT_RIGHT  = false;
const uint8_t MOTOR_TRIM_LEFT  = 100;    // %. Cat pulls to the right: lower the left one
const uint8_t MOTOR_TRIM_RIGHT = 100;    // %. Cat pulls to the left: lower the right one

// Speed 0–255. The DRV8833 loses only 0.1–0.2 V, so the same number is much faster
// than in v0.1. These are starting values, tune them on the robot.
const int SPEED_CRUISE = 140;  // open floor
const int SPEED_SLOW   = 95;   // close to an obstacle
const int SPEED_TURN   = 125;  // turning on the spot
const int SPEED_BACK   = 115;  // backing up
const int SPEED_MIN    = 65;   // below this the motors only hum
const int SPEED_MAX    = 200;  // hard limit, protects motors and battery shield
const int RAMP_STEP    = 6;    // acceleration: steps per 10 ms. Lower = smaller current peaks
const uint32_t MOTOR_PWM_HZ  = 20000;  // above hearing range
const uint16_t MOTOR_SLEEP_MS = 2000;  // standing still this long: switch the DRV8833 off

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
const uint16_t PET_AFTER_MS   = 2500;    // stays happy this long after petting

// Stuck: driving, but the distance does not change
const uint8_t  STUCK_TOLERANCE_CM = 3;
const uint32_t STUCK_MS           = 4000;
const uint32_t STUCK_CLEAR_MS     = 12000;  // same with nothing in sight (large rooms: raise it)

// ---------- Ultrasonic ----------
const uint16_t SONAR_INTERVAL_MS = 60;     // HC-SR04 needs ≥ 60 ms between two measurements
const uint32_t SONAR_TIMEOUT_US  = 15000;  // ≈ 2.5 m
const uint16_t SONAR_FAR         = 999;    // "nothing in sight"
const uint8_t  SONAR_MISS_MAX    = 5;      // this many pings without any answer: sensor missing
const uint32_t SONAR_STUCK_MS    = 500;    // ECHO stays HIGH this long: sensor fault

// ---------- Eyes (2 × GC9A01, 240 × 240) ----------
const uint32_t EYE_SPI_HZ     = 40000000;  // picture errors through the head cable: try 27000000
const uint8_t EYE_BACKLIGHT   = 200;       // 0–255
const uint8_t EYE_ROTATION[2] = {0, 0};    // {left, right}, 0–3 = quarter turns, if a picture is rotated
const bool EYE_INVERT         = true;      // colours look like a negative: change this
const bool EYE_RGB_ORDER      = false;     // red and blue swapped: change this
const uint8_t EYE_FRAME_MS    = 33;        // ~30 pictures per second

const Rgb EYE_COLOR_NORMAL    = {0, 255, 220};   // turquoise
const Rgb EYE_COLOR_HAPPY     = {255, 70, 160};  // pink
const Rgb EYE_COLOR_SURPRISED = {255, 90, 0};    // orange
const Rgb EYE_COLOR_SLEEPY    = {40, 90, 255};   // blue

// ---------- Lights (WS2812 stick on the back) ----------
const uint8_t LIGHT_COUNT      = 8;   // a second stick on DOUT: 16
const uint8_t LIGHT_BRIGHTNESS = 60;  // 0–255. Keeps 8 LEDs below ~120 mA

// ---------- Tail (SG90) ----------
const bool    TAIL_ENABLED = true;
const uint8_t TAIL_CENTER  = 90;    // centre position in degrees
const uint8_t TAIL_SWING   = 35;    // maximum swing ± degrees

// ---------- Buttons and petting ----------
const uint16_t BTN_DEBOUNCE_MS = 25;
const uint16_t BTN_LONG_MS     = 700;
const uint16_t TOUCH_HOLD_MS   = 120;  // ignore shorter touches (motor noise)

// ---------- Wi-Fi remote control ----------
// Network name and passwords are in secrets.h (see secrets.example.h). Without it Wi-Fi is off.
const char WIFI_HOSTNAME[] = "kittybot";     // http://kittybot.local
const char WIFI_OWN_NAME[] = "KittyBot";     // the cat's own network, if the home network is out of reach
const uint32_t WIFI_CONNECT_MS   = 20000;    // try the home network this long
const bool     WIFI_SAVE_POWER   = false;    // true: draws less current, but reacts more slowly
const uint32_t WEB_DRIVE_MS      = 500;      // no command for this long: motors stop (the page sends one every ~120 ms)
const uint32_t WEB_LOGIN_LOCK_MS = 1000;     // pause after a wrong password

// ---------- Battery voltage (optional) ----------
// Needs a wire from the 18650's + through a 100 k / 100 k divider to PIN_BATTERY.
const bool  BATTERY_ENABLED = false;
const float BATTERY_DIVIDER = 2.0f;
const float BATTERY_EMPTY_V = 3.3f;
const float BATTERY_FULL_V  = 4.15f;
