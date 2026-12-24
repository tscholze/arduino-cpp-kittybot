#include "Lights.h"
#include "config.h"
#include <Adafruit_NeoPixel.h>

namespace {
Adafruit_NeoPixel strip(LIGHT_COUNT, PIN_LIGHTS, NEO_GRB + NEO_KHZ800);
LightMode mode_ = LightMode::Off;
uint32_t lastFrame = 0;

Rgb scale(Rgb c, float f) {
  f = constrain(f, 0.0f, 1.0f);
  return {(uint8_t)(c.r * f), (uint8_t)(c.g * f), (uint8_t)(c.b * f)};
}

float wave(uint32_t now, uint16_t period) {  // 0 … 1
  return 0.5f + 0.5f * sinf((now % period) * TWO_PI / period);
}

Rgb pixel(uint8_t i, uint32_t now) {
  switch (mode_) {
    case LightMode::Breathe: return scale(EYE_COLOR_NORMAL, 0.15f + 0.5f * wave(now, 3500));
    case LightMode::Scan: {  // a light runs back and forth
      float pos = wave(now, 1600) * (LIGHT_COUNT - 1);
      return scale(EYE_COLOR_NORMAL, 1.0f - fabsf(i - pos) * 0.4f);
    }
    case LightMode::Alert: return scale(EYE_COLOR_SURPRISED, now % 200 < 100 ? 1 : 0.1f);
    case LightMode::Love:  return scale(EYE_COLOR_HAPPY, 0.3f + 0.7f * wave(now + i * 90, 900));
    case LightMode::Sleep: return scale(EYE_COLOR_SLEEPY, 0.05f + 0.2f * wave(now, 5000));
    case LightMode::Error: return scale({255, 0, 0}, (i % 2) == (now / 500 % 2) ? 0.8f : 0);
    case LightMode::Test:  return i == now / 300 % LIGHT_COUNT ? Rgb{255, 255, 255} : Rgb{0, 40, 35};
    default: return {0, 0, 0};
  }
}
}  // namespace

void Lights::begin() {
  strip.begin();
  strip.setBrightness(LIGHT_BRIGHTNESS);
  strip.clear();
  strip.show();
}

void Lights::update(uint32_t now) {
  static uint32_t shown[LIGHT_COUNT] = {};
  if (now - lastFrame < 20) return;
  lastFrame = now;
  bool changed = false;
  for (uint8_t i = 0; i < LIGHT_COUNT; i++) {
    Rgb p = pixel(i, now);
    uint32_t c = strip.Color(p.r, p.g, p.b);
    if (c == shown[i]) continue;
    shown[i] = c;
    strip.setPixelColor(i, c);
    changed = true;
  }
  if (changed) strip.show();
}

void Lights::setMode(LightMode m) { mode_ = m; }
