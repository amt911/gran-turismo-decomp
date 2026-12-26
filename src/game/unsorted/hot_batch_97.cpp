// Hot batch 97: reached functions of the same two probes batches 93-96 worked from, the 121-170 pool (`tools.decomp_gate probe b93p`) and the 171-230 pool (`probe b95p`): 141 candidates were still without a `func_X` in src/ after batch 96 (found by searching every probed address in src/ for a definition or a registration, the five that batch 96 left unregistered included); 34 are written, 27 registered (one of them nested) and 7 not. (main includes batch 96, 6,467 functions.)
//
// How the candidates were chosen: `tools.disasm` of the 141, then the ones with the most regular shape and the most calls on the routes first (layouts and digit windows, per-frame updates, float smoothers, constructors and one-time initialisers, a state machine with a jump table). Left (read, not written): the allocator-heavy and copy-on-write string code (func_08AACAF8, func_08A535A4, func_08A6A40C, func_08A7F5FC, func_08C23158), the 64-bit and soft-float routines (func_08B71720, func_08B71394, func_08ABE53C, func_0892C4B8), the `alloca` + smart-pointer code (func_08ADE5A4, func_08888D58, func_089101F0) and the VFPU function func_089AD0E0; the rest of the pool is longer than the time allowed.
//
// Registered (27): see the HOT97 lines at the end. Written but not registered (7, each commented HOT97 line says why): func_08AF0B78 and func_08AEB4CC wait on a semaphore (`sceKernelWaitSema`, never recordable: 89 of 89 and 88 of 99 compared cases are "not comparable"); func_08B04D98 builds an object whose tail callee fills new vector elements from uninitialised stack (11 of 11 cases mismatch, FINDINGS); func_08860890, func_08B3177C, func_08C496A4 and func_0889AD18 were compared (99 + 3000, 94 + 3000, 17 + 204 and 85 + 506 cases, the dense ones are runs of the race route with `GT_DECOMP_DENSE`) with 0 mismatches and not one case changed memory: they write only in conditions the scripted routes never reach (func_08C496A4's ranges always have fewer than 17 elements, so its partition and heap-sort paths never run).
//
// Gates (fast gate, five routes uncapped, with the coverage pass): every registered function compared at least once with 0 mismatches and, except the pure float / read-only ones, at least one compared case that changed memory (func_08904E08 only in its dense run: 8 of 327 calls); `tools.decomp_gate sabotage` pins 27 of 27 (func_08B610C0, reached only inside func_08B5BB0C's cases, as a nested registration); the full gate numbers are in the PR. Two bugs found by the first gates (func_0880E400 stored 6 where the asm stores 5 in w[0xE8], func_08915714 returned 0 where the loop bound `addiu v0, zero, 4` leaves 4) and one by an independent review of the paths no run takes (func_089ABBB0's four early exits left a stale v0). Host: `sceRtcGetCurrentClockLocalTime` (0xE7C27D1B) is now a recordable import, so func_08812CEC (which calls the stub itself) is comparable.
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3, f12-f15): `call_set` writes them to ctx like the original and the ones it leaves alone keep the caller's value, so a callee that reads a register this function never passes sees what an earlier call_set left; `call_setf` also sets f12-f15. The callee-saved registers are never written here (the original restores them before it returns or tail-calls), so there is no SavedRegs; $f20-$f27 are locals. The delay slot of a `jal` / `jalr` runs BEFORE the call, a `bnel` / `beql` / `bgtzl` / `blezl` / `bc1fl` / `bc1tl` delay slot only when the branch is taken, and the delay slot of a non-likely branch on both paths. v0 (and v1 / f0 where a caller could read them) is set as the original leaves it on every path, including the constants a test leaves in v0; the dead stack (spills the original makes and nothing reads) is not reproduced, the harness ignores it; the frames that callees read are.
// Branches the compared cases do not take are listed in each function's comment (from `tools.decomp_gate coverage`, then read against the asm by hand and by independent read-only reviews). The weakest proofs: func_08B8F080 (the guarded statics: only the first call's initialisation ran), func_0895E3F4 (several states of the menu cursor), func_0897D118 (the held-button counters), func_08C4D4EC (only some of the twelve type ids ran), func_08904E08 and func_089491A0 (rare float arms), func_08AF1524 (the camera and overlay arms).
//
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>

namespace gt::game {
namespace hot_batch_97 {
namespace {

using namespace gt::game::hot;

inline void take(psprecomp::AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the next instruction sees, and a callee that sets
// no v0 hands the previous one on to the code after it (the caller's own v0 is what call_guest starts the callee with).
inline GuestResult call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
inline std::uint32_t call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
inline std::int32_t signed_of(std::uint32_t value) { return static_cast<std::int32_t>(value); }
inline std::uint32_t byte_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load8(address); }
inline std::uint32_t half_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load16(address); }
inline void put8(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline std::uint32_t sext8(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int8_t>(value))); }
inline std::uint32_t sext16(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int16_t>(value))); }
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee does not take stays as the caller had it.
inline std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments);
}
// A `lw v0, slot(vtable); jalr v0` call: the callee starts with v0 = its own address (call_indirect's rule).
inline std::uint32_t call_set_v0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    ctx.gpr[2] = address;
    return call_set(rt, ctx, address, arguments);
}
// A virtual call: the slot at `offset` of the object's vtable (the word at object[0]).
inline std::uint32_t slot_of(psprecomp::Runtime &rt, std::uint32_t object, std::uint32_t offset) { return word(rt, word(rt, object) + offset); }
// The HI of the MIPS signed `div` (what `mfhi` reads): the remainder; a zero divisor leaves the dividend (the recompiler's rule), INT_MIN / -1 leaves 0.
inline std::uint32_t mips_hi(std::uint32_t dividend, std::uint32_t divisor) {
    if (divisor == 0u) return dividend;
    if (dividend == 0x80000000u && divisor == 0xFFFFFFFFu) return 0u;
    return static_cast<std::uint32_t>(signed_of(dividend) % signed_of(divisor));
}
// A guest call with integer and float argument registers set like the original sets them before the jal (a0-a3, t0-t3 and f12-f15): v0 / v1 / f0 of the callee stay in the context.
inline GuestResult call_setf(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments,
                             std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, float_arguments);
}

// The four floats of one row of a table of 16-byte rows (a glyph or digit table): rows = trunc(table[8]), the row is table + ((index - (rows - 1)) << 4) and the floats sit at row + base + 0 / 4 / 8 / 0xC (f12 / f13 / f14 / f15 in that order).
inline std::array<float, 4> table_row(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t table, std::uint32_t index, std::uint32_t base) {
    const std::uint32_t rows = ctx.fpu_float_to_word(float_at(rt, table + 8u), 1u);
    const std::uint32_t row = table + ((index - (rows - 1u)) << 4u) + base;
    return {float_at(rt, row), float_at(rt, row + 4u), float_at(rt, row + 8u), float_at(rt, row + 0xCu)};
}
// The static all-zero-or-default record a digit window uses for a leading zero (0x08CE29F0): its floats sit at +0 / 4 / 8 / 0xC.
inline std::array<float, 4> record_floats(psprecomp::Runtime &rt, std::uint32_t row) {
    return {float_at(rt, row), float_at(rt, row + 4u), float_at(rt, row + 8u), float_at(rt, row + 0xCu)};
}

