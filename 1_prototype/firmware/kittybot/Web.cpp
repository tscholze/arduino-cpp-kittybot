#include "Web.h"
#include "config.h"

#if __has_include("secrets.h")
#include "secrets.h"
#include "Behavior.h"
#include "Drive.h"
#include "Eyes.h"
#include "Sonar.h"
#include "Status.h"
#include "WebPage.h"
#include <ESPmDNS.h>
#include <WiFi.h>
#include <atomic>
#include <esp_http_server.h>
#include <lwip/sockets.h>

static_assert(sizeof(WEB_PASSWORD) >= 9 && sizeof(WEB_PASSWORD) <= 64,
              "secrets.h: WEB_PASSWORD needs 8 to 63 characters");

namespace {
struct Command {
  char c;
  uint32_t at;  // when it arrived
};

QueueHandle_t queue = nullptr;
std::atomic<bool> stopRequested{false};
std::atomic<bool> ownNetwork{false};
char token[33];               // proof of login, new after every restart
uint32_t loginLockedAt = 0;   // last wrong password
bool loginLocked = false;

// Takes the same time wherever the first difference is
bool same(const char *a, const char *b) {
  size_t la = strlen(a), lb = strlen(b);
  uint8_t diff = la != lb;
  for (size_t i = 0; i < la; i++) diff |= a[i] ^ b[lb ? i % lb : 0];
  return diff == 0;
}

// ---------- Requests (task of the HTTP server) ----------

esp_err_t reply(httpd_req_t *req, const char *status, const char *type = "text/plain", const char *body = "") {
  httpd_resp_set_status(req, status);
  httpd_resp_set_type(req, type);
  httpd_resp_set_hdr(req, "Cache-Control", "no-store");
  return httpd_resp_send(req, body, HTTPD_RESP_USE_STRLEN);
}

// The token travels in a header of our own. Other websites cannot send it, so they cannot
// steer the cat through a browser that is logged in.
bool loggedIn(httpd_req_t *req) {
  char got[sizeof(token)] = "";
  return httpd_req_get_hdr_value_str(req, "X-KittyBot", got, sizeof(got)) == ESP_OK && same(got, token);
}

esp_err_t onPage(httpd_req_t *req) {
  httpd_resp_set_hdr(req, "X-Frame-Options", "DENY");
  return reply(req, "200 OK", "text/html; charset=utf-8", WEB_PAGE);
}

esp_err_t onLogin(httpd_req_t *req) {
  if (loginLocked && millis() - loginLockedAt < WEB_LOGIN_LOCK_MS) return reply(req, "429 Too Many Requests");
  char password[65] = "";
  if (req->content_len >= sizeof(password)) return reply(req, "401 Unauthorized");
  size_t got = 0;
  while (got < req->content_len) {
    int n = httpd_req_recv(req, password + got, req->content_len - got);
    if (n <= 0) return ESP_FAIL;
    got += n;
  }
  loginLocked = !same(password, WEB_PASSWORD);
  if (loginLocked) {
    loginLockedAt = millis();
    return reply(req, "401 Unauthorized");
  }
  return reply(req, "200 OK", "text/plain", token);
}

esp_err_t onCommand(httpd_req_t *req) {
  if (!loggedIn(req)) return reply(req, "401 Unauthorized");
  char query[8] = "", c[2] = "";
  if (httpd_req_get_url_query_str(req, query, sizeof(query)) != ESP_OK ||
      httpd_query_key_value(query, "c", c, sizeof(c)) != ESP_OK || !c[0]) {
    return reply(req, "400 Bad Request");
  }
  if (c[0] == 'x') {  // stop overtakes everything in the queue
    stopRequested = true;
    return reply(req, "204 No Content");
  }
  Command command = {c[0], millis()};
  bool ok = xQueueSend(queue, &command, 0) == pdTRUE;
  return reply(req, ok ? "204 No Content" : "503 Service Unavailable");
}

esp_err_t onStatus(httpd_req_t *req) {
  if (!loggedIn(req)) return reply(req, "401 Unauthorized");
  char json[256];
  snprintf(json, sizeof(json),
           "{\"state\":\"%s\",\"stopped\":%s,\"sonar\":%s,\"cm\":%u,\"near\":%s,\"temper\":\"%s\",\"speed\":%d,"
           "\"mood\":%u,\"left\":%d,\"right\":%d,\"volts\":%.2f}",
           Behavior::stateName(), Behavior::stopped() ? "true" : "false", Sonar::ok() ? "true" : "false",
           Sonar::cm(), Sonar::cm() < DIST_AVOID ? "true" : "false", Behavior::temperName(), Behavior::speed(), (unsigned)Eyes::mood(), Drive::left(),
           Drive::right(), BATTERY_ENABLED ? Status::batteryV() : 0.0f);
  return reply(req, "200 OK", "application/json", json);
}

// Send small answers at once instead of collecting them
esp_err_t onOpen(httpd_handle_t, int socket) {
  int on = 1;
  setsockopt(socket, IPPROTO_TCP, TCP_NODELAY, &on, sizeof(on));
  return ESP_OK;
}

bool startServer() {
  httpd_config_t config = HTTPD_DEFAULT_CONFIG();
  config.core_id = 1;          // core 0 has Wi-Fi and the eyes
  config.task_priority = 2;
  config.stack_size = 6144;
  config.lru_purge_enable = true;  // many tabs open: drop the oldest connection
  config.recv_wait_timeout = 1;    // seconds. A client that stalls must not hold up "stop"
  config.send_wait_timeout = 1;
  config.open_fn = onOpen;
  httpd_handle_t server = nullptr;
  if (httpd_start(&server, &config) != ESP_OK) return false;
  const httpd_uri_t routes[] = {{"/", HTTP_GET, onPage, nullptr},
                                {"/api/login", HTTP_POST, onLogin, nullptr},
                                {"/api/cmd", HTTP_POST, onCommand, nullptr},
                                {"/api/status", HTTP_GET, onStatus, nullptr}};
  for (const httpd_uri_t &route : routes) httpd_register_uri_handler(server, &route);
  return true;
}

// ---------- Connecting (own task, ends when done) ----------

void connectTask(void *) {
  WiFi.persistent(false);
  WiFi.setHostname(WIFI_HOSTNAME);
  bool joined = false;
  if (sizeof(WIFI_SSID) > 1) {
    WiFi.mode(WIFI_STA);
    WiFi.setSleep(WIFI_SAVE_POWER);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);  // reconnects by itself later on
    uint32_t start = millis();
    while (!joined && millis() - start < WIFI_CONNECT_MS) {
      vTaskDelay(pdMS_TO_TICKS(200));
      joined = WiFi.status() == WL_CONNECTED;
    }
  }
  if (!joined) {
    WiFi.disconnect();
    WiFi.mode(WIFI_AP);
    ownNetwork = WiFi.softAP(WIFI_OWN_NAME, WEB_PASSWORD);
  }
  if (!joined && !ownNetwork) {
    Serial.println(F(TXT("Wi-Fi: could not start", "WLAN: Start fehlgeschlagen")));
  } else if (!startServer()) {
    Serial.println(F(TXT("Wi-Fi: the web server did not start", "WLAN: Webserver nicht gestartet")));
  } else {
    if (MDNS.begin(WIFI_HOSTNAME)) MDNS.addService("http", "tcp", 80);
    char ip[16];
    Web::address(ip, sizeof(ip));
    if (ownNetwork) Serial.printf(TXT("Wi-Fi: own network \"%s\"\n", "WLAN: eigenes Netz „%s“\n"), WIFI_OWN_NAME);
    Serial.printf(TXT("Remote control: http://%s.local or http://%s\n", "Fernsteuerung: http://%s.local oder http://%s\n"),
                  WIFI_HOSTNAME, ip);
  }
  vTaskDelete(nullptr);
}

