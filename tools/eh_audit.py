"""Check that each decompiled function with an `.eh_frame` FDE lays out the frame the guest unwinder reads.

A throw through a decompiled frame is unwound by the guest libgcc using the FDE of the original function: the frame size and
the slots where `ra`, `s0-s7` and `fp` were saved. The differential gate compares neither (the harness ignores the stack below
the entry sp), so a body whose frame differs passes it and breaks unwinding (FINDINGS, 2026-12-16; spec
`docs/superpowers/specs/2026-12-21-synth-exceptions-design.md`, stage 0). Findings:

  no-frame    the body has no `GuestFrame` although the FDE has a frame
  frame-size  its `GuestFrame` size differs from the FDE's
  unsaved     a register the CFI saves has no store at its slot (`put(rt, frame.at(OFF), G[R])` or `Saved(... {R, OFF})`)

It is a lint like `tools.call_audit`: linear text analysis, so each hit is read against `tools.disasm`.

    .venv/bin/python -m tools.eh_audit [FILE.cpp ...]     # default: every src/**/*.cpp
"""

from __future__ import annotations

import argparse
import re
import sys
from collections.abc import Sequence
from dataclasses import dataclass
from pathlib import Path

from tools.call_audit import function_bodies
from tools.eh_frames import Fde, fdes_of_elf
from tools.family_members import TextImage
from tools.progress import LOAD_BASE, load_functions, registered_addresses

_NUMBER = r"(0[xX][0-9A-Fa-f]+|\d+)[uU]?"
_FRAME = re.compile(r"GuestFrame\s+\w+\(\s*ctx\s*,\s*" + _NUMBER + r"\s*\)")
_FRAME_ANY = re.compile(r"GuestFrame\s+\w+\(")
_STORE = re.compile(r"\w+\(\s*rt\s*,\s*\w+\.at\(\s*" + _NUMBER + r"\s*\)\s*,\s*(?:\bG|ctx\.gpr)\[(\d+)\]\s*\)")
_SAVED = re.compile(r"\bSaved\s+\w+\(")
_PAIR = re.compile(r"\{\s*" + _NUMBER + r"\s*,\s*" + _NUMBER + r"\s*\}")
_HELPER_CALL = re.compile(r"\b(\w+)\(\s*rt\s*,\s*ctx\s*,[^;]*\bframe\b")
_REG_NAMES = {**{16 + i: f"s{i}" for i in range(8)}, 30: "fp", 31: "ra"}


THROW = 0x08B62498  # the `__cxa_throw`-like routine every throw goes through (spec, "What breaks today")


@dataclass(frozen=True)
class Finding:
    path: str
    address: int
    kind: str
    detail: str
    throws: bool = False  # the function can reach THROW through direct calls: an exception may cross this frame

    def __str__(self) -> str:
        return f"{self.path}: func_{self.address:08X} {self.kind} {self.detail}" + (" [reaches throw]" if self.throws else "")


def _name(reg: int) -> str:
    return f"{_REG_NAMES[reg]} (r{reg})" if reg in _REG_NAMES else f"r{reg}"


def _helper_texts(source: str, body: str) -> str:
    """Bodies of the functions in `source` that `body` hands its frame to."""
    texts = []
    for name in {m.group(1) for m in _HELPER_CALL.finditer(body)}:
        match = re.search(rf"^[^\n;{{}}]*\b{re.escape(name)}\([^)]*\)[^;{{]*\{{", source, re.MULTILINE)
        if match:
            end = source.find("\n}\n", match.end())
            texts.append(source[match.end():end if end >= 0 else len(source)])
    return "\n".join(texts)


def stores(text: str) -> list[tuple[int, int]]:
    """(frame offset, register) of every store of a register into a frame slot in `text`."""
    found = [(int(m.group(1), 0), int(m.group(2))) for m in _STORE.finditer(text)]
    for match in _SAVED.finditer(text):
        end = text.find(");", match.end())
        found += [(int(m.group(2), 0), int(m.group(1))) for m in _PAIR.finditer(text[match.end():end])]
    return found


def _audit_body(path: str, address: int, body: str, source: str, fde: Fde) -> list[Finding]:
    frame = _FRAME.search(body)
    if frame is None:
        if _FRAME_ANY.search(body):  # a size that is not a literal: not judged here
            return []
        return [Finding(path, address, "no-frame", f"FDE frame 0x{fde.frame_size:X}")] if fde.frame_size else []
    found = []
    size = int(frame.group(1), 0)
    if size != fde.frame_size:
        found.append(Finding(path, address, "frame-size", f"body 0x{size:X}, FDE 0x{fde.frame_size:X}"))
    written = stores(body + "\n" + _helper_texts(source, body))
    for reg, slot in sorted(fde.slots.items()):
        if (slot, reg) in written:
            continue
        elsewhere = sorted(offset for offset, r in written if r == reg)
        where = f", stored at +0x{elsewhere[0]:X}" if elsewhere else ""
        found.append(Finding(path, address, "unsaved", f"{_name(reg)} at +0x{slot:X}{where}"))
    return found