// func_08812CEC(self): the clock window w = self[0x40] (nothing when null), digits from func_08C7B018(sp) (a record: the halfwords sp[6] and sp[8]). When func_089DDC94(w) is not 0xE the window is prepared: w[0xE8] = 6, func_089DE054(w, 0xE), func_089DE1BC(w, 0xE) and the seven glyph widths func_0880E024(self + 0x220, w, i, c; f12 = the running x, f13 = 0.0f) for (i, c) = (0, 0x41), (2, 0x4D), (4, 0x30), (6, 0x30), (8, 0x3A), (0xA, 0x30), (0xC, 0x30): x += width + 1.0f except the pair (2: + 3.0f) and (6, 8: no padding); the last result is not summed.
// Then a = sp[6] (a >= 12 gives row base 0x50 and a - 12, else 0x41), b = sp[8], table = self[0x220]: func_089DB078(w, 0; the row (base) floats at +0), then the digits of a (a / 10 at index 4, a % 10 at index 6) and of b (b / 10 at index 0xA, b % 10 at index 0xC) as rows of the same table (floats at +0x300), each call func_089DB078(w, index; four floats); v0 = the last call's.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand and by an independent read-only review, branch targets and delay slots included): `if (window == 0u) return;`; `if (signed_of(a) < 0xC) {`; `else {`.
void func_08812CEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    const std::uint32_t window = word(rt, self + 0x40u);
    if (window == 0u) return;
    const std::uint32_t list = self + 0x220u;
    if (call_set(rt, ctx, 0x089DDC94u, {window}) != 0xEu) {
        put(rt, window + 0xE8u, 6u);
        (void)call_set(rt, ctx, 0x089DE054u, {window, 0xEu});
        (void)call_set(rt, ctx, 0x089DE1BCu, {window, 0xEu});
        const auto glyph = [&](float at, std::uint32_t slot, std::uint32_t code) { return call_setf(rt, ctx, 0x0880E024u, {list, window, slot, code}, {at, 0.0f}).f0; };
        float x = glyph(0.0f, 0u, 0x41u) + 1.0f;
        x = x + 0.0f;
        x = x + (glyph(x, 2u, 0x4Du) + std::bit_cast<float>(0x40400000u));
        x = x + (glyph(x, 4u, 0x30u) + 1.0f);
        x = x + glyph(x, 6u, 0x30u);
        x = x + glyph(x, 8u, 0x3Au);
        x = x + (glyph(x, 0xAu, 0x30u) + 1.0f);
        (void)glyph(x, 0xCu, 0x30u);
    }
    (void)call_set(rt, ctx, 0x08C7B018u, {frame.at(0u)});
    std::uint32_t a = half_u(rt, frame.at(6u));
    const std::uint32_t b = half_u(rt, frame.at(8u));
    std::uint32_t first;
    if (signed_of(a) < 0xC) {
        first = 0x42u - 1u;
    } else {
        a -= 0xCu;
        first = 0x51u - 1u;
    }
    {
        const auto f = table_row(rt, ctx, word(rt, list), first, 0u);
        (void)call_setf(rt, ctx, 0x089DB078u, {window, 0u}, {f[0], f[1], f[2], f[3]});
    }
    const std::uint32_t a_tens = a / 10u;
    {
        const auto f = table_row(rt, ctx, word(rt, list), a_tens, 0x300u);
        (void)call_setf(rt, ctx, 0x089DB078u, {window, 4u}, {f[0], f[1], f[2], f[3]});
    }
    {
        const auto f = table_row(rt, ctx, word(rt, list), a - 10u * a_tens, 0x300u);
        (void)call_setf(rt, ctx, 0x089DB078u, {window, 6u}, {f[0], f[1], f[2], f[3]});
    }
    const std::uint32_t b_tens = b / 10u;
    {
        const auto f = table_row(rt, ctx, word(rt, list), b_tens, 0x300u);
        (void)call_setf(rt, ctx, 0x089DB078u, {window, 0xAu}, {f[0], f[1], f[2], f[3]});
    }
    {
        const auto f = table_row(rt, ctx, word(rt, list), b - 10u * b_tens, 0x300u);
        (void)call_setf(rt, ctx, 0x089DB078u, {window, 0xCu}, {f[0], f[1], f[2], f[3]});
    }
}

// func_08812720(self, n): the three digits of n on the window w = self[0x28] (nothing when null). When func_089DDC94(w) is not 0xC the window is prepared: w[0xE8] = 6, func_089DE054(w, 0xC), func_089DE1BC(w, 0xC), func_089DCCD0(w, 0xC) and six glyph cells func_0880E024(self + 0x210, w, 2 * i, 0x38; f12 = 0.0f / 23.0f (0x41B80000) / 46.0f (0x42380000) for i = 0..5, f13 = 1.0f), each followed by func_089DB204(w, 2 * i + 1, self[0x23C] + (i < 3 ? 0xA0 : 0x80)).
// Then, with table = self[0x210] and d(x) = the four floats of the row x of the table (floats at +0x300, see table_row): func_089DB078(w, 0xA; d(n % 10)); with m = n / 10: func_089DB078(w, 8; d(m % 10)), or the static record at 0x08CE29F0 (floats at +0) when m is 0; with h = m / 10: the tail call func_089DB078(w, 6; d(h % 10)) (the record when h is 0). The divisions are signed (the asm multiplies by 0x66666667); v0 = the callee's.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand and by an independent read-only review, branch targets and delay slots included): `if (window == 0u) return;`; `if (h != 0u) {`.
void func_08812720(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const gt::GuestFrame original_frame(ctx, 0x20u);
    const std::uint32_t self = ctx.gpr[4], n = ctx.gpr[5];
    const std::uint32_t window = word(rt, self + 0x28u);
    if (window == 0u) return;
    const std::uint32_t list = self + 0x210u;
    if (call_set(rt, ctx, 0x089DDC94u, {window}) != 0xCu) {
        put(rt, window + 0xE8u, 6u);
        (void)call_set(rt, ctx, 0x089DE054u, {window, 0xCu});
        (void)call_set(rt, ctx, 0x089DE1BCu, {window, 0xCu});
        (void)call_set(rt, ctx, 0x089DCCD0u, {window, 0xCu});
        const float xs[3] = {0.0f, std::bit_cast<float>(0x41B80000u), std::bit_cast<float>(0x42380000u)};
        for (std::uint32_t i = 0u; i != 6u; ++i) {
            (void)call_setf(rt, ctx, 0x0880E024u, {list, window, 2u * i, 0x38u}, {xs[i % 3u], 1.0f});
            (void)call_set(rt, ctx, 0x089DB204u, {window, 2u * i + 1u, word(rt, self + 0x23Cu) + (i < 3u ? 0xA0u : 0x80u)});
        }
    }
    const std::uint32_t ones = n - 10u * static_cast<std::uint32_t>(signed_of(n) / 10);
    const std::uint32_t m = static_cast<std::uint32_t>(signed_of(n) / 10);
    {
        const auto f = table_row(rt, ctx, word(rt, list), ones, 0x300u);
        (void)call_setf(rt, ctx, 0x089DB078u, {window, 0xAu}, {f[0], f[1], f[2], f[3]});
    }
    std::array<float, 4> f;
    if (m != 0u) {
        const std::uint32_t digit = m - 10u * static_cast<std::uint32_t>(signed_of(m) / 10);
        f = table_row(rt, ctx, word(rt, list), digit, 0x300u);
    } else {
        f = record_floats(rt, 0x08CE29F0u);
    }
    (void)call_setf(rt, ctx, 0x089DB078u, {window, 8u}, {f[0], f[1], f[2], f[3]});
    const std::uint32_t h = static_cast<std::uint32_t>(signed_of(m) / 10);
    if (h != 0u) {
        const std::uint32_t digit = h - 10u * static_cast<std::uint32_t>(signed_of(h) / 10);
        f = table_row(rt, ctx, word(rt, list), digit, 0x300u);
    } else {
        f = record_floats(rt, 0x08CE29F0u);
    }
    ctx.fpr[12] = f[0];
    ctx.fpr[13] = f[1];
    ctx.fpr[14] = f[2];
    ctx.fpr[15] = f[3];
    tail_call(ctx, 0x089DB078u, {window, 6u});
}

