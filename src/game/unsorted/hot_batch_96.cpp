// Hot batch 96: reached functions of the two probes batches 93-95 worked from, the 121-170 pool (`tools.decomp_gate probe b93p`, 80 reached functions still without a `func_X` in src/) and the 171-230 pool (`probe b95p`, 98 reached and not yet written): 178 candidates, 37 written (32 registered, 5 not). (main includes batch 95, 6,435 functions.) Before any function was read its address was searched for in src/ (main and the open PR branches: none is open; the hits are callers only).
//
// How the functions were found: `tools.shapes --skeleton` over the 178 candidates finds no exact family (every cluster is one function); the near pairs (0.80-0.89 similar) are fill-insert variants whose element-move loops differ (func_08BAC714 / func_08BBF0D0 / func_08C30F28, func_08BE6708 / func_08BE6DB8, func_08C0E874 / func_08C2C56C / func_08C4C0A0 / func_08C4BD80) and were left. So the functions were read one by one with `tools.disasm`, `tools.sp_loads` and `tools.arg_reads`, the straight-line float code and the shallow call chains first.
// What was written (the role words describe the shape of the accesses; none is a name from the game): float leaves (func_088CB9B0 a smoothing step over a ring of 36 records, func_08954898 a byte-table to float-record converter, func_08B49F68 a tangent: range reduction and two polynomials, func_08C46A5C a 4x4 matrix times a 4-vector, func_08B4FC34 the spherical interpolation of two quaternions), curves and followers (func_089109A0 a piecewise table curve, func_08926EA0 an angle follower, func_089F6748 a scrolling value, func_089AA708 three tracked values), layouts (func_08A17104 / func_08A18494 a rectangle layout from callee-filled integers and flags, func_08A4D79C a text block, func_0880E1E0 / func_08812A8C / func_08813044 marker, key and digit windows) and per-frame updates (func_088705D4, func_08956B20, func_088AA230, func_08AD2B50, func_08AD6EBC, func_089AAD34, func_088AB884, func_08905300, func_089230A4, func_0896A9C4, func_089ACCA0, func_0894CA04, func_0894F1C8, func_08A07E28, func_0889E01C, func_0893B494, func_08956930).
//
// Registered (32): see the HOT96 lines at the end. Written but not registered (5, each commented HOT96 line says why): func_088616A8, func_0889B810, func_0893CBCC, func_0895B8C4 and func_0895C140 were compared (98, 87, 83, 83 and 83 cases in the fast gate, 3000 each in a dense race run of 11,810-16,430 calls) with 0 mismatches and not one case changed memory: they update state only in conditions the scripted routes never reach, so the paths that write are unproven. Left (read, not written): the libm-like functions with tables in .rodata (func_08B65F0C, func_08B6DFD0, func_08B6E920), the VFPU function func_089AD0E0, the 64-bit software division func_08B71720, the allocator and string-path code with tangled likely branches (func_08B2CB18, func_08AA3F44, func_089101F0 with its alloca and sort) and the rest of the pool.
//
// Gates (fast gate, five routes uncapped, with the coverage pass): every registered function compared at least once with 0 mismatches and, except the two pure float functions func_08B49F68 and func_089109A0, at least one compared case that changed memory; `tools.decomp_gate sabotage` pins 32 of 32 in the first round; the full gate (every function, real time, 6,467 registered) compares 5,168 with 0 mismatches (5,132 on main; 31 of the 32 new functions are compared in it, func_08954898 only in the uncapped fast gate); `tools.contract_audit` finds nothing new (the two registrations of batch 90 whose callers read v1); `tools.family_members --check` reads no row; `tools.literal_check` finds 0 literals missing in 37 functions with 3 `--allow` entries
// (0x51EB851F of func_0894CA04 is a `lui` / `ori` pair on two registers; 0x08CF4A2C of func_089AAD34 and func_089AA708 is the lock the asm builds with `lui s0, 2` + `addiu a0, s0, -0x7AD4`, the tool resolves only the other lock's -0x7A34); `tools.sp_loads` finds only loads the C++ models; `tools.arg_reads` (now following `j` forwarders, 3 new tests) lists three calls (and one line that quotes a call in a comment) that pass fewer arguments than their callee reads, all harmless (func_08B58874 is called with 0x6D, a mode that reads only a0; func_089AAC8C and func_08A07B70 read the a1 the context still holds from the entry, the same value the asm has).
// Findings of the first gates: func_089230A4 and func_0895C140 mismatched on v0 only (the constants a test leaves in v0, FINDINGS), and func_08AD6EBC mismatched on all 98 cases because its call to the forwarder func_08AD6A00 (`j func_08C3E4E8`, a three-argument partial sort) passed two arguments (FINDINGS; `tools.arg_reads` follows forwarders now). A review of the paths no run takes (three read-only reviewers over the asm) found three more: func_0889E01C's early return (v0 is the `andi` of the test, 0), func_0894CA04's `slt` (a signed compare of the halfword with the signed start) and func_089F6748 (the value of the two middle virtual calls is re-read from memory after each call).
// Branches the compared cases do not take are listed in each function's comment (from `tools.decomp_gate coverage`, then read against the asm by hand). The weakest proofs: func_08956930 (the state machine of the flag byte: only the first call's arm ran), func_0896A9C4 (only mode 2 ran: modes 1 and 3 are read from the asm), func_089AAD34 (the whole tolerance block and the lock block), func_0889E01C, func_088705D4 (the block call and both angle wraps), func_089109A0 (only the table lookups of the way 0), func_08AD6EBC (the o[0x1E] / o[0x21] arms), func_088AB884 (the stores of the best index) and func_08B4FC34 (only the generic arm ran: t == 0, t == 1, d < 0, 1 < d and s == 0 are read from the asm).
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3, f12-f15): `call_set` writes them to ctx like the original and the ones it leaves alone keep the caller's value, so a callee that reads a register this function never passes sees what an earlier call_set left; `call_setf` also sets f12-f15. The callee-saved registers are never written here (the original restores them before it returns or tail-calls), so there is no SavedRegs; $f20-$f24 are locals. The delay slot of a `jal` / `jalr` runs BEFORE the call,
// a `bnel` / `beql` / `bgtzl` / `blezl` / `bc1fl` delay slot only when the branch is taken, and the delay slot of a non-likely branch on both paths; every "the delay slot of ..." comment below names the instruction right after the branch it says. v0 (and v1 / f0 where a caller could read them) is set as the original leaves it on every path, including the constants a test leaves in v0 (an `andi` / `slti` before a branch or a loop bound); the dead stack (spills the original makes and nothing reads) is not reproduced, the harness ignores it; the frames that callees read are.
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
namespace hot_batch_96 {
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

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// func_0880E1E0(self, q): positions the markers of a list on the window w = self[0x9C]. wanted = func_08893684(self[4], 0) (kept at sp[0x10]); n = the signed halfword q[4]; when func_089DDC94(w) is not 2 * n the window is prepared: w[0xE8] = 6, func_089DE054(w, 2 * n), func_089DE1BC(w, 2 * n). For k = 0..n-1 (entries j = the signed halfword q[0x558 + 2 * (n - 1 - k)]): (x, y) = the floats q[0x2288 + 8 * j], q[0x228C + 8 * j] go through func_08B4AD64(sp + 4, self + 0x248, sp + 4);
// f20 = 1.0f when the byte q[j] is 1, else 0.0f; when j equals wanted: bit 14 of self[0xA0][0xE0] is set when f20 was above 0.0f (cleared otherwise), f20 becomes 0.0f and func_0896A9C4(self[0xA0], sp, 0, 0, 0) runs with sp[0] = x' - 5.0f and then func_0896A9C4(self[0xA0], 0, sp, 0, 0) with sp[0] = y' - 5.0f (x', y' = the transformed pair); then func_089DB078(w, 2 * k; f12 = f13 = 0.0f, f14 = f15 = f20) and func_089DAEA0(w, 2 * k; f12 = x' - 3.0f, f13 = y' - 3.0f, f14 = f15 = 6.0f (0x40C00000)). At the end w[0xE0] |= 0x4000 (v0 = that value).
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (signed_of(count - 1u) >= 0) {`; `const float mark = (sext8(byte_u(rt, q + j)) ^ 1u) == 0u ? 1.0f : 0.0f;`; `put(rt, overlay + 0xE0u, (word(rt, overlay + 0xE0u) & ~0x4000u) | (lit ? 0x4000u : 0u));`
void func_0880E1E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], q = ctx.gpr[5];
    GuestFrame frame(ctx, 0x60u);
    const std::uint32_t window = word(rt, self + 0x9Cu);  // the delay slot of the first jal
    const std::uint32_t wanted = call_set(rt, ctx, 0x08893684u, {word(rt, self + 4u), 0u});
    put(rt, frame.at(0x10u), wanted);
    const std::uint32_t count = sext16(half_u(rt, q + 4u));
    const std::uint32_t doubled = count << 1u;
    if (call_set(rt, ctx, 0x089DDC94u, {window}) != doubled) {
        put(rt, window + 0xE8u, 6u);
        (void)call_set(rt, ctx, 0x089DE054u, {window, doubled});
        (void)call_set(rt, ctx, 0x089DE1BCu, {window, doubled});
    }
    if (signed_of(count - 1u) >= 0) {
        std::uint32_t entry = q + ((count - 1u) << 1u) + 0x558u;
        const std::uint32_t pair = frame.at(4u);
        for (std::uint32_t k = 0u; k != count;) {
            const std::uint32_t j = sext16(half_u(rt, entry));
            const std::uint32_t marker = q + (j << 3u);
            const float mark = (sext8(byte_u(rt, q + j)) ^ 1u) == 0u ? 1.0f : 0.0f;
            float f20 = mark;
            put(rt, pair, word(rt, marker + 0x2288u));
            const std::uint32_t slot = k << 1u;
            entry -= 2u;
            put(rt, frame.at(8u), word(rt, marker + 0x228Cu));  // the delay slot of the jal
            (void)call_set(rt, ctx, 0x08B4AD64u, {pair, self + 0x248u, pair});
            ++k;
            if (word(rt, frame.at(0x10u)) == j) {
                const bool lit = 0.0f < f20;
                f20 = 0.0f;
                const std::uint32_t overlay = word(rt, self + 0xA0u);
                put(rt, overlay + 0xE0u, (word(rt, overlay + 0xE0u) & ~0x4000u) | (lit ? 0x4000u : 0u));
                put_float(rt, frame.at(0u), float_at(rt, pair) - 5.0f);
                (void)call_set(rt, ctx, 0x0896A9C4u, {word(rt, self + 0xA0u), frame.at(0u), 0u, 0u, 0u});
                put_float(rt, frame.at(0u), float_at(rt, frame.at(8u)) - 5.0f);
                (void)call_set(rt, ctx, 0x0896A9C4u, {word(rt, self + 0xA0u), 0u, frame.at(0u), 0u, 0u});
            }
            (void)call_setf(rt, ctx, 0x089DB078u, {window, slot}, {0.0f, 0.0f, f20, f20});
            (void)call_setf(rt, ctx, 0x089DAEA0u, {window, slot}, {float_at(rt, frame.at(4u)) - 3.0f, float_at(rt, frame.at(8u)) - 3.0f, 6.0f, 6.0f});
        }
    }
    const std::uint32_t flags = word(rt, window + 0xE0u) | 0x4000u;
    put(rt, window + 0xE0u, flags);
    ctx.gpr[2] = flags;
}

// func_08812A8C(self, key, flag, index, dim): lays out one key of an on-screen keyboard on the window w = self[0x48] (nothing when null). When func_089DDC94(w) answers other than 4 the window is prepared: w[0xE8] = 6, func_089DCCD0(w, 4), func_089DE054(w, 4), func_089DE1BC(w, 4), func_0880E024(self + 0x21C, w, 0, 0x30; f12 = 7.0f, f13 = 8.0f), func_089DB204(w, 1, self[0x23C] + 0x40) and the same with (2, 0x30; f12 = 31.0f (0x41F80000), f13 = 8.0f) and func_089DB204(w, 3, self[0x23C] + 0x20).
// Then the colour c = a copy of the record self[0x23C] + 0x40 (func_0896418C(sp, ..)) whose alpha sp[0xC] is 0.0f when index < 0, ((float)((self[0x10] << 4) & 0xFF) / 255.0f) when dim != 0, else the record's own; unless index < 0, func_089DB078(w, 0; f12..f15 = the four floats of the entry (index - (trunc(table[8]) - 1)) of the table at table + 0x300, table = self[0x21C], 16 bytes each); func_089DB204(w, 1, sp).
// The key code selects an entry: 0x4E gives 0xB, 0x52 gives 0xC, 0x44 gives 0xA, any other code - 0x30. The colour becomes a copy of self[0x23C] + 0x20 (func_089641C4(sp, ..)) with alpha 1.0f (0.5f when flag == 0) and func_089DB078(w, 2; the entry's floats), func_089DB204(w, 3, sp) end: v0 = the last call's.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (window == 0u) return;`; `if (signed_of(index) < 0) {`; `if (dim != 0u) {`; `if (key == 0x4Eu) selected = 0xBu;`; `else if (key == 0x44u) selected = 0xAu;`; `put_float(rt, colour + 0xCu, flag != 0u ? 1.0f : 0.5f);`
void func_08812A8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], key = ctx.gpr[5], flag = ctx.gpr[6], index = ctx.gpr[7], dim = ctx.gpr[8];
    GuestFrame frame(ctx, 0x40u);
    const std::uint32_t window = word(rt, self + 0x48u);
    if (window == 0u) return;
    const std::uint32_t list = self + 0x21Cu;
    if (call_set(rt, ctx, 0x089DDC94u, {window}) != 4u) {
        put(rt, window + 0xE8u, 6u);
        (void)call_set(rt, ctx, 0x089DCCD0u, {window, 4u});
        (void)call_set(rt, ctx, 0x089DE054u, {window, 4u});
        (void)call_set(rt, ctx, 0x089DE1BCu, {window, 4u});
        (void)call_setf(rt, ctx, 0x0880E024u, {list, window, 0u, 0x30u}, {7.0f, 8.0f});
        (void)call_set(rt, ctx, 0x089DB204u, {window, 1u, word(rt, self + 0x23Cu) + 0x40u});
        (void)call_setf(rt, ctx, 0x0880E024u, {list, window, 2u, 0x30u}, {std::bit_cast<float>(0x41F80000u), 8.0f});
        (void)call_set(rt, ctx, 0x089DB204u, {window, 3u, word(rt, self + 0x23Cu) + 0x20u});
    }
    const std::uint32_t colour = frame.at(0u);
    (void)call_set(rt, ctx, 0x0896418Cu, {colour, word(rt, self + 0x23Cu) + 0x40u});
    const auto entry_floats = [&](std::uint32_t table, std::uint32_t entry_index) {
        const std::int32_t rows = static_cast<std::int32_t>(ctx.fpu_float_to_word(float_at(rt, table + 8u), 1u));
        const std::uint32_t row = table + (((entry_index - static_cast<std::uint32_t>(rows - 1)) << 4u));
        const std::uint32_t floats = row + 0x300u;
        return std::array<float, 4>{float_at(rt, floats), float_at(rt, floats + 4u), float_at(rt, floats + 8u), float_at(rt, floats + 0xCu)};
    };
    if (signed_of(index) < 0) {
        put(rt, colour + 0xCu, 0u);
    } else {
        if (dim != 0u) {
            const std::uint32_t scaled = (word(rt, self + 0x10u) << 4u) & 0xFFu;
            put_float(rt, colour + 0xCu, static_cast<float>(static_cast<std::int32_t>(scaled)) / std::bit_cast<float>(0x437F0000u));
        }
        const auto f = entry_floats(word(rt, self + 0x21Cu), index);
        (void)call_setf(rt, ctx, 0x089DB078u, {window, 0u}, {f[0], f[1], f[2], f[3]});
    }
    (void)call_set(rt, ctx, 0x089DB204u, {window, 1u, colour});
    std::uint32_t selected;
    if (key == 0x4Eu) selected = 0xBu;
    else if (key == 0x52u) selected = 0xCu;
    else if (key == 0x44u) selected = 0xAu;
    else selected = key - 0x30u;
    (void)call_set(rt, ctx, 0x089641C4u, {colour, word(rt, self + 0x23Cu) + 0x20u});
    put_float(rt, colour + 0xCu, flag != 0u ? 1.0f : 0.5f);
    const auto f = entry_floats(word(rt, list), selected);
    (void)call_setf(rt, ctx, 0x089DB078u, {window, 2u}, {f[0], f[1], f[2], f[3]});
    (void)call_set(rt, ctx, 0x089DB204u, {window, 3u, colour});
}

