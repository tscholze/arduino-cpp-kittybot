# KittyBot 🐱 – Prototyp 1 (v0.2): Plan

🇬🇧 [English version](README.md)

> [!NOTE]
> **In Entwicklung.** Hier ist noch nichts druck- oder baufertig. Eine Katze, die du heute bauen kannst, findest du bei [Prototyp 0 (v0.1)](../0_prototype/README_De.md).

v0.2 wird eine **Cyber-Katze**: weiße Panzerung, ein dunkles Visier mit zwei runden Displays als Augen, ein leuchtendes Rückgrat und ein Gliederschwanz. Sie streunt, weicht aus, blinzelt, wedelt und schläft wie bisher, und jetzt mag sie es auch, gestreichelt zu werden. Sie bleibt modular, lässt sich aber **viel leichter verschrauben**. Was wir aus v0.1 gelernt haben, steht in [lessons_learned_De.md](lessons_learned_De.md).

## Hardware

| Funktion | Bauteil |
|---|---|
| Gehirn | ESP32-S3-DevKitC-1 **N16R8** |
| Motoren | 2 × TT-Motor mit Ø-59,8-Rädern wie in v0.1, an einem **DRV8833** |
| Augen | 2 × GC9A01, 1,28", rund, 240 × 240 |
| Schnauze | HC-SR04 |
| Streicheln | TTP223B unter der Kopfoberseite |
| Status | OLED 0,96" (SSD1306) auf dem Rücken |
| Bedienung | 3 Knöpfe: Start/Pause, Modus, Stopp. Dazu eine Webseite über das WLAN des ESP32 |
| Licht | WS2812-Stick mit 8 LEDs als Rückgrat |
| Schwanz | SG90 mit 6–8 gedruckten Gliedern |
| Strom | AZDelivery 18650 Battery Shield V3 mit einem Hauptschalter |

Details: [wiring_De.md](wiring_De.md).

## Ziele

1. **Leicht zu verschrauben.** Überall M3 × 8 in Einschmelzmuttern, außer bei den Motoren (M3 × 25) und dem Servo (M2). Jede Schraube ist mit einem geraden Schraubendreher erreichbar: freier Kanal Ø 8 mm, 100 mm lang. Höchstens 35 Schrauben (M3, M4, M5).
2. **Aufgeräumt.** Ein Mainboard und zwei verpolsichere Flachbandkabel zu Kopf und Rücken statt loser Adern (E7, M11).
3. **Ein Schalter** schaltet alles aus (E1).
4. **Passt beim ersten Mal.** Nach gemessenen Teilen konstruiert, mit Passtest geprüft (M1, M7, M8).
5. **Fährt nie blind.** Merkt, wenn der Sensor fehlt oder sie festhängt (F1, F4).

6. **Fernsteuerbar.** Per Handy im WLAN, ohne App. Reißt die Verbindung ab, bleibt sie stehen.

**Nicht in v0.2:** Bluetooth, eigene App, Kamera oder Sound.

## Entschieden

| Frage | Entscheidung | Warum |
|---|---|---|
| Mikrocontroller | ESP32-S3, kein C3 | 23 Pins werden gebraucht, ein C3 hat rund 13 nutzbare |
| Motortreiber | DRV8833 | 1,5 A pro Motor reichen, verliert nur 0,1–0,2 V. Ersatz: TB6612FNG |
| Verbindungen | Lochraster mit Buchsenleisten, Flachbandkabel, JST-XH | Breadboards sind zu groß und wackeln sich beim Fahren los |
| Strom | 18650-Shield, nicht 2 × AA | 2 AA liefern nur 2,4–3 V |
| Schwanz | Glieder am SG90, mit einem Stück Filament als Feder | bewegt sich wie eine Welle, ohne weitere Elektronik |
| Fernsteuerung | Webseite auf dem ESP32, nur im Heimnetz oder im eigenen WLAN der Katze | keine App, keine Cloud, keine weiteren Teile |
| Look | Weiß und Dunkelgrau mit Türkis | |
| Auflage hinten | gedruckte Kufe behalten | die Katze fährt auf glattem Boden |

## Module

