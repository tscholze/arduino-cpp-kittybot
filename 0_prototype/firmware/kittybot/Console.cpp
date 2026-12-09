#include "Console.h"
#include "config.h"
#include "Behavior.h"
#include "Drive.h"
#include "Eyes.h"
#include "Sonar.h"
#include "Tail.h"

namespace {
// Wartet, hält dabei aber Augen und Schwanz in Bewegung
void idle(uint32_t ms) {
  uint32_t start = millis();
  while (millis() - start < ms) {
    uint32_t now = millis();
    Eyes::update(now);
    Tail::update(now);
  }
}

void printHelp() {
  Serial.println(F(TXT("\nKittyBot v" KITTYBOT_VERSION " – commands (pressing Enter after each one is fine):", "\nKittyBot v" KITTYBOT_VERSION " – Befehle (Enter nach jedem Befehl ist ok):")));
  Serial.println(F(TXT("  1        roam", "  1        herumstreunen")));
  Serial.println(F(TXT("  0        sit", "  0        sitzen")));
  Serial.println(F(TXT("  n        sleep", "  n        schlafen")));
  Serial.println(F(TXT("  w a s d  drive manually (0.6 s each), q = stop", "  w a s d  von Hand fahren (je 0,6 s), q = stopp")));
  Serial.println(F(TXT("  + / -    speed 50–150 %", "  + / -    Tempo 50–150 %")));
  Serial.println(F(TXT("  i        status", "  i        Status")));
  Serial.println(F(TXT("  f0 … f4  set the eye mood (f alone lists them)", "  f0 … f4  Augen-Stimmung setzen (f allein zeigt die Liste)")));
  Serial.println(F(TXT("  c        cycle through all moods", "  c        alle Stimmungen nacheinander zeigen")));
  Serial.println(F("Tests:"));
  Serial.println(F(TXT("  m        motors one by one (lift the cat up first!)", "  m        Motoren einzeln (Katze vorher hochheben!)")));
  Serial.println(F(TXT("  e        eyes: LED order, gaze directions, moods", "  e        Augen: LED-Reihenfolge, Blickrichtungen, Stimmungen")));
  Serial.println(F(TXT("  u        show ultrasonic readings for 5 s", "  u        Ultraschall 5 s lang anzeigen")));
  Serial.println(F(TXT("  t        sweep the tail once", "  t        Schwanz einmal ganz hin und her")));
  Serial.println(F(TXT("  z        hold the tail servo at centre (for fitting the horn)", "  z        Schwanz-Servo auf Mitte halten (zum Aufstecken des Horns)")));
  Serial.println(F(TXT("  h        this help\n", "  h        diese Hilfe\n")));
}

void step(const __FlashStringHelper *text, int l, int r) {
  Serial.println(text);
  Drive::runRaw(l, r);
  idle(1200);
  Drive::runRaw(0, 0);
  idle(400);
}

void testMotors() {
  Serial.println(F(TXT("Motor test: lift the cat up, the wheels must turn freely! Starting in 3 s.", "Motortest: Katze hochheben, die Räder müssen frei drehen! Start in 3 s.")));
  idle(3000);
  step(F(TXT("  left forward", "  links vorwärts")), SPEED_CRUISE, 0);
  step(F(TXT("  left backward", "  links rückwärts")), -SPEED_CRUISE, 0);
  step(F(TXT("  right forward", "  rechts vorwärts")), 0, SPEED_CRUISE);
  step(F(TXT("  right backward", "  rechts rückwärts")), 0, -SPEED_CRUISE);
  step(F(TXT("  both forward", "  beide vorwärts")), SPEED_CRUISE, SPEED_CRUISE);
  Serial.println(F(TXT("Wrong wheel or wrong direction? In config.h, set MOTOR_INVERT_LEFT/RIGHT", "Falsches Rad oder falsche Richtung? In config.h MOTOR_INVERT_LEFT/RIGHT")));
  Serial.println(F(TXT("to true or swap the motor wires on M3/M4.", "auf true setzen oder die Motoradern an M3/M4 tauschen.")));
}

void lookStep(const __FlashStringHelper *text, float side, float up) {
  Serial.println(text);
  Eyes::look(side, up);
  idle(1300);
}

void moodStep(const __FlashStringHelper *text, Mood m) {
  Serial.println(text);
  Eyes::setMood(m);
  idle(1800);
}

const Mood MOODS[] = {Mood::Off, Mood::Normal, Mood::Happy, Mood::Surprised, Mood::Sleepy};
const uint8_t MOOD_COUNT = sizeof(MOODS) / sizeof(MOODS[0]);
bool waitMood = false;  // nach „f“ wartet die Konsole auf die Ziffer

const __FlashStringHelper *moodName(Mood m) {
  switch (m) {
    case Mood::Off:       return F(TXT("off", "aus"));
    case Mood::Normal:    return F("normal");
    case Mood::Happy:     return F(TXT("happy", "fröhlich"));
    case Mood::Surprised: return F(TXT("surprised", "erschrocken"));
    case Mood::Sleepy:    return F(TXT("sleepy", "müde"));
  }
  return F("?");
}

void listMoods() {
  Serial.print(F(TXT("Moods:", "Stimmungen:")));
  for (uint8_t i = 0; i < MOOD_COUNT; i++) {
    Serial.print(F("  f"));
    Serial.print(i);
    Serial.print(' ');
    Serial.print(moodName(MOODS[i]));
  }
  Serial.println();
}

void setMood(uint8_t i) {
  Eyes::setMood(MOODS[i]);
  Serial.print(F(TXT("Mood: ", "Stimmung: ")));
  Serial.print(moodName(MOODS[i]));
  Serial.println(F(TXT(" (until the cat changes state)", " (bis die Katze den Zustand wechselt)")));
}

void cycleMoods() {
  Serial.println(F(TXT("All moods, 2 s each:", "Alle Stimmungen, je 2 s:")));
  Eyes::look(0, 0);
  for (uint8_t i = 0; i < MOOD_COUNT; i++) {
    Serial.print(F("  "));
    Serial.println(moodName(MOODS[i]));
    Eyes::setMood(MOODS[i]);
    idle(2000);
  }
  Eyes::setMood(Mood::Normal);
}

void testEyes() {
  Serial.println(F(TXT("Eye test 1/3: 4 s per eye, LED 0 red, LED 1 green, LED 2 blue.", "Augentest 1/3: je Auge 4 s LED 0 rot, LED 1 grün, LED 2 blau.")));
  Serial.println(F(TXT("  Left eye first, then the right one. If red is not at the top, enter the angle", "  Zuerst das linke Auge, dann das rechte. Steht Rot nicht oben, den Winkel in")));
  Serial.println(F(TXT("  in EYE_LED0_ANGLE (seen from the front, clockwise). If red -> green runs", "  EYE_LED0_ANGLE eintragen (von vorn gesehen, im Uhrzeigersinn). Läuft")));
  Serial.println(F(TXT("  counter-clockwise, set EYE_CLOCKWISE to false.", "  Rot -> Grün gegen den Uhrzeigersinn, EYE_CLOCKWISE auf false setzen.")));
  Eyes::showLedOrder();
  Serial.println(F(TXT("Eye test 2/3: gaze directions (light spot)", "Augentest 2/3: Blickrichtungen (Lichtpunkt)")));
  Eyes::setMood(Mood::Normal);
  lookStep(F(TXT("  up", "  nach oben")), 0, 1);
  lookStep(F(TXT("  to the cat's left (right as seen from the front)", "  nach links der Katze (von vorn gesehen rechts)")), 1, 0);
  lookStep(F(TXT("  down", "  nach unten")), 0, -1);
  lookStep(F(TXT("  to the cat's right (left as seen from the front)", "  nach rechts der Katze (von vorn gesehen links)")), -1, 0);
  lookStep(F(TXT("  straight ahead", "  geradeaus")), 0, 0);
  Serial.println(F(TXT("Eye test 3/3: moods", "Augentest 3/3: Stimmungen")));
  moodStep(F(TXT("  happy", "  fröhlich")), Mood::Happy);
  moodStep(F(TXT("  surprised", "  erschrocken")), Mood::Surprised);
  moodStep(F(TXT("  sleepy", "  müde")), Mood::Sleepy);
  moodStep(F("  normal"), Mood::Normal);
}

void testSonar() {
  Serial.println(F(TXT("Ultrasonic: raw values in cm for 5 s (999 = no echo)", "Ultraschall: 5 s lang Rohwerte in cm (999 = kein Echo)")));
  uint32_t start = millis();
  while (millis() - start < 5000) {
    Serial.println(Sonar::measureOnce());
    idle(150);
  }
}

void handle(char c) {
  if (c == '\n' || c == '\r') return;
  if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
  if (waitMood) {
    waitMood = false;
    if (c >= '0' && c < '0' + MOOD_COUNT) {
      setMood(c - '0');
      return;
    }
  }
  switch (c) {
    case 'f': waitMood = true; listMoods(); break;
    case 'c': Behavior::sit(); cycleMoods(); Behavior::sit(); break;
    case '1': Behavior::roam(); break;
    case '0': Behavior::sit(); break;
    case 'n': Behavior::nap(); break;
    case 'w': case 'a': case 's': case 'd': case 'q': case ' ':
      Behavior::manual(c);
      break;
    case '+': Behavior::changeSpeed(10); break;
    case '-': Behavior::changeSpeed(-10); break;
    case 'i': Behavior::printStatus(Serial); break;
    case 'm': Behavior::sit(); Drive::halt(); testMotors(); Behavior::sit(); break;
    case 'e': Behavior::sit(); testEyes(); Behavior::sit(); break;
    case 'u': Behavior::sit(); testSonar(); Behavior::sit(); break;
    case 't':
      Behavior::sit();
      Serial.println(F(TXT("Tail: one full sweep", "Schwanz: einmal ganz hin und her")));
      Tail::sweepTest();
      Behavior::sit();
      break;
    case 'z':
      Behavior::sit();
      Tail::holdCenter();
      Serial.println(F(TXT("Servo is at centre. Fit the horn so that the tail points straight", "Servo steht auf Mitte. Horn so aufstecken, dass der Schwanz gerade nach")));
      Serial.println(F(TXT("backwards. Send \"0\" to release it.", "hinten zeigt. Mit „0“ wieder lösen.")));
      break;
    case 'h': case '?': printHelp(); break;
    default:
      Serial.print(F(TXT("Unknown command: ", "Unbekannter Befehl: ")));
      Serial.println(c);
      break;
  }
}
}  // namespace

void Console::begin() {
  Serial.begin(115200);
  Serial.print(F(TXT("\nKittyBot v" KITTYBOT_VERSION " (prototype)", "\nKittyBot v" KITTYBOT_VERSION " (Prototyp)")));
  Serial.println(F(TXT(" ready. Hold your hand in front of the snout for 1 s or send \"1\".", " bereit. Hand 1 s vor die Schnauze halten oder „1“ senden.")));
  printHelp();
}

void Console::update() {
  while (Serial.available()) handle(Serial.read());
}
