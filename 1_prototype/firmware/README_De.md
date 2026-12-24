# KittyBot – Firmware v0.2 (in Entwicklung)

🇬🇧 [English version](README.md)

> [!WARNING]
> Kompiliert, **lief aber noch nie auf echter Hardware**. Tempo und Farben sind Startwerte.

Arduino-Sketch für den ESP32-S3-DevKitC-1 N16R8 mit DRV8833, zwei GC9A01-Displays, OLED, LED-Stick, TTP223B, HC-SR04 und SG90. Verdrahtung: [wiring_De.md](../wiring_De.md). Die Kommentare im Code sind auf Englisch.

## Installieren und aufspielen

Einmalig (das Board-Paket ist etwa 1,2 GB groß):

```bash
arduino-cli core update-index --additional-urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
```

```bash
arduino-cli core install esp32:esp32@3.3.13 --additional-urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
```

```bash
arduino-cli lib install LovyanGFX "Adafruit NeoPixel"
```

Danach immer in einem Schritt kompilieren und hochladen. `upload` allein schickt nur den letzten Build. Nimm die USB-C-Buchse mit der Aufschrift **UART** oder **COM**:

```bash
arduino-cli compile --upload -p /dev/cu.usbserial-XXXX kittybot
```

Die Board-Einstellungen stehen in `kittybot/sketch.yaml`. In der Arduino-IDE wählst du **ESP32S3 Dev Module**, Flash Size **16MB**, PSRAM **OPI**, Partition Scheme **16M Flash (3MB APP/9.9MB FATFS)**.

Für deutsche Ausgaben (seriell und OLED) setz `KITTYBOT_LANG_DE` in `config.h` auf `1`.

Speicherbedarf: 437 KB Flash (13 %) und 27 KB RAM (8 %), mit WLAN 1090 KB (34 %) und 52 KB (15 %). Dazu kommen zur Laufzeit etwa 115 KB für die Augen und der Speicher fürs WLAN.

## Fernsteuerung im WLAN

Die Katze lässt sich im Browser steuern, ohne App. Einmalig einrichten:

```bash
cp kittybot/secrets.example.h kittybot/secrets.h
```

Trag in `secrets.h` dein WLAN (2,4 GHz) und ein eigenes Passwort für die Webseite ein und spiel den Sketch neu auf. Git ignoriert die Datei. Ohne sie bleibt das WLAN aus.

Öffne danach **http://kittybot.local**. Klappt das nicht, nimm die IP-Adresse von der System-Seite des OLED oder aus dem seriellen Monitor.

- **Fahren:** Pfeil gedrückt halten, am Computer auch `W` `A` `S` `D` oder die Pfeiltasten. Leertaste = Stopp.
- **Unterwegs:** Findet die Katze dein WLAN 20 s lang nicht, macht sie ihr eigenes Netz „KittyBot“ auf. Dessen Passwort ist das der Webseite, die Adresse http://192.168.4.1. Zurück ins Heimnetz geht es nach einem Neustart.
- **Verbindung weg:** Kommt 0,5 s lang kein Fahrbefehl, stoppen die Motoren. Streunt die Katze von selbst, streunt sie weiter.
- **Vorrang:** Der Stopp-Knopf, Streicheln und die Hinderniserkennung gehen vor. Nach Stopp wecken nur „Sitzen“, „Streunen“, „Schlafen“ oder der Start-Knopf die Katze.

> [!CAUTION]
> Gib die Seite **nicht per Portfreigabe** ins Internet frei: Sie ist unverschlüsselt (http). Von außerhalb erreichst du sie sicher über ein VPN in dein Heimnetz, zum Beispiel vom Router. Lass die Katze nur fahren, wenn du sie siehst.

## Bedienung

| Bedienung | Wirkung |
|---|---|
| **Start** | streunen. Noch einmal: sitzen |
| **Modus**, kurz | Laune: ruhig (75 %), normal (100 %), wild (130 %) |
| **Modus**, lang | nächste OLED-Seite: Katze, Sensoren, System |
| **Stopp** | Motoren sofort aus. Erst Start oder ein Befehl weckt die Katze wieder |
| Kopf streicheln | die Katze bleibt stehen und schnurrt, danach macht sie weiter |
| Hand etwa 1 s lang näher als 10 cm vor die Schnauze | Tänzchen, dann streunt sie |

Beim Einschalten den Kopf nicht berühren: Der Touch-Sensor kalibriert sich dann.

## Was die Katze macht

| Zustand | Augen | Rückgrat | Schwanz | Was passiert |
|---|---|---|---|---|
| **Aufwachen** | blau, öffnen sich | schwach blau | still | nach dem Einschalten, etwa 2 s |
| **Sitzen** | türkis, schaut sich um | atmet | still, wedelt, wenn etwas näher als 40 cm kommt | wartet |
| **Freuen** | rosa ^ ^ | rosa Wellen | wedelt schnell | kleines Tänzchen, dann streunt sie |
| **Streunen** | türkis | Lauflicht | schwingt | wird ab 60 cm vor einem Hindernis langsamer |
| **Ausweichen** | orange, weit offen | blitzt | wedelt schnell | unter 22 cm oder wenn sie **festhängt**: stoppen, zurück, wegdrehen |
| **Umschauen** | links, rechts, blinzelt | atmet | schwingt | alle 15–40 s eine kurze Pause |
| **Schnurren** | rosa ^ ^ | rosa Wellen | wedelt | beim Streicheln und 2,5 s danach |
| **Schlafen** | blau, halb zu | schwach blau | still | nach 3 min Streunen |
| **Gestoppt** | türkis | aus | still | nach dem Stopp-Knopf |
| **Kein Sonar** | orange | blinkt rot | still | der HC-SR04 antwortet nicht: Die Katze weigert sich zu fahren |

