"""The signature of every function, computed from the asm: how many integer and float arguments it reads and which results
its callers read (docs/superpowers/specs/2026-12-23-direct-calls-design.md).

EABI32: integer arguments in $a0-$a3, $t0-$t3, float ones in $f12-$f19, numbered apart; results in $v0, $v1 and $f0. A
register that is live at the entry of a function is an argument; one that is live after a call and may come from the callee
is a result somebody reads. Both follow from liveness inside each function, with the arguments of the callees and the
results the callers read iterated over the call graph until nothing changes.

What the numbers mean:
- `ints` / `floats` count up to the highest register read, so a function that reads only $a1 has two integer arguments.
- `most` is the same count when a call through a register is taken to read everything it could: where it is larger, the
  function may only hand an argument on to a callee nobody knows here.
- `known` says that every caller is known: something calls the function directly, and its address is in no relocated data
  word and in no `lui`/`addiu` pair (a pair that could build it is enough to say no).

A line of config/signatures_by_hand.tsv (ADDRESS, RESULT, INTS, FLOATS, reason) replaces the computed one.

Usage (from the repository root; reads extracted/EBOOT.elf and recomp/analysis/functions.tsv):
  .venv/bin/python -m tools.signatures            writes config/signatures.tsv
  .venv/bin/python -m tools.signatures --check    says whether it is out of date
  .venv/bin/python -m tools.signatures 08B54FB8   prints lines of it
"""

from __future__ import annotations

import argparse
import re
import struct
import sys
from collections import defaultdict
from collections.abc import Callable, Iterable, Mapping, Sequence
from dataclasses import dataclass, field
from pathlib import Path

from tools.call_audit import is_branch, is_likely
from tools.family_members import (R_MIPS_32, R_MIPS_HI16, R_MIPS_LO16, SHT_PRX_RELOC, TextImage, _sections)
from tools.platform_table import TABLE as IMPORTS
from tools.platform_table import read_table as read_platform
from tools.progress import LOAD_BASE, decompiled_functions, load_functions

TABLE = Path("config/signatures.tsv")
BY_HAND = Path("config/signatures_by_hand.tsv")
HEADER = """\
# tools/signatures.py writes this file from the asm; do not edit it (corrections: signatures_by_hand.tsv).
# address, result, integer arguments (`+`: and `...` after them), float arguments, the same two when unknown callees read all they can,
# results a caller reads or may read (v0 v1 f0), whether every caller is known, where the line comes from
"""

# Registers as one bit mask: $0-$31, then $f0-$f31.
FLOAT = 32
INT_ARGUMENTS = tuple(range(4, 12))
FLOAT_ARGUMENTS = tuple(range(FLOAT + 12, FLOAT + 20))
V0, V1, F0 = 1 << 2, 1 << 3, 1 << FLOAT


def mask(registers: Iterable[int]) -> int:
    return sum(1 << r for r in set(registers))


ARGUMENTS = mask(INT_ARGUMENTS + FLOAT_ARGUMENTS)
RESULTS = V0 | V1 | F0
CLOBBERED = mask([*range(2, 16), 24, 25, 31, *range(FLOAT, FLOAT + 20)])

_SHIFTS, _VARIABLE_SHIFTS = (0, 2, 3), (4, 6, 7)
_COMPARE = range(0x30, 0x40)


