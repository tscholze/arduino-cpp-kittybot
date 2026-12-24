# Gelernt aus Prototyp 0 (v0.1)

🇬🇧 [English version](lessons_learned.md)

Was Bau und Betrieb von v0.1 gezeigt haben und was v0.2 daraus macht. Die Kürzel (`M1`, `E1`, …) tauchen im [Plan für v0.2](README_De.md) wieder auf.

## Was gut war – bleibt so

- **Aussehen und Aufteilung in Teile.** Eine Farbe pro Teil, kein Filamentwechsel, keine Stützen, alles innerhalb von 165 × 165 mm.
- **Der Passtest-Streifen.** 20 Minuten drucken, bevor man 9 Stunden druckt.
- **Das M3-Raster mit 10 mm Abstand.** Kufe, Pfoten und Säulen ließen sich versetzen oder tauschen, ohne die Bodenplatte neu zu drucken.
- **Einschmelzmuttern.** Selbstschneidende M3-Schrauben wurden probiert und wieder verworfen (siehe M2).
- **Der Aufbau der Firmware.** Kleine Module, ein Zustandsautomat, der nie blockiert, und alle Einstellungen in `config.h`.
- **Testbefehle über die serielle Konsole.** `u`, `e`, `m`, `t` und `z` prüfen jedes Teil einzeln.

## Mechanik

| Nr. | Was bei v0.1 passiert ist | v0.2 |
|---|---|---|
| M1 | Die Teile entstanden nach Datenblatt und Schätzung. Weiße Motorklammer, Buchsen am Akku-Shield, Servokabel und Servohorn fielen erst an den echten Teilen auf, und meistens musste neu gedruckt werden | **Zuerst die echten Teile messen** und danach konstruieren. Alles in den Passtest aufnehmen |
| M2 | Einschmelzmuttern → selbstschneidend (Ø 2,5 zu eng, dann Ø 2,8) → zurück zu Einschmelzmuttern | Überall Einschmelzmuttern, Loch Ø 4,0. Entschieden |
| M3 | Die Schraubköpfe der Kufe lagen unter dem Akkuhalter, der dafür Freilöcher brauchte | Jede Schraube prüfen: Ist der Kopf frei, und kommt in der endgültigen Reihenfolge ein Schlüssel hin? |
| M4 | Die Montagereihenfolge ist erzwungen: Kufe vor Akkuhalter, Säulen vor Hals, Rumpf von unten bei 30 mm Platz mit Winkelschlüssel | Weniger verdeckte Schrauben. Der Rumpf soll abgehen, ohne die Katze zu zerlegen |
| M5 | 50 Einschmelzmuttern und 56 M3-Schrauben in mehreren Längen | Weniger Schrauben, weniger Längen |
| M6 | Seitenwände am Akkuhalter waren immer im Weg | Offener Halter mit Sockeln bleibt |
| M7 | Der Lochabstand der Sockel am Akku-Shield (93 × 23 mm) ist nur geschätzt | Nachmessen (siehe Checkliste im Plan) |
| M8 | Die Halter sind für Räder mit Ø 65 ausgelegt, montiert sind Ø 59,8. Die Katze neigt sich deshalb etwa 1,5° nach vorne | Achshöhe für Ø 59,8 auslegen |
| M9 | Die Stahlkugel passte nicht, stattdessen kam eine gedruckte Gleitkufe. Auf glattem Boden gleitet sie gut, auf Teppich bremst sie | **Entschieden:** Kufe bleibt, die Katze fährt auf glattem Boden |
| M10 | Der Schwanz ließ sich nicht am Servo befestigen: Schlitz zu schmal, Schraubloch nicht durchgehend | Gliederschwanz am SG90. Horntasche und Durchgangsloch übernehmen |
| M11 | Durch den Halskanal (10 × 16 mm) passen nur einzelne Dupont-Stecker | So groß machen, dass der komplette Kopfstecker durchpasst |

## Elektronik