## Serielle Befehle

115200 Baud, je ein Zeichen. **Der Stopp-Knopf beendet jeden Test.**

| Taste | Wirkung |
|---|---|
| `1` / `0` / `n` | streunen / sitzen / schlafen |
| `w` `a` `s` `d` | von Hand fahren, je 0,6 s. `q` = stopp |
| `+` / `-` | Tempo 50–150 % |
| `i` | Status |
| `f0` … `f4` | Augen-Stimmung: aus, normal, fröhlich, erschrocken, müde |
| `c` | alle Stimmungen, je 2 s |
| `m` | **Motoren** einzeln |
| `e` | **Augen**: Testbild, Blickrichtungen, Stimmungen |
| `u` | **Ultraschall** 5 s lang |
| `t` / `z` | **Schwanz**: einmal schwenken / Mitte halten zum Aufstecken des Horns |
| `l` | **Lichter**: jede LED und alle Effekte |
| `b` | **Knöpfe und Streicheln** 10 s lang |
| `o` | nächste **OLED**-Seite |
| `p` | **Stromtest**: alles gleichzeitig, 10 min |
| `h` | Hilfe |

## Tischtest

Mach ihn, bevor die CAD-Arbeit beginnt. Für Signale reicht ein Breadboard, Motoren und Akku kommen aber **direkt an den DRV8833**. Die Räder müssen frei drehen.

1. **Ohne Bauteile:** 5-V-Schiene und 3V3-Pin des ESP32 messen. nSLEEP prüfen wie in [wiring_De.md](../wiring_De.md#auf-dem-mainboard) beschrieben.
2. **Nur der ESP32:** Sketch aufspielen. Im seriellen Monitor erscheint die Hilfe. „Kein Sonar“ ist hier noch richtig.
3. **Ein Bauteil nach dem anderen**, beim Stecken immer ausgeschaltet: OLED (`i` zeigt „OLED ok“), Augen (`e`), HC-SR04 (`u`), Knöpfe und Touch-Sensor (`b`), LEDs (`l`), Servo (`t`), Motoren (`m`).
4. **HC-SR04 abziehen**, während die Katze streunt: Sie muss stehen bleiben und rot blinken.
5. **Stromtest (`p`), mit WLAN an und offener Webseite:** Dabei die 5-V-Schiene messen. Sie muss **über 4,7 V** bleiben, der 3V3-Pin bei etwa 3,3 V. Der ESP32 darf nicht neu starten, und DRV8833 und Akku-Shield dürfen nicht zu heiß zum Anfassen werden. Nach einem Spannungseinbruch meldet der nächste Start „Brown-out“.
6. **Fernsteuerung:** Räder in der Luft, Pfeil halten und dabei das WLAN am Handy ausschalten. Die Räder müssen in etwa 0,5 s stehen. Prüf auch, ob die Augen flüssig bleiben (`i` zeigt die Bilder pro Sekunde).
7. **Hauptschalter aus:** Alles wird dunkel. Miss, wie viel Strom das Akku-Shield noch aus der Zelle zieht.

Notier dir die Ergebnisse, vor allem von 5 und 7. Davon hängt ab, ob das Akku-Shield bleibt.

## Aufbau des Codes

| Datei | Inhalt |
|---|---|
| `kittybot.ino` | `setup()` und `loop()`. Die Schleife ruft nur die Module auf, nichts blockiert |
| `config.h` | alle Einstellungen und Pins |
| `Behavior.*` | Zustandsautomat aus der Tabelle oben |
| `Drive.*` | Motoren am DRV8833, sanfte Beschleunigung, 20-kHz-PWM |
| `Eyes.*` | Cyber-Iris auf beiden Displays, eigener Task auf Kern 0 |
| `Lights.*` | Effekte des Rückgrats |
| `Status.*` | OLED-Seiten, eigener Task auf Kern 0 |
| `Buttons.*`, `Touch.*` | entprellte Eingänge |
| `Sonar.*` | HC-SR04 per Interrupt, erkennt einen fehlenden Sensor |
| `Tail.*` | weiches Schwingen, Servo in Ruhe aus |
| `Web.*`, `WebPage.h` | WLAN, Webserver (eigene Tasks) und die Webseite. Befehle laufen über eine Warteschlange in die Schleife |
| `secrets.example.h` | Vorlage für `secrets.h` mit den WLAN-Daten |
| `Console.*` | serielle Befehle und Tests |

PWM-Kanäle: Motoren 0–3, Servo 4, Hintergrundlicht 6. Die Kanäle 2n und 2n+1 teilen sich einen Timer, also keine verschiedenen Frequenzen in einem Paar mischen.
