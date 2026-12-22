# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## What this is

KittyBot: a 3D-printed robot cat (Arduino UNO + L293D motor shield, HC-SR04 "snout", 2× NeoPixel-ring eyes, SG90 tail servo). The repo holds CAD, print files, build docs and firmware. Every prototype has its **own folder** and is not expected to stay compatible with the others:

- `0_prototype/`: v0.1, **released and frozen**. Only fix mistakes there; never move the `v0.1` tag.
- `1_prototype/`: v0.2, **in development**. New work goes here. Read `README.md` (goals, open decisions, roadmap) and `lessons_learned.md` first. STLs, plates, pictures and guides are only made once the CAD is finished.

## Firmware: build & upload

Sketch: `1_prototype/firmware/kittybot/` (run commands from `1_prototype/firmware/`; v0.1 is the same in `0_prototype/firmware/`). Libraries: **Adafruit Motor Shield library v1** (`AFMotor.h`, *not* V2), Adafruit NeoPixel, Servo.

```bash
arduino-cli lib install "Adafruit Motor Shield library" "Adafruit NeoPixel" "Servo"
arduino-cli compile --fqbn arduino:avr:uno kittybot
arduino-cli compile --upload --fqbn arduino:avr:uno -p /dev/cu.usbserial-XXXX kittybot   # plain "upload" sends the last build
arduino-cli monitor -p /dev/cu.usbserial-XXXX -c baudrate=115200
```

There are no automated tests. "Testing" is compiling, plus the on-device test commands in the serial console (`u` sonar, `e` eyes, `m` motors, `t`/`z` tail, `i` status). Compiling is the only check available without hardware. Keep an eye on flash/RAM (v0.1: ~19.4 KB flash / 646 B RAM on an ATmega328P); the firmware README states these numbers, so update them when they change noticeably.

## Firmware architecture

- `kittybot.ino` only calls `begin()` / `update(now)` on each module. **The main loop must never block**: every module is time-sliced on `millis()` (Sonar every 60 ms, Drive ramp every 10 ms, Tail/Eyes every 20 ms). Blocking is allowed only inside explicit test commands in `Console.cpp`, which use `idle(ms)` to keep Eyes and Tail animating while waiting.
- Modules are free-function namespaces (`Drive::`, `Eyes::`, `Sonar::`, `Tail::`, `Behavior::`, `Console::`) with state in anonymous namespaces in the `.cpp`. No classes or dynamic allocation.
- `Behavior.cpp` is the state machine (`Wake, Sit, Happy, Roam, Pause, Avoid, Nap, Manual`). `enter(state)` sets up eyes/tail/drive for a state; multi-step states use `phase` + `setPhase(p, now, len)` / `phaseDone(now)` instead of delays. Console commands switch states via `Behavior::sit()/roam()/nap()/manual()`.
- `Drive::set()` ramps smoothly (jumps straight to `SPEED_MIN` from standstill). `Drive::halt()`/`runRaw()` bypass the ramp for immediate stops and tests.
- **All tunables and pins live in `config.h`.** Add new settings there, with a comment, rather than as magic numbers in modules.
- Hardware/timing constraints that shape the code: motors are on M3/M4 (Timer 0, which `millis()` shares; AFMotor leaves the prescaler alone), the servo uses Timer 1, Timer 2 stays free. NeoPixel `show()` briefly disables interrupts and makes the servo twitch, so the eyes only redraw on change and the tail servo is **detached at rest**. Preserve both behaviours.

## Language conventions

- **Code comments and identifiers are English.**
- **Serial output** goes through `F(TXT("english", "deutsch"))`. `KITTYBOT_LANG_DE` in `config.h` picks one language at compile time. Every new user-facing string needs both variants and should stay in flash via `F()`.
- **Every doc exists twice**: `X.md` (English) and `X_De.md` (German), and likewise images/SVGs with a `_De` suffix. Changes to one must be mirrored in the other: READMEs, CHANGELOG, assembly, wiring, firmware README, LICENSE.
- Version `KITTYBOT_VERSION` in `config.h` covers hardware, docs and firmware together. It also appears in the README banner line and the CHANGELOG.

## Non-code assets

`*.sc` (SolidCraft CAD, the parametric source of truth), `*.step`, `*.stl`, `*.3mf` and `*.png` are binary (see `.gitattributes`); don't try to edit or diff them. The SolidCraft model uses German feature/body names. Pin assignments are documented in `0_prototype/wiring.md`, which must match `config.h` (v0.2 uses the same pins until it gets its own `wiring.md`).

`1_prototype/tools/` holds the scripts that generate the 3MF, build-guide pictures, drawings and banners (see its README). Keep generator scripts there, not in temporary folders.

## Licensing

Firmware is MIT (`firmware/LICENSE` in each prototype, SPDX header in `kittybot.ino`); CAD, docs and images are CC BY-NC-SA 4.0.
