#include "Drive.h"
#include "config.h"

namespace {
int targetL = 0, targetR = 0;
int currentL = 0, currentR = 0;
int outL = 9999, outR = 9999;  // last values sent to the driver
uint32_t lastStep = 0, lastMoving = 0;

int sign(int v) { return v > 0 ? 1 : (v < 0 ? -1 : 0); }
int limit(int v) { return constrain(v, -SPEED_MAX, SPEED_MAX); }

int rampStep(int cur, int target) {
  if (cur == target) return cur;
  // From standstill jump straight to the start threshold, otherwise the motor only hums
  if (cur == 0) return sign(target) * min(abs(target), SPEED_MIN);
  // Below the threshold towards 0, or changing direction: off right away
  if (abs(cur) < SPEED_MIN && sign(target) != sign(cur)) return 0;
  int diff = target - cur;
  if (abs(diff) <= RAMP_STEP) cur = target;
  else cur += diff > 0 ? RAMP_STEP : -RAMP_STEP;
  if (abs(cur) < SPEED_MIN && sign(target) != sign(cur)) cur = 0;
  return cur;
}

// DRV8833 in "slow decay": one input stays HIGH, the other one gets the inverted PWM.
// This gives far more even torque at low speed than PWM against LOW.
void apply(const uint8_t pins[2], int value, bool invert, uint8_t trim, int &out) {
  int v = value * trim / 100;
  if (invert) v = -v;
  if (v == out) return;
  out = v;
  if (v == 0) {  // both LOW: motor coasts
    ledcWrite(pins[0], 0);
    ledcWrite(pins[1], 0);
  } else {
    ledcWrite(pins[v > 0 ? 0 : 1], 255);
    ledcWrite(pins[v > 0 ? 1 : 0], 255 - abs(v));
  }
}

void applyBoth() {
  if (currentL || currentR) {
    digitalWrite(PIN_MOTOR_SLEEP, HIGH);
    lastMoving = millis();
  }
  apply(PIN_MOTOR_L, currentL, MOTOR_INVERT_LEFT, MOTOR_TRIM_LEFT, outL);
  apply(PIN_MOTOR_R, currentR, MOTOR_INVERT_RIGHT, MOTOR_TRIM_RIGHT, outR);
}
}  // namespace

void Drive::begin() {
  pinMode(PIN_MOTOR_SLEEP, OUTPUT);
  digitalWrite(PIN_MOTOR_SLEEP, LOW);
  for (uint8_t i = 0; i < 2; i++) {
    ledcAttachChannel(PIN_MOTOR_L[i], MOTOR_PWM_HZ, 8, PWM_CH_MOTOR + i);
    ledcAttachChannel(PIN_MOTOR_R[i], MOTOR_PWM_HZ, 8, PWM_CH_MOTOR + 2 + i);
  }
  halt();
}

void Drive::update(uint32_t now) {
  if (now - lastStep < 10) return;
  lastStep = now;
  currentL = rampStep(currentL, targetL);
  currentR = rampStep(currentR, targetR);
  applyBoth();
  if (!currentL && !currentR && now - lastMoving > MOTOR_SLEEP_MS) digitalWrite(PIN_MOTOR_SLEEP, LOW);
}

void Drive::set(int left, int right) {
  targetL = limit(left);
  targetR = limit(right);
}

void Drive::stop() { set(0, 0); }

void Drive::halt() { runRaw(0, 0); }

void Drive::runRaw(int left, int right) {
  targetL = currentL = limit(left);
  targetR = currentR = limit(right);
  applyBoth();
}

int Drive::left() { return currentL; }
int Drive::right() { return currentR; }
