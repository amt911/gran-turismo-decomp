"""Identical pictures of a texture dump become one PNG plus aliases (spec
docs/superpowers/specs/2026-12-11-texture-dump-design.md).

A texture's name comes from all its bytes, also the ones the game never draws, so a texture whose hidden part keeps
changing (the garage background: 51 names in one run) is dumped again and again as the same picture. Retouching one copy
would change the game in one of those states only. This keeps one PNG per picture and maps every other name to it under
[hashes] in textures.ini (PPSSPP 1.20.4, TextureReplacer::LoadIniValues: `<cachekey><hash> = <file>`), so one retouched
file covers them all. Pictures are compared by file content: the dump writes identical pixels as identical PNG bytes.
Only the pack's own folder is looked at (vram/ is not part of the pack). Run it after a dump; running it again only
adds what is new.

    .venv/bin/python -m tools.texture_pack_dedupe <pack folder>
"""

from __future__ import annotations

import argparse
import hashlib
import sys
from pathlib import Path


def dedupe(pack: Path) -> tuple[int, int]:
    """Returns (groups of identical pictures found, names turned into aliases)."""
    ini = pack / "textures.ini"
    lines = ini.read_text().splitlines(keepends=True)
    if lines and not lines[-1].endswith("\n"):
        lines[-1] += "\n"
    start = next((i for i, line in enumerate(lines) if line.strip().lower() == "[hashes]"), None)
    if start is None:
        lines += ["\n", "[hashes]\n"]
        start = len(lines) - 1
    end = next((i for i in range(start + 1, len(lines)) if lines[i].lstrip().startswith("[")), len(lines))
    targets = {line.split("=", 1)[1].strip() for line in lines[start + 1:end] if "=" in line}

    groups: dict[str, list[Path]] = {}
    for picture in sorted(pack.glob("*.png")):
        groups.setdefault(hashlib.sha256(picture.read_bytes()).hexdigest(), []).append(picture)
    aliases, found = [], 0
    for pictures in groups.values():
        if len(pictures) < 2:
            continue
        found += 1
        # A picture other names already point to stays the one file.
        kept = next((p for p in pictures if p.name in targets), pictures[0])
        for picture in pictures:
            if picture != kept:
                aliases.append(f"{picture.stem} = {kept.name}\n")
                picture.unlink()
    if aliases:
        at = end
        while at > start + 1 and not lines[at - 1].strip():
            at -= 1
        lines[at:at] = aliases
        ini.write_text("".join(lines))
    return found, len(aliases)


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("pack", type=Path)
    args = parser.parse_args(argv)
    if not (args.pack / "textures.ini").is_file():
        print(f"{args.pack}: no textures.ini (not a texture dump folder)", file=sys.stderr)
        return 2
    found, aliased = dedupe(args.pack)
    print(f"{args.pack}: {found} pictures dumped under several names, {aliased} duplicate files turned into aliases")
    return 0


if __name__ == "__main__":
    sys.exit(main())
