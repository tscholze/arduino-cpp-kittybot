import re, sys
EN = {
 'Akku-Shield 18650': '18650 battery shield', 'Akkuhalter': 'Battery holder', 'Augenlinse': 'Eye lens',
 'BENENNUNG': 'DESCRIPTION', 'BLATT  1 VON 2': 'SHEET  1 OF 2', 'BLATT  2 VON 2': 'SHEET  2 OF 2',
 'Bodenplatte': 'Base plate', 'DATUM 09.12.2026  ·  WERKSTOFF PLA': 'DATE 2026-12-09  ·  MATERIAL PLA',
 'EXPLOSIONSDARSTELLUNG': 'EXPLODED VIEW', 'Elektronikdeck': 'Electronics deck',
 'GEPR. die Katze': 'CHECKED  the cat', 'GEZ.  Claude': 'DRAWN  Claude', 'Gleitkufe': 'Skid', 'Hals': 'Neck',
 'KITTYBOT-Werkstatt': 'KITTYBOT workshop', 'Kopf': 'Head', 'MASSSTAB  ≈ 1 : 2,5': 'SCALE  ≈ 1 : 2.5',
 'MASSSTAB  nach Augenmaß': 'SCALE  by eye', 'Motorhalter L/R': 'Motor mount L/R', 'Nase': 'Nose',
 'Normteile: 42× M3×8 · 8× M3×6 · 50 Einschmelzmuttern · 1 Katzenseele': 'Standard parts: 42× M3×8 · 8× M3×6 · 50 heat-set inserts · 1 cat soul',
 'Ohr L/R': 'Ear L/R', 'PLA grau': 'PLA gray', 'PLA rosa': 'PLA pink', 'PLA weiß': 'PLA white',
 'POS': 'ITEM', 'Pfoten-Stoßfänger': 'Paw bumper', 'Rad Ø 59,8': 'Wheel Ø 59.8',
 'Ringklemme / HC-Klemme': 'Ring clamp / HC clamp', 'Rumpf': 'Body shell', 'Rückdeckel': 'Head back cover',
 'STK': 'QTY', 'STÜCKLISTE': 'PARTS LIST', 'Schnurrhaar': 'Whisker', 'Schwanz': 'Tail', 'Schwanzhalter': 'Tail mount',
 'Säule': 'Pillar', 'TOLERANZEN: nach Gefühl': 'TOLERANCES: by feel', 'TT-Getriebemotor': 'TT gear motor',
 'WERKSTOFF': 'MATERIAL', 'ZCHN.-NR.  KB-0001 · v0.1': 'DWG NO.  KB-0001 · v0.1', 'Zukauf': 'Bought',
 '1. Alle Maße in mm, zusammengebaut.': '1. All dimensions in mm, assembled.',
 '2. Höhen ab Boden, Längen ab Schwanz.': '2. Heights from the floor, lengths from the tail.',
 '3. Schnurrhaare nicht biegen.': '3. Do not bend the whiskers.',
 '4. Vor Inbetriebnahme streicheln.': '4. Pet before first use.',
 '5. Schwanzwinkel nach Laune (SG90).': '5. Tail angle depends on mood (SG90).',
 '6. Gezeichnet aus SolidCraft, Linien handverlesen.': '6. Drawn from SolidCraft, lines hand-picked.',
 'ANMERKUNGEN:': 'NOTES:', 'DRAUFSICHT  (C)': 'TOP VIEW  (C)', 'DREITAFELPROJEKTION': 'THREE-VIEW PROJECTION',
 'GENEHMIGT': 'APPROVED', 'ISOMETRIE  (D)': 'ISOMETRIC  (D)', 'SEITENANSICHT  (A)': 'SIDE VIEW  (A)',
 'VORDERANSICHT  (B)': 'FRONT VIEW  (B)', 'miau · 09.12.2026': 'meow · 2026-12-09',
 '164,9': '164.9', '182,5': '182.5', '32,5': '32.5', 'Ø 59,8': 'Ø 59.8',
}
src, dst = sys.argv[1], sys.argv[2]
missing = set()
def tr(m):
    t = m.group(2)
    if t in EN: t = EN[t]
    elif re.search(r'[A-Za-zÄÖÜäöüß]', t) and t not in ('KITTYBOT', 'UNO R3 + L293D', 'Servo SG90', 'PLA orange', 'Ø 32') and not re.fullmatch(r'[A-F]', t):
        missing.add(t)
    return m.group(1) + t + m.group(3)
s = re.sub(r'(<text[^>]*>)([^<]*)(</text>)', tr, open(src).read())
open(dst, 'w').write(s)
print(dst, 'untranslated:', missing or 'none')
