# KittyBot 🐱 – Prototype 0 (v0.1): build details

🇩🇪 [Deutsche Version](README_De.md)

A modular cat robot for the Bambu Lab A1 mini. Every part is modelled parametrically in SolidCraft and prints without supports. Each part fits within 165 × 165 mm.

![Assembly](preview_assembly.png)

**Hardware:** ELEGOO UNO R3 · L293D motor shield · 2× TT gear motor (dual shaft, 200 rpm) with Adafruit TT motor wheels Ø 59.8 · AZDelivery 18650 Battery Shield V3 · 2× NeoPixel ring 8× WS2812 (eyes) · HC-SR04 (snout) · optional SG90 (tail).

Wiring: [wiring.md](wiring.md) · Firmware: [firmware/README.md](firmware/README.md)

## Files

| File | Contents |
|---|---|
| `kittybot.sc` | SolidCraft design: the complete assembly with all parameters and reference bodies `Ref_*` for motors, wheels, UNO, battery and ball. The model's feature and body names are German. The ball caster and steel ball are suppressed (`KR_*`, `Ref_Kugel`); the printed skid (`GK_*`) is active. The battery holder's rear ears (`AH_Ohr1/2`, `AH_Ins1/2`) are suppressed as well. The feature `Achse_vor` can move the motor mounts, motors and wheels forward by `axle_x`; it is set to 0 mm, so they sit in their original position. The pillars have heat-set inserts at both ends (`S*_u`, `S*_o`). The UNO is turned by 180° (USB-B faces right, window `USB_Fenster` on the right). The battery holder has no side walls (`AH_Wand_*`, `AH_Noppe*`, `AH_Buchsen_*` are suppressed); the shield sits on 4 risers with heat-set inserts (`AH_Sockel*`, hole spacing `sh_dx` × `sh_dy`, height `sh_h`) |
| `kittybot_assembly.step` | The assembly for other CAD programs |
| `stl/` | Printable parts, already in print orientation |
| `assembly.md` | Illustrated build guide (images in `images/`) |
| `firmware/` | Arduino sketch: roaming, obstacle avoidance, eye moods, tail wagging, test commands ([guide](firmware/README.md)) |
| `kittybot_plates.3mf` | Bambu Studio project: all printed parts on 8 plates, sorted by colour |
| `fit_test.*` | Fit test strip, **print this first** |

## 1. Fit test first (about 20 min)

`fit_test.stl` (2 parts) checks the dimensions of your actual components:

| Section | Checks | Parameter in `kittybot.sc` |
|---|---|---|
| UNO hole pattern (4 holes on the left) | Lay the UNO on it; an M3 must pass through all 4 holes | `uno_x0`, `uno_y0` |
| TT motor: shaft Ø 8 + 2 holes + relief | Hold the motor against it; do the holes line up? | `tt_dx` (20), `tt_dy` (17.5), `tt_shaft` |
| Eye pocket Ø 32.6 / hole Ø 29 | The ring sits in the pocket and the LEDs are visible | `ring_od` (32), `eye_d` (29) |
| 2 holes Ø 16.6, 26 apart | The HC-SR04 transducers fit through | `hc_pitch` (26), `hc_d` (16) |
| 3 bosses Ø 3.9 / 4.0 / 4.1 | Which hole suits your heat-set inserts | `ins_d` (4.0) |
| 3 slots 3.2 / 3.4 / 3.6 + 3 mm tab | Fit of the ears | ear slots 3.4 |

If something is off, change the parameter in SolidCraft (`set_parameter`). Holes, bosses and clamps follow along. Then export the STLs again.

## 2. Printed parts

PLA, 0.2 mm layers, **3 walls** (important for the heat-set inserts), 15–20 % gyroid, no supports. All STLs are already oriented correctly.

**Faster:** Open `kittybot_plates.3mf` in Bambu Studio. All parts are already laid out in the right quantities on 8 plates, one colour per plate. Every part stays within the inner 165 × 165 mm area, at least 5 mm apart. The project is set up for the A1 mini 0.4, 0.20 mm Standard, 3 walls and 15 % gyroid.

| Plate | Filament | Parts | approx. time / weight |
|---|---|---|---|
| Gray 1 | 1 Gray | Base plate, battery holder, left motor mount, tail mount, 4 pillars | 2.3 h / 59 g |
| Gray 2 | 1 Gray | Electronics deck, right motor mount, neck, 2 ring clamps, HC-SR04 clamp, servo dummy | 2.0 h / 50 g |
| Gray 3 | 1 Gray | Skid | 0.2 h / 3 g |
| Orange 1 | 2 Orange | Body shell, 2 ears, tail | 2.2 h / 92 g |
| Orange 2 | 2 Orange | Head | 1.7 h / 70 g |
| Orange 3 | 2 Orange | Head back cover | 0.6 h / 22 g |
| White | 3 White | 2 eye lenses, 2 whiskers, paws | 0.4 h / 10 g |
| Pink | 4 Pink | Nose | < 0.1 h / 0.4 g |

Times and weights come from Bambu Studio 2.9.1 (PLA Basic). In total it is about 9.4 h and 306 g. Print a plate with "Print plate" after loading the matching colour. The filament colours in the project are only placeholders; you can switch them to your own spools.

