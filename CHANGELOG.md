# Changelog

🇩🇪 [Deutsche Version](CHANGELOG_De.md)

KittyBot is a prototype. Every version may change parts, wiring and firmware without staying compatible.

## 0.2 – Prototype 1 (in preparation)

In [`1_prototype/`](1_prototype/README.md). Nothing to build yet.

- **Cyber cat:** white armour, round displays as eyes, glowing spine, segmented tail. [Plan](1_prototype/README.md) and [lessons learned](1_prototype/lessons_learned.md) from v0.1.
- **Electronics:** ESP32-S3 instead of the UNO, DRV8833 instead of the L293D, 2× GC9A01, OLED, 3 buttons, touch sensor, LED stick. One main board and two ribbon cables. [Wiring](1_prototype/wiring.md).
- **Firmware `0.2-dev`:** ported to the ESP32-S3, with new eyes, lights, status display, buttons and petting. Refuses to drive without a sensor and notices when it is stuck. Compiles, not tested on hardware yet.
- **Remote control:** web page on the ESP32 for driving, stopping, temper and eyes, in the home network or the cat's own Wi-Fi. [Guide](1_prototype/firmware/README.md#remote-control-over-wi-fi). Simulated on a computer, not tested on hardware yet.
- **Tools:** the scripts for print plates, pictures, drawings and banners are now in the repo.

## 0.1 – Prototype 0 (2026-12-09)

The first complete prototype, in [`0_prototype/`](0_prototype/).

- **CAD:** parametric SolidCraft design with all printed parts. Every part fits on the Bambu Lab A1 mini (165 × 165 mm) and prints without supports. The modular M3 grid has 10 mm spacing.
- **Print:** Bambu Studio project with 8 plates sorted by colour, about 9.4 h and 306 g PLA. Fit test strip.
- **Hardware:** ELEGOO UNO R3, L293D motor shield, 2× TT gear motor, 18650 Battery Shield V3, 2× NeoPixel ring, HC-SR04, SG90 for the tail.
- **Firmware v0.1:** roaming, obstacle avoidance, eye moods, tail wagging, sleep mode, serial test commands.
  - Serial output in English; set `KITTYBOT_LANG_DE` in `config.h` to `1` for German.
  - Mood commands: `f0`–`f4` set the eye mood (off, normal, happy, surprised, sleepy), `c` cycles through all moods.
  - The tail servo switches off after the `t` sweep instead of holding the centre and rattling.
- **Docs:** illustrated build guide, wiring diagram, exploded views and drawings, in English and German.
