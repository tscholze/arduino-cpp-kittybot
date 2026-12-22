# KittyBot 🐱 – Prototyp 1 (v0.2): Plan

🇬🇧 [English version](README.md)

> [!NOTE]
> **In Vorbereitung.** Hier ist noch nichts druck- oder baufertig. Eine Katze, die du heute bauen kannst, findest du bei [Prototyp 0 (v0.1)](../0_prototype/README_De.md).

v0.2 kann grob dasselbe wie v0.1: streunen, ausweichen, blinzeln, wedeln, schlafen. Sie soll **einfacher zu bauen, robuster im Alltag und sicherer unterwegs** sein. Alles, was wir aus v0.1 gelernt haben, steht in [lessons_learned_De.md](lessons_learned_De.md).

## Ziele

1. **Passt beim ersten Mal.** Nach gemessenen Teilen konstruiert, mit erweitertem Passtest geprüft (M1, M7, M8).
2. **Einfacher zusammenzubauen.** Weniger Schrauben, keine verdeckten, Rumpf einzeln abnehmbar (M3, M4, M5).
3. **Ein Schalter, wenige Stecker.** Ein Schalter für alles, ein verpolsicherer Stecker pro Baugruppe (E1, E4, E7, M11).
4. **Fährt besser.** Mehr Spannung an den Motoren, steht gerade (E2, M8).
5. **Fährt nie blind.** Merkt, wenn der Sensor fehlt oder sie festhängt (F1, F4).

**Nicht in v0.2:** Displays statt LED-Ringen, Bluetooth oder App, ein anderer Mikrocontroller. Das Aussehen bleibt.

## Offene Entscheidungen

| # | Frage | Empfehlung | Betrifft |
|---|---|---|---|
| 1 | Motortreiber: L293D behalten oder auf ein TB6612-Shield (Typ Motor Shield V2) wechseln? | **TB6612.** Mehr Kraft, weniger Pins, kein geteilter Timer. Gleiche Grundfläche wie der UNO, das Deck kann also bleiben. Kostet ein neues Shield | `Drive`, Verdrahtung |
| 2 | Hauptschalter: welcher und wo? | Ein kleiner Schalter in der 5-V-Leitung vom Akku, **bevor** sie sich zu Motoren und UNO aufteilt, von hinten erreichbar. Der UNO bekommt seinen Strom dann über den 5V-Pin statt über das USB-Kabel. Dieser Pin hat weder Sicherung noch Verpolschutz: verpolsicherer Stecker, und ausschalten, bevor der Computer angesteckt wird | CAD, Verdrahtung |
| 3 | Hinterer Auflagepunkt: Kufe oder Stahlkugel? | **Kufe behalten**, wenn die Katze auf glattem Boden bleibt, sonst die Kugel | CAD |
| 4 | Stecker: JST-XH oder Dupont? | **JST-XH**: verpolsicher und rastet ein. Braucht eine Crimpzange oder fertige Kabel | CAD, Verdrahtung |

## Zuerst messen

Bitte miss die echten Teile mit dem Messschieber, bevor die CAD-Arbeit beginnt. Wert eintragen und abhaken.

- [ ] Akku-Shield: Lochabstand lange × kurze Seite (v0.1 nimmt 93 × 23 mm an): ______
- [ ] Akku-Shield: Platine Länge × Breite (angenommen 99 × 29 mm): ______
- [ ] Akku-Shield: an welcher kurzen Seite sitzt USB-A, wenn Micro-USB nach hinten zeigt: ______
- [ ] Akku-Shield: Spannung an den 5V-Pins bei ausgeschaltetem Schalter: ______ V
- [ ] TT-Motor: Wellenmitte bis zu den zwei Befestigungslöchern (angenommen 20 mm): ______
- [ ] TT-Motor: wie weit die weiße Klammer übersteht (angenommen 1,6 mm): ______
- [ ] SG90: Gehäuse Länge × Breite und wo das Kabel herauskommt: ______
- [ ] SG90-Horn: Naben-Ø, Armbreite an der Nabe, Länge, Dicke: ______
- [ ] Rad-Ø (angenommen 59,8 mm) und Radbreite (angenommen 26 mm): ______
- [ ] Hauptschalter: Ausschnitt und Tiefe: ______
- [ ] Kopfstecker: Außenmaß des Steckers: ______

Und aus dem Fahren mit v0.1: Was hat genervt, was ist kaputtgegangen, wo blieb sie hängen? Trag es in [lessons_learned_De.md](lessons_learned_De.md) ein.

## Fahrplan

- [x] Lessons Learned sammeln
- [x] Ordner anlegen: CAD und Firmware aus v0.1 als Startpunkt, Werkzeuge wiederhergestellt
- [ ] **1. Entscheiden und messen:** die beiden Abschnitte oben
- [ ] **2. Passtest:** neuer Streifen mit Motor, Klammer, Akku-Shield, Servo, Horn, Schalter und Stecker. Drucken und prüfen
- [ ] **3. CAD:** Achshöhe, Akkuhalter, Schalter, Halskanal, Rumpfbefestigung. Kollisionen und Schraubenzugang prüfen
- [ ] **4. Firmware:** zuerst F1, F3 und F4 (laufen auch auf der v0.1-Hardware), dann der neue Motortreiber
- [ ] **5. Probeaufbau:** drucken, zusammenbauen, fahren. Erst danach weiter
- [ ] **6. Fertigstellen:** STLs, Platten, Bilder, Zeichnungen, Aufbauanleitung, Verdrahtung (alles Englisch + Deutsch)
- [ ] **7. Release:** Version auf `0.2` setzen, Changelog, Tag `v0.2`, GitHub-Release

## Was hier liegt

| Pfad | Stand |
|---|---|
| [`lessons_learned_De.md`](lessons_learned_De.md) | Was v0.1 uns gezeigt hat |
| `kittybot.sc` | Unveränderte Kopie des v0.1-Designs, Startpunkt für die CAD-Arbeit |
| [`firmware/`](firmware/README_De.md) | Kopie der v0.1-Firmware, meldet sich als `0.2-dev`. Läuft auf der v0.1-Hardware |
| [`tools/`](tools/README_De.md) | Skripte für Platten, Bilder, Zeichnungen und Banner |

STLs, Platten, Bilder, Verdrahtung und Aufbauanleitung folgen in Schritt 6. Bis dahin gilt die [Verdrahtung von v0.1](../0_prototype/wiring_De.md).
