#pragma once
// KittyBot – alle Einstellungen an einer Stelle.
// Pinbelegung: siehe ../../wiring.md

#include <Arduino.h>

// Version von Prototyp 0 (Hardware, Doku und Firmware gemeinsam)
#define KITTYBOT_VERSION "0.1"

// Sprache der seriellen Ausgabe: 0 = Englisch (Standard), 1 = Deutsch.
// Es wird nur eine Sprache einkompiliert, das kostet also keinen Speicher.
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
const uint8_t PIN_EYES   = A0;  // DIN linkes Auge (über 330 Ω), rechtes Auge hängt an dessen DOUT
const uint8_t PIN_TRIG   = A1;  // HC-SR04 TRIG
const uint8_t PIN_ECHO   = A2;  // HC-SR04 ECHO
const uint8_t PIN_TAIL   = 9;   // Servo-Stecker SER1. Zuckt nichts: 10 probieren (Klone vertauschen das)
const uint8_t PIN_RANDOM = A3;  // offen lassen, das Rauschen dient als Zufallsstartwert

// ---------- Start ----------
// false: Die Katze sitzt nach dem Einschalten und wartet, bis du die Hand vor die Schnauze hältst.
// true:  Sie fährt nach dem Aufwachen sofort los.
const bool AUTO_START = false;

// ---------- Motoren (L293D: M3 = links, M4 = rechts) ----------
// Ports 1–4 möglich. M1/M2 nutzen Timer 2 (D3/D11), M3/M4 Timer 0 (D5/D6).
const uint8_t MOTOR_LEFT_PORT  = 3;
const uint8_t MOTOR_RIGHT_PORT = 4;
const bool MOTOR_INVERT_LEFT   = false;  // dreht ein Rad falsch herum: auf true (oder Adern tauschen)
const bool MOTOR_INVERT_RIGHT  = false;
const uint8_t MOTOR_TRIM_LEFT  = 100;    // %. Zieht die Katze nach rechts, links verringern
const uint8_t MOTOR_TRIM_RIGHT = 100;    // %. Zieht sie nach links, rechts verringern

// Tempo 0–255 (PWM). Hinter dem L293D bekommen die Motoren nur ~3–3,5 V.
const int SPEED_CRUISE = 200;  // freie Fahrt
const int SPEED_SLOW   = 140;  // kurz vor einem Hindernis
const int SPEED_TURN   = 170;  // Drehen auf der Stelle
const int SPEED_BACK   = 160;  // Zurücksetzen
const int SPEED_MIN    = 100;  // darunter brummen die Motoren nur
const int RAMP_STEP    = 12;   // Beschleunigung: PWM-Schritte pro 10 ms

// ---------- Abstände (cm) ----------
const uint16_t DIST_AVOID   = 22;  // näher: anhalten und ausweichen
const uint16_t DIST_SLOW    = 60;  // näher: langsamer werden
const uint16_t DIST_CURIOUS = 40;  // im Sitzen: näher = neugierig, Schwanz wedelt
const uint16_t DIST_HAND    = 10;  // Hand vor der Schnauze
const uint16_t HAND_HOLD_MS = 800; // so lange halten, um die Katze zu wecken/zu starten

// ---------- Zeiten (ms) ----------
const uint16_t AVOID_STOP_MS  = 250;
const uint16_t AVOID_BACK_MS  = 450;
const uint16_t TURN_MIN_MS    = 350;
const uint16_t TURN_MAX_MS    = 800;
const uint16_t TURN_EXTRA_MS  = 700;     // zusätzlich, wenn sie in einer Ecke festhängt
const uint32_t PAUSE_MIN_MS   = 15000;   // zwischendurch anhalten und umschauen
const uint32_t PAUSE_MAX_MS   = 40000;
const uint32_t ROAM_MAX_MS    = 180000;  // nach 3 min Streunen macht sie ein Nickerchen (spart Akku)
const uint16_t MANUAL_MS      = 600;     // so lange fährt ein Handbefehl (w/a/s/d)

// ---------- Ultraschall ----------
const uint16_t SONAR_INTERVAL_MS = 60;     // HC-SR04 braucht ≥ 60 ms zwischen zwei Messungen
const uint32_t SONAR_TIMEOUT_US  = 15000;  // ≈ 2,5 m
const uint16_t SONAR_FAR         = 999;    // „nichts in Sicht“

// ---------- Augen (2 × NeoPixel-Ring mit 8 LEDs) ----------
const uint8_t EYE_LEDS       = 8;
const uint8_t EYE_BRIGHTNESS = 70;  // 0–255. ~27 %: Die Ringe hängen am 5V des UNO (USB, 500 mA). Nicht viel höher, 16 LEDs ziehen sonst bis 1 A
// Lage der LED 0 je Ring, von vorn gesehen: Grad im Uhrzeigersinn, 0 = oben.
// Mit dem Augentest (Befehl „e“) prüfen: LED 0 leuchtet rot, LED 1 grün.
const int16_t EYE_LED0_ANGLE[2] = {0, 0};        // {linkes Auge, rechtes Auge}
const bool    EYE_CLOCKWISE[2]  = {true, true};  // läuft Rot → Grün im Uhrzeigersinn?

const Rgb EYE_COLOR_NORMAL    = {110, 255, 20};   // katzengrün
const Rgb EYE_COLOR_GLINT     = {255, 255, 210};  // Lichtpunkt in Blickrichtung
const Rgb EYE_COLOR_HAPPY     = {255, 70, 120};   // rosa
const Rgb EYE_COLOR_SURPRISED = {255, 50, 0};     // orange-rot
const Rgb EYE_COLOR_SLEEPY    = {40, 80, 255};    // blau

// ---------- Schwanz (SG90, optional) ----------
const bool    TAIL_ENABLED = true;  // false, solange nur der Servo-Dummy eingebaut ist
const uint8_t TAIL_CENTER  = 90;    // Mittelstellung in Grad
const uint8_t TAIL_SWING   = 35;    // maximaler Ausschlag ± Grad
