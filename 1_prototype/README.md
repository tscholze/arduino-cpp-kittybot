# KittyBot 🐱 – Prototype 1 (v0.2): plan

🇩🇪 [Deutsche Version](README_De.md)

> [!NOTE]
> **In preparation.** Nothing here is ready to print or build yet. For a cat you can build today, use [prototype 0 (v0.1)](../0_prototype/README.md).

v0.2 does roughly the same as v0.1: roam, dodge, blink, wag, nap. It should be **easier to build, sturdier in daily use and safer to drive**. Everything we learned from v0.1 is in [lessons_learned.md](lessons_learned.md).

## Goals

1. **Fits the first time.** Modelled from measured parts, checked with an extended fit test (M1, M7, M8).
2. **Easier to assemble.** Fewer screws, no hidden ones, body shell removable on its own (M3, M4, M5).
3. **One switch, few plugs.** One switch for everything, one keyed connector per assembly (E1, E4, E7, M11).
4. **Drives better.** More voltage at the motors, level stance (E2, M8).
5. **Never drives blind.** Notices a missing sensor and being stuck (F1, F4).

**Not in v0.2:** displays instead of LED rings, Bluetooth or an app, a different microcontroller. The look stays as it is.

## Open decisions

| # | Question | Recommendation | Affects |
|---|---|---|---|
| 1 | Motor driver: keep the L293D or switch to a TB6612 shield (Motor Shield V2 type)? | **TB6612.** More power, fewer pins, no timer sharing. Same footprint as the UNO, so the deck can stay. Costs a new shield | `Drive`, wiring |
| 2 | Main switch: which one, and where? | A small switch in the battery 5V line **before** it splits to motors and UNO, reachable from the back. The UNO is then fed through its 5V pin instead of the USB cable, which has no fuse or reverse-polarity protection: keyed connector, and switch off before plugging in the computer | CAD, wiring |
| 3 | Rear support: skid or steel ball? | **Keep the skid** if the cat stays on smooth floors, otherwise the ball | CAD |
| 4 | Connectors: JST-XH or Dupont? | **JST-XH**: keyed and they latch. Needs a crimping tool or ready-made cables | CAD, wiring |

## Measure first

Please measure the real parts with calipers before the CAD work starts. Fill in the value and tick the box.

- [ ] Battery shield: hole spacing long × short side (v0.1 assumes 93 × 23 mm): ______
- [ ] Battery shield: board length × width (assumed 99 × 29 mm): ______
- [ ] Battery shield: which short side has USB-A, seen with micro-USB facing backwards: ______
- [ ] Battery shield: with the switch off, voltage at the 5V pins: ______ V
- [ ] TT motor: shaft centre to the two mounting holes (assumed 20 mm): ______
- [ ] TT motor: how far the white clip sticks out (assumed 1.6 mm): ______
- [ ] SG90: body length × width, and where the cable exits: ______
- [ ] SG90 horn: hub Ø, arm width at the hub, length, thickness: ______
- [ ] Wheel Ø (assumed 59.8 mm) and wheel width (assumed 26 mm): ______
- [ ] Main switch: cutout and depth: ______
- [ ] Head connector: outer size of the plug: ______

And from driving v0.1: what annoyed you, what broke, where did it get stuck? Add it to [lessons_learned.md](lessons_learned.md).

## Roadmap

- [x] Collect the lessons learned
- [x] Set up the folder: CAD and firmware from v0.1 as the starting point, tools recovered
- [ ] **1. Decide and measure:** the two sections above
- [ ] **2. Fit test:** new strip with motor, clip, battery shield, servo, horn, switch and connector. Print and check
- [ ] **3. CAD:** axle height, battery holder, switch, neck channel, body shell mounting. Check collisions and screw access
- [ ] **4. Firmware:** F1, F3 and F4 first (they also run on the v0.1 hardware), then the new motor driver
- [ ] **5. Test build:** print, assemble, drive. Only then continue
- [ ] **6. Finish:** STLs, plates, pictures, drawings, build guide, wiring (all English + German)
- [ ] **7. Release:** set the version to `0.2`, changelog, tag `v0.2`, GitHub release

## What's here

| Path | State |
|---|---|
| [`lessons_learned.md`](lessons_learned.md) | What v0.1 taught us |
| `kittybot.sc` | Unchanged copy of the v0.1 design, the starting point for the CAD work |
| [`firmware/`](firmware/README.md) | Copy of the v0.1 firmware, reports itself as `0.2-dev`. Runs on the v0.1 hardware |
| [`tools/`](tools/README.md) | Scripts for plates, pictures, drawings and banners |

STLs, plates, pictures, wiring and build guide follow in step 6. Until then the [v0.1 wiring](../0_prototype/wiring.md) applies.
