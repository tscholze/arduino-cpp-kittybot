# KittyBot v0.1 – Verdrahtungsplan

🇬🇧 [English version](wiring.md)

![Verdrahtung](wiring_De.svg)

## Stromversorgung

| Von | Nach | Hinweis |
|---|---|---|
| Akku-Shield **5V**-Stift | L293D **EXT_PWR +M** | Motorstrom |
| Akku-Shield **GND**-Stift | L293D **EXT_PWR GND** | |
| Akku-Shield **USB-A** | UNO **USB-B** | USB-A→B-Kabel, versorgt die Logik. 15 cm reichen, wenn USB-A rechts sitzt, sonst ca. 30 cm (hinten herum) |
| UNO / Motorshield **5V**-Pin | beide NeoPixel-Ringe **5V** | über das USB-Kabel versorgt. Bei der eingestellten Helligkeit (`EYE_BRIGHTNESS` 70 ≈ 27 %) ziehen beide Ringe höchstens ~260 mA. Nicht viel weiter hochdrehen |
| L293D **PWR-Jumper** | **entfernen** | trennt Motor- und Logikversorgung |

Alle GND sind gemeinsam. Über das USB-Kabel und EXT_PWR GND ist das bereits gegeben. Die Ringe bekommen GND vom UNO / Motorshield, direkt neben ihrem 5V.

## Signale

| Bauteil | Pin am Bauteil | Arduino / Shield | Hinweis |
|---|---|---|---|
| TT-Motor links | 2 Adern | **M3** | Dreht er falsch: Adern tauschen |
| TT-Motor rechts | 2 Adern | **M4** | |
| Auge links (NeoPixel-Ring) | DIN | **A0** über **330 Ω** | 470 µF Elko zwischen 5V/GND am Ring |
| Auge links → Auge rechts | DOUT → DIN | – | 16 LEDs an einem Pin: Index 0–7 links, 8–15 rechts |
| HC-SR04 | VCC / TRIG / ECHO / GND | **5V** / **A1** / **A2** / **GND** | Analogpins A0–A5 sind auf dem Shield als Lötpads/Stiftleiste herausgeführt |
| SG90 Schwanz (optional) | Signal / + / – | Servo-Stecker **SER1 (D9)** | Bei manchen Klonen ist die Beschriftung vertauscht (D9/D10). Beide sind frei |

**Vom L293D-Shield belegt:** D5, D6 (PWM für M3/M4), D4, D7, D8, D12 (Schieberegister). M1/M2 bleiben frei, deshalb sind auch ihre PWM-Pins D3 und D11 frei.
**Frei für Erweiterungen:** D2, D3, D10 (wenn nur ein Servo), D11, D13, A3, A4/SDA, A5/SCL (z. B. I²C-Display oder Linienfolger).

## Hinweise

- **Spannungsabfall L293D:** Er liegt bei etwa 1,5–2 V. Die Motoren bekommen dadurch nur ~3–3,5 V und drehen langsamer als die angegebenen 200 U/min. Für die Katze ist das ideal.
- **Strombudget:** Motoren ~2 × 250 mA (Anlauf bis ~1 A), Ringe bei voller Helligkeit ~1 A. Die Ringe hängen am 5V des UNO, der über USB mit einer 500-mA-Polyfuse versorgt wird. Deshalb begrenzt die Firmware sie auf ~27 % (max. ~260 mA). Zusammen mit UNO und Sensor (~70 mA) bleibt das unter 500 mA. Das Akku-Shield liefert insgesamt bis 3 A. Verwende eine Markenzelle mit ≥ 5 A Entladestrom.
- **Servo:** Der Servo-Stecker am Shield hängt an den 5 V des UNO, also an USB mit Polyfuse 500 mA. Zusammen mit den Augen kommt ein SG90 unter Last (bis 250 mA) nah an diese Grenze. Für einen echten SG90 deshalb das rote Servokabel direkt an Akku-5V legen, Signal und GND bleiben am Stecker.
- **NeoPixel + Servo:** Die NeoPixel-Bibliothek sperrt beim Senden kurz die Interrupts. Dadurch kann der Servo leicht zucken. Abhilfe: Ringe nur bei Änderungen aktualisieren.
- **Entstörung (optional):** Ein 100-nF-Keramikkondensator direkt an den Motorkontakten dämpft das Bürstenfeuer. Die Motoren hängen am Akku-5V, die Logik am USB-Kabel, deshalb geht es meist ohne. Nachrüsten, wenn der UNO beim Anfahren neu startet, der Abstand im Status („i“) wild springt oder die Augen flackern. Manche TT-Motoren haben ihn schon ab Werk.
- **Kabelwege:** Motor- und Akkukabel laufen durch die Schlitze im Deck. Die Kopfkabel (5V, GND, DIN, TRIG, ECHO, dazu 5V/GND der Ringe) gehen durch den Hals-Kanal (10 × 16 mm) und den Deckschlitz (16 × 5 mm). Einzelne Dupont-Stecker passen einzeln hindurch, Mehrfachstecker nicht.
