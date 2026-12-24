# Werkzeuge

🇬🇧 [English version](README.md)

Skripte, die Druckprojekt, Bilder, Zeichnungen und Banner erzeugen. macOS, Python 3 ohne Zusatzpakete. Die Ergebnisse landen in `tools/build/` (nicht in Git); was bleiben soll, von dort kopieren.

| Befehl (in `1_prototype/tools/` ausführen) | Erzeugt | Braucht |
|---|---|---|
| `python3 print/check_stl.py ../stl` | Prüfung: Netze geschlossen, Größe innerhalb 165 × 165 × 180 mm | – |
| `python3 print/make_3mf.py ../stl VORLAGE.3mf AUSGABE.3mf` | Bambu-Studio-Projekt, eine Farbe pro Platte. Druckereinstellungen kommen aus der Vorlage, z. B. `../../0_prototype/kittybot_plates.3mf` | – |
| `python3 art/wiring.py` | `wiring.svg` und `wiring_De.svg` im Prototyp-Ordner, mit den Pins aus `config.h` | – |
| `python3 wiring3d/wiring3d.py` | Verdrahtung in 3D: eine Seite zum Drehen und Zoomen und Bilder für Blogposts (Englisch + Deutsch), mit den Pins aus `config.h` | Microsoft Edge, Internet |
| `images/render.sh [design.sc] [Bild …]` | Bilder der Aufbauanleitung mit roten Schrauben und farbigen Kabeln | SolidCraft |
| `art/render.sh [design.sc]` | Explosionsansichten und Zeichnungen, Englisch + Deutsch | SolidCraft, Microsoft Edge |
| `banner/render.sh` | README-Banner und Social Preview. Vorher `art/render.sh` ausführen | Microsoft Edge |

**Bis auf `wiring.py` und `wiring3d.py` noch auf v0.1 eingestellt:** Teilenamen, Schraubenpositionen, Kabelwege, Maße und die Versionsangabe stehen in den Skripten. Wenn sich das CAD ändert, anpassen: `PARTS` (`make_3mf.py`), `IMAGES` (`arrows.py`), `CABLES` (`cables.py`), `BB` und die Maße (`compose.py`) sowie die Texte in `translate.py` und den Banner-Skripten.
