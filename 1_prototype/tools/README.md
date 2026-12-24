# Tools

🇩🇪 [Deutsche Version](README_De.md)

Scripts that generate the print project, pictures, drawings and banners. macOS, Python 3 without extra packages. Results go to `tools/build/` (not in Git); copy what you want to keep.

| Command (run in `1_prototype/tools/`) | Creates | Needs |
|---|---|---|
| `python3 print/check_stl.py ../stl` | Check: meshes closed, size within 165 × 165 × 180 mm | – |
| `python3 print/make_3mf.py ../stl TEMPLATE.3mf OUT.3mf` | Bambu Studio project, one colour per plate. Printer settings come from the template, e.g. `../../0_prototype/kittybot_plates.3mf` | – |
| `python3 art/wiring.py` | `wiring.svg` and `wiring_De.svg` in the prototype folder, with the pins from `config.h` | – |
| `python3 wiring3d/wiring3d.py` | 3D picture of the wiring: a page to turn and zoom, and pictures for blog posts (English + German), with the pins from `config.h` | Microsoft Edge, internet |
| `images/render.sh [design.sc] [picture …]` | Build-guide pictures with red screws and coloured cables | SolidCraft |
| `art/render.sh [design.sc]` | Exploded views and drawings, English + German | SolidCraft, Microsoft Edge |
| `banner/render.sh` | README banners and social preview. Run `art/render.sh` first | Microsoft Edge |

**Except for `wiring.py` and `wiring3d.py`, still set up for v0.1:** part names, screw positions, cable routes, dimensions and the version label are written into the scripts. When the CAD changes, adapt `PARTS` (`make_3mf.py`), `IMAGES` (`arrows.py`), `CABLES` (`cables.py`), `BB` and the dimensions (`compose.py`), and the texts in `translate.py` and the banner scripts.
