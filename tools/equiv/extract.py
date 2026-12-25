"""Extract one game function from a recompiled unit (recomp/generated/generated_unit_NNNN.cpp).

The recompiler emits each unit as one C++ function of labelled blocks (`L_XXXXXXXX:`) behind a local dispatcher. For
the function [start, end) this keeps every block in the range and rewrites its control transfers
(spec docs/superpowers/specs/2026-12-03-formal-equivalence-design.md, "The original side"):

- a call (any transfer right after `ctx.gpr[31]` is set to a constant: `jal`, `jalr`, chained direct, or a `goto`
  into another function of the same unit) -> `equiv_orig_call(rt, ctx, TARGET); goto L_<return address>;`;
- a tail jump out (`j` to an address outside the unit, or to the start of another function in it, with no return
  address set) -> the call, then exit;
- `jr $ra` -> exit (`return;`): the harness compares the final $ra, so a wrong return address is still caught;
- `jr $reg` (not $ra) with no return address set, when the asm shows its target is loaded from memory that is not a
  relocated table or passed in by the caller (`register_jumps_are_tail_calls`: a virtual tail call,
  `lw $t9, slot($vtable); jr $t9`, or a function pointer argument) -> the call to that dynamic target, then exit, as a
  tail jump out, assuming the target word-aligned as every code address is.

- a call whose return address is outside the function (`outside_is_tail`: the callee returns into the next function, as a
  call to something that never returns does) -> the call, then a tail jump to that address. A decompiled side that
  stops after such a call (the callee never returns) differs from this model, so a DIFFERENT verdict on a function
  with such a call is reported UNKNOWN (tools.equiv.__main__.prove): the difference may be only the callee returning;
- a `j`/`goto` outside the function (any address when `outside_is_tail`) -> a tail jump there;
- a jump table (`tables`, tools.equiv.tables): the table's words as the ELF holds them are constants of both runs
  (`rodata_prelude`: a read-only section), and the jump is a dispatch over the distinct targets;
- a function that runs past the end of its generated unit continues in the next unit (`later_units`).

Anything else that leaves the range or the understood idioms is reported in `unsupported` (the verdict is then
UNKNOWN, never PROVEN): other register jumps (jump tables included, until read-only data is modelled), jumps to labels
outside the function, runtime helpers the verification headers lack, falling through the end.
"""
from __future__ import annotations

import re
from collections.abc import Iterator, Mapping, Sequence
from dataclasses import dataclass, field
from pathlib import Path

import rabbitizer

from tools.family_members import R_MIPS_HI16, R_MIPS_LO16

LABEL = re.compile(r"^L_([0-9A-F]{8}):\s*$")
RA_CONST = re.compile(r"^\s*ctx\.gpr\[31\] = \(0x([0-9A-F]{8})u\);\s*$")
JUMP_TARGET_FROM = re.compile(r"^\s*jump_target = ctx\.gpr\[(\d+)\];\s*$")
PC_CONST = re.compile(r"^\s*ctx\.pc = 0x([0-9A-F]{8})u;\s*$")
PC_CONST_RETURN = re.compile(r"^\s*ctx\.pc = 0x([0-9A-F]{8})u; return;\s*$")
PC_JUMP_TARGET = re.compile(r"^\s*ctx\.pc = jump_target;\s*$")
CHAINED_CALL = re.compile(
    r"^\s*if \(rt\.invoke_chained_call\(ctx, &aot_mem\) && ctx\.pc == 0x([0-9A-F]{8})u\) goto L_([0-9A-F]{8});\s*$")
CHAINED_CALL_VOID = re.compile(r"^\s*\(void\)rt\.invoke_chained_call\(ctx, &aot_mem\);\s*$")  # the return label is in another unit
CHAINED_DIRECT = re.compile(
    r"^\s*if \(rt\.invoke_chained_direct<[^>]*, 0x([0-9A-F]{8})u>\(ctx, &aot_mem\)"
    r" && ctx\.pc == 0x([0-9A-F]{8})u\) goto L_([0-9A-F]{8});\s*$")
CHAINED_DIRECT_TAIL = re.compile(
    r"^\s*\(void\)rt\.invoke_chained_direct<[^>]*, 0x([0-9A-F]{8})u>\(ctx, &aot_mem\); return;\s*$")
