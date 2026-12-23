# Written, not verified

263 functions were written from the asm like the rest, but there is no record that anything checked the code they have today: no synthetic scene or live
route completes a case of them (nearly every generated input makes the original fault, or it waits for a thread), and there is no proof or fuzzing result.
Treat them as drafts. They leave this list when an input shape (`config/synth_shapes.txt`), a route or a proof (`config/proven.txt`) covers them.

**How the list is made (2026-12-23).** From the logs of a full verdict (#1608: 22 live routes and all 11 synthetic scenes, 35,987 functions installed):
a registered function is here when no log says `compared` or `nested in` above 0 for it, it is not in `config/proven.txt`, `config/fuzzed.txt` or
`config/scripted.txt`, and no older gate log compared it with 0 mismatches while it had today's code.

```
08804220 08804628 088095C0 0880C134 0881B0D8 0881BC1C 0881DF14 0882BD10 0882D3E4 0882DF7C 08836124 0883627C
088382DC 08842CB8 0884D81C 08860B3C 088612C0 08861528 088627E4 08862C90 0886309C 08869DE4 0886D5A0 0887B740
0887B760 088829A0 08887F14 0889245C 08892F74 088984CC 08899F38 0889E6E8 0889E9F4 0889ED00 088B8234 088DA704
088DA74C 088DB3CC 088DB990 088DC128 088DFB68 088EB954 088EC3C4 088ECB44 08911D80 08913568 089178C0 08917A20
08917A58 08917E90 08917FEC 089191DC 0891A8F0 08926514 08927304 08930074 08961EF0 0898E210 089B3880 089B3CE4
089B7574 089B9700 089BDF0C 089C3AF4 089D86E8 089EE1E0 089EED04 089EF570 08A0255C 08A0C95C 08A14B14 08A1E05C
08A1E3D0 08A1E3F0 08A1E410 08A1E430 08A24A54 08A24B0C 08A26E98 08A26EA0 08A2AEDC 08A2BD58 08A2CCC8 08A2DFE4
08A33FAC 08A3A0F0 08A5767C 08A5B4D8 08A5F2F0 08A616AC 08A616FC 08A61778 08A61810 08A61894 08A70F80 08A71EC8
08A724B4 08A727C0 08A74394 08A89F5C 08A8BF00 08A94FEC 08A97108 08A9D890 08AA15C0 08AA3850 08AAACF4 08AB1274
08AB3168 08ABD01C 08AC524C 08AC6414 08AC8484 08AC848C 08AC864C 08ACF008 08ACF2D4 08AE39C4 08AE3AEC 08AE4AFC
08AE8464 08AEB970 08AEB9A8 08AEBD10 08AEEB08 08AF5BF0 08B0EA00 08B0EA08 08B14EF4 08B14F2C 08B1734C 08B17444
08B174C8 08B1A0BC 08B1A128 08B1A62C 08B2A7EC 08B2E758 08B2E930 08B2EFF8 08B2FE44 08B31600 08B32A1C 08B46374
08B467DC 08B4D54C 08B4D6B8 08B6459C 08B645B4 08B645CC 08B753BC 08B77A90 08B77D5C 08B823CC 08B84050 08B842E8
08B86708 08B87E9C 08B87EAC 08B87EB4 08B87F88 08B8C47C 08B8C554 08B90E48 08B90E50 08B91AE8 08B91AF0 08B92850
08BA7E94 08BAD6DC 08BAD9AC 08BAD9B4 08BADB04 08BADB0C 08BAE590 08BAE6A4 08BBEED0 08BC26B0 08BCCDE4 08BD96E0
08BE38CC 08BE4E14 08BE535C 08BE536C 08BE5374 08BE8EE4 08BE90C0 08BEE09C 08BF04B0 08BF0898 08BF0930 08BF0938
08BF0A64 08BF282C 08BF28C0 08BF2C58 08BF3BC0 08BF3D60 08BF6AEC 08BF7A78 08BFC0C4 08BFC1A0 08BFC708 08BFD460
08BFE5C0 08BFF6AC 08BFFAF4 08BFFCB0 08BFFDDC 08C00364 08C057C0 08C0606C 08C0AFC4 08C0AFF8 08C0B02C 08C0B100
08C0B134 08C0B168 08C0B19C 08C0B1D0 08C0B2A4 08C0FB78 08C157C4 08C198EC 08C19920 08C19954 08C19988 08C199BC
08C199F0 08C19A24 08C19B40 08C19B74 08C1AFA0 08C1B11C 08C1B150 08C1B184 08C1B1B8 08C1B1EC 08C1B220 08C1B254
08C1B288 08C1C680 08C1DD98 08C2CC88 08C32D1C 08C32FCC 08C37144 08C38290 08C38348 08C38400 08C38580 08C386F0
08C3E6F0 08C4935C 08C4C8E8 08C4C910 08C4CAC4 08C4FC50 08C501E0 08C55470 08C55554 08C6FE68 08C74FAC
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
