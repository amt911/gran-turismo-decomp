"""Decompilation progress: decompiled functions / all functions, and the bytes of .text they cover.

Usage: .venv/bin/python -m tools.progress [--functions recomp/analysis/functions.tsv] [--src src]
                                          [--proven config/proven.txt] [--elf extracted/EBOOT.elf]

The function list comes from Ghidra (tools/ghidra_scripts/ExportFunctions.java, "entry<TAB>size" per
line, ELF vaddrs in hex) and is completed by config/function_list.txt (tools.function_list: the functions Ghidra never made). Decompiled functions are the GT_DECOMP(...) registrations under src/; a
function counts as SDK/library code when its file lives under one of SDK_DIRS, otherwise as game code
(docs/agents/decomp-workflow.md: the two numbers are reported separately, never merged).

Functions verified by a proof (tools.equiv, config/proven.txt) instead of the differential gate are reported on a
line of their own, complete and bounded apart; only the decompiled ones count. Functions verified by differential
fuzzing (tools.equiv.fuzz, config/fuzzed.txt) get their own line too: they are not proofs.

Sony import stubs (`.sceStub.text`, read from the ELF) are not decompilation targets: on disk each is `jr $ra; nop`, at
run time the HLE import of its NID (tools.import_stubs). They are left out of the totals and counted on an "imports"
line of their own. Without the ELF they stay in the totals, and a note on stderr says so.
"""

from __future__ import annotations

import argparse
import re
import sys
from collections.abc import Collection, Iterable, Mapping, Sequence
from pathlib import Path

LOAD_BASE = 0x08804000  # runtime address of ELF vaddr 0 (docs/FACTS.md)
SDK_DIRS = ("libc", "libm", "libstdcxx", "libgcc", "sdk")
# Only active registrations (GT_DECOMP, a GT_DECOMP_<KIND> template-instance registration, or a subsystem's
# shorthand macro taking the address and a function name):
# one behind `//` is decompiled but not swapped in (not comparable yet).
# A subsystem's shorthand for GT_DECOMP (src/game/race/race_operator.cpp: RACE_OPERATOR(0x..u, name, kind)): an
# (the address has exactly 8 hex digits, a runtime address: `FOO(0x10);` is no registration)
# upper-case macro whose arguments start with the address and a function name, or that takes the address alone and
# expands to a registration of a shared body (`HOT63_CONTAINER(0x..u);`). tools.progress_map uses it too.
SHORTHAND_REGISTRATION = r"[A-Z][A-Z0-9_]*\(\s*0x(?=[0-9A-Fa-f]{8}(?![0-9A-Fa-f]))([0-9A-Fa-f]+)u?\s*(?:,\s*[A-Za-z_]|\)\s*;)"
_REGISTRATION = re.compile(
    r"^[ \t]*(?:GT_DECOMP(?:_[A-Z0-9_]+)?\(\s*0x([0-9A-Fa-f]+)u?\s*[,)]|" + SHORTHAND_REGISTRATION + ")",
    re.MULTILINE,
)


FUNCTION_LIST = Path(__file__).resolve().parents[1] / "config" / "function_list.txt"


def load_functions(path: Path, completed_by: Path | None = FUNCTION_LIST) -> dict[int, int]:
    """Ghidra's list, completed by config/function_list.txt (tools.function_list) when it is the list that file was made for."""
    functions: dict[int, int] = {}
    for line in path.read_text().splitlines():
        if not line.strip():
            continue
        entry, size = line.split("\t")
        functions[int(entry, 16)] = int(size)
    if completed_by is not None and completed_by.is_file():
        from tools.function_list import read_list  # imported here: tools.function_list imports this module

        count, fixes = read_list(completed_by)
        if count == len(functions):
            functions.update(fixes)
            functions = {entry: functions[entry] for entry in sorted(functions) if functions[entry] != 0}
    return functions


def registered_addresses(source: str) -> list[int]:
    """Runtime addresses of the active registrations (GT_DECOMP* and the shorthand macros) in a source text."""
    return [int(m.group(1) or m.group(2), 16) for m in _REGISTRATION.finditer(source)]


