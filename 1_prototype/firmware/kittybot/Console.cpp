#include "Console.h"
#include "config.h"
#include "Behavior.h"
#include "Buttons.h"
#include "Drive.h"
#include "Eyes.h"
#include "Lights.h"
#include "Sonar.h"
#include "Status.h"
#include "Tail.h"
#include "Touch.h"
#include "Web.h"
#include <esp_system.h>

namespace {
// Waits, but keeps everything except the behaviour running. The stop button aborts the
// running test: motors off at once, and every further idle() returns immediately.
bool aborted = false;

bool idle(uint32_t ms) {
  uint32_t start = millis();
  while (!aborted && millis() - start < ms) {
    uint32_t now = millis();
    Buttons::update(now);
    Touch::update(now);
    Sonar::update(now);
    Tail::update(now);
    Lights::update(now);
    if (Buttons::take() == Button::Stop || Web::takeStop()) {
      Drive::halt();
      aborted = true;
      Serial.println(F(TXT("Stopped", "Gestoppt")));
    }
    delay(1);
  }
  return !aborted;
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
  Serial.println(F(TXT("  e        eyes: test picture, gaze directions, moods", "  e        Augen: Testbild, Blickrichtungen, Stimmungen")));
  Serial.println(F(TXT("  u        show ultrasonic readings for 5 s", "  u        Ultraschall 5 s lang anzeigen")));
  Serial.println(F(TXT("  t        sweep the tail once", "  t        Schwanz einmal ganz hin und her")));
  Serial.println(F(TXT("  z        hold the tail servo at centre (for fitting the horn)", "  z        Schwanz-Servo auf Mitte halten (zum Aufstecken des Horns)")));
  Serial.println(F(TXT("  l        lights: every LED and all effects", "  l        Lichter: jede LED und alle Effekte")));
  Serial.println(F(TXT("  b        show buttons and petting for 10 s", "  b        Knöpfe und Streicheln 10 s lang anzeigen")));
  Serial.println(F(TXT("  o        next page on the OLED", "  o        nächste Seite auf dem OLED")));
  Serial.println(F(TXT("  p        power test: everything at once for 10 min (lift the cat up first!)", "  p        Stromtest: alles gleichzeitig, 10 min (Katze vorher hochheben!)")));
  Serial.println(F(TXT("  The stop button ends every test.", "  Der Stopp-Knopf beendet jeden Test.")));
  Serial.println(F(TXT("  h        this help\n", "  h        diese Hilfe\n")));
}

void step(const __FlashStringHelper *text, int l, int r) {
  if (aborted) return;
  Serial.println(text);
  Drive::runRaw(l, r);
  idle(1200);
  Drive::runRaw(0, 0);
  idle(400);
}

void testMotors() {
  Serial.println(F(TXT("Motor test: lift the cat up, the wheels must turn freely! Starting in 3 s.", "Motortest: Katze hochheben, die Räder müssen frei drehen! Start in 3 s.")));
  if (!idle(3000)) return;
  step(F(TXT("  left forward", "  links vorwärts")), SPEED_CRUISE, 0);
  step(F(TXT("  left backward", "  links rückwärts")), -SPEED_CRUISE, 0);
  step(F(TXT("  right forward", "  rechts vorwärts")), 0, SPEED_CRUISE);
  step(F(TXT("  right backward", "  rechts rückwärts")), 0, -SPEED_CRUISE);
  step(F(TXT("  both forward", "  beide vorwärts")), SPEED_CRUISE, SPEED_CRUISE);
  Serial.println(F(TXT("Wrong wheel or wrong direction? In config.h, set MOTOR_INVERT_LEFT/RIGHT", "Falsches Rad oder falsche Richtung? In config.h MOTOR_INVERT_LEFT/RIGHT")));
  Serial.println(F(TXT("to true or swap the motor wires.", "auf true setzen oder die Motoradern tauschen.")));
}

void lookStep(const __FlashStringHelper *text, float side, float up) {
  if (aborted) return;
  Serial.println(text);
  Eyes::look(side, up);
  idle(1300);
}

void moodStep(const __FlashStringHelper *text, Mood m) {
  if (aborted) return;
  Serial.println(text);
  Eyes::setMood(m);
  idle(1800);
}

const Mood MOODS[] = {Mood::Off, Mood::Normal, Mood::Happy, Mood::Surprised, Mood::Sleepy};
const uint8_t MOOD_COUNT = sizeof(MOODS) / sizeof(MOODS[0]);
bool waitMood = false;  // after 'f' the console waits for the digit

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
  for (uint8_t i = 0; i < MOOD_COUNT && !aborted; i++) {
    Serial.print(F("  "));
    Serial.println(moodName(MOODS[i]));
    Eyes::setMood(MOODS[i]);
    idle(2000);
  }
  Eyes::setMood(Mood::Normal);
}

void testEyes() {
  Serial.println(F(TXT("Eye test 1/3: test picture for 8 s. The cat's left eye shows L (right as seen from", "Augentest 1/3: 8 s Testbild. Das linke Auge der Katze zeigt L (von vorn gesehen")));
  Serial.println(F(TXT("  the front), the arrow points up, dots are red, green, blue. Otherwise change", "  rechts), der Pfeil zeigt nach oben, die Punkte sind rot, grün, blau. Sonst")));
  Serial.println(F(TXT("  PIN_TFT_CS, EYE_ROTATION, EYE_RGB_ORDER or EYE_INVERT in config.h.", "  PIN_TFT_CS, EYE_ROTATION, EYE_RGB_ORDER oder EYE_INVERT in config.h ändern.")));
  Eyes::showTest(true);
  idle(8000);
  Eyes::showTest(false);
  if (aborted) return;
  Serial.println(F(TXT("Eye test 2/3: gaze directions", "Augentest 2/3: Blickrichtungen")));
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
  Serial.println(F(TXT("Ultrasonic: raw values in cm for 5 s (999 = nothing in range)", "Ultraschall: 5 s lang Rohwerte in cm (999 = nichts in Reichweite)")));
  for (uint8_t i = 0; i < 33; i++) {
    if (!idle(150)) return;
    if (Sonar::ok()) Serial.println(Sonar::raw());
    else Serial.println(F(TXT("no answer from the sensor", "Sensor antwortet nicht")));
  }
}