// func_08813044(self, q): draws a number as eight digits on the window w = self[0xA8] (nothing when null). When func_089DDC94(w) answers other than 0x10 the window is prepared: w[0xE8] = 6, func_089DE054(w, 0x10), func_089DE1BC(w, 0x10) and, for s = 0xE, 0xC, ... 0: f20 += func_0880E024(self + 0x220, w, s, 0x30; f12 = f20, f13 = 0.0f) + 1.0f (the sum is not used afterwards).
// n = the entry self[0x280 + 4 * i] for the first i in 0..3 whose halfword q[0x558 + 2 * i] equals func_08893684(self[4], 0) (0 when none). When n equals self[0x27C] nothing is drawn; otherwise table = self[0x220] and row(d) = table + ((d - (trunc(table[8]) - 1)) << 4) with the four floats at row + 0x300: func_089DB078(w, 0, row(n % 10) floats) draws the lowest digit, then seven times (index 2, 4, .. 0xE) n = n / 10 and func_089DB078(w, index, the floats of row(n % 10), or of the static record D_08CE29F0 (0x08CE29F0) when n is 0).
// self[0x27C] = n at its last value (the quotient left after the loop, as the asm stores s0).
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (window == 0u) return;`; `for (std::uint32_t i = 0u; i != 4u; ++i) {`; `if (n != word(rt, self + 0x27Cu)) {`
void func_08813044(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const gt::GuestFrame original_frame(ctx, 0x40u);
    const std::uint32_t self = ctx.gpr[4], q = ctx.gpr[5];
    const std::uint32_t window = word(rt, self + 0xA8u);
    if (window == 0u) return;
    const std::uint32_t list = self + 0x220u;
    if (call_set(rt, ctx, 0x089DDC94u, {window}) != 0x10u) {
        put(rt, window + 0xE8u, 6u);
        (void)call_set(rt, ctx, 0x089DE054u, {window, 0x10u});
        float sum = 0.0f;
        (void)call_set(rt, ctx, 0x089DE1BCu, {window, 0x10u});
        for (std::uint32_t s = 0xEu; s != 0xFFFFFFFEu; s -= 2u) {
            const float ret = call_setf(rt, ctx, 0x0880E024u, {list, window, s, 0x30u}, {sum, 0.0f}).f0;
            sum = sum + (ret + 1.0f);
        }
    }
    const std::uint32_t wanted = call_set(rt, ctx, 0x08893684u, {word(rt, self + 4u), 0u});
    std::uint32_t n = 0u;
    for (std::uint32_t i = 0u; i != 4u; ++i) {
        if (sext16(half_u(rt, q + 0x558u + 2u * i)) == wanted) {
            n = word(rt, self + 0x280u + 4u * i);
            break;
        }
    }
    ctx.gpr[2] = word(rt, self + 0x27Cu);  // the lw v0 of the compare: the v0 the equal case leaves
    if (n != word(rt, self + 0x27Cu)) {
        const auto row_of = [&](std::uint32_t table, std::uint32_t digit) {
            const std::int32_t rows = static_cast<std::int32_t>(ctx.fpu_float_to_word(float_at(rt, table + 8u), 1u));
            return table + ((digit - static_cast<std::uint32_t>(rows - 1)) << 4u) + 0x300u;
        };
        const std::uint32_t table = word(rt, list);
        const std::uint32_t first = row_of(table, n % 10u);
        (void)call_setf(rt, ctx, 0x089DB078u, {window, 0u}, {float_at(rt, first), float_at(rt, first + 4u), float_at(rt, first + 8u), float_at(rt, first + 0xCu)});
        for (std::uint32_t index = 2u; index != 0x10u; index += 2u) {
            n = n / 10u;
            std::uint32_t record;
            if (n == 0u) record = 0x08CE29F0u;
            else record = row_of(word(rt, list), n % 10u);
            (void)call_setf(rt, ctx, 0x089DB078u, {window, index, record}, {float_at(rt, record), float_at(rt, record + 4u), float_at(rt, record + 8u), float_at(rt, record + 0xCu)});
        }
    }
    put(rt, self + 0x27Cu, n);
}

// func_088616A8(self): nothing happens when func_088DAA84(self[0x5AC]) answers zero. R = self + 0x608 + 7224 * self[0x3E78] (a record of 0x1C38 bytes); u = func_088D9C50(self[0x5AC], 0, R); a non-zero u runs func_08861538(self, R, u). Nothing more happens when the byte R[0x1C34] is zero. c = the signed halfword func_088DA160(self[0x5AC]) is stored at R[0x1C32] and when positive R[0x1C2A + 2 * k] = func_088DA170(self[0x5AC], k) for k below the (re-read) R[0x1C32].
// R[0x1C28] = 0, then for the n = func_088D9F80(self[0x5AC]) slots j (entry j of 0xA8 bytes from R): when func_088DC90C(self[0x5AC], j) is below 2 and the byte at R + 0xA8 * j + 0x102A is set, j is appended as a halfword at R[0x1C20 + 2 * R[0x1C28]] and R[0x1C28] += 1. Then the list of R[0x1C28] halfwords at R + 0x1C20 is selection-sorted by the 64-bit key (high word at +0x24, low at +0x20) of the record R + 0x1018 + 168 * index: for i, with the pivot the entry i, every later entry whose key is below the pivot's (a0 = 1) is swapped in when a0 differs from the byte R[0x1C35] (an equal key never swaps).
// Not registered: 3000 dense race cases compared equal (0 mismatches) and none of them changed memory, so the paths that write are proven only by reading them against the asm by hand (the gate cannot see them).
[[maybe_unused]] void func_088616A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    if (call_set(rt, ctx, 0x088DAA84u, {word(rt, self + 0x5ACu)}) == 0u) return;
    const std::uint32_t index = word(rt, self + 0x3E78u);
    const std::uint32_t record = self + (index * 56u + (index * 56u << 7u)) + 0x608u;
    const std::uint32_t found = call_set(rt, ctx, 0x088D9C50u, {word(rt, self + 0x5ACu), 0u, record});
    if (found != 0u) (void)call_set(rt, ctx, 0x08861538u, {self, record, found});
    if (byte_u(rt, record + 0x1C34u) == 0u) return;
    const std::int32_t count = signed_of(sext16(call_set(rt, ctx, 0x088DA160u, {word(rt, self + 0x5ACu)})));
    put16(rt, record + 0x1C32u, static_cast<std::uint32_t>(count));
    if (count > 0) {
        std::uint32_t k = 0u;
        do {
            const std::uint32_t value = call_set(rt, ctx, 0x088DA170u, {word(rt, self + 0x5ACu), k});
            put16(rt, record + 0x1C2Au + 2u * k, value);
            ++k;
        } while (signed_of(k) < signed_of(sext16(half_u(rt, record + 0x1C32u))));
    }
    put16(rt, record + 0x1C28u, 0u);
    const std::int32_t slots = signed_of(call_set(rt, ctx, 0x088D9F80u, {word(rt, self + 0x5ACu)}));
    if (slots > 0) {
        for (std::int32_t j = 0; j != slots; ++j) {
            const std::uint32_t kind = call_set(rt, ctx, 0x088DC90Cu, {word(rt, self + 0x5ACu), static_cast<std::uint32_t>(j)});
            if (kind < 2u && byte_u(rt, record + 0xA8u * static_cast<std::uint32_t>(j) + 0x102Au) != 0u) {
                const std::uint32_t used = sext16(half_u(rt, record + 0x1C28u));
                put16(rt, record + 0x1C20u + 2u * used, static_cast<std::uint32_t>(j));
                put16(rt, record + 0x1C28u, used + 1u);
            }
        }
    }
    const std::int32_t n = signed_of(sext16(half_u(rt, record + 0x1C28u)));
    const auto key_record = [&](std::uint32_t entry) { return record + 0x1018u + 168u * entry; };
    for (std::int32_t i = 0; i < n - 1; ++i) {
        std::uint32_t pivot = sext16(half_u(rt, record + 0x1C20u + 2u * static_cast<std::uint32_t>(i)));
        std::uint32_t pivot_record = key_record(pivot);
        const std::uint32_t descending = byte_u(rt, record + 0x1C35u);
        for (std::int32_t j = i + 1; j < n; ++j) {
            const std::uint32_t slot = record + 0x1C20u + 2u * static_cast<std::uint32_t>(j);
            const std::uint32_t other = sext16(half_u(rt, slot));
            const std::uint32_t other_record = key_record(other);
            const std::uint32_t high1 = word(rt, pivot_record + 0x24u), low1 = word(rt, pivot_record + 0x20u);
            const std::uint32_t high2 = word(rt, other_record + 0x24u), low2 = word(rt, other_record + 0x20u);
            if (low1 == low2 && high1 == high2) continue;
            std::uint32_t below = 0u;
            if (high2 < high1) below = 1u;
            else if (high2 == high1 && low2 < low1) below = 1u;
            if (descending == below) continue;
            put16(rt, slot, pivot);
            pivot_record = other_record;
            pivot = other;
            put16(rt, record + 0x1C20u + 2u * static_cast<std::uint32_t>(i), other);
        }
    }
}

}  // namespace gt::game

#define HOT96(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_96::name, gt::ReturnKind::kind)
#define HOT96N(address, name, kind) GT_DECOMP_NESTED(address, gt::game::hot_batch_96::name, gt::ReturnKind::kind)
HOT96(0x0880E1E0u, func_0880E1E0, Word);
HOT96(0x08812A8Cu, func_08812A8C, Word);
HOT96(0x08813044u, func_08813044, Word);
// HOT96(0x088616A8u, func_088616A8, Void);  // HOT96: 3000 dense race cases (16,430 calls) and 98 fast-gate cases, none changed memory
// HOT96(0x0889B810u, func_0889B810, Word);  // HOT96: 3000 dense race cases (11,810 calls) and 87 fast-gate cases, none changed memory
HOT96(0x0889E01Cu, func_0889E01C, Word);
HOT96(0x088AA230u, func_088AA230, Void);
HOT96(0x088AB884u, func_088AB884, Word);
HOT96(0x088CB9B0u, func_088CB9B0, Word);
HOT96(0x08905300u, func_08905300, Word);
HOT96(0x089109A0u, func_089109A0, Float);
HOT96(0x089230A4u, func_089230A4, Word);
HOT96(0x08926EA0u, func_08926EA0, Float);
HOT96(0x0893B494u, func_0893B494, Word);
// HOT96(0x0893CBCCu, func_0893CBCC, Void);  // HOT96: 3000 dense race cases (12,088 calls) and 83 fast-gate cases, none changed memory
HOT96(0x0894CA04u, func_0894CA04, Void);
HOT96(0x0894F1C8u, func_0894F1C8, Void);
HOT96(0x08954898u, func_08954898, Word);
HOT96(0x08956930u, func_08956930, Word);
HOT96(0x08956B20u, func_08956B20, Word);
// HOT96(0x0895B8C4u, func_0895B8C4, Word);  // HOT96: 3000 dense race cases (12,092 calls) and 83 fast-gate cases, none changed memory
// HOT96(0x0895C140u, func_0895C140, Word);  // HOT96: 3000 dense race cases (12,088 calls) and 83 fast-gate cases, none changed memory
HOT96(0x0896A9C4u, func_0896A9C4, Void);
HOT96(0x089AA708u, func_089AA708, Word);
HOT96(0x089AAD34u, func_089AAD34, Void);
HOT96(0x089ACCA0u, func_089ACCA0, Void);
HOT96(0x089F6748u, func_089F6748, Word);
HOT96(0x08A07E28u, func_08A07E28, Word);
HOT96(0x08A17104u, func_08A17104, Word);
HOT96(0x08A18494u, func_08A18494, Word);
HOT96(0x08A4D79Cu, func_08A4D79C, Void);
HOT96(0x08AD2B50u, func_08AD2B50, Void);
HOT96(0x08AD6EBCu, func_08AD6EBC, Word);
HOT96(0x08B49F68u, func_08B49F68, Float);
HOT96(0x08B4FC34u, func_08B4FC34, Void);
HOT96(0x08C46A5Cu, func_08C46A5C, Void);