def decompiled_functions(src: Path) -> dict[int, str]:
    """ELF vaddr -> "sdk" or "game" for every GT_DECOMP registration under `src`."""
    found: dict[int, str] = {}
    for path in sorted(src.rglob("*.cpp")):
        kind = "sdk" if path.relative_to(src).parts[0] in SDK_DIRS else "game"
        for runtime in registered_addresses(path.read_text()):
            if runtime < LOAD_BASE:
                raise ValueError(f"{path}: GT_DECOMP address {runtime:#010x} is below the load base")
            found[runtime - LOAD_BASE] = kind
    return found


def load_proven(path: Path) -> dict[int, str]:
    """config/proven.txt: ADDRESS<TAB>complete|bounded:N<TAB>tool version<TAB>date per line (runtime addresses,
    as tools.equiv prints them) -> {ELF vaddr: "complete" or "bounded:N"}."""
    proven = {}
    for line in path.read_text().splitlines():
        if line.strip() and not line.startswith("#"):
            address, bound = line.split("\t")[:2]
            proven[int(address, 16) - LOAD_BASE] = bound
    return proven


def load_scripted(path: Path) -> dict[int, str]:
    """config/scripted.txt: ADDRESS<TAB>note per line (runtime addresses, as the synthetic report prints them) ->
    {ELF vaddr: note}. Functions whose only verification is a synthetic case in which the harness answered a blocking import
    (docs/superpowers/specs/2026-12-21-synth-blocking-imports-design.md): a weaker tier, never merged into another count."""
    scripted = {}
    for line in path.read_text().splitlines():
        if line.strip() and not line.startswith("#"):
            address, _, note = line.partition("\t")
            scripted[int(address, 16) - LOAD_BASE] = note.strip()
    return scripted


def names_in(src: Path) -> dict[int, str]:
    """ELF vaddr -> name of the functions under `src` that are not called func_ADDRESS."""
    from tools.signature_header import definitions

    found = {address: d.name for path in sorted(src.rglob("*.cpp")) for address, d in definitions(path.read_text()).items()}
    return {address - LOAD_BASE: name for address, name in found.items() if name != f"func_{address:08X}"}


def import_stub_entries(functions: Iterable[int], elf: bytes) -> set[int]:
    """ELF vaddrs of the functions that lie in `.sceStub.text` (Sony import stubs, never decompilation targets)."""
    from tools.import_stubs import stub_range  # imported here: tools.import_stubs imports this module

    start, end = stub_range(elf)
    return {entry for entry in functions if start <= entry + LOAD_BASE < end}


def report(functions: Mapping[int, int], decompiled: Mapping[int, str],
           proven: Mapping[int, str] | None = None, imports: Collection[int] = (),
           fuzzed: Mapping[int, str] | None = None, scripted: Mapping[int, str] | None = None,
           names: Collection[int] | None = None, kinds: Mapping[int, str] | None = None, classes: Mapping[int, str] | None = None,
           replaced: Collection[int] = ()) -> list[str]:
    stubs = set(imports) & set(functions)
    functions = {entry: size for entry, size in functions.items() if entry not in stubs}
    total_bytes = sum(functions.values())
    done = {entry: kind for entry, kind in decompiled.items() if entry in functions}
    done_bytes = sum(functions[entry] for entry in done)
    lines = [
        f"functions: {len(done)} / {len(functions)} decompiled ({100.0 * len(done) / max(1, len(functions)):.3f} %)",
        f"bytes: {done_bytes} / {total_bytes} ({100.0 * done_bytes / max(1, total_bytes):.3f} %)",
    ]
    for kind in ("game", "sdk"):
        entries = [entry for entry, k in done.items() if k == kind]
        lines.append(f"  {kind}: {len(entries)} functions, {sum(functions[e] for e in entries)} bytes")
    if instead := [entry for entry in replaced if entry in functions and entry not in done]:  # config/replaced.txt: the platform's C++ does their work
        lines.append(f"replaced by C++ of our own, not decompiled: {len(instead)} functions, {sum(functions[entry] for entry in instead)} bytes")
    if proven is not None:
        bounds = [bound for entry, bound in proven.items() if entry in done]
        complete = bounds.count("complete")
        lines.append(f"verified by proof: {len(bounds)} (complete {complete}, bounded {len(bounds) - complete})")
    if fuzzed is not None:  # config/fuzzed.txt (tools.equiv.fuzz): differential fuzzing, never counted as a proof
        lines.append(f"verified by fuzzing: {sum(1 for entry in fuzzed if entry in done)} (not proofs)")
    if scripted is not None:  # config/scripted.txt: verified only through scripted imports (weaker than a plain synthetic case)
        lines.append(f"verified through scripted imports: {sum(1 for entry in scripted if entry in done)} (weaker tier)")
    if names is not None:  # `kinds`: of the ones that config/names.tsv gives. A name of ours says what the code does, not what the authors called it
        known = [(kinds or {}).get(entry, "") for entry in names if entry in functions]
        lines.append(f"with a name: {len(known)} / {len(functions)} ({100.0 * len(known) / max(1, len(functions)):.1f} %): {known.count('game')} of the game, "
                     f"{known.count('library')} of a public library, {known.count('ours')} ours, {known.count('')} of the tables from before")
        if isinstance(names, Mapping) and (half := sum(names[entry].startswith("Class_") for entry in names if entry in functions)):
            lines.append(f"  {half} of them say what they do for a class that has no name yet (Class_ADDRESS)")
    if classes:  # config/classes.tsv: the method tables and the constructors say whose a function is
        known = [classes[entry] for entry in classes if entry in functions]
        lines.append(f"of a class with a name: {len(known)} / {len(functions)} ({100.0 * len(known) / max(1, len(functions)):.1f} %), {len(set(known))} classes")
    if stubs:
        lines.append(f"imports: {len(stubs)} Sony import stubs (.sceStub.text), not decompilation targets")
    for entry in sorted(set(decompiled) - set(functions)):
        if entry in stubs:
            lines.append(f"warning: {entry + LOAD_BASE:#010x} is an import stub (.sceStub.text), "
                         "not a decompilation target")
        else:
            lines.append(f"warning: {entry + LOAD_BASE:#010x} is not a known function entry")
    return lines