| File | Qty | Colour | Lies on the bed on … | Inserts |
|---|---|---|---|---|
| `01_base_plate` | 1 | gray | bottom side | – |
| `02_motor_mount_left/right` | 1 each | gray | motor side (nut pockets up) | 2 + 2 M3 nuts |
| `03_skid` | 1 | gray | flange (dome up) | 2 |
| `03_ball_caster` | optional | gray | flange (upside down) | 2, replaces the skid, needs a steel ball. |
| `04_battery_holder` | 1 | gray | floor | 2 + 4 (shield risers) |
| `05_pillar_x4` | 4 | gray | end face | 2 each (top and bottom) |
| `06_electronics_deck` | 1 | gray | bottom side | 4 (UNO) |
| `07_head` | 1 | orange | **face** (45° chamfer at the bed) | 12 |
| `08_head_back_cover` | 1 | orange | outside | – |
| `09_neck` | 1 | gray | bottom side | 6 |
| `10_eye_lens_x2` | 2 | **white** | flange | – |
| `11_ring_clamp_x2` | 2 | gray | plate | – |
| `12_hcsr04_clamp` | 1 | gray | flat | – |
| `13_ear_left/right` | 1 each | orange | side (tab flush) | – |
| `14_whisker_x2` | 2 | white | flat | – |
| `15_nose` | 1 | **pink** | tip of the nose | – |
| `16_body_shell` | 1 | orange | **back** (45° chamfer at the bed) | 4 |
| `17_tail_mount` | 1 | gray | flange | – |
| `18_servo_dummy` | 1 | any | bottom side (tabs overhang 4.7 mm freely) | – |
| `19_tail` | 1 | orange | side | – |
| `20_paws` | 1 | white | underside (domes up) | 4 |

## 3. Parts to buy

| Part | Qty |
|---|---|
| M3 heat-set inserts (for a Ø 4.0 hole, about 5.7 mm long) | 50 |
| M3 × 8 button head (ISO 7380) | 42 |
| M3 × 6 button head (UNO with plastic washer, battery shield) | 8 |
| M3 × 25 button head (through motor and mount) + M3 nut | 4 each |
| M3 × 10 + M3 nut (tail mount) | 2 each |
| optional: steel ball Ø 12.7 mm (½″) for the ball caster | 1 |
| 2× M2 self-tapping screw (servo/dummy), 1× M2 × 10 (tail ↔ horn ↔ servo shaft) | 3 |
| 330 Ω resistor, 470 µF / 10 V electrolytic capacitor | 1 each |
| optional: 2× 100 nF ceramic (motor noise suppression, see wiring) | 2 |
| USB-A → B cable, about 30 cm | 1 |

## 4. Assembly

**Illustrated step-by-step guide: [assembly.md](assembly.md)**

In short:

1. Press **heat-set inserts** into all Ø 4 holes (table above).
2. Screw the **motors** to the outside of the motor mounts: M3 × 25 through motor and mount, nuts on the inside in the hex pockets. The white motor clip sits in the cutout at the rear of the mount. The inner shaft passes through the Ø 8 hole and stays free, e.g. for encoder discs.
3. **Lower chassis:** Motor mounts onto the base plate from below. Front foot screws go into the 3rd row of holes from the front, rear ones into the 7th. Then fit the skid and the paws from above **first**, and **only then** the battery holder from below, because it covers the skid's screws. Insert the battery; micro-USB and switch face backwards.
4. **Upper assembly:** Screw the pillars under the deck from above, UNO + shield onto the deck (USB-B faces right), neck from below. Fit out the head, screw it onto the neck, add back cover and ears. Tail mount onto the body shell (nuts inside). Wire everything, then put the body shell on and screw it through the deck from below.
5. **Join:** Connect the plugs (motors, EXT_PWR), place the upper assembly on the lower chassis, screw the pillars through the base plate from below. Plug in the USB cable, push on the wheels.

## Modular grid

Base plate, deck and body flanks have **M3 through holes (Ø 3.4) on a 10 mm grid**. The reference is the wheel axle: the holes are at x = 0, ±10, ±20 … and y = ±5, ±15, ±25 …. Your own modules get heat-set inserts at grid points and are screwed on from the other side.

Free grid areas for extensions:
- **Front of the deck** between neck and body shell
- **Front of the base plate** under the deck, e.g. for line-following sensors
- **Body flanks**, e.g. for side sensors or LED strips
- **Rear left of the deck** next to the UNO

The motors' inner shafts are free for encoders. The L293D shield still has M3/M4 and SER2 free.

## Dimensions & centre of gravity

Assembled, the robot measures about 188 × 118 × 183 mm (L × W × H, including the tail). Ground clearance: about 11 mm under the plate, 3 mm next to the skid's dome. The wheels (Ø 59.8) are smaller than the originally planned Ø 65 while the motor mounts stayed the same, so the robot leans forward by about 1.5°. This does not affect driving.

The estimated centre of gravity is at x ≈ −27 mm, between the wheel axle (x = +10) and the skid (x = −90). So the cat does not tip forward.

All important dimensions are parameters in `kittybot.sc`: grid, plate heights, motor, wheel, battery and UNO dimensions, head and body size, eye spacing, sensor height and more.

## License

The 3D models, guides and images are licensed under [CC BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/). You may build and modify them with attribution, non-commercially and under the same terms. The firmware in `firmware/` is licensed under the [MIT License](firmware/LICENSE). Details are in [LICENSE.md](../LICENSE.md).
