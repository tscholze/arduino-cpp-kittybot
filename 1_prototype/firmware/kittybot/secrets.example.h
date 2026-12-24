#pragma once
// Wi-Fi access. Copy this file to "secrets.h" in the same folder and fill it in there.
// secrets.h is in .gitignore, so your passwords never end up on GitHub.
// Without a secrets.h, Wi-Fi stays off.

// Your home network (2.4 GHz). Leave the name empty to always open the cat's own network.
#define WIFI_SSID     ""
#define WIFI_PASSWORD ""

// Login for the web page, and the password of the cat's own network. 8 to 63 characters.
// Pick one that you use nowhere else: the page has no encryption (http).
#define WEB_PASSWORD  ""
