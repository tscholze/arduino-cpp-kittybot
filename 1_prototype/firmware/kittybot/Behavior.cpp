#include "Behavior.h"
#include "config.h"
#include "Buttons.h"
#include "Drive.h"
#include "Eyes.h"
#include "Lights.h"
#include "Sonar.h"
#include "Status.h"
#include "Tail.h"
#include "Touch.h"
#include "Web.h"

namespace {
enum class State : uint8_t { Wake, Sit, Happy, Roam, Pause, Avoid, Nap, Manual, Petted, Stopped, NoSensor };

State state = State::Wake;
uint8_t phase = 0;
uint32_t phaseSince = 0, phaseLen = 0;
uint32_t roamStart = 0, nextPause = 0, nextGlance = 0, lastAvoid = 0;
uint32_t handSince = 0, manualUntil = 0;
int8_t turnDir = 1;        // +1 = turn left, -1 = right
uint8_t avoidTurns = 0;    // turn attempts in the current avoid
uint8_t avoidStreak = 0;   // avoids in quick succession (corner)
bool manualForward = false;
uint8_t speedPct = 100;
uint8_t temper = 1;        // index into TEMPERS
bool roamAfterPetting = false;
uint16_t stuckRef = 0;     // stuck detection: distance …
uint32_t stuckSince = 0;   // … unchanged since

struct Temper {
  const char *name;
  uint8_t speed;  // %
};
const Temper TEMPERS[] = {
    {TXT("calm", "ruhig"), 75}, {TXT("normal", "normal"), 100}, {TXT("wild", "wild"), 130}};

bool reached(uint32_t t, uint32_t now) { return (int32_t)(now - t) >= 0; }

void setPhase(uint8_t p, uint32_t now, uint32_t len) {
  phase = p;
  phaseSince = now;
  phaseLen = len;
}

bool phaseDone(uint32_t now) { return now - phaseSince >= phaseLen; }

int scaled(int v) { return (long)v * speedPct / 100; }
void drive(int l, int r) { Drive::set(scaled(l), scaled(r)); }
void turn(int8_t dir) { drive(-dir * SPEED_TURN, dir * SPEED_TURN); }

// Is a hand (or paw) held DIST_HAND cm in front of the snout?
bool handHeld(uint32_t now) {
  if (Sonar::cm() <= DIST_HAND) {
    if (!handSince) handSince = now | 1;
    return now - handSince >= HAND_HOLD_MS;
  }
  handSince = 0;
  return false;
}

const char *name(State s) {  // ASCII and at most 10 characters: also shown on the OLED
  switch (s) {
    case State::Wake:     return TXT("Waking up", "Aufwachen");
    case State::Sit:      return TXT("Sitting", "Sitzen");
    case State::Happy:    return TXT("Happy", "Freuen");
    case State::Roam:     return TXT("Roaming", "Streunen");
    case State::Pause:    return TXT("Looking", "Umschauen");
    case State::Avoid:    return TXT("Avoiding", "Ausweichen");
    case State::Nap:      return TXT("Sleeping", "Schlafen");
    case State::Manual:   return TXT("Manual", "Manuell");
    case State::Petted:   return TXT("Purring", "Schnurren");
    case State::Stopped:  return TXT("Stopped", "Gestoppt");
    case State::NoSensor: return TXT("No sensor", "Kein Sonar");
  }
  return "?";
}

void enter(State s, uint32_t now) {
  state = s;
  setPhase(0, now, 0);
  handSince = 0;
  Eyes::setAutoBlink(true);
  switch (s) {
    case State::Wake:
      Drive::halt();
      Lights::setMode(LightMode::Sleep);
      Eyes::setMood(Mood::Sleepy);
      Eyes::look(0, 0);
      Tail::setMode(TailMode::Rest);
      setPhase(0, now, 1500);
      break;
    case State::Sit:
      Drive::stop();
      Lights::setMode(LightMode::Breathe);
      Eyes::setMood(Mood::Normal);
      Tail::setMode(TailMode::Rest);
      nextGlance = now + 1000;
      break;
    case State::Happy:
      Drive::stop();
      Lights::setMode(LightMode::Love);
      Eyes::setMood(Mood::Happy);
      Eyes::look(0, 0);
      Tail::setMode(TailMode::WagFast);
      setPhase(0, now, 300);
      break;
    case State::Roam:
      Eyes::setMood(Mood::Normal);
      Lights::setMode(LightMode::Scan);
      stuckRef = Sonar::cm();
      stuckSince = now;
      Tail::setMode(TailMode::Sway);
      nextPause = now + random(PAUSE_MIN_MS, PAUSE_MAX_MS);
      break;
    case State::Pause:
      Drive::stop();
      Lights::setMode(LightMode::Breathe);
      Tail::setMode(TailMode::Sway);
      setPhase(0, now, 300);
      break;
    case State::Avoid:
      Drive::halt();
      Lights::setMode(LightMode::Alert);
      Eyes::setMood(Mood::Surprised);
      Eyes::look(0, 0);
      Tail::setMode(TailMode::WagFast);
      // In a corner keep turning the same way, otherwise random
      avoidStreak = (now - lastAvoid < 4000) ? avoidStreak + 1 : 0;
      if (avoidStreak == 0) turnDir = random(2) ? 1 : -1;
      lastAvoid = now;
      avoidTurns = 0;
      setPhase(0, now, AVOID_STOP_MS);
      break;
    case State::Nap:
      Drive::stop();
      Lights::setMode(LightMode::Sleep);
      Eyes::setMood(Mood::Sleepy);
      Eyes::look(0, 0);
      Eyes::setAutoBlink(false);
      Tail::setMode(TailMode::Rest);
      break;
    case State::Manual:
      Eyes::setMood(Mood::Normal);
      Lights::setMode(LightMode::Scan);
      Tail::setMode(TailMode::Sway);
      manualUntil = 0;
      manualForward = false;
      break;
    case State::Petted:
      Drive::stop();
      Lights::setMode(LightMode::Love);
      Eyes::setMood(Mood::Happy);
      Eyes::look(0, 0.3f);
      Tail::setMode(TailMode::Wag);
      break;
    case State::Stopped:
      Drive::halt();
      Lights::setMode(LightMode::Off);
      Eyes::setMood(Mood::Normal);
      Eyes::look(0, 0);
      Tail::setMode(TailMode::Rest);
      break;
    case State::NoSensor:  // never drive blind
      Drive::halt();
      Lights::setMode(LightMode::Error);
      Eyes::setMood(Mood::Surprised);
      Eyes::look(0, 0);
      Tail::setMode(TailMode::Rest);
      Serial.println(F(TXT("The HC-SR04 does not answer. Check the head cable and the divider.", "Der HC-SR04 antwortet nicht. Kopfkabel und Spannungsteiler prüfen.")));
      break;
  }
  Serial.print(F("-> "));
  Serial.println(name(s));
}

void startRoaming(uint32_t now) {
  if (!Sonar::ok()) {
    enter(State::NoSensor, now);
    return;
  }
  roamStart = now;
  enter(State::Roam, now);
}

// ---------- States ----------

void updateWake(uint32_t now) {
  if (!phaseDone(now)) return;
  if (phase == 0) {  // eyes open
    Eyes::setMood(Mood::Normal);
    Eyes::blink();
    setPhase(1, now, 900);
  } else {
    if (AUTO_START) startRoaming(now);
    else enter(State::Sit, now);
  }
}

void glanceAround(uint32_t now) {
  if (!reached(nextGlance, now)) return;
  if (random(3) == 0) Eyes::look(0, 0);
  else Eyes::look(random(-90, 91) / 100.0f, random(-40, 41) / 100.0f);
  nextGlance = now + random(1200, 4000);
}

void updateSit(uint32_t now) {
  if (handHeld(now)) {
    enter(State::Happy, now);
    return;
  }
  if (Sonar::cm() < DIST_CURIOUS) {  // someone comes closer: look, wag
    Eyes::look(0, 0.15f);
    Tail::setMode(TailMode::Wag);
    nextGlance = now + 1500;
  } else {
    Tail::setMode(TailMode::Rest);
    glanceAround(now);
  }
}

void updateHappy(uint32_t now) {
  if (!phaseDone(now)) return;
  if (phase < 6) {  // happy dance: 3× left-right
    turn(phase % 2 ? -1 : 1);
    setPhase(phase + 1, now, 160);
  } else if (phase == 6) {
    Drive::stop();
    setPhase(7, now, 500);
  } else {
    startRoaming(now);
  }
}

// Driving, but the distance does not change: a chair leg or a carpet edge blocks the cat
bool stuck(uint16_t d, uint32_t now) {
  if (abs((int)d - (int)stuckRef) > STUCK_TOLERANCE_CM) {
    stuckRef = d;
    stuckSince = now;
  }
  return now - stuckSince > (d == SONAR_FAR ? STUCK_CLEAR_MS : STUCK_MS);
}

void updateRoam(uint32_t now) {
  uint16_t d = Sonar::cm();
  if (d < DIST_AVOID) {
    enter(State::Avoid, now);
    return;
  }
  int v = SPEED_CRUISE;
  if (d < DIST_SLOW) {
    v = map(d, DIST_AVOID, DIST_SLOW, SPEED_SLOW, SPEED_CRUISE);
    Eyes::look(0, 0);  // focus on the obstacle
  } else {
    Eyes::look(0.45f * sin(now * 0.0011f), 0.1f + 0.15f * sin(now * 0.0007f));  // look around
  }
  drive(v, v);
  if (stuck(d, now)) {
    Serial.println(F(TXT("Stuck: backing up", "Festgefahren: zurück")));
    enter(State::Avoid, now);
    return;
  }
  if (reached(nextPause, now)) enter(State::Pause, now);
  else if (now - roamStart >= ROAM_MAX_MS) enter(State::Nap, now);
}

void updatePause(uint32_t now) {
  if (!phaseDone(now)) return;
  switch (phase) {
    case 0: Eyes::look(0.9f, 0.1f);  setPhase(1, now, 800); break;  // to the left
    case 1: Eyes::look(-0.9f, 0.1f); setPhase(2, now, 900); break;  // to the right
    case 2: Eyes::look(0, 0); Eyes::blink(); setPhase(3, now, 600); break;
    default: enter(State::Roam, now); break;
  }
}

void updateAvoid(uint32_t now) {
  if (!phaseDone(now)) return;
  switch (phase) {
    case 0: {  // stop in surprise, then back up
      Eyes::setMood(Mood::Normal);
      Eyes::look(turnDir * 0.9f, 0);
      drive(-SPEED_BACK, -SPEED_BACK);
      setPhase(1, now, AVOID_BACK_MS);
      break;
    }
    case 1: {  // turn away
      uint32_t len = random(TURN_MIN_MS, TURN_MAX_MS);
      if (avoidStreak >= 3) len += TURN_EXTRA_MS;
      turn(turnDir);
      setPhase(2, now, len);
      break;
    }
    case 2:  // stop, let the sensor take a few readings
      Drive::stop();
      setPhase(3, now, 250);
      break;
    default:  // clear? otherwise keep turning
      if (Sonar::cm() >= DIST_AVOID + 15) {
        enter(State::Roam, now);
      } else if (++avoidTurns > 8) {
        enter(State::Sit, now);  // blocked all around: give up and wait
      } else {
        turn(turnDir);
        setPhase(2, now, 300);
      }
      break;
  }
}

void updateNap(uint32_t now) {
  if (handHeld(now)) enter(State::Happy, now);
}

void updateManual(uint32_t now) {
  if (manualUntil && reached(manualUntil, now)) {
    Drive::stop();
    manualUntil = 0;
    manualForward = false;
  }
  if (manualForward && (!Sonar::ok() || Sonar::cm() < DIST_AVOID)) {  // protection in manual mode too
    Drive::halt();
    manualForward = false;
    Eyes::setMood(Mood::Surprised);
  }
}

void updatePetted(uint32_t now) {
  if (Touch::petting()) phaseSince = now;
  if (now - phaseSince < PET_AFTER_MS) return;
  if (roamAfterPetting) startRoaming(now);
  else enter(State::Sit, now);
}

void updateNoSensor(uint32_t now) {
  if (Sonar::ok()) enter(State::Sit, now);
}

void handleInputs(uint32_t now) {
  switch (Buttons::take()) {
    case Button::Stop: enter(State::Stopped, now); return;
    case Button::Start:
      if (state == State::Roam || state == State::Pause || state == State::Avoid) enter(State::Sit, now);
      else startRoaming(now);
      return;
    case Button::Mode:     Behavior::nextTemper(); break;
    case Button::ModeLong: Status::nextPage(); break;
    case Button::None:     break;
  }
  if (Touch::petting() && state != State::Petted && state != State::Stopped &&
      state != State::NoSensor && state != State::Wake) {
    roamAfterPetting = state == State::Roam || state == State::Pause || state == State::Avoid;
    enter(State::Petted, now);
  }
  bool driving = state == State::Roam || state == State::Pause || state == State::Avoid;
  if (driving && !Sonar::ok()) enter(State::NoSensor, now);
}
}  // namespace

