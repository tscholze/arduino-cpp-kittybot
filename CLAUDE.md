# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## What this is

KittyBot: a 3D-printed robot cat (v0.1: Arduino UNO + L293D shield, NeoPixel-ring eyes; v0.2: ESP32-S3 + DRV8833, two round GC9A01 displays as eyes; both: HC-SR04 "snout", SG90 tail servo). The repo holds CAD, print files, build docs and firmware. Every prototype has its **own folder** and is not expected to stay compatible with the others:

- `0_prototype/`: v0.1, **released and frozen**. Only fix mistakes there; never move the `v0.1` tag.
- `1_prototype/`: v0.2, **in development**. New work goes here. Read `README.md` (goals, decisions, measuring list, roadmap) and `lessons_learned.md` first. STLs, plates, pictures and guides are only made once the CAD is finished.

## Firmware: build & upload

v0.2 is in `1_prototype/firmware/kittybot/` (run commands from `1_prototype/firmware/`). The board options (N16R8: 16 MB flash, OPI PSRAM) are in `kittybot/sketch.yaml`, so no `--fqbn` is needed. Core `esp32:esp32` **3.3.13** (not 4.x: much larger, and LovyanGFX support for it is very new), libraries **LovyanGFX** and Adafruit NeoPixel.

```bash
arduino-cli compile kittybot
arduino-cli compile --upload -p /dev/cu.usbserial-XXXX kittybot   # plain "upload" sends the last build
arduino-cli monitor -p /dev/cu.usbserial-XXXX -c baudrate=115200
```

v0.1 is in `0_prototype/firmware/`: `--fqbn arduino:avr:uno`, Adafruit Motor Shield library **v1** (`AFMotor.h`), Adafruit NeoPixel, Servo.

There are no automated tests. "Testing" is compiling (**English and German**: `--build-property "compiler.cpp.extra_flags=-DKITTYBOT_LANG_DE=1"`), plus the on-device test commands in the serial console (`h` lists them). Compiling is the only check available without hardware. The firmware README states flash and RAM use; update the numbers when they change noticeably.

## Firmware architecture (v0.2)

- `kittybot.ino` only calls `begin()` / `update(now)` on each module. **The main loop must never block**: every module is time-sliced on `millis()`. Blocking is allowed only inside explicit test commands in `Console.cpp`, which use `idle(ms)` to keep the other modules running. `idle()` returns false when Stop was pressed: end the test then.
- Modules are free-function namespaces (`Drive::`, `Eyes::`, `Lights::`, `Status::`, `Buttons::`, `Touch::`, `Sonar::`, `Tail::`, `Behavior::`, `Console::`, `Web::`) with state in anonymous namespaces in the `.cpp`. No classes of our own beyond the display setup.
- **Two cores:** the eyes and the OLED draw in their own tasks on core 0, everything else runs in the loop on core 1. The loop only hands them values; never draw from the loop.
- `Web.cpp` is the Wi-Fi remote control (ESP-IDF `esp_http_server`, page in `WebPage.h`). It only compiles in when `kittybot/secrets.h` exists (gitignored, template `secrets.example.h`), so **compile with and without it**. Handlers run in the server's task: they only read values from the modules and put commands in a queue that `Web::update()` handles in the loop. Never print or commit the contents of `secrets.h`.
- `Behavior.cpp` is the state machine. `enter(state)` sets up eyes/lights/tail/drive for a state; multi-step states use `phase` + `setPhase(p, now, len)` / `phaseDone(now)` instead of delays. Buttons, petting and a missing sensor are handled before the current state.
- **Safety behaviour to keep:** Stop cuts the motors at once and only Start or a command wakes the cat; without an answer from the HC-SR04 it does not drive by itself; stuck detection backs up. Remote driving is a dead man's switch (`WEB_DRIVE_MS`), and repeated remote commands never override Stop or petting (`acceptsRemote()`).
- `Drive::set()` ramps smoothly. `Drive::halt()`/`runRaw()` bypass the ramp for immediate stops and tests.
- **All tunables and pins live in `config.h`.** Add new settings there, with a comment, rather than as magic numbers in modules.
- PWM: LEDC channels 2n and 2n+1 share a timer, so different frequencies need different pairs (motors 0–3, servo 4, backlight 6). The tail servo is **detached at rest** so it does not rattle.
- GPIO 0, 3, 45, 46 (boot), 19, 20 (USB), 26–37 (flash/PSRAM) and 43, 44 (serial) are off limits.

For v0.1 (UNO: Timer 0/1 limits, eyes only redraw on change) see the comments in `0_prototype/firmware/kittybot/`.

## Language conventions

- **Code comments and identifiers are English.**
- **Serial output** goes through `F(TXT("english", "deutsch"))`. `KITTYBOT_LANG_DE` in `config.h` picks one language at compile time. Every new user-facing string needs both variants and should stay in flash via `F()`.
- **Every doc exists twice**: `X.md` (English) and `X_De.md` (German), and likewise images/SVGs with a `_De` suffix. Changes to one must be mirrored in the other: READMEs, CHANGELOG, assembly, wiring, firmware README, LICENSE.
- Version `KITTYBOT_VERSION` in `config.h` covers hardware, docs and firmware together. It also appears in the README banner line and the CHANGELOG.

## Non-code assets

`*.sc` (SolidCraft CAD, the parametric source of truth), `*.step`, `*.stl`, `*.3mf` and `*.png` are binary (see `.gitattributes`); don't try to edit or diff them. The SolidCraft model uses German feature/body names. Pin assignments are documented in each prototype's `wiring.md` / `wiring_De.md`, which must match its `config.h`. The v0.2 diagrams are generated from `config.h` with `python3 1_prototype/tools/art/wiring.py`.

`1_prototype/tools/` holds the scripts that generate the 3MF, build-guide pictures, drawings and banners (see its README). Keep generator scripts there, not in temporary folders.

## Licensing

Firmware is MIT (`firmware/LICENSE` in each prototype, SPDX header in `kittybot.ino`); CAD, docs and images are CC BY-NC-SA 4.0.