def effects(word: int) -> tuple[int, int]:
    """(registers read, registers written) of one instruction, as masks. `jal`/`jalr` say nothing of their callee."""
    op, rs, rt, rd = word >> 26, 1 << ((word >> 21) & 31), 1 << ((word >> 16) & 31), 1 << ((word >> 11) & 31)
    function = word & 63
    reads = writes = 0
    if op == 0:
        if function in _SHIFTS:
            reads, writes = rt, rd
        elif function in _VARIABLE_SHIFTS or 0x20 <= function <= 0x2D and function not in (0x28, 0x29):
            reads, writes = rs | rt, rd
        elif function in (8, 9):
            reads = rs
        elif function in (0x0A, 0x0B):  # movz, movn keep the old value
            reads, writes = rs | rt | rd, rd
        elif function in (0x10, 0x12):
            writes = rd
        elif function in (0x11, 0x13):
            reads = rs
        elif function in (0x16, 0x17):
            reads, writes = rs, rd
        elif function in (0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x2E, 0x2F):
            reads = rs | rt
    elif op in (1, 6, 7, 0x16, 0x17):
        reads = rs
    elif op in (4, 5, 0x14, 0x15):
        reads = rs | rt
    elif 8 <= op <= 14:
        reads, writes = rs, rt
    elif op == 15:
        writes = rt
    elif op in (0x10, 0x12):  # COP0; COP2: mfv / mtv
        kind = (word >> 21) & 31
        if kind in (0, 2, 3):
            writes = rt
        elif kind in (4, 6, 7):
            reads = rt
    elif op == 0x11:
        kind, fs, ft, fd = (word >> 21) & 31, rd << FLOAT, rt << FLOAT, 1 << (((word >> 6) & 31) + FLOAT)
        if kind == 0:
            reads, writes = fs, rt
        elif kind == 2:
            writes = rt
        elif kind == 4:
            reads, writes = rt, fs
        elif kind == 6:
            reads = rt
        elif kind in (16, 20):
            two = kind == 16 and (function < 4 or function in _COMPARE)
            reads = fs | ft if two else fs
            writes = 0 if function in _COMPARE else fd
    elif op == 0x1C:  # mfic / mtic
        if function == 0x24:
            writes = rt
        elif function == 0x26:
            reads = rt
    elif op == 0x1F:
        if function == 0:
            reads, writes = rs, rt
        elif function == 4:
            reads, writes = rs | rt, rt
        elif function == 0x20:
            reads, writes = rt, rd
    elif op in (0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x30):  # an lwl comes before its lwr: the two together keep nothing of the old value
        reads, writes = rs, rt
    elif op == 0x26:  # lwr completes what the lwl read
        reads, writes = rs | rt, rt
    elif op in (0x28, 0x29, 0x2A, 0x2B, 0x2E):
        reads = rs | rt
    elif op == 0x38:  # sc
        reads, writes = rs | rt, rt
    elif op == 0x31:
        reads, writes = rs, rt << FLOAT
    elif op == 0x39:
        reads = rs | rt << FLOAT
    elif op in (0x2F, 0x32, 0x35, 0x36, 0x3A, 0x3D, 0x3E):  # cache and the VFPU loads and stores
        reads = rs
    return reads & ~1, writes & ~1


def _vfpu_branch(word: int) -> bool:
    return word >> 26 == 0x12 and (word >> 21) & 31 == 8


@dataclass
class Flow:
    """What one function does with the registers. A call hangs on its delay slot: `calls[slot]` is (callee or None for one
    behind a register, index where it returns or None when it does not: a tail call)."""
    reads: list[int]
    writes: list[int]
    successors: list[list[int]]
    calls: dict[int, tuple[int | None, int | None]] = field(default_factory=dict)
    returns: set[int] = field(default_factory=set)
    passes: dict[int, int] = field(default_factory=dict)  # argument registers that a call behind a register surely gets (`with_passes`)


def flow(words: Sequence[int], address: int) -> Flow:
    """The control flow of a function at runtime `address`, delay slots included."""
    size = len(words)
    pairs = [effects(word) for word in words]
    result = Flow([r for r, _ in pairs], [w for _, w in pairs], [[] for _ in words])
    slots: set[int] = set()
    switches: list[int] = []

    def link(source: int, target: int) -> None:
        if source < size and 0 <= target < size and target not in result.successors[source]:
            result.successors[source].append(target)

    for index, word in enumerate(words):
        op, function, slot = word >> 26, word & 63, index + 1
        if op == 3 or op == 0 and function == 9:
            slots.add(slot)
            link(index, slot)
            result.calls[slot] = (((word & 0x3FFFFFF) << 2) + LOAD_BASE if op == 3 else None, index + 2)
        elif op == 2:
            slots.add(slot)
            link(index, slot)
            target = ((word & 0x3FFFFFF) << 2) + LOAD_BASE
            if address <= target < address + 4 * size:
                link(slot, (target - address) >> 2)
            else:
                result.calls[slot] = (target, None)
        elif op == 0 and function == 8:
            slots.add(slot)
            link(index, slot)
            if (word >> 21) & 31 == 31:
                result.returns.add(slot)
            else:
                switches.append(slot)
        elif is_branch(word) or _vfpu_branch(word):
            slots.add(slot)
            link(index, slot)
            offset = word & 0xFFFF
            link(slot, slot + (offset - 0x10000 if offset & 0x8000 else offset))
            if is_likely(word) or _vfpu_branch(word) and word >> 17 & 1:
                link(index, index + 2)
            elif op != 4 or (word >> 16) & 0x3FF:  # `b` is beq $zero, $zero
                link(slot, index + 2)
        elif index not in slots:
            link(index, index + 1)
    if switches:  # the cases of a jump table are the blocks nothing else leads to; without any, it is a tail call
        reached = {t for targets in result.successors for t in targets} | {after for _, after in result.calls.values() if after}
        cases = [i for i in range(1, size) if i not in reached]
        for slot in switches:
            if cases:
                for case in cases:
                    link(slot, case)
            else:
                result.calls[slot] = (None, None)
    return result