// func_08811E30(self, n): the elapsed-time display of the milliseconds n (a window found through self[0x178]). n >= self[0x290]: bit 14 of self[0x178][0xE0] is cleared (v0 = that word). Otherwise s = n / 1000 (v0 = the high word of n * 0x10624DD3 when s equals self[0x294], and nothing more happens); self[0x294] = s; the record sp[4] is built with func_08A69B3C(sp, 0x08C98878), func_08969160(sp + 4), func_08A7BFD0(self[0x178], sp + 4, sp), w = sp[4] (nothing more than func_08A5B9EC(sp + 4) and func_08A69D68(sp) when it is 0; v0 = that call's).
// Otherwise, when func_089DDC94(w) is not 0xA: w[0xE8] = 6, func_089DE054(w, 0xA), func_089DE1BC(w, 0xA) and the glyph widths func_0880E024(self + 0x224, w, i, c; f12 = the running x, f13 = 0.0f) for (i, c) = (6, 0x30), (4, 0x30), (8, 0x3A), (2, 0x30), (0, 0x30), x += width. Then with table = self[0x224] the digits of s as rows of the table (floats at +0x300, table_row): func_089DB078(w, 0; s % 10), then s1 = s / 10 gives index 2 (s1 % 6), s2 = s1 / 6 gives index 4 (s2 % 10) and the last, index 6, is s2 / 10 % 10 (the record at 0x08CE29F0 when it is 0); finally self[0x178][0xE0] |= 0x4000 (v0 = that word).
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand and by an independent read-only review, branch targets and delay slots included): `if (!(n < word(rt, self + 0x290u))) {`; `const std::uint32_t high = static_cast<std::uint32_t>((static_cast<std::uint64_t>(n) * 0x10624DD3ull) >> 32u);`; `if (seconds == word(rt, self + 0x294u)) return;`; `const std::uint32_t overlay = word(rt, self + 0x178u);`; `if (window == 0u) return;`; `const std::uint32_t list = self + 0x224u;`; `if (call_set(rt, ctx, 0x089DDC94u, {window}) != 0xAu) {`; `const auto glyph = [&](float at, std::uint32_t slot, std::uint32_t code) { return call_setf(rt, ctx, 0x0880E024u, {list, window...`; `if (last != 0u) f = table_row(rt, ctx, word(rt, list), last, 0x300u);`; `else f = record_floats(rt, 0x08CE29F0u);`.
void func_08811E30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], n = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    if (!(n < word(rt, self + 0x290u))) {
        const std::uint32_t overlay = word(rt, self + 0x178u);
        const std::uint32_t flags = word(rt, overlay + 0xE0u) & ~0x4000u;
        put(rt, overlay + 0xE0u, flags);
        ctx.gpr[2] = flags;
        return;
    }
    const std::uint32_t high = static_cast<std::uint32_t>((static_cast<std::uint64_t>(n) * 0x10624DD3ull) >> 32u);
    const std::uint32_t seconds = high >> 6u;
    ctx.gpr[2] = high;
    if (seconds == word(rt, self + 0x294u)) return;
    const std::uint32_t overlay = word(rt, self + 0x178u);
    put(rt, self + 0x294u, seconds);
    const std::uint32_t record = frame.at(4u);
    (void)call_set(rt, ctx, 0x08A69B3Cu, {frame.at(0u), 0x08C98878u});
    (void)call_set(rt, ctx, 0x08969160u, {record});
    (void)call_set(rt, ctx, 0x08A7BFD0u, {overlay, record, frame.at(0u)});
    const std::uint32_t window = word(rt, record);
    (void)call_set(rt, ctx, 0x08A5B9ECu, {record});
    (void)call_set(rt, ctx, 0x08A69D68u, {frame.at(0u)});
    if (window == 0u) return;
    const std::uint32_t list = self + 0x224u;
    if (call_set(rt, ctx, 0x089DDC94u, {window}) != 0xAu) {
        put(rt, window + 0xE8u, 6u);
        (void)call_set(rt, ctx, 0x089DE054u, {window, 0xAu});
        (void)call_set(rt, ctx, 0x089DE1BCu, {window, 0xAu});
        const auto glyph = [&](float at, std::uint32_t slot, std::uint32_t code) { return call_setf(rt, ctx, 0x0880E024u, {list, window, slot, code}, {at, 0.0f}).f0; };
        float x = glyph(0.0f, 6u, 0x30u) + 0.0f;
        x = x + glyph(x, 4u, 0x30u);
        x = x + glyph(x, 8u, 0x3Au);
        x = x + glyph(x, 2u, 0x30u);
        (void)glyph(x, 0u, 0x30u);
    }
    const std::uint32_t s1 = seconds / 10u;
    {
        const auto f = table_row(rt, ctx, word(rt, list), seconds - 10u * s1, 0x300u);
        (void)call_setf(rt, ctx, 0x089DB078u, {window, 0u}, {f[0], f[1], f[2], f[3]});
    }
    const std::uint32_t s2 = s1 / 6u;
    {
        const auto f = table_row(rt, ctx, word(rt, list), s1 - 6u * s2, 0x300u);
        (void)call_setf(rt, ctx, 0x089DB078u, {window, 2u}, {f[0], f[1], f[2], f[3]});
    }
    const std::uint32_t s3 = s2 / 10u;
    {
        const auto f = table_row(rt, ctx, word(rt, list), s2 - 10u * s3, 0x300u);
        (void)call_setf(rt, ctx, 0x089DB078u, {window, 4u}, {f[0], f[1], f[2], f[3]});
    }
    const std::uint32_t last = s3 - 10u * (s3 / 10u);
    std::array<float, 4> f;
    if (last != 0u) f = table_row(rt, ctx, word(rt, list), last, 0x300u);
    else f = record_floats(rt, 0x08CE29F0u);
    (void)call_setf(rt, ctx, 0x089DB078u, {window, 6u}, {f[0], f[1], f[2], f[3]});
    const std::uint32_t flags = word(rt, word(rt, self + 0x178u) + 0xE0u) | 0x4000u;
    put(rt, word(rt, self + 0x178u) + 0xE0u, flags);
    ctx.gpr[2] = flags;
}