def call_targets(words: Sequence[int], entry: int) -> set[int]:
    """ELF vaddrs `jal`/`j` in `words` (the function at ELF vaddr `entry`) transfer to, other than itself."""
    return {(word & 0x3FFFFFF) << 2 for word in words if word >> 26 in (2, 3)} - {entry}


def reaching(graph: dict[int, set[int]], goal: int) -> set[int]:
    """Functions of `graph` (entry -> direct callees) that reach `goal`, `goal` included."""
    callers: dict[int, set[int]] = {}
    for caller, callees in graph.items():
        for callee in callees:
            callers.setdefault(callee, set()).add(caller)
    found, todo = {goal}, [goal]
    while todo:
        for caller in callers.get(todo.pop(), ()):
            if caller not in found:
                found.add(caller)
                todo.append(caller)
    return found


def audit_source(source: str, fdes: dict[int, Fde], path: str, throwing: set[int] | frozenset[int] = frozenset()) -> list[Finding]:
    """Findings for every `func_ADDR` body of `source` whose original has an FDE (`fdes` keyed by ELF vaddr)."""
    found = []
    for address, body in sorted(function_bodies(source).items()):
        fde = fdes.get(address - LOAD_BASE)
        if fde is not None and not fde.variable:
            found += [Finding(f.path, f.address, f.kind, f.detail, address - LOAD_BASE in throwing)
                      for f in _audit_body(path, address, body, source, fde)]
    return found


def registered_with_fde(source: str, fdes: dict[int, Fde]) -> list[int]:
    """Runtime addresses registered in `source` whose original has an FDE."""
    return [a for a in registered_addresses(source) if a - LOAD_BASE in fdes]


def unaudited(source: str, fdes: dict[int, Fde]) -> list[int]:
    """Bodies with an FDE whose frame size is not a literal (the audit cannot judge them)."""
    return [a for a, body in sorted(function_bodies(source).items())
            if a - LOAD_BASE in fdes and _FRAME.search(body) is None and _FRAME_ANY.search(body)]


def audited(source: str, fdes: dict[int, Fde]) -> list[int]:
    """Runtime addresses of the `func_ADDR` bodies of `source` that `audit_source` judges (an FDE with a fixed frame)."""
    return [a for a in sorted(function_bodies(source)) if a - LOAD_BASE in fdes and not fdes[a - LOAD_BASE].variable]


def load_fdes(elf: Path) -> list[Fde]:  # pragma: no cover - thin wrapper over the parser
    return fdes_of_elf(elf.read_bytes())


def load_throwing(elf: Path, functions_tsv: Path) -> set[int]:  # pragma: no cover - needs the user's dump
    """ELF vaddrs of the functions that reach THROW through direct calls."""
    image = TextImage.from_elf(elf.read_bytes())
    graph = {entry: call_targets(image.function(entry, size)[0], entry)
             for entry, size in load_functions(functions_tsv).items()
             if size and image.base <= entry and entry - image.base + size <= len(image.text)}
    return reaching(graph, THROW - LOAD_BASE)


def main(argv: Sequence[str] | None = None) -> int:
    parser = argparse.ArgumentParser(prog="tools.eh_audit", description=__doc__.splitlines()[0])
    parser.add_argument("files", nargs="*", type=Path)
    parser.add_argument("--elf", type=Path, default=Path("extracted/EBOOT.elf"))
    parser.add_argument("--functions-tsv", type=Path, default=Path("recomp/analysis/functions.tsv"))
    args = parser.parse_args(argv)
    throwing = load_throwing(args.elf, args.functions_tsv)
    fdes = {f.start: f for f in load_fdes(args.elf)}
    files = args.files or sorted(Path("src").rglob("*.cpp"))
    findings: list[Finding] = []
    registered: set[int] = set()
    skipped: set[int] = set()
    judged: set[int] = set()
    for path in files:
        source = path.read_text()
        findings += audit_source(source, fdes, str(path), throwing)
        registered.update(registered_with_fde(source, fdes))
        skipped.update(unaudited(source, fdes))
        judged.update(audited(source, fdes))
    for finding in findings:
        print(finding)
    print(f"eh audit: {len(files)} files, {len(registered)} decompiled functions with an FDE "
          f"({len(judged)} judged: a func_ADDR body and a fixed frame; {len(skipped)} with a non-literal frame size not judged), "
          f"{len(findings)} findings "
          f"({sum(f.throws for f in findings)} in functions that reach the throw)")
    return 1 if findings else 0


if __name__ == "__main__":  # pragma: no cover
    sys.exit(main())
