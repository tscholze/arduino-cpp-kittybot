#include "Eyes.h"
#include "config.h"
#define LGFX_USE_V1
#include <LovyanGFX.hpp>

namespace {
const int SIZE = 240, MID = 120;
const int IRIS_R = 80;      // outer edge of the iris
const int GAZE_PX = 34;     // how far the iris moves
const uint16_t BLINK_MS = 220;

// ---------- Displays: one bus, two panels ----------
lgfx::Bus_SPI bus;
lgfx::Panel_GC9A01 panels[2];
lgfx::LGFX_Device eye[2];
LGFX_Sprite canvas;  // both eyes show the same picture, so one buffer is enough

// ---------- Targets, written by the main loop ----------
volatile Mood mood_ = Mood::Off;
volatile float aimX = 0, aimY = 0;
volatile bool autoBlink_ = true, blinkRequest = false, snapOpen = false, test_ = false;
volatile float fps_ = 0;

// ---------- Drawing state, used by the task only ----------
float gazeX = 0, gazeY = 0, lidTop = 1, lidBottom = 0, slit = 1, bright = 0;
bool blinking = false, blinkTwice = false;
uint32_t blinkStart = 0, nextBlink = 3000;

struct Box {
  int x0, y0, x1, y1;
};
struct Look {  // everything that decides what a frame looks like
  int cx, cy, topY, bottomY, slitW, angle;
  uint8_t r, g, b;
};

Look shownLook = {};
bool forceFull = true;

uint16_t shade(const Look &l, float f) { return lgfx::color565(l.r * f, l.g * f, l.b * f); }

Look step(uint32_t now) {
  Rgb col = EYE_COLOR_NORMAL;
  float wantBright = 1, wantTop = 0, wantBottom = 0, wantSlit = 0.42f, spin = 0.02f;
  switch (mood_) {
    case Mood::Off:       wantBright = 0; break;
    case Mood::Normal:    break;
    case Mood::Happy:     col = EYE_COLOR_HAPPY; wantBottom = 0.5f; wantSlit = 0.8f; spin = 0.05f; break;
    case Mood::Surprised: col = EYE_COLOR_SURPRISED; wantSlit = 0.12f; spin = 0.12f; break;
    case Mood::Sleepy:    col = EYE_COLOR_SLEEPY; wantTop = 0.6f; wantSlit = 0.6f; spin = 0.005f;
                          wantBright = 0.5f + 0.2f * sinf(now * 0.0021f); break;
  }
  if (snapOpen) {  // surprised: wide open at once
    snapOpen = false;
    lidTop = lidBottom = 0;
  }
  lidTop += (wantTop - lidTop) * 0.3f;
  lidBottom += (wantBottom - lidBottom) * 0.3f;
  gazeX += (aimX - gazeX) * 0.28f;
  gazeY += (aimY - gazeY) * 0.28f;
  slit += (wantSlit - slit) * 0.2f;
  bright += (wantBright - bright) * 0.3f;

  if (blinkRequest) {
    blinkRequest = false;
    blinking = true;
    blinkTwice = false;
    blinkStart = now;
  }
  if (autoBlink_ && !blinking && (mood_ == Mood::Normal || mood_ == Mood::Happy) &&
      (int32_t)(now - nextBlink) >= 0) {
    blinking = true;
    blinkStart = now;
    blinkTwice = random(5) == 0;
    nextBlink = now + random(2500, 6500);
  }
  float top = lidTop;
  if (blinking) {
    float t = (now - blinkStart) / (float)BLINK_MS;
    if (t >= 1) {
      blinking = blinkTwice;
      blinkTwice = false;
      blinkStart = now;
      t = 0;
    }
    top = max(top, t < 0.5f ? t * 2 : 2 - t * 2);  // 0 → 1 → 0
  }

  static float angle = 0;
  angle += spin * EYE_FRAME_MS;
  if (angle >= 60) angle -= 60;  // 6 equal segments: repeats every 60°

  Look l;
  l.cx = MID + (int)roundf(gazeX * GAZE_PX);
  l.cy = MID - (int)roundf(gazeY * GAZE_PX);
  l.topY = (int)roundf(top * 200);        // the upper lid covers everything above
  l.bottomY = SIZE - (int)roundf(lidBottom * 200);
  l.slitW = 4 + (int)roundf(slit * 34);
  l.angle = (int)angle;
  float b = bright < 0.02f ? 0 : bright;
  l.r = col.r * b;
  l.g = col.g * b;
  l.b = col.b * b;
  return l;
}

void draw(const Look &l) {
  canvas.fillScreen(TFT_BLACK);
  // Outer ring of 6 rotating segments
  for (int i = 0; i < 6; i++) {
    float a = l.angle + i * 60;
    canvas.fillArc(l.cx, l.cy, IRIS_R - 9, IRIS_R, a, a + 44, shade(l, 1));
  }
  // Iris: dark at the edge, bright towards the pupil
  canvas.fillCircle(l.cx, l.cy, IRIS_R - 14, shade(l, 0.22f));
  canvas.fillCircle(l.cx, l.cy, IRIS_R - 26, shade(l, 0.45f));
  canvas.fillCircle(l.cx, l.cy, IRIS_R - 38, shade(l, 0.75f));
  canvas.drawCircle(l.cx, l.cy, IRIS_R - 14, shade(l, 0.8f));
  // Slit pupil and glint
  canvas.fillEllipse(l.cx, l.cy, l.slitW, IRIS_R - 20, TFT_BLACK);
  uint8_t w = max(l.r, max(l.g, l.b));
  canvas.fillCircle(l.cx + 26, l.cy - 30, 9, lgfx::color565(w, w, w));
  // Lids: large circles, so their edges are curved, with a neon line
  if (l.topY > 0) {
    canvas.fillCircle(MID, l.topY - 400, 400, TFT_BLACK);
    canvas.fillArc(MID, l.topY - 400, 397, 400, 60, 120, shade(l, 1));
  }
  if (l.bottomY < SIZE) {
    canvas.fillCircle(MID, l.bottomY + 180, 180, TFT_BLACK);
    canvas.fillArc(MID, l.bottomY + 180, 177, 180, 220, 320, shade(l, 1));
  }
}

void drawTest(int e) {
  canvas.fillScreen(TFT_BLACK);
  canvas.drawCircle(MID, MID, 118, TFT_WHITE);
  canvas.fillTriangle(MID, 14, MID - 18, 46, MID + 18, 46, TFT_WHITE);  // arrow: up
  canvas.setTextDatum(lgfx::middle_center);
  canvas.setTextColor(TFT_WHITE);
  canvas.setTextSize(9);
  canvas.drawString(e == 0 ? "L" : "R", MID, 105);
  canvas.fillCircle(75, 185, 18, TFT_RED);
  canvas.fillCircle(MID, 200, 18, TFT_GREEN);
  canvas.fillCircle(165, 185, 18, TFT_BLUE);
}

void push(int e, const Box &b) {
  eye[e].setClipRect(b.x0, b.y0, b.x1 - b.x0, b.y1 - b.y0);
  canvas.pushSprite(&eye[e], 0, 0);
}

bool frame(uint32_t now) {  // true if something was drawn
  const Box all = {0, 0, SIZE, SIZE};
  if (test_) {
    if (!forceFull) return false;
    canvas.clearClipRect();
    for (int e = 0; e < 2; e++) {
      drawTest(e);
      push(e, all);
    }
    forceFull = false;
    return true;
  }
  Look l = step(now);
  if (!forceFull && !memcmp(&l, &shownLook, sizeof(l))) return false;
  Box b = all;
  if (!forceFull && l.topY == shownLook.topY && l.bottomY == shownLook.bottomY) {
    // Lids unchanged: only the area around the old and new iris
    b.x0 = max(0, min(l.cx, shownLook.cx) - IRIS_R - 1);
    b.y0 = max(0, min(l.cy, shownLook.cy) - IRIS_R - 1);
    b.x1 = min(SIZE, max(l.cx, shownLook.cx) + IRIS_R + 2);
    b.y1 = min(SIZE, max(l.cy, shownLook.cy) + IRIS_R + 2);
    // The lids' neon lines change colour with the mood
    if (l.r != shownLook.r || l.g != shownLook.g || l.b != shownLook.b) b = all;
  }
  canvas.setClipRect(b.x0, b.y0, b.x1 - b.x0, b.y1 - b.y0);
  draw(l);
  push(0, b);
  push(1, b);
  shownLook = l;
  forceFull = false;
  return true;
}

void task(void *) {
  TickType_t wake = xTaskGetTickCount();
  uint32_t frames = 0, since = millis();
  bool wasTest = false;
  for (;;) {
    if (test_ != wasTest) {
      wasTest = test_;
      forceFull = true;
    }
    if (frame(millis())) frames++;
    if (millis() - since >= 2000) {
      fps_ = frames * 1000.0f / (millis() - since);
      frames = 0;
      since = millis();
    }
    // Keep the rhythm, but always leave at least 1 tick for the other tasks
    if (!xTaskDelayUntil(&wake, pdMS_TO_TICKS(EYE_FRAME_MS))) {
      vTaskDelay(1);
      wake = xTaskGetTickCount();
    }
  }
}
}  // namespace

