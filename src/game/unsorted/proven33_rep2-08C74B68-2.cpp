// Main-session batch 199 (draft, UNVERIFIED): 440-460 byte functions written by hand from `tools.disasm` as structured C.
// Delay slots are read as "before the branch / call" (a value stored there is the one from before the call), `v0` ends as
// the asm leaves it, and every callee-saved register the original keeps a value in is set where the asm sets it. No names:
// none has evidence beyond what its comment says.
//
// Skipped on purpose:
//   0x08B57F2C - a VFPU 4x4 matrix inverse (lv.q / wm32-style prefix tricks, vtfm4, vrcp, vmscl on quaternion pairs). Its
//                intermediate VFPU layouts are what the vfpu helpers cannot model yet (same reason as func_08B54104 in
//                new_batch_16_p33.cpp); a portable rewrite would be a guess.
//   0x08B63AF8 - ends without an epilogue: every path ends in func_08B6250C, a noreturn helper (`jal` and no `jr $ra`
//                after it), so the function never returns - a throw-like shape, which the batch rules skip.
//   0x08BF9F3C - the entry block's `bne $a2, $a3` jumps *backwards* to 0x08BF9ED4, i.e. into the body of func_08BF9ECC
//                (itself an 8-byte thunk at 0x08BF9ECC that jumps to 0x08BF9F3C). The function list disagrees with the code
//                there (216 bytes from 0x08BF9F3C runs past the `jr $ra` at 0x08BF9FA4 and into the next function at
//                0x08BF9FAC), so which unit owns the block is unknown and the recompiled original may not even contain it.
#include "decomp_registry.hpp"
#include "guest_call.hpp"
#include "gt/game/hot_common.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_199_p33 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the next
// instruction sees.
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order).
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments).v0;
}
// s0-s7 and $fp are callee-saved: the body sets them like the original and the caller's values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_[8] = ctx.gpr[30];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_[8];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[9];
};

// --- the graphics library's state block set up (no arguments) ----------------------------------------------------------
// 0x08B5A344: a flag at 0x08D6E0F0 and the block at 0x08D6CE00 cleared with 0x08B36018, the fields 0x400/density/table of
// the display list filled, a loop writing 0xC0..0xCB as bytes 0xC0..0xCB of 0x08D6D048 (an index table at +0x3C of each
// 4-byte word), four more commands (0x08C7AC00, 0x08C7AC40, 0x08C7AC30, 0x08C7AC50, 0x08C7AAB0, 0x08B84B5C, 0x08C7AC38),
// and two buffers handed to 0x08B56B70 and 0x08B59C90 with the second one's word +0x2C rounded up to a multiple of 0x2000.

// --- a pair of shared-pointer pairs assigned into self (0x0887B980) -------------------------------------------------------
// func_0887B980(self = a0, source = a1, second = a2): the caller's a1 / a2 go to self +0x2C / +0x30, a pair of
// shared-pointer pairs built by func_08963418 into a temporary (frame +8) is assigned to self +0/+4 and +8/+0xC (use count
// up, the old block released: use count, virtual slot 8, weak count and slot 0xC on the last), then the temporary is
// released (func_08B8ED98) and func_0887B40C(self, 0, 0) finishes. v0 = that last call's result.

// --- the display list's block set up (0x08ACC704) ------------------------------------------------------------------------
// func_08ACC704(self = a0, mode = a1, third = a2, fourth = a3, fifth = t0): under the lock self + 0x60 (func_08B34888,
// released by the tail jump to func_08B34B24) a block at self + 0x98 is set up: func_08ACC640(self), the word self + 0x94
// becomes -1, self + 0x90 zero, and the word self + 0x9C takes 0 for a word 0x08D69524 of 13 or more, else the table at
// 0x08C9070C (0, 1, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0xA, 0xB). Then func_08B2ED74(9, block + 8), block[0] = 0x2C4,
// func_08B2E314(5, 1), (1, 2), (1, 1), (6, 0) into block + 0xC, +0x10, +0x14, +0x18, block + 0x23C = third, block + 0x38 =
// fourth, block + 0x34 = mode; for mode 1, func_08B7C830(block + 0x3C, fifth, 0x200) and block's byte +0x23B cleared.
// Bytes +0x284 and +0x244, word +0x240 cleared, then the self virtual slot 0x1C runs with self and byte self + 0x8C
// becomes 1. v0 = that virtual call's, and the tail jump keeps it.