// func_08AF0B78(a, buffer, wanted, check): copies up to `wanted` units out of a ring buffer. h = func_08AEFD90(a, 0x08C926C4) and func_08AEFCF0(h) (v0 = -1 when either answers 0); the ring record r = h's result: r[0x11] != 0 and r[0x20] < wanted (signed) are errors (func_08AEFD48(r) and, when bit 0 of [0x08CDFB3C] is set, func_08AD83B8([0x08CDFB40], 0x08C91F50, 0x1178 / 0x1183, 0x08C926EC / 0x08C926CC, a or r[0x20], wanted)), v0 = -1. When `check` is not 0 and r[0x20] - r[0x24] < wanted: func_08C7AA10([0x08D41AD0 + 0x53C], 1 << r[8], 0x20, 0, 0) is repeated until enough is free. n = wanted when wanted < func_08AF0978(a), else the result of a second func_08AF0978(a). Then while n > 0: c = min(r[0x20] - r[0x28], n - done); when `buffer` is not null func_08B79A88(r[0x1C] + r[0x28], buffer + done, c) (a copy); func_08C7AA20([0x08D41AD0 + 0x538], 1, 0); r[0x24] += c and r[0x28] = (r[0x28] + c) % r[0x20] (a signed remainder); func_08C7AA08([0x08D41AD0 + 0x538]). func_08AEFD48(r); v0 = n (0 or less included).
// Not registered (see its HOT97 line): every path outside the compared cases was read against the asm by hand and by an independent read-only review, none was run.
void func_08AF0B78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const gt::GuestFrame original_frame(ctx, 0x20u);
    constexpr std::uint32_t G = 0x08D41AD0u;
    const std::uint32_t a = ctx.gpr[4], buffer = ctx.gpr[5], wanted = ctx.gpr[6], check = ctx.gpr[7];
    const std::uint32_t r = call_set(rt, ctx, 0x08AEFD90u, {a, 0x08C926C4u});
    if (r == 0u) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    if (call_set(rt, ctx, 0x08AEFCF0u, {r}) == 0u) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    const auto fail = [&](std::uint32_t line, std::uint32_t site, std::uint32_t extra, bool with_wanted) {
        (void)call_set(rt, ctx, 0x08AEFD48u, {r});
        if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
            const std::uint32_t log = word(rt, 0x08CDFB40u);
            if (with_wanted) (void)call_set(rt, ctx, 0x08AD83B8u, {log, 0x08C91F50u, line, site, extra, wanted});
            else (void)call_set(rt, ctx, 0x08AD83B8u, {log, 0x08C91F50u, line, site, extra});
        }
        ctx.gpr[2] = 0xFFFFFFFFu;
    };
    if (static_cast<std::int8_t>(byte_u(rt, r + 0x11u)) != 0) {
        fail(0x1178u, 0x08C926ECu, a, false);
        return;
    }
    if (check != 0u) {
        const std::uint32_t total = word(rt, r + 0x20u);
        if (signed_of(total) < signed_of(wanted)) {
            fail(0x1183u, 0x08C926CCu, total, true);
            return;
        }
        if (signed_of(total - word(rt, r + 0x24u)) < signed_of(wanted)) {
            do {
                (void)call_set(rt, ctx, 0x08C7AA10u, {word(rt, G + 0x53Cu), 1u << (word(rt, r + 8u) & 31u), 0x20u, 0u, 0u});
            } while (signed_of(word(rt, r + 0x20u) - word(rt, r + 0x24u)) < signed_of(wanted));
        }
    }
    std::uint32_t n;
    if (signed_of(wanted) < signed_of(call_set(rt, ctx, 0x08AF0978u, {a}))) {
        n = wanted;
    } else {
        n = call_set(rt, ctx, 0x08AF0978u, {a});
    }
    std::uint32_t done = 0u;
    if (signed_of(n) > 0) {
        do {
            const std::uint32_t head = word(rt, r + 0x28u);
            const std::uint32_t room = word(rt, r + 0x20u) - head;
            const std::uint32_t left = n - done;
            const std::uint32_t chunk = signed_of(room) < signed_of(left) ? room : left;
            const std::uint32_t from = buffer + done;
            done += chunk;
            if (buffer != 0u) (void)call_set(rt, ctx, 0x08B79A88u, {word(rt, r + 0x1Cu) + head, from, chunk});
            (void)call_set(rt, ctx, 0x08C7AA20u, {word(rt, G + 0x538u), 1u, 0u});
            const std::uint32_t sum = word(rt, r + 0x28u) + chunk;
            const std::uint32_t modulus = word(rt, r + 0x20u);
            put(rt, r + 0x24u, word(rt, r + 0x24u) + chunk);
            put(rt, r + 0x28u, mips_hi(sum, modulus));
            (void)call_set(rt, ctx, 0x08C7AA08u, {word(rt, G + 0x538u), 1u});
        } while (signed_of(done) < signed_of(n));
    }
    (void)call_set(rt, ctx, 0x08AEFD48u, {r});
    ctx.gpr[2] = n;
}

