# Texture dump

Writes the game's textures as PNGs named the way PPSSPP 1.20.4 names its own texture dumps, so retouched copies work
as a PPSSPP texture pack (and, later, in Turismo PC: spec `docs/superpowers/specs/2026-12-11-texture-dump-design.md`).
The PNGs are pictures from the game: they stay on your machine and are never committed.

## Every car, unattended

Needs a build (`docs/COMPILAR.md`) and a save that owns every car (`game_files/UCES01245-GAMEDAT-todos-los-coches`,
the all-cars cheat at the title screen makes one):

```bash
tools/texture_dump.sh game_files/UCES01245-GAMEDAT-todos-los-coches recomp/analysis/texture_dump/full
```

It tours the garage maker by maker (87 makers, 830 cars, `config/texture_dump_garage.txt`) and opens every car's view,
in runs of about 80 cars that each boot afresh; every car's view is checked on the run's frames, and a run out of step
is played once more with slower timings. About 40 minutes on the desktop, no window. Run it again to finish what
failed: done runs are skipped and the pack keeps what it has.

The pack is in `recomp/analysis/texture_dump/full/pack/`: copy its PNGs and `textures.ini` to
`PSP/TEXTURES/UCES01245/` and retouch them there (any whole multiple of the original size).

## Anything else

Set `GT_TEXTURE_DUMP=<folder>` on any run of `build/gt_native` or `build/gt_play`: every texture drawn is written once
(a second run into the same folder only adds new ones; delete a PNG to have it written again).

- Texels the game never draws (the rest of a power-of-two texture: whatever memory follows) are left transparent.
- Movie pictures (a texture changing many times a second) are not written.
- `vram/` holds textures read from video memory; some are pictures the game drew itself, not textures.
- `GT_TEXTURE_DUMP_LIKE_PPSSPP=1` writes whole textures and movie pictures, as PPSSPP does.

## Checking the names against PPSSPP

`tools/texture_dump_check.sh [--sabotage] <seconds>` boots the ISO in PPSSPP 1.20.4 (headless, Xvfb) and in
`gt_native` for that long and checks that pictures identical in both dumps have identical names (46 of 46 at 200 s;
with `--sabotage` all 46 differ and it fails). Needs `PPSSPPSDL` 1.20.4, `xvfb-run` and ImageMagick.
