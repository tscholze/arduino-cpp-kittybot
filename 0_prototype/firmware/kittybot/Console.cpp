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
  Serial.println(F("\nKittyBot v" KITTYBOT_VERSION " – Befehle (Enter nach jedem Befehl ist ok):"));
  Serial.println(F("  1        herumstreunen"));
  Serial.println(F("  0        sitzen"));
  Serial.println(F("  n        schlafen"));
  Serial.println(F("  w a s d  von Hand fahren (je 0,6 s), q = stopp"));
  Serial.println(F("  + / -    Tempo 50–150 %"));
  Serial.println(F("  i        Status"));
  Serial.println(F("Tests:"));
  Serial.println(F("  m        Motoren einzeln (Katze vorher hochheben!)"));
  Serial.println(F("  e        Augen: LED-Reihenfolge, Blickrichtungen, Stimmungen"));
  Serial.println(F("  u        Ultraschall 5 s lang anzeigen"));
  Serial.println(F("  t        Schwanz einmal ganz hin und her"));
  Serial.println(F("  z        Schwanz-Servo auf Mitte halten (zum Aufstecken des Horns)"));
  Serial.println(F("  h        diese Hilfe\n"));
}

void step(const __FlashStringHelper *text, int l, int r) {
  Serial.println(text);
  Drive::runRaw(l, r);
  idle(1200);
  Drive::runRaw(0, 0);
  idle(400);
}

void testMotors() {
  Serial.println(F("Motortest: Katze hochheben, die Räder müssen frei drehen! Start in 3 s."));
  idle(3000);
  step(F("  links vorwärts"), SPEED_CRUISE, 0);
  step(F("  links rückwärts"), -SPEED_CRUISE, 0);
  step(F("  rechts vorwärts"), 0, SPEED_CRUISE);
  step(F("  rechts rückwärts"), 0, -SPEED_CRUISE);
  step(F("  beide vorwärts"), SPEED_CRUISE, SPEED_CRUISE);
  Serial.println(F("Falsches Rad oder falsche Richtung? In config.h MOTOR_INVERT_LEFT/RIGHT"));
  Serial.println(F("auf true setzen oder die Motoradern an M3/M4 tauschen."));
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

void testEyes() {
  Serial.println(F("Augentest 1/3: je Auge 4 s LED 0 rot, LED 1 grün, LED 2 blau."));
  Serial.println(F("  Zuerst das linke Auge, dann das rechte. Steht Rot nicht oben, den Winkel in"));
  Serial.println(F("  EYE_LED0_ANGLE eintragen (von vorn gesehen, im Uhrzeigersinn). Läuft"));
  Serial.println(F("  Rot -> Grün gegen den Uhrzeigersinn, EYE_CLOCKWISE auf false setzen."));
  Eyes::showLedOrder();
  Serial.println(F("Augentest 2/3: Blickrichtungen (Lichtpunkt)"));
  Eyes::setMood(Mood::Normal);
  lookStep(F("  nach oben"), 0, 1);
  lookStep(F("  nach links der Katze (von vorn gesehen rechts)"), 1, 0);
  lookStep(F("  nach unten"), 0, -1);
  lookStep(F("  nach rechts der Katze (von vorn gesehen links)"), -1, 0);
  lookStep(F("  geradeaus"), 0, 0);
  Serial.println(F("Augentest 3/3: Stimmungen"));
  moodStep(F("  fröhlich"), Mood::Happy);
  moodStep(F("  erschrocken"), Mood::Surprised);
  moodStep(F("  müde"), Mood::Sleepy);
  moodStep(F("  normal"), Mood::Normal);
}

void testSonar() {
  Serial.println(F("Ultraschall: 5 s lang Rohwerte in cm (999 = kein Echo)"));
  uint32_t start = millis();
  while (millis() - start < 5000) {
    Serial.println(Sonar::measureOnce());
    idle(150);
  }
}

void handle(char c) {
  if (c == '\n' || c == '\r') return;
  if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
  switch (c) {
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
      Serial.println(F("Schwanz: einmal ganz hin und her"));
      Tail::sweepTest();
      Behavior::sit();
      break;
    case 'z':
      Behavior::sit();
      Tail::holdCenter();
      Serial.println(F("Servo steht auf Mitte. Horn so aufstecken, dass der Schwanz gerade nach"));
      Serial.println(F("hinten zeigt. Mit „0“ wieder lösen."));
      break;
    case 'h': case '?': printHelp(); break;
    default:
      Serial.print(F("Unbekannter Befehl: "));
      Serial.println(c);
      break;
  }
}
}  // namespace

void Console::begin() {
  Serial.begin(115200);
  Serial.print(F("\nKittyBot v" KITTYBOT_VERSION " (Prototyp)"));
  Serial.println(F(" bereit. Hand 1 s vor die Schnauze halten oder „1“ senden."));
  printHelp();
}

void Console::update() {
  while (Serial.available()) handle(Serial.read());
}