GOTO = re.compile(r"^(\s*)goto L_([0-9A-F]{8});\s*$")
RETURN = re.compile(r"^\s*return;\s*$")
LOCAL_DISPATCH_LINES = (
    re.compile(r"^\s*local_pc = jump_target;\s*$"),
    re.compile(r"^\s*if \(\+\+local_transfers < \d+u\) \{ entry_id = 0u; goto LOCAL_DISPATCH; \}\s*$"),
)
SPILL = re.compile(r"^\s*aot_mem\.aot_store32\(ctx\.gpr\[29\] \+ static_cast<std::uint32_t>\((\d+)\), ctx\.gpr\[(\d+)\]\);\s*$")
# swc1 of a callee-saved float ($f20-$f31): a spill slot too (the decompiled side keeps the float in SavedFloat).
FLOAT_SPILL = re.compile(
    r"^\s*aot_mem\.aot_store32\(ctx\.gpr\[29\] \+ static_cast<std::uint32_t>\((\d+)\), "
    r"std::bit_cast<std::uint32_t>\(ctx\.fpr\[(2\d|3[01])\]\)\);\s*$")
FLOAT_ASSIGN = re.compile(r"^\s*ctx\.fpr\[(\d+)\] = ")
ASSIGN = re.compile(r"^\s*ctx\.gpr\[(\d+)\] = ")
# Callee-saved registers whose prologue stores are the caller's private spill slots: $s0-$s7, $fp, $ra.
CALLEE_SAVED = frozenset({16, 17, 18, 19, 20, 21, 22, 23, 30, 31})
# GuestMemory as tools/equiv/include/psprecomp/runtime.hpp provides it.
MEMORY_API = frozenset({
    "load8", "load16", "load32", "store8", "store16", "store32",
    "aot_load8", "aot_load16", "aot_load32", "aot_store8", "aot_store16", "aot_store32",
    "aot_load_word_left", "aot_load_word_right", "aot_store_word_left", "aot_store_word_right",
})
DISPATCH_WORDS = ("LOCAL_DISPATCH", "local_pc", "local_transfers", "entry_id", "recomp_unit_", "invoke_chained")
TOP_LEVEL = "    "


@dataclass
class Extracted:
    code: str                    # `inline void original_<START>(Runtime &rt, AllegrexContext &ctx)`
    calls: list[int | None]      # every call site's target in order (None: through a register); tail calls included
    continuations: list[int]     # return addresses of the non-tail calls
    unsupported: list[str]       # "<BLOCK>: <reason>"; non-empty -> UNKNOWN
    spill_offsets: list[int]     # prologue stores of callee-saved registers, offsets from the sp after the prologue
    frame_size: int = 0          # the prologue's sp adjustment (0: no frame)
    falls_into: list[int] = field(default_factory=list)  # a call returning into code outside: the tail it continues at
    prelude: str = ""            # text before everything else: the read-only words of a jump table (rodata_prelude)


def _indent(line: str) -> str:
    return line[: len(line) - len(line.lstrip())]


FRAME = re.compile(r"^\s*ctx\.gpr\[29\] = \(ctx\.gpr\[29\] \+ static_cast<std::uint32_t>\(-(\d+)\)\);\s*$")
SP_ACCESS = re.compile(r"aot_mem\.aot_(load|store)(8|16|32)\(ctx\.gpr\[29\] \+ static_cast<std::uint32_t>\((\d+)\)")


# A block on one line that only computes (mult, mul.s, div...): control goes on after it.
COMPUTATION = re.compile(r"^\s*\{ (?!.*(?:\bgoto\b|\breturn\b|\bctx\.pc\b|aot_store|branch_taken)).*\}\s*$")
COMPUTED = re.compile(r"\bctx\.(gpr|fpr)\[(\d+)\] = ")
STEP = re.compile(r"^\s*(?:goto L_([0-9A-F]{8});|ctx\.pc = 0x([0-9A-F]{8})u; return;)\s*$")


def _prologue(body: list[str], branch_slot: bool) -> Iterator[str]:
    """The lines of the first straight run of the function. A step to the label on the next line stays in it when
    nothing else reaches that label (the boundary of two recompiled units); `branch_slot`: the delay slot of the first
    branch belongs to it too, it runs on both paths (GCC fills it with a spill)."""
    text = "\n".join(body)
    lines = [line for line in body[1:] if line.strip()]
    in_branch = False
    skip_label = False
    for n, line in enumerate(lines):
        if skip_label:
            skip_label = False
            continue
        if branch_slot and not in_branch and line.strip().startswith("{ const bool branch_taken"):
            in_branch = True
            continue
        if (step := STEP.match(line)) and not in_branch and n + 1 < len(lines):
            target = step.group(1) or step.group(2)
            following = LABEL.match(lines[n + 1])
            if following and following.group(1) == target and text.count(f"goto L_{target};") == bool(step.group(1)):
                skip_label = True
                continue
        if COMPUTATION.match(line):
            yield line
            continue
        if LABEL.match(line) or line.strip().startswith(("{", "goto ", "ctx.pc", "if (", "(void)", "return;")):
            return
        yield line


def _frame_size(body: list[str]) -> int:
    for line in _prologue(body, branch_slot=False):
        if (frame := FRAME.match(line)):
            return int(frame.group(1))
    return 0


