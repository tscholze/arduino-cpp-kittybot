# Änderungen

🇬🇧 [English version](CHANGELOG.md)

KittyBot ist ein Prototyp. Jede Version kann Teile, Verdrahtung und Firmware ändern, ohne kompatibel zu bleiben.

## 0.2 – Prototyp 1 (in Vorbereitung)

In [`1_prototype/`](1_prototype/README_De.md). Noch nichts zum Nachbauen.

- **Cyber-Katze:** weiße Panzerung, runde Displays als Augen, leuchtendes Rückgrat, Gliederschwanz. [Plan](1_prototype/README_De.md) und [Lessons Learned](1_prototype/lessons_learned_De.md) aus v0.1.
- **Elektronik:** ESP32-S3 statt UNO, DRV8833 statt L293D, 2× GC9A01, OLED, 3 Knöpfe, Touch-Sensor, LED-Stick. Ein Mainboard und zwei Flachbandkabel. [Verdrahtung](1_prototype/wiring_De.md).
- **Firmware `0.2-dev`:** auf den ESP32-S3 portiert, mit neuen Augen, Lichtern, Statusanzeige, Knöpfen und Streicheln. Fährt nicht ohne Sensor und merkt, wenn sie festhängt. Kompiliert, noch nicht an Hardware getestet.
- **Fernsteuerung:** Webseite auf dem ESP32 zum Fahren, Stoppen und für Laune und Augen, im Heimnetz oder im eigenen WLAN der Katze. [Anleitung](1_prototype/firmware/README_De.md#fernsteuerung-im-wlan). Am Computer simuliert, noch nicht an Hardware getestet.
- **Werkzeuge:** Die Skripte für Druckplatten, Bilder, Zeichnungen und Banner liegen jetzt im Repo.

## 0.1 – Prototyp 0 (09.12.2026)

Der erste vollständige Prototyp, in [`0_prototype/`](0_prototype/).

- **CAD:** parametrisches SolidCraft-Design mit allen Druckteilen. Jedes Teil passt auf die Bambu Lab A1 mini (165 × 165 mm) und druckt ohne Stützen. Das modulare M3-Raster hat 10 mm Abstand.
- **Druck:** Bambu-Studio-Projekt mit 8 Platten nach Farbe sortiert, ca. 9,4 h und 306 g PLA. Passtest-Streifen.
- **Hardware:** ELEGOO UNO R3, L293D-Motorshield, 2× TT-Getriebemotor, 18650 Battery Shield V3, 2× NeoPixel-Ring, HC-SR04, SG90 für den Schwanz.
- **Firmware v0.1:** streunen, ausweichen, Augen-Stimmungen, Schwanzwedeln, Schlafmodus, Testbefehle über die serielle Konsole.
  - Serielle Ausgabe auf Englisch; mit `KITTYBOT_LANG_DE` = `1` in `config.h` auf Deutsch.
  - Stimmungs-Befehle: `f0`–`f4` setzen die Augen-Stimmung (aus, normal, fröhlich, erschrocken, müde), `c` zeigt alle Stimmungen nacheinander.
  - Der Schwanz-Servo schaltet sich nach dem Schwenk mit `t` ab, statt die Mitte zu halten und zu rattern.
- **Doku:** bebilderte Aufbauanleitung, Verdrahtungsplan, Explosionsansichten und Zeichnungen, auf Englisch und Deutsch.