def _callers(flows: Mapping[int, Flow]) -> dict[int, set[int]]:
    callers: dict[int, set[int]] = defaultdict(set)
    for function, body in flows.items():
        for callee, _ in body.calls.values():
            if callee in flows:
                callers[callee].add(function)
    return callers


def _live(body: Flow, arguments: Mapping[int, int], results: int, unknown: int) -> tuple[int, dict[int, int]]:
    """(registers live at the entry, {callee: results read after a call to it}) of one function."""
    size = len(body.reads)
    live = [0] * size
    needs: dict[int, int] = {}
    changed = True
    while changed:
        changed = False
        for index in range(size - 1, -1, -1):
            out = results if index in body.returns else 0
            for target in body.successors[index]:
                out |= live[target]
            if index in body.calls:
                callee, back = body.calls[index]
                after = live[back] if back is not None and back < size else 0
                wanted = results if back is None else after & RESULTS
                out |= (unknown | body.passes.get(index, 0) if callee is None else arguments.get(callee, 0)) | after & ~CLOBBERED
                if callee is not None and wanted & ~needs.get(callee, 0):
                    needs[callee] = needs.get(callee, 0) | wanted
            value = body.reads[index] | out & ~body.writes[index]
            if value != live[index]:
                live[index], changed = value, True
    return (live[0] if size else 0) & ARGUMENTS, needs


def solve(flows: Mapping[int, Flow], unknown: int = 0, returned: Mapping[int, int] | None = None,
          imports: Mapping[int, int] | None = None, gives: Mapping[int, int] | None = None) -> tuple[dict[int, int], dict[int, int]]:
    """({function: argument registers it reads}, {function: results some caller reads}), at the fixed point over the call
    graph. `unknown` are the registers a callee behind a pointer is taken to read, `returned` the results that a function
    gives to callers nobody knows, `imports` the registers that the Sony imports read, and `gives` the only results that some
    functions have, whatever is read after them (a function that hands on its result seems to read all three)."""
    callers = _callers(flows)
    arguments: dict[int, int] = dict(imports or {})
    results: dict[int, int] = dict(returned or {})
    todo = set(flows)
    while todo:
        again: set[int] = set()
        for function in sorted(todo, reverse=True):
            entry, needs = _live(flows[function], arguments, results.get(function, 0), unknown)
            if entry & ~arguments.get(function, 0):
                arguments[function] = arguments.get(function, 0) | entry
                again |= callers[function]
            for callee, wanted in needs.items():
                wanted &= (gives or {}).get(callee, RESULTS)
                if callee in flows and wanted & ~results.get(callee, 0):
                    results[callee] = results.get(callee, 0) | wanted
                    again.add(callee)
        todo = again
    return arguments, results


def set_on_purpose(flows: Mapping[int, Flow], arguments: Mapping[int, int]) -> dict[int, int]:
    """{function: result registers that it writes and does not read itself}. A compiler drops a write nobody needs, so the value
    is for the caller: the function returns it, whatever its registration says."""
    found: dict[int, int] = {}
    for function, body in flows.items():
        size, changed, runs = len(body.reads), True, _unset(body, 0, lambda callee: 0).keys()
        live, after = [0] * size, [0] * size
        while changed:
            changed = False
            for index in range(size - 1, -1, -1):
                out = 0
                for target in body.successors[index]:
                    out |= live[target]
                if index in body.calls:
                    callee, back = body.calls[index]
                    out |= ARGUMENTS if callee is None else arguments.get(callee, 0)
                    out |= live[back] & ~CLOBBERED if back is not None and back < size else 0
                after[index], value = out, body.reads[index] | out & ~body.writes[index]
                if value != live[index]:
                    live[index], changed = value, True
        found[function] = mask(r for r in (2, 3, FLOAT) if any(body.writes[i] & ~after[i] & 1 << r for i in runs if i not in body.calls))
    return found


