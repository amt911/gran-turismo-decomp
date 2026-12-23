# Written, not verified

140 functions registered up to 2026-12-22 were written from the asm like the rest, but nothing has checked them yet: no synthetic scene or live
route completes a case of them (every generated input makes the original fault, or it waits for a thread), and `tools.equiv` gives no proof.
Treat them as drafts. They leave this list when an input shape (`config/synth_shapes.txt`), a route or a proof (`config/proven.txt`) covers them.

```
08804220 08804628 0881FAEC 0882D3E4 0883627C 08836288 08842CB8 088612C0 08861528 088627E4 0886309C 08869DE4
0887B1F4 0887B740 08887F14 08889F58 0888A048 0888A23C 0889245C 088B8234 088DC128 088FCCCC 08913568 08917A20
08917A58 08927304 08977E7C 089B3CE4 089B7574 089EED04 089EF570 08A0C95C 08A14B14 08A1E05C 08A1E3D0 08A1E3F0
08A1E410 08A1E430 08A24A54 08A24B0C 08A2AEDC 08A2B004 08A2BD58 08A2DFE4 08A33FAC 08A3A0F0 08A724B4 08A727C0
08A76734 08A82594 08AA15C0 08AB3168 08ABD01C 08AC524C 08AC848C 08AC864C 08ACF2D4 08AE8464 08AEB9A8 08AEBD10
08AEEB08 08B0EA00 08B0EA08 08B14EF4 08B14F2C 08B1734C 08B17444 08B174C8 08B1A0BC 08B1A128 08B1A130 08B2E758
08B2E930 08B2EFF8 08B31600 08B46374 08B467DC 08B4D54C 08B4D6B8 08B5C054 08B6459C 08B645B4 08B645CC 08B77A90
08B77D5C 08B823CC 08B84050 08B842E8 08B86708 08B8C47C 08B8C554 08B90E48 08B91AE8 08BAD6DC 08BAD9AC 08BAD9B4
08BADB04 08BADB0C 08BAE590 08BAE6A4 08BC26B0 08BCCDE4 08BE8EE4 08BE90C0 08BF28C0 08BF3BC0 08BF7A78 08BFC0C4
08BFFCB0 08C0AFC4 08C0AFF8 08C0B02C 08C0B100 08C0B134 08C0B168 08C0B19C 08C0B1D0 08C0B2A4 08C198EC 08C19920
08C19954 08C19988 08C199BC 08C199F0 08C19A24 08C19B40 08C19B74 08C1AFA0 08C1B11C 08C1B150 08C1B184 08C1B1B8
08C1B1EC 08C1B220 08C1B254 08C1B288 08C2CC88 08C55504 08C55554 08C6FE68
```

**2026-12-23: 274 → 149.** 29 were on the list by mistake: the shapes already on main compare them. 96 have a new shape (9 from the model's fourth round, 87
from its fifth and from the generic layouts). All 125 compared with 0 mismatches in one of the `dealer`, `race` and `buy` scenes and had their sabotage detected. A generic layout
(the comment of its line in `config/synth_shapes.txt` says so) proves less than one read from the asm: it often reaches only the short path.

**2026-12-23, later: 149 → 140.** The rest of the model's fifth round (12 of 137 lines compared, 4 of them on this list) and 14 layouts whose objects carry a
whole table of their own. What is left needs a shape written with its asm in hand: blocks over 1024 bytes, threads and imports are the usual reasons.
