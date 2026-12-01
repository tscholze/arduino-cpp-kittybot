# KittyBot 🐱

🇬🇧 [English version](README.md)

Modularer Katzen-Roboter für die Bambu Lab A1 mini. Alle Teile sind in SolidCraft parametrisch konstruiert und ohne Stützen druckbar. Jedes Teil passt in 165 × 165 mm.

![Baugruppe](preview_assembly.png)

**Hardware:** ELEGOO UNO R3 · L293D Motor-Shield · 2× TT-Getriebemotor (Doppelwelle, 200 U/min) mit Adafruit-TT-Motorrädern Ø 59,8 · AZDelivery 18650 Battery Shield V3 · 2× NeoPixel-Ring 8× WS2812 (Augen) · HC-SR04 (Schnauze) · optional SG90 (Schwanz).

Verdrahtung: [wiring_De.md](wiring_De.md) · Firmware: [firmware/README_De.md](firmware/README_De.md)

## Dateien

| Datei | Inhalt |
|---|---|
| `kittybot.sc` | SolidCraft-Design: komplette Baugruppe mit allen Parametern und Referenzkörpern `Ref_*` für Motoren, Räder, UNO, Akku und Kugel. Kugelrolle und Stahlkugel sind unterdrückt (`KR_*`, `Ref_Kugel`), aktiv ist die gedruckte Gleitkufe (`GK_*`). Die hinteren Ohren des Akkuhalters (`AH_Ohr1/2`, `AH_Ins1/2`) sind ebenfalls unterdrückt. Das Feature `Achse_vor` kann Motorhalter, Motoren und Räder um `axle_x` nach vorne rücken; es steht auf 0 mm, sie sitzen also an ihrer ursprünglichen Position. Die Säulen haben statt Einschmelzmuttern ein Kernloch `tap_d` (2,8 mm, `S*_Kernloch`), die oberen Mutterbohrungen `S*_o` sind unterdrückt. Alle früheren Löcher für Einschmelzmuttern sind jetzt Kernlöcher Ø 2,8 (`ins_d` = `tap_d`); nur die Füße der Motorhalter behalten ihre Durchgangslöcher Ø 4 für Muttern. Der UNO ist um 180° gedreht (USB-B zeigt nach rechts, Fenster `USB_Fenster` rechts). Der Akkuhalter hat 4 Schraubsockel für das Shield (`AH_Sockel*`, Lochabstand `sh_dx` × `sh_dy`, Höhe `sh_h`) |
| `kittybot_assembly.step` | Baugruppe für andere CAD-Programme |
| `stl/` | Druckteile, schon in Druckausrichtung |
| `assembly_De.md` | Bebilderte Aufbauanleitung (Bilder in `images/`) |
| `firmware/` | Arduino-Sketch: streunen, ausweichen, Augen-Stimmungen, Schwanzwedeln, Testbefehle ([Anleitung](firmware/README_De.md)) |
| `kittybot_plates.3mf` | Bambu-Studio-Projekt: alle Druckteile auf 8 Platten, nach Farbe sortiert |
| `fit_test.*` | Passtest-Streifen, **zuerst drucken** |

## 1. Passtest zuerst (ca. 20 min)

`fit_test.stl` (2 Teile) prüft die Maße deiner echten Bauteile:

| Feld | Prüft | Parameter in `kittybot.sc` |
|---|---|---|
| UNO-Lochbild (4 Löcher links) | UNO auflegen, M3 muss durch alle 4 Löcher | `uno_x0`, `uno_y0` |
| TT-Motor: Welle Ø 8 + 2 Löcher + Freistich | Motor anhalten, Löcher fluchten? | `tt_dx` (20), `tt_dy` (17,5), `tt_shaft` |
| Augen-Tasche Ø 32,6 / Loch Ø 29 | Ring liegt in der Tasche, LEDs sichtbar | `ring_od` (32), `eye_d` (29) |
| 2 Löcher Ø 16,6, Abstand 26 | HC-SR04-Kapseln stecken durch | `hc_pitch` (26), `hc_d` (16) |
| 3 Bosse Ø 3,9 / 4,0 / 4,1 | nur für Einschmelzmuttern, der Roboter braucht keine mehr | – |
| 3 Schlitze 3,2 / 3,4 / 3,6 + Zapfen 3 mm | Steckspiel der Ohren | Ohr-Schlitze 3,4 |

Weicht etwas ab, den Parameter in SolidCraft ändern (`set_parameter`). Löcher, Bosse und Klemmen wandern mit. Danach die STLs neu exportieren.

## 2. Druckteile

PLA, 0,2 mm Schicht, **3 Wände** (wichtig für die selbstschneidenden Schrauben), 15–20 % Gyroid, keine Stützen. Alle STLs liegen schon richtig herum.