def _set_for(body: Flow, entry: int, arguments: Mapping[int, int]) -> dict[int, int]:
    """{index of a call: argument registers whose value nothing is known to read}: `entry` are the ones that come in like that, the
    rest are writes of this function."""
    size, changed = len(body.reads), True
    live, after = [0] * size, [0] * size
    while changed:
        changed = False
        for index in range(size - 1, -1, -1):
            out = 0
            for target in body.successors[index]:
                out |= live[target]
            if index in body.calls:
                callee, back = body.calls[index]
                out |= arguments.get(callee or 0, 0) | (live[back] & ~CLOBBERED if back is not None and back < size else 0)
            after[index], value = out, body.reads[index] | out & ~body.writes[index]
            if value != live[index]:
                live[index], changed = value, True
    states, work = {0: entry & ~live[0]} if size else {}, [0] if size else []
    left = {}
    while work:
        index = work.pop()
        state, targets = (states[index] & ~body.writes[index] | body.writes[index] & ~after[index]) & ARGUMENTS, body.successors[index]
        if index in body.calls:
            left[index] = left.get(index, 0) | state
            back = body.calls[index][1]
            state, targets = 0, [] if back is None else [back]
        for target in targets:
            if target < size and (target not in states or state & ~states[target]):
                states[target] = states.get(target, 0) | state
                work.append(target)
    return left


def with_passes(flows: Mapping[int, Flow], imports: Mapping[int, int] | None = None) -> None:
    """Notes what every call behind a register surely gets: the argument registers that the function sets for nothing else, and
    the ones before the last of them, which are arguments too: they hold what came in."""
    arguments, _ = solve(flows, imports=imports)
    for body in flows.values():
        if any(callee is None for callee, _ in body.calls.values()):
            for index, state in _set_for(body, 0, arguments).items():
                if body.calls[index][0] is None:
                    ints, floats = count(state, INT_ARGUMENTS), count(state, FLOAT_ARGUMENTS)
                    body.passes[index] = mask([*INT_ARGUMENTS[:ints], *FLOAT_ARGUMENTS[:floats]])


def handed_on(flows: Mapping[int, Flow], returns: set[int], imports: Mapping[int, int] | None = None) -> dict[int, int]:
    """{function: argument registers that it only hands on to a callee behind a pointer, and that some caller sets for nothing else}. The
    function never reads them, so its own asm does not tell them from what is left in the register; the caller does, because a compiler
    drops a write nobody needs. One that some other caller leaves unset is no argument: it is what was left in the register."""
    most, _ = solve(flows, ARGUMENTS, imports=imports)
    found: dict[int, int] = {}
    while True:
        arguments, _ = solve(flows, imports={**(imports or {}), **found})
        new: dict[int, int] = {}
        for function, body in flows.items():
            if not any(most.get(callee or 0, 0) & ~arguments.get(callee or 0, 0) for callee, _ in body.calls.values() if callee in flows):
                continue
            for index, state in _set_for(body, found.get(function, 0), arguments).items():
                callee = body.calls[index][0]
                given = state & most.get(callee or 0, 0) & ~arguments.get(callee or 0, 0) if callee in flows else 0
                if given:
                    new[callee or 0] = new.get(callee or 0, 0) | given
        trial = solve(flows, imports={**(imports or {}), **{f: found.get(f, 0) | new.get(f, 0) for f in found.keys() | new.keys()}})[0]
        junk = not_passed(flows, trial, returns)
        new = {f: given & ~junk.get(f, 0) for f, given in new.items() if given & ~junk.get(f, 0)}
        if not new:
            return found
        for function, given in new.items():
            found[function] = found.get(function, 0) | given


def _unset(body: Flow, entry: int, after: Callable[[int | None], int | None]) -> dict[int, int]:
    """{index: registers that may still be unset after that instruction}, for the instructions that can run. `entry` are the
    registers nothing has set at the start; `after(callee)` those that a call leaves unset, None when it never returns."""
    states = {0: entry} if body.reads else {}
    work = list(states)
    while work:
        index = work.pop()
        state, targets = states[index] & ~body.writes[index], body.successors[index]
        if index in body.calls:
            callee, back = body.calls[index]
            left = after(callee)
            targets = [] if back is None or left is None else [back]
            state = left or 0
        for target in targets:
            if target < len(body.reads) and (target not in states or state & ~states[target]):
                states[target] = states.get(target, 0) | state
                work.append(target)
    return {index: state & ~body.writes[index] for index, state in states.items()}