void Behavior::begin(uint32_t now) { enter(State::Wake, now); }

void Behavior::update(uint32_t now) {
  handleInputs(now);
  switch (state) {
    case State::Wake:   updateWake(now);   break;
    case State::Sit:    updateSit(now);    break;
    case State::Happy:  updateHappy(now);  break;
    case State::Roam:   updateRoam(now);   break;
    case State::Pause:  updatePause(now);  break;
    case State::Avoid:  updateAvoid(now);  break;
    case State::Nap:    updateNap(now);    break;
    case State::Manual: updateManual(now); break;
    case State::Petted: updatePetted(now); break;
    case State::Stopped: break;  // only the start button or a command wakes it
    case State::NoSensor: updateNoSensor(now); break;
  }
}

void Behavior::sit() { enter(State::Sit, millis()); }
void Behavior::roam() { startRoaming(millis()); }
void Behavior::nap() { enter(State::Nap, millis()); }

void Behavior::stop() { enter(State::Stopped, millis()); }
bool Behavior::stopped() { return state == State::Stopped; }
bool Behavior::acceptsRemote() { return state != State::Stopped && state != State::Petted; }

// The web page repeats the command several times per second, so nothing here may jerk or flood the console
void Behavior::manual(char cmd, uint32_t ms) {
  uint32_t now = millis();
  if (cmd == 'w' && !Sonar::ok()) {
    if (state != State::NoSensor) enter(State::NoSensor, now);
    return;
  }
  if (state != State::Manual) enter(State::Manual, now);
  if (cmd == 'w' && Sonar::cm() < DIST_AVOID) {
    Drive::halt();  // an earlier command may still be driving
    manualUntil = 0;
    manualForward = false;
    if (Eyes::mood() != Mood::Surprised) {
      Eyes::setMood(Mood::Surprised);
      Serial.println(F(TXT("Obstacle in front of the snout", "Hindernis vor der Schnauze")));
    }
    return;
  }
  Eyes::setMood(Mood::Normal);
  manualForward = false;
  switch (cmd) {
    case 'w':
      drive(SPEED_CRUISE, SPEED_CRUISE);
      Eyes::look(0, 0);
      manualForward = true;
      break;
    case 's': drive(-SPEED_BACK, -SPEED_BACK); Eyes::look(0, -0.6f); break;
    case 'a': turn(1);  Eyes::look(0.9f, 0);  break;
    case 'd': turn(-1); Eyes::look(-0.9f, 0); break;
    default:  Drive::stop(); manualUntil = 0; return;
  }
  manualUntil = (now + ms) | 1;  // 0 means "not driving"
}