**Schneller:** `kittybot_plates.3mf` in Bambu Studio öffnen. Alle Teile liegen dort schon in der richtigen Anzahl auf 8 Platten, eine Farbe pro Platte. Jedes Teil bleibt im inneren 165 × 165-mm-Bereich, mit mindestens 5 mm Abstand. Eingestellt sind A1 mini 0.4, 0,20 mm Standard, 3 Wände und 15 % Gyroid.

| Platte | Filament | Teile | ca. Zeit / Gewicht |
|---|---|---|---|
| Grau 1 | 1 Grau | Bodenplatte, Akkuhalter, Motorhalter links, Schwanzhalter, 4 Säulen | 2,4 h / 62 g |
| Grau 2 | 1 Grau | Elektronikdeck, Motorhalter rechts, Hals, 2 Ringklemmen, HC-SR04-Klemme, Servo-Dummy | 2,0 h / 50 g |
| Grau 3 | 1 Grau | Gleitkufe | 0,2 h / 3 g |
| Orange 1 | 2 Orange | Rumpf, 2 Ohren, Schwanz | 2,1 h / 90 g |
| Orange 2 | 2 Orange | Kopf | 1,7 h / 70 g |
| Orange 3 | 2 Orange | Kopf-Rückdeckel | 0,6 h / 22 g |
| Weiß | 3 Weiß | 2 Augenlinsen, 2 Schnurrhaare, Pfoten | 0,4 h / 10 g |
| Rosa | 4 Rosa | Nase | < 0,1 h / 0,4 g |

In Bambu Studio heißen die Platten englisch: Gray 1–3, Orange 1–3, White und Pink. Zeiten und Gewichte stammen aus Bambu Studio 2.9.1 (PLA Basic). Zusammen sind es etwa 9,5 h und 308 g. Druck eine Platte mit „Platte drucken“ und leg vorher die passende Farbe ein. Die Filamentfarben im Projekt sind nur Platzhalter, du kannst sie auf deine Rollen umstellen.

| Datei | Anzahl | Farbe | Liegt beim Druck auf … | M3-Kernlöcher |
|---|---|---|---|---|
| `01_base_plate` | 1 | grau | Unterseite | – |
| `02_motor_mount_left/right` | je 1 | grau | Motorseite (Muttertaschen oben) | – (Durchgangslöcher Ø 4 und Muttertaschen, alle mit Mutter M3) |
| `03_skid` | 1 | grau | Flansch (Kuppel oben) | 2 |
| `03_ball_caster` | optional | grau | Flansch (Kopf über) | 2, Ersatz für die Gleitkufe, braucht eine Stahlkugel. Hat noch die alten Löcher Ø 4 für Einschmelzmuttern |
| `04_battery_holder` | 1 | grau | Boden | 2 + 4 (Shield-Sockel) |
| `05_pillar_x4` | 4 | grau | Stirnseite | – (Kernloch Ø 2,8, M3 schneidet selbst) |
| `06_electronics_deck` | 1 | grau | Unterseite | 4 (UNO) |
| `07_head` | 1 | orange | **Gesicht** (45°-Fase am Bett) | 12 |
| `08_head_back_cover` | 1 | orange | Außenseite | – |
| `09_neck` | 1 | grau | Unterseite | 6 |
| `10_eye_lens_x2` | 2 | **weiß** | Flansch | – |
| `11_ring_clamp_x2` | 2 | grau | Platte | – |
| `12_hcsr04_clamp` | 1 | grau | flach | – |
| `13_ear_left/right` | je 1 | orange | Seite (Zapfen bündig) | – |
| `14_whisker_x2` | 2 | weiß | flach | – |
| `15_nose` | 1 | **rosa** | Nasenspitze | – |
| `16_body_shell` | 1 | orange | **Rücken** (45°-Fase am Bett) | 4 |
| `17_tail_mount` | 1 | grau | Flansch | – |
| `18_servo_dummy` | 1 | beliebig | Unterseite (Laschen 4,7 mm frei auskragend) | – |
| `19_tail` | 1 | orange | Seite | – |
| `20_paws` | 1 | weiß | Unterseite (Kuppeln oben) | 4 |

## 3. Zukaufteile

