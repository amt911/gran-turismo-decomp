"""Which functions of the PSP's system does the host not answer, and which does it answer that the game never asks for?

The game imports 329 functions of Sony's libraries. A call to one that the host does not answer stops the program ("Missing HLE import"), and
nothing said so before a player got there. This reads the game's own list of imports and the sources that the program is built from (the lists of
`gt_host_objs` and `gt_platform` in CMakeLists.txt: some of the answers are in lcs-recomp's files, which a search in `host/` does not see).

    .venv/bin/python -m tools.host_answers

prints each import without an answer, each answer without an import (code that nothing runs), and exits 1 when there is one.
"""
from __future__ import annotations

import argparse
import re
from pathlib import Path
from typing import AbstractSet, Iterable, Mapping, Sequence

from tools.import_stubs import imports_of
from tools.platform_table import TABLE, read_table

LIBRARIES = ("gt_host_objs", "gt_platform")
LCS_HOST = Path("tools/src/lcs-recomp/lcs/host")
_CALL = re.compile(r"\bregister_hle\(")
_GIVEN = re.compile(r'\bregister_hle\(\s*"(\w+)",\s*0x([0-9A-Fa-f]{1,8})u')
_THROUGH_TABLE = re.compile(r"\bregister_hle\(answer\.library, answer\.number,")
_LINE = re.compile(r'^\s*\{"(\w+)",\s*0x([0-9A-Fa-f]{1,8})u,', re.MULTILINE)  # of the table in host/absent_answers.cpp


def compiled_sources(cmake: str, lcs_host: Path) -> list[Path]:
    """The host's source files, as CMakeLists.txt gives them to the libraries that `gt_native` and `gt_play` share."""
    blocks = {name: block for name, block in re.findall(r"add_library\((\w+) OBJECT(.*?)\n?\)", cmake, re.DOTALL) if name in LIBRARIES}
    if LIBRARIES[0] not in blocks:
        raise ValueError(f"CMakeLists.txt has no add_library({LIBRARIES[0]} OBJECT ...)")
    names = [name for library in LIBRARIES for name in re.findall(r'^\s*"?([^"\s#]+\.cpp)"?', blocks.get(library, ""), re.MULTILINE)]
    return [lcs_host / name.removeprefix("${GT_LCS_HOST_DIR}/") if name.startswith("${GT_LCS_HOST_DIR}/") else Path(name) for name in names]


def answered(source: str) -> set[tuple[str, int]]:
    """(library, number) of each answer in a source: the calls to `register_hle`, and the lines of the table of what this host does not have."""
    code = re.sub(r"//.*", "", source)
    given, lines = _GIVEN.findall(code), _LINE.findall(code)
    through_table = len(_THROUGH_TABLE.findall(code)) if lines else 0
    if len(given) + through_table != len(_CALL.findall(code)):
        raise ValueError("a register_hle(...) whose library and number are not written there: this cannot count it")
    return {(library, int(number, 16)) for library, number in given + lines}


def missing(program: Iterable[tuple[int, str, int]], have: AbstractSet[tuple[str, int]], names: Mapping[int, str]) -> list[str]:
    return [f"{stub:08X} {names.get(stub) or f'{library} {number:08X}'}: the host does not answer it"
            for stub, library, number in sorted(program) if (library, number) not in have]


def unasked(program: Iterable[tuple[int, str, int]], have: AbstractSet[tuple[str, int]]) -> list[str]:
    return [f"{library} {number:08X}: the game does not ask for it" for library, number in sorted(have - {(library, number) for _, library, number in program})]


def main(argv: Sequence[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--elf", type=Path, default=Path("extracted/EBOOT.elf"))
    parser.add_argument("--cmake", type=Path, default=Path("CMakeLists.txt"))
    parser.add_argument("--lcs-host", type=Path, default=LCS_HOST)
    parser.add_argument("--names", type=Path, default=TABLE)
    args = parser.parse_args(argv)
    have = set().union(*(answered((args.cmake.parent / path).read_text()) for path in compiled_sources(args.cmake.read_text(), args.lcs_host)))
    program = imports_of(args.elf.read_bytes())
    lacks = missing(program, have, {stub: i.name for stub, i in read_table(args.names.read_text()).items()})
    extra = unasked(program, have)
    print("\n".join(lacks + extra + [f"{len(program)} imports, {len(lacks)} without an answer, {len(extra)} answers too many"]))
    return 1 if lacks or extra else 0


if __name__ == "__main__":  # pragma: no cover
    raise SystemExit(main())