void Behavior::changeSpeed(int deltaPercent) {
  speedPct = constrain((int)speedPct + deltaPercent, 50, 150);
  Serial.print(F(TXT("Speed ", "Tempo ")));
  Serial.print(speedPct);
  Serial.println(F(" %"));
}

int Behavior::speed() { return speedPct; }

void Behavior::nextTemper() {
  temper = (temper + 1) % (sizeof(TEMPERS) / sizeof(TEMPERS[0]));
  speedPct = TEMPERS[temper].speed;
  Serial.print(F(TXT("Temper: ", "Laune: ")));
  Serial.println(TEMPERS[temper].name);
}

const char *Behavior::stateName() { return name(state); }
const char *Behavior::temperName() { return TEMPERS[temper].name; }

void Behavior::printStatus(Print &out) {
  out.print(F(TXT("State: ", "Zustand: ")));
  out.print(name(state));
  out.print(F(TXT(" | Distance: ", " | Abstand: ")));
  uint16_t d = Sonar::cm();
  if (!Sonar::ok()) out.print(F(TXT("NO SENSOR", "KEIN SENSOR")));
  else if (d == SONAR_FAR) out.print(F(TXT("clear", "frei")));
  else { out.print(d); out.print(F(" cm")); }
  out.print(F(TXT(" | Speed: ", " | Tempo: ")));
  out.print(speedPct);
  out.print(F(TXT(" % | Motors L ", " % | Motoren L ")));
  out.print(Drive::left());
  out.print(F(" R "));
  out.print(Drive::right());
  out.print(F(TXT(" | Eyes ", " | Augen ")));
  out.print(Eyes::fps(), 0);
  out.print(F(" fps | OLED "));
  out.print(Status::found() ? F("ok") : F(TXT("missing", "fehlt")));
  char ip[16];
  Web::address(ip, sizeof(ip));
  out.print(F(TXT(" | Wi-Fi ", " | WLAN ")));
  out.print(ip);
  if (BATTERY_ENABLED) {
    out.print(F(TXT(" | Battery ", " | Akku ")));
    out.print(Status::batteryV(), 2);
    out.print(F(" V"));
  }
  out.println();
}
