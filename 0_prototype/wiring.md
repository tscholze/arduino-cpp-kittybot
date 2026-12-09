# KittyBot v0.1 – Wiring

🇩🇪 [Deutsche Version](wiring_De.md)

![Wiring](wiring.svg)

## Power supply

| From | To | Note |
|---|---|---|
| Battery shield **5V** pin | L293D **EXT_PWR +M** | Motor power |
| Battery shield **GND** pin | L293D **EXT_PWR GND** | |
| Battery shield **USB-A** | UNO **USB-B** | USB-A → B cable, powers the logic. 15 cm is enough if USB-A is on the right, otherwise about 30 cm (around the back) |
| UNO / motor shield **5V** pin | both NeoPixel rings **5V** | Powered through the USB cable. At the set brightness (`EYE_BRIGHTNESS` 70 ≈ 27 %) both rings draw at most ~260 mA. Don't raise it much further |
| L293D **PWR jumper** | **remove** | Separates motor and logic supply |

All GNDs are common. The USB cable and EXT_PWR GND already take care of that. The rings get GND from the UNO / motor shield, next to their 5V.

## Signals

| Component | Pin on component | Arduino / shield | Note |
|---|---|---|---|
| Left TT motor | 2 wires | **M3** | If it turns the wrong way: swap the wires |
| Right TT motor | 2 wires | **M4** | |
| Left eye (NeoPixel ring) | DIN | **A0** through **330 Ω** | 470 µF capacitor across 5V/GND at the ring |
| Left eye → right eye | DOUT → DIN | – | 16 LEDs on one pin: index 0–7 left, 8–15 right |
| HC-SR04 | VCC / TRIG / ECHO / GND | **5V** / **A1** / **A2** / **GND** | The analog pins A0–A5 are broken out on the shield as solder pads / header |
| SG90 tail (optional) | signal / + / – | servo header **SER1 (D9)** | On some clones the labels are swapped (D9/D10). Both are free |

**Used by the L293D shield:** D5, D6 (PWM for M3/M4), D4, D7, D8, D12 (shift register). M1/M2 stay unused, so their PWM pins D3 and D11 are free.
**Free for extensions:** D2, D3, D10 (if only one servo), D11, D13, A3, A4/SDA, A5/SCL (e.g. an I²C display or a line follower).

## Notes

- **L293D voltage drop:** It is about 1.5–2 V. The motors therefore only get ~3–3.5 V and turn slower than the rated 200 rpm. For the cat, that's ideal.
- **Current budget:** Motors ~2 × 250 mA (up to ~1 A at start-up), rings at full brightness ~1 A. The rings hang on the UNO's 5V, which comes through USB with a 500 mA polyfuse. So the firmware limits them to ~27 % (max. ~260 mA). Together with UNO and sensor (~70 mA) that stays below 500 mA. The battery shield delivers up to 3 A in total. Use a brand-name cell rated for ≥ 5 A discharge.
- **Servo:** The shield's servo header is powered from the UNO's 5 V, i.e. from USB with a 500 mA polyfuse. Together with the eyes, an SG90 under load (up to 250 mA) gets close to that limit. So for a real SG90 connect the red servo wire directly to the battery 5V; signal and GND stay on the header.
- **NeoPixel + servo:** The NeoPixel library briefly disables interrupts while sending. This can make the servo twitch slightly. Remedy: only update the rings when something changes.
- **Noise suppression (optional):** A 100 nF ceramic capacitor directly across the motor terminals dampens brush sparking. The motors run on the battery 5V and the logic on the USB cable, so it usually works without. Add them if the UNO resets when starting off, the distance in the status output ("i") jumps wildly, or the eyes flicker. Some TT motors already have them from the factory.
- **Cable routing:** Motor and battery wires run through the slots in the deck. The head wires (5V, GND, DIN, TRIG, ECHO, plus 5V/GND of the rings) pass through the neck channel (10 × 16 mm) and the deck slot (16 × 5 mm). Single Dupont plugs fit through one at a time; multi-pin plugs do not.
