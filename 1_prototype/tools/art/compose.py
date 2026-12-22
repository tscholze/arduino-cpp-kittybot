import base64, json
from proj import make
from explode import MOVES

def b64(p): return "data:image/png;base64," + base64.b64encode(open(p, "rb").read()).decode()

BB = {  # assembled bboxes (min, max)
 "Bodenplatte": ((-105,-52,14),(40,52,18)), "Motorhalter_R": ((-34,-12,18),(14,-0.5,46)),
 "Ref_Motor_R": ((-58.8,-30.8,21.25),(11.2,-12,43.75)), "Ref_Rad_R": ((-29.9,-59,2.6),(29.9,-33,62.4)),
 "Gleitkufe": ((-100,-20,0),(-80,20,14)), "Pfoten": ((16,-25.4,8),(68,25.4,17)),
 "Akkuhalter": ((-97,-52,18),(-56,52,24)), "Ref_Akku": ((-94.5,-49.5,24),(-65.5,49.5,45)),
 "Saeule_2": ((26,-19,18),(34,-11,48)), "Deck": ((-105,-52,48),(40,52,57)),
 "Ref_UNO": ((-95,-52.2,57),(-41.7,22.6,90)), "Hals": ((14,-18,51),(40,18,62)),
 "Rumpf": ((-108,-55,51),(12,55,100)), "Schwanzhalter": ((-101,-31.5,100),(-83,20.5,118)),
 "Servo_Dummy": ((-107.5,-21.6,102.1),(-85.9,10.6,128)), "Schwanz": ((-110,-6,126.8),(-74,6,182.5)),
 "Kopf": ((20,-50,62),(75,50,147)), "Rueckdeckel": ((20,-47.4,64.6),(44,47.4,144.4)),
 "Ohr_R": ((36,-35,137),(40,-18,164.9)), "Ringklemme_R": ((63.1,-47,104),(68.4,-1,130)),
 "Linse_R": ((71.6,-40,101),(75,-8,133)), "Nase": ((70.5,-5,91),(78,5,101)),
 "Schnurrhaar_R": ((75,-68,77.3),(76.5,-34,92.7)),
}
PARTS = [  # pos, body, name, qty, material
 (1, "Bodenplatte", "Bodenplatte", 1, "PLA grau"),
 (2, "Motorhalter_R", "Motorhalter L/R", 2, "PLA grau"),
 (3, "Ref_Motor_R", "TT-Getriebemotor", 2, "Zukauf"),
 (4, "Ref_Rad_R", "Rad Ø 59,8", 2, "Zukauf"),
 (5, "Gleitkufe", "Gleitkufe", 1, "PLA grau"),
 (6, "Pfoten", "Pfoten-Stoßfänger", 1, "PLA weiß"),
 (7, "Akkuhalter", "Akkuhalter", 1, "PLA grau"),
 (8, "Ref_Akku", "Akku-Shield 18650", 1, "Zukauf"),
 (9, "Saeule_2", "Säule", 4, "PLA grau"),
 (10, "Deck", "Elektronikdeck", 1, "PLA grau"),
 (11, "Ref_UNO", "UNO R3 + L293D", 1, "Zukauf"),
 (12, "Hals", "Hals", 1, "PLA grau"),
 (13, "Rumpf", "Rumpf", 1, "PLA orange"),
 (14, "Schwanzhalter", "Schwanzhalter", 1, "PLA grau"),
 (15, "Servo_Dummy", "Servo SG90", 1, "Zukauf"),
 (16, "Schwanz", "Schwanz", 1, "PLA orange"),
 (17, "Kopf", "Kopf", 1, "PLA orange"),
 (18, "Rueckdeckel", "Rückdeckel", 1, "PLA orange"),
 (19, "Ohr_R", "Ohr L/R", 2, "PLA orange"),
 (20, "Ringklemme_R", "Ringklemme / HC-Klemme", 3, "PLA grau"),
 (21, "Linse_R", "Augenlinse", 2, "PLA weiß"),
 (22, "Nase", "Nase", 1, "PLA rosa"),
 (23, "Schnurrhaar_R", "Schnurrhaar", 2, "PLA grau"),
]