// func_089BEF60(self, other): func_08B344E0(self + 0x2B0) ... func_08B3457C(self + 0x2B0). With t = self[0x264]: when t is null or the virtual slot 0x18 of t (t) answers 0 only func_089E0E68(self, other) runs. Otherwise slot 0x2C and slot 0x34 of the object self[0x264] run (each time re-read; a null one calls func_08A5BB7C(0x08CA5EA4) first and still reads its table from address 0), func_089BEA78(self, sp, sp + 4, sp + 8, sp + 0xC), the float of slot 0x38 (f20) and the float of slot 0x3C (f4); other[0x118] = 1 and the record sp[0x10 .. 0x2C] = (0, 0, f20, f4, x, y, x + w, y + h) with (x, y, w, h) = sp[0 .. 0xC]; slot 0x114 of other (other), func_089A932C(other, sp + 0x20, sp + 0x10), slot 0x114 again, func_089A8C24(other) and slot 0x30 of self[0x264]. (The two empty countdown loops the compiler left between the calls and the stores do nothing.)
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand and by an independent read-only review, branch targets and delay slots included): `if (!simple) simple = call_set_v0(rt, ctx, slot_of(rt, t, 0x18u), {t}) == 0u;`; `if (simple) {`; `if (s0 == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA5EA4u});`.
void func_089BEF60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], other = ctx.gpr[5];
    GuestFrame frame(ctx, 0x60u);
    const std::uint32_t lock = self + 0x2B0u;
    (void)call_set(rt, ctx, 0x08B344E0u, {lock});
    const std::uint32_t t = word(rt, self + 0x264u);
    bool simple = t == 0u;
    if (!simple) simple = call_set_v0(rt, ctx, slot_of(rt, t, 0x18u), {t}) == 0u;
    if (simple) {
        (void)call_set(rt, ctx, 0x089E0E68u, {self, other});
        (void)call_set(rt, ctx, 0x08B3457Cu, {lock});
        return;
    }
    const auto current = [&]() {
        const std::uint32_t s0 = word(rt, self + 0x264u);
        if (s0 == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA5EA4u});
        return s0;
    };
    std::uint32_t s0 = current();
    (void)call_set_v0(rt, ctx, slot_of(rt, s0, 0x2Cu), {s0});
    s0 = current();
    (void)call_set_v0(rt, ctx, slot_of(rt, s0, 0x34u), {s0});
    (void)call_set(rt, ctx, 0x089BEA78u, {self, frame.at(0u), frame.at(4u), frame.at(8u), frame.at(0xCu)});
    s0 = word(rt, self + 0x264u);
    const GuestResult first = [&]() {
        if (s0 == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA5EA4u});
        return call_guest(rt, ctx, slot_of(rt, s0, 0x38u), {s0}, {});
    }();
    take(ctx, first);
    const float f20 = first.f0;
    s0 = word(rt, self + 0x264u);
    if (s0 == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA5EA4u});
    const GuestResult second = call_guest(rt, ctx, slot_of(rt, s0, 0x3Cu), {s0}, {});
    take(ctx, second);
    const float f4 = second.f0;
    const float f2 = float_at(rt, frame.at(0u)), f3 = float_at(rt, frame.at(4u));
    const float width = f2 + float_at(rt, frame.at(8u));
    const float height = f3 + float_at(rt, frame.at(0xCu));
    const std::uint32_t table = word(rt, other);
    put_float(rt, frame.at(0x1Cu), f4);
    put_float(rt, frame.at(0x28u), width);
    put_float(rt, frame.at(0x2Cu), height);
    put_float(rt, frame.at(0x18u), f20);
    put8(rt, other + 0x118u, 1u);
    put_float(rt, frame.at(0x20u), f2);
    put_float(rt, frame.at(0x24u), f3);
    put(rt, frame.at(0x10u), 0u);
    put(rt, frame.at(0x14u), 0u);
    (void)call_set(rt, ctx, word(rt, table + 0x114u), {other});
    (void)call_set(rt, ctx, 0x089A932Cu, {other, frame.at(0x20u), frame.at(0x10u)});
    (void)call_set_v0(rt, ctx, slot_of(rt, other, 0x114u), {other});
    (void)call_set(rt, ctx, 0x089A8C24u, {other});
    s0 = current();
    (void)call_set_v0(rt, ctx, slot_of(rt, s0, 0x30u), {s0});
    (void)call_set(rt, ctx, 0x08B3457Cu, {lock});
}

// func_08C4D4EC(obj; f12 = x): stores the float x into the typed slot obj[4] (a pointer) according to the type id obj[0]; v0 = 1 when a store was made, 0 otherwise. Each id comes from a guest getter and is tested in this order (the pointer must not be null): func_08B9DDB0 float (the float x), func_08C4D18C (the 64-bit result of func_08B70F28(x) as two words), func_08BC473C byte (trunc(x)), func_08BC48B4 unsigned byte, func_08BC45C4 halfword (trunc(x)), func_08BC444C unsigned halfword, func_08BC42D4 word (trunc(x)), func_08B9E8D4 unsigned word, func_08BC415C (the 64-bit result of func_08B6F4D0(x)), func_08BC3FE4 (func_08B6F37C(x)), func_08B9CEBC byte (x != 0.0f), func_08BC4A2C byte (x != 0.0f). The unsigned ones add 0x80000000 to trunc(x - 2147483648.0f) when 2147483648.0f <= x, else take trunc(x) (saturating like the PSP's trunc.w.s).
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand and by an independent read-only review, branch targets and delay slots included): `const auto truncated = [&](float v) { return ctx.fpu_float_to_word(v, 1u); };`; `const auto unsigned_of = [&](float v) {`; `if (std::bit_cast<float>(0x4F000000u) <= v) w = truncated(v - std::bit_cast<float>(0x4F000000u)) | 0x80000000u;`; `if (matches(0x08B9DDB0u)) {`; `if (p != 0u) {`; `if (matches(0x08C4D18Cu)) {`; `if (matches(0x08BC473Cu)) {`; `if (matches(0x08BC48B4u)) {`; `if (matches(0x08BC45C4u)) {`; `if (matches(0x08BC444Cu)) {`; `if (matches(0x08BC42D4u)) {`; `if (matches(0x08B9E8D4u)) {`; `if (matches(0x08BC415Cu)) {`; `if (matches(0x08BC3FE4u)) {`; `if (matches(0x08B9CEBCu)) {`; `put8(rt, p, x == 0.0f ? 0u : 1u);`; `if (matches(0x08BC4A2Cu)) {`; `ctx.gpr[2] = 0u;`.
void func_08C4D4EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const gt::GuestFrame original_frame(ctx, 0x20u);
    const std::uint32_t obj = ctx.gpr[4];
    const float x = ctx.fpr[12];
    const auto truncated = [&](float v) { return ctx.fpu_float_to_word(v, 1u); };
    const auto unsigned_of = [&](float v) {
        std::uint32_t w = truncated(v);
        if (std::bit_cast<float>(0x4F000000u) <= v) w = truncated(v - std::bit_cast<float>(0x4F000000u)) | 0x80000000u;
        return w;
    };
    const auto matches = [&](std::uint32_t getter) {
        const std::uint32_t id = word(rt, obj);
        return call_set(rt, ctx, getter, {}) == id;
    };
    const auto done = [&]() { ctx.gpr[2] = 1u; };
    if (matches(0x08B9DDB0u)) {
        const std::uint32_t p = word(rt, obj + 4u);
        if (p != 0u) {
            put_float(rt, p, x);
            done();
            return;
        }
    }
    if (matches(0x08C4D18Cu)) {
        const std::uint32_t p = word(rt, obj + 4u);
        if (p != 0u) {
            const GuestResult r = call_setf(rt, ctx, 0x08B70F28u, {}, {x});
            put(rt, p, r.v0);
            put(rt, p + 4u, r.v1);
            done();
            return;
        }
    }
    if (matches(0x08BC473Cu)) {
        const std::uint32_t p = word(rt, obj + 4u);
        if (p != 0u) {
            put8(rt, p, truncated(x));
            done();
            return;
        }
    }
    if (matches(0x08BC48B4u)) {
        const std::uint32_t p = word(rt, obj + 4u);
        if (p != 0u) {
            put8(rt, p, unsigned_of(x));
            done();
            return;
        }
    }
    if (matches(0x08BC45C4u)) {
        const std::uint32_t p = word(rt, obj + 4u);
        if (p != 0u) {
            put16(rt, p, truncated(x));
            done();
            return;
        }
    }
    if (matches(0x08BC444Cu)) {
        const std::uint32_t p = word(rt, obj + 4u);
        if (p != 0u) {
            put16(rt, p, unsigned_of(x));
            done();
            return;
        }
    }
    if (matches(0x08BC42D4u)) {
        const std::uint32_t p = word(rt, obj + 4u);
        if (p != 0u) {
            put(rt, p, truncated(x));
            done();
            return;
        }
    }
    if (matches(0x08B9E8D4u)) {
        const std::uint32_t p = word(rt, obj + 4u);
        if (p != 0u) {
            put(rt, p, unsigned_of(x));
            done();
            return;
        }
    }
    if (matches(0x08BC415Cu)) {
        const std::uint32_t p = word(rt, obj + 4u);
        if (p != 0u) {
            const GuestResult r = call_setf(rt, ctx, 0x08B6F4D0u, {}, {x});
            put(rt, p, r.v0);
            put(rt, p + 4u, r.v1);
            done();
            return;
        }
    }
    if (matches(0x08BC3FE4u)) {
        const std::uint32_t p = word(rt, obj + 4u);
        if (p != 0u) {
            const GuestResult r = call_setf(rt, ctx, 0x08B6F37Cu, {}, {x});
            put(rt, p, r.v0);
            put(rt, p + 4u, r.v1);
            done();
            return;
        }
    }
    if (matches(0x08B9CEBCu)) {
        const std::uint32_t p = word(rt, obj + 4u);
        if (p != 0u) {
            put8(rt, p, x == 0.0f ? 0u : 1u);
            done();
            return;
        }
    }
    if (matches(0x08BC4A2Cu)) {
        const std::uint32_t p = word(rt, obj + 4u);
        if (p != 0u) {
            put8(rt, p, x == 0.0f ? 0u : 1u);
            done();
            return;
        }
    }
    ctx.gpr[2] = 0u;
}