1. **Rahmen** (dunkel): Bodenplatte mit Pfosten, Motoren, Akku, Kufe, Pfoten und Schwanz
2. **Technikträger:** trägt das Mainboard, 4 Schrauben von oben. Um die Antenne des ESP32 kein Metall
3. **Kopf:** weißer Helm, vorne offen. Das dunkle Visier mit Displays und Sensor wird von vorne aufgeschraubt
4. **Rumpf:** weiße Panzerung, vorne eingehängt, hinten 2 Schrauben
5. **Rückenplatte** (dunkel): OLED, Knöpfe und Licht, 4 Schrauben von oben. Zugleich die Wartungsklappe
6. **Schwanz:** am Rahmen, damit der Rumpf abgeht, ohne ihn anzufassen

## Einkaufsliste

Schau, was du schon hast:

- [ ] Lochrasterplatine 7 × 9 cm, dazu 2 kleine (5 × 7 und 4 × 6 cm), z. B. dieses [7er-Set](https://www.roboter-bausatz.de/p/7x-doppelseitige-lochrasterplatinen)
- [ ] Kabel und Verbinder: siehe Tabelle unten
- [ ] 74AHCT125, Schottky-Diode ≥ 1 A, 1000 µF / 10 V
- [ ] Widerstände: 330 Ω, 1 kΩ, 2 kΩ (optional 2 × 100 kΩ)
- [ ] Wippschalter ≥ 3 A, 3 Taster

### Kabel und Verbinder

Stückpreise ohne Versand, Stand 26.12.2026. In den Mengen ist etwas Reserve.

| Menge | Teil | Wofür | Shop | Preis |
|---|---|---|---|---|
| 1 | [Flachbandkabel-Set, 16-polig](https://www.reichelt.de/de/de/shop/produkt/awg_28-set_1m_kabel_stecker_16-pol_grau-208108) | Kopfkabel: 1 m Kabel, 2 Wannenstecker, 2 Pfostenbuchsen | Reichelt | 7,10 € |
| 1 | [Flachbandkabel-Set, 10-polig](https://www.reichelt.de/de/de/shop/produkt/awg_28-set_1m_kabel_stecker_10-pol_grau-208106) | Rückenkabel: gleicher Inhalt | Reichelt | 6,25 € |
| 3 | [JST-XH-Stiftleiste, 2-polig](https://www.reichelt.de/de/de/shop/produkt/jst_-_stiftleiste_gerade_1x2-polig_-_xh-185073) | Mainboard: Motoren | Reichelt | 0,17 € |
| 2 | [JST-XH-Stiftleiste, 3-polig](https://www.reichelt.de/de/de/shop/produkt/jst_-_stiftleiste_gerade_1x3-polig_-_xh-185074) | Mainboard: Schwanz | Reichelt | 0,21 € |
| 2 | [JST-XH-Stiftleiste, 4-polig](https://www.reichelt.de/de/de/shop/produkt/jst_-_stiftleiste_gerade_1x4-polig_-_xh-185075) | Mainboard: Akku | Reichelt | 0,20 € |
| 3 | [JST-XH-Stecker mit 20 cm Kabel, 2-polig](https://www.berrybase.de/kabel-mit-jst-xh-2.54mm-steckverbinder-awg26-20cm) | Motoren | BerryBase | 0,35 € |
| 2 | [JST-XH-Stecker mit 20 cm Kabel, 3-polig](https://www.berrybase.de/kabel-mit-jst-xh-2.54mm-steckverbinder-awg26-20cm/pinanzahl-3-pin) | Schwanz | BerryBase | 0,40 € |
| 2 | [JST-XH-Stecker mit 20 cm Kabel, 4-polig](https://www.berrybase.de/kabel-mit-jst-xh-2.54mm-steckverbinder-awg26-20cm/pinanzahl-4-pin) | Akku, je 2 Adern für 5 V und GND | BerryBase | 0,45 € |
| 3 | [Buchsenleiste, 40-polig](https://www.roboter-bausatz.de/p/40-pin-2.54-mm-buchsenleiste-einreihig) | zuschneiden: 2 × 22 für den ESP32, passend für den DRV8833 | Roboter-Bausatz | 0,65 € |
| 1 | [Litze 22 AWG rot, 10 m](https://www.roboter-bausatz.de/p/22awg-silikonkabel-10m-rolle-rot) | 5 V: Schalter und Mainboard | Roboter-Bausatz | 3,45 € |
| 1 | [Litze 22 AWG schwarz, 10 m](https://www.roboter-bausatz.de/p/22awg-silikonkabel-10m-rolle-schwarz) | GND | Roboter-Bausatz | 3,45 € |
| 1 | [Litze 0,14 mm², 10 Farben zu je 10 m](https://www.reichelt.de/de/de/shop/produkt/kupferlitze_isoliert_10_m_10x_0_14_mm_mehrfarbig-410615) | Signale auf den Platinen, Displays und Sensoren | Reichelt | 11,50 € |
| 1 | [Optional: 10 Pfostenbuchsen, 16-polig](https://www.roboter-bausatz.de/p/10-stueck-idc-buchse-16-polig-2x8p-2.54mm) | Reserve, falls beim Pressen eine bricht | Roboter-Bausatz | 1,09 € |
| 1 | [Optional: 10 Pfostenbuchsen, 10-polig](https://www.roboter-bausatz.de/p/10-stueck-idc-buchse-10-polig-2x5p-2.54mm) | Reserve | Roboter-Bausatz | 1,47 € |

- **Flachbandkabel:** erst auf Länge schneiden (Kopf höchstens 15 cm), dann die Pfostenbuchsen im Schraubstock gleichmäßig aufpressen. Die rote Kante kommt an Ader 1.
- **Buchsenleisten:** Beim Schneiden geht ein Kontakt verloren, also durch den 23. schneiden.
- **Der Akku ist absichtlich 4-polig:** Zwei Adern teilen sich den Strom, und der Stecker passt nicht in einen Motoranschluss.
- **JST-XH:** Verlass dich nicht auf die Aderfarben. Miss mit dem Multimeter nach, welche Ader an welchem Pin liegt, bevor du den Akku anschließt.

## Zuerst messen

Bitte miss die echten Teile mit dem Messschieber und trag die Werte hier ein.

- [ ] GC9A01: Platine (Länge × Breite × Höhe), Lage des Displays, Löcher: ______
- [ ] OLED: Platine, sichtbare Fläche, Löcher: ______
- [ ] LED-Stick: Länge × Breite × Höhe, Löcher: ______
- [ ] TTP223B: Platine und Sensorfläche: ______
- [ ] ESP32-S3: Länge × Breite, Abstand der Pinreihen, Lage der USB-Buchsen: ______
- [ ] DRV8833: Platine, und heißt der Pin EEP oder SLP: ______
- [ ] Hauptschalter: Ausschnitt und Tiefe. Taster: Größe und Höhe: ______
- [ ] Akku-Shield: Lochabstand (v0.1 nimmt 93 × 23 mm an), Platine (99 × 29 mm), Seite der USB-A-Buchse: ______
- [ ] TT-Motor: Welle bis Befestigungslöcher (angenommen 20 mm), Klammer (angenommen 1,6 mm): ______
- [ ] SG90: Gehäuse, Kabelausgang. Horn: Naben-Ø, Armbreite, Länge, Dicke: ______

## Fahrplan

- [x] Lessons Learned, Plan, Verdrahtung
- [x] Firmware für den ESP32-S3: kompiliert, nicht an Hardware getestet
- [x] Fernsteuerung im WLAN: am Computer simuliert, nicht an Hardware getestet
- [x] **1. Look:** 3D-Entwurf freigegeben
- [ ] **2. Tischtest und Messen:** [Tischtest](firmware/README_De.md#tischtest), Liste oben
- [ ] **3. Passtest:** Streifen mit allen Ausschnitten und zwei Schwanzgliedern drucken
- [ ] **4. CAD:** alle Teile, mit Prüfung auf Kollisionen und Schraubenzugang
- [ ] **5. Probeaufbau:** drucken, zusammenbauen, fahren
- [ ] **6. Fertigstellen:** STLs, Platten, Bilder, Aufbauanleitung (Englisch + Deutsch)
- [ ] **7. Release:** Version `0.2`, Changelog, Tag `v0.2`

## Was hier liegt

| Pfad | Stand |
|---|---|
| [`wiring_De.md`](wiring_De.md) | Verdrahtung für v0.2, noch nicht getestet |
| [`firmware/`](firmware/README_De.md) | Firmware für den ESP32-S3, meldet sich als `0.2-dev` |
| [`lessons_learned_De.md`](lessons_learned_De.md) | Was v0.1 uns gezeigt hat |
| [`tools/`](tools/README_De.md) | Skripte für Verdrahtung, Platten, Bilder, Zeichnungen und Banner |
| `kittybot.sc` | Noch das unveränderte v0.1-Design, nur als Maßreferenz. Wird in Schritt 4 ersetzt |