def ink_filter(fid, rgb, k=2.6, c=1.75):
    r, g, b = [x / 255 for x in rgb]
    return (f'<filter id="{fid}" x="0" y="0" width="1" height="1" color-interpolation-filters="sRGB"><feColorMatrix type="matrix" values="'
            f'0 0 0 0 {r:.3f}  0 0 0 0 {g:.3f}  0 0 0 0 {b:.3f}  {-k*0.299:.3f} {-k*0.587:.3f} {-k*0.114:.3f} 0 {c}"/></filter>')

def texture(fid, opacity, seed):
    return (f'<filter id="{fid}" x="0" y="0" width="100%" height="100%"><feTurbulence type="fractalNoise" baseFrequency="0.9" numOctaves="3" seed="{seed}"/>'
            f'<feColorMatrix type="matrix" values="0 0 0 0 0  0 0 0 0 0  0 0 0 0 0  0 0 0 {opacity} 0"/></filter>')

def frame(W, H, ink, font):
    o = []
    o.append(f'<rect x="40" y="40" width="{W-80}" height="{H-80}" fill="none" stroke="{ink}" stroke-width="5"/>')
    o.append(f'<rect x="60" y="60" width="{W-120}" height="{H-120}" fill="none" stroke="{ink}" stroke-width="1.6"/>')
    cols, rows = 8, 6
    for i in range(cols):
        x = 60 + (W-120) * (i + 0.5) / cols
        for y in (50, H-50):
            o.append(f'<text x="{x:.0f}" y="{y+7}" font-family="{font}" font-size="20" fill="{ink}" text-anchor="middle">{i+1}</text>')
        if i: 
            xx = 60 + (W-120) * i / cols
            o += [f'<line x1="{xx:.0f}" y1="40" x2="{xx:.0f}" y2="60" stroke="{ink}" stroke-width="1.6"/>', f'<line x1="{xx:.0f}" y1="{H-60}" x2="{xx:.0f}" y2="{H-40}" stroke="{ink}" stroke-width="1.6"/>']
    for j in range(rows):
        y = 60 + (H-120) * (j + 0.5) / rows
        for x in (50, W-50):
            o.append(f'<text x="{x}" y="{y+7:.0f}" font-family="{font}" font-size="20" fill="{ink}" text-anchor="middle">{"ABCDEF"[j]}</text>')
        if j:
            yy = 60 + (H-120) * j / rows
            o += [f'<line x1="40" y1="{yy:.0f}" x2="60" y2="{yy:.0f}" stroke="{ink}" stroke-width="1.6"/>', f'<line x1="{W-60}" y1="{yy:.0f}" x2="{W-40}" y2="{yy:.0f}" stroke="{ink}" stroke-width="1.6"/>']
    return "\n".join(o)

