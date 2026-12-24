#include "Status.h"
#include "config.h"
#include "Behavior.h"
#include "Drive.h"
#include "Eyes.h"
#include "Sonar.h"
#include "Touch.h"
#include "Web.h"
#define LGFX_USE_V1
#include <LovyanGFX.hpp>

namespace {
class Oled : public lgfx::LGFX_Device {
  lgfx::Panel_SSD1306 panel;
  lgfx::Bus_I2C bus;

 public:
  Oled() {
    auto b = bus.config();
    b.i2c_port = 0;
    b.freq_write = 400000;
    b.freq_read = 400000;
    b.pin_sda = PIN_SDA;
    b.pin_scl = PIN_SCL;
    b.i2c_addr = 0x3C;  // some modules: 0x3D
    bus.config(b);
    panel.setBus(&bus);
    setPanel(&panel);
  }
};

Oled oled;
LGFX_Sprite canvas(&oled);
volatile uint8_t page = 0;
const uint8_t PAGES = 3;
bool found_ = false;
volatile float volts = 0;

void bar(int y, int percent) {
  canvas.drawRect(0, y, 128, 8, 1);
  canvas.fillRect(2, y + 2, 124 * constrain(percent, 0, 100) / 100, 4, 1);
}

void drawCat() {
  canvas.setTextSize(2);
  canvas.setCursor(0, 16);
  canvas.print(Behavior::stateName());  // up to 10 characters fit
  canvas.setTextSize(1);
  canvas.setCursor(0, 40);
  canvas.printf(TXT("Temper: %s", "Laune: %s"), Behavior::temperName());
  if (BATTERY_ENABLED) {
    float v = volts;
    bar(54, (v - BATTERY_EMPTY_V) * 100 / (BATTERY_FULL_V - BATTERY_EMPTY_V));
  }
}

void drawSensors() {
  canvas.setCursor(0, 16);
  if (!Sonar::ok()) canvas.print(TXT("Distance: NO SENSOR", "Abstand: KEIN SENSOR"));
  else if (Sonar::cm() == SONAR_FAR) canvas.print(TXT("Distance: clear", "Abstand: frei"));
  else canvas.printf(TXT("Distance: %u cm", "Abstand: %u cm"), Sonar::cm());
  canvas.setCursor(0, 28);
  canvas.printf(TXT("Petting: %s", "Streicheln: %s"), Touch::petting() ? TXT("yes", "ja") : TXT("no", "nein"));
  canvas.setCursor(0, 40);
  canvas.printf(TXT("Motors: %d / %d", "Motoren: %d / %d"), Drive::left(), Drive::right());
  if (BATTERY_ENABLED) {
    canvas.setCursor(0, 52);
    canvas.printf(TXT("Battery: %.2f V", "Akku: %.2f V"), volts);
  }
}

void drawSystem() {
  uint32_t s = millis() / 1000;
  canvas.setCursor(0, 16);
  canvas.printf(TXT("Uptime: %u:%02u", "Laufzeit: %u:%02u"), (unsigned)(s / 60), (unsigned)(s % 60));
  canvas.setCursor(0, 28);
  canvas.printf(TXT("Eyes: %.0f fps", "Augen: %.0f fps"), Eyes::fps());
  canvas.setCursor(0, 40);
  canvas.printf(TXT("Free RAM: %u KB", "RAM frei: %u KB"), (unsigned)(ESP.getFreeHeap() / 1024));
  char ip[16];
  Web::address(ip, sizeof(ip));
  canvas.setCursor(0, 52);
  canvas.printf(TXT("WiFi: %s", "WLAN: %s"), ip);
}

void task(void *) {
  for (;;) {
    if (BATTERY_ENABLED) {
      float v = analogReadMilliVolts(PIN_BATTERY) * BATTERY_DIVIDER / 1000.0f;
      volts = volts == 0 ? v : volts * 0.9f + v * 0.1f;
    }
    if (found_) {
      canvas.fillScreen(0);
      canvas.setTextColor(1);
      canvas.setTextSize(1);
      canvas.setCursor(0, 0);
      canvas.print("KittyBot " KITTYBOT_VERSION);
      canvas.drawFastHLine(0, 10, 128, 1);
      switch (page) {
        case 0: drawCat(); break;
        case 1: drawSensors(); break;
        default: drawSystem(); break;
      }
      canvas.pushSprite(0, 0);
    }
    vTaskDelay(pdMS_TO_TICKS(200));
  }
}
}  // namespace

void Status::begin() {
  found_ = oled.init();
  if (found_) {
    if (oled.width() < oled.height()) oled.setRotation(1);
    canvas.setColorDepth(1);
    found_ = canvas.createSprite(128, 64) != nullptr;
  }
  xTaskCreatePinnedToCore(task, "status", 6144, nullptr, 1, nullptr, 0);
}

void Status::nextPage() { page = (page + 1) % PAGES; }
bool Status::found() { return found_; }
float Status::batteryV() { return volts; }
