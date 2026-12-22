# KittyBot – Firmware v0.2 (in Entwicklung)

🇬🇧 [English version](README.md)

> [!NOTE]
> Startpunkt für v0.2: bisher bis auf die Versionsnummer identisch mit der [Firmware von v0.1](../../0_prototype/firmware/README_De.md). Geplante Änderungen stehen im [Plan für v0.2](../README_De.md).

Arduino-Sketch für den ELEGOO UNO R3 mit L293D-Motorshield. Die Pins sind belegt wie in der [Verdrahtung von v0.1](../../0_prototype/wiring_De.md). Die Kommentare im Code sind auf Englisch.

## Aufspielen

1. Installiere in der Arduino-IDE über den Bibliotheksverwalter:
   - **Adafruit Motor Shield library**. Gemeint ist Version 1 mit `AFMotor.h`, nicht „Adafruit Motor Shield V2“.
   - **Adafruit NeoPixel**
   - **Servo** ist meist schon dabei.
2. Öffne `kittybot/kittybot.ino`. Wähle als Board **Arduino Uno** und den passenden Port.
3. Lade den Sketch hoch. Schließ den UNO dafür direkt per USB an den Rechner an.

Alternativ mit `arduino-cli` (Port anpassen):

```bash
arduino-cli lib install "Adafruit Motor Shield library" "Adafruit NeoPixel" "Servo"
```

```bash
arduino-cli compile --fqbn arduino:avr:uno kittybot
```

Immer in einem Schritt kompilieren und hochladen. `upload` allein schickt nur den letzten Build:

```bash
arduino-cli compile --upload --fqbn arduino:avr:uno -p /dev/cu.usbserial-XXXX kittybot
```

Die Version (`KITTYBOT_VERSION`, derzeit 0.2-dev) steht in `config.h` und wird beim Start ausgegeben.

Die serielle Ausgabe ist standardmäßig Englisch. Für deutsche Ausgaben setz `KITTYBOT_LANG_DE` in `config.h` auf `1` und spiel den Sketch neu auf. Es wird nur eine Sprache einkompiliert, das kostet also keinen Speicher.

Speicherbedarf: 19,4 KB Flash (61 %), 646 Byte RAM (31 %).

## Was die Katze macht

| Zustand | Augen | Schwanz | Was passiert |
|---|---|---|---|
| **Aufwachen** | blau, öffnen sich langsam | still | nach dem Einschalten, etwa 2 s |
| **Sitzen** | grün, blinzeln, schauen sich um | still | wartet. Kommt etwas näher als 40 cm, schaut sie hin und wedelt |
| **Freuen** | rosa ^ ^ | wedelt schnell | Hand etwa 1 s lang unter 10 cm vor die Schnauze halten, dann macht sie ein kleines Tänzchen |
| **Streunen** | grün, Lichtpunkt wandert | schwingt gemütlich | fährt geradeaus und wird ab 60 cm vor einem Hindernis langsamer |
| **Ausweichen** | kurz orange-rot | wedelt schnell | unter 22 cm: stoppen, zurücksetzen, wegdrehen, bis frei ist. In Ecken dreht sie länger |
| **Umschauen** | schaut links, rechts, blinzelt | schwingt | alle 15–40 s eine kurze Pause |
| **Schlafen** | blau, halb zu, „atmen“ | still | nach 3 min Streunen, um Akku zu sparen. Hand vor die Schnauze weckt sie |

Nach dem Einschalten bleibt sie erst sitzen. So fährt sie nicht vom Tisch, wenn das USB-Kabel noch am Rechner hängt. Soll sie gleich losfahren, setz `AUTO_START` in `config.h` auf `true`.

## Befehle über den seriellen Monitor

115200 Baud. Jeder Befehl ist ein Zeichen, Enter danach ist egal.

