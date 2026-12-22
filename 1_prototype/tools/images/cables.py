"""Extends arrows.py: cables as coloured tubes (cylinders + spheres), connectors as boxes."""
import json, math, os, sys
sys.argv = [sys.argv[0], sys.argv[1]]
OUT = sys.argv[1]
import importlib.util
spec = importlib.util.spec_from_file_location("arrows_mod", os.path.join(os.path.dirname(__file__), "arrows.py"))
src = open(os.path.join(os.path.dirname(__file__), "arrows.py")).read().split("for name, spec in IMAGES.items():")[0]
ns = {"__file__": "arrows.py"}
sys_argv_backup = sys.argv
exec(src, ns)
IMAGES, build = ns["IMAGES"], ns["build"]

COL = {
    "vcc": "#e8202a",   # 5 V red
    "gnd": "#1d1d1d",   # GND black
    "motor": "#8a2be2", # motor violet
    "head": "#00a8e0",  # head bundle cyan
    "servo": "#ff3fa4", # servo pink
    "usb": "#2b2b2b",   # USB grey
    "plug": "#f4f4f4",
    "usbplug": "#8c8c8c",  # connector white
}
R = {"vcc": 1.4, "gnd": 1.4, "motor": 1.4, "head": 2.4, "servo": 1.5, "usb": 2.6}


def sub(a, b):
    return [a[i] - b[i] for i in range(3)]


def norm(v):
    l = math.sqrt(sum(x * x for x in v))
    return [x / l for x in v], l


def off(pts, o):
    return [[p[i] + o[i] for i in range(3)] for p in pts]


# Cables per picture: (colour, points); connectors: (corner, size)
def pair(pts, o=(0, 3.0, 0), a="vcc", b="gnd"):
    return [(a, pts), (b, off(pts, o))]


def motor_pair(pts, o=(3.0, 0, 0)):
    return [("motor", pts), ("motor", off(pts, o))]


def plug(c, size=(6, 8, 10)):
    return ([c[0] - size[0] / 2, c[1] - size[1] / 2, c[2] - size[2] / 2], size)


# ---- lower level: motor and battery wires with their connector half ----
def lower(dz=0.0, mdz=0.0, bat_dz=0.0, plug_z=60.0, bat_plug_z=None):
    bpz = plug_z if bat_plug_z is None else bat_plug_z
    w, p = [], []
    for s in (1, -1):
        y = 21.4 * s
        xw = -37 if s == 1 else -31
        pts = [[-59.5, y, 32.5 + mdz], [-62.5, y, 34 + mdz], [-62.5, y, 46 + mdz], [-56, y * 0.6, 46.5 + mdz],
               [xw, 0, 46.5 + mdz], [xw, 0, plug_z - 5]]
        w += motor_pair(pts, (2.8, 0, 0))
        p.append(plug([xw + 1.4, 0, plug_z]))
    bz = 45 + bat_dz
    pts = [[-75, 40, bz], [-75, 40, bz + 4], [-70, 40, bz + 8], [-70, 40, bpz - 5]]
    w += pair(pts, (3.0, 0, 0))
    p.append(plug([-68.5, 40, bpz]))
    return w, p


# ---- upper level: terminals on the motor shield ----
def upper(dz, plug_z):
    w, p = [], []
    for s, y0 in ((1, 2.5), (-1, -2.5)):
        # M3 (s=+1) and M4 terminal on the +Y edge of the shield
        x0 = -66 if s == 1 else -76
        xw = -37 if s == 1 else -31
        pts = [[x0, 19, 88 + dz], [x0, 25, 88 + dz], [x0, 25, 54 + dz], [xw, 5, 53 + dz],
               [xw, 0, 52 + dz], [xw, 0, plug_z + 5]]
        w += motor_pair(pts, (2.8, 0, 0))
        p.append(plug([xw + 1.4, 0, plug_z]))
    # EXT_PWR at the front USB end, across the deck to the battery slot
    pts = [[-50, -40, 88 + dz], [-38, -40, 86 + dz], [-38, -40, 53 + dz], [-38, 28, 53 + dz],
           [-70, 40, 53 + dz], [-70, 40, plug_z + 5]]
    w += pair(pts, (3.0, 0, 0))
    p.append(plug([-68.5, 40, plug_z]))
    return w, p


def head_bundle(dz):
    # head (neck) → deck slot → backwards under the deck → slot in front of the UNO → analog/power header
    return [("head", [[28, 0, 70 + dz], [28, 0, 47], [20, 0, 42], [-24.5, 0, 42], [-24.5, 0, 58],
                      [-38, 4, 66], [-43, 6, 86]])]


