"""Draws the wiring diagram, English and German. Pins are read from the firmware's config.h.

Usage: wiring.py [OUT_DIR]   (default: the prototype folder) → wiring.svg, wiring_De.svg
"""
import os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.join(HERE, '..', '..')
OUT = sys.argv[1] if len(sys.argv) > 1 else ROOT
CFG = open(os.path.join(ROOT, 'firmware', 'kittybot', 'config.h'), encoding='utf-8').read()


def pin(name):
    m = re.search(r'\b' + name + r'(?:\[2\])?\s*=\s*(\{[^}]*\}|\d+)', CFG)
    v = m.group(1)
    return [int(x) for x in re.findall(r'\d+', v)] if v[0] == '{' else int(v)


CS, ML, MR = pin('PIN_TFT_CS'), pin('PIN_MOTOR_L'), pin('PIN_MOTOR_R')
RED, BLK, ORG, SIG, YEL, GRY = '#d62828', '#222', '#e07a00', '#0f8b8d', '#8a6d00', '#555'

# Cable pin, signal, GPIO, colour
HEAD = [(1, '5V', '', RED), (2, 'GND', '', BLK), (3, '3V3', '', ORG), (4, 'GND', '', BLK),
        (5, 'SCK', pin('PIN_TFT_SCK'), SIG), (6, 'GND', '', BLK), (7, 'MOSI', pin('PIN_TFT_MOSI'), SIG),
        (8, 'DC', pin('PIN_TFT_DC'), SIG), (9, 'CS L', CS[0], SIG), (10, 'CS R', CS[1], SIG),
        (11, 'RST', pin('PIN_TFT_RST'), SIG), (12, 'BL', pin('PIN_TFT_BL'), SIG),
        (13, 'TOUCH', pin('PIN_TOUCH'), SIG), (14, 'TRIG', pin('PIN_TRIG'), SIG),
        (15, 'GND', '', BLK), (16, 'ECHO', pin('PIN_ECHO'), SIG)]
BACK = [(1, '5V', '', RED), (2, 'GND', '', BLK), (3, '3V3', '', ORG), (4, 'GND', '', BLK),
        (5, 'SDA', pin('PIN_SDA'), SIG), (6, 'SCL', pin('PIN_SCL'), SIG),
        (7, 'LED', pin('PIN_LIGHTS'), SIG), (8, 'START', pin('PIN_BTN_START'), SIG),
        (9, 'MODE', pin('PIN_BTN_MODE'), SIG), (10, 'STOP', pin('PIN_BTN_STOP'), SIG)]