| Taste | Wirkung |
|---|---|
| `1` / `0` / `n` | streunen / sitzen / schlafen |
| `w` `a` `s` `d` | von Hand fahren, je 0,6 s. `q` = stopp. Vorwärts hält sie trotzdem vor Hindernissen an |
| `+` / `-` | Tempo 50–150 % |
| `i` | Status: Zustand, Abstand, Tempo, Motorwerte |
| `f0` … `f4` | 😺 Augen-Stimmung setzen: `f0` aus, `f1` normal, `f2` fröhlich, `f3` erschrocken, `f4` müde. `f` allein zeigt die Liste. Die Stimmung bleibt, bis die Katze den Zustand wechselt |
| `c` | 😺 alle Stimmungen nacheinander zeigen, je 2 s, danach wieder normal |
| `m` | **Motortest**: jedes Rad einzeln vor und zurück. Die Katze vorher hochheben! |
| `e` | **Augentest**: LED-Reihenfolge, Blickrichtungen, Stimmungen |
| `u` | **Ultraschall**: 5 s lang Rohwerte |
| `t` | **Schwanz**: einmal den ganzen Bereich abfahren |
| `z` | Servo auf Mitte halten, zum Aufstecken des Schwanzes. `0` löst ihn wieder |
| `h` | Hilfe |

## Erste Inbetriebnahme

Geh in dieser Reihenfolge vor und lies jeweils die Ausgabe im seriellen Monitor:

1. **`u`:** Halte die Hand vor die Schnauze. Die Werte sollten sauber mitgehen. Springen sie wild, liegt das oft an einer TRIG/ECHO-Verwechslung oder an Motorstörungen (siehe Entstörung in der Verdrahtung).
2. **`e`:** Prüf, wo LED 0 (rot) sitzt und in welche Richtung die Reihenfolge läuft. Trag beides in `EYE_LED0_ANGLE` und `EYE_CLOCKWISE` ein, sonst schaut die Katze in die falsche Richtung.
3. **`m`:** Die Katze muss dafür hochgehoben sein. Dreht ein Rad falsch, setz `MOTOR_INVERT_LEFT` bzw. `MOTOR_INVERT_RIGHT` auf `true`. Tauschst du lieber die Adern, geht das genauso.
4. **`z`:** Steck den Schwanz so auf, dass er gerade nach hinten zeigt. Danach prüfst du mit `t` den Ausschlag. Stößt er irgendwo an, verkleinere `TAIL_SWING`.
5. **`1`:** Lass sie auf dem Boden fahren. Zieht sie zur Seite, gleich das mit `MOTOR_TRIM_LEFT` und `MOTOR_TRIM_RIGHT` aus.

## Anpassen

Alles Wichtige steht kommentiert in [`kittybot/config.h`](kittybot/config.h):

- Tempo, Beschleunigung und Anlaufschwelle der Motoren
- Abstände für Bremsen, Ausweichen und Hand
- Pausen- und Schlafzeiten
- Augenfarben und Helligkeit
- Mittelstellung und Ausschlag des Schwanzes

Ist nur der Servo-Dummy eingebaut, kannst du `TAIL_ENABLED = false` setzen. Nötig ist das aber nicht.

## Aufbau des Codes

| Datei | Inhalt |
|---|---|
| `kittybot.ino` | `setup()` und `loop()`. Die Schleife ruft nur die Module auf, nichts blockiert |
| `config.h` | alle Einstellungen |
| `Behavior.*` | Zustandsautomat aus der Tabelle oben |
| `Drive.*` | Motoren mit sanfter Beschleunigung, Trimmung und Richtungsumkehr |
| `Eyes.*` | Iris, Lichtpunkt in Blickrichtung, Lider zum Blinzeln, fröhlich und müde |
| `Sonar.*` | HC-SR04 alle 60 ms, mit Median aus 3 Messungen gegen Ausreißer |
| `Tail.*` | weiches Schwingen. In Ruhe wird der Servo abgeschaltet, damit er nicht brummt |
| `Console.*` | serielle Befehle und Tests |

Kein Timer-Konflikt: Die Motoren an M3/M4 nutzen die PWM-Ausgänge von Timer 0, auf dessen Takt auch `millis()` läuft (die Motor-Bibliothek lässt ihn unverändert). Der Servo nutzt Timer 1. Timer 2 bleibt frei, damit funktioniert auch `tone()`. Zurück auf M1/M2 stellst du `MOTOR_LEFT_PORT`/`MOTOR_RIGHT_PORT` in `config.h` um. Die Augen senden nur, wenn sich etwas ändert. Das hält das Zucken des Servos klein, das NeoPixel sonst auslöst.
