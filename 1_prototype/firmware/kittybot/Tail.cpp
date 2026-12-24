#include "Tail.h"
#include "config.h"

namespace {
bool attached = false;  // pulses on?
TailMode mode_ = TailMode::Rest;
float amp = 0;    // current swing in degrees
float phase = 0;  // oscillation phase
int lastAngle = -1;
uint32_t lastUpdate = 0, restSince = 0;

const uint16_t SWEEP_MS = 4000;
uint32_t sweepStart = 0;

void attach() {
  if (attached) return;
  attached = true;
  lastAngle = -1;
}

void detach() {
  ledcWrite(PIN_TAIL, 0);  // no pulses: the servo lets go
  attached = false;
}

void writeAngle(int a) {
  a = constrain(a, TAIL_CENTER - TAIL_SWING, TAIL_CENTER + TAIL_SWING);
  if (a == lastAngle) return;
  lastAngle = a;
  uint32_t us = 544 + (uint32_t)a * (2400 - 544) / 180;
  ledcWrite(PIN_TAIL, us * 16384 / 20000);  // 50 Hz, 14 bit
}
}  // namespace

void Tail::begin() {
  if (!TAIL_ENABLED) return;
  ledcAttachChannel(PIN_TAIL, 50, 14, PWM_CH_TAIL);
  attach();
  writeAngle(TAIL_CENTER);
  lastUpdate = millis();
  restSince = 0;
}

void Tail::setMode(TailMode m) {
  if (!TAIL_ENABLED || m == mode_) return;
  mode_ = m;
  restSince = 0;
}

TailMode Tail::mode() { return mode_; }

void Tail::update(uint32_t now) {
  if (!TAIL_ENABLED) return;
  uint32_t dt = now - lastUpdate;
  if (dt < 20) return;
  lastUpdate = now;

  if (mode_ == TailMode::Hold) {
    attach();
    writeAngle(TAIL_CENTER);
    amp = 0;
    return;
  }
  if (mode_ == TailMode::Sweep) {
    float t = (now - sweepStart) / (float)SWEEP_MS;
    if (t < 1) {
      attach();
      writeAngle(TAIL_CENTER + (int)round(TAIL_SWING * sin(t * TWO_PI)));
      return;
    }
    mode_ = TailMode::Rest;
    amp = 0;
  }

  float want = 0, period = 2600;
  switch (mode_) {
    case TailMode::Sway:    want = 0.45f; period = 2600; break;  // relaxed
    case TailMode::Wag:     want = 0.75f; period = 800;  break;  // curious
    case TailMode::WagFast: want = 1.0f;  period = 380;  break;  // excited
    default: break;
  }
  amp += (want * TAIL_SWING - amp) * 0.08f;  // change the swing smoothly
  phase += dt * TWO_PI / period;
  if (phase >= TWO_PI) phase -= TWO_PI;

  if (mode_ == TailMode::Rest && amp < 0.6f) {
    if (!attached) return;
    writeAngle(TAIL_CENTER);
    if (!restSince) restSince = now;
    else if (now - restSince > 700) detach();  // at rest: servo unpowered
    return;
  }
  attach();
  writeAngle(TAIL_CENTER + (int)round(amp * sin(phase)));
}

void Tail::holdCenter() {
  if (!TAIL_ENABLED) return;
  mode_ = TailMode::Hold;
  attach();
  writeAngle(TAIL_CENTER);
}

void Tail::sweepTest() {
  if (!TAIL_ENABLED) return;
  mode_ = TailMode::Sweep;
  sweepStart = millis();
  restSince = 0;
}