def main(argv: Sequence[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--functions", type=Path, default=Path("recomp/analysis/functions.tsv"))
    parser.add_argument("--src", type=Path, default=Path("src"))
    parser.add_argument("--proven", type=Path, default=Path("config/proven.txt"))
    parser.add_argument("--fuzzed", type=Path, default=Path("config/fuzzed.txt"))
    parser.add_argument("--scripted", type=Path, default=Path("config/scripted.txt"))
    parser.add_argument("--replaced", type=Path, default=Path("config/replaced.txt"))
    parser.add_argument("--names", type=Path, default=Path("config/names.tsv"))
    parser.add_argument("--classes", type=Path, default=Path("config/classes.tsv"))
    parser.add_argument("--elf", type=Path, default=Path("extracted/EBOOT.elf"))
    args = parser.parse_args(argv)
    if not args.functions.is_file():
        print(f"{args.functions} not found: export it with tools/ghidra_scripts/ExportFunctions.java "
              "(docs/COMPILAR.md §8)", file=sys.stderr)
        return 1
    proven = load_proven(args.proven) if args.proven.is_file() else None
    fuzzed = load_proven(args.fuzzed) if args.fuzzed.is_file() else None  # same line format
    scripted = load_scripted(args.scripted) if args.scripted.is_file() else None
    replaced = load_scripted(args.replaced) if args.replaced.is_file() else {}  # same line format
    kinds = {}
    if args.names.is_file():
        from tools.names import read_table

        kinds = {address - LOAD_BASE: name.kind for address, name in read_table(args.names.read_text()).items()}
    functions = load_functions(args.functions)
    imports: set[int] = set()
    classes: dict[int, str] = {}
    if args.elf.is_file():
        imports = import_stub_entries(functions, args.elf.read_bytes())
        if args.classes.is_file():
            from tools import classes as table

            sources = (path.read_text() for path in sorted(args.src.rglob("*.cpp")))
            found = table.classes_of_functions(table.load_program(args.elf, args.functions), table.read_table(args.classes.read_text()), sources, table.GLOBALS.read_text())
            classes = {address - LOAD_BASE: name for address, name in found.items()}
    else:
        print(f"{args.elf} not found: import stubs counted as functions (tools.extract)", file=sys.stderr)
    for line in report(functions, decompiled_functions(args.src), proven, imports, fuzzed, scripted, names_in(args.src), kinds, classes, replaced):
        print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