| Teil | Anzahl |
|---|---|
| M3 × 8 Linsenkopf (ISO 7380) | 36 |
| M3 × 6 Linsenkopf (UNO mit Kunststoffscheibe, Akku-Shield) | 8 |
| M3 × 10 Linsenkopf (Akkuhalter; Schwanzhalter mit Mutter) | 4 |
| M3 × 12 Linsenkopf (Füße der Motorhalter, mit Mutter) | 4 |
| M3 × 25 Linsenkopf (durch Motor und Halter, mit Mutter) | 4 |
| Mutter M3 | 10 |
| optional: Stahlkugel Ø 12,7 mm (½″) für die Kugelrolle | 1 |
| 2× M2-Blechschraube (Servo/Dummy), 1× M2 (Schwanz ↔ Horn) | 3 |
| Widerstand 330 Ω, Elko 470 µF / 10 V | je 1 |
| optional: 2× 100 nF Keramik (Motor-Entstörung, siehe Verdrahtung) | 2 |
| USB-A→B-Kabel, ca. 30 cm | 1 |

## 4. Montage

**Bebilderte Schritt-für-Schritt-Anleitung: [assembly_De.md](assembly_De.md)**

Kurzfassung:

1. **Keine Einschmelzmuttern:** Alle Schrauben schneiden ihr Gewinde selbst in Kernlöcher Ø 2,8. Langsam und gerade eindrehen und aufhören, sobald der Kopf anliegt.
2. **Motoren** außen an die Motorhalter schrauben: M3 × 25 durch Motor und Halter, Muttern innen in die Sechskanttaschen. Die weiße Motorklammer liegt in der Aussparung hinten am Halter. Die innere Welle steckt durch das Ø-8-Loch und bleibt frei, z. B. für Encoderscheiben.
3. **Unterbau:** Motorhalter von unten mit M3 × 12 auf die Bodenplatte, Muttern oben auf die Füße. Vordere Fußschrauben in die 3. Lochreihe von vorne, hintere in die 7. Dann **zuerst** Gleitkufe und Pfoten von oben, **danach** den Akkuhalter von unten, denn er verdeckt die Schrauben der Gleitkufe. Akku einsetzen, Micro-USB und Schalter zeigen nach hinten.
4. **Oberteil:** Säulen von oben unter das Deck schrauben (selbstschneidend, keine Einschmelzmuttern), UNO + Shield aufs Deck (USB-B zeigt nach rechts), Hals von unten. Kopf bestücken, auf den Hals schrauben, Rückdeckel und Ohren einsetzen. Schwanzhalter auf den Rumpf (Muttern innen). Verkabeln, dann Rumpf aufsetzen und von unten durchs Deck schrauben.
5. **Zusammensetzen:** Steckverbinder (Motoren, EXT_PWR, Augen-Strom) verbinden, Oberteil auf den Unterbau setzen, Säulen von unten durch die Bodenplatte schrauben. USB-Kabel stecken, Räder aufdrücken.

## Modulares Raster

Bodenplatte, Deck und Rumpfflanken haben **M3-Durchgangslöcher (Ø 3,4) im 10-mm-Raster**. Referenz ist die Radachse: Die Löcher liegen bei x = 0, ±10, ±20 … und y = ±5, ±15, ±25 …. Eigene Module bekommen Kernlöcher Ø 2,8 (oder Muttertaschen) an Rasterpunkten und werden von der Gegenseite angeschraubt.

Freie Rasterflächen für Erweiterungen:
- **Deck vorne** zwischen Hals und Rumpf
- **Bodenplatte vorne** unter dem Deck, z. B. für Linienfolger-Sensoren
- **Rumpfflanken** z. B. für Seitensensoren oder LED-Streifen
- **Deck hinten links** neben dem UNO

Die Innenwellen der Motoren sind frei für Encoder. Das L293D-Shield hat noch M3/M4 und SER2 frei.

## Maße & Schwerpunkt

Montiert misst der Roboter ca. 187 × 118 × 180 mm (L × B × H, mit Schwanz). Bodenfreiheit: ca. 11 mm unter der Platte, 3 mm neben der Kuppel der Gleitkufe. Weil die Räder (Ø 59,8) kleiner sind als die ursprünglich geplanten Ø 65, die Motorhalter aber gleich geblieben sind, neigt sich der Roboter um etwa 1,5° nach vorne. Beim Fahren stört das nicht.

Der Schwerpunkt liegt geschätzt bei x ≈ −27 mm, also zwischen Radachse (x = +10) und Gleitkufe (x = −90). Die Katze kippt deshalb nicht nach vorne.

Alle wichtigen Maße sind Parameter in `kittybot.sc`: Raster, Plattenhöhen, Motor-, Rad-, Akku- und UNO-Maße, Kopf- und Rumpfgröße, Augenabstand, Sensorhöhe und mehr.

## Lizenz

Die 3D-Modelle, Anleitungen und Bilder stehen unter [CC BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/). Du darfst sie nachbauen und verändern, mit Namensnennung, nicht kommerziell und unter gleichen Bedingungen. Die Firmware in `firmware/` steht unter der [MIT-Lizenz](firmware/LICENSE). Details stehen in [LICENSE_De.md](LICENSE_De.md).
