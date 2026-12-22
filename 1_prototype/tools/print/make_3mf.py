"""Builds the Bambu Studio 3MF: all STLs packed onto plates, one colour per plate.

Usage: make_3mf.py STL_DIR TEMPLATE.3mf OUT.3mf
The template only provides the printer/filament settings; v0.1's kittybot_plates.3mf works.
"""
import json, math, os, struct, sys, uuid, zipfile, datetime

if len(sys.argv) != 4:
    sys.exit(__doc__)
STL, TEMPLATE, OUT = sys.argv[1:]
with zipfile.ZipFile(TEMPLATE) as z:
    cfg = json.loads(z.read('Metadata/project_settings.config'))
    content_types = z.read('[Content_Types].xml').decode()

BED = 180.0                 # A1 mini
USE = 165.0                 # agreed print area
GAP = 5.0                   # gap between parts
STRIDE = BED * 1.2          # Bambu: plate pitch = width * (1 + 1/5)

# Filament slots: (name, colour)
FIL = [('Gray', '#8E9089'), ('Orange', '#FF6A13'), ('White', '#FFFFFF'), ('Pink', '#F55A74')]

# File, quantity, filament slot (1-based)
PARTS = [
    ('01_base_plate', 1, 1), ('02_motor_mount_left', 1, 1), ('02_motor_mount_right', 1, 1),
    ('03_skid', 1, 1), ('04_battery_holder', 1, 1), ('05_pillar_x4', 4, 1),
    ('06_electronics_deck', 1, 1), ('09_neck', 1, 1), ('11_ring_clamp_x2', 2, 1),
    ('12_hcsr04_clamp', 1, 1), ('17_tail_mount', 1, 1), ('18_servo_dummy', 1, 1),
    ('07_head', 1, 2), ('08_head_back_cover', 1, 2), ('13_ear_left', 1, 2),
    ('13_ear_right', 1, 2), ('16_body_shell', 1, 2), ('19_tail', 1, 2),
    ('10_eye_lens_x2', 2, 3), ('14_whisker_x2', 2, 3), ('20_paws', 1, 3),
    ('15_nose', 1, 4),
]


def load_stl(path):
    data = open(path, 'rb').read()
    n = struct.unpack_from('<I', data, 80)[0]
    verts, idx, tris = [], {}, []
    for i in range(n):
        v = struct.unpack_from('<9f', data, 84 + i * 50 + 12)
        t = []
        for j in range(3):
            p = (v[3 * j], v[3 * j + 1], v[3 * j + 2])
            k = (round(p[0], 5), round(p[1], 5), round(p[2], 5))
            if k not in idx:
                idx[k] = len(verts)
                verts.append(p)
            t.append(idx[k])
        if len(set(t)) == 3:
            tris.append(t)
    lo = [min(p[j] for p in verts) for j in range(3)]
    hi = [max(p[j] for p in verts) for j in range(3)]
    return verts, tris, lo, hi


# ---------- MaxRects packer (tries several heuristics, 90° rotation allowed) ----------
class Bin:
    def __init__(self, w, h):
        self.free = [(0.0, 0.0, w, h)]
        self.used = []

    def find(self, w, h, mode=0):
        best = None
        for (fx, fy, fw, fh) in self.free:
            for rot, (iw, ih) in ((False, (w, h)), (True, (h, w))):
                if iw <= fw + 1e-6 and ih <= fh + 1e-6:
                    if mode == 0: score = (min(fw - iw, fh - ih), max(fw - iw, fh - ih))
                    elif mode == 1: score = (fw * fh - iw * ih, min(fw - iw, fh - ih))
                    elif mode == 2: score = (max(fw - iw, fh - ih), min(fw - iw, fh - ih))
                    else: score = (fy + ih, fx)
                    if best is None or score < best[0]:
                        best = (score, fx, fy, iw, ih, rot)
        return best

    def place(self, x, y, w, h):
        r = (x, y, w, h)
        new = []
        for f in self.free:
            fx, fy, fw, fh = f
            if x >= fx + fw or x + w <= fx or y >= fy + fh or y + h <= fy:
                new.append(f)
                continue
            if x > fx: new.append((fx, fy, x - fx, fh))
            if x + w < fx + fw: new.append((x + w, fy, fx + fw - x - w, fh))
            if y > fy: new.append((fx, fy, fw, y - fy))
            if y + h < fy + fh: new.append((fx, y + h, fw, fy + fh - y - h))
        # drop rectangles contained in others
        self.free = [a for i, a in enumerate(new) if not any(
            j != i and a[0] >= b[0] - 1e-9 and a[1] >= b[1] - 1e-9 and
            a[0] + a[2] <= b[0] + b[2] + 1e-9 and a[1] + a[3] <= b[1] + b[3] + 1e-9 and
            (a != b or j < i) for j, b in enumerate(new))]
        self.used.append(r)