def title_block(x, y, w, ink, font, mono, sheet, title, sub, scale, date="09.12.2026", rev="v0.1"):
    h = 300; o = [f'<g stroke="{ink}" fill="none" stroke-width="2.2">']
    o.append(f'<rect x="{x}" y="{y}" width="{w}" height="{h}" stroke-width="3.5"/>')
    for yy in (y+70, y+190, y+245): o.append(f'<line x1="{x}" y1="{yy}" x2="{x+w}" y2="{yy}"/>')
    o.append(f'<line x1="{x+w*0.55}" y1="{y+190}" x2="{x+w*0.55}" y2="{y+h}"/>')
    o.append(f'<line x1="{x+w*0.3}" y1="{y}" x2="{x+w*0.3}" y2="{y+70}"/>')
    o.append('</g>')
    t = lambda tx, ty, s, size, anchor="start", fam=font, weight="normal", ls=0: o.append(
        f'<text x="{tx}" y="{ty}" font-family="{fam}" font-size="{size}" fill="{ink}" text-anchor="{anchor}" font-weight="{weight}" letter-spacing="{ls}">{s}</text>')
    t(x+14, y+28, "GEZ.  Claude", 20, fam=mono); t(x+14, y+58, "GEPR. die Katze", 20, fam=mono)
    t(x+w*0.3+16, y+30, f"DATUM {date}  ·  WERKSTOFF PLA", 19, fam=mono)
    t(x+w*0.3+16, y+58, "TOLERANZEN: nach Gefühl", 19, fam=mono)
    t(x+w/2, y+140, title, 68, "middle", weight="bold", ls=8)
    t(x+w/2, y+178, sub, 26, "middle", fam=mono, ls=3)
    t(x+14, y+226, f"MASSSTAB  {scale}", 22, fam=mono)
    t(x+w*0.55+14, y+226, f"BLATT  {sheet}", 22, fam=mono)
    t(x+14, y+282, "KITTYBOT-Werkstatt", 20, fam=mono)
    t(x+w*0.55+14, y+282, f"ZCHN.-NR.  KB-0001 · {rev}", 22, fam=mono)
    # projection symbol (first angle), small
    cx, cy = x + w - 70, y + 220
    o.append(f'<g stroke="{ink}" fill="none" stroke-width="2"><circle cx="{cx+28}" cy="{cy}" r="14"/><circle cx="{cx+28}" cy="{cy}" r="6"/>'
             f'<path d="M{cx-34} {cy-14} L{cx} {cy-8} L{cx} {cy+8} L{cx-34} {cy+14} Z"/></g>')
    return "\n".join(o)