// func_0895E3F4(obj): a menu-cursor step. r = obj[8] (a record), q = obj[0xC]; wait = 1 when the halfword r[0x50C] is not 3, else 0xC. When the byte r[0xE] is set: the tail call func_0895DEC8(obj, 0). Otherwise by the state byte r[4] (the jump table at 0x08C8B548): 0: func_0895DEC8(obj, 0); 2: func_0895DEC8(obj, 1); other than 0 .. 6: v0 = -1; 1, 3, 4, 5 and 6 answer the next item index (or -1) and may set the countdown r[0x512] = wait (r[0x511] is the signed direction, r[0x5F8] the current item, q[0x280] the item count; a nonzero countdown is decremented by one and the answer is -1; when it reaches 0 and the direction (state 1 and 5: the signed byte r[0x511], state 3, 4 and 6: the halfword r[0x510]) is not 0 it is set to 1): state 1 first answers 0 / -1 for a signed byte r[0x510] != 0 (0 when r[0x5F8] != 0) and asks func_0895DD80(obj, 0; f12 = r[0x6C4]) when r[0x5F8] is 0 and the float r[0x530] is above 0.0f (its answer, or 1 when it is 0).
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand and by an independent read-only review, branch targets and delay slots included): `const std::uint32_t wait = (half_u(rt, r + 0x50Cu) ^ 3u) != 0u ? 1u : 0xCu;`; `if (byte_u(rt, r + 0xEu) != 0u) {`; `if (state >= 7u) {`; `const auto answer = [&](std::uint32_t value) { ctx.gpr[2] = value; };`; `const auto countdown = [&](bool rearm_when_zero) {`; `if (timer == 0u && rearm_when_zero) put8(rt, r + 0x512u, 1u);`; `if (state == 0u) {`; `if (state == 2u) {`; `if (state == 1u) {`; `if (sext8(byte_u(rt, r + 0x510u)) != 0u) {`; `answer(item != 0u ? 0u : 0xFFFFFFFFu);`; `if (item == 0u) {`; `if (0.0f < float_at(rt, r + 0x530u)) {`; `answer(now.v0 != 0u ? now.v0 : 1u);`; `if (byte_u(rt, r + 0x512u) != 0u) {`; `const std::uint32_t direction = sext8(byte_u(rt, r + 0x511u));`; `if (signed_of(direction) > 0 && item < byte_u(rt, q + 0x280u)) {`; `if (signed_of(direction) >= 0 || item < 2u) {`; `put8(rt, r + 0x512u, wait);`; `const std::uint32_t item = byte_u(rt, r + 0x5F8u);`; `const bool rearm = state == 5u ? sext8(byte_u(rt, r + 0x511u)) != 0u : half_u(rt, r + 0x510u) != 0u;`; `if (state != 5u && sext8(byte_u(rt, r + 0x510u)) != 0u) {`; `if (signed_of(direction) >= 0) {`; `if (state == 5u ? item == 0u : item < 2u) {`.
void func_0895E3F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const gt::GuestFrame original_frame(ctx, 0x10u);
    const std::uint32_t obj = ctx.gpr[4];
    const std::uint32_t r = word(rt, obj + 8u);
    const std::uint32_t wait = (half_u(rt, r + 0x50Cu) ^ 3u) != 0u ? 1u : 0xCu;
    if (byte_u(rt, r + 0xEu) != 0u) {
        tail_call(ctx, 0x0895DEC8u, {obj, 0u});
        return;
    }
    const std::uint32_t state = byte_u(rt, r + 4u);
    if (state >= 7u) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    const auto answer = [&](std::uint32_t value) { ctx.gpr[2] = value; };
    // The countdown the states 1, 3-6 share: a non-zero r[0x512] is decremented (answer -1); when it reaches 0 and `rearm` holds it becomes 1.
    const auto countdown = [&](bool rearm_when_zero) {
        const std::uint32_t timer = (byte_u(rt, r + 0x512u) - 1u) & 0xFFu;
        put8(rt, r + 0x512u, timer);
        if (timer == 0u && rearm_when_zero) put8(rt, r + 0x512u, 1u);
        answer(0xFFFFFFFFu);
    };
    const std::uint32_t q = word(rt, obj + 0xCu);
    if (state == 0u) {
        tail_call(ctx, 0x0895DEC8u, {obj, 0u});
        return;
    }
    if (state == 2u) {
        tail_call(ctx, 0x0895DEC8u, {obj, 1u});
        return;
    }
    if (state == 1u) {
        const std::uint32_t item = byte_u(rt, r + 0x5F8u);
        if (sext8(byte_u(rt, r + 0x510u)) != 0u) {
            answer(item != 0u ? 0u : 0xFFFFFFFFu);
            return;
        }
        if (item == 0u) {
            if (0.0f < float_at(rt, r + 0x530u)) {
                const GuestResult now = call_setf(rt, ctx, 0x0895DD80u, {obj, 0u}, {float_at(rt, r + 0x6C4u)});
                answer(now.v0 != 0u ? now.v0 : 1u);
                return;
            }
        }
        if (byte_u(rt, r + 0x512u) != 0u) {
            countdown(sext8(byte_u(rt, r + 0x511u)) != 0u);
            return;
        }
        const std::uint32_t direction = sext8(byte_u(rt, r + 0x511u));
        if (signed_of(direction) > 0 && item < byte_u(rt, q + 0x280u)) {
            put8(rt, r + 0x512u, wait);
            answer(item + 1u);
            return;
        }
        if (signed_of(direction) >= 0 || item < 2u) {
            answer(0xFFFFFFFFu);
            return;
        }
        put8(rt, r + 0x512u, wait);
        answer(item - 1u);
        return;
    }
    const std::uint32_t item = byte_u(rt, r + 0x5F8u);
    if (byte_u(rt, r + 0x512u) != 0u) {
        const bool rearm = state == 5u ? sext8(byte_u(rt, r + 0x511u)) != 0u : half_u(rt, r + 0x510u) != 0u;
        countdown(rearm);
        return;
    }
    if (state != 5u && sext8(byte_u(rt, r + 0x510u)) != 0u) {
        if (item == 0u) {
            answer(0xFFFFFFFFu);
            return;
        }
        put8(rt, r + 0x512u, wait);
        answer(0u);
        return;
    }
    const std::uint32_t direction = sext8(byte_u(rt, r + 0x511u));
    if (signed_of(direction) > 0 && item < byte_u(rt, q + 0x280u)) {
        put8(rt, r + 0x512u, wait);
        answer(item + 1u);
        return;
    }
    if (signed_of(direction) >= 0) {
        answer(0xFFFFFFFFu);
        return;
    }
    if (state == 5u ? item == 0u : item < 2u) {
        answer(0xFFFFFFFFu);
        return;
    }
    put8(rt, r + 0x512u, wait);
    answer(item - 1u);
}

