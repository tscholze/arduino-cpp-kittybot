<p align="center">
  <img src=".github/kittybot_banner.png" alt="KittyBot – a tiny 3D-printed robot cat, prototype 0 v0.1" width="100%"><br>
  <b>Version 0.1</b> · Prototype 0 · <a href="CHANGELOG.md">Changelog</a>
</p>

# KittyBot 🐱

🇩🇪 [Deutsche Version](README_De.md)

> [!CAUTION]
> **KittyBot is a hobby prototype that is not meant for production and will change heavily in future versions.**

**A small, 3D-printed robot cat that roams your floor, dodges obstacles, blinks with glowing eyes and wags its tail.**

It runs on an Arduino UNO, sees with an ultrasonic snout, and fits on a Bambu Lab A1 mini with no supports.

<p align="center">
  <img src="0_prototype/art/kittybot_exploded_color.png" alt="KittyBot exploded view in colour" width="560">
</p>

## 😺 Meet the cat

| | |
|---|---|
| 🚶 **Roams** | Drives around on its own and slows down when something gets close |
| 🧱 **Dodges** | Stops, backs up and turns away from walls. In corners it turns longer |
| 👀 **Expressive eyes** | Two NeoPixel rings blink, look around and show moods: sleepy blue, curious green, happy pink ^ ^ |
| 🐈 **Tail** | An SG90 servo wags the tail fast when the cat is happy and slowly while it roams |
| ✋ **Pet it** | Hold your hand in front of its snout and it does a little dance |
| 😴 **Naps** | After a few minutes it falls asleep to save battery. A hand in front of the snout wakes it |

## 📐 Exploded views & drawings

Every part is modelled parametrically in SolidCraft. Here is how the cat comes apart.

### Blueprint: exploded view with parts list

![KittyBot blueprint: exploded view with 23 numbered parts and a parts list](0_prototype/art/kittybot_blueprint.png)

### Technical drawing: side, front, top and isometric views

![KittyBot technical drawing in blueprint style with dimensions 188 × 136 × 182.5 mm](0_prototype/art/kittybot_drawing.png)

The SVG originals are in [`0_prototype/art/`](0_prototype/art/).

## ⚡ Quick facts

| | |
|---|---|
| **Size** | about 188 × 118 × 183 mm, tail included |
| **Printer** | Bambu Lab A1 mini: every part fits in 165 × 165 mm, no supports |
| **Print** | 8 plates sorted by colour, about 9.4 h and 306 g PLA |
| **Brain** | ELEGOO UNO R3 + L293D motor shield |
| **Senses** | HC-SR04 ultrasonic sensor as the snout |
| **Eyes** | 2× NeoPixel ring with 8× WS2812 each |
| **Power** | one 18650 cell on an AZDelivery Battery Shield V3 |
| **Drive** | 2× TT gear motor with Ø 59.8 wheels + printed skid |
| **Modular** | M3 grid every 10 mm on base, deck and body for your own add-ons |

![Prototype – work in progress, never meant for production, will change heavily](.github/prototype_banner.svg)

## 🛠️ Build your own prototype

Everything for the current prototype is in **[`0_prototype/`](0_prototype/)**:

1. 📏 **Print the fit test first** (about 20 min). It checks your real parts before the big prints: [fit test](0_prototype/README.md#1-fit-test-first-about-20-min)
2. 🖨️ **Print the parts.** Open `kittybot_plates.3mf` in Bambu Studio, or use the STLs: [printed parts](0_prototype/README.md#2-printed-parts)
3. 🔩 **Buy the small stuff**: screws, heat-set inserts, one resistor, one capacitor: [shopping list](0_prototype/README.md#3-parts-to-buy)
4. 🧩 **Assemble** with the illustrated step-by-step guide: [assembly.md](0_prototype/assembly.md)
5. 🔌 **Wire it up**: [wiring.md](0_prototype/wiring.md)
6. 💾 **Flash the firmware** and play with the serial test commands: [firmware](0_prototype/firmware/README.md)

### What's inside `0_prototype/`

| Path | What it is |
|---|---|
| [`README.md`](0_prototype/README.md) | All build details: files, fit test, print settings, parts, grid, dimensions |
| `kittybot.sc` | SolidCraft design with all parameters |
| `kittybot_assembly.step` | The assembly for other CAD programs |
| `kittybot_plates.3mf` | Bambu Studio project, 8 ready-made plates |
| `stl/` | Printable parts, already in print orientation |
| `fit_test.*` | Fit test strip |
| [`assembly.md`](0_prototype/assembly.md) + `images/` | Illustrated build guide |
| [`wiring.md`](0_prototype/wiring.md) + `wiring.svg` | Wiring diagram |
| [`firmware/`](0_prototype/firmware/) | Arduino sketch |
| `art/` | Exploded views and drawings |

## 🎮 Talk to your cat: the serial monitor

KittyBot listens to one-letter commands over USB. You can use them to steer it, test every part and see what it is thinking.

1. Plug the UNO into your computer with a USB cable.
2. Open the serial monitor at **115200 baud**:
   - **Arduino IDE:** *Tools → Serial Monitor*, then pick 115200 baud at the bottom right.
   - **Terminal:**
     ```bash
     arduino-cli monitor -p /dev/cu.usbserial-XXXX -c baudrate=115200
     ```
     Find your port with `arduino-cli board list`.
3. The cat greets you with `KittyBot v0.1 (prototype) ready.` and a list of commands.
4. Type a letter and press Enter. The line ending does not matter.

| Key | What it does |
|---|---|
| `1` / `0` / `n` | roam / sit / sleep |
| `w` `a` `s` `d` | drive by hand for 0.6 s, `q` = stop. Driving forward still stops in front of obstacles |
| `+` / `-` | speed 50–150 % |
| `i` | status: state, distance, speed, motor values |
| `f0` … `f4` | 😺 set the eye mood: `f0` off, `f1` normal, `f2` happy, `f3` surprised, `f4` sleepy. `f` alone lists them. The mood stays until the cat changes state |
| `c` | 😺 cycle through all moods, 2 s each, then back to normal |
| `m` | 🔧 motor test, each wheel on its own. **Lift the cat up first!** |
| `e` | 🔧 eye test: LED order, gaze directions, moods |
| `u` | 🔧 ultrasonic raw values for 5 s (`999` = no echo) |
| `t` | 🔧 sweep the tail once |
| `z` | 🔧 hold the tail servo at centre for fitting the horn, `0` releases it |
| `h` | show the help again |

> [!TIP]
> On the first start, go through `u` → `e` → `m` → `z`/`t` → `1`. The [firmware guide](0_prototype/firmware/README.md#first-start-up) explains what to check at each step.
>
> **"Resource busy" when uploading?** The serial monitor is still holding the port. Close it first, upload, then open it again.

## 🔮 What's next

This is **prototype 0, version 0.1**. **Version 0.2 is being prepared** in [`1_prototype/`](1_prototype/README.md): a cyber cat with round displays as eyes, an ESP32-S3 brain and a glowing spine. It likes being petted and is meant to be much easier to build. What we learned from v0.1 is in the [lessons learned](1_prototype/lessons_learned.md).

Every version gets its own folder and may look very different. Expect redesigned parts, other electronics, new features and breaking changes everywhere. Nothing here is final, and nothing is guaranteed to stay compatible.

## 📄 License

3D models, guides and images: [CC BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/). Firmware: [MIT](0_prototype/firmware/LICENSE). Details are in [LICENSE.md](LICENSE.md).
