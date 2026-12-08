"""Which result registers a statically known callee can leave as the caller had them.

The oracle (tools.equiv.harness) normally gives both runs the same fresh $v0, $v1, $a1 and $f0 after a call. A callee
that never writes one of them (a `jr $ra; nop` stub, as 0x088EF430/438/440) leaves the caller's value, and a draft that
never loaded what the original loads before such a call compared equal (docs/FINDINGS.md, 2026-12-08). Letting every
callee leave every register alone would make a normal callee's result (the virtual-call pattern `lw $v0, 0x18($v1);
jalr $v0`) differ from the draft's on a path no callee takes, so the allowance is per call target and per register, and
only for straight-line leaf code read from the asm.
"""
from __future__ import annotations

import re
import struct
from pathlib import Path

import rabbitizer

from tools.family_members import TextImage
from tools.progress import LOAD_BASE

V0, V1, A1, F0 = 1, 2, 4, 8  # bits of the mask, the order of the harness' r_keep
_REGISTER_BIT = {2: V0, 3: V1, 5: A1}
WINDOW = 16  # instructions looked at from the target
_CALL_TARGET = re.compile(r"equiv_orig_call\(rt, ctx, 0x([0-9A-Fa-f]{8})u\)")


def keep_mask_of(words: list[int], vram: int) -> int:
    """Bits of the registers the code never writes, when it is straight-line and ends in `jr $ra` (plus its delay slot)
    within the words given; 0 for anything else (a branch, a call, a store of unknown effect is fine: only registers
    count; an invalid word or a missing return is not)."""
    written = 0
    for index, word in enumerate(words[:WINDOW]):
        instruction = rabbitizer.Instruction(word, vram=vram + 4 * index, category=rabbitizer.InstrCategory.R4000ALLEGREX)
        if not instruction.isValid():
            return 0
        if instruction.isJump() or instruction.isBranch() or instruction.isBranchLikely():
            if word != 0x03E00008 or index + 1 >= len(words):  # only `jr $ra`
                return 0
            delay = rabbitizer.Instruction(words[index + 1], vram=vram + 4 * index + 4,
                                           category=rabbitizer.InstrCategory.R4000ALLEGREX)
            if not delay.isValid() or delay.isJump() or delay.isBranch() or delay.isBranchLikely():
                return 0
            written |= _written_bits(delay)
            return (V0 | V1 | A1 | F0) & ~written
        written |= _written_bits(instruction)
    return 0


def _written_bits(instruction) -> int:
    bits = 0
    destination = instruction.getDestinationGpr()
    if destination is not None:
        bits |= _REGISTER_BIT.get(int(destination.value), 0)
    if instruction.isFloat():  # any FPU instruction may write $f0 (conservative)
        bits |= F0
    return bits


def keep_masks(repo: Path, code: str, text_image: TextImage, stub_range: tuple[int, int]) -> dict[int, int]:
    """{target: allowed mask} for the statically known call targets of the extracted original `code`; import stubs
    (`jr $ra` on disk, the HLE import that writes $v0 at run time) and targets that are not plain leaves get none."""
    masks = {}
    for text in sorted(set(_CALL_TARGET.findall(code))):
        target = int(text, 16)
        if stub_range[0] <= target < stub_range[1]:
            continue
        try:
            words, _ = text_image.function(target - LOAD_BASE, WINDOW * 4)
        except (struct.error, ValueError, IndexError):
            continue
        mask = keep_mask_of(words, target)
        if mask:
            masks[target] = mask
    return masks