// func_0897D118(self): the per-frame handler of a held button. Nothing (v0 = the byte) when the byte self[0x1B4] is set. self[0x1B0] += 1; o = func_08977260(self) and k = func_089AAC8C(o); nothing more (v0 = o[0x6E], 0 or the byte) when the byte o[0x6E] or k is 0. f = o[0x70]; func_089AA95C(o, sp + 0x14, sp + 0x18). pressed (s5) = 0; bit 2 of f: s5 = func_0897CE9C(self, 0, o, k) != 0. Bit 0 (s1): when func_089A8FF4(o) answers 0, w = func_08977270(self, 0) and self[0x1B0] = 0 when (w & 0x30000) is set, s5 = func_0897C698(self, 0, o, k) != 0; else s5 = 1 when func_089A8FFC(o, 0) answers non-zero. func_089AA95C(o, sp + 0x1C, sp + 0x20) (the pair (x, y)); bit 4 of f with trunc(sp[0x14]) != trunc(x): n = func_089AA544(o) (else func_089AA5A0(o)) non-zero gives func_089C3C04(sp + 0x10, o, n; f12 = x, f13 = y), func_0897783C(self, sp + 0x10), func_08A5B9EC(sp + 0x10) and s5 = 1. With bit 0 set: w = func_08977270(self, 0); the counters self[0x164] / the state byte self[0x160] (0, 1, 2) / self[0x168] / self[0x16C] advance: s5 or no bit 0x400000 of w resets self[0x164] = 0 (and the state 0 / 1 -> 0), a set bit 0x400000 adds one to it; state 0 becomes 1 when self[0x164] is above self[0x168]; state 1 becomes 2 when self[0x164] - self[0x168] is above self[0x16C] and allocates an object (func_08A5BC20(0x40, 4) built by func_089D6378(obj, o, k, 0xFFD6, 0x10, 0; f12 = x, f13 = y), vtable 0x08CC9758, byte [0x3C] = 0, wrapped by func_089D5E8C and handed to func_0897783C(self, ..), func_08A5B9EC); state 2 with self[0x164] below self[0x168] returns it to 0 and does the same with a 0x3C-byte object (vtable 0x08CC9888). Finally self[0x1B0] = 0 when s5 and v0 = func_089B0950(o).
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand and by an independent read-only review, branch targets and delay slots included): `if (pressed_byte != 0u) return;`; `if (active == 0u) return;`; `if ((flags & 4u) != 0u) {`; `s5 = call_set(rt, ctx, 0x0897CE9Cu, {self, 0u, s3, s4}) != 0u ? 1u : 0u;`; `if (s1 != 0u) {`; `if (call_set(rt, ctx, 0x089A8FF4u, {s3}) == 0u) {`; `if ((w & 0x30000u) != 0u) put(rt, self + 0x1B0u, 0u);`; `if (call_set(rt, ctx, 0x0897C698u, {self, 0u, s3, s4}) != 0u) s5 = 1u;`; `else if (call_set(rt, ctx, 0x089A8FFCu, {s3, 0u}) != 0u) {`; `if ((flags & 0x10u) != 0u) {`; `if (before != after) {`; `if (n == 0u) n = call_set(rt, ctx, 0x089AA5A0u, {s3});`; `if (n != 0u) {`; `const bool counting = s5 == 0u && (w & 0x400000u) != 0u;`; `if (counting) {`; `if (state < 2u) {`; `if (check_first && word(rt, self + 0x168u) < word(rt, self + 0x164u)) {`; `if (state == 1u && word(rt, self + 0x16Cu) < word(rt, self + 0x164u) - word(rt, self + 0x168u)) {`; `if (state == 2u && word(rt, self + 0x164u) < word(rt, self + 0x168u)) {`; `if (s5 != 0u) put(rt, self + 0x1B0u, 0u);`.
void func_0897D118(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x60u);
    const std::uint32_t pressed_byte = byte_u(rt, self + 0x1B4u);
    ctx.gpr[2] = pressed_byte;
    if (pressed_byte != 0u) return;
    put(rt, self + 0x1B0u, word(rt, self + 0x1B0u) + 1u);
    const std::uint32_t s3 = call_set(rt, ctx, 0x08977260u, {self});
    const std::uint32_t s4 = call_set(rt, ctx, 0x089AAC8Cu, {s3});
    const std::uint32_t active = byte_u(rt, s3 + 0x6Eu);
    ctx.gpr[2] = active;
    if (active == 0u) return;
    if (s4 == 0u) return;
    const std::uint32_t flags = word(rt, s3 + 0x70u);
    (void)call_set(rt, ctx, 0x089AA95Cu, {s3, frame.at(0x14u), frame.at(0x18u)});
    std::uint32_t s5 = 0u;
    if ((flags & 4u) != 0u) {
        s5 = call_set(rt, ctx, 0x0897CE9Cu, {self, 0u, s3, s4}) != 0u ? 1u : 0u;
    }
    const std::uint32_t s1 = flags & 1u;
    if (s1 != 0u) {
        if (call_set(rt, ctx, 0x089A8FF4u, {s3}) == 0u) {
            const std::uint32_t w = call_set(rt, ctx, 0x08977270u, {self, 0u});
            if ((w & 0x30000u) != 0u) put(rt, self + 0x1B0u, 0u);
            if (call_set(rt, ctx, 0x0897C698u, {self, 0u, s3, s4}) != 0u) s5 = 1u;
        } else if (call_set(rt, ctx, 0x089A8FFCu, {s3, 0u}) != 0u) {
            s5 = 1u;
        }
    }
    (void)call_set(rt, ctx, 0x089AA95Cu, {s3, frame.at(0x1Cu), frame.at(0x20u)});
    if ((flags & 0x10u) != 0u) {
        const std::uint32_t before = ctx.fpu_float_to_word(float_at(rt, frame.at(0x14u)), 1u);
        const std::uint32_t after = ctx.fpu_float_to_word(float_at(rt, frame.at(0x1Cu)), 1u);
        if (before != after) {
            std::uint32_t n = call_set(rt, ctx, 0x089AA544u, {s3});
            if (n == 0u) n = call_set(rt, ctx, 0x089AA5A0u, {s3});
            if (n != 0u) {
                const std::uint32_t temp = frame.at(0x10u);
                (void)call_setf(rt, ctx, 0x089C3C04u, {temp, s3, n}, {float_at(rt, frame.at(0x1Cu)), float_at(rt, frame.at(0x20u))});
                (void)call_set(rt, ctx, 0x0897783Cu, {self, temp});
                (void)call_set(rt, ctx, 0x08A5B9ECu, {temp});
                s5 = 1u;
            }
        }
    }
    if (s1 != 0u) {
        const std::uint32_t w = call_set(rt, ctx, 0x08977270u, {self, 0u});
        std::uint32_t state = byte_u(rt, self + 0x160u);
        const bool counting = s5 == 0u && (w & 0x400000u) != 0u;
        bool check_first = false;
        if (counting) {
            put(rt, self + 0x164u, word(rt, self + 0x164u) + 1u);
            check_first = state == 0u;
        } else {
            put(rt, self + 0x164u, 0u);
            if (state < 2u) {
                state = 0u;
                put8(rt, self + 0x160u, 0u);
                check_first = true;
            }
        }
        if (check_first && word(rt, self + 0x168u) < word(rt, self + 0x164u)) {
            state = 1u;
            put8(rt, self + 0x160u, 1u);
        }
        if (state == 1u && word(rt, self + 0x16Cu) < word(rt, self + 0x164u) - word(rt, self + 0x168u)) {
            const float f20 = float_at(rt, frame.at(0x1Cu)), f21 = float_at(rt, frame.at(0x20u));
            put8(rt, self + 0x160u, 2u);
            const std::uint32_t object = call_set(rt, ctx, 0x08A5BC20u, {0x40u, 4u});
            (void)call_setf(rt, ctx, 0x089D6378u, {object, s3, s4, 0xFFD6u, 0x10u, 0u}, {f20, f21});
            put(rt, object, 0x08CC9758u);
            put8(rt, object + 0x3Cu, 0u);
            put(rt, frame.at(4u), object);
            (void)call_set(rt, ctx, 0x089D5E8Cu, {frame.at(0xCu), frame.at(4u)});
            (void)call_set(rt, ctx, 0x0897783Cu, {self, frame.at(0xCu)});
            (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
            state = byte_u(rt, self + 0x160u);
        }
        if (state == 2u && word(rt, self + 0x164u) < word(rt, self + 0x168u)) {
            const float f20 = float_at(rt, frame.at(0x1Cu)), f21 = float_at(rt, frame.at(0x20u));
            put8(rt, self + 0x160u, 0u);
            const std::uint32_t object = call_set(rt, ctx, 0x08A5BC20u, {0x3Cu, 4u});
            (void)call_setf(rt, ctx, 0x089D6378u, {object, s3, s4, 0xFFD6u, 0x10u, 0u}, {f20, f21});
            put(rt, object, 0x08CC9888u);
            put(rt, frame.at(0u), object);
            (void)call_set(rt, ctx, 0x089D5E8Cu, {frame.at(8u), frame.at(0u)});
            (void)call_set(rt, ctx, 0x0897783Cu, {self, frame.at(8u)});
            (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
        }
    }
    if (s5 != 0u) put(rt, self + 0x1B0u, 0u);
    (void)call_set(rt, ctx, 0x089B0950u, {s3});
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------

}  // namespace
}  // namespace hot_batch_97
}  // namespace gt::game

