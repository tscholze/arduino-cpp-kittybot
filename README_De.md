<p align="center">
  <img src=".github/kittybot_banner_De.png" alt="KittyBot – eine kleine Roboterkatze aus dem 3D-Drucker, Prototyp 0 v0.1" width="100%"><br>
  <b>Version 0.1</b> · Prototyp 0 · <a href="CHANGELOG_De.md">Änderungen</a>
</p>

# KittyBot 🐱

🇬🇧 [English version](README.md)

> [!CAUTION]
> **KittyBot ist ein Bastel-Prototyp, der nicht für die Produktion gedacht ist und sich in künftigen Versionen stark ändern wird.**

**Eine kleine Roboterkatze aus dem 3D-Drucker: Sie streunt über den Boden, weicht Hindernissen aus, blinzelt mit leuchtenden Augen und wedelt mit dem Schwanz.**

Sie läuft auf einem Arduino UNO und sieht mit einer Ultraschall-Schnauze. Alle Teile passen ohne Stützen auf eine Bambu Lab A1 mini.

<p align="center">
  <img src="0_prototype/art/kittybot_exploded_color.png" alt="KittyBot-Explosionsansicht in Farbe" width="560">
</p>

## 😺 Das ist die Katze

| | |
|---|---|
| 🚶 **Streunt** | Fährt selbstständig herum und wird langsamer, wenn etwas näher kommt |
| 🧱 **Weicht aus** | Hält an, setzt zurück und dreht sich von Wänden weg. In Ecken dreht sie länger |
| 👀 **Ausdrucksstarke Augen** | Zwei NeoPixel-Ringe blinzeln, schauen sich um und zeigen Stimmungen: müdes Blau, neugieriges Grün, fröhliches Rosa ^ ^ |
| 🐈 **Schwanz** | Ein SG90-Servo wedelt schnell, wenn die Katze sich freut, und gemütlich, während sie streunt |
| ✋ **Streicheln** | Halte die Hand vor die Schnauze, dann macht sie ein kleines Tänzchen |
| 😴 **Nickerchen** | Nach ein paar Minuten schläft sie ein, um den Akku zu schonen. Eine Hand vor der Schnauze weckt sie |

## 📐 Explosionsansichten & Zeichnungen

Jedes Teil ist in SolidCraft parametrisch konstruiert. So sieht die Katze in Einzelteilen aus.

### Blaupause: Explosionsdarstellung mit Stückliste

![KittyBot-Blaupause: Explosionsdarstellung mit 23 nummerierten Teilen und Stückliste](0_prototype/art/kittybot_blueprint_De.png)

### Technische Zeichnung: Seiten-, Vorder-, Draufsicht und Isometrie

![Technische Zeichnung des KittyBot im Blaupausen-Stil mit den Maßen 188 × 136 × 182,5 mm](0_prototype/art/kittybot_drawing_De.png)

Die SVG-Originale liegen in [`0_prototype/art/`](0_prototype/art/).

## ⚡ Kurz und knapp

| | |
|---|---|
| **Größe** | ca. 188 × 118 × 183 mm, mit Schwanz |
| **Drucker** | Bambu Lab A1 mini: jedes Teil passt in 165 × 165 mm, keine Stützen |
| **Druck** | 8 Platten nach Farbe sortiert, ca. 9,4 h und 306 g PLA |
| **Gehirn** | ELEGOO UNO R3 + L293D-Motorshield |
| **Sinne** | HC-SR04-Ultraschallsensor als Schnauze |
| **Augen** | 2× NeoPixel-Ring mit je 8× WS2812 |
| **Strom** | eine 18650-Zelle auf dem AZDelivery Battery Shield V3 |
| **Antrieb** | 2× TT-Getriebemotor mit Rädern Ø 59,8 + gedruckte Gleitkufe |
| **Modular** | M3-Raster alle 10 mm auf Bodenplatte, Deck und Rumpf für eigene Erweiterungen |

![Prototyp – in Arbeit, nie für die Produktion gedacht, wird sich stark ändern](.github/prototype_banner_De.svg)

## 🛠️ Bau dir deinen eigenen Prototyp

Alles für den aktuellen Prototyp liegt in **[`0_prototype/`](0_prototype/)**:

