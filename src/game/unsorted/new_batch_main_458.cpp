// Main-session batch 458: draft-only decompilations, written by hand as structured C from `tools.disasm` (and the
// recompiled reading aid for the two control-flow questions below). No gate run in this session: every body keeps the
// original's v0 on every exit path, every argument register a callee reads, the delay slot of a `jal` before the call,
// the frame size of the original's prologue and the float op order of the asm (div.s as a division, mul.s through
// `psp_mul`, `neg.s` as a sign flip before the division).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_458 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u64 = std::uint64_t;
using s64 = std::int64_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The same, keeping v0 / v1 / f0 as the callee left them (a caller that reads v1 or passes f12 to the callee).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

// The callee-saved registers a body keeps its state in: the original restores them before it returns.
struct SavedRegs {
    AllegrexContext &ctx;
    u32 saved[8];
    u32 saved_fp;
    explicit SavedRegs(AllegrexContext &c) : ctx(c), saved_fp(c.gpr[30]) {
        for (unsigned i = 0u; i < 8u; ++i) saved[i] = c.gpr[16u + i];
    }
    ~SavedRegs() {
        for (unsigned i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
        ctx.gpr[30] = saved_fp;
    }
};

// 0x08B7E014 (a0 = the address of an errno word, a1 = the text, a2 = where the end pointer goes or null, a3 = the base):
// strtol's 64-bit core. It skips the characters the class-8 bit of the table at 0x08C96BD9 marks, takes one sign,
// resolves a base of 0 (a "0x" prefix, a leading '0', else 10) or 16, then accumulates digits while the 64-bit value
// stays under the limit: 0x7FFFFFFFFFFFFFFF, or 0x8000000000000000 after a '-'. The limit's cutoff comes from the 64/64
// divide helper 0x08B702B4 (v1:v0, kept in t4:t5) and the remainder from 0x08B708C4 (v0, kept at frame +0). v0:v1 is
// the value (negated for '-'); a text with a digit that does not fit stores 0x22 at *a0 and returns the limit pair.
// The base's high word is the sign extension of a3, except on the base-10 path of a zero base, which passes the
// caller's s5 through (the original has no instruction there to set it; kept as it is).
void func_08B7E014(Runtime &rt, AllegrexContext &ctx) {
    const u32 errno_out = ctx.gpr[4];
    const u32 text = ctx.gpr[5];
    const u32 end_out = ctx.gpr[6];
    const u32 base_arg = ctx.gpr[7];
    const u32 caller_s5 = ctx.gpr[21];
    constexpr u32 kClasses = 0x08C96BD9u;
    SavedRegs saved(ctx);
    GuestFrame frame(ctx, 0x40u);

    u32 cursor = text;
    s32 c = signed_byte(rt, cursor);
    while ((rt.memory().load8(static_cast<u32>(c) + kClasses) & 8u) != 0u) {
        cursor += 1u;
        c = signed_byte(rt, cursor);
    }
    u32 next = cursor + 1u;
    bool negative = false;
    if (c == 0x2D) {  // '-'
        c = signed_byte(rt, next);
        negative = true;
        next = cursor + 2u;
    } else if (c == 0x2B) {  // '+'
        c = signed_byte(rt, next);
        next = cursor + 2u;
    }

    u32 base = base_arg;
    u32 base_high = static_cast<u32>(static_cast<s32>(base_arg) >> 31);
    if (base_arg < 1u || base_arg == 16u) {
        bool prefixed = false;
        if (c == 0x30) {  // '0'
            const s32 after_zero = signed_byte(rt, next);
            if (after_zero == 0x78 || after_zero == 0x58) {  // 'x' / 'X'
                c = signed_byte(rt, next + 1u);
                base = 16u;
                base_high = 0u;
                next += 2u;
                prefixed = true;
            }
        }
        if (!prefixed) {
            if (base_arg != 0u) {
                base = base_arg;
                base_high = 0u;
            } else if (c == 0x30) {
                base = 8u;
                base_high = 0u;
            } else {
                base = 10u;
                base_high = caller_s5;
            }
        }
    }

    const u32 limit_low = negative ? 0u : 0xFFFFFFFFu;
    const u32 limit_high = negative ? 0x80000000u : 0x7FFFFFFFu;
    const GuestResult remainder = call_keep(rt, ctx, 0x08B708C4u, {limit_low, limit_high, base, base_high});
    const u32 cut_lim = remainder.v0;
    const GuestResult quotient = call_keep(rt, ctx, 0x08B702B4u, {limit_low, limit_high, base, base_high});
    const u32 cutoff_low = quotient.v0;
    const u32 cutoff_high = quotient.v1;

    const u64 base64 = (static_cast<u64>(base_high) << 32) | base;
    s32 state = 0;  // t1: 0 no digit yet, 1 a digit was taken, -1 overflowed
    u64 accumulator = 0u;
    for (;;) {
        const u32 classes = rt.memory().load8(static_cast<u32>(c) + kClasses);
        s32 digit;
        if ((classes & 4u) != 0u) {
            digit = c - 0x30;
        } else if ((classes & 3u) == 0u) {
            break;
        } else {
            digit = c - (((classes & 1u) != 0u) ? 0x37 : 0x57);
        }
        if (!(digit < static_cast<s32>(base))) break;

        bool too_big = false;
        if (state < 0) {
            too_big = true;
        } else if (cutoff_high < static_cast<u32>(accumulator >> 32)) {
            too_big = true;
        } else if (cutoff_high == static_cast<u32>(accumulator >> 32)) {
            too_big = cutoff_low < static_cast<u32>(accumulator) ||
                      (cutoff_low == static_cast<u32>(accumulator) &&
                       static_cast<s32>(cut_lim) < digit);
        }
        if (too_big) {
            state = -1;
        } else {
            accumulator = accumulator * base64 + static_cast<u64>(static_cast<s64>(digit));
            state = 1;
        }
        c = signed_byte(rt, next);
        next += 1u;
    }

    if (state < 0) {
        put(rt, errno_out, 0x22u);
        ctx.gpr[2] = negative ? 0u : 0xFFFFFFFFu;
        ctx.gpr[3] = negative ? 0x80000000u : 0x7FFFFFFFu;
    } else if (negative) {
        const u32 low = 0u - static_cast<u32>(accumulator);
        const u32 borrow = (0u < low) ? 1u : 0u;
        ctx.gpr[2] = low;
        ctx.gpr[3] = (0u - static_cast<u32>(accumulator >> 32)) - borrow;
    } else {
        ctx.gpr[2] = static_cast<u32>(accumulator);
        ctx.gpr[3] = static_cast<u32>(accumulator >> 32);
    }
    if (end_out != 0u) put(rt, end_out, state != 0 ? next - 1u : text);
}

// 0x08C53264 (a0 = a 3x3 matrix of floats at +0..+0x20, a1 = where the 3-float answer goes, a2 = 3 right-hand-side
// floats): solves the linear system, reading the matrix as column-major (element (row, col) at (col * 3 + row) * 4).
// For the first two columns it looks down the column for a value whose magnitude beats the diagonal's, swaps the rows
// when one does, and returns 0 when the column's best magnitude is zero (singular). For every row below the pivot,
// factor = -M[row][col] / M[col][col]: the row is advanced by factor times the pivot row over the three columns
// (0x08B4D650) and the right-hand side follows (b[row] += factor * b[col]). The answer is then back-substituted from the
// last row up into a1; v0 = 1.
} // namespace
} // namespace new_batch_main_458
} // namespace gt::game

#define MAIN458(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_458::name, gt::ReturnKind::kind)
MAIN458(0x08B7E014u, func_08B7E014, DoubleWord);