def draw(de):
    T = lambda en, ge: ge if de else en
    o = []

    def text(x, y, s, col=BLK, size=13, anchor='start', bold=False):
        weight = ' font-weight="bold"' if bold else ''
        o.append(f'<text x="{x}" y="{y}" fill="{col}" font-size="{size}" text-anchor="{anchor}"{weight}>{s}</text>')

    def box(x, y, w, h, fill, stroke, title='', sub=()):
        o.append(f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="8" fill="{fill}" stroke="{stroke}" stroke-width="2"/>')
        if title:
            text(x + 12, y + 21, title, bold=True)
        for i, s in enumerate(sub):
            text(x + 12, y + 39 + 16 * i, s, GRY, 12)

    def wire(pts, col, w=3):
        o.append(f'<polyline points="{" ".join(f"{a},{b}" for a, b in pts)}" fill="none" stroke="{col}" stroke-width="{w}" stroke-linejoin="round"/>')

    text(24, 36, T('KittyBot v0.2 – wiring', 'KittyBot v0.2 – Verdrahtung'), size=22, bold=True)
    text(24, 57, T('Numbers in the ESP32 box are GPIOs. All GND are connected.',
                   'Zahlen im ESP32-Kasten sind GPIOs. Alle GND sind verbunden.'), GRY)

    # Power
    box(24, 90, 190, 104, '#e3f4e8', '#3ba55c', '18650 Battery Shield V3',
        (T('charge: micro USB', 'Laden: Micro-USB'), T('5V pins, not USB-A', '5V-Stifte, nicht USB-A')))
    box(24, 240, 190, 62, '#fff', RED, T('Main switch', 'Hauptschalter'), (T('≥ 3 A, in the 5V wire', '≥ 3 A, in der 5V-Ader'),))
    wire([(60, 194), (60, 240)], RED)
    text(70, 222, '5V', RED, 12)

    # Main board
    box(290, 80, 430, 700, '#f7f7f4', '#777')
    text(306, 104, T('Main board (perfboard, about 7 × 9 cm)', 'Mainboard (Lochraster, ca. 7 × 9 cm)'), bold=True, size=14)
    # 5 V rail
    wire([(60, 302), (60, 330), (312, 330), (312, 130), (700, 130)], RED, 4)
    text(330, 124, T('5 V rail', '5-V-Schiene'), RED, 12, bold=True)
    wire([(190, 194), (190, 222), (252, 222), (252, 356), (290, 356)], BLK)
    text(244, 240, 'GND', BLK, 12, 'end')
    o.append(f'<circle cx="290" cy="356" r="4" fill="{BLK}"/>')
    text(320, 361, 'GND', BLK, 12)
    text(410, 124, '1000 µF', GRY, 12)
    text(690, 124, T('head + back cable', 'Kopf- + Rückenkabel'), RED, 12, 'end')
    # Diode → ESP32
    wire([(500, 130), (500, 146)], RED)
    o.append(f'<path d="M491,146 L509,146 L500,160 Z" fill="{RED}"/><line x1="491" y1="161" x2="509" y2="161" stroke="{RED}" stroke-width="3"/>')
    wire([(500, 161), (500, 184)], RED)
    text(516, 158, T('Schottky diode → 5V pin', 'Schottky-Diode → 5V-Pin'), GRY, 12)

    # ESP32
    box(430, 184, 214, 504, '#e6eefb', '#1f6fb2', 'ESP32-S3-DevKitC-1 N16R8')
    text(442, 222, T('3V3 pin feeds displays,', '3V3-Pin speist Displays,'), ORG, 12)
    text(442, 237, T('OLED and touch sensor', 'OLED und Touch-Sensor'), ORG, 12)

    # Head and back cables
    def cable(rows, y0, bx, title, col, parts):
        h = len(rows) * 15 + 34
        box(bx, y0, 356, h, '#fff', col, title)
        for i, (n, sig, gpio, c) in enumerate(rows):
            y = y0 + 40 + i * 15
            if gpio != '':  # from the ESP32
                wire([(644, y - 4), (bx, y - 4)], c, 2)
                text(636, y, str(gpio), c, 12, 'end', bold=True)
            else:           # from the 5 V rail, GND or the 3V3 pin
                wire([(702, y - 4), (bx, y - 4)], c, 2)
                text(698, y, sig, c, 12, 'end')
            text(bx + 26, y, str(n), GRY, 11, 'end')
            text(bx + 36, y, sig, c, 12, bold=True)
        for y, name, sub in parts:
            text(bx + 104, y0 + y, name, bold=True, size=12)
            text(bx + 104, y0 + y + 15, sub, GRY, 11)

    cable(HEAD, 86 + 114, 800, T('Head board – 16-pin ribbon cable', 'Kopfplatine – 16-poliges Flachbandkabel'), '#7b2cbf', [
        (74, '2 × GC9A01', T('share everything except CS. VCC → 3V3', 'teilen alles außer CS. VCC → 3V3')),
        (128, 'TTP223B', T('VCC → 3V3, I/O → TOUCH', 'VCC → 3V3, I/O → TOUCH')),
        (182, 'HC-SR04', T('VCC → 5V, TRIG direct', 'VCC → 5V, TRIG direkt')),
        (218, T('Divider for ECHO (5 V!)', 'Spannungsteiler für ECHO (5 V!)'),
         T('ECHO → 1 kΩ → cable, cable → 2 kΩ → GND', 'ECHO → 1 kΩ → Kabel, Kabel → 2 kΩ → GND')),
    ])
    cable(BACK, 500, 800, T('Back board – 10-pin ribbon cable', 'Rückenplatine – 10-poliges Flachbandkabel'), '#0f8b8d', [
        (46, 'OLED 0.96"', 'VCC → 3V3, SDA, SCL'),
        (90, 'WS2812 × 8', '5V, GND, LED → DIN'),
        (134, T('3 buttons', '3 Taster'), T('each between its pin and GND', 'jeweils zwischen Pin und GND')),
    ])

    # Level shifter note
    box(300, 702, 410, 62, '#fff8e6', '#c99700', '74AHCT125', (T(f'only for LED: GPIO {pin("PIN_LIGHTS")} → 1A, 1Y → 330 Ω → cable. VCC 5V, 1OE → GND',
                                                                  f'nur für LED: GPIO {pin("PIN_LIGHTS")} → 1A, 1Y → 330 Ω → Kabel. VCC 5V, 1OE → GND'),))
    # DRV8833
    box(304, 390, 104, 190, '#fde8e4', '#c1121f', 'DRV8833')
    rows = [('IN1', ML[0]), ('IN2', ML[1]), ('IN3', MR[0]), ('IN4', MR[1]), ('EEP', pin('PIN_MOTOR_SLEEP'))]
    wire([(312, 330), (312, 390)], RED)
    text(320, 384, 'VM', RED, 12)
    for i, (n, g) in enumerate(rows):
        y = 436 + i * 28
        text(400, y + 4, n, size=12, anchor='end')
        wire([(408, y), (430, y)], SIG, 2)
        text(438, y + 4, str(g), SIG, 12, bold=True)
    # Motors
    for i, (n, y) in enumerate([(T('Left motor', 'Motor links'), 400), (T('Right motor', 'Motor rechts'), 474)]):
        box(24, y, 190, 54, '#fdf3cf', '#caa000', n, ('JST-XH 2',))
        for d in (18, 34):
            wire([(214, y + d), (304, y + d)], YEL, 2)
        text(224, y + 13, 'OUT1/2' if i == 0 else 'OUT3/4', GRY, 11)
    # Tail
    box(24, 590, 190, 70, '#dbe7fb', '#3d7edb', T('SG90 tail', 'SG90 Schwanz'),
        ('JST-XH 3', T('red → 5V, brown → GND', 'rot → 5V, braun → GND')))
    wire([(214, 604), (430, 604)], SIG, 2)
    text(438, 608, str(pin('PIN_TAIL')), SIG, 12, bold=True)
    text(224, 599, T('signal', 'Signal'), GRY, 11)
    # Battery sense
    text(24, 700, T('Optional, battery voltage:', 'Optional, Akkuspannung:'), GRY, 11, bold=True)
    text(24, 716, '18650 + → 100 kΩ → GPIO ' + str(pin('PIN_BATTERY')), GRY, 11)
    text(24, 732, 'GPIO ' + str(pin('PIN_BATTERY')) + ' → 100 kΩ → GND', GRY, 11)
    return ('<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 1180 800" font-family="Helvetica, Arial, sans-serif">\n'
            '<rect width="1180" height="800" fill="#fff"/>\n' + '\n'.join(o) + '\n</svg>\n')


for name, de in (('wiring.svg', False), ('wiring_De.svg', True)):
    open(os.path.join(OUT, name), 'w', encoding='utf-8').write(draw(de))
