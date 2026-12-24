#include "Sonar.h"
#include "config.h"

namespace {
volatile uint32_t riseUs = 0, widthUs = 0;
volatile bool gotRise = false, gotFall = false;

uint16_t history[3] = {SONAR_FAR, SONAR_FAR, SONAR_FAR};
uint8_t next = 0;
uint16_t filtered = SONAR_FAR, last = SONAR_FAR;
uint32_t lastPing = 0, highSince = 0;
uint8_t misses = 0;
bool pinged = false, ok_ = true;

void IRAM_ATTR onEcho() {
  uint32_t now = micros();
  if (digitalRead(PIN_ECHO)) {
    riseUs = now;
    gotRise = true;
  } else if (gotRise) {
    widthUs = now - riseUs;
    gotFall = true;
  }
}

uint16_t median3(uint16_t a, uint16_t b, uint16_t c) {
  return max(min(a, b), min(max(a, b), c));
}

void store(uint16_t cm) {
  last = cm;
  history[next] = cm;
  next = (next + 1) % 3;
  filtered = median3(history[0], history[1], history[2]);
}

void ping() {
  gotRise = false;
  gotFall = false;
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);
  pinged = true;
}
}  // namespace

void Sonar::begin() {
  pinMode(PIN_TRIG, OUTPUT);
  digitalWrite(PIN_TRIG, LOW);
  pinMode(PIN_ECHO, INPUT_PULLDOWN);  // reads LOW when the head is unplugged
  attachInterrupt(digitalPinToInterrupt(PIN_ECHO), onEcho, CHANGE);
}

void Sonar::update(uint32_t now) {
  if (now - lastPing < SONAR_INTERVAL_MS) return;
  lastPing = now;

  // Without an echo some modules hold ECHO HIGH for up to 200 ms: wait, don't ping
  if (digitalRead(PIN_ECHO)) {
    if (!highSince) highSince = now | 1;
    if (now - highSince > SONAR_STUCK_MS) ok_ = false;
    else store(SONAR_FAR);
    return;
  }
  highSince = 0;

  if (pinged) {
    if (gotRise) {  // a working sensor always raises ECHO, even with nothing in range
      misses = 0;
      ok_ = true;
      store(gotFall && widthUs <= SONAR_TIMEOUT_US ? widthUs / 58 : SONAR_FAR);  // 58 µs per cm there and back
    } else if (misses < SONAR_MISS_MAX) {
      misses++;
    } else {
      ok_ = false;
      store(SONAR_FAR);
    }
  }
  ping();
}

uint16_t Sonar::cm() { return filtered; }
uint16_t Sonar::raw() { return last; }
bool Sonar::ok() { return ok_; }