# ---------- Sheet 1: blueprint, exploded view ----------
def sheet1():
    W, H = 2600, 1900; BG = "#1b4b8a"; INK = "#eaf2ff"
    font = "'DIN Condensed','Futura',sans-serif"; mono = "'American Typewriter','Courier New',monospace"
    cam = json.load(open("cam.json")); IW, IH = 1500, 1700; s = IH / (0.8 * cam["distance"])
    P = make(cam, IW, IH, s); ox, oy = 110, 100
    o = [f'<svg xmlns="http://www.w3.org/2000/svg" xmlns:xlink="http://www.w3.org/1999/xlink" width="{W}" height="{H}" viewBox="0 0 {W} {H}">',
         "<defs>", ink_filter("ink", (234, 242, 255)), texture("tex", 0.10, 7),
         '<radialGradient id="vig" cx="50%" cy="50%" r="75%"><stop offset="60%" stop-color="#000" stop-opacity="0"/><stop offset="100%" stop-color="#000" stop-opacity="0.35"/></radialGradient>',
         '<pattern id="grid" width="40" height="40" patternUnits="userSpaceOnUse"><path d="M40 0H0V40" fill="none" stroke="#ffffff" stroke-opacity="0.07" stroke-width="1"/></pattern>',
         "</defs>",
         f'<rect width="{W}" height="{H}" fill="{BG}"/>', f'<rect width="{W}" height="{H}" fill="url(#grid)"/>',
         f'<image x="{ox}" y="{oy}" width="{IW}" height="{IH}" href="{b64("exp_white.png")}" xlink:href="{b64("exp_white.png")}" filter="url(#ink)"/>']
    # balloons
    anchors = []
    for pos, body, name, qty, mat in PARTS:
        lo, hi = BB[body]; mv = MOVES.get(body, [0, 0, 0])
        c = [(lo[i] + hi[i]) / 2 + mv[i] for i in range(3)]
        x, y = P(c); anchors.append((pos, x + ox, y + oy))
    left = [a for a in anchors if a[1] < ox + 780]; right = [a for a in anchors if a[1] >= ox + 780]
    def place(group, bx):
        group.sort(key=lambda a: a[2]); ys = []; last = -1e9
        for a in group:
            y = max(a[2], last + 62); ys.append(y); last = y
        return [(a, bx, y) for a, y in zip(group, ys)]
    items = place(left, ox + 170) + place(right, ox + 1440)
    for (pos, ax, ay), bx, by in items:
        o.append(f'<line x1="{ax:.0f}" y1="{ay:.0f}" x2="{bx:.0f}" y2="{by:.0f}" stroke="{INK}" stroke-width="1.6"/>')
        o.append(f'<circle cx="{ax:.0f}" cy="{ay:.0f}" r="4.5" fill="{INK}"/>')
        o.append(f'<circle cx="{bx:.0f}" cy="{by:.0f}" r="25" fill="{BG}" stroke="{INK}" stroke-width="2.4"/>')
        o.append(f'<text x="{bx:.0f}" y="{by+9:.0f}" font-family="{font}" font-size="27" fill="{INK}" text-anchor="middle">{pos}</text>')
    # parts list
    tx, ty, tw, rh = 1720, 120, 800, 48
    o.append(f'<text x="{tx}" y="{ty+38}" font-family="{font}" font-size="44" fill="{INK}" letter-spacing="6">STÜCKLISTE</text>')
    ty += 60
    cols = [(0, "POS"), (90, "BENENNUNG"), (520, "STK"), (600, "WERKSTOFF")]
    o.append(f'<g stroke="{INK}" fill="none" stroke-width="2"><rect x="{tx}" y="{ty}" width="{tw}" height="{rh*(len(PARTS)+1)}" stroke-width="3"/>')
    for i in range(1, len(PARTS) + 1): o.append(f'<line x1="{tx}" y1="{ty+rh*i}" x2="{tx+tw}" y2="{ty+rh*i}" stroke-width="{2.5 if i==1 else 1}"/>')
    for cx, _ in cols[1:]: o.append(f'<line x1="{tx+cx}" y1="{ty}" x2="{tx+cx}" y2="{ty+rh*(len(PARTS)+1)}"/>')
    o.append("</g>")
    for cx, lab in cols: o.append(f'<text x="{tx+cx+14}" y="{ty+33}" font-family="{font}" font-size="26" fill="{INK}" letter-spacing="3">{lab}</text>')
    for i, (pos, body, name, qty, mat) in enumerate(PARTS):
        y = ty + rh * (i + 1) + 33
        for cx, val in zip([c[0] for c in cols], (pos, name, qty, mat)):
            o.append(f'<text x="{tx+cx+14}" y="{y}" font-family="{mono}" font-size="23" fill="{INK}">{val}</text>')
    o.append(f'<text x="{tx}" y="{ty+rh*(len(PARTS)+1)+44}" font-family="{mono}" font-size="21" fill="{INK}" opacity="0.85">Normteile: 42× M3×8 · 8× M3×6 · 50 Einschmelzmuttern · 1 Katzenseele</text>')
    o.append(title_block(1720, H - 400, 800, INK, font, mono, "1 VON 2", "KITTYBOT", "EXPLOSIONSDARSTELLUNG", "≈ 1 : 2,5"))
    o.append(frame(W, H, INK, font))
    o.append(f'<rect width="{W}" height="{H}" filter="url(#tex)"/>')
    o.append(f'<rect width="{W}" height="{H}" fill="url(#vig)"/>')
    o.append("</svg>")
    open("kittybot_blueprint_De.svg", "w").write("\n".join(o))

# ---------- Sheet 2: blueprint, three-view projection with dimensions ----------
def dim_h(o, x1, x2, y, ext_from, text, ink, mono, size=26):
    o.append(f'<g stroke="{ink}" stroke-width="1.5" fill="none">')
    for x in (x1, x2): o.append(f'<line x1="{x:.0f}" y1="{ext_from:.0f}" x2="{x:.0f}" y2="{y + (-10 if y<ext_from else 10):.0f}"/>')
    o.append(f'<line x1="{x1:.0f}" y1="{y:.0f}" x2="{x2:.0f}" y2="{y:.0f}" marker-start="url(#arr)" marker-end="url(#arr)"/></g>')
    o.append(f'<text x="{(x1+x2)/2:.0f}" y="{y-10:.0f}" font-family="{mono}" font-size="{size}" fill="{ink}" text-anchor="middle">{text}</text>')

