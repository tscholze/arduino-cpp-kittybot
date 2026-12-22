# Lessons learned from prototype 0 (v0.1)

🇩🇪 [Deutsche Version](lessons_learned_De.md)

What building and running v0.1 taught us, and what v0.2 does about it. The IDs (`M1`, `E1`, …) are used in the [v0.2 plan](README.md).

## What worked – keep it

- **The look and the split into parts.** One colour per part, no filament changes, no supports, everything within 165 × 165 mm.
- **The fit test strip.** 20 minutes of printing before 9 hours of printing.
- **The M3 grid with 10 mm spacing.** Skid, paws and pillars could be moved or swapped without a new base plate.
- **Heat-set inserts.** Self-tapping M3 screws were tried and dropped again (see M2).
- **The firmware structure.** Small modules, a state machine that never blocks, and all settings in `config.h`.
- **Serial test commands.** `u`, `e`, `m`, `t` and `z` test every part on its own.

## Mechanics

| ID | What happened in v0.1 | v0.2 |
|---|---|---|
| M1 | Parts were modelled from data sheets and estimates. The white motor clip, the battery shield's sockets, the servo cable and the servo horn only showed up on the real parts, and most of them meant a reprint | **Measure the real parts first** and model from that. Add them all to the fit test |
| M2 | Inserts → self-tapping (Ø 2.5 too tight, then Ø 2.8) → back to inserts | Heat-set inserts everywhere, hole Ø 4.0. Decided |
| M3 | The skid's screw heads sat underneath the battery holder, which needed clearance holes | Check every screw: is its head free, and can a key reach it in the final assembly order? |
| M4 | The assembly order is forced: skid before battery holder, pillars before neck, body shell from below with 30 mm of space and an L-key | Fewer hidden screws. The body shell should come off without taking the cat apart |
| M5 | 50 inserts and 56 M3 screws in several lengths | Fewer screws, fewer lengths |
| M6 | Side walls on the battery holder were always in the way | Keep the open holder with risers |
| M7 | The battery shield's riser spacing (93 × 23 mm) is only an estimate | Measure it (see the checklist in the plan) |
| M8 | Mounts are designed for Ø 65 wheels, but Ø 59.8 wheels are fitted, so the cat leans forward by about 1.5° | Design the axle height for Ø 59.8 |
| M9 | The steel ball did not fit, so a printed skid replaced it. It slides well on smooth floors but drags on carpet | Decide: keep the skid or measure a ball and do the caster properly |
| M10 | The tail could not be fixed to the servo: the slot was too narrow and the screw hole was blind | Keep the horn pocket and the through hole from the last v0.1 revision |
| M11 | The neck channel (10 × 16 mm) only lets single Dupont plugs through | Make it large enough for the complete head connector |

## Electronics

| ID | What happened in v0.1 | v0.2 |
|---|---|---|
| E1 | With the battery shield switched off, the motor shield's power LED stayed on. The switch probably only cuts USB-A, not the 5V pins, so the cell slowly drains | **One switch that turns off everything** |
| E2 | The L293D loses about 1.5–2 V. The motors only get ~3–3.5 V | Recommended: a motor shield with TB6612 (Motor Shield V2 type), which loses about 0.3–0.5 V |
| E3 | The L293D shield occupies D4–D8 and D12, and its PWM shares a timer with `millis()` | A V2-type shield only needs I²C (A4/A5) |
| E4 | Rings, sensor and servo share the UNO's 5V behind a 500 mA fuse. Eyes at 27 % plus a moving servo get close to it | Feed the servo directly from the battery 5V. Plan this from the start |
| E5 | The motors cannot be fed through the UNO: USB is limited to 500 mA, and VIN carries almost nothing on USB power | A separate motor supply stays mandatory |
| E6 | The sensor showed `999` all the time at first. It read correctly later; the cause was never pinned down | Keyed connectors, and the firmware reports a missing sensor (F1) |
| E7 | Many single wires, soldered and plugged one by one | One keyed connector per assembly: head, motors, battery |

## Firmware

F1, F3, F4 and F5 come from reading the code; they have not been observed on the robot.

| ID | How v0.1 behaves | v0.2 |
|---|---|---|
| F1 | "No echo" counts as "clear". With an unplugged sensor the cat drives at full speed into the wall | Tell "nothing in range" from "no sensor", and do not drive without one |
| F2 | The tail servo rattled after the test because it was held at centre while the eyes were updating | Keep it: the servo is detached at rest, the eyes only redraw on changes |
| F3 | The commands `t` and part of `e` use `delay()`, so everything else freezes | Use `idle()` as in the other tests |
| F4 | If the cat is stuck without the sensor seeing it (chair leg, carpet edge), it keeps pushing | Time limit for driving straight without any change in distance, then back up |
| F5 | `pulseIn()` blocks the loop for up to 15 ms per measurement | Measure the echo by interrupt if a free pin allows it. Nice to have |

## Workflow

| ID | What happened in v0.1 | v0.2 |
|---|---|---|
| W1 | The motor mounts were moved because the wheels seemed not to fit. The model was right, and everything had to be reverted | If something does not fit: **measure first, then change the model** |
| W2 | The body shell seemed to have its USB window on the wrong side. It just lies upside down in the print file | Check left/right in the assembly, never in the print plate |
| W3 | `arduino-cli upload` does not compile. It uploads the last build, which was once the wrong language | Always `arduino-cli compile --upload` |
| W4 | "Resource busy" while uploading | Close the serial monitor first |
| W5 | The scripts for plates, pictures and drawings only existed in a temporary folder and were lost | They were recovered and now live in [`tools/`](tools/README.md) |
| W6 | The `v0.1` tag was moved several times after the release | From now on a released tag stays put. Fixes get a new version |
| W7 | Pictures, STLs and docs were redone after each small change | First finish the CAD and test-fit, then make plates, pictures and docs once |
