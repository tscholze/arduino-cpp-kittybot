#include "Eyes.h"
#include "config.h"
#include <Adafruit_NeoPixel.h>

namespace {
const uint8_t N = EYE_LEDS * 2;
const uint16_t FRAME_MS = 20;
const uint16_t BLINK_MS = 220;

Adafruit_NeoPixel strip(N, PIN_EYES, NEO_GRB + NEO_KHZ800);

float ledX[N], ledY[N];  // position of each LED in the ring, seen from the front (x right, y up)
uint32_t shown[N];       // last colours sent, to skip needless show() calls

Mood mood_ = Mood::Off;
float gazeX = 0, gazeY = 0;  // current gaze direction
float aimX = 0, aimY = 0;    // target
float lidTop = 1, lidBottom = 0;  // 0 = open, 1 = fully closed
bool autoBlink_ = true;
bool blinking = false, blinkTwice = false;
uint32_t blinkStart = 0, nextBlink = 0, lastFrame = 0;

float clamp01(float v) { return v < 0 ? 0 : (v > 1 ? 1 : v); }

void forceRedraw() {
  for (uint8_t i = 0; i < N; i++) shown[i] = 0xFFFFFFFFUL;
}

void startBlink(uint32_t now) {
  blinking = true;
  blinkStart = now;
}

void render(uint32_t now) {
  Rgb col = EYE_COLOR_NORMAL;
  float bright = 1, wantTop = 0, wantBottom = 0;
  bool glint = true;
  switch (mood_) {
    case Mood::Off:
      bright = 0;
      glint = false;
      break;
    case Mood::Normal:
      break;
    case Mood::Happy:  // only the upper arc lights up: ^ ^
      col = EYE_COLOR_HAPPY;
      wantBottom = 0.55f;
      glint = false;
      break;
    case Mood::Surprised:
      col = EYE_COLOR_SURPRISED;
      glint = false;
      break;
    case Mood::Sleepy:  // half closed, slow "breathing"
      col = EYE_COLOR_SLEEPY;
      wantTop = 0.6f;
      glint = false;
      bright = 0.45f + 0.3f * sin(now * 0.0021f);
      break;
  }

  // Lids and gaze glide smoothly to the target
  lidTop += (wantTop - lidTop) * 0.2f;
  lidBottom += (wantBottom - lidBottom) * 0.2f;
  gazeX += (aimX - gazeX) * 0.18f;
  gazeY += (aimY - gazeY) * 0.18f;

  float top = lidTop;
  if (blinking) {
    float t = (now - blinkStart) / (float)BLINK_MS;
    if (t >= 1) {
      if (blinkTwice) {
        blinkTwice = false;
        blinkStart = now;
        t = 0;
      } else {
        blinking = false;
        t = 1;
      }
    }
    float closed = t < 0.5f ? t * 2 : 2 - t * 2;  // 0 → 1 → 0
    if (closed > top) top = closed;
  }

  float topEdge = 1.15f - 2.3f * top;          // LEDs above are covered by the upper lid
  float bottomEdge = -1.15f + 2.3f * lidBottom;  // LEDs below by the lower lid

  float gm = sqrt(gazeX * gazeX + gazeY * gazeY);
  float nx = 0, ny = 0;
  if (gm > 0.01f) {
    nx = gazeX / gm;
    ny = gazeY / gm;
  }
  if (gm > 1) gm = 1;

  bool changed = false;
  for (uint8_t i = 0; i < N; i++) {
    float x = ledX[i], y = ledY[i];
    float vis = clamp01((topEdge - y) * 3) * clamp01((y - bottomEdge) * 3) * bright;
    float r = col.r, g = col.g, b = col.b;
    if (glint && gm > 0.01f) {
      float d = x * nx + y * ny;  // 1 = LED lies exactly in the gaze direction
      if (d > 0) {
        float a = gm * d * d * d;
        r += (EYE_COLOR_GLINT.r - r) * a;
        g += (EYE_COLOR_GLINT.g - g) * a;
        b += (EYE_COLOR_GLINT.b - b) * a;
      } else {
        vis *= 1 + 0.6f * gm * d;  // opposite side darker
      }
    }
    uint32_t c = strip.Color(r * vis, g * vis, b * vis);
    if (c != shown[i]) {
      strip.setPixelColor(i, c);
      shown[i] = c;
      changed = true;
    }
  }
  // show() briefly disables interrupts (the servo may twitch), so only on changes
  if (changed) strip.show();
}
}  // namespace

void Eyes::begin() {
  strip.begin();
  strip.setBrightness(EYE_BRIGHTNESS);
  strip.clear();
  strip.show();
  for (uint8_t e = 0; e < 2; e++) {
    for (uint8_t i = 0; i < EYE_LEDS; i++) {
      float deg = EYE_LED0_ANGLE[e] + (EYE_CLOCKWISE[e] ? 1 : -1) * (360.0f / EYE_LEDS) * i;
      ledX[e * EYE_LEDS + i] = sin(deg * DEG_TO_RAD);
      ledY[e * EYE_LEDS + i] = cos(deg * DEG_TO_RAD);
    }
  }
  forceRedraw();
  nextBlink = millis() + 3000;
}

void Eyes::update(uint32_t now) {
  if (now - lastFrame < FRAME_MS) return;
  lastFrame = now;
  if (autoBlink_ && !blinking && (mood_ == Mood::Normal || mood_ == Mood::Happy) &&
      (int32_t)(now - nextBlink) >= 0) {
    startBlink(now);
    blinkTwice = random(5) == 0;
    nextBlink = now + random(2500, 6500);
  }
  render(now);
}

void Eyes::setMood(Mood m) {
  if (m == Mood::Surprised) lidTop = lidBottom = 0;  // surprised: wide open at once
  mood_ = m;
}

Mood Eyes::mood() { return mood_; }

void Eyes::look(float side, float up) {
  aimX = constrain(side, -1.0f, 1.0f);  // seen from the front: the cat's left = right
  aimY = constrain(up, -1.0f, 1.0f);
}

void Eyes::blink() {
  startBlink(millis());
  blinkTwice = false;
}

void Eyes::setAutoBlink(bool on) { autoBlink_ = on; }

void Eyes::showLedOrder() {
  for (uint8_t e = 0; e < 2; e++) {
    strip.clear();
    for (uint8_t i = 0; i < EYE_LEDS; i++) strip.setPixelColor(e * EYE_LEDS + i, strip.Color(25, 25, 25));
    strip.setPixelColor(e * EYE_LEDS + 0, strip.Color(255, 0, 0));
    strip.setPixelColor(e * EYE_LEDS + 1, strip.Color(0, 255, 0));
    strip.setPixelColor(e * EYE_LEDS + 2, strip.Color(0, 0, 255));
    strip.show();
    delay(4000);
  }
  strip.clear();
  strip.show();
  forceRedraw();
}
