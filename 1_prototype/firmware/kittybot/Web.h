#pragma once
#include <Arduino.h>

// Remote control in the browser: http://kittybot.local
//
// Joins the home network from secrets.h. If that is out of reach, the cat opens its own
// network "KittyBot". Connecting and answering run in their own tasks; commands go through
// a queue and are carried out here in the loop.
//
// Driving works like a dead man's switch: the page repeats the command while a finger is
// on the button. No command for WEB_DRIVE_MS (connection lost): the motors stop.
namespace Web {
void begin();
void update(uint32_t now);
bool takeStop();                       // stop was pressed on the page (also ends a running test)
void address(char *out, size_t size);  // IP address or state, plain ASCII, at most 15 characters
}  // namespace Web
