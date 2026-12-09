# KittyBot v0.1 – Aufbauanleitung 🐱

🇬🇧 [English version](assembly.md)

![KittyBot fertig](images/14_finished.png)

Diese Anleitung führt dich in 13 Schritten vom Drucken bis zum fertigen Roboter. Du baust zuerst den **Unterbau** (Bodenplatte mit Motoren und Akku) und dann das **Oberteil** (Deck mit UNO, Kopf und Rumpf). Zum Schluss setzt du beides zusammen.

> **Warum diese Reihenfolge?** Einige Schrauben sind später nicht mehr erreichbar. Die Gleitkufe wird unter dem Akkuhalter verschraubt, und der Rumpf wird von unten durchs Deck geschraubt. Halte dich deshalb an die Reihenfolge.

**Farben in den Bildern:** Gelbe Blöcke = TT-Motoren, grün = Akku-Shield, blau = UNO mit L293D-Shield. **Rot** sind Schrauben und Muttern: Die Linie mit der Pfeilspitze zeigt, durch welches Loch die Schraube geht und in welcher Einschmelzmutter oder welcher Mutter sie endet. Das sind vereinfachte Platzhalter. Die echten Bauteile sehen anders aus, haben aber dieselbe Größe.

---

## Was du brauchst

**Werkzeug**
- Lötkolben mit Einschmelzspitze für M3 (oder eine normale Spitze bei ca. 220 °C)
- Innensechskant 2 mm (für M3-Linsenkopf ISO 7380), dazu ein **L-Schlüssel** 2 mm für enge Stellen
- Kleiner Kreuzschlitz-Schraubendreher (M2-Schrauben am Servo)
- Seitenschneider, Abisolierzange, Lötzinn, Schrumpfschlauch
- Optional: Sekundenkleber für Nase und Ohren