// --- a horizontal probe search (0x088BF1FC) -------------------------------------------------------------------------------
// func_088BF1FC(self = a0, mode = a1, untraced = a2, reference = a3, output = t0, f12 = a scale): at most ten probes (one
// when the scale is zero, ten from anything else - `bc1f`'s delay slot sets the count on both paths - with the scale
// clamped to 5 below that) of the object at self + 0x1C: its virtual slot 0x1C answers an object whose virtual slot 8
// fills the frame's position at sp + 0x28 (count 1 at sp, the mode, a2, self's word +0x18's byte +0x94 (1 for exactly 1)
// or 2 for mode 4, and the float func_088DF13C(self->+0xC, self->+0x10) points at). The horizontal distance from
// (reference[0], reference[1]) ends the loop at 25 (5 squared); the scale grows by 1 per probe that continues.
// output[0] = dx, output[1] = dy, f0 = the scale.

// --- a bit string decoded onto an object (0x08879190) ---------------------------------------------------------------------
// func_08879190(self = a0): decodes the bit string func_08AB856C builds from the two words at 0x08C8981C (with self and 2
// through func_08875658) onto self's target: func_0886B2F4(self[0]) -> func_0886A950(name 0x08CA008C) must both answer,
// then func_0886A9A0(self[0]'s object, 2) gives the target; the byte count at frame +0x14 must be 2 or more, then for
// every character up to frame +8 (the string is the word at frame +4 indexed by the running index >> 2) a hex digit,
// A-F or a-f is decoded (digit, a letter minus 0x37, lowercase minus 0x57) and its bit (index & 3) is passed to
// func_088852D0(target, string + index, bit); a zero character ends it, a negative word frame +4 calls
// func_088852C4(target, frame +8 != 0) instead. The temporary string at frame +0xC is released at the end.

// --- a format-and-append loop over NUL-separated pieces (0x08C6F004) ------------------------------------------------------
// func_08C6F004(output = a0, source = a1, begin = a2, end = a3): formats the pieces of `source` (separated by NULs, from
// func_08C74968(slot, begin, end, slot2)) into `output`, which starts as the empty string 0x08D77498 + 0xC. Each pass
// formats one piece into a stack buffer of 2*(end-begin)+0x1E bytes (func_08B60890(source, buffer, piece, span)) - grown
// to the written count + 1 when that is short - and appends it (func_08C75AF8); a pass whose piece ends exactly at the
// pattern's end stops, otherwise the fill byte at 0x08CDBE28 is appended (growing through func_08C75840 when the capacity
// is short or the word -4 of the data is positive) at data + (length + 1) and the piece moves past its NUL
// (func_08B35F60). The temporary format at frame +4 is released at the end. v0 = output.

// --- a constructor of two shared-pointer pairs and a 0x3C-byte member (0x0889F010) ---------------------------------------
// func_0889F010(self = a0, first = a1, source_a = a2, source_b = a3, second = t0, third = t1): the vtable word 0x08CC2420,
// two {pointer, control block} pairs from source_a (+0/+4, +8/+0xC) at self +4/+8 and +0xC/+0x10, two more from source_b
// (+0/+4, +8/+0xC) at self +0x14/+0x18 and +0x1C/+0x20 (each block's count at +4 incremented with `ll/sc`), then a
// 0x3C-byte object (func_08B62344, func_08B28D34, words +0x2C/+0x34/+0x38 and byte +0x30 cleared) built by
// func_0889C2C0(self + 0x28, first, source_a, source_b, t0 & 0xFF, self + 0x24) and kept at self + 0x24;
// func_08912E08(self + 0x30) runs and, unless t1 & 0xFF is set, the function ends in a tail jump to
// func_08911D80(self + 0x30, self + 0x24, source_a, first).

// --- a mode word mapped through two tables (0x08AB7754) ------------------------------------------------------------------
// No arguments. func_08B2ED74(8, sp) writes two words; func_08ABD974 -> func_08B35FD8(that, 0x08CB42D0) answers a flag and
// the first word picks a case from the 12-entry table at 0x08C904B4 (index 0 -> 0, 1 -> flag ? 1 : 2, 2..11 -> index + 1,
// 12 and up -> 0). func_08ABD5EC(sp + 8, 0xE) then fills up to 0xE ids (count in v0, the first at sp + 8): when the picked
// value is not one of the first count-1 following ids it falls back to the first one. func_08B49858(0x08D69524, value)
// runs, func_08B2ED74(9, sp + 4) writes one more word, the 13-entry table at 0x08C904E4 maps the value (0, 1, 1, 2, ... 0xB;
// 0 from 13 up) and func_08C7AC60(mapped, word(sp + 4)) answers v0.

} // namespace
} // namespace new_batch_main_199_p33
} // namespace gt::game

#define MAIN199(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_199_p33::name, gt::ReturnKind::kind)
