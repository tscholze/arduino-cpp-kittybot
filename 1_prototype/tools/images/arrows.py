"""Writes one SolidCraft batch file per build-guide picture: exploded moves, red screws
(head + shank), nuts, and a guide line with an arrowhead into the target hole."""
import json, math, os, sys

OUT = sys.argv[1]
RED = "#d62828"

UP, DOWN = (0, 0, 1), (0, 0, -1)
PX, NX, PY, NY = (1, 0, 0), (-1, 0, 0), (0, 1, 0), (0, -1, 0)

SCREW = {  # shank radius, head radius, head height
    "M3": (1.5, 2.85, 1.65),
    "M2": (1.0, 2.0, 1.3),
}

CHASSIS = ["Bodenplatte", "Motorhalter_L", "Motorhalter_R", "Ref_Motor_L", "Ref_Motor_R"]
UPPER = ["Deck", "Saeule_1", "Saeule_2", "Saeule_3", "Saeule_4", "Ref_UNO", "Hals", "Kopf",
         "Linse_L", "Linse_R", "Ringklemme_L", "Ringklemme_R", "HC_Klemme", "Nase",
         "Schnurrhaar_L", "Schnurrhaar_R", "Rueckdeckel", "Ohr_L", "Ohr_R", "Rumpf",
         "Schwanzhalter", "Servo_Dummy", "Schwanz"]
HEAD = ["Kopf", "Linse_L", "Linse_R", "Ringklemme_L", "Ringklemme_R", "HC_Klemme", "Nase",
        "Schnurrhaar_L", "Schnurrhaar_R"]


def add(a, b, k=1.0):
    return [round(a[i] + k * b[i], 4) for i in range(3)]


def screw(tip, d, length, kind, target):
    return dict(tip=tip, d=d, L=length, kind=kind, T=target)


IMAGES = {
    "02_motors": dict(
        moves=[(["Ref_Motor_L"], [0, 22, 0]), (["Ref_Motor_R"], [0, -22, 0])],
        show=["Motorhalter_L", "Motorhalter_R", "Ref_Motor_L", "Ref_Motor_R"],
        screws=[screw([-20, 58.8, z], NY, 25, "M3", [-20, 4.4, z]) for z in (41.25, 23.75)]
        + [screw([-20, -58.8, z], PY, 25, "M3", [-20, -4.4, z]) for z in (41.25, 23.75)],
        nuts=[([-20, 4.4, z], NY) for z in (41.25, 23.75)] + [([-20, -4.4, z], PY) for z in (41.25, 23.75)],
    ),
    "03_motor_mounts": dict(
        moves=[(["Motorhalter_L", "Motorhalter_R", "Ref_Motor_L", "Ref_Motor_R"], [0, 0, 35])],
        show=CHASSIS,
        screws=[screw([x, y, 8], UP, 8, "M3", [x, y, 53]) for x in (-30, 10) for y in (5, -5)],
    ),
    "04_skid": dict(
        moves=[(["Gleitkufe", "Pfoten"], [0, 0, -35])],
        show=CHASSIS + ["Gleitkufe", "Pfoten"],
        screws=[screw([-90, y, 24], DOWN, 8, "M3", [-90, y, -21]) for y in (15, -15)]
        + [screw([x, y, 24], DOWN, 8, "M3", [x, y, -21]) for x in (20, 30) for y in (5, -5)],
    ),
    "05_battery": dict(
        moves=[(["Akkuhalter"], [0, 0, 30]), (["Ref_Akku"], [0, 0, 65])],
        show=CHASSIS + ["Akkuhalter", "Gleitkufe", "Pfoten", "Ref_Akku"],
        screws=[screw([x, y, 8], UP, 8, "M3", [x, y, 48]) for x, y in ((-60, 45), (-60, -45))]
        + [screw([x, y, 118], DOWN, 6, "M3", [x, y, 54]) for x in (-68.5, -91.5) for y in (46.5, -46.5)],
    ),
    "06_deck": dict(
        moves=[(["Saeule_1", "Saeule_2", "Saeule_3", "Saeule_4"], [0, 0, -30]), (["Ref_UNO"], [0, 0, 40]), (["Hals"], [0, 0, 30])],
        show=["Deck", "Saeule_1", "Saeule_2", "Saeule_3", "Saeule_4", "Ref_UNO", "Hals"],
        screws=[screw([x, y, 58], DOWN, 8, "M3", [x, y, 18]) for x, y in ((30, 15), (30, -15), (-100, 15), (-100, -15))]
        + [screw([x, y, 136], DOWN, 6, "M3", [x, y, 58]) for x, y in ((-44.24, -32.03), (-92.5, -30.76), (-49.32, 20.04), (-77.26, 20.04))]
        + [screw([20, y, 42], UP, 8, "M3", [20, y, 82]) for y in (15, -15)],
    ),
    "07_head_inside": dict(
        moves=[(["Linse_L", "Linse_R"], [-62, 0, 0]), (["Ringklemme_L", "Ringklemme_R", "HC_Klemme"], [-95, 0, 0]),
               (["Nase"], [30, 0, 0]), (["Schnurrhaar_L", "Schnurrhaar_R"], [25, 0, 0])],
        show=HEAD,
        screws=[screw([-37.9, y, 117], PX, 8, "M3", [68.4, y, 117]) for y in (3, 45, -3, -45)]
        + [screw([-36.5, y, 83], PX, 8, "M3", [67, y, 83]) for y in (27, -27)],
    ),
    "08_head_front": dict(
        moves=[(["Linse_L", "Linse_R"], [-62, 0, 0]), (["Ringklemme_L", "Ringklemme_R", "HC_Klemme"], [-95, 0, 0]),
               (["Nase"], [30, 0, 0]), (["Schnurrhaar_L", "Schnurrhaar_R"], [25, 0, 0])],
        show=HEAD,
        screws=[screw([107.5, y, 85], NX, 8, "M3", [75, y, 85]) for y in (40, -40)],
    ),
    "09_head_mount": dict(
        moves=[(HEAD, [0, 0, 50]), (["Rueckdeckel"], [-50, 0, 50]), (["Ohr_L", "Ohr_R"], [0, 0, 95])],
        show=["Deck", "Saeule_1", "Saeule_2", "Saeule_3", "Saeule_4", "Ref_UNO", "Hals"] + HEAD + ["Rueckdeckel", "Ohr_L", "Ohr_R"],
        screws=[screw([x, y, 118.4], DOWN, 8, "M3", [x, y, 62]) for x in (25, 35) for y in (12, -12)]
        + [screw([-36, y, z], PX, 8, "M3", [24, y, z]) for y, z in ((32, 120), (-32, 120), (44, 185), (-44, 185))],
    ),
    "10_tail": dict(
        moves=[(["Schwanzhalter"], [0, 0, 20]), (["Servo_Dummy"], [0, 0, 50]), (["Schwanz"], [0, 0, 80])],
        show=["Rumpf", "Schwanzhalter", "Servo_Dummy", "Schwanz"],
        screws=[screw([-92, y, 130], DOWN, 10, "M3", [-92, y, 100]) for y in (16.5, -27.5)]
        + [screw([-92, y, 177], DOWN, 8, "M2", [-92, y, 139]) for y in (8.4, -19.4)]
        + [screw([-92, 0, 245], DOWN, 10, "M2", [-92, 0, 212])],
    ),
    "11_body_shell": dict(
        moves=[(["Rumpf", "Schwanzhalter", "Servo_Dummy", "Schwanz"], [0, 0, 85])],
        show=UPPER,
        screws=[screw([x, y, 42], UP, 8, "M3", [x, y, 137]) for x, y in ((-100, 25), (-100, -25), (0, 15), (0, -15))],
    ),
    "12_joining": dict(
        moves=[(UPPER, [0, 0, 70])],
        show=CHASSIS + ["Akkuhalter", "Gleitkufe", "Pfoten", "Ref_Akku"] + UPPER,
        screws=[screw([x, y, 8], UP, 8, "M3", [x, y, 88]) for x, y in ((30, 15), (30, -15), (-100, 15), (-100, -15))],
    ),
}