CABLES = {
    "02_motors": dict(wires=[("motor", [[-59.5, s * (21.4 + 22), 32.5], [-75, s * (21.4 + 22), 32.5], [-85, s * (25 + 22), 36]]) for s in (1, -1)]
                      + [("motor", [[-59.5, s * (21.4 + 22) + 0, 34.4], [-75, s * (21.4 + 22), 34.4], [-85, s * (25 + 22), 38.4]]) for s in (1, -1)],
                      plugs=[]),
    "05_battery": dict(**dict(zip(("wires", "plugs"), (lambda w, p: (w, p))(*lower(bat_dz=65, plug_z=62, bat_plug_z=132))))),
    "07_head_inside": dict(
        wires=[("head", [[64, 22, 106], [50, 20, 104], [42, 6, 90], [30, 0, 68], [28, 0, 63], [28, 0, 40]]),
               ("head", [[62, 0, 80], [48, 2, 76], [36, 1, 70], [29, 0, 64]]),
               ("head", [[64, 20, 108], [52, 12, 110], [52, -12, 110], [64, -20, 108]])],
        plugs=[]),
    "09_head_mount": dict(wires=[("head", [[58, 0, 130], [38, 0, 120], [28, 0, 110], [28, 0, 47], [20, 0, 42], [-15, 0, 42]])], plugs=[]),
    "11_body_shell": None,
    "12_joining": None,
    "13_wheels": dict(
        wires=[("usb", [[-80, -57, 34], [-80, -66, 36], [-80, -70, 48], [-80, -68, 60], [-79, -63, 64]])],
        plugs=[], usbplugs=[([-85, -57, 30], (10, 7.5, 8)), ([-84, -63, 59], (10, 11, 10))]),
}
# Picture 11: head bundle, servo, connecting wires with connectors below the deck
w, p = upper(0, 30)
CABLES["11_body_shell"] = dict(
    wires=head_bundle(0) + w + [("servo", [[-92, -6, 100 + 85 + 2], [-92, -6, 96], [-88, -34, 92], [-88, -38, 89]])],
    plugs=p)
CABLES["11_wiring"] = dict(wires=CABLES["11_body_shell"]["wires"][:-1]
                           + [("servo", [[-92, -6, 100], [-92, -6, 96], [-88, -34, 92], [-88, -38, 89]])],
                           plugs=p, show=["Deck", "Saeule_1", "Saeule_2", "Saeule_3", "Saeule_4", "Ref_UNO", "Hals"])
# Picture 12: upper part +70, connectors hang down; motor/battery wires with their counterparts below
wu, pu = upper(70, 100)
wl, pl = lower(plug_z=62)
CABLES["12_joining"] = dict(wires=wu + wl, plugs=pu + pl)


def cable_cmds(spec, tag):
    cmds, by_col = [], {}
    k = 0
    for col, pts in spec["wires"]:
        r = R[col]
        names = by_col.setdefault(col, [])
        for i in range(len(pts) - 1):
            d, L = norm(sub(pts[i + 1], pts[i]))
            n = f"K{tag}{k:03d}"; k += 1
            cmds.append({"command": "solid.cylinder", "params": {"base": pts[i], "axis": d, "radius": r, "height": round(L, 3), "operation": "new_body", "body_name": n, "name": n}})
            names.append(n)
        for q in pts[1:-1]:
            n = f"K{tag}{k:03d}"; k += 1
            cmds.append({"command": "solid.sphere", "params": {"center": q, "radius": r, "operation": "new_body", "body_name": n, "name": n}})
            names.append(n)
    for c, s in spec["plugs"]:
        n = f"K{tag}{k:03d}"; k += 1
        cmds.append({"command": "solid.box", "params": {"corner": c, "length": s[0], "width": s[1], "height": s[2], "operation": "new_body", "body_name": n, "name": n}})
        by_col.setdefault("plug", []).append(n)
    for c, sz in spec.get("usbplugs", []):
        n = f"K{tag}{k:03d}"; k += 1
        cmds.append({"command": "solid.box", "params": {"corner": c, "length": sz[0], "width": sz[1], "height": sz[2], "operation": "new_body", "body_name": n, "name": n}})
        by_col.setdefault("usbplug", []).append(n)
    for col, names in by_col.items():
        cmds.append({"command": "appearance.assign", "params": {"bodies": names, "color": COL[col]}})
    return cmds, [n for v in by_col.values() for n in v]


ALL = ["Bodenplatte", "Motorhalter_L", "Motorhalter_R", "Saeule_1", "Saeule_2", "Saeule_3", "Saeule_4", "Akkuhalter",
       "Deck", "Ref_Motor_L", "Ref_Motor_R", "Ref_Rad_L", "Ref_Rad_R", "Ref_Akku", "Ref_UNO", "Kopf", "Linse_L",
       "Ringklemme_L", "HC_Klemme", "Nase", "Hals", "Rueckdeckel", "Ohr_L", "Linse_R", "Ringklemme_R", "Ohr_R",
       "Schnurrhaar_L", "Schnurrhaar_R", "Rumpf", "Schwanzhalter", "Servo_Dummy", "Schwanz", "Pfoten", "Gleitkufe"]

for name, cs in CABLES.items():
    if name in IMAGES:
        cmds = build(name, IMAGES[name])
        vis = cmds.pop()  # browser.visibility comes last
    else:
        cmds, vis = [], {"command": "browser.visibility", "params": {"visible": True, "isolate": True, "items": list(cs.get("show", ALL))}}
    cc, made = cable_cmds(cs, name[:2])
    cmds += cc
    vis["params"]["items"] = vis["params"]["items"] + made
    cmds.append(vis)
    with open(os.path.join(OUT, f"cab_{name}.json"), "w") as f:
        json.dump({"commands": cmds}, f, indent=1)
    print(name, len(made), "cable parts")
