# KittyBot 🐱 – Prototype 1 (v0.2): plan

🇩🇪 [Deutsche Version](README_De.md)

> [!NOTE]
> **In development.** Nothing here is ready to print or build yet. For a cat you can build today, use [prototype 0 (v0.1)](../0_prototype/README.md).

v0.2 is a **cyber cat**: white armour, a dark visor with two round displays as eyes, a glowing spine and a segmented tail. It still roams, dodges, blinks, wags and naps, and now it also likes being petted. It stays modular, but gets **far easier to screw together**. What v0.1 taught us is in [lessons_learned.md](lessons_learned.md).

## Hardware

| Function | Part |
|---|---|
| Brain | ESP32-S3-DevKitC-1 **N16R8** |
| Motors | 2 × TT motor with Ø 59.8 wheels, as in v0.1, on a **DRV8833** |
| Eyes | 2 × GC9A01, 1.28", round, 240 × 240 |
| Snout | HC-SR04 |
| Petting | TTP223B under the top of the head |
| Status | 0.96" OLED (SSD1306) on the back |
| Control | 3 buttons: start/pause, mode, stop. Plus a web page over the ESP32's Wi-Fi |
| Light | WS2812 stick with 8 LEDs as the spine |
| Tail | SG90 with 6–8 printed links |
| Power | AZDelivery 18650 Battery Shield V3 with one main switch |

Details: [wiring.md](wiring.md).

## Goals

1. **Easy to screw together.** M3 × 8 into heat-set inserts everywhere, except for the motors (M3 × 25) and the servo (M2). Every screw can be reached with a straight screwdriver: a free channel of Ø 8 mm, 100 mm long. At most 35 screws (M3, M4, M5).
2. **Tidy.** One main board and two keyed ribbon cables to the head and back instead of loose wires (E7, M11).
3. **One switch** turns off everything (E1).
4. **Fits the first time.** Modelled from measured parts, checked with a fit test (M1, M7, M8).
5. **Never drives blind.** Notices a missing sensor and being stuck (F1, F4).

6. **Remote control.** From a phone over Wi-Fi, without an app. If the connection drops, the cat stops.

**Not in v0.2:** Bluetooth, an app of its own, a camera or sound.

## Decided

| Question | Decision | Why |
|---|---|---|
| Microcontroller | ESP32-S3, not C3 | 23 pins are needed, a C3 has about 13 usable ones |
| Motor driver | DRV8833 | 1.5 A per motor is enough, loses only 0.1–0.2 V. Fallback: TB6612FNG |
| Connections | perfboard with sockets, ribbon cables, JST-XH | breadboards are too big and work loose while driving |
| Power | 18650 shield, not 2 × AA | 2 AA only deliver 2.4–3 V |
| Tail | links on the SG90, with a piece of filament as the spring | moves like a wave without more electronics |
| Remote control | web page on the ESP32, only in the home network or the cat's own Wi-Fi | no app, no cloud, no extra parts |
| Look | white and dark grey with turquoise | |
| Rear support | keep the printed skid | the cat drives on smooth floors |

## Modules

1. **Frame** (dark): base plate with posts, motors, battery, skid, paws and tail
2. **Tray:** carries the main board, 4 screws from above. No metal around the ESP32's antenna
3. **Head:** white helmet, open at the front. The dark visor with displays and sensor is screwed on from the front
4. **Body:** white armour, hooked in at the front, 2 screws at the back
5. **Back plate** (dark): OLED, buttons and light, 4 screws from above. Also the service hatch
6. **Tail:** on the frame, so the body comes off without touching it

## Shopping list

Check what you already have:

- [ ] Perfboard 7 × 9 cm, plus 2 small ones
- [ ] Female headers for the ESP32 (2 × 22) and the DRV8833
- [ ] Box headers, ribbon connectors and cable: 2 × 8 and 2 × 5
- [ ] JST-XH set with ready-made cables (2, 3 pins)
- [ ] 74AHCT125, Schottky diode ≥ 1 A, 1000 µF / 10 V
- [ ] Resistors: 330 Ω, 1 kΩ, 2 kΩ (optional 2 × 100 kΩ)
- [ ] Rocker switch ≥ 3 A, 3 push buttons

## Measure first

Please measure the real parts with calipers and note the values here.

- [ ] GC9A01: board (length × width × height), position of the display, holes: ______
- [ ] OLED: board, visible area, holes: ______
- [ ] LED stick: length × width × height, holes: ______
- [ ] TTP223B: board and sensor area: ______
- [ ] ESP32-S3: length × width, distance between the pin rows, position of the USB sockets: ______
- [ ] DRV8833: board, and is the pin labelled EEP or SLP: ______
- [ ] Main switch: cutout and depth. Buttons: size and height: ______
- [ ] Battery shield: hole spacing (v0.1 assumes 93 × 23 mm), board (99 × 29 mm), side of the USB-A socket: ______
- [ ] TT motor: shaft to mounting holes (assumed 20 mm), clip (assumed 1.6 mm): ______
- [ ] SG90: body, cable exit. Horn: hub Ø, arm width, length, thickness: ______

## Roadmap

- [x] Lessons learned, plan, wiring
- [x] Firmware for the ESP32-S3: compiles, not tested on hardware
- [x] Remote control over Wi-Fi: simulated on a computer, not tested on hardware
- [x] **1. Look:** 3D concept approved
- [ ] **2. Bench test and measuring:** [bench test](firmware/README.md#bench-test), list above
- [ ] **3. Fit test:** print a strip with all cutouts and two tail links
- [ ] **4. CAD:** every part, with collision and screwdriver checks
- [ ] **5. Test build:** print, assemble, drive
- [ ] **6. Finish:** STLs, plates, pictures, build guide (English + German)
- [ ] **7. Release:** version `0.2`, changelog, tag `v0.2`

## What's here

| Path | State |
|---|---|
| [`wiring.md`](wiring.md) | Wiring for v0.2, not tested yet |
| [`firmware/`](firmware/README.md) | Firmware for the ESP32-S3, reports itself as `0.2-dev` |
| [`lessons_learned.md`](lessons_learned.md) | What v0.1 taught us |
| [`tools/`](tools/README.md) | Scripts for wiring, plates, pictures, drawings and banners |
| `kittybot.sc` | Still the unchanged v0.1 design, only as a reference for dimensions. Will be replaced in step 4 |