// ---------- Commands (loop) ----------

void handle(char c) {
  switch (c) {
    case 'w': case 'a': case 's': case 'd': case 'q':
      // A finger still on the button must not override the stop button or a petting hand
      if (Behavior::acceptsRemote()) Behavior::manual(c, WEB_DRIVE_MS);
      break;
    case '1': Behavior::roam(); break;
    case '0': Behavior::sit(); break;
    case 'n': Behavior::nap(); break;
    case 't': Behavior::nextTemper(); break;
    case '+': Behavior::changeSpeed(10); break;
    case '-': Behavior::changeSpeed(-10); break;
    case 'A': case 'B': case 'C': case 'D': case 'E':  // moods in the order of enum Mood
      Eyes::setMood((Mood)(c - 'A'));
      break;
    default: break;
  }
}
}  // namespace

void Web::begin() {
  snprintf(token, sizeof(token), "%08lx%08lx%08lx%08lx", (unsigned long)esp_random(), (unsigned long)esp_random(),
           (unsigned long)esp_random(), (unsigned long)esp_random());
  queue = xQueueCreate(8, sizeof(Command));
  if (queue) xTaskCreatePinnedToCore(connectTask, "wifi", 6144, nullptr, 1, nullptr, 0);
}

void Web::update(uint32_t now) {
  if (!queue) return;
  if (takeStop()) {
    xQueueReset(queue);
    Behavior::stop();
  }
  Command command;
  while (xQueueReceive(queue, &command, 0) == pdTRUE) {
    if ((int32_t)(now - command.at) <= (int32_t)WEB_DRIVE_MS) handle(command.c);  // too old: ignore
  }
}

bool Web::takeStop() { return stopRequested.exchange(false); }

void Web::address(char *out, size_t size) {
  IPAddress ip = ownNetwork ? WiFi.softAPIP() : WiFi.localIP();
  if (ip == IPAddress()) snprintf(out, size, TXT("connecting", "verbinde"));
  else snprintf(out, size, "%u.%u.%u.%u", ip[0], ip[1], ip[2], ip[3]);
}

#else  // no secrets.h: Wi-Fi stays off

void Web::begin() {
  Serial.println(F(TXT("Wi-Fi is off: there is no secrets.h (see secrets.example.h)", "WLAN ist aus: secrets.h fehlt (siehe secrets.example.h)")));
}
void Web::update(uint32_t) {}
bool Web::takeStop() { return false; }
void Web::address(char *out, size_t size) { snprintf(out, size, TXT("off", "aus")); }

#endif
