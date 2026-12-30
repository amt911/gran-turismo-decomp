# Texture dump

Writes the game's textures as PNGs named the way PPSSPP 1.20.4 names its own texture dumps, so retouched copies work
as a PPSSPP texture pack (and, later, in Turismo PC: spec `docs/superpowers/specs/2026-12-11-texture-dump-design.md`).
The PNGs are pictures from the game: they stay on your machine and are never committed.

## Everything, unattended

Needs a build (`docs/COMPILAR.md`), the extracted EBOOT (`.venv/bin/python -m tools.extract`) and a save that owns
every car (`game_files/UCES01245-GAMEDAT-todos-los-coches`, the all-cars cheat at the title screen makes one):

```bash
tools/texture_dump.sh game_files/UCES01245-GAMEDAT-todos-los-coches recomp/analysis/texture_dump/full
```

First it takes every texture GT.VOL's files hold, without playing (`gt_native --texture-extract`, about a minute):
cars (garage and race models, interiors, wheels), courses, menus. They go to folders named after the file they come
from (`car/hq/<car>`, `car/race/<car>`, `wheel/...`, `crs/c006x` = a course, `projects/...` = menus), each listed in
`textures.ini` under `[hashes]`. Then it tours the garage maker by maker (87 makers, 830 cars, `config/texture_dump_garage.txt`) and opens every car's view,
in runs of about 80 cars that each boot afresh; every car's view is checked on the run's frames, and a run out of step
is played once more with slower timings. About 40 minutes on the desktop, no window. Run it again to finish what
failed: done runs are skipped and the pack keeps what it has.

The tour adds what only the running game has (car paint, pictures it builds) in `garaje/`
(`tools/texture_pack_folder.py` moves them there from the pack's root and lists each one under `[hashes]`).

The pack is in `recomp/analysis/texture_dump/full/pack/`: copy the whole folder (sub-folders and `textures.ini`) to
`PSP/TEXTURES/UCES01245/` and retouch the PNGs where they are (any whole multiple of the original size). A texture
listed under `[hashes]` is read from the file that line names, not from a PNG of the same name in the root.
A single run of `GT_TEXTURE_DUMP` (below) writes to the root; `.venv/bin/python -m tools.texture_pack_folder <pack> <folder>`
moves those pictures into a folder too.

Only the textures, from the files alone: `tools/gtvol_extract.sh recomp/analysis/gtvol/files` then
`build/gt_native --texture-extract recomp/analysis/gtvol/files <pack folder>`.

## Anything else

Set `GT_TEXTURE_DUMP=<folder>` on any run of `build/gt_native` or `build/gt_play`: every texture drawn is written once
(a second run into the same folder only adds new ones; delete a PNG to have it written again).

- Texels the game never draws (the rest of a power-of-two texture: whatever memory follows) are left transparent.
- With the graphics card, models go to it strip by strip while the dump is on (it looks at each one), so the game is somewhat slower.
- Movie pictures (a texture changing many times a second) are not written.
- `vram/` holds textures read from video memory; some are pictures the game drew itself, not textures.
- `GT_TEXTURE_DUMP_LIKE_PPSSPP=1` writes whole textures and movie pictures, as PPSSPP does.

## Checking the names against PPSSPP

`tools/texture_dump_check.sh [--sabotage] <seconds>` boots the ISO in PPSSPP 1.20.4 (headless, Xvfb) and in
`gt_native` for that long and checks that pictures identical in both dumps have identical names (46 of 46 at 200 s;
with `--sabotage` all 46 differ and it fails). Needs `PPSSPPSDL` 1.20.4, `xvfb-run` and ImageMagick.

`tools/texture_extract_check.sh [--sabotage palette|pixels] <dumped pack>` checks the extraction against an in-game
dump: at least 60 % of the dump's names must come out of it and a sample of 300 pictures must match (74 % and 300 of
300 against the 830-car tour; each sabotage fails).
