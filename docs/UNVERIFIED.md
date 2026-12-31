# Written, not verified

109 functions were written from the asm like the rest, but there is no record that anything checked the code they have today: no synthetic scene or live
route completes a case of them (nearly every generated input makes the original fault, or it waits for a thread), and there is no proof or fuzzing result.
Treat them as drafts. They leave this list when an input shape (`config/synth_shapes.txt`), a route or a proof (`config/proven.txt`) covers them.

**How the list is made (2026-12-23).** From the logs of a full verdict (#1608: 22 live routes and all 11 synthetic scenes, 35,987 functions installed):
a registered function is here when no log says `compared` or `nested in` above 0 for it, it is not in `config/proven.txt`, `config/fuzzed.txt` or
`config/scripted.txt`, and no older gate log compared it with 0 mismatches while it had today's code.

**2026-12-25:** 12 left the list: ten minutes of fuzzing each covered every feasible branch without a difference (`config/fuzzed.txt`).
Five more the same day, with their rewrite: four proofs (`config/proven.txt`) and one fuzzing run.

**2026-12-31:** four of the last 22 are written and cannot be compared: `08B35530` and `08B35EC4` stop the console, `08BB1534` jumps to itself, `08BEFE30` reads address 0x10,
which ends the original's run too. They are not in the list below.

```
08804220 08804628 0882D3E4 088612C0 08861528 088627E4 08862C90 0886309C 08869DE4 088EC3C4 08911D80 08913568
08961EF0 089B7574 08A0C95C 08A14B14 08A1E3D0 08A1E3F0 08A1E410 08A1E430 08A26E98 08A26EA0 08A2AEDC 08A2BD58
08A3A0F0 08A5F2F0 08A724B4 08A74394 08A89F5C 08A8BF00 08A97108 08A9D890 08AA15C0 08AB1274 08ABD01C 08AC524C
08AC6414 08AC8484 08AC864C 08ACF008 08ACF2D4 08AE8464 08AEB9A8 08B0EA00 08B0EA08 08B14EF4 08B14F2C 08B17444
08B174C8 08B1A128 08B2E930 08B31600 08B46374 08B467DC 08B6459C 08B645B4 08B645CC 08B77A90 08B823CC 08B86708
08B87E9C 08B87EAC 08B87EB4 08B87F88 08B8C47C 08B8C554 08BCCDE4 08BE4E14 08BE535C 08BE536C 08BE5374 08BE8EE4
08BE90C0 08BF3BC0 08BF7A78 08BFC1A0 08BFF6AC 08BFFCB0 08C0AFC4 08C0AFF8 08C0B02C 08C0B100 08C0B134 08C0B168
08C0B19C 08C0B1D0 08C0B2A4 08C0FB78 08C157C4 08C198EC 08C19920 08C19954 08C19988 08C199BC 08C199F0 08C19A24
08C19B40 08C19B74 08C1B11C 08C1B150 08C1B184 08C1B1B8 08C1B1EC 08C1B220 08C1B254 08C1B288 08C4C8E8 08C4C910
08C4CAC4
```

**The earlier versions of this list were wrong.** They said 274, 149 and 140; the real number was 828. The first list missed most of these functions, and
the later ones only subtracted from it. The recount of 2026-12-23 found 1,196 functions that the verdict of #1608 compares nowhere: 368 of them had been
compared before with the same code, 828 had not. 290 of the 828 now have a shape (all generic layouts, chosen among 18 tried by a script), as do 190 of the
368, so that every verdict compares them again. All 480 compared with 0 mismatches and had their sabotage detected.

A generic layout (the comment of its line in `config/synth_shapes.txt` says so) proves less than one read from the asm: it often reaches only the short path.
What is left needs a shape written with its asm in hand: blocks over 1024 bytes, threads and imports are the usual reasons.

**2026-12-23, later: 538 → 275.** 263 functions have a shape read from their asm: 254 by a script that follows each word an argument leads to (which are objects,
tables, strings, list heads, the end of a range), 9 by the model. All compared with 0 mismatches in `dealer` or `race` and had their sabotage detected. One of them,
`08BAFD74` (`std::string::insert`), was wrong and is fixed.

**2026-12-23, third time: 275 → 263.** More layouts per function (small integers, own tables that answer 0 or 1) and the model's last lines. 40 generic layouts gave way to
one read from the asm that compares more cases or changes memory.

**2026-12-23, fourth time: 263 → 126.** 137 functions compare equal on inputs computed from their asm (`config/synth_corpus/`; FINDINGS, "Inputs computed from the asm")
and had their sabotage detected; three of them only through scripted imports (`config/scripted.txt`). What is left waits for a thread, calls a system library, or needs a state no input builds.