def _spill_accessors(line: str, low: int, high: int) -> str:
    """sp-relative accesses inside the spill area [low, high) use the spill accessors: the harness keeps every other
    access of the original out of that area (an input pointer into a frame's spill slots is no real input)."""
    return SP_ACCESS.sub(lambda m: (f"aot_mem.equiv_spill_{m.group(1)}{m.group(2)}(ctx.gpr[29] + "
                                    f"static_cast<std::uint32_t>({m.group(3)})")
                         if low <= int(m.group(3)) < high else m.group(0), line)


def _spill_offsets(body: list[str]) -> list[int]:
    """Offsets the prologue stores callee-saved registers at, before anything else writes them."""
    offsets: list[int] = []
    written: set[int] = set()
    written_floats: set[int] = set()  # a float assigned before its store holds no caller value
    sp_adjusted = False
    for line in _prologue(body, branch_slot=True):
        if COMPUTATION.match(line):
            assigned = {(kind, int(number)) for kind, number in COMPUTED.findall(line)}
            if ("gpr", 29) in assigned:
                break
            written |= {number for kind, number in assigned if kind == "gpr"}
            written_floats |= {number for kind, number in assigned if kind == "fpr"}
            continue
        if (store := SPILL.match(line)) and sp_adjusted and int(store.group(2)) in CALLEE_SAVED \
                and int(store.group(2)) not in written:
            offsets.append(int(store.group(1)))
        elif (fstore := FLOAT_SPILL.match(line)) and sp_adjusted and int(fstore.group(2)) >= 20 \
                and int(fstore.group(2)) not in written_floats:
            offsets.append(int(fstore.group(1)))
        elif (fassign := FLOAT_ASSIGN.match(line)):
            written_floats.add(int(fassign.group(1)))
        elif (assign := ASSIGN.match(line)):
            register = int(assign.group(1))
            if register == 29:
                if sp_adjusted:
                    break
                sp_adjusted = True
            written.add(register)
    return sorted(offsets)


KEPT_ACROSS_CALLS = frozenset({16, 17, 18, 19, 20, 21, 22, 23, 30})  # s0-s7, fp: a call leaves them as they were
INCOMING_ARGUMENTS = frozenset({4, 5, 6, 7, 8, 9, 10, 11})  # a0-a3, t0-t3 (EABI): a value the caller passed in


def _address_is_not_a_table(instructions: list, relocs: Mapping[int, int], targets: set[int], address: int,
                            index: int, registers: set[int]) -> bool:
    """Whether the registers a load at `index` builds its address from hold no relocated value: traced back along the
    straight-line path, each one ends in a load (a pointer read from memory: a vtable, an object's slot), the stack
    pointer, or an argument at the function's entry. A relocated `lui`/`addiu` (a table's address) or anything else
    not shown to be one of these fails."""
    registers = set(registers) - {0, 29}
    for back in range(index - 1, -1, -1):
        if not registers:
            return True
        earlier = instructions[back]
        if earlier.isBranchLikely():
            return False
        if earlier.isFunctionCall() or earlier.doesLink():
            registers -= {2, 3}  # $v0/$v1 are what the call returned: a value it produced, no relocated constant
            if not registers <= KEPT_ACROSS_CALLS:
                return False
        written = earlier.getDestinationGpr()
        if written is not None and written.value in registers:
            registers.discard(written.value)
            if (relocs.get(back, 0) & 0xFF) in (R_MIPS_HI16, R_MIPS_LO16):
                return False
            if earlier.uniqueId != rabbitizer.InstrId.cpu_lw:
                sources = ({earlier.rs.value} if earlier.readsRs() else set()) | \
                          ({earlier.rt.value} if earlier.readsRt() else set())
                if not sources:  # a constant (an unrelocated lui, li): a fixed address
                    return False
                registers |= sources - {0, 29}
        if address + 4 * back in targets and registers:
            return False
    return registers <= INCOMING_ARGUMENTS