def returning(flows: Mapping[int, Flow]) -> set[int]:
    """The functions with a path to a return. The rest end in a throw or an abort: what follows a call to them does not run."""
    callers = _callers(flows)
    found: set[int] = set()
    todo = set(flows)
    while todo:
        again: set[int] = set()
        for function in todo - found:
            body = flows[function]
            runs = _unset(body, 0, lambda callee: None if callee in flows and callee not in found else 0)
            if any(i in body.returns or i in body.calls and body.calls[i][1] is None
                   and (body.calls[i][0] not in flows or body.calls[i][0] in found) for i in runs):
                found.add(function)
                again |= callers[function]
        todo = again
    return found


def left_unset(flows: Mapping[int, Flow], returns: set[int], gives: Mapping[int, int] | None = None) -> dict[int, int]:
    """{function: result registers that it can return with without having set them on the way}. Such a register holds what was
    there by chance, so it is no result: a compiled function that returns a value sets it on every path. A callee nobody
    knows is taken to set them all, and one of `gives` sets only those."""
    callers = _callers(flows)
    unset: dict[int, int] = {a: RESULTS & ~given for a, given in (gives or {}).items()}

    def after(callee: int | None) -> int | None:
        return None if callee in flows and callee not in returns else unset.get(callee or 0, 0)

    todo = set(flows)
    while todo:
        again: set[int] = set()
        for function in todo - (gives or {}).keys():
            body, out = flows[function], 0
            for index, state in _unset(body, RESULTS, after).items():
                if index in body.returns:
                    out |= state
                elif index in body.calls and body.calls[index][1] is None:
                    out |= after(body.calls[index][0]) or 0
            if out & ~unset.get(function, 0):
                unset[function] = unset.get(function, 0) | out
                again |= callers[function]
        todo = again
    return unset


def not_passed(flows: Mapping[int, Flow], arguments: Mapping[int, int], returns: set[int]) -> dict[int, int]:
    """{function: argument registers it reads although some caller calls it without having set them}. They are no parameters: the
    copy of an empty object (a tag, a comparator), or the registers that a function with `...` saves. After a call every
    argument register counts as unset, and at the entry those that are no parameter."""
    found: dict[int, int] = {}
    todo = set(flows)
    while todo:
        again: set[int] = set()
        for function in todo:
            body = flows[function]
            entry = ARGUMENTS & ~(arguments.get(function, 0) & ~found.get(function, 0))
            states = _unset(body, entry, lambda callee: None if callee in flows and callee not in returns else ARGUMENTS)
            for index in body.calls.keys() & states.keys():
                callee = body.calls[index][0]
                junk = states[index] & arguments.get(callee or 0, 0)
                if junk & ~found.get(callee or 0, 0):
                    found[callee or 0] = found.get(callee or 0, 0) | junk
                    again.add(callee or 0)
        todo = again & flows.keys()  # an import has no asm to go on with
    return found


def saved_from(words: Sequence[int]) -> int | None:
    """N when a function stores all the argument registers from the N-th on side by side in its frame: one with `...` after N
    parameters (va_start points there)."""
    at = {word >> 16 & 31: word & 0xFFFF for word in words if word >> 26 == 0x2B and word >> 21 & 31 == 29 and 4 <= word >> 16 & 31 <= 11}
    first = 11
    while first - 1 in at and 11 in at and at[first] - at[first - 1] == 4:
        first -= 1
    return first - 4 if first < 11 else None


def count(registers: int, order: Sequence[int]) -> int:
    """Arguments up to the last register of `order` in the mask."""
    return max((number + 1 for number, register in enumerate(order) if registers >> register & 1), default=0)


@dataclass(frozen=True)
class Signature:
    address: int
    result: str  # void, u32, float, pair
    ints: int
    floats: int
    most_ints: int
    most_floats: int
    read: str  # the results a known caller reads or an open function returns: "v0 v1 f0", "-" for none
    known: bool
    source: str = "asm"
    variadic: bool = False  # takes more integers after those, as many as each caller passes

    def line(self) -> str:
        return "\t".join([f"{self.address:08X}", self.result, f"{self.ints}{'+' * self.variadic}", str(self.floats), str(self.most_ints),
                          str(self.most_floats), self.read, "known" if self.known else "open", self.source])