# ---------- Load meshes ----------
objs = []   # one object per file (possibly several instances)
for name, count, fil in PARTS:
    v, t, lo, hi = load_stl(os.path.join(STL, name + '.stl'))
    c = [(lo[j] + hi[j]) / 2 for j in range(3)]
    objs.append(dict(name=name, count=count, fil=fil, verts=[(p[0] - c[0], p[1] - c[1], p[2] - c[2]) for p in v],
                     tris=t, size=[hi[j] - lo[j] for j in range(3)], inst=[]))

# ---------- Pack per colour ----------
plates = []   # dict(fil, items=[(obj, inst_index, x, y, w, h, rot)])
for fil in range(1, len(FIL) + 1):
    items = [(o, k) for o in objs if o['fil'] == fil for k in range(o['count'])]
    orders = [lambda it: -it[0]['size'][0] * it[0]['size'][1],
              lambda it: -max(it[0]['size'][:2]),
              lambda it: -(it[0]['size'][0] + it[0]['size'][1]),
              lambda it: -min(it[0]['size'][:2])]
    best = None
    for order in orders:
        for mode in range(4):
            seq = sorted(items, key=order)
            bins = []
            for o, k in seq:
                w, h = o['size'][0] + GAP, o['size'][1] + GAP
                for b in bins:
                    f = b[0].find(w, h, mode)
                    if f: break
                else:
                    b = (Bin(USE + GAP, USE + GAP), [])
                    bins.append(b)
                    f = b[0].find(w, h, mode)
                    assert f, o['name']
                _, x, y, iw, ih, rot = f
                b[0].place(x, y, iw, ih)
                b[1].append((o, k, x, y, iw - GAP, ih - GAP, rot))
            if best is None or len(bins) < len(best):
                best = bins
    bins = best
    for b in bins:
        plates.append(dict(fil=fil, items=b[1]))