def build(name, spec):
    cmds = []
    for i, (bodies, t) in enumerate(spec["moves"]):
        cmds.append({"command": "solid.move", "params": {"bodies": bodies, "translate": t, "name": f"X{i+1}"}})
    made = []
    for i, s in enumerate(spec["screws"]):
        r, hr, hh = SCREW[s["kind"]]
        d, tip, L = s["d"], s["tip"], s["L"]
        p = f"Z{i:02d}"
        shank0 = add(tip, d, -L)
        head0 = add(tip, d, -(L + hh))
        cmds.append({"command": "solid.cylinder", "params": {"base": shank0, "axis": list(d), "radius": r, "height": L, "operation": "new_body", "body_name": p + "s", "name": p + "s"}})
        cmds.append({"command": "solid.cylinder", "params": {"base": head0, "axis": list(d), "radius": hr, "height": hh, "operation": "new_body", "body_name": p + "k", "name": p + "k"}})
        made += [p + "s", p + "k"]
        dist = sum((s["T"][k] - tip[k]) * d[k] for k in range(3))
        cone_h = 5.0
        if dist - cone_h > 1:
            cmds.append({"command": "solid.cylinder", "params": {"base": tip, "axis": list(d), "radius": 0.4, "height": round(dist - cone_h, 3), "operation": "new_body", "body_name": p + "l", "name": p + "l"}})
            made.append(p + "l")
        cmds.append({"command": "solid.cone", "params": {"base": add(s["T"], d, -cone_h), "axis": list(d), "radius": 1.6, "height": cone_h, "operation": "new_body", "body_name": p + "a", "name": p + "a"}})
        made.append(p + "a")
    for j, (c, d) in enumerate(spec.get("nuts", [])):
        n = f"N{j:02d}"
        # plane through c, perpendicular to d; hexagon 5.5 AF, 2.4 thick, along d
        xd = [1, 0, 0]
        yd = [0, 1, 0] if d[2] != 0 else [0, 0, 1]
        cmds.append({"command": "sketch.create", "params": {"plane": {"origin": c, "x_dir": xd, "y_dir": yd}, "name": n + "_sk"}})
        cmds.append({"command": "sketch.polygon.circumscribed", "params": {"center": [0, 0], "radius": 2.75, "sides": 6, "angle": 0}})
        cmds.append({"command": "sketch.circle.center", "params": {"center": [0, 0], "radius": 1.5}})
        cmds.append({"command": "sketch.finish", "params": {}})
        # normal of x × z = -y; d = -y → positive, d = +y → negative
        direction = ("positive" if d[2] > 0 else "negative") if d[2] != 0 else ("positive" if d[1] < 0 else "negative")
        cmds.append({"command": "solid.extrude", "params": {"sketch": n + "_sk", "distance": 2.4, "direction": direction, "operation": "new_body", "body_name": n, "name": n}})
        made.append(n)
    cmds.append({"command": "appearance.assign", "params": {"bodies": made, "color": RED}})
    cmds.append({"command": "browser.visibility", "params": {"visible": True, "isolate": True, "items": spec["show"] + made}})
    return cmds


for name, spec in IMAGES.items():
    with open(os.path.join(OUT, f"arr_{name}.json"), "w") as f:
        json.dump({"commands": build(name, spec)}, f, indent=1)
    print(name, len(spec["screws"]), "screws")