def register_jump_kinds(words: Sequence[int], relocs: Mapping[int, int], address: int) -> list[bool]:
    """For each `jr` not via $ra of the function, in address order: whether it is a tail call (below), as opposed to a jump
    table's or anything not shown to be one. A function can hold both (a switch and a virtual tail call, 08B114CC).
    The function's words are at runtime `address`, `relocs` as TextImage.function gives them. A `jr` is a tail call when
    it jumps to a target read from memory that is not a table, or passed in by the caller. Following register moves back from the `jr` along its straight-line path (no branch target in between,
    no branch-likely whose nullified delay slot could skip a write, no call while the value is in a register a call
    may change), the value must come from a `lw` whose address is built from no relocated value
    (`_address_is_not_a_table`: a vtable slot, an object's field), or reach the function's entry in a0-a3. A jump
    table's address is relocated (`lw $a0, %lo(table)($v0)`, or `lui`/`addiu` then `addu` with the scaled index);
    anything not shown to be one of the accepted shapes counts as one. A path with a join in it (an `if` between the
    load and the jump, or a target chosen on two paths) is read by `_every_writer_is_not_a_table` instead."""
    instructions = [rabbitizer.Instruction(word, vram=address + 4 * index, category=rabbitizer.InstrCategory.R4000ALLEGREX)
                    for index, word in enumerate(words)]
    targets = {instruction.getBranchVramGeneric() for instruction in instructions if instruction.isBranch()} | {
        instruction.getInstrIndexAsVram() for instruction in instructions if instruction.isJumpWithAddress()}
    return [bool(_straight_path_is_not_a_table(instructions, relocs, targets, address, index)
                 or _every_writer_is_not_a_table(instructions, relocs, targets, address, index))
            for index, instruction in enumerate(instructions) if instruction.isJrNotRa()]


def register_jumps_are_tail_calls(words: Sequence[int], relocs: Mapping[int, int], address: int) -> bool:
    """Whether every `jr` not via $ra of the function is a tail call (`register_jump_kinds`): it jumps to a target read
    from memory that is not a table, or passed in by the caller."""
    return all(register_jump_kinds(words, relocs, address))


def _is_move(instruction) -> int | None:
    """The source register of `addu rd, rs, $zero` / `or`-style moves, else None."""
    if instruction.maybeIsMove() and instruction.uniqueId == rabbitizer.InstrId.cpu_addu and instruction.rt.value == 0:
        return instruction.rs.value
    if instruction.maybeIsMove() and instruction.uniqueId in (rabbitizer.InstrId.cpu_addu, rabbitizer.InstrId.cpu_or) \
            and instruction.rs.value == 0:
        return instruction.rt.value
    return None


def _straight_path_is_not_a_table(instructions: list, relocs: Mapping[int, int], targets: set[int], address: int,
                                  index: int) -> bool:
    register = instructions[index].rs.value
    if address + 4 * index in targets:
        return False
    for back in range(index - 1, -1, -1):
        earlier = instructions[back]
        if earlier.isBranchLikely():
            return False
        if (earlier.isFunctionCall() or earlier.doesLink()) and register not in KEPT_ACROSS_CALLS:
            return False
        if earlier.getDestinationGpr() is not None and earlier.getDestinationGpr().value == register:
            if (source := _is_move(earlier)) is not None:
                register = source
            elif earlier.uniqueId == rabbitizer.InstrId.cpu_lw and (relocs.get(back, 0) & 0xFF) != R_MIPS_LO16:
                return _address_is_not_a_table(instructions, relocs, targets, address, back, {earlier.rs.value})
            else:
                return False
        if address + 4 * back in targets:
            return False
    return register in INCOMING_ARGUMENTS


def _every_writer_is_not_a_table(instructions: list, relocs: Mapping[int, int], targets: set[int], address: int,
                                 index: int) -> bool:
    """The jump at `index` reads a value some write of the function produced (or the caller passed in a0-a3): every
    write of the register, and of the registers it is moved from, must be a move or a `lw` whose address is no table
    (`_address_is_not_a_table`), so whichever path reaches the jump, the target is a pointer read from memory, never a
    relocated table's word. A call between a write and the jump may change a register it does not keep
    (KEPT_ACROSS_CALLS), so such a write is refused; layout order stands for the flow."""
    pending = [instructions[index].rs.value]
    seen: set[int] = set()
    while pending:
        register = pending.pop()
        if register in seen:
            continue
        seen.add(register)
        writers = [n for n, earlier in enumerate(instructions)
                   if earlier.getDestinationGpr() is not None and earlier.getDestinationGpr().value == register]
        if not writers and register not in INCOMING_ARGUMENTS:
            return False
        for n in writers:
            earlier = instructions[n]
            if register not in KEPT_ACROSS_CALLS and any(
                    other.isFunctionCall() or other.doesLink() for other in instructions[n + 1:index]):
                return False
            if (source := _is_move(earlier)) is not None:
                pending.append(source)
            elif earlier.uniqueId == rabbitizer.InstrId.cpu_lw and (relocs.get(n, 0) & 0xFF) != R_MIPS_LO16:
                if not _address_is_never_a_table(instructions, relocs, {earlier.rs.value}):
                    return False
            else:
                return False
    return True


