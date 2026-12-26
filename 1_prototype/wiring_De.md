# KittyBot v0.2 – Verdrahtungsplan

🇬🇧 [English version](wiring.md)

> [!WARNING]
> **Noch nicht an echter Hardware getestet.** Bau es zuerst auf dem Tisch auf und mach die Tests aus der [Firmware-Anleitung](firmware/README_De.md#tischtest).

![Verdrahtung](wiring_De.svg)

Die Pins stehen in [`config.h`](firmware/kittybot/config.h). Das Bild wird daraus erzeugt: `python3 tools/art/wiring.py`.

## Stromversorgung

| Von | Nach | Hinweis |
|---|---|---|
| Akku-Shield **5V**-Stift | **Hauptschalter** (≥ 3 A) → 5-V-Schiene | nicht USB-A. Stecker: JST-XH 4-polig, 2 Pins für 5 V und 2 für GND |
| Akku-Shield **GND**-Stift | GND des Mainboards | |
| 5-V-Schiene | 1000 µF gegen GND | puffert das Anfahren der Motoren. Auf die Polung achten |
| 5-V-Schiene | DRV8833 **VM**, SG90, 74AHCT125, Kopf- und Rückenkabel | |
| 5-V-Schiene | **Schottky-Diode** (≥ 1 A, z. B. 1N5819) → ESP32 **5V**-Pin | verhindert, dass USB Servo und Motoren mitversorgt. Der Ring zeigt zum ESP32 |
| ESP32 **3V3**-Pin | Displays, OLED, TTP223B | zusammen etwa 150 mA |

Die zwei AA-Zellen reichen nicht: Sie liefern nur 2,4–3 V, der Roboter braucht beim Fahren rund 0,9 A bei 5 V.

**Offen:** Für das Akku-Shield finden sich Angaben von 1 A bis 3 A. Ob es bleibt, entscheidet der Tischtest.

## Kopfkabel (Flachband 16-polig, 2 × 8)

| Ader | Signal | GPIO | Führt zu |
|---|---|---|---|
| 1 | 5V | – | HC-SR04 |
| 2 | GND | – | |
| 3 | 3V3 | – | Displays, TTP223B |
| 4 | GND | – | |
| 5 | SCK | 12 | beide Displays |
| 6 | GND | – | |
| 7 | MOSI | 11 | beide Displays (oft mit SDA oder DIN beschriftet) |
| 8 | DC | 9 | beide Displays |
| 9 | CS L | 10 | linkes Auge (aus Sicht der Katze) |
| 10 | CS R | 13 | rechtes Auge |
| 11 | RST | 14 | beide Displays |
| 12 | BL | 21 | Hintergrundlicht. Hat das Modul keinen BL-Pin, offen lassen |
| 13 | TOUCH | 47 | TTP223B I/O |
| 14 | TRIG | 2 | HC-SR04 TRIG |
| 15 | GND | – | |
| 16 | ECHO | 42 | HC-SR04 ECHO, **über den Spannungsteiler** |

**ECHO braucht einen Spannungsteiler.** Der HC-SR04 sendet 5 V, der ESP32 verträgt 3,3 V. Auf der Kopfplatine: ECHO → 1 kΩ → Ader 16, und Ader 16 → 2 kΩ → GND.

## Rückenkabel (Flachband 10-polig, 2 × 5)

| Ader | Signal | GPIO | Führt zu |
|---|---|---|---|
| 1 | 5V | – | LED-Stick |
| 2 | GND | – | |
| 3 | 3V3 | – | OLED |
| 4 | GND | – | |
| 5 | SDA | 17 | OLED |
| 6 | SCL | 18 | OLED |
| 7 | LED | 8 | LED-Stick DIN |
| 8 | START | 39 | Taster gegen GND |
| 9 | MODE | 40 | Taster gegen GND |
| 10 | STOP | 41 | Taster gegen GND |

Das LED-Signal läuft auf dem Mainboard erst durch den 74AHCT125: GPIO 8 → 1A, 1Y → 330 Ω → Ader 7. VCC an 5 V, 1OE an GND, die Eingänge der unbenutzten Gatter ebenfalls an GND.

## Auf dem Mainboard

| Bauteil | Pin | GPIO | Hinweis |
|---|---|---|---|
| DRV8833 | IN1 / IN2 | 4 / 5 | linker Motor an OUT1/OUT2 |
| DRV8833 | IN3 / IN4 | 6 / 7 | rechter Motor an OUT3/OUT4 |
| DRV8833 | nSLEEP (EEP, SLP) | 15 | siehe unten |
| SG90 | Signal | 16 | Rot an 5 V, Braun an GND |
| Akkuspannung (optional) | – | 1 | 18650 + → 100 kΩ → GPIO 1 → 100 kΩ → GND, dann `BATTERY_ENABLED` setzen |

**nSLEEP vor dem Anschließen prüfen:** Manche DRV8833-Module ziehen diesen Pin über eine Lötbrücke auf die Motorspannung. Versorg das Modul allein und miss nach. Liegen dort mehr als 3,3 V an, die Brücke auftrennen.

**Reserve:** GPIO 38 oder 48 (an einem hängt die Onboard-LED). **Nie benutzen:** 0, 3, 45, 46 (Boot), 19, 20 (USB), 26–37 (Speicher), 43, 44 (seriell).

## Hinweise

- **Flachbandkabel** passen nur dann in einer Richtung, wenn beide Enden Wannenstecker mit Nase haben und die rote Kante immer Ader 1 ist. Vor dem Einstecken mit dem Multimeter prüfen: Ader 1 ist 5 V, Ader 3 ist 3,3 V.
- **Kopfkabel so kurz wie möglich,** höchstens 15 cm. Zeigen die Augen Streifen, `EYE_SPI_HZ` auf 27 MHz senken.
- **DRV8833:** 1,5 A Dauer und 2 A Spitze pro Motor. Die Bauform „PW“ schafft nur 0,5 A Dauer. Die TT-Motoren ziehen etwa 0,15 A im Leerlauf und 1,1–1,5 A, wenn sie blockieren.
- **USB und Akku gleichzeitig** ist dank der Diode vorgesehen. Heb die Räder beim Aufspielen trotzdem vom Tisch.
