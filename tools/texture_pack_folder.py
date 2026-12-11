"""Moves the pictures a texture dump wrote in the pack's root into a folder of their own, keeping every name.

A pack built by tools/texture_dump.sh holds the textures of GT.VOL in folders named after their file (car/hq/<car>,
crs/<course>, ...) and, in the root, what only the running game has (car paint, pictures it builds). The user wants
the whole pack grouped by section (2026-12-11), so the root pictures go to one folder too. PPSSPP 1.20.4 reads a
texture from the file its [hashes] line names (TextureReplacer::LoadIniValues), so each moved picture gets a line,
and lines that named a root picture follow it. A picture already in the folder (perhaps retouched) is kept; vram/
and other folders are left alone. Running it again changes nothing.

    .venv/bin/python -m tools.texture_pack_folder <pack folder> <folder name>
"""

from __future__ import annotations

import argparse
import sys
from pathlib import Path


def move_into_folder(pack: Path, folder: str) -> int:
    """Moves the root PNGs of `pack` into `pack/folder`; returns how many were in the root."""
    ini = pack / "textures.ini"
    lines = ini.read_text().splitlines(keepends=True)
    if lines and not lines[-1].endswith("\n"):
        lines[-1] += "\n"
    start = next((i for i, line in enumerate(lines) if line.strip().lower() == "[hashes]"), None)
    if start is None:
        lines += ["\n", "[hashes]\n"]
        start = len(lines) - 1
    end = next((i for i in range(start + 1, len(lines)) if lines[i].lstrip().startswith("[")), len(lines))

    pictures = sorted(pack.glob("*.png"))
    moved = {picture.name for picture in pictures}
    (pack / folder).mkdir(exist_ok=True)
    for picture in pictures:
        target = pack / folder / picture.name
        if target.exists():
            picture.unlink()
        else:
            picture.rename(target)

    named = set()
    for i in range(start + 1, end):
        if "=" not in lines[i]:
            continue
        key, value = (part.strip() for part in lines[i].split("=", 1))
        named.add(key)
        if value in moved:
            lines[i] = f"{key} = {folder}/{value}\n"
    added = [f"{Path(name).stem} = {folder}/{name}\n" for name in sorted(moved) if Path(name).stem not in named]
    at = end
    while at > start + 1 and not lines[at - 1].strip():
        at -= 1
    lines[at:at] = added
    ini.write_text("".join(lines))
    return len(pictures)


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("pack", type=Path)
    parser.add_argument("folder")
    args = parser.parse_args(argv)
    if not (args.pack / "textures.ini").is_file():
        print(f"{args.pack}: no textures.ini (not a texture dump folder)", file=sys.stderr)
        return 2
    count = move_into_folder(args.pack, args.folder)
    print(f"{args.pack}: {count} pictures moved from the root to {args.folder}/")
    return 0


if __name__ == "__main__":
    sys.exit(main())
