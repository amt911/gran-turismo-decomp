"""What is wrong with a folder that is going to be given to players: `python -m tools.package_check FOLDER`.

The list of what it must have is `tools/package/files.txt` (a name, or a pattern with `*`, per line; `?` before it: it may be missing), and the list of
libraries that each system brings is `tools/package/system_libraries.txt`.
"""

from __future__ import annotations

import fnmatch
import hashlib
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
OLDEST_C_LIBRARY = (2, 36)
# The game's own files, by how they start or by their hash.
GAME_STARTS = {b"~PSP": "an encrypted program of the console", b"\0PBP": "a package of the console", b"\0PSF": "the description of a game", b"\xf3\x19\xd3\x71": "the game's volume", b"CISO": "a disc image"}
GAME_HASHES = {"c84473375e3cd000d8f14c5905e6514389fd6a40": "the disc", "8746583fa8298f6447132988a01b236a8c5994b0": "the game's program"}
PSP_PROGRAM = (b"\x7fELF\x01\x01", 8)  # 32 bits, and a MIPS processor


def lines_of(path: Path) -> list[str]:
    return [line.split("#")[0].strip() for line in path.read_text().splitlines() if line.split("#")[0].strip()]


def program_facts(path: Path) -> tuple[list[str], list[str], list[tuple[int, ...]]]:
    """The libraries it asks for, the folders where it looks for them, and the versions of the C library that it needs."""
    text = subprocess.run(["objdump", "-p", str(path)], capture_output=True, text=True, check=True).stdout
    versions = [tuple(int(part) for part in found.split(".")) for found in re.findall(r"GLIBC_(\d+(?:\.\d+)+)", text)]
    return re.findall(r"^\s*NEEDED\s+(\S+)", text, re.M), re.findall(r"^\s*(?:RUNPATH|RPATH)\s+(\S+)", text, re.M), versions


def check_names(names: list[str], wanted: list[str]) -> list[str]:
    patterns = [name.removeprefix("?") for name in wanted]
    wrong = [f"{name}: is not in the list of what a package has" for name in names if not any(fnmatch.fnmatchcase(name, pattern) for pattern in patterns)]
    return wrong + [f"{name}: is missing" for name in wanted if not name.startswith("?") and not fnmatch.filter(names, name)]


def check_game(name: str, data: bytes) -> list[str]:
    wrong = [f"{name}: is {what}" for start, what in GAME_STARTS.items() if data.startswith(start)]
    if data.startswith(PSP_PROGRAM[0]) and data[18:19] == bytes([PSP_PROGRAM[1]]):
        wrong.append(f"{name}: is a program of the console")
    if data[32769:32774] == b"CD001":
        wrong.append(f"{name}: is a disc image")
    if (what := GAME_HASHES.get(hashlib.sha1(data).hexdigest())) is not None:
        wrong.append(f"{name}: is {what}")
    return wrong


def check(folder: Path, wanted: list[str], system: list[str], homes: tuple[str, ...] = ("/home/", "/root/", "/build/")) -> list[str]:
    files = {str(path.relative_to(folder)): path for path in sorted(folder.rglob("*")) if path.is_file() or path.is_symlink()}
    wrong = check_names(list(files), wanted)
    inside = {path.name for name, path in files.items() if name.startswith("lib/")}
    for name, path in files.items():
        if path.is_symlink() and not path.resolve().is_relative_to(folder.resolve()):
            wrong.append(f"{name}: points out of the package")
            continue
        data = path.read_bytes()
        wrong += check_game(name, data)
        wrong += [f"{name}: names {home}… of the computer that built it" for home in homes if home.encode() in data]
        if not data.startswith(b"\x7fELF\x02"):
            continue
        needed, places, versions = program_facts(path)
        wrong += [f"{name}: needs {library}, which is neither inside nor of the system" for library in needed if library not in inside and library not in system]
        wanted_place = "$ORIGIN" if name.startswith("lib/") else "$ORIGIN/lib"
        if any(library in inside for library in needed) and places != [wanted_place]:
            wrong.append(f"{name}: looks for its libraries in {places}, not in {wanted_place}")
        if versions and max(versions) > OLDEST_C_LIBRARY:
            wrong.append(f"{name}: needs the C library {'.'.join(map(str, max(versions)))}")
    return wrong


def main(argv: list[str]) -> int:
    folder = Path(argv[0])
    wrong = check(folder, lines_of(HERE / "package/files.txt"), lines_of(HERE / "package/system_libraries.txt"))
    for line in wrong:
        print(line)
    print(f"{folder}: {'wrong: ' + str(len(wrong)) if wrong else 'good'}")
    return 1 if wrong else 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
