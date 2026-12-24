"""3D picture of the wiring: interactive page and pictures for blog posts, with the pins from config.h.

Usage: wiring3d.py [OUT_DIR]   (default: ../build/wiring3d)
Creates kittybot_wiring_3d.html and wiring_3d_{all,main,head,back}[_De].png. Needs Microsoft Edge and
an internet connection (three.js is loaded from jsdelivr.net).
"""
import json, os, re, shutil, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.abspath(sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, '..', 'build', 'wiring3d'))
CFG = os.path.join(HERE, '..', '..', 'firmware', 'kittybot', 'config.h')
EDGE = '/Applications/Microsoft Edge.app/Contents/MacOS/Microsoft Edge'
SIZE, SCALE = (1600, 900), 2

pins = {}
for name, value in re.findall(r'\b(PIN_\w+)(?:\[2\])?\s*=\s*(\{[^}]*\}|\d+)', open(CFG, encoding='utf-8').read()):
    numbers = [int(n) for n in re.findall(r'\d+', value)]
    pins[name] = numbers if value[0] == '{' else numbers[0]

page = open(os.path.join(HERE, 'scene.html'), encoding='utf-8').read()
page, n = re.subn(r'/\*PINS\*/.*?/\*END\*/', lambda m: json.dumps(pins), page)
assert n == 1, 'marker for the pins not found'
os.makedirs(OUT, exist_ok=True)
html = os.path.join(OUT, 'kittybot_wiring_3d.html')
open(html, 'w', encoding='utf-8').write(page)


def shoot(job):
    view, lang = job
    png = os.path.join(OUT, f'wiring_3d_{view}{"_De" if lang == "de" else ""}.png')
    if os.path.exists(png):
        os.remove(png)
    profile = tempfile.mkdtemp()
    try:
        subprocess.run([EDGE, '--headless', '--hide-scrollbars', '--no-first-run', '--virtual-time-budget=20000',
                        f'--user-data-dir={profile}', f'--force-device-scale-factor={SCALE}',
                        f'--window-size={SIZE[0]},{SIZE[1]}', f'--screenshot={png}', f'file://{html}#shot-{view}-{lang}'],
                       stderr=subprocess.DEVNULL, stdout=subprocess.DEVNULL, timeout=180)
    finally:
        shutil.rmtree(profile, ignore_errors=True)
    return png if os.path.exists(png) else f'FAILED: {png}'


with ThreadPoolExecutor(4) as pool:
    for done in pool.map(shoot, [(v, l) for v in ('all', 'main', 'head', 'back') for l in ('en', 'de')]):
        print(done)