**Zukaufteile** (komplette Liste in der [README](README_De.md#3-zukaufteile))

| Teil                                                  | Anzahl  |
| ----------------------------------------------------- | ------- |
| Einschmelzmuttern M3 (für Loch Ø 4,0)                 | 50      |
| M3 × 8 Linsenkopf                                     | 42      |
| M3 × 6 Linsenkopf (UNO + Kunststoffscheibe, Akku-Shield) | 8    |
| M3 × 25 Linsenkopf + Mutter M3 (Motoren)              | je 4    |
| M3 × 10 + Mutter M3 (Schwanzhalter)                   | je 2    |
| M2-Schrauben: 2× für den Servo, 1× M2 × 10 für den Schwanz | 3  |
| 2-polige Steckverbinder, z. B. JST-XH oder Dupont     | 3 Paare |
| 330 Ω, 470 µF / 10 V, USB-A→B-Kabel, ca. 30 cm (optional: 2× 100 nF) | je 1    |

---

## Schritt 1 – Teile drucken

Druck **zuerst den Passtest** (`fit_test.stl`, ca. 20 min) und prüf damit deine echten Bauteile. Details stehen in der [README](README_De.md#1-passtest-zuerst-ca-20-min).

Danach `kittybot_plates.3mf` in Bambu Studio öffnen. Die Teile sind schon auf 8 Platten verteilt, eine Farbe pro Platte. In Bambu Studio heißen sie englisch (Gray 1, Orange 1, White, Pink …). Einstellungen: PLA, 0,2 mm, 3 Wände, 15 % Gyroid, keine Stützen. Insgesamt ca. 9,4 h und 306 g.

|                             Grau 1                              |                              Grau 2                              |                Grau 3                 |                Orange 1                |
| :-------------------------------------------------------------: | :--------------------------------------------------------------: | :-----------------------------------: | :------------------------------------: |
|              ![Grau 1](images/01_plate_1.png)               |               ![Grau 2](images/01_plate_2.png)               | ![Grau 3](images/01_plate_3.png)  | ![Orange 1](images/01_plate_4.png) |
| Bodenplatte, Akkuhalter, Motorhalter L, Schwanzhalter, 4 Säulen | Deck, Motorhalter R, Hals, 2 Ringklemmen, HC-Klemme, Servo-Dummy |              Gleitkufe                |        Rumpf, 2 Ohren, Schwanz         |
|                          **Orange 2**                           |                           **Orange 3**                           |               **Weiß**                |                **Rosa**                |
|             ![Orange 2](images/01_plate_5.png)              |              ![Orange 3](images/01_plate_6.png)              |  ![Weiß](images/01_plate_7.png)   |   ![Rosa](images/01_plate_8.png)   |
|                              Kopf                               |                         Kopf-Rückdeckel                          | 2 Augenlinsen, 2 Schnurrhaare, Pfoten |                  Nase                  |

---

## Schritt 2 – Einschmelzmuttern setzen

Setz alle 50 Einschmelzmuttern **vor** dem Zusammenbau. Mutter auf das Ø-4-Loch legen, mit dem Lötkolben (ca. 220 °C) gerade und ohne Druck einsinken lassen, bis sie bündig ist. Kurz abkühlen lassen.

| Teil                       | Muttern | Wofür                                                                    |
| -------------------------- | ------- | ------------------------------------------------------------------------ |
| Motorhalter links / rechts | je 2    | im Fuß (unten). Die Motorschrauben bekommen normale Muttern (Schritt 3)  |
| Gleitkufe                  | 2       | oben im Flansch                                                          |
| Pfoten                     | 4       | oben im Flansch                                                          |
| Akkuhalter                 | 2 + 4   | 2 in den vorderen Ohren (unten), 4 in den Sockeln für das Akku-Shield (oben) |
| Säulen                     | je 2    | oben und unten                                                           |
| Deck                       | 4       | UNO-Sockel                                                               |
| Hals                       | 6       | 2 unten (Deck), 4 oben (Kopf)                                            |
| Kopf                       | 12      | 4 Augen-Bosse, 2 HC-Bosse, 2 Schnurrhaar-Bosse, 4 Ecksäulen (Rückdeckel) |
| Rumpf                      | 4       | in den 4 Rumpfsäulen (unten)                                             |

> **Tipp:** Die Muttern im Kopf und im Rumpf liegen tief. Arbeite mit einer langen, schlanken Spitze und dreh das Teil so, dass das Loch nach oben zeigt.

---

## Schritt 3 – Motoren an die Motorhalter

![Motoren an die Motorhalter](images/02_motors.png)

> **Kabel in den Bildern:** violett = Motorkabel, rot/schwarz = 5 V/GND vom Akku, cyan = Kopfkabel (Ringe + HC-SR04), pink = Servo, dunkelgrau = USB-Kabel, weiße Klötzchen = Steckerhälften. Die Wege sind schematisch gezeichnet; die Stifte auf deinen Shields können etwas anders sitzen.

1. Löte zuerst die Kabel (ca. 20 cm) an die Motorkontakte. Später kommst du nicht mehr gut dran. Die Kabel gehen am hinteren Motorende ab (im Bild violett). Optional kommt dabei je ein 100-nF-Kondensator mit an die Kontakte (siehe [Entstörung](wiring_De.md#hinweise)). Hast du keinen, lass ihn weg.
2. Drück je eine **M3-Mutter** in die beiden Sechskanttaschen auf der Innenseite des Halters.
3. Leg jeden Motor **außen** an seinen Motorhalter. Der Getriebekasten mit der Welle sitzt vorne, der Motor zeigt nach hinten. Die innere Welle steckt durch das Ø-8-Loch im Halter.
4. Die weiße Halteklammer am Motorende liegt in der Aussparung am hinteren Ende des Halters. Der Motor muss flach am Halter anliegen.
5. Schraub jeden Motor mit **2× M3 × 25** von außen durch Motor und Halter in die Muttern.

![Motorhalter in Drucklage: Aussparung für die Motorklammer links, Muttertaschen oben](images/02_motor_mount_print.png)

> Eine M3 × 25 reicht: 18,8 mm Motor plus 4 mm Halter. Die Mutter liegt versenkt in der Tasche, die Schraube schaut innen etwa 2 mm heraus.

---

## Schritt 4 – Motorhalter auf die Bodenplatte

![Motorhalter auf die Bodenplatte](images/03_motor_mounts.png)

Stell beide Motorhalter auf die Bodenplatte und schraub sie **von unten** mit je **2× M3 × 8** durch das Raster in die Fuß-Muttern. Die Halter stehen mittig, die Wellen fluchten miteinander.

Achte auf die Lochreihen: Die **vorderen** Fußschrauben gehen durch die **3. Lochreihe von vorne**, die **hinteren** durch die **7. Reihe**.

---

## Schritt 5 – Gleitkufe und Pfoten unter die Bodenplatte

![Gleitkufe und Pfoten unter die Bodenplatte](images/04_skid.png)

1. Halte die **Gleitkufe** hinten unter die Bodenplatte, die Kuppel zeigt nach unten.
2. Schraub sie **von oben** mit **2× M3 × 8** fest.
3. Halte die **Pfoten** vorne unter die Bodenplatte und schraub sie **von oben** mit **4× M3 × 8** fest.

> **Wichtig:** Die Gleitkufe muss **vor** dem Akkuhalter rein, denn ihre Schrauben liegen später unter dem Boden des Akkuhalters. Nimm dafür Flachkopfschrauben (ISO 7380): Ihre Köpfe sitzen in den zwei Löchern Ø 7 im Boden des Akkuhalters. So liegt der Halter flach auf der Bodenplatte, und die Köpfe bleiben unter dem Akku-Shield. Zylinderkopfschrauben (DIN 912) sind hier zu hoch.

Die Gleitkufe ist komplett gedruckt und rutscht auf glatten Böden. Schleif die Kuppel mit feinem Schleifpapier glatt, dann gleitet sie besser. Auf Teppich bremst sie stärker als eine Kugel.

> **Später mit Stahlkugel:** In `kittybot.sc` liegt noch die Kugelrolle für eine Stahlkugel Ø 12,7 mm (`stl/03_ball_caster.stl`). Sie hat dieselben Schraublöcher und lässt sich einfach austauschen.

---

## Schritt 6 – Akkuhalter und Akku

![Akkuhalter und Akku](images/05_battery.png)

1. Setz den **Akkuhalter** hinten auf die Bodenplatte und schraub ihn **von unten** mit **2× M3 × 8** in die beiden vorderen Ohren. Hinten hat er keine Ohren. Dort halten ihn später die zwei hinteren Säulen, die durch seine runden Aussparungen gehen.
2. Leg die 18650-Zelle in das Akku-Shield, setz das Shield auf die vier Sockel im Halter und schraub es mit **4× M3 × 6** fest. **Die lange Seite mit Micro-USB und Schalter zeigt nach hinten.** Der Halter hat keine Seitenwände, Micro-USB, Schalter und USB-A bleiben also frei zugänglich.
3. Löte oder steck ein Kabelpaar an die **5V/GND**-Stifte des Akku-Shields für die Motorversorgung (EXT_PWR). Es bekommt am Ende eine **Steckerhälfte**, siehe Schritt 12. Die Augen bekommen ihren Strom vom UNO, nicht von hier.
4. **Kabel legen** (siehe Bild): Das Akku-Kabelpaar (rot/schwarz) geht auf der linken Seite (+Y) gerade nach oben und endet unter dem hinteren linken Schlitz im Deck. Die Motorkabel (violett) laufen von den hinteren Motorenden zwischen Motor und Akkuhalter nach oben und dann über die Motoren nach vorne zur Mitte. Dort enden ihre Steckerhälften, unter dem Schlitz vor dem UNO. Lass alle drei lose liegen, das Deck kommt später darüber.

> **Vor dem Druck prüfen:** Die Lage der Sockel ist geschätzt (93 × 23 mm Mitte zu Mitte, 3 mm vom Rand einer 99 × 29 mm großen Platine). Miss die Löcher an deinem Shield nach. Weichen sie ab, ändere `sh_dy` und `sh_dx` in `kittybot.sc` und exportiere den Akkuhalter neu.

Der **Unterbau ist fertig**. Leg ihn zur Seite.

---

## Schritt 7 – Deck: Säulen, UNO und Hals

![Deck mit Säulen, UNO und Hals](images/06_deck.png)

Das Deck ist die Basis des Oberteils. Die Reihenfolge ist hier wichtig, weil der Hals später zwei Säulen-Schrauben verdeckt.

1. **Säulen:** Schraub die 4 Säulen **von oben** mit **4× M3 × 8** unter das Deck: zwei vorne (dort, wo später der Hals sitzt), zwei hinten nahe der Mitte. Die Schrauben gehen durchs Deck in die oberen Einschmelzmuttern der Säulen.
2. **UNO:** Leg den UNO mit Kunststoffscheiben auf die vier Bosse und schraub ihn mit **4× M3 × 6** fest. Die **USB-B-Buchse zeigt nach rechts**. Steck das L293D-Shield auf und **zieh den PWR-Jumper** ab.
3. **Hals:** Setz den Hals vorne auf das Deck und schraub ihn **von unten** mit **2× M3 × 8** fest.

Jetzt hast du die Säulen unten und kannst das Deck darauf abstellen.

---

## Schritt 8 – Kopf bestücken

### Innen: Augen und Ultraschallsensor

![Kopf von innen](images/07_head_inside.png)

1. **Augen:** Steck je eine weiße **Augenlinse** von innen in die Augenlöcher. Der Flansch liegt innen an.
2. Löte die Kabel an die NeoPixel-Ringe. Der linke Ring bekommt DIN, 5V und GND, dazu DOUT → DIN zum rechten Ring. Den **470-µF-Elko** setzt du an 5V/GND des linken Rings.
3. Leg je einen Ring mit den LEDs nach vorne auf die Linse. Darüber kommt die **Ringklemme**, das Kabel läuft durch die Kerbe. Je **2× M3 × 8** in die Augen-Bosse.
4. **HC-SR04:** Leg den Sensor mit den Kapseln nach vorne auf die vier Pads, die Kapseln stecken durch die Löcher. Die **HC-Klemme** darüber, die Stiftleiste schaut durch das Fenster. **2× M3 × 8**.
5. Führ alle Kabel (Ringe: 5V, GND, DIN; HC-SR04: VCC, TRIG, ECHO, GND) zum Kabelloch unten im Kopf. Lass sie ca. 25 cm lang. Im Bild ist das Bündel cyan: Ringkabel innen an der Wand entlang nach unten zum Loch, HC-SR04-Kabel gerade nach hinten, oben die kurze Brücke DOUT → DIN zwischen den Ringen.

### Außen: Nase und Schnurrhaare

![Kopf von vorne](images/08_head_front.png)

6. **Nase:** Den Zapfen in das kleine Vierkantloch über dem Sensor stecken. Sitzt sie locker, einen Tropfen Sekundenkleber nehmen.
7. **Schnurrhaare:** Je ein Schnurrhaar mit **1× M3 × 8** von vorne in den Boss neben dem Sensor schrauben.

---

## Schritt 9 – Kopf auf den Hals, Rückdeckel und Ohren

![Kopf auf den Hals](images/09_head_mount.png)

1. Fädel die Kopfkabel durch den Kanal im Hals und den Schlitz im Deck nach unten (cyan). Unter dem Deck läuft das Bündel später nach hinten zum Schlitz direkt vor dem UNO und kommt dort wieder hoch zu den Stiftleisten (Schritt 11).
2. Setz den Kopf auf den Hals und schraub ihn **von innen** mit **4× M3 × 8** durch den Kopfboden in die oberen Hals-Muttern. Der Kopf ist hinten noch offen, also kommst du gut dran.
3. Setz den **Rückdeckel** von hinten in den Kopf und schraub ihn mit **4× M3 × 8** in die Ecksäulen.
4. Steck die **Ohren** von oben durch die Schlitze im Kopf in die Taschen des Rückdeckels. Wackeln sie, hilft ein Tropfen Kleber.

> Der Rückdeckel muss **jetzt** rein. Sobald der Rumpf sitzt, ist hinter dem Kopf kein Platz mehr dafür.

---

## Schritt 10 – Schwanzhalter auf den Rumpf

![Schwanzhalter, Servo und Schwanz](images/10_tail.png)

1. Setz den **Schwanzhalter** hinten oben auf den Rumpf. Schraub ihn mit **2× M3 × 10** von oben fest, die **Muttern** kommen von innen.
2. Setz den **Servo-Dummy** oder einen echten **SG90** in die Tasche und befestige ihn mit **2× M2**. Das Servokabel kommt am rechten Ende heraus (in Fahrtrichtung). Es läuft durch die Kerbe unten in der Tasche nach unten und dann durch das breite Loch in den Rumpf.
3. Setz den **Schwanz** auf:
   - Nimm das **einarmige Servohorn** aus dem Zubehörtütchen des SG90. Steck den Schwanz nicht direkt auf die weiße Servowelle, er passt nur auf das Horn.
   - Steck das Horn auf die Servowelle. Die kleine Hornschraube brauchst du nicht.
   - Setz den Schwanz so darauf, dass das Horn in der Tasche an seiner Unterseite liegt: die runde Nabe in der runden Vertiefung, der Arm im Kanal.
   - Schraub ihn von oben mit **1× M2 × 10** fest. Die Schraube geht durch das Loch im Schwanz und durch das Horn in die Servowelle.

   ![Unterseite des Schwanzes mit der Horn-Tasche](images/10_tail_horn.png)

> Bei einem echten SG90 steckst du den Schwanz erst in Schritt 13 auf. Dort stellt die Firmware den Servo auf Mitte (Befehl `z`).

---

## Schritt 11 – Verkabeln und Rumpf aufsetzen

![Rumpf auf das Deck](images/11_body_shell.png)

![Kabelwege auf dem Deck (Rumpf und Kopf ausgeblendet)](images/11_wiring.png)

**Kabelwege auf dem Deck:**

- **Kopfkabel (cyan):** vom Hals durch den Schlitz unter dem Hals nach unten, unter dem Deck nach hinten und durch den Schlitz vor dem UNO wieder hoch zu A0–A2 und 5V/GND an der Vorderkante des UNO.
- **M3/M4 (violett):** von der Klemme am linken Rand des Shields neben dem UNO nach unten, über das Deck zum Schlitz vor dem UNO und durch ihn nach unten. Die Steckerhälften hängen unter dem Deck.
- **EXT_PWR (rot/schwarz):** von der Klemme an der vorderen rechten Ecke vorne am UNO entlang zum hinteren linken Schlitz (über dem Akku) und durch ihn nach unten.
- **Servo (pink):** vom Loch oben im Rumpf gerade nach unten zu SER1.

Das Deck steht dabei auf seinen Säulen auf dem Tisch. Der Unterbau ist noch nicht dran.

1. **Kopfkabel** an den UNO bzw. das Shield, siehe [Verdrahtungsplan](wiring_De.md):
   - Ring DIN → **A0** über den **330-Ω-Widerstand**
   - HC-SR04 TRIG → **A1**, ECHO → **A2**, VCC → **5V**, GND → **GND**
   - Ring 5V → **5V**, Ring GND → **GND** am UNO bzw. Motorshield, direkt neben dem Sensor
2. **Servo** an den Stecker **SER1**.
3. **Übergänge zum Unterbau vorbereiten:** Schließ an **M3**, **M4** und **EXT_PWR** je ein kurzes Kabel (ca. 10 cm) mit Steckerhälfte an. Führ sie durch die Schlitze im Deck nach unten.
4. Setz den **Rumpf** von oben auf das Deck. Er muss hinter den Kopf passen.
5. Schraub ihn **von unten** mit **4× M3 × 8** durch das Deck in die Rumpfsäulen. Unter dem Deck sind nur 30 mm Platz, nimm deshalb den **L-Schlüssel**.

Das **Oberteil ist fertig**.

---

## Schritt 12 – Oberteil auf den Unterbau

![Oberteil auf den Unterbau](images/12_joining.png)

1. Halt das Oberteil über den Unterbau und steck die drei Steckverbinder zusammen:
   - Motor links ↔ M3
   - Motor rechts ↔ M4
   - Akku 5V/GND ↔ EXT_PWR
   Die Paare liegen senkrecht übereinander: die beiden Motorstecker unter dem Schlitz vor dem UNO, der Akkustecker unter dem hinteren linken Schlitz.
2. Setz das Oberteil ab. Die Säulen stehen auf der Bodenplatte, keine Kabel dürfen eingeklemmt sein. Schieb die gesteckten Verbinder in den Raum über den Motoren.
3. Leg den Roboter auf die Seite und schraub die 4 Säulen **von unten** mit **4× M3 × 8** durch die Bodenplatte fest.
4. Steck das **USB-Kabel** von der USB-A-Buchse des Akku-Shields in die USB-B-Buchse des UNO. Sie ist durch das Fenster rechts im Rumpf erreichbar. Sitzt die USB-A-Buchse an der linken Seite, führst du das Kabel hinten um den Roboter herum. Dafür reichen ca. 30 cm. Das Bild in Schritt 13 zeigt das Kabel (dunkelgrau) an der rechten Seite.

> **Zum Öffnen später:** Die 4 Schrauben unter der Bodenplatte lösen, Oberteil anheben, Steckverbinder trennen. Den Rumpf musst du dafür nicht abnehmen.

---

## Schritt 13 – Räder und erster Test

![Räder aufstecken](images/13_wheels.png)

1. Drück die Räder (Adafruit TT-Motorrad, Ø 59,8 mm) auf die äußeren Motorwellen.
2. Schalte das Akku-Shield ein. Der UNO bekommt Strom über das USB-Kabel.
3. Für den Programmier-Test kannst du das USB-Kabel vom Akku abziehen und den UNO direkt an den Rechner anschließen.
4. Spiel die Firmware auf, wie in [firmware/README_De.md](firmware/README_De.md) beschrieben, und öffne den seriellen Monitor mit 115200 Baud. Geh dann die Tests durch:
   - `u` Ultraschall
   - `e` Augen
   - `m` Motoren, dafür die Katze hochheben
   - `z` Servo auf Mitte, dann den Schwanz aufstecken
5. Dreht ein Rad falsch herum: die beiden Adern dieses Motors am Steckverbinder tauschen oder `MOTOR_INVERT_…` in `config.h` setzen.
6. Setz die Katze auf den Boden und halte die Hand etwa 1 s vor die Schnauze. Sie freut sich und fährt los.

---

## Fertig! 🎉

|                                            |                                                 |
| :----------------------------------------: | :---------------------------------------------: |
| ![Fertig, schräg](images/14_finished.png) | ![Fertig, Seite](images/15_finished_side.png) |

**Laden und Einschalten:** Micro-USB und Schalter erreichst du hinten zwischen Bodenplatte und Deck. **Erweitern:** Bodenplatte, Deck und Rumpfflanken haben ein M3-Raster im 10-mm-Abstand, siehe [README](README_De.md#modulares-raster).

### Schrauben-Check

| Schritt              | M3 × 8 | andere                     |
| -------------------- | ------ | -------------------------- |
| 3 Motoren            | –      | 4× M3 × 25 + Mutter        |
| 4 Motorhalter        | 4      | –                          |
| 5 Gleitkufe, Pfoten  | 6      | –                          |
| 6 Akkuhalter         | 2      | 4× M3 × 6 (Shield)         |
| 7 Säulen, Hals       | 6      | 4× M3 × 6 (UNO)            |
| 8 Kopf innen/außen   | 8      | –                          |
| 9 Kopf, Rückdeckel   | 8      | –                          |
| 10 Schwanz           | –      | 2× M3 × 10 + Mutter, 3× M2 |
| 11 Rumpf             | 4      | –                          |
| 12 Säulen unten      | 4      | –                          |
| **Summe**            | **42** |                            |
