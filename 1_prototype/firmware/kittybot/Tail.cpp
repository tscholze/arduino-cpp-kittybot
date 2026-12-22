#include "Tail.h"
#include "config.h"
#include <Servo.h>

namespace {
Servo servo;
TailMode mode_ = TailMode::Rest;
float amp = 0;    // current swing in degrees
float phase = 0;  // oscillation phase
int lastAngle = -1;
uint32_t lastUpdate = 0, restSince = 0;

void attach() {
  if (!servo.attached()) {
    servo.attach(PIN_TAIL);
    lastAngle = -1;
  }
}

void writeAngle(int a) {
  a = constrain(a, TAIL_CENTER - TAIL_SWING, TAIL_CENTER + TAIL_SWING);
  if (a != lastAngle) {
    servo.write(a);
    lastAngle = a;
  }
}
}  // namespace

void Tail::begin() {
  if (!TAIL_ENABLED) return;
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
    if (!servo.attached()) return;
    writeAngle(TAIL_CENTER);
    if (!restSince) restSince = now;
    else if (now - restSince > 700) servo.detach();  // at rest: servo unpowered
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
  TailMode before = mode_;
  attach();
  for (int a = TAIL_CENTER; a <= TAIL_CENTER + TAIL_SWING; a++) { writeAngle(a); delay(25); }
  for (int a = TAIL_CENTER + TAIL_SWING; a >= TAIL_CENTER - TAIL_SWING; a--) { writeAngle(a); delay(25); }
  for (int a = TAIL_CENTER - TAIL_SWING; a <= TAIL_CENTER; a++) { writeAngle(a); delay(25); }
  // Then back to the previous mode. At rest update() switches the servo off after
  // 0.7 s. If it kept holding the centre, every strip.show() of the
  // eyes (briefly disables interrupts) would make it twitch and rattle.
  mode_ = (before == TailMode::Hold) ? TailMode::Rest : before;
  amp = 0;
  restSince = 0;
}
