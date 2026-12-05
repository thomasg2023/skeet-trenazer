s=open('../v24/box24.py').read()
L=s.split('\n')
i_car=[i for i,l in enumerate(L) if l.startswith('# ================= NOSIČ')][0]
i_lid=[i for i,l in enumerate(L) if l.startswith('# ================= VÍČKO')][0]
s='\n'.join(L[:i_car]+L[i_lid:])
s=s.replace('krabicka24_','krabicka30_').replace('_parts24.pkl','_parts30.pkl')
s='''"""Skeet Trigger – krabička v30: BEZ NOSIČE (mezidesky) – sestavení: baterka do šachty, vypínač do kapsy (jako v24),
       XIAO leží přímo na předním bloku těla (výška vršku šachty) a vzadu na pěnové pásce 1 mm na baterce,
       dráty se pájí na plošky XIAO SHORA. Víčko má rovný strop 5 mm nad deskou (místo na smyčky drátů),
       2 trny vpředu přitlačí desku, zarážka za deskou ji drží proti posunu, lišta nad vypínačem ho přidrží.
       Piezo se zasune do límce ve víčku (drží třením), shora 3 zuby s předpětím 0,15 mm, dole leží na baterce
       a vzadu na poličce těla. 6 magnetů 5×5×5 (zespodu zavřené 0,2 mm), žlábky na gumu beze změny.
   v24:'''+s[s.index('Skeet Trigger – krabička v24:')+len('Skeet Trigger – krabička v24:'):]
rep=[
("EB_B = 12.2 ","EB_B = 6.0                      # v30: zpět 6 magnetů (3+3)\n#EB_B = 12.2 "),
("CAR_T = 2.0 ","CAR_T = 0.0                     # v30: nosič zrušen\n#CAR_T = 2.0 "),
("MAGNETY = [(x, y) for x in (EB/2, IL-EB/2) for y in (-6.5, 0.0, 6.5)] + [(EB+BAY_L+0.6+MG/2, y) for y in (-3.3, 3.3)]",
 "MAGNETY = [(x, y) for x in (EB/2, IL-EB/2) for y in (-6.5, 0.0, 6.5)]   # v30: 6 magnetů"),
("body = body - box(IL-3.5, IL+0.01, -4, 4, RIM-1.6, RIM+1)                    # zářez na vypáčení nosiče\n","# v30: zářez na páčení nosiče zrušen\n"),
("CEIL = max(PZ_Z1 + 0.2, BT_Z + SW_E/2 + 0.1, C1 + 0.2) + 1.7","CEIL = PCB_Z1 + 5.0                               # v30: rovný strop 5 mm nad deskou\n#CEIL_OLD = max(PZ_Z1 + 0.2, BT_Z + SW_E/2 + 0.1, C1 + 0.2) + 1.7"),
("lid = lid + (box(PCB_X0 + PCB_L + 0.3, PCB_X0 + PCB_L + 2.5, -7.5, -5.0, C3 - 0.2, CEIL + 0.1))\nlid = lid + (box(PCB_X0 + PCB_L + 0.3, PCB_X0 + PCB_L + 2.5, 5.0, 7.5, C3 - 0.2, CEIL + 0.1))",
 "lid = lid + box(PCB_X0 + PCB_L + 0.4, PCB_X0 + PCB_L + 1.8, -3.0, 3.0, PCB_Z0 + 0.3, CEIL + 0.1)   # v30: zarážka za deskou\n"
 "SWP = box(SW_X - 4.0, SW_X + 4.0, 13.0, IW/2 - 0.1, SW_Z + SW_T/2 + 0.15, CEIL + 0.1)              # v30: lišta přidrží vypínač shora\nlid = lid + SWP"),
("""for s in (-1, 1):
    lid = lid + cyl(2.6, s*6.4, PCB_Z1 + 0.7, CEIL - PCB_Z1, 3.4, 32)
    lid = lid - cyl(2.6, s*6.4, PCB_Z1, 40, 1.9, 24)""","""for s in (-1, 1):   # v30: 2 trny Ø2,2 přitlačí desku vedle USB-C
    lid = lid + cyl(1.45, s*5.7, PCB_Z1 + 0.1, CEIL - PCB_Z1, 2.2, 32)"""),
("lid = lid + (cyl(PZ_X, PZ_Y, PZ_Z1 + 0.15, CEIL - PZ_Z1, PZ_HOLE + 2.4, 96) - cyl(PZ_X, PZ_Y, PZ_Z1, 10, PZ_HOLE, 96))",
"""PZ_COL = PZ_D + 0.3                               # v30: límec kolem pieza
collar = cyl(PZ_X, PZ_Y, PZ_Z1 - 3.0, CEIL - PZ_Z1 + 3.1, PZ_COL + 2.4, 96) - cyl(PZ_X, PZ_Y, PZ_Z1 - 4, 10, PZ_COL, 96)
collar = collar - box(BT_X - SW_A/2 - 1.0, BT_X + SW_A/2 + 1.0, -IW/2 - 1, SW_Y_BASE + 3.9, 0, BT_Z + SW_E/2 + 0.4)
collar = collar - (ext(outer2d.offset(1.0, m3.JoinType.Round), 0, SPLIT + TONGUE_H + CLR + 0.05) - ext(inner2d.offset(-0.05, m3.JoinType.Round), -1, 30))   # vzadu nesmí zasahovat do pera těla
lid = lid + collar"""),
("lid = lid + (cyl(cx, cy, PZ_Z1 - 0.15, 1.9, 1.8, 24) ^ cyl(PZ_X, PZ_Y, PZ_Z1 - 1, 4, PZ_HOLE + 0.5, 96))",
 "lid = lid + (cyl(cx, cy, PZ_Z1 - 0.15, T - PZ_Z1 + 0.15, 1.8, 24) ^ cyl(PZ_X, PZ_Y, PZ_Z1 - 1, 10, PZ_COL + 0.5, 96))"),
]
rep.append(("lid = lid - ext(groove2d, SPLIT - 1, SPLIT + TONGUE_H + CLR)", "lid = lid - (ext(groove2d, SPLIT - 1, SPLIT + TONGUE_H + CLR) - ext(inner2d.offset(-0.15, m3.JoinType.Round), SPLIT - 2, SPLIT + 3))   # v30: drážka jen jako prstenec (uvnitř víčka jsou trny, zarážka, lišta)"))
rep.append(("for dx_ in (-1, 1):   # v23: zářez pro nožičky tlačítka na obou stranách, 1,05 mm široký (+50 %)\n    car = car - box(*sorted([BT_X + dx_*2.725, BT_X + dx_*3.775]), -IW/2, -6.3, -1, 0.7)   # v24: jen zespodu 0,7 mm (nožička je 0,3 mm pod nosičem)\n", ""))
for a,b in rep:
    assert a in s, a[:70]; s=s.replace(a,b)
s='\n'.join(l for l in s.split('\n') if not l.startswith('car = car'))
for a in ["save(car, 'krabicka30_nosic.stl')\n","carA = car.translate([0, 0, RIM])","('deska×nosič', pcb, carA), ","('nosič×tělo', carA, body), ('nosič×víčko', carA, lid), ","('piezo×nosič', PZM, carA), ","('spínač×nosič', SWM, carA), ","'car': carA, "]:
    assert a in s, a; s=s.replace(a,"")
open('box30.py','w').write(s)