def _address_is_never_a_table(instructions: list, relocs: Mapping[int, int], registers: set[int]) -> bool:
    """`_address_is_not_a_table` for any path: whichever write of the registers (and of what they are computed from)
    reaches the load, none is a relocated value or a constant. The chain ends in a load (a pointer read from memory),
    the stack pointer, an incoming argument, or a call's result ($v0/$v1)."""
    pending = set(registers) - {0, 29}
    seen: set[int] = set()
    calls = any(instruction.isFunctionCall() or instruction.doesLink() for instruction in instructions)
    while pending:
        register = pending.pop()
        seen.add(register)
        writers = [n for n, earlier in enumerate(instructions)
                   if earlier.getDestinationGpr() is not None and earlier.getDestinationGpr().value == register]
        if not writers and register not in INCOMING_ARGUMENTS and not (calls and register in (2, 3)):
            return False
        for n in writers:
            earlier = instructions[n]
            if (relocs.get(n, 0) & 0xFF) in (R_MIPS_HI16, R_MIPS_LO16):
                return False
            if earlier.uniqueId == rabbitizer.InstrId.cpu_lw:
                continue
            sources = ({earlier.rs.value} if earlier.readsRs() else set()) | \
                      ({earlier.rt.value} if earlier.readsRt() else set())
            if not sources:
                return False  # a constant: a fixed address
            pending |= sources - {0, 29} - seen
    return True


def _gather_body(lines: list[str], first: int, start: int, end: int, later_units: Sequence[str]) -> list[str]:
    """The lines of the function [start, end): from its label to the end of the unit's function or the first label
    outside the range. A function can run past the end of its unit (a unit holds a fixed span of code): the next unit
    then goes on at its first label inside the range, skipping the dispatcher that precedes its blocks."""
    body: list[str] = []
    remaining = [unit.split("\n") for unit in later_units]
    position = first
    while True:
        for line in lines[position:]:
            label = LABEL.match(line)
            if label and not start <= int(label.group(1), 16) < end:
                return body
            if line.startswith("}"):
                break
            body.append(line)
        else:
            return body
        # the unit's function ended: carry on in the next unit when it holds blocks of the range
        while remaining:
            lines = remaining.pop(0)
            position = next((n for n, line in enumerate(lines)
                             if (m := LABEL.match(line)) and start <= int(m.group(1), 16) < end), -1)
            if position >= 0:
                break
        else:
            return body
        if next((m for line in lines[:position] if (m := LABEL.match(line))), None):
            return body  # a label before the first one in range lies outside it: the function ended


def rodata_prelude(tables: Mapping[int, int]) -> str:
    """Text for the start of the verification program: `equiv_rodata`, the read-only words of the function's jump tables
    (`tables`: runtime address -> word) keyed by RAM byte index, which both runs read as constants
    (tools/equiv/include/psprecomp/runtime.hpp). The ELF's `.rodata` is the RAM the game starts with and never
    changes, so a decompiled side that reads the table from memory and an original that jumps through it agree."""
    if not tables:
        return ""
    cases = "".join(f"    case 0x{(address & 0x1FFFFFFF) - 0x08000000:08X}u: word = 0x{value:08X}u; return true;\n"
                    for address, value in sorted(tables.items()))
    return ("#define EQUIV_RODATA 1\n#include <cassert>\n#include <cstdint>\n"
            "bool equiv_rodata(std::uint32_t ram_index, std::uint32_t &word) {\n    switch (ram_index) {\n"
            f"{cases}    default: return false;\n    }}\n}}\n")


def _table_jump(out: list[str], register: int, tables: Mapping[int, int], start: int, end: int, labels: set[int],
                outside_is_tail: bool, indent: str, calls: list, bad) -> bool:
    """`jr $register` through a jump table: the table's words are constants of both runs (`rodata_prelude`), so the
    original's own load reads them, and the jump becomes a dispatch over the table's distinct targets: a label of the
    function is a goto, an address outside it a tail jump, one inside the range without a label unsupported. A target
    that is none of them (the index left the table, where memory is arbitrary) fails the equality `equiv: jump table`,
    so a proof also shows the index stays in the table. Returns False (nothing emitted) unless the register was last
    written, in this block, by a load from memory."""
    load = re.compile(rf"^\s*ctx\.gpr\[{register}\] = \(aot_mem\.aot_load32\(.*\)\);\s*$")
    assign = re.compile(rf"^\s*ctx\.gpr\[{register}\] = ")
    for line in reversed(out):
        if LABEL.match(line):
            return False
        if assign.match(line):
            if not load.match(line):
                return False
            break
    else:
        return False
    targets = list(dict.fromkeys(tables.values()))
    keyword = ""
    for target in targets:
        if target in labels:
            body = f"goto L_{target:08X};"
        elif outside_is_tail and not start <= target < end:
            calls.append(target)
            body = f"{{ equiv_orig_call(rt, ctx, 0x{target:08X}u); return; }}"
        else:
            bad(f"jump table target L_{target:08X} outside the function")
            body = "return;"
        out.append(f"{indent}{keyword}if (jump_target == 0x{target:08X}u) {body}")
        keyword = "else "
    out.append(f"{indent}else {{\n#ifdef EQUIV_NO_TABLE_FAIL\n{indent}    __VERIFIER_assume(0);\n#else\n"
               f'{indent}    assert(0 && "equiv: jump table");\n#endif\n{indent}}}')
    return True