| Nr. | Was bei v0.1 passiert ist | v0.2 |
|---|---|---|
| E1 | Bei ausgeschaltetem Akku-Shield leuchtete die Power-LED des Motorshields weiter. Der Schalter trennt vermutlich nur USB-A, nicht die 5V-Pins. So leert sich die Zelle langsam | **Ein Schalter, der alles ausschaltet** |
| E2 | Der L293D verliert etwa 1,5–2 V. Die Motoren bekommen nur ~3–3,5 V | **Entschieden:** DRV8833, verliert etwa 0,1–0,2 V |
| E3 | Das L293D-Shield belegt D4–D8 und D12, und seine PWM teilt sich einen Timer mit `millis()` | Erledigt: Der ESP32-S3 hat genug Pins und Hardware-PWM für jeden Motor |
| E4 | Ringe, Sensor und Servo hängen gemeinsam am 5V des UNO hinter einer 500-mA-Sicherung. Augen bei 27 % plus bewegter Servo kommen nah heran | Servo, LEDs und Motoren hängen direkt an der 5-V-Schiene, der ESP32 über eine Diode |
| E5 | Die Motoren lassen sich nicht über den UNO versorgen: USB ist auf 500 mA begrenzt, und an VIN liegt bei USB-Betrieb fast nichts an | Eine eigene Motorversorgung bleibt Pflicht: Akku → 5-V-Schiene → DRV8833 |
| E6 | Der Sensor zeigte anfangs immer `999`. Später stimmten die Werte, die Ursache blieb offen | Verpolsichere Stecker, und die Firmware meldet einen fehlenden Sensor (F1) |
| E7 | Viele einzelne Adern, einzeln gelötet und gesteckt | Ein Mainboard, zwei verpolsichere Flachbandkabel (Kopf, Rücken), JST-XH für Motoren, Schwanz und Akku |

## Firmware

F1, F3, F4 und F5 stammen aus dem Lesen des Codes; am Roboter beobachtet wurden sie nicht.

| Nr. | Wie sich v0.1 verhält | v0.2 |
|---|---|---|
| F1 | „Kein Echo“ gilt als „frei“. Mit abgezogenem Sensor fährt die Katze mit vollem Tempo gegen die Wand | Eingebaut: Antwortet der Sensor nicht, fährt die Katze nicht und blinkt rot |
| F2 | Der Schwanz-Servo ratterte nach dem Test, weil er in der Mitte gehalten wurde, während die Augen aktualisiert wurden | Der Servo wird in Ruhe weiter abgeschaltet. Die LEDs stören ihn nicht mehr, sie haben eigene Hardware |
| F3 | Die Befehle `t` und teilweise `e` nutzen `delay()`, dabei bleibt alles andere stehen | Eingebaut: Alle Tests nutzen `idle()`, und der Stopp-Knopf beendet sie |
| F4 | Hängt die Katze fest, ohne dass der Sensor es sieht (Stuhlbein, Teppichkante), schiebt sie immer weiter | Eingebaut: 4 s ohne Änderung des Abstands (12 s bei freier Sicht), dann zurücksetzen |
| F5 | `pulseIn()` hält die Schleife pro Messung bis zu 15 ms an | Eingebaut: Das Echo wird per Interrupt gemessen |

## Arbeitsweise

| Nr. | Was bei v0.1 passiert ist | v0.2 |
|---|---|---|
| W1 | Die Motorhalter wurden versetzt, weil die Räder scheinbar nicht passten. Das Modell stimmte, alles musste zurückgebaut werden | Wenn etwas nicht passt: **erst messen, dann das Modell ändern** |
| W2 | Das USB-Fenster im Rumpf schien auf der falschen Seite zu sein. In der Druckdatei liegt der Rumpf nur kopfüber | Links/rechts immer in der Baugruppe prüfen, nie auf der Druckplatte |
| W3 | `arduino-cli upload` kompiliert nicht, sondern lädt den letzten Build hoch. Einmal war das die falsche Sprache | Immer `arduino-cli compile --upload` |
| W4 | „Resource busy“ beim Hochladen | Vorher den seriellen Monitor schließen |
| W5 | Die Skripte für Platten, Bilder und Zeichnungen lagen nur in einem temporären Ordner und waren weg | Sie sind wiederhergestellt und liegen jetzt in [`tools/`](tools/README_De.md) |
| W6 | Der Tag `v0.1` wurde nach dem Release mehrmals verschoben | Ab jetzt bleibt ein veröffentlichter Tag, wo er ist. Korrekturen bekommen eine neue Version |
| W7 | Bilder, STLs und Doku wurden nach jeder kleinen Änderung neu gemacht | Erst CAD und Passprobe abschließen, dann Platten, Bilder und Doku einmal erzeugen |
