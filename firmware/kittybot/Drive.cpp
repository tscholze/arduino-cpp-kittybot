#include "Drive.h"
#include "config.h"
#include <AFMotor.h>

namespace {
// 1 kHz PWM: mehr Drehmoment bei kleinem Tempo als die 8/64 kHz (der L293D schaltet langsam).
// M1/M2 laufen an Timer 2, M3/M4 an Timer 0 (dort lässt AFMotor den Vorteiler und damit millis() in Ruhe).
constexpr uint8_t pwmFreq(uint8_t port) { return port <= 2 ? MOTOR12_1KHZ : MOTOR34_1KHZ; }
AF_DCMotor motorL(MOTOR_LEFT_PORT, pwmFreq(MOTOR_LEFT_PORT));
AF_DCMotor motorR(MOTOR_RIGHT_PORT, pwmFreq(MOTOR_RIGHT_PORT));

int targetL = 0, targetR = 0;
int currentL = 0, currentR = 0;
int outL = 9999, outR = 9999;  // zuletzt ans Shield gegeben
uint32_t lastStep = 0;

int sign(int v) { return v > 0 ? 1 : (v < 0 ? -1 : 0); }

int rampStep(int cur, int target) {
  if (cur == target) return cur;
  // Aus dem Stand direkt auf die Anlaufschwelle springen, sonst brummt der Motor nur
  if (cur == 0) return sign(target) * min(abs(target), SPEED_MIN);
  // Unter der Schwelle Richtung 0 oder Richtungswechsel: gleich aus
  if (abs(cur) < SPEED_MIN && sign(target) != sign(cur)) return 0;
  int diff = target - cur;
  if (abs(diff) <= RAMP_STEP) cur = target;
  else cur += diff > 0 ? RAMP_STEP : -RAMP_STEP;
  if (abs(cur) < SPEED_MIN && sign(target) != sign(cur)) cur = 0;
  return cur;
}

void apply(AF_DCMotor &motor, int value, bool invert, uint8_t trim, int &out) {
  long v = (long)value * trim / 100;
  if (invert) v = -v;
  v = constrain(v, -255L, 255L);
  if (v == out) return;
  out = v;
  if (v == 0) {
    motor.setSpeed(0);
    motor.run(RELEASE);
  } else {
    motor.setSpeed(abs(v));
    motor.run(v > 0 ? FORWARD : BACKWARD);
  }
}

void applyBoth() {
  apply(motorL, currentL, MOTOR_INVERT_LEFT, MOTOR_TRIM_LEFT, outL);
  apply(motorR, currentR, MOTOR_INVERT_RIGHT, MOTOR_TRIM_RIGHT, outR);
}
}  // namespace

void Drive::begin() { halt(); }

void Drive::update(uint32_t now) {
  if (now - lastStep < 10) return;
  lastStep = now;
  currentL = rampStep(currentL, targetL);
  currentR = rampStep(currentR, targetR);
  applyBoth();
}

void Drive::set(int left, int right) {
  targetL = constrain(left, -255, 255);
  targetR = constrain(right, -255, 255);
}

void Drive::stop() { set(0, 0); }

void Drive::halt() { runRaw(0, 0); }

void Drive::runRaw(int left, int right) {
  targetL = currentL = constrain(left, -255, 255);
  targetR = currentR = constrain(right, -255, 255);
  applyBoth();
}

int Drive::left() { return currentL; }
int Drive::right() { return currentR; }