RESULT_KINDS = ("void", "u32", "float", "pair")
_RESULT_REGISTERS = {"void": 0, "u32": V0, "float": F0, "pair": V0 | V1}
KIND_RESULTS = {"Void": 0, "Word": V0, "DoubleWord": V0 | V1, "Float": F0}  # gt::ReturnKind


def result_kind(read: int) -> str:
    """The result of a function from the registers somebody reads after it. One that gives a float leaves whatever it had in $v0 and
    $v1, and a caller that hands its own result on seems to read all three, so $f0 decides."""
    return "float" if read & F0 else "pair" if read & V1 else "u32" if read & V0 else "void"


_MACRO = re.compile(r"^#define (\w+)\([^)]*\)((?:[^\n]*\\\n)*[^\n]*)", re.MULTILINE)
_USE = re.compile(r"^[ \t]*([A-Z][A-Z0-9_]*)\(\s*0x([0-9A-Fa-f]{8})u?\s*[,)]", re.MULTILINE)
_KIND = re.compile(r"ReturnKind::(Void|Word|DoubleWord|Float)\b")
_BARE_KIND = re.compile(r",\s*(Void|Word|DoubleWord|Float)\s*\)")  # handed to a macro that writes `ReturnKind::` itself


def registered_kinds(source: str) -> dict[int, str]:
    """Runtime address -> ReturnKind of the registrations of a source file, also when a macro of that file (or one it uses)
    holds the kind."""
    from tools.contract_audit import registrations

    bodies = dict(_MACRO.findall(source))

    def kind(macro: str, seen: frozenset[str] = frozenset()) -> str | None:
        body = bodies.get(macro, "")
        kinds = set(_KIND.findall(body)) or set(_BARE_KIND.findall(body))
        if not kinds:
            kinds = {k for used in re.findall(r"\b[A-Z][A-Z0-9_]+\b", body) if used in bodies and used not in seen | {macro}
                     and (k := kind(used, seen | {macro}))}
        return kinds.pop() if len(kinds) == 1 else None

    found = {int(address, 16): k for macro, address in _USE.findall(source) if (k := kind(macro))}
    return found | {address: r.kind for address, r in registrations(source).items()}