#define HOT97(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_97::name, gt::ReturnKind::kind)
#define HOT97N(address, name, kind) GT_DECOMP_NESTED(address, gt::game::hot_batch_97::name, gt::ReturnKind::kind)

// HOT97REGS
HOT97(0x08811E30u, func_08811E30, Word);
HOT97(0x08812720u, func_08812720, Word);
HOT97(0x08812CECu, func_08812CEC, Word);
// HOT97(0x08860890u, func_08860890, Word);  // HOT97: 3000 dense race cases (13,634 calls) and 99 fast-gate cases, 0 mismatches, none changed memory
// HOT97(0x0889AD18u, func_0889AD18, Word);  // HOT97: 506 dense race cases (all its calls) and 85 fast-gate cases, 0 mismatches, none changed memory (the ids that write memory never occur)
HOT97(0x0895E3F4u, func_0895E3F4, Word);
HOT97(0x0897D118u, func_0897D118, Word);
HOT97(0x089BEF60u, func_089BEF60, Word);
HOT97(0x08AF0B78u, func_08AF0B78, Word);  // re-registered in batch 103: the import that blocked it became recordable (FINDINGS "Batch 103")
// HOT97(0x08B04D98u, func_08B04D98, Word);  // HOT97: the tail callee fills new vector elements from uninitialised stack memory (a3 = its own sp + 0x20): 11 of 11 compared cases mismatch on the stack garbage the decompiled version does not reproduce
// HOT97(0x08B3177Cu, func_08B3177C, Word);  // HOT97: 3000 dense race cases (10,470 calls) and 94 fast-gate cases, 0 mismatches, none changed memory
// HOT97(0x08C496A4u, func_08C496A4, Word);  // HOT97: 204 dense race cases (all its calls) and 17 fast-gate cases, 0 mismatches, none changed memory: the ranges are always below 17 elements, so the partition path never runs
HOT97(0x08C4D4ECu, func_08C4D4EC, Word);