def extract_function(unit_text: str, start: int, end: int, function_starts: frozenset[int] = frozenset(),
                     register_tail_calls: bool = False, outside_is_tail: bool = False,
                     tables: Mapping[int, int] | None = None, later_units: Sequence[str] = (),
                     tail_jumps: Sequence[bool] | None = None) -> Extracted:
    """`function_starts` (from recomp/analysis/functions.tsv): a jump to one of them is a tail call.
    `register_tail_calls` (register_jumps_are_tail_calls on the function's asm): a `jr` not via $ra is a tail call.
    `outside_is_tail`: a jump, or the return address of a call, at an address outside [start, end) is a tail call (see
    the module doc). `tables` (address -> word, runtime addresses, from the read-only data): a `jr` through a register
    loaded from them is a jump table. `later_units`: the texts of the units that follow, for a function that runs
    past the end of its unit. `tail_jumps` (register_jump_kinds): per `jr` not via $ra, in order, whether it is a tail
    call; for a function that holds both those and jump tables. The recompiled code has as many such jumps as the asm,
    else the function is unsupported."""
    lines = unit_text.split("\n")
    name = f"{start:08X}"
    try:
        first = lines.index(f"L_{name}:")
    except ValueError:
        return Extracted("", [], [], [f"{name}: no label L_{name} in the unit"], [])
    body = _gather_body(lines, first, start, end, later_units)
    labels = {int(m.group(1), 16) for line in body if (m := LABEL.match(line))}

    out: list[str] = []
    calls: list[int | None] = []
    continuations: list[int] = []
    unsupported: list[str] = []
    block = start
    pending_ra: int | None = None
    jump_register: int | None = None
    falls_into: list[int] = []
    register_jumps = 0

    def bad(reason: str) -> None:
        unsupported.append(f"{block:08X}: {reason}")

    def call(indent: str, target: int | None, continuation: int, checked: int | None = None) -> None:
        if pending_ra != continuation or (checked is not None and checked != continuation):
            bad(f"call whose return address is not the constant set before it (L_{continuation:08X})")
        calls.append(target)
        continuations.append(continuation)
        text = "jump_target" if target is None else f"0x{target:08X}u"
        if continuation in labels:
            out.append(f"{indent}equiv_orig_call(rt, ctx, {text}); goto L_{continuation:08X};")
        elif outside_is_tail and not start <= continuation < end:
            # the callee returns into code outside the function: the original goes on there with the registers as
            # they are, which is a tail jump after the call
            calls.append(continuation)
            falls_into.append(continuation)
            out.append(f"{indent}equiv_orig_call(rt, ctx, {text}); equiv_orig_call(rt, ctx, 0x{continuation:08X}u); return;")
        else:
            bad(f"call continuation L_{continuation:08X} outside the function")
            out.append(f"{indent}equiv_orig_call(rt, ctx, {text}); goto L_{continuation:08X};")

    def tail(indent: str, target: int) -> None:
        if start <= target < end and target in labels:
            # a jump into a block of this function that the recompiler put in the next unit (the unit ended inside
            # the function, 08833FCC): the original goes on there, it calls nothing
            out.append(f"{indent}goto L_{target:08X};")
            return
        calls.append(target)
        out.append(f"{indent}equiv_orig_call(rt, ctx, 0x{target:08X}u); return;")

    def check_helpers(line: str) -> None:
        for helper in re.findall(r"\brt\.(\w+)", line):
            if helper != "memory":
                bad(f"unknown runtime helper rt.{helper}")
        for helper in re.findall(r"(?:\baot_mem|\brt\.memory\(\))\.(\w+)\(", line):
            if helper not in MEMORY_API:
                bad(f"unknown memory helper {helper}")
        if any(word in line for word in DISPATCH_WORDS):
            bad(f"recompiler dispatch not understood: {line.strip()}")

    i = 0
    while i < len(body):
        line = body[i]
        following = body[i + 1] if i + 1 < len(body) else ""
        after = body[i + 2] if i + 2 < len(body) else ""
        indent = _indent(line)
        if (label := LABEL.match(line)):
            block, pending_ra, jump_register = int(label.group(1), 16), None, None
        elif (ra := RA_CONST.match(line)):
            pending_ra = int(ra.group(1), 16)
        elif (register := JUMP_TARGET_FROM.match(line)):
            jump_register = int(register.group(1))
        elif any(pattern.match(line) for pattern in LOCAL_DISPATCH_LINES):
            i += 1
            continue
        elif PC_JUMP_TARGET.match(line) and (chained := CHAINED_CALL.match(following)) and RETURN.match(after):
            call(indent, None, int(chained.group(2), 16), int(chained.group(1), 16))
            pending_ra = None
            i += 3
            continue
        elif PC_JUMP_TARGET.match(line) and CHAINED_CALL_VOID.match(following) and RETURN.match(after) \
                and pending_ra is not None:
            call(indent, None, pending_ra)
            pending_ra = None
            i += 3
            continue
        elif PC_JUMP_TARGET.match(line) and RETURN.match(following):
            if jump_register != 31 and pending_ra is None:
                register_jumps += 1
            is_tail = register_tail_calls or (tail_jumps is not None and 0 < register_jumps <= len(tail_jumps)
                                              and tail_jumps[register_jumps - 1])
            if jump_register != 31 and is_tail and pending_ra is None:
                calls.append(None)
                # A code address is word-aligned (a jr anywhere else faults); this also keeps the target off the
                # harness's "no tail call" mark (SENTINEL_PC, 1) that the decompiled side's tail_call leaves alone.
                out.append(f"{indent}__VERIFIER_assume((jump_target & 3u) == 0u); "
                           "equiv_orig_call(rt, ctx, jump_target); return;")
                i += 2
                continue
            if jump_register != 31 and tables and pending_ra is None and not is_tail and \
                    _table_jump(out, jump_register, tables, start, end, labels, outside_is_tail, indent, calls, bad):
                i += 2
                continue
            if jump_register != 31:
                bad(f"register jump through ${jump_register} (jr not via ra: jump table or tail jump)")
            out.append(f"{indent}return;")
            i += 2
            continue
        elif (pc := PC_CONST.match(line)) and (chained := CHAINED_CALL.match(following)) and RETURN.match(after):
            call(indent, int(pc.group(1), 16), int(chained.group(2), 16), int(chained.group(1), 16))
            pending_ra = None
            i += 3
            continue
        elif (pc := PC_CONST.match(line)) and RETURN.match(following):
            if pending_ra is None:
                tail(indent, int(pc.group(1), 16))
            else:
                call(indent, int(pc.group(1), 16), pending_ra)
                pending_ra = None
            i += 2
            continue
        elif (pc := PC_CONST_RETURN.match(line)):
            if pending_ra is None:
                tail(indent, int(pc.group(1), 16))
            else:
                call(indent, int(pc.group(1), 16), pending_ra)
                pending_ra = None
            i += 1
            continue
        elif (direct := CHAINED_DIRECT.match(line)) and RETURN.match(following):
            call(indent, int(direct.group(1), 16), int(direct.group(3), 16), int(direct.group(2), 16))
            pending_ra = None
            i += 2
            continue
        elif (direct := CHAINED_DIRECT_TAIL.match(line)):
            tail(indent, int(direct.group(1), 16))
            i += 1
            continue
        elif (jump := GOTO.match(line)):
            target = int(jump.group(2), 16)
            if pending_ra is not None and jump.group(1) == TOP_LEVEL:
                call(indent, target, pending_ra)
                pending_ra = None
                i += 1
                continue
            if target not in labels and (target in function_starts or (outside_is_tail and not start <= target < end)):
                tail(indent, target)
                i += 1
                continue
            if target not in labels:
                bad(f"jump to L_{target:08X} outside the function")
        else:
            check_helpers(line)
        out.append(line)
        i += 1

    last = next((line.strip() for line in reversed(out) if line.strip() and not line.strip().startswith("//")), "")
    if not (last == "}" or last.endswith("return;") or GOTO.match(last) or re.search(r"; goto L_[0-9A-F]{8};$", last)):
        bad("falls through the end of the function")
    if tail_jumps is not None and register_jumps != len(tail_jumps):
        bad(f"register jump through $?: the asm has {len(tail_jumps)} `jr` not via ra, the recompiled code {register_jumps}")

    spills = _spill_offsets(body)
    if spills:
        out = [_spill_accessors(line, spills[0], spills[-1] + 4) for line in out]
    code = (f"inline void original_{name}(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {{\n"
            f"    auto &aot_mem = rt.memory();\n"
            f"    std::uint32_t jump_target = 0u;\n"
            f"    (void)aot_mem;\n"
            f"    (void)jump_target;\n"
            + "\n".join(out) + "\n}\n")
    return Extracted(code, calls, continuations, unsupported, spills, _frame_size(body), falls_into,
                     rodata_prelude(tables or {}) if any('equiv: jump table' in line for line in out) else "")


