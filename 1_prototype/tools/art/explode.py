import json, sys
MOVES = {
 "Gleitkufe": [-20,0,-115], "Pfoten": [25,0,-35],
 "Motorhalter_L": [0,0,30], "Motorhalter_R": [0,0,30],
 "Ref_Motor_L": [0,40,30], "Ref_Motor_R": [0,-40,30],
 "Ref_Rad_L": [0,85,30], "Ref_Rad_R": [0,-85,30],
 "Akkuhalter": [0,0,45], "Ref_Akku": [0,0,80],
 "Saeule_1": [0,0,105], "Saeule_2": [0,0,105], "Saeule_3": [0,0,105], "Saeule_4": [0,0,105],
 "Deck": [0,0,145], "Ref_UNO": [0,0,180], "Hals": [0,0,170],
 "Rumpf": [0,0,250], "Schwanzhalter": [0,0,280], "Servo_Dummy": [0,0,310], "Schwanz": [0,0,345],
 "Kopf": [120,0,200], "Rueckdeckel": [15,0,200], "Ringklemme_L": [50,0,200], "Ringklemme_R": [50,0,200],
 "HC_Klemme": [50,0,200], "Linse_L": [160,0,200], "Linse_R": [160,0,200], "Nase": [185,0,200],
 "Schnurrhaar_L": [175,25,200], "Schnurrhaar_R": [175,-25,200], "Ohr_L": [120,0,255], "Ohr_R": [120,0,255],
}
BODIES = list(MOVES) + ["Bodenplatte"]
def cmds(white=False, markers=None):
    c = [{"command": "solid.move", "params": {"bodies": [b], "translate": t, "name": "E_" + b}} for b, t in MOVES.items()]
    if white:
        c.append({"command": "appearance.assign", "params": {"bodies": BODIES, "color": "#ffffff"}})
    show = list(BODIES)
    for i, (p, col) in enumerate(markers or []):
        n = f"M{i}"
        c.append({"command": "solid.sphere", "params": {"center": p, "radius": 4, "operation": "new_body", "body_name": n, "name": n}})
        c.append({"command": "appearance.assign", "params": {"bodies": [n], "color": col}})
        show.append(n)
    c.append({"command": "browser.visibility", "params": {"visible": True, "isolate": True, "items": show}})
    return {"commands": c}
if __name__ == "__main__":
    json.dump(cmds(), open("exp_color.json", "w"))
    json.dump(cmds(white=True), open("exp_white.json", "w"))
    json.dump({"commands": [
        {"command": "appearance.assign", "params": {"bodies": BODIES, "color": "#ffffff"}},
        {"command": "browser.visibility", "params": {"visible": True, "isolate": True, "items": BODIES}}]}, open("asm_white.json", "w"))
    json.dump({"commands": [
        {"command": "browser.visibility", "params": {"visible": True, "isolate": True, "items": BODIES}}]}, open("asm_color.json", "w"))