def dim_v(o, y1, y2, x, ext_from, text, ink, mono, size=26):
    o.append(f'<g stroke="{ink}" stroke-width="1.5" fill="none">')
    for y in (y1, y2): o.append(f'<line x1="{ext_from:.0f}" y1="{y:.0f}" x2="{x + (-10 if x<ext_from else 10):.0f}" y2="{y:.0f}"/>')
    o.append(f'<line x1="{x:.0f}" y1="{y1:.0f}" x2="{x:.0f}" y2="{y2:.0f}" marker-start="url(#arr)" marker-end="url(#arr)"/></g>')
    o.append(f'<text transform="translate({x-12:.0f},{(y1+y2)/2:.0f}) rotate(-90)" font-family="{mono}" font-size="{size}" fill="{ink}" text-anchor="middle">{text}</text>')

def leader(o, x1, y1, x2, y2, text, ink, mono, anchor="start"):
    o.append(f'<line x1="{x1:.0f}" y1="{y1:.0f}" x2="{x2:.0f}" y2="{y2:.0f}" stroke="{ink}" stroke-width="1.5" marker-start="url(#arr)"/>')
    dx = 8 if anchor == "start" else -8
    o.append(f'<text x="{x2+dx:.0f}" y="{y2+9:.0f}" font-family="{mono}" font-size="26" fill="{ink}" text-anchor="{anchor}">{text}</text>')

def centre(o, x1, y1, x2, y2, ink):
    o.append(f'<line x1="{x1:.0f}" y1="{y1:.0f}" x2="{x2:.0f}" y2="{y2:.0f}" stroke="{ink}" stroke-width="1.2" stroke-dasharray="24 6 4 6" opacity="0.8"/>')