void Eyes::begin() {
  ledcAttachChannel(PIN_TFT_BL, 5000, 8, PWM_CH_BACKLIGHT);
  ledcWrite(PIN_TFT_BL, 0);
  for (uint8_t e = 0; e < 2; e++) {
    pinMode(PIN_TFT_CS[e], OUTPUT);
    digitalWrite(PIN_TFT_CS[e], HIGH);
  }
  // Both displays share RST, so reset them here and not in the library
  pinMode(PIN_TFT_RST, OUTPUT);
  digitalWrite(PIN_TFT_RST, LOW);
  delay(20);
  digitalWrite(PIN_TFT_RST, HIGH);
  delay(150);

  auto b = bus.config();
  b.spi_host = SPI2_HOST;
  b.spi_mode = 0;
  b.freq_write = EYE_SPI_HZ;
  b.spi_3wire = true;
  b.dma_channel = SPI_DMA_CH_AUTO;
  b.pin_sclk = PIN_TFT_SCK;
  b.pin_mosi = PIN_TFT_MOSI;
  b.pin_miso = -1;
  b.pin_dc = PIN_TFT_DC;
  bus.config(b);

  for (uint8_t e = 0; e < 2; e++) {
    panels[e].setBus(&bus);
    auto p = panels[e].config();
    p.pin_cs = PIN_TFT_CS[e];
    p.pin_rst = -1;
    p.pin_busy = -1;
    p.panel_width = SIZE;
    p.panel_height = SIZE;
    p.readable = false;
    p.invert = EYE_INVERT;
    p.rgb_order = EYE_RGB_ORDER;
    p.bus_shared = true;
    panels[e].config(p);
    eye[e].setPanel(&panels[e]);
    eye[e].init();
    eye[e].setRotation(EYE_ROTATION[e]);
    eye[e].fillScreen(TFT_BLACK);
  }

  canvas.setColorDepth(16);
  canvas.setPsram(false);  // internal RAM is faster …
  if (!canvas.createSprite(SIZE, SIZE)) {
    canvas.setPsram(true);  // … but PSRAM works too
    canvas.createSprite(SIZE, SIZE);
  }
  ledcWrite(PIN_TFT_BL, EYE_BACKLIGHT);
  xTaskCreatePinnedToCore(task, "eyes", 8192, nullptr, 2, nullptr, 0);
}

void Eyes::setMood(Mood m) {
  if (m == Mood::Surprised) snapOpen = true;
  mood_ = m;
}

Mood Eyes::mood() { return mood_; }

void Eyes::look(float side, float up) {
  aimX = constrain(side, -1.0f, 1.0f);  // seen from the front: the cat's left = right
  aimY = constrain(up, -1.0f, 1.0f);
}

void Eyes::blink() { blinkRequest = true; }
void Eyes::setAutoBlink(bool on) { autoBlink_ = on; }
void Eyes::showTest(bool on) { test_ = on; }
float Eyes::fps() { return fps_; }
