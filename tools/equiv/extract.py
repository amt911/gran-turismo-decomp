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

Anything else that leaves the range or the understood idioms is reported in `unsupported` (the verdict is then
UNKNOWN, never PROVEN): other register jumps (jump tables included, until read-only data is modelled), jumps to labels
outside the function, runtime helpers the verification headers lack, falling through the end.
"""
from __future__ import annotations

import re
from collections.abc import Mapping, Sequence
from dataclasses import dataclass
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


def _indent(line: str) -> str:
    return line[: len(line) - len(line.lstrip())]


FRAME = re.compile(r"^\s*ctx\.gpr\[29\] = \(ctx\.gpr\[29\] \+ static_cast<std::uint32_t>\(-(\d+)\)\);\s*$")
SP_ACCESS = re.compile(r"aot_mem\.aot_(load|store)(8|16|32)\(ctx\.gpr\[29\] \+ static_cast<std::uint32_t>\((\d+)\)")


def _frame_size(body: list[str]) -> int:
    for line in body[1:]:
        if (frame := FRAME.match(line)):
            return int(frame.group(1))
        if LABEL.match(line) or line.strip().startswith(("{", "goto ", "ctx.pc", "if (", "(void)", "return;")):
            break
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
    sp_adjusted = False
    in_branch = False
    for line in body[1:]:
        if line.strip().startswith("{ const bool branch_taken") and not in_branch:
            in_branch = True  # its delay slot still runs on both paths (GCC fills it with a spill)
            continue
        if LABEL.match(line) or line.strip().startswith(("{", "goto ", "ctx.pc", "if (", "(void)", "return;")):
            break
        if (store := SPILL.match(line)) and sp_adjusted and int(store.group(2)) in CALLEE_SAVED \
                and int(store.group(2)) not in written:
            offsets.append(int(store.group(1)))
        elif (assign := ASSIGN.match(line)):
            register = int(assign.group(1))
            if register == 29:
                if sp_adjusted:
                    break
                sp_adjusted = True
            written.add(register)
    return sorted(offsets)


KEPT_ACROSS_CALLS = frozenset({16, 17, 18, 19, 20, 21, 22, 23, 30})  # s0-s7, fp: a call leaves them as they were
INCOMING_ARGUMENTS = frozenset({4, 5, 6, 7})  # a0-a3: a value the caller passed in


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
        if (earlier.isFunctionCall() or earlier.doesLink()) and not registers <= KEPT_ACROSS_CALLS:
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


def register_jumps_are_tail_calls(words: Sequence[int], relocs: Mapping[int, int], address: int) -> bool:
    """Whether every `jr` not via $ra of the function (its words at runtime `address`, `relocs` as
    TextImage.function gives them) jumps to a target read from memory that is not a table, or passed in by the
    caller. Following register moves back from the `jr` along its straight-line path (no branch target in between,
    no branch-likely whose nullified delay slot could skip a write, no call while the value is in a register a call
    may change), the value must come from a `lw` whose address is built from no relocated value
    (`_address_is_not_a_table`: a vtable slot, an object's field), or reach the function's entry in a0-a3. A jump
    table's address is relocated (`lw $a0, %lo(table)($v0)`, or `lui`/`addiu` then `addu` with the scaled index);
    anything not shown to be one of the accepted shapes counts as one."""
    instructions = [rabbitizer.Instruction(word, vram=address + 4 * index, category=rabbitizer.InstrCategory.R4000ALLEGREX)
                    for index, word in enumerate(words)]
    targets = {instruction.getBranchVramGeneric() for instruction in instructions if instruction.isBranch()} | {
        instruction.getInstrIndexAsVram() for instruction in instructions if instruction.isJumpWithAddress()}
    for index, instruction in enumerate(instructions):
        if not instruction.isJrNotRa():
            continue
        register = instruction.rs.value
        if address + 4 * index in targets:
            return False
        for back in range(index - 1, -1, -1):
            earlier = instructions[back]
            if earlier.isBranchLikely():
                return False
            if (earlier.isFunctionCall() or earlier.doesLink()) and register not in KEPT_ACROSS_CALLS:
                return False
            if earlier.getDestinationGpr() is not None and earlier.getDestinationGpr().value == register:
                if earlier.maybeIsMove() and earlier.uniqueId == rabbitizer.InstrId.cpu_addu and earlier.rt.value == 0:
                    register = earlier.rs.value
                elif earlier.maybeIsMove() and earlier.uniqueId in (rabbitizer.InstrId.cpu_addu, rabbitizer.InstrId.cpu_or) \
                        and earlier.rs.value == 0:
                    register = earlier.rt.value
                elif earlier.uniqueId == rabbitizer.InstrId.cpu_lw and (relocs.get(back, 0) & 0xFF) != R_MIPS_LO16:
                    if not _address_is_not_a_table(instructions, relocs, targets, address, back, {earlier.rs.value}):
                        return False
                    break
                else:
                    return False
            if address + 4 * back in targets:
                return False
        else:
            if register not in INCOMING_ARGUMENTS:
                return False
    return True


def extract_function(unit_text: str, start: int, end: int, function_starts: frozenset[int] = frozenset(),
                     register_tail_calls: bool = False) -> Extracted:
    """`function_starts` (from recomp/analysis/functions.tsv): a jump to one of them is a tail call.
    `register_tail_calls` (register_jumps_are_tail_calls on the function's asm): a `jr` not via $ra is a tail call."""
    lines = unit_text.split("\n")
    name = f"{start:08X}"
    try:
        first = lines.index(f"L_{name}:")
    except ValueError:
        return Extracted("", [], [], [f"{name}: no label L_{name} in the unit"], [])
    body: list[str] = []
    for line in lines[first:]:
        label = LABEL.match(line)
        if (label and not start <= int(label.group(1), 16) < end) or line.startswith("}"):
            break
        body.append(line)
    labels = {int(m.group(1), 16) for line in body if (m := LABEL.match(line))}

    out: list[str] = []
    calls: list[int | None] = []
    continuations: list[int] = []
    unsupported: list[str] = []
    block = start
    pending_ra: int | None = None
    jump_register: int | None = None

    def bad(reason: str) -> None:
        unsupported.append(f"{block:08X}: {reason}")

    def call(indent: str, target: int | None, continuation: int, checked: int | None = None) -> None:
        if pending_ra != continuation or (checked is not None and checked != continuation):
            bad(f"call whose return address is not the constant set before it (L_{continuation:08X})")
        if continuation not in labels:
            bad(f"call continuation L_{continuation:08X} outside the function")
        calls.append(target)
        continuations.append(continuation)
        text = "jump_target" if target is None else f"0x{target:08X}u"
        out.append(f"{indent}equiv_orig_call(rt, ctx, {text}); goto L_{continuation:08X};")

    def tail(indent: str, target: int) -> None:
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
        elif PC_JUMP_TARGET.match(line) and RETURN.match(following):
            if jump_register != 31 and register_tail_calls and pending_ra is None:
                calls.append(None)
                # A code address is word-aligned (a jr anywhere else faults); this also keeps the target off the
                # harness's "no tail call" mark (SENTINEL_PC, 1) that the decompiled side's tail_call leaves alone.
                out.append(f"{indent}__VERIFIER_assume((jump_target & 3u) == 0u); "
                           "equiv_orig_call(rt, ctx, jump_target); return;")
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
            if target not in labels and target in function_starts:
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

    spills = _spill_offsets(body)
    if spills:
        out = [_spill_accessors(line, spills[0], spills[-1] + 4) for line in out]
    code = (f"inline void original_{name}(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {{\n"
            f"    auto &aot_mem = rt.memory();\n"
            f"    std::uint32_t jump_target = 0u;\n"
            f"    (void)aot_mem;\n"
            f"    (void)jump_target;\n"
            + "\n".join(out) + "\n}\n")
    return Extracted(code, calls, continuations, unsupported, spills, _frame_size(body))


def find_unit(generated_dir: Path, start: int) -> Path | None:
    """The generated unit that holds the label of `start`."""
    needle = f"\nL_{start:08X}:\n"
    for path in sorted(generated_dir.glob("generated_unit_*.cpp")):
        if needle in path.read_text(errors="replace"):
            return path
    return None
