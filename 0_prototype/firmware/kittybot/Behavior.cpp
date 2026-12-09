#include "Behavior.h"
#include "config.h"
#include "Drive.h"
#include "Eyes.h"
#include "Sonar.h"
#include "Tail.h"

namespace {
enum class State : uint8_t { Wake, Sit, Happy, Roam, Pause, Avoid, Nap, Manual };

State state = State::Wake;
uint8_t phase = 0;
uint32_t phaseSince = 0, phaseLen = 0;
uint32_t roamStart = 0, nextPause = 0, nextGlance = 0, lastAvoid = 0;
uint32_t handSince = 0, manualUntil = 0;
int8_t turnDir = 1;        // +1 = links drehen, -1 = rechts
uint8_t avoidTurns = 0;    // Drehversuche im aktuellen Ausweichen
uint8_t avoidStreak = 0;   // Ausweichen kurz hintereinander (Ecke)
bool manualForward = false;
uint8_t speedPct = 100;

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

// Hand (oder Pfote) wird DIST_HAND cm vor der Schnauze gehalten?
bool handHeld(uint32_t now) {
  if (Sonar::cm() <= DIST_HAND) {
    if (!handSince) handSince = now | 1;
    return now - handSince >= HAND_HOLD_MS;
  }
  handSince = 0;
  return false;
}

const __FlashStringHelper *name(State s) {
  switch (s) {
    case State::Wake:   return F(TXT("Waking up", "Aufwachen"));
    case State::Sit:    return F(TXT("Sitting", "Sitzen"));
    case State::Happy:  return F(TXT("Happy", "Freuen"));
    case State::Roam:   return F(TXT("Roaming", "Streunen"));
    case State::Pause:  return F(TXT("Looking around", "Umschauen"));
    case State::Avoid:  return F(TXT("Avoiding", "Ausweichen"));
    case State::Nap:    return F(TXT("Sleeping", "Schlafen"));
    case State::Manual: return F(TXT("Manual", "Manuell"));
  }
  return F("?");
}

void enter(State s, uint32_t now) {
  state = s;
  setPhase(0, now, 0);
  handSince = 0;
  Eyes::setAutoBlink(true);
  switch (s) {
    case State::Wake:
      Drive::halt();
      Eyes::setMood(Mood::Sleepy);
      Eyes::look(0, 0);
      Tail::setMode(TailMode::Rest);
      setPhase(0, now, 1500);
      break;
    case State::Sit:
      Drive::stop();
      Eyes::setMood(Mood::Normal);
      Tail::setMode(TailMode::Rest);
      nextGlance = now + 1000;
      break;
    case State::Happy:
      Drive::stop();
      Eyes::setMood(Mood::Happy);
      Eyes::look(0, 0);
      Tail::setMode(TailMode::WagFast);
      setPhase(0, now, 300);
      break;
    case State::Roam:
      Eyes::setMood(Mood::Normal);
      Tail::setMode(TailMode::Sway);
      nextPause = now + random(PAUSE_MIN_MS, PAUSE_MAX_MS);
      break;
    case State::Pause:
      Drive::stop();
      Tail::setMode(TailMode::Sway);
      setPhase(0, now, 300);
      break;
    case State::Avoid:
      Drive::halt();
      Eyes::setMood(Mood::Surprised);
      Eyes::look(0, 0);
      Tail::setMode(TailMode::WagFast);
      // In einer Ecke immer in dieselbe Richtung weiterdrehen, sonst zufällig
      avoidStreak = (now - lastAvoid < 4000) ? avoidStreak + 1 : 0;
      if (avoidStreak == 0) turnDir = random(2) ? 1 : -1;
      lastAvoid = now;
      avoidTurns = 0;
      setPhase(0, now, AVOID_STOP_MS);
      break;
    case State::Nap:
      Drive::stop();
      Eyes::setMood(Mood::Sleepy);
      Eyes::look(0, 0);
      Eyes::setAutoBlink(false);
      Tail::setMode(TailMode::Rest);
      break;
    case State::Manual:
      Eyes::setMood(Mood::Normal);
      Tail::setMode(TailMode::Sway);
      manualUntil = 0;
      manualForward = false;
      break;
  }
  Serial.print(F("-> "));
  Serial.println(name(s));
}

void startRoaming(uint32_t now) {
  roamStart = now;
  enter(State::Roam, now);
}

// ---------- Zustände ----------

void updateWake(uint32_t now) {
  if (!phaseDone(now)) return;
  if (phase == 0) {  // Augen gehen auf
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
  if (Sonar::cm() < DIST_CURIOUS) {  // jemand kommt näher: hinschauen, wedeln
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
  if (phase < 6) {  // Freudentänzchen: 3× links-rechts
    turn(phase % 2 ? -1 : 1);
    setPhase(phase + 1, now, 160);
  } else if (phase == 6) {
    Drive::stop();
    setPhase(7, now, 500);
  } else {
    startRoaming(now);
  }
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
    Eyes::look(0, 0);  // auf das Hindernis konzentrieren
  } else {
    Eyes::look(0.45f * sin(now * 0.0011f), 0.1f + 0.15f * sin(now * 0.0007f));  // umherschauen
  }
  drive(v, v);
  if (reached(nextPause, now)) enter(State::Pause, now);
  else if (now - roamStart >= ROAM_MAX_MS) enter(State::Nap, now);
}

void updatePause(uint32_t now) {
  if (!phaseDone(now)) return;
  switch (phase) {
    case 0: Eyes::look(0.9f, 0.1f);  setPhase(1, now, 800); break;  // nach links
    case 1: Eyes::look(-0.9f, 0.1f); setPhase(2, now, 900); break;  // nach rechts
    case 2: Eyes::look(0, 0); Eyes::blink(); setPhase(3, now, 600); break;
    default: enter(State::Roam, now); break;
  }
}

void updateAvoid(uint32_t now) {
  if (!phaseDone(now)) return;
  switch (phase) {
    case 0: {  // erschrocken stehen bleiben, dann zurücksetzen
      Eyes::setMood(Mood::Normal);
      Eyes::look(turnDir * 0.9f, 0);
      drive(-SPEED_BACK, -SPEED_BACK);
      setPhase(1, now, AVOID_BACK_MS);
      break;
    }
    case 1: {  // wegdrehen
      uint32_t len = random(TURN_MIN_MS, TURN_MAX_MS);
      if (avoidStreak >= 3) len += TURN_EXTRA_MS;
      turn(turnDir);
      setPhase(2, now, len);
      break;
    }
    case 2:  // anhalten, Sensor ein paar Messungen machen lassen
      Drive::stop();
      setPhase(3, now, 250);
      break;
    default:  // frei? sonst weiterdrehen
      if (Sonar::cm() >= DIST_AVOID + 15) {
        enter(State::Roam, now);
      } else if (++avoidTurns > 8) {
        enter(State::Sit, now);  // ringsum zu: aufgeben und warten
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
  if (manualForward && Sonar::cm() < DIST_AVOID) {  // Schutz auch im Handbetrieb
    Drive::halt();
    manualForward = false;
    Eyes::setMood(Mood::Surprised);
  }
}
}  // namespace

void Behavior::begin(uint32_t now) { enter(State::Wake, now); }

void Behavior::update(uint32_t now) {
  switch (state) {
    case State::Wake:   updateWake(now);   break;
    case State::Sit:    updateSit(now);    break;
    case State::Happy:  updateHappy(now);  break;
    case State::Roam:   updateRoam(now);   break;
    case State::Pause:  updatePause(now);  break;
    case State::Avoid:  updateAvoid(now);  break;
    case State::Nap:    updateNap(now);    break;
    case State::Manual: updateManual(now); break;
  }
}

void Behavior::sit() { enter(State::Sit, millis()); }
void Behavior::roam() { startRoaming(millis()); }
void Behavior::nap() { enter(State::Nap, millis()); }

void Behavior::manual(char cmd) {
  uint32_t now = millis();
  if (state != State::Manual) enter(State::Manual, now);
  Eyes::setMood(Mood::Normal);
  manualForward = false;
  switch (cmd) {
    case 'w':
      if (Sonar::cm() < DIST_AVOID) {
        Eyes::setMood(Mood::Surprised);
        Serial.println(F(TXT("Obstacle in front of the snout", "Hindernis vor der Schnauze")));
        return;
      }
      drive(SPEED_CRUISE, SPEED_CRUISE);
      Eyes::look(0, 0);
      manualForward = true;
      break;
    case 's': drive(-SPEED_BACK, -SPEED_BACK); Eyes::look(0, -0.6f); break;
    case 'a': turn(1);  Eyes::look(0.9f, 0);  break;
    case 'd': turn(-1); Eyes::look(-0.9f, 0); break;
    default:  Drive::stop(); manualUntil = 0; return;
  }
  manualUntil = now + MANUAL_MS;
}

void Behavior::changeSpeed(int deltaPercent) {
  speedPct = constrain((int)speedPct + deltaPercent, 50, 150);
  Serial.print(F(TXT("Speed ", "Tempo ")));
  Serial.print(speedPct);
  Serial.println(F(" %"));
}

void Behavior::printStatus(Print &out) {
  out.print(F(TXT("State: ", "Zustand: ")));
  out.print(name(state));
  out.print(F(TXT(" | Distance: ", " | Abstand: ")));
  uint16_t d = Sonar::cm();
  if (d == SONAR_FAR) out.print(F(TXT("clear", "frei")));
  else { out.print(d); out.print(F(" cm")); }
  out.print(F(TXT(" | Speed: ", " | Tempo: ")));
  out.print(speedPct);
  out.print(F(TXT(" % | Motors L ", " % | Motoren L ")));
  out.print(Drive::left());
  out.print(F(" R "));
  out.println(Drive::right());
}
