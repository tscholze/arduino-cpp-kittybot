#include "Sonar.h"
#include "config.h"

namespace {
uint16_t history[3] = {SONAR_FAR, SONAR_FAR, SONAR_FAR};
uint8_t next = 0;
uint16_t filtered = SONAR_FAR;
uint32_t lastPing = 0;

uint16_t median3(uint16_t a, uint16_t b, uint16_t c) {
  return max(min(a, b), min(max(a, b), c));
}
}  // namespace

void Sonar::begin() {
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  digitalWrite(PIN_TRIG, LOW);
}

uint16_t Sonar::measureOnce() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);
  unsigned long us = pulseIn(PIN_ECHO, HIGH, SONAR_TIMEOUT_US);
  if (us == 0) return SONAR_FAR;  // kein Echo = nichts in Reichweite
  return us / 58;                 // Schall: 58 µs pro cm hin und zurück
}

void Sonar::update(uint32_t now) {
  if (now - lastPing < SONAR_INTERVAL_MS) return;
  lastPing = now;
  history[next] = measureOnce();
  next = (next + 1) % 3;
  filtered = median3(history[0], history[1], history[2]);
}

uint16_t Sonar::cm() { return filtered; }