# Context members an original body may use besides the registers: none of them reads or writes ctx.gpr. A body with any
# other member is left as it is (registers_as_locals).
CONTEXT_MEMBERS = frozenset({"gpr", "fpr", "fpu_condition", "set_fpu_condition", "lo", "hi", "fpu_float_to_word_ct",
                             "pc"})
GPR = re.compile(r"\bctx\.gpr\[(\d+)\]")
ORIGINAL_CALL = re.compile(r"\bequiv_orig_call\(rt, ctx, ([^;]*)\);")
BRANCH_TEMPORARY = re.compile(r"^(\s*)\{ const bool branch_taken = (.*);\s*$")
BRANCH_TEST = "if (branch_taken) {"
CONDITION_OPERAND = re.compile(r"\bgpr_\d+\b|\bctx\.\w+(?:\[\d+\])?")
ASSIGNED = r"(?![\w\[])\s*(?:[-+*/%&|^]|<<|>>)?=(?!=)"  # after an operand: it is assigned (plain or compound)


def _condition_survives(condition: str, delay: list[str]) -> bool:
    """Whether the delay-slot lines leave every register the branch condition reads (and transfer no control)."""
    if "aot_" in condition or "memory()" in condition or "(rt" in condition:
        return False
    operands = set(CONDITION_OPERAND.findall(condition))
    for line in delay:
        if "branch_taken" in line or "equiv_orig_call" in line or "return" in line or "goto" in line \
                or LABEL.match(line):
            return False
        if "ctx.fpu_condition" in operands and "set_fpu_condition" in line:
            return False
        if any(re.search(re.escape(operand) + ASSIGNED, line) for operand in operands):
            return False
    return True