def sheet2():
    W, H = 2600, 1900; BG = "#1b4b8a"; INK = "#eaf2ff"; STAMP = "#ff9a85"
    font = "'DIN Condensed','Futura',sans-serif"; mono = "'American Typewriter','Courier New',monospace"
    s = 800 / (0.8 * 320); k = 0.9
    views = {
      "side": dict(img="v_side.png", W=1000, H=800, cam={"target":[-15,0,90],"yaw":0,"pitch":0}, at=(170, 130)),
      "front": dict(img="v_front.png", W=800, H=800, cam={"target":[-15,0,90],"yaw":-1.5707963,"pitch":0}, at=(1130, 200)),
      "top": dict(img="v_top.png", W=1000, H=800, cam={"target":[-15,0,90],"yaw":0,"pitch":1.5707}, at=(170, 900)),
      "iso": dict(img="v_iso.png", W=800, H=800, cam={"target":[-15,0,85],"yaw":-0.7,"pitch":0.5}, at=(1130, 930), s=800/(0.8*380)),
    }
    o = [f'<svg xmlns="http://www.w3.org/2000/svg" xmlns:xlink="http://www.w3.org/1999/xlink" width="{W}" height="{H}" viewBox="0 0 {W} {H}">',
         "<defs>", ink_filter("ink", (234, 242, 255)), texture("tex", 0.10, 7),
         '<radialGradient id="vig" cx="50%" cy="50%" r="75%"><stop offset="60%" stop-color="#000" stop-opacity="0"/><stop offset="100%" stop-color="#000" stop-opacity="0.35"/></radialGradient>',
         '<pattern id="grid" width="40" height="40" patternUnits="userSpaceOnUse"><path d="M40 0H0V40" fill="none" stroke="#ffffff" stroke-opacity="0.07" stroke-width="1"/></pattern>',
         f'<marker id="arr" viewBox="0 0 10 10" refX="10" refY="5" markerWidth="14" markerHeight="14" orient="auto-start-reverse"><path d="M0 1.5 L10 5 L0 8.5 Z" fill="{INK}"/></marker>',
         "</defs>", f'<rect width="{W}" height="{H}" fill="{BG}"/>', f'<rect width="{W}" height="{H}" fill="url(#grid)"/>']
    Ps = {}
    for name, v in views.items():
        x0, y0 = v["at"]; w, h = v["W"] * k, v["H"] * k
        o.append(f'<image x="{x0}" y="{y0}" width="{w:.0f}" height="{h:.0f}" href="{b64(v["img"])}" xlink:href="{b64(v["img"])}" filter="url(#ink)"/>')
        sc = v.get("s", s); P = make(v["cam"], v["W"], v["H"], sc)
        Ps[name] = (lambda P, x0, y0: (lambda p: (x0 + k * P(p)[0], y0 + k * P(p)[1])))(P, x0, y0)
    S, F, T = Ps["side"], Ps["front"], Ps["top"]
    X = lambda V, x: V((x, 0, 90))[0]          # side/top: x → image x
    Z = lambda V, z: V((0, 0, z))[1]           # side/front: z → image y
    FY = lambda y: F((0, y, 90))[0]            # front: y → image x
    TY = lambda y: T((0, y, 90))[1]            # top: y → image y

    # ---- Side view (A) ----
    g0 = Z(S, 0)
    o.append(f'<line x1="{X(S,-125):.0f}" y1="{g0:.0f}" x2="{X(S,95):.0f}" y2="{g0:.0f}" stroke="{INK}" stroke-width="2.2"/>')
    for xx in range(int(X(S,-125)), int(X(S,95)), 18):
        o.append(f'<line x1="{xx}" y1="{g0+2:.0f}" x2="{xx-12}" y2="{g0+14:.0f}" stroke="{INK}" stroke-width="1" opacity="0.6"/>')
    dim_h(o, X(S,-90), X(S,0), g0 + 55, g0 + 4, "90", INK, mono)                        # wheel axle ↔ skid
    dim_h(o, X(S,-110), X(S,78), g0 + 115, g0 + 4, "188", INK, mono)                     # overall length
    dim_v(o, g0, Z(S,100), X(S,-110) - 50, X(S,-110), "100", INK, mono)                  # top of the body
    dim_v(o, g0, Z(S,182.5), X(S,-110) - 115, X(S,-110), "182,5", INK, mono)             # overall height
    dim_v(o, g0, Z(S,117), X(S,78) + 50, X(S,78), "117", INK, mono)                      # eye centre
    dim_v(o, g0, Z(S,147), X(S,78) + 115, X(S,75), "147", INK, mono)                     # top of the head
    dim_h(o, X(S,20), X(S,75), Z(S,147) - 85, Z(S,147) - 10, "55", INK, mono)            # head depth
    wx, wy = S((0, 0, 32.5))
    centre(o, wx - 110, wy, wx + 110, wy, INK); centre(o, wx, wy - 110, wx, wy + 110, INK)
    dim_v(o, g0, wy, X(S,-29.9) - 30, X(S,-29.9), "32,5", INK, mono, size=22)              # axle height
    leader(o, wx + 0.707 * 29.9 * 2.8125, wy + 0.707 * 29.9 * 2.8125, wx + 135, wy + 125, "Ø 59,8", INK, mono)

    # ---- Front view (B) ----
    f0 = Z(F, 0)
    o.append(f'<line x1="{FY(-80):.0f}" y1="{f0:.0f}" x2="{FY(80):.0f}" y2="{f0:.0f}" stroke="{INK}" stroke-width="2.2"/>')
    dim_h(o, FY(-59), FY(59), f0 + 55, f0 + 4, "118", INK, mono)                         # outer track width
    dim_h(o, FY(33), FY(59), f0 + 55, f0 + 4, "", INK, mono)
    o.append(f'<text x="{(FY(33)+FY(59))/2:.0f}" y="{f0+92:.0f}" font-family="{mono}" font-size="22" fill="{INK}" text-anchor="middle">26</text>')
    dim_h(o, FY(-50), FY(50), Z(F,182.5) - 18, Z(F,147) - 10, "100", INK, mono)          # head width
    dim_h(o, FY(-68), FY(68), Z(F,182.5) - 78, Z(F,92.7) - 30, "136", INK, mono)         # whiskers
    dim_v(o, f0, Z(F,164.9), FY(-68) - 45, FY(-35), "164,9", INK, mono)                 # ear tip
    # Eyes: distance + diameter
    ey = Z(F, 117)
    for yy in (-24, 24):
        centre(o, FY(yy), ey - 60, FY(yy), ey + 60, INK); centre(o, FY(yy) - 60, ey, FY(yy) + 60, ey, INK)
    dim_h(o, FY(-24), FY(24), Z(F,140), ey - 4, "48", INK, mono, size=22)
    a = 16 * 0.707 * 2.8125
    leader(o, FY(24) + a, ey + a, FY(24) + 120, ey + 150, "Ø 32", INK, mono)
    # Ultrasonic transducers
    hy = Z(F, 83)
    dim_h(o, FY(-13), FY(13), Z(F,66), hy + 4, "26", INK, mono, size=22)

    # ---- Top view (C) ----
    dim_v(o, TY(55), TY(-55), X(T,-110) - 60, X(T,-108), "110", INK, mono)               # body width
    dim_v(o, TY(50), TY(-50), X(T,78) + 50, X(T,75), "100", INK, mono)                   # head width
    dim_v(o, TY(68), TY(-68), X(T,78) + 115, X(T,76.5), "136", INK, mono)                # whiskers
    dim_h(o, X(T,-108), X(T,12), TY(68) - 25, TY(55) - 4, "120", INK, mono)              # body length
    dim_h(o, X(T,20), X(T,75), TY(68) - 25, TY(50) - 4, "55", INK, mono)                 # head depth
    dim_h(o, X(T,-110), X(T,78), TY(-68) + 60, TY(-59) + 4, "188", INK, mono)           # overall length
    centre(o, X(T,-125), TY(0), X(T,92), TY(0), INK)

    # ---- Labels ----
    lab = lambda x, y, t: o.append(f'<text x="{x}" y="{y}" font-family="{font}" font-size="34" fill="{INK}" letter-spacing="5">{t}</text>')
    lab(200, 160, "SEITENANSICHT  (A)"); lab(1160, 160, "VORDERANSICHT  (B)"); lab(200, 930, "DRAUFSICHT  (C)"); lab(1160, 950, "ISOMETRIE  (D)")
    notes = ["ANMERKUNGEN:", "1. Alle Maße in mm, zusammengebaut.", "2. Höhen ab Boden, Längen ab Schwanz.",
             "3. Schnurrhaare nicht biegen.", "4. Vor Inbetriebnahme streicheln.",
             "5. Schwanzwinkel nach Laune (SG90).", "6. Gezeichnet aus SolidCraft, Linien handverlesen."]
    for i, n in enumerate(notes):
        o.append(f'<text x="1900" y="{150+i*44}" font-family="{mono}" font-size="{26 if i else 30}" fill="{INK}">{n}</text>')
    o.append(f'<g transform="translate(2200,640) rotate(-12)"><rect x="-160" y="-55" width="320" height="110" rx="12" fill="none" stroke="{STAMP}" stroke-width="5" opacity="0.8"/>'
             f'<text x="0" y="-8" font-family="{font}" font-size="44" fill="{STAMP}" text-anchor="middle" opacity="0.85" letter-spacing="4">GENEHMIGT</text>'
             f'<text x="0" y="34" font-family="{mono}" font-size="24" fill="{STAMP}" text-anchor="middle" opacity="0.85">miau · 09.12.2026</text></g>')
    o.append(title_block(1720, H - 400, 800, INK, font, mono, "2 VON 2", "KITTYBOT", "DREITAFELPROJEKTION", "nach Augenmaß"))
    o.append(frame(W, H, INK, font))
    o.append(f'<rect width="{W}" height="{H}" filter="url(#tex)"/>')
    o.append(f'<rect width="{W}" height="{H}" fill="url(#vig)"/>')
    o.append("</svg>")
    open("kittybot_drawing_De.svg", "w").write("\n".join(o))

sheet1(); sheet2(); print("ok")