def pointed_at(elf: bytes, segments: Sequence[int]) -> set[int]:
    """Every runtime address a relocated data word holds."""
    sections = _sections(elf)
    loaded = [s for _, s in sections if s[2] & 2 and s[1] != 8]  # SHF_ALLOC, not .bss
    found = set()
    for name, s in sections:
        if s[1] != SHT_PRX_RELOC or name == b".rel.text":
            continue
        for offset, info in struct.iter_unpack("<II", elf[s[4]:s[4] + s[5] // 8 * 8]):
            if info & 0xFF != R_MIPS_32:
                continue
            place = offset + segments[info >> 8 & 0xFF]
            home = next((x for x in loaded if x[3] <= place < x[3] + x[5]), None)
            if home is not None:
                word, = struct.unpack_from("<I", elf, home[4] + place - home[3])
                found.add((word + segments[info >> 16 & 0xFF] + LOAD_BASE) & 0xFFFFFFFF)
    return found


def built_in(words: Sequence[int], relocs: Mapping[int, int], segments: Sequence[int]) -> set[int]:
    """Every address the relocated `lui` / low half pairs of a function could build: any high half with any low one."""
    highs = {((words[i] & 0xFFFF) << 16) + segments[info >> 16 & 0xFF] for i, info in relocs.items() if info & 0xFF == R_MIPS_HI16}
    lows = {(words[i] & 0xFFFF) - (0x10000 if words[i] & 0x8000 else 0) for i, info in relocs.items() if info & 0xFF == R_MIPS_LO16}
    return {(high + low + LOAD_BASE) & 0xFFFFFFFF for high in highs for low in lows}


def _with_last_callees(flows: Mapping[int, Flow], purpose: Mapping[int, int]) -> dict[int, int]:
    """`purpose`, and what the callee that a function ends with (`j`) sets for it."""
    out = dict(purpose)
    changed = True
    while changed:
        changed = False
        for function, body in flows.items():
            handed = 0
            for callee, back in body.calls.values():
                handed |= out.get(callee or 0, 0) if back is None else 0
            if handed & ~out[function]:
                out[function], changed = out[function] | handed, True
    return out


def _declared(kind: int, purpose: int) -> int:
    """The results of a function with callers nobody knows: those of its registration, corrected by what the asm sets on purpose. The
    gate compares v0 alone for a `Word`, so a second word or a float that the registration forgot was never noticed."""
    if kind & F0 or purpose & F0 and not purpose & V0:
        return F0
    return kind | V1 if kind & V0 and purpose & V1 else kind


def signatures(image: TextImage, sizes: Mapping[int, int], registered: Mapping[int, str], stored: set[int],
               imports: Mapping[int, int] | None = None, silent: Iterable[int] = (),
               by_hand: Mapping[int, str] | None = None) -> dict[int, Signature]:
    """Runtime address -> signature of every function of `sizes` (ELF vaddr -> bytes). `by_hand`: the results that a line by hand
    gives, which count for the functions that hand them on as well. `silent`: the imports that return nothing."""
    gives = {a: _RESULT_REGISTERS[kind] for a, kind in (by_hand or {}).items()} | dict.fromkeys(silent, 0)
    outside: dict[int, Signature] = {}
    flows, built, saves = {}, set(stored), {}
    for vaddr, size in sizes.items():
        if not image.base <= vaddr < image.base + len(image.text):
            if vaddr + LOAD_BASE in registered:
                outside[vaddr + LOAD_BASE] = Signature(vaddr + LOAD_BASE, "void", 0, 0, 0, 0, "-", True)  # the compiler's .init and .fini
            continue  # else an import stub (.sceStub.text)
        words, relocs = image.function(vaddr, size)
        flows[vaddr + LOAD_BASE] = flow(words, vaddr + LOAD_BASE)
        saves[vaddr + LOAD_BASE] = saved_from(words)
        built |= built_in(words, relocs, image.segments)
    called = {callee for body in flows.values() for callee, _ in body.calls.values()}
    # A function with callers nobody knows returns what its registration declares, less what it may leave unset: so do the
    # callees it ends with.
    returns = returning(flows)
    unset = left_unset(flows, returns, gives)
    with_passes(flows, imports)
    handed = handed_on(flows, returns, imports)
    imports = {**(imports or {}), **handed}
    purpose = _with_last_callees(flows, set_on_purpose(flows, solve(flows, imports=imports)[0]))
    returned = {a: gives.get(a, _declared(KIND_RESULTS[registered[a]], purpose[a] & ~unset.get(a, 0)) & ~unset.get(a, 0)) for a in flows
                if a in registered and not (a in called and a not in built)}
    arguments, results = solve(flows, returned=returned, imports=imports, gives=gives)
    most, _ = solve(flows, ARGUMENTS, imports=imports)
    extra = not_passed(flows, arguments, returns)
    table = {}
    for address in sorted(flows):
        reads, at_most = (found.get(address, 0) & ~extra.get(address, 0) for found in (arguments, most))
        read = results.get(address, 0)
        known = address in called and address not in built
        names = " ".join(name for name, bit in (("v0", V0), ("v1", V1), ("f0", F0)) if read & bit)
        variadic = saves[address] is not None and extra.get(address, 0) >> INT_ARGUMENTS[-1] & 1 == 1
        table[address] = Signature(address, result_kind(read),
                                   saves[address] if variadic else count(reads, INT_ARGUMENTS), count(reads, FLOAT_ARGUMENTS),
                                   count(at_most, INT_ARGUMENTS), count(at_most, FLOAT_ARGUMENTS), names or "-", known, variadic=variadic)
    return table | outside


def read_table(path: Path) -> dict[int, Signature]:
    table = {}
    for line in path.read_text().splitlines():
        if line and not line.startswith("#"):
            a, result, ints, floats, most_ints, most_floats, read, known, source = line.split("\t")
            table[int(a, 16)] = Signature(int(a, 16), result, int(ints.rstrip("+")), int(floats), int(most_ints), int(most_floats), read,
                                          known == "known", source, ints.endswith("+"))
    return table


def read_imports(text: str) -> dict[int, int]:
    """config/platform.tsv: address of the stub -> the argument registers it reads, where somebody published them."""
    return {stub: mask(4 + n for n in i.registers()) for stub, i in read_platform(text).items() if i.arguments is not None}


def without_result(text: str) -> set[int]:
    """The imports of that file that return nothing."""
    return {stub for stub, i in read_platform(text).items() if i.result == "void"}


def converted_functions(source: str) -> set[int]:
    """The functions of a source file that GT_FUNCTION registers: their ReturnKind comes from the table."""
    return {int(address, 16) for address in re.findall(r"^GT_FUNCTION\(0x([0-9A-F]{8})u,", source, re.MULTILINE)}


def read_hand_lines(text: str, table: Mapping[int, Signature], converted: Iterable[int] = ()) -> dict[int, tuple[str, int, int]]:
    """signatures_by_hand.tsv: address -> (result, integer arguments, float arguments). `table` is what the asm gives alone: a line
    that corrects nothing is an error, but for the `converted` functions, whose registration already has what the line says."""
    out: dict[int, tuple[str, int, int]] = {}
    for number, line in enumerate(text.splitlines(), 1):
        if not line.strip() or line.startswith("#"):
            continue
        fields = line.split("\t")
        where = f"{BY_HAND}:{number}"
        if len(fields) != 5 or not fields[4].strip():
            raise ValueError(f"{where}: ADDRESS, RESULT, INTS, FLOATS and a reason, separated by tabs")
        address, result, ints, floats = int(fields[0], 16), fields[1], int(fields[2]), int(fields[3])
        if address not in table:
            raise ValueError(f"{where}: {fields[0]} is no function")
        if result not in RESULT_KINDS:
            raise ValueError(f"{where}: {result} is none of {', '.join(RESULT_KINDS)}")
        old = table[address]
        if address not in converted and (old.result, old.ints, old.floats) == (result, ints, floats):
            raise ValueError(f"{where}: {fields[0]} already has that signature")
        out[address] = result, ints, floats
    return out


def with_hand_lines(table: Mapping[int, Signature], lines: Mapping[int, tuple[str, int, int]]) -> dict[int, Signature]:
    """The table with the corrections of signatures_by_hand.tsv."""
    return dict(table) | {address: Signature(address, result, ints, floats, max(ints, table[address].most_ints),
                                             max(floats, table[address].most_floats), table[address].read, table[address].known, "hand",
                                             table[address].variadic)
                          for address, (result, ints, floats) in lines.items()}


def main(argv: Sequence[str] | None = None) -> int:
    parser = argparse.ArgumentParser(prog="tools.signatures", description=__doc__.splitlines()[0])
    parser.add_argument("addresses", nargs="*", metavar="ADDR", help="print these lines of the table instead of writing it")
    parser.add_argument("--check", action="store_true", help="exit 1 when the table is not what the asm gives")
    parser.add_argument("--elf", type=Path, default=Path("extracted/EBOOT.elf"))
    parser.add_argument("--functions-tsv", type=Path, default=Path("recomp/analysis/functions.tsv"))
    parser.add_argument("--src", type=Path, default=Path("src"))
    parser.add_argument("--table", type=Path, default=TABLE)
    parser.add_argument("--by-hand", type=Path, default=BY_HAND)
    parser.add_argument("--imports", type=Path, default=IMPORTS)
    args = parser.parse_args(argv)
    if args.addresses:
        table = read_table(args.table)
        for text in args.addresses:
            print(table[int(text, 16)].line() if int(text, 16) in table else f"{text}: not in {args.table}")
        return 0
    elf = args.elf.read_bytes()
    image = TextImage.from_elf(elf)
    kinds: dict[int, str] = {}
    converted: set[int] = set()
    for path in sorted(args.src.rglob("*.cpp")):
        kinds |= registered_kinds(source := path.read_text())
        converted |= converted_functions(source)
    unread = sorted({vaddr + LOAD_BASE for vaddr in decompiled_functions(args.src)} - kinds.keys())
    if unread:
        print(f"no return kind read for {len(unread)} registrations: {' '.join(f'{a:08X}' for a in unread[:8])}", file=sys.stderr)
        return 1
    given = (image, load_functions(args.functions_tsv), kinds, pointed_at(elf, image.segments),
             *((read_imports(text), without_result(text)) if (text := args.imports.read_text() if args.imports.is_file() else "") else ({}, set())))
    table = signatures(*given)
    if args.by_hand.is_file():
        lines = read_hand_lines(args.by_hand.read_text(), table, converted)
        table = with_hand_lines(signatures(*given, by_hand={a: result for a, (result, _, _) in lines.items()}), lines)
    text = HEADER + "".join(table[a].line() + "\n" for a in sorted(table))
    if args.check:
        same = args.table.is_file() and args.table.read_text() == text
        print(f"{args.table}: {'up to date' if same else 'out of date, run python -m tools.signatures'}")
        return 0 if same else 1
    args.table.write_text(text)
    print(f"{args.table}: {len(table)} functions, {sum(s.known for s in table.values())} with every caller known")
    return 0


if __name__ == "__main__":
    sys.exit(main())