def inline_branch_conditions(code: str) -> str:
    """`{ const bool branch_taken = COND; DELAY...; if (branch_taken) {` -> `{ DELAY...; if (COND) {` when the delay
    slot leaves the registers COND reads: the same test on the same values. ESBMC's symbolic execution does not see
    through the temporary, so a loop exit behind it is never decided and the loop runs to the unwind bound."""
    lines = code.split("\n")
    out: list[str] = []
    i = 0
    while i < len(lines):
        temporary = BRANCH_TEMPORARY.match(lines[i])
        test = next((k for k in range(i + 1, min(i + 8, len(lines))) if lines[k].strip() == BRANCH_TEST), None) \
            if temporary else None
        if temporary and test is not None and _condition_survives(temporary.group(2), lines[i + 1:test]):
            out.append(f"{temporary.group(1)}{{")
            out.extend(lines[i + 1:test])
            out.append(lines[test].replace("if (branch_taken)", f"if ({temporary.group(2)})", 1))
            i = test + 1
            continue
        out.append(lines[i])
        i += 1
    return "\n".join(out)


def registers_as_locals(code: str) -> str:
    """The original's general registers as local variables (`gpr_N`), loaded from ctx at entry and copied back before
    every call (the oracle reads the arguments, sp and ra there and writes the callee's results) and every exit, then
    its branch conditions moved into their `if` (inline_branch_conditions). The same program: only this function
    touches the locals, and ctx holds them whenever anything else can look. ESBMC's symbolic execution folds a loop
    exit on plain variables only, never through an array element such as ctx.gpr[N]: kept in ctx, every loop of the
    original ran to the unwind bound, an infeasible path per iteration for the solver (docs/FINDINGS.md). A body that
    uses a context member outside CONTEXT_MEMBERS, or a register by a computed number, is returned unchanged."""
    if not set(re.findall(r"\bctx\.(\w+)", code)) <= CONTEXT_MEMBERS or re.search(r"\bctx\.gpr\[(?!\d+\])", code):
        return code  # a member that may use the registers, or a register whose number is not a constant
    used = sorted({int(n) for n in GPR.findall(code)})
    if not used:
        return inline_branch_conditions(code)
    to_ctx = " ".join(f"ctx.gpr[{n}] = gpr_{n};" for n in used)
    from_ctx = " ".join(f"gpr_{n} = ctx.gpr[{n}];" for n in used)
    signature, body = code.split("\n", 1)
    body = GPR.sub(lambda m: f"gpr_{m.group(1)}", body)
    body = ORIGINAL_CALL.sub(lambda m: f"{to_ctx} equiv_orig_call(rt, ctx, {m.group(1)}); {from_ctx}", body)
    body = re.sub(r"\breturn;", f"{{ {to_ctx} return; }}", body)
    declaration = "    std::uint32_t " + ", ".join(f"gpr_{n} = ctx.gpr[{n}]" for n in used) + ";"
    return inline_branch_conditions(f"{signature}\n{declaration}\n{body}")


def find_unit(generated_dir: Path, start: int) -> Path | None:
    """The generated unit that holds the label of `start`."""
    needle = f"\nL_{start:08X}:\n"
    for path in sorted(generated_dir.glob("generated_unit_*.cpp")):
        if needle in path.read_text(errors="replace"):
            return path
    return None