void testLights() {
  Serial.println(F(TXT("Lights: white dot from LED 1 to the last one, then all effects", "Lichter: weißer Punkt von LED 1 bis zur letzten, dann alle Effekte")));
  const LightMode modes[] = {LightMode::Test, LightMode::Breathe, LightMode::Scan, LightMode::Alert,
                             LightMode::Love, LightMode::Sleep, LightMode::Error};
  for (LightMode m : modes) {
    Lights::setMode(m);
    if (!idle(3000)) return;
  }
}

void testInputs() {
  Serial.println(F(TXT("Press the buttons and stroke the head (10 s). Stop ends the test.", "Knöpfe drücken und Kopf streicheln (10 s). Stopp beendet den Test.")));
  uint8_t before = 0;
  uint32_t start = millis();
  while (millis() - start < 10000) {
    if (!idle(20)) return;
    uint8_t s = Buttons::isDown(0) | Buttons::isDown(1) << 1 | Touch::petting() << 2;
    if (s == before) continue;
    before = s;
    Serial.print(F("  Start "));
    Serial.print(s & 1);
    Serial.print(F(TXT(" | Mode ", " | Modus ")));
    Serial.print(s >> 1 & 1);
    Serial.print(F(TXT(" | Petting ", " | Streicheln ")));
    Serial.println(s >> 2 & 1);
  }
}

// Everything at once. Measure the 5 V rail meanwhile: it must stay above 4.7 V.
void testPower() {
  Serial.println(F(TXT("Power test: lift the cat up, the wheels must turn freely! Starting in 5 s.", "Stromtest: Katze hochheben, die Räder müssen frei drehen! Start in 5 s.")));
  Serial.println(F(TXT("Measure the 5 V rail (at least 4.7 V) and feel whether DRV8833 and battery shield get hot.", "5-V-Schiene messen (mindestens 4,7 V) und fühlen, ob DRV8833 und Akku-Shield heiß werden.")));
  if (!idle(5000)) return;
  Lights::setMode(LightMode::Love);
  Tail::setMode(TailMode::WagFast);
  for (uint16_t i = 0; i < 150; i++) {  // 150 × 4 s
    int v = i % 2 ? -SPEED_CRUISE : SPEED_CRUISE;
    Eyes::look(i % 2 ? 0.9f : -0.9f, 0);
    Drive::runRaw(v, v);
    if (!idle(3700)) return;
    Drive::runRaw(0, 0);
    if (!idle(300)) return;
    if (i % 15 == 14) {
      Serial.print(F("  "));
      Serial.print((i + 1) / 15);
      Serial.println(F(TXT(" of 10 min", " von 10 min")));
    }
  }
  Serial.println(F(TXT("Power test passed without a restart.", "Stromtest ohne Neustart bestanden.")));
}

// A test takes over from the behaviour, afterwards the cat sits down
void runTest(void (*test)()) {
  Behavior::sit();
  Drive::halt();
  aborted = false;
  while (Buttons::take() != Button::None) {}
  test();
  Drive::halt();
  Behavior::sit();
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
    case 'c': runTest(cycleMoods); break;
    case '1': Behavior::roam(); break;
    case '0': Behavior::sit(); break;
    case 'n': Behavior::nap(); break;
    case 'w': case 'a': case 's': case 'd': case 'q': case ' ':
      Behavior::manual(c, MANUAL_MS);
      break;
    case '+': Behavior::changeSpeed(10); break;
    case '-': Behavior::changeSpeed(-10); break;
    case 'i': Behavior::printStatus(Serial); break;
    case 'm': runTest(testMotors); break;
    case 'e': runTest(testEyes); break;
    case 'u': runTest(testSonar); break;
    case 'l': runTest(testLights); break;
    case 'b': runTest(testInputs); break;
    case 'p': runTest(testPower); break;
    case 'o': Status::nextPage(); break;
    case 't': runTest([] {
        Serial.println(F(TXT("Tail: one full sweep", "Schwanz: einmal ganz hin und her")));
        Tail::sweepTest();
        idle(4500);
      });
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
  Serial.println(F(TXT(" ready. Press start, stroke the head or send \"1\".", " bereit. Start drücken, Kopf streicheln oder „1“ senden.")));
  switch (esp_reset_reason()) {
    case ESP_RST_BROWNOUT:
      Serial.println(F(TXT("!! Last restart: supply voltage dropped too low (brown-out).", "!! Letzter Neustart: Versorgungsspannung eingebrochen (Brown-out).")));
      break;
    case ESP_RST_PANIC: case ESP_RST_INT_WDT: case ESP_RST_TASK_WDT: case ESP_RST_WDT:
      Serial.println(F(TXT("!! Last restart: firmware crash.", "!! Letzter Neustart: Firmware-Absturz.")));
      break;
    default: break;
  }
  printHelp();
}

void Console::update() {
  while (Serial.available()) handle(Serial.read());
}
