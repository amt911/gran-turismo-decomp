"""Which functions of the PSP's system does the host not answer?

The game imports 329 functions of Sony's libraries. A call to one that the host does not answer stops the program ("Missing HLE import"), and
nothing said so before a player got there. This reads the game's own list of imports and the sources that the program is built from (the list of
`gt_host_objs` in CMakeLists.txt: some of the answers are in lcs-recomp's files, which a search in `host/` does not see).

    .venv/bin/python -m tools.host_answers

prints each import without an answer and exits 1 when there is one.
"""
from __future__ import annotations

import argparse
import re
from pathlib import Path
from typing import AbstractSet, Iterable, Mapping, Sequence

from tools.import_stubs import imports_of
from tools.platform_table import TABLE, read_table

LCS_HOST = Path("tools/src/lcs-recomp/lcs/host")
_CALL = re.compile(r"\bregister_hle\(")
_GIVEN = re.compile(r'\bregister_hle\(\s*"(\w+)",\s*0x([0-9A-Fa-f]{1,8})u')
_THROUGH_TABLE = re.compile(r"\bregister_hle\(answer\.library, answer\.number,")
_LINE = re.compile(r'^\s*\{"(\w+)",\s*0x([0-9A-Fa-f]{1,8})u,', re.MULTILINE)  # of the table in host/absent_answers.cpp


def compiled_sources(cmake: str, lcs_host: Path) -> list[Path]:
    """The host's source files, as CMakeLists.txt gives them to the library that `gt_native` and `gt_play` share."""
    block = re.search(r"add_library\(gt_host_objs OBJECT(.*?)\n\)", cmake, re.DOTALL)
    if block is None:
        raise ValueError("CMakeLists.txt has no add_library(gt_host_objs OBJECT ...)")
    def listed(name: re.Match[str]) -> str:
        found = re.search(rf"^set\({name[1]}\n(.*?)\n\)", cmake, re.DOTALL | re.MULTILINE)
        if found is None:
            raise ValueError(f"CMakeLists.txt has no list called {name[1]}")
        return found[1]

    sources = re.sub(r"^\s*\$\{(\w+)\}$", listed, block[1], flags=re.MULTILINE)
    names = re.findall(r'^\s*"?([^"\s#]+\.cpp)"?', sources, re.MULTILINE)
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


def main(argv: Sequence[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--elf", type=Path, default=Path("extracted/EBOOT.elf"))
    parser.add_argument("--cmake", type=Path, default=Path("CMakeLists.txt"))
    parser.add_argument("--lcs-host", type=Path, default=LCS_HOST)
    parser.add_argument("--names", type=Path, default=TABLE)
    args = parser.parse_args(argv)
    have = set().union(*(answered((args.cmake.parent / path).read_text()) for path in compiled_sources(args.cmake.read_text(), args.lcs_host)))
    program = imports_of(args.elf.read_bytes())
    said = missing(program, have, {stub: i.name for stub, i in read_table(args.names.read_text()).items()})
    print("\n".join(said + [f"{len(program)} imports, {len(said)} without an answer"]))
    return 1 if said else 0


if __name__ == "__main__":  # pragma: no cover
    raise SystemExit(main())