1. 📏 **Zuerst den Passtest drucken** (ca. 20 min). Er prüft deine echten Bauteile vor den großen Drucken: [Passtest](0_prototype/README_De.md#1-passtest-zuerst-ca-20-min)
2. 🖨️ **Teile drucken.** Öffne `kittybot_plates.3mf` in Bambu Studio oder nimm die STLs: [Druckteile](0_prototype/README_De.md#2-druckteile)
3. 🔩 **Kleinkram kaufen**: Schrauben, Einschmelzmuttern, ein Widerstand, ein Kondensator: [Einkaufsliste](0_prototype/README_De.md#3-zukaufteile)
4. 🧩 **Zusammenbauen** mit der bebilderten Schritt-für-Schritt-Anleitung: [assembly_De.md](0_prototype/assembly_De.md)
5. 🔌 **Verdrahten**: [wiring_De.md](0_prototype/wiring_De.md)
6. 💾 **Firmware aufspielen** und mit den Testbefehlen im Serial Monitor spielen: [Firmware](0_prototype/firmware/README_De.md)

### Was steckt in `0_prototype/`

| Pfad | Was es ist |
|---|---|
| [`README_De.md`](0_prototype/README_De.md) | Alle Baudetails: Dateien, Passtest, Druckeinstellungen, Teile, Raster, Maße |
| `kittybot.sc` | SolidCraft-Design mit allen Parametern |
| `kittybot_assembly.step` | Die Baugruppe für andere CAD-Programme |
| `kittybot_plates.3mf` | Bambu-Studio-Projekt mit 8 fertigen Platten |
| `stl/` | Druckteile, schon in Druckausrichtung |
| `fit_test.*` | Passtest-Streifen |
| [`assembly_De.md`](0_prototype/assembly_De.md) + `images/` | Bebilderte Aufbauanleitung |
| [`wiring_De.md`](0_prototype/wiring_De.md) + `wiring_De.svg` | Verdrahtungsplan |
| [`firmware/`](0_prototype/firmware/) | Arduino-Sketch |
| `art/` | Explosionsansichten und Zeichnungen |

## 🎮 Mit der Katze reden: der Serial Monitor

KittyBot versteht Befehle aus einem Buchstaben über USB. Damit kannst du sie steuern, jedes Teil testen und sehen, was sie gerade denkt.

1. Steck den UNO per USB-Kabel an den Computer.
2. Öffne den Serial Monitor mit **115200 Baud**:
   - **Arduino IDE:** *Werkzeuge → Serieller Monitor*, dann unten rechts 115200 Baud wählen.
   - **Terminal:**
     ```bash
     arduino-cli monitor -p /dev/cu.usbserial-XXXX -c baudrate=115200
     ```
     Deinen Port findest du mit `arduino-cli board list`.
3. Die Katze begrüßt dich mit `KittyBot v0.1 (prototype) ready.` und einer Befehlsliste. Die Ausgabe ist standardmäßig Englisch; auf Deutsch umstellen geht mit `KITTYBOT_LANG_DE` in `config.h`.
4. Tipp einen Buchstaben und drück Enter. Das Zeilenende ist egal.

| Taste | Was passiert |
|---|---|
| `1` / `0` / `n` | streunen / sitzen / schlafen |
| `w` `a` `s` `d` | von Hand fahren, je 0,6 s, `q` = stopp. Vorwärts hält sie trotzdem vor Hindernissen an |
| `+` / `-` | Tempo 50–150 % |
| `i` | Status: Zustand, Abstand, Tempo, Motorwerte |
| `f0` … `f4` | 😺 Augen-Stimmung setzen: `f0` aus, `f1` normal, `f2` fröhlich, `f3` erschrocken, `f4` müde. `f` allein zeigt die Liste. Die Stimmung bleibt, bis die Katze den Zustand wechselt |
| `c` | 😺 alle Stimmungen nacheinander zeigen, je 2 s, danach wieder normal |
| `m` | 🔧 Motortest, jedes Rad einzeln. **Katze vorher hochheben!** |
| `e` | 🔧 Augentest: LED-Reihenfolge, Blickrichtungen, Stimmungen |
| `u` | 🔧 Ultraschall-Rohwerte 5 s lang (`999` = kein Echo) |
| `t` | 🔧 Schwanz einmal ganz hin und her |
| `z` | 🔧 Schwanz-Servo zum Aufstecken des Horns auf Mitte halten, `0` löst ihn |
| `h` | Hilfe erneut anzeigen |

> [!TIP]
> Beim ersten Start der Reihe nach `u` → `e` → `m` → `z`/`t` → `1` durchgehen. Was du dabei jeweils prüfst, steht in der [Firmware-Anleitung](0_prototype/firmware/README_De.md#erste-inbetriebnahme).
>
> **„Resource busy“ beim Hochladen?** Der Serial Monitor belegt noch den Port. Erst schließen, dann hochladen, danach wieder öffnen.

## 🔮 Wie es weitergeht

Das hier ist **Prototyp 0, Version 0.1**. **Version 0.2 wird gerade vorbereitet**, in [`1_prototype/`](1_prototype/README_De.md): eine Cyber-Katze mit runden Displays als Augen, einem ESP32-S3 als Gehirn und leuchtendem Rückgrat. Sie lässt sich gern streicheln und soll viel einfacher zu bauen sein. Was wir aus v0.1 gelernt haben, steht in den [Lessons Learned](1_prototype/lessons_learned_De.md).

Jede Version bekommt einen eigenen Ordner und kann ganz anders aussehen. Rechne mit neu konstruierten Teilen, anderer Elektronik, neuen Funktionen und Änderungen, die alles Bisherige brechen. Nichts hier ist endgültig, und nichts bleibt garantiert kompatibel.

## 📄 Lizenz

3D-Modelle, Anleitungen und Bilder: [CC BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/). Firmware: [MIT](0_prototype/firmware/LICENSE). Details stehen in [LICENSE_De.md](LICENSE_De.md).