cols = math.ceil(math.sqrt(len(plates)) - 1e-9)
v = math.sqrt(len(plates)); cols = int(round(v)) + (1 if v > round(v) else 0)
per_fil = {}
for pi, pl in enumerate(plates):
    per_fil[pl['fil']] = per_fil.get(pl['fil'], 0) + 1
    pl['name'] = f"{FIL[pl['fil'] - 1][0]} {per_fil[pl['fil']]}"
    ox = (pi % cols) * STRIDE
    oy = -(pi // cols) * STRIDE
    # centre the parts on the plate
    x0 = min(i[2] for i in pl['items']); y0 = min(i[3] for i in pl['items'])
    x1 = max(i[2] + i[4] for i in pl['items']); y1 = max(i[3] + i[5] for i in pl['items'])
    sx = BED / 2 - (x0 + x1) / 2; sy = BED / 2 - (y0 + y1) / 2
    for (o, k, x, y, w, h, rot) in pl['items']:
        cx = ox + sx + x + w / 2; cy = oy + sy + y + h / 2
        o['inst'].append(dict(plate=pi, cx=cx, cy=cy, cz=o['size'][2] / 2, rot=rot,
                              local=(sx + x, sy + y, sx + x + w, sy + y + h)))
# no number in the plate name if a colour has only one plate
for pl in plates:
    if per_fil[pl['fil']] == 1:
        pl['name'] = FIL[pl['fil'] - 1][0]

# ---------- Write the 3MF ----------
def f(x):
    return f'{x:.6f}'.rstrip('0').rstrip('.')

NS = ('xmlns="http://schemas.microsoft.com/3dmanufacturing/core/2015/02" '
      'xmlns:BambuStudio="http://schemas.bambulab.com/package/2021" '
      'xmlns:p="http://schemas.microsoft.com/3dmanufacturing/production/2015/06" requiredextensions="p"')
files = {}
res, build, rels, settings_objs = [], [], [], []
next_id = 1
ident = 100
for oi, o in enumerate(objs):
    mesh_id, obj_id = next_id, next_id + 1
    next_id += 2
    path = f'/3D/Objects/object_{oi + 1}.model'
    out = [f'<?xml version="1.0" encoding="UTF-8"?>\n<model unit="millimeter" xml:lang="en-US" {NS}>\n'
           ' <metadata name="BambuStudio:3mfVersion">1</metadata>\n <resources>\n'
           f'  <object id="{mesh_id}" p:UUID="{uuid.uuid4()}" type="model">\n   <mesh>\n    <vertices>\n']
    out += [f'     <vertex x="{f(p[0])}" y="{f(p[1])}" z="{f(p[2])}"/>\n' for p in o['verts']]
    out.append('    </vertices>\n    <triangles>\n')
    out += [f'     <triangle v1="{a}" v2="{b}" v3="{c}"/>\n' for a, b, c in o['tris']]
    out.append('    </triangles>\n   </mesh>\n  </object>\n </resources>\n <build/>\n</model>\n')
    files[path[1:]] = ''.join(out)
    rels.append(f' <Relationship Target="{path}" Id="rel-{oi + 1}" '
                'Type="http://schemas.microsoft.com/3dmanufacturing/2013/01/3dmodel"/>')
    res.append(f'  <object id="{obj_id}" p:UUID="{uuid.uuid4()}" type="model">\n   <components>\n'
               f'    <component p:path="{path}" objectid="{mesh_id}" p:UUID="{uuid.uuid4()}" '
               'transform="1 0 0 0 1 0 0 0 1 0 0 0"/>\n   </components>\n  </object>')
    for ins in o['inst']:
        if ins['rot']:   # 90° about Z
            m = f"0 1 0 -1 0 0 0 0 1 {f(ins['cx'])} {f(ins['cy'])} {f(ins['cz'])}"
        else:
            m = f"1 0 0 0 1 0 0 0 1 {f(ins['cx'])} {f(ins['cy'])} {f(ins['cz'])}"
        build.append(f'  <item objectid="{obj_id}" p:UUID="{uuid.uuid4()}" transform="{m}" printable="1"/>')
    o['obj_id'] = obj_id; o['mesh_id'] = mesh_id
    label = o['name'][3:]
    settings_objs.append(
        f'  <object id="{obj_id}">\n    <metadata key="name" value="{label}"/>\n'
        f'    <metadata key="extruder" value="{o["fil"]}"/>\n'
        f'    <part id="{mesh_id}" subtype="normal_part">\n      <metadata key="name" value="{label}"/>\n'
        '      <metadata key="matrix" value="1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1"/>\n'
        f'      <metadata key="source_file" value="{o["name"]}.stl"/>\n'
        '    </part>\n  </object>')

today = datetime.date.today().isoformat()
meta = ''.join(f' <metadata name="{k}">{v}</metadata>\n' for k, v in [
    ('Application', 'BambuStudio-02.09.01.70'), ('BambuStudio:3mfVersion', '1'),
    ('CreationDate', today), ('ModificationDate', today), ('Title', 'KittyBot')])
files['3D/3dmodel.model'] = (f'<?xml version="1.0" encoding="UTF-8"?>\n<model unit="millimeter" xml:lang="en-US" {NS}>\n'
                             + meta + ' <resources>\n' + '\n'.join(res) + '\n </resources>\n'
                             f' <build p:UUID="{uuid.uuid4()}">\n' + '\n'.join(build) + '\n </build>\n</model>\n')
files['3D/_rels/3dmodel.model.rels'] = ('<?xml version="1.0" encoding="UTF-8"?>\n<Relationships '
                                        'xmlns="http://schemas.openxmlformats.org/package/2006/relationships">\n'
                                        + '\n'.join(rels) + '\n</Relationships>\n')

plate_xml = []
for pi, pl in enumerate(plates):
    inst = []
    for o in objs:
        for ii, ins in enumerate(o['inst']):
            if ins['plate'] == pi:
                ident += 1
                inst.append(f'    <model_instance>\n      <metadata key="object_id" value="{o["obj_id"]}"/>\n'
                            f'      <metadata key="instance_id" value="{ii}"/>\n'
                            f'      <metadata key="identify_id" value="{ident}"/>\n    </model_instance>')
    plate_xml.append(f'  <plate>\n    <metadata key="plater_id" value="{pi + 1}"/>\n'
                     f'    <metadata key="plater_name" value="{pl["name"]}"/>\n'
                     '    <metadata key="locked" value="false"/>\n' + '\n'.join(inst) + '\n  </plate>')
files['Metadata/model_settings.config'] = ('<?xml version="1.0" encoding="UTF-8"?>\n<config>\n'
                                           + '\n'.join(settings_objs) + '\n' + '\n'.join(plate_xml)
                                           + '\n  <assemble>\n  </assemble>\n</config>\n')

# Project settings (A1 mini, 0.20 Standard, 3 walls, 15 % gyroid) come from the template 3MF
assert len(cfg['filament_settings_id']) == len(FIL), 'template needs one filament slot per colour'
cfg['filament_colour'] = [c for _, c in FIL]
files['Metadata/project_settings.config'] = json.dumps(cfg, indent=4, ensure_ascii=False)

files['[Content_Types].xml'] = content_types
files['_rels/.rels'] = ('<?xml version="1.0" encoding="UTF-8"?>\n<Relationships '
                        'xmlns="http://schemas.openxmlformats.org/package/2006/relationships">\n'
                        ' <Relationship Target="/3D/3dmodel.model" Id="rel-1" '
                        'Type="http://schemas.microsoft.com/3dmanufacturing/2013/01/3dmodel"/>\n</Relationships>\n')

with zipfile.ZipFile(OUT, 'w', zipfile.ZIP_DEFLATED) as z:
    for k in ['[Content_Types].xml', '_rels/.rels'] + sorted(x for x in files if x not in ('[Content_Types].xml', '_rels/.rels')):
        z.writestr(k, files[k])

# Report
for pi, pl in enumerate(plates):
    print(f'Plate {pi + 1}: {pl["name"]}')
    for o in objs:
        for ins in o['inst']:
            if ins['plate'] == pi:
                x0, y0, x1, y1 = ins['local']
                print(f'   {o["name"]:26s} x {x0:6.1f}..{x1:6.1f}  y {y0:6.1f}..{y1:6.1f}  {"rotated" if ins["rot"] else ""}')
