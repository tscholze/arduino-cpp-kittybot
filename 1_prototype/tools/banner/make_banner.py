import base64, sys
ART = sys.argv[-1].rstrip("/") + "/"  # folder with the rendered art (tools/build/art)
def uri(p): return "data:image/png;base64," + base64.b64encode(open(p, "rb").read()).decode()
def crop(src, sw, sh, x0, y0, x1, y1, w, h):
    # fit the crop (x0,y0)-(x1,y1) of the sw×sh image into a w×h area (cover)
    s = max(w / (x1 - x0), h / (y1 - y0))
    cx, cy = (x0 + x1) / 2 * s, (y0 + y1) / 2 * s
    return f"background-image:url({uri(src)});background-size:{sw*s:.1f}px {sh*s:.1f}px;background-position:{w/2-cx:.1f}px {h/2-cy:.1f}px;width:{w}px;height:{h}px"
lang = sys.argv[1]
T = {
 "en": dict(pill="PROTOTYPE 0 · v0.1", tag="A tiny 3D-printed robot cat that roams your floor,<br>dodges obstacles, blinks its glowing eyes and wags its tail.",
            chips=["Arduino UNO", "NeoPixel eyes", "ultrasonic snout", "A1 mini · no supports"],
            c1="hi, I'm KittyBot!", c2="my insides", c3="my blueprint"),
 "de": dict(pill="PROTOTYP 0 · v0.1", tag="Eine kleine Roboterkatze aus dem 3D-Drucker, die herumstreunt,<br>ausweicht, mit Leuchtaugen blinzelt und mit dem Schwanz wedelt.",
            chips=["Arduino UNO", "NeoPixel-Augen", "Ultraschall-Schnauze", "A1 mini · ohne Stützen"],
            c1="Hallo, ich bin KittyBot!", c2="Innenleben", c3="mein Bauplan"),
}[lang]
drawing = ART + ("kittybot_drawing.png" if lang == "en" else "kittybot_drawing_De.png")
card3 = crop(drawing, 2600, 1900, 1230, 190, 1760, 900, 190, 244)
card2 = crop(ART + "exp_color.png", 1500, 1700, 300, 20, 1320, 1600, 190, 244)
card1 = crop(ART + "hero_34.png", 1200, 1200, 230, 190, 1010, 980, 270, 280)
chips = "".join(f'<span class="chip">{c}</span>' for c in T["chips"])
html = f'''<!DOCTYPE html><html><head><meta charset="utf-8"><style>
html,body{{margin:0;padding:0;background:transparent}}
.b{{position:relative;width:1600px;height:560px;overflow:hidden;border-radius:28px;
  background:radial-gradient(ellipse at 30% 40%,#2160a8 0%,#1b4b8a 55%,#123766 100%)}}
.grid{{position:absolute;inset:0;background-image:linear-gradient(rgba(255,255,255,.07) 1px,transparent 1px),linear-gradient(90deg,rgba(255,255,255,.07) 1px,transparent 1px);background-size:40px 40px}}
.grid2{{position:absolute;inset:0;background-image:linear-gradient(rgba(255,255,255,.035) 1px,transparent 1px),linear-gradient(90deg,rgba(255,255,255,.035) 1px,transparent 1px);background-size:8px 8px}}
.frame{{position:absolute;inset:18px;border:2px solid rgba(234,242,255,.45);border-radius:16px}}
.txt{{position:absolute;left:84px;top:84px;width:780px;color:#eaf2ff;font-family:"Avenir Next","Helvetica Neue",sans-serif}}
.pill{{display:inline-block;background:#e98a3a;color:#1d2b44;font-weight:800;letter-spacing:3px;font-size:17px;padding:8px 18px;border-radius:999px}}
h1{{font-family:"Arial Rounded MT Bold","Avenir Next",sans-serif;font-size:132px;line-height:1;margin:22px 0 30px;color:#fff;letter-spacing:1px;text-shadow:0 6px 0 rgba(0,0,0,.18)}}
h1 span{{color:#f2a35a}}
.tag{{font-size:25px;line-height:1.45;color:#d9e6fb;font-weight:500}}
.chips{{margin-top:28px;display:flex;gap:10px;flex-wrap:nowrap}}
.chip{{white-space:nowrap;font-size:16px;font-weight:600;color:#eaf2ff;border:2px solid rgba(234,242,255,.6);border-radius:999px;padding:7px 16px}}
.card{{position:absolute;background:#fbf8f1;padding:12px 12px 0;border-radius:6px;box-shadow:0 18px 40px rgba(0,0,0,.35),0 2px 6px rgba(0,0,0,.25)}}
.card .ph{{border-radius:3px;background-repeat:no-repeat}}
.card p{{margin:0;padding:10px 4px 14px;text-align:center;font-family:"Bradley Hand","Noteworthy","Chalkboard SE",cursive;font-size:24px;font-weight:700;color:#3a3f4c}}
.tape{{position:absolute;width:96px;height:30px;background:rgba(242,163,90,.75);top:-14px;left:50%;margin-left:-48px;transform:rotate(-4deg);border-radius:2px}}
</style></head><body><div class="b"><div class="grid2"></div><div class="grid"></div><div class="frame"></div>
<div class="txt"><span class="pill">{T["pill"]}</span><h1>Kitty<span>Bot</span></h1><div class="tag">{T["tag"]}</div><div class="chips">{chips}</div></div>
<div class="card" style="left:846px;top:150px;transform:rotate(-7deg)"><div class="ph" style="{card3}"></div><p>{T["c3"]}</p></div>
<div class="card" style="left:1352px;top:140px;transform:rotate(6deg)"><div class="ph" style="{card2}"></div><p>{T["c2"]}</p></div>
<div class="card" style="left:1072px;top:86px;transform:rotate(-2deg)"><div class="tape"></div><div class="ph" style="{card1}"></div><p>{T["c1"]}</p></div>
</div></body></html>'''
open(f"banner_{lang}.html", "w").write(html)
