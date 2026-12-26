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

// func_0889B810(self, flag): a per-frame pass over the list o = self[0x58][0x10] (s6; nothing when self[0x58], o or self[0xB88] is null, v0 = the null / self[0x58] loaded last). Four entries of 0x10 bytes at sp + 0xC are initialised {0, 1.0f, 0, byte 0} and the virtual slot 0xA8 of self[0xB04] runs for i = 0..3 with (object, entry i, i); when no entry's first float is above 0.0f nothing more happens (v0 = the last call's).
// Otherwise a stack object {D_08CC2260 (0x08CC2260), self[0xB88][0x68], 0} is linked (its owner's word +4 = sp) and, for each of the o[0x38] elements e (24 bytes at o[0x3C] + 0x18 * k) whose entry k & 3 has a first float f21 above 0.0f: func_08B569A0(), func_08B56364(e[0], e[4], e[8]), a = func_08B66D54(e[0x10]) * 180.0f / 3.14159274f - 90.0f, b = func_08B66FBC(e[0xC], e[0x14]), func_08B5606C(b * 180.0f / 3.14159274f);
// with flag == 0 func_08B56128(a), func_08B55FB0(entry[8]) and s = D_08CE2FE0's float at +8, otherwise s = the float at D_08CE2FE0 + 0xC (0x08CE2FE0); then func_08B562E0(f12 = f13 = f14 = s * entry[4]), sp[8] = owner[0x1C] = f21, func_08B54FB8(0x6D), func_08AFA170(self[0xB88], self[0xB8C + 4 * flag], 0, 0), func_08B58874(0x6D) and func_08B56940(). At the end the owner's word +4 is cleared and func_08AF86DC(sp) runs with sp[0] = D_08CC2260. v0 = its result.
// Not registered: 3000 dense race cases compared equal (0 mismatches) and none of them changed memory, so the paths that write are proven only by reading them against the asm by hand (the gate cannot see them).
[[maybe_unused]] void func_0889B810(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], flag = ctx.gpr[5] & 0xFFu;
    GuestFrame frame(ctx, 0xA0u);
    ctx.gpr[5] = flag;
    ctx.gpr[2] = word(rt, self + 0x58u);
    if (ctx.gpr[2] == 0u) return;
    const std::uint32_t list = word(rt, ctx.gpr[2] + 0x10u);
    if (list == 0u) return;
    ctx.gpr[2] = word(rt, self + 0xB88u);
    if (ctx.gpr[2] == 0u) return;
    const std::uint32_t entries = frame.at(0xCu);
    for (std::uint32_t i = 0u; i != 4u; ++i) {
        const std::uint32_t entry = entries + 0x10u * i;
        put(rt, entry, 0u);
        put_float(rt, entry + 4u, 1.0f);
        put(rt, entry + 8u, 0u);
        put8(rt, entry + 0xCu, 0u);
    }
    bool any = false;
    for (std::uint32_t i = 0u; i != 4u; ++i) {
        const std::uint32_t object = word(rt, self + 0xB04u);
        (void)call_set_v0(rt, ctx, slot_of(rt, object, 0xA8u), {object, entries + 0x10u * i, i});
        if (0.0f < float_at(rt, entries + 0x10u * i)) any = true;
    }
    if (!any) return;
    const std::uint32_t owner = word(rt, word(rt, self + 0xB88u) + 0x68u);
    const std::uint32_t stack_object = frame.at(0u);
    put(rt, stack_object, 0x08CC2260u);
    put(rt, stack_object + 4u, owner);
    put(rt, stack_object + 8u, 0u);
    put(rt, owner + 4u, stack_object);
    std::uint32_t count = word(rt, list + 0x38u);
    if (signed_of(count) > 0) {
        const float half_turn = std::bit_cast<float>(0x43340000u), pi = std::bit_cast<float>(0x40490FDBu), ninety = std::bit_cast<float>(0x42B40000u);
        std::uint32_t offset = 0u;
        for (std::uint32_t k = 0u; signed_of(k) < signed_of(count);) {
            const std::uint32_t entry = entries + ((k & 3u) << 4u);
            const float f21 = float_at(rt, entry);
            if (f21 <= 0.0f) {
                ++k;
                offset += 0x18u;
                continue;
            }
            const std::uint32_t element = word(rt, list + 0x3Cu) + offset;  // the delay slot of the jal
            (void)call_set(rt, ctx, 0x08B569A0u, {});
            (void)call_keep(rt, ctx, 0x08B56364u, {}, {float_at(rt, element), float_at(rt, element + 4u), float_at(rt, element + 8u)});
            const float first = call_keep(rt, ctx, 0x08B66D54u, {}, {float_at(rt, element + 0x10u)}).f0;
            const float angle = (psp_mul(first, half_turn) / pi) - ninety;  // f20
            const float second = call_keep(rt, ctx, 0x08B66FBCu, {}, {float_at(rt, element + 0xCu), float_at(rt, element + 0x14u)}).f0;
            (void)call_keep(rt, ctx, 0x08B5606Cu, {}, {psp_mul(second, half_turn) / pi});
            float scale;
            if (flag == 0u) {
                (void)call_keep(rt, ctx, 0x08B56128u, {}, {angle});
                (void)call_keep(rt, ctx, 0x08B55FB0u, {}, {float_at(rt, entry + 8u)});
                scale = float_at(rt, 0x08CE2FE0u + 8u);
            } else {
                scale = float_at(rt, 0x08CE2FE0u + 0xCu);
            }
            const float size = psp_mul(scale, float_at(rt, entry + 4u));
            (void)call_keep(rt, ctx, 0x08B562E0u, {}, {size, size, size});
            put_float(rt, stack_object + 8u, f21);
            put_float(rt, owner + 0x1Cu, f21);
            (void)call_set(rt, ctx, 0x08B54FB8u, {0x6Du});
            (void)call_set(rt, ctx, 0x08AFA170u, {word(rt, self + 0xB88u), word(rt, self + flag * 4u + 0xB8Cu), 0u, 0u});
            (void)call_set(rt, ctx, 0x08B58874u, {0x6Du});
            ++k;
            (void)call_set(rt, ctx, 0x08B56940u, {});
            count = word(rt, list + 0x38u);
            offset += 0x18u;
        }
    }
    put(rt, owner + 4u, 0u);
    put(rt, stack_object, 0x08CC2260u);
    (void)call_set(rt, ctx, 0x08AF86DCu, {stack_object});
}

// func_089109A0(self, f12 = t) -> f0: a piecewise curve. self[0x40] points to a table of 16-byte records {key, value, a, b} (floats at +0, +4, +8, +0xC); self[0x44] (signed byte) is the number of segments n, self[0x46] (signed byte) the way a segment is evaluated and self[0x47] (signed byte) what happens below the first key. No table: f0 = 0.0f.
// t below the first key: self[0x47] == 1 gives t * (value0 / max(key0, 0x00800000)) (the smallest normal float, the key itself when it is not below it), == 2 evaluates record 0 with the way self[0x46], anything else 0.0f. t not below it: n <= 0 gives the float at table + 16 * n + 4; otherwise the first k in 0..n-1 with t < key[k + 1] evaluates record k with the way self[0x46] and, when none, the value of record n (table + 16 * n + 4).
// The way, with b = r[0xC] and a = r[8]: 0 gives b + t * a, 1 gives b + a * (func_08B847A8(t) * 0x3E9A209B), 2 ends with the tail call func_08B84954(0x40135D8E * (b + t * a)), 3 ends with the tail call func_08B84954(0x40135D8E * (b + a * (func_08B847A8(t) * 0x3E9A209B))), any other 0.0f.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (table == 0u) {`; `if (mode == 1) {`; `} else if (mode < 2) {`; `ctx.fpr[0] = mode == 0 ? b + psp_mul(t, a) : 0.0f;`; `} else if (mode == 2) {`; `} else if (mode == 3) {`; `if (below == 1) {`; `if (!(first_key < tiny)) divisor = first_key;`; `} else if (below == 2) {`; `if (count <= 0) {`
void func_089109A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const gt::GuestFrame original_frame(ctx, 0x20u);
    const std::uint32_t self = ctx.gpr[4];
    const float t = ctx.fpr[12];
    const std::uint32_t table = word(rt, self + 0x40u);
    if (table == 0u) {
        ctx.fpr[0] = 0.0f;
        return;
    }
    const float scale = std::bit_cast<float>(0x3E9A209Bu), exponent = std::bit_cast<float>(0x40135D8Eu);
    const auto way = [&](std::uint32_t record) {
        const std::int32_t mode = signed_of(sext8(byte_u(rt, self + 0x46u)));
        const float b = float_at(rt, record + 0xCu), a = float_at(rt, record + 8u);
        const auto logarithmic = [&]() {
            const float r = call_keep(rt, ctx, 0x08B847A8u, {}, {t}).f0;
            return b + psp_mul(a, psp_mul(r, scale));
        };
        if (mode == 1) {
            ctx.fpr[0] = logarithmic();
        } else if (mode < 2) {
            ctx.fpr[0] = mode == 0 ? b + psp_mul(t, a) : 0.0f;
        } else if (mode == 2) {
            ctx.fpr[12] = psp_mul(exponent, b + psp_mul(t, a));
            tail_call(ctx, 0x08B84954u, {});
        } else if (mode == 3) {
            const float inner = logarithmic();
            ctx.fpr[12] = psp_mul(inner, exponent);
            tail_call(ctx, 0x08B84954u, {});
        } else {
            ctx.fpr[0] = 0.0f;
        }
    };
    const float first_key = float_at(rt, table);
    if (t < first_key) {
        const std::int32_t below = signed_of(sext8(byte_u(rt, self + 0x47u)));
        if (below == 1) {
            const float tiny = std::bit_cast<float>(0x00800000u);
            float divisor = tiny;
            if (!(first_key < tiny)) divisor = first_key;
            ctx.fpr[0] = psp_mul(t, float_at(rt, table + 4u) / divisor);
        } else if (below == 2) {
            way(table);
        } else {
            ctx.fpr[0] = 0.0f;
        }
        return;
    }
    const std::int32_t count = signed_of(sext8(byte_u(rt, self + 0x44u)));
    if (count <= 0) {
        ctx.fpr[0] = float_at(rt, table + (static_cast<std::uint32_t>(count) << 4u) + 4u);
        return;
    }
    for (std::int32_t k = 0; k != count; ++k) {
        if (t < float_at(rt, table + 16u * static_cast<std::uint32_t>(k + 1))) {
            way(table + 16u * static_cast<std::uint32_t>(k));
            return;
        }
    }
    ctx.fpr[0] = float_at(rt, table + (static_cast<std::uint32_t>(count) << 4u) + 4u);
}

// func_0893B494(self): updates three bytes and a float of the record r = self[8] (s0) from the record q = self[0xC] (s1 = q + 0x270): limit = (float)halfword q[0x23E] * 0x3DD67750; func_0893EB40(q + 0x270) (the "halved" test h, called three times) answers non-zero and limit > r[0x590]: r[0x734] = r[0x735] = 0 and nothing more. Otherwise x = min(r[0x584], 1.0f), f22 = r[0x580] / (r[0x580] + r[0x57C]), f21 = x - f22,
// f20 = (|f21| + f22) halved when the byte r[0x5F9] != 1 and halved again when h answers non-zero; r[0x734] = (min(trunc(f20 * 127.0f * D_08CF2990[0x68]), 0x7F) + r[0x734]) / 2 (the PSP's srl/sra division by 2: toward zero); then with c = max(f21, 0) (0.0f when f21 < 0) f20 = (1 - (1 - c / (1 - f22))^16) * 0x3F19999A + 0x3ECCCCCD (halved when h answers non-zero),
// r[0x735] = (min(trunc(f20 * 127.0f * D_08CF2990[0x6C]), 0x7F when it is >= 0x80) + r[0x735]) / 2, r[0x736] = the low byte of trunc((float)r[0x736] * D_08CF2990[0x70]) when that is below 0x80, else 0x7F, and r[0x5A0] *= D_08CF2990[0x74] (D_08CF2990 = 0x08CF2990). v0 = h's answer on the early exit, otherwise (the last trunc < 0x80).
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (first != 0u && !(limit <= float_at(rt, r + 0x590u))) {`; `if (ctx.gpr[2] != 0u) f20 = psp_mul(f20, 0.5f);`; `const std::uint32_t limited = scaled < 0x80 ? static_cast<std::uint32_t>(scaled) : 0x7Fu;`; `put8(rt, r + 0x736u, third < 0x80 ? (static_cast<std::uint32_t>(third) & 0xFFu) : 0x7Fu);`; `ctx.gpr[2] = third < 0x80 ? 1u : 0u;`
void func_0893B494(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const gt::GuestFrame original_frame(ctx, 0x20u);
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t q = word(rt, self + 0xCu), r = word(rt, self + 8u);
    const std::uint32_t halved_object = q + 0x270u;
    const float limit = psp_mul(static_cast<float>(static_cast<std::int32_t>(half_u(rt, q + 0x23Eu))), std::bit_cast<float>(0x3DD67750u));
    const std::uint32_t first = call_set(rt, ctx, 0x0893EB40u, {halved_object});
    float x;
    if (first != 0u && !(limit <= float_at(rt, r + 0x590u))) {
        put8(rt, r + 0x734u, 0u);
        put8(rt, r + 0x735u, 0u);
        return;
    }
    x = float_at(rt, r + 0x584u);
    if (1.0f < x) x = 1.0f;
    const float weight = float_at(rt, r + 0x580u);
    const float f22 = weight / (weight + float_at(rt, r + 0x57Cu));
    const float f21 = x - f22;
    float magnitude = f21;
    if (f21 < 0.0f) magnitude = -f21;
    float f20 = magnitude + f22;
    if (byte_u(rt, r + 0x5F9u) != 1u) f20 = psp_mul(f20, 0.5f);
    ctx.gpr[2] = call_set(rt, ctx, 0x0893EB40u, {halved_object});
    if (ctx.gpr[2] != 0u) f20 = psp_mul(f20, 0.5f);
    const std::uint32_t table = 0x08CF2990u;
    const float full = std::bit_cast<float>(0x42FE0000u);
    const auto half_sum = [](std::uint32_t value, std::uint32_t old) {
        const std::uint32_t sum = value + old;
        return static_cast<std::uint32_t>(static_cast<std::int32_t>(sum + (sum >> 31u)) >> 1);
    };
    {
        const std::uint32_t old = byte_u(rt, r + 0x734u);
        const std::int32_t scaled = static_cast<std::int32_t>(ctx.fpu_float_to_word(psp_mul(psp_mul(f20, full), float_at(rt, table + 0x68u)), 1u));
        put8(rt, r + 0x734u, half_sum(static_cast<std::uint32_t>(std::min(scaled, 0x7F)), old));
    }
    float clamped = 0.0f;
    if (!(f21 < 0.0f)) clamped = f21;
    float curve = 1.0f - (clamped / (1.0f - f22));
    curve = psp_mul(curve, curve);
    curve = psp_mul(curve, curve);
    curve = psp_mul(curve, curve);
    curve = psp_mul(curve, curve);
    f20 = psp_mul(1.0f - curve, std::bit_cast<float>(0x3F19999Au)) + std::bit_cast<float>(0x3ECCCCCDu);
    ctx.gpr[2] = call_set(rt, ctx, 0x0893EB40u, {halved_object});
    if (ctx.gpr[2] != 0u) f20 = psp_mul(f20, 0.5f);
    {
        const std::uint32_t old = byte_u(rt, r + 0x735u);
        const std::uint32_t old_third = byte_u(rt, r + 0x736u);
        const float old_float = float_at(rt, r + 0x5A0u);
        const std::int32_t scaled = static_cast<std::int32_t>(ctx.fpu_float_to_word(psp_mul(psp_mul(f20, full), float_at(rt, table + 0x6Cu)), 1u));
        const std::uint32_t limited = scaled < 0x80 ? static_cast<std::uint32_t>(scaled) : 0x7Fu;
        put8(rt, r + 0x735u, half_sum(limited, old));
        const std::int32_t third = static_cast<std::int32_t>(ctx.fpu_float_to_word(psp_mul(static_cast<float>(static_cast<std::int32_t>(old_third)), float_at(rt, table + 0x70u)), 1u));
        put8(rt, r + 0x736u, third < 0x80 ? (static_cast<std::uint32_t>(third) & 0xFFu) : 0x7Fu);
        put_float(rt, r + 0x5A0u, psp_mul(old_float, float_at(rt, table + 0x74u)));
        ctx.gpr[2] = third < 0x80 ? 1u : 0u;
    }
}

// func_0893CBCC(self): r = self[8] (s1), q = self[0xC] (s4); nothing happens when the byte r[0x69C] is zero or func_089557BC() answers non-zero. Otherwise func_089547A0(self), func_0893CA3C(self; f12 = r[0x6A8]) and r[0x69C] = func_0893C870(self, r[0x69C] << 4) & 0xFF; when its low nibble is non-zero: for i = 0..3 d_i = q[0x364 + 116 * (i >> 1)] - func_08955300(self, i)[0xC8] (0 when negative) fill sp[0..3];
// with a = d0, b = d1, c = d2, e = d3: x = a + (c - a) * q[0x20], y = b + (e - b) * q[0x20], u = (a + b) * 0.5f, w = (c + e) * 0.5f. The sums g (starts 0.0f) and r[0x700] / r[0x6FC] take func_08B4A430(x - y; f13 = q[0x1C]) when x differs from y (x > y: g = y * 0.5f, x < y: g = x * 0.5f, else g = x * 0.5f) and the same with u, w (f13 = q[0x18]), g += the smaller half of u / w; r[0x18] += g (skipped when u and w are both 0.0f).
// Then func_0893C3E4(r + 0x1C, r + 0x28, r + 0x34, r + 0x6FC, r + 0x700, r + 0x704) runs, p = min(r[0x54] * sum(r[0x6CC + 4 * j] * r[0x4C + 4 * j]) + r[0x60] * sum(r[0x6CC + 4 * j] * r[0x58 + 4 * j]), 0.0f) (j = 0..2) and r[0x6D4] = p when it is above the old value.
// Not registered: 3000 dense race cases compared equal (0 mismatches) and none of them changed memory, so the paths that write are proven only by reading them against the asm by hand (the gate cannot see them).
[[maybe_unused]] void func_0893CBCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x60u);
    const std::uint32_t r = word(rt, self + 8u);
    if (byte_u(rt, r + 0x69Cu) == 0u) return;
    const std::uint32_t q = word(rt, self + 0xCu);
    if (call_set(rt, ctx, 0x089557BCu, {self}) != 0u) return;
    (void)call_set(rt, ctx, 0x089547A0u, {self});
    (void)call_setf(rt, ctx, 0x0893CA3Cu, {self}, {float_at(rt, r + 0x6A8u)});
    const std::uint32_t nibbles = call_set(rt, ctx, 0x0893C870u, {self, byte_u(rt, r + 0x69Cu) << 4u}) & 0xFFu;
    put8(rt, r + 0x69Cu, nibbles);
    if ((nibbles & 0xFu) != 0u) {
        const auto sp = [&](std::uint32_t index) { return float_at(rt, frame.at(4u * index)); };
        float g = 0.0f;
        for (std::uint32_t i = 0u; i != 4u; ++i) {
            const std::uint32_t row = q + 116u * (i >> 1u);
            const float base = float_at(rt, row + 0x364u);
            const std::uint32_t entry = call_set(rt, ctx, 0x08955300u, {self, i});
            const float d = base - float_at(rt, entry + 0xC8u);
            if (d < 0.0f) put(rt, frame.at(4u * i), 0u);
            else put_float(rt, frame.at(4u * i), d);
        }
        const float a = sp(0u), b = sp(1u), c = sp(2u), e = sp(3u);
        const float rate = float_at(rt, q + 0x20u);
        const float half = std::bit_cast<float>(0x3F000000u);
        const float u = psp_mul(a + b, half), w = psp_mul(c + e, half);
        const float x = a + psp_mul(c - a, rate);
        const float y = b + psp_mul(rate, e - b);
        const float zero = 0.0f;
        bool skip_first = false;
        if (x == zero && y == zero) {
            g = 0.0f;
            skip_first = true;
        }
        if (!skip_first) {
            if (y < x) {
                const float r1 = call_setf(rt, ctx, 0x08B4A430u, {}, {x - y, float_at(rt, q + 0x1Cu)}).f0;
                put_float(rt, r + 0x700u, r1 + float_at(rt, r + 0x700u));
                g = psp_mul(y, half);
            } else if (x < y) {
                const float r1 = call_setf(rt, ctx, 0x08B4A430u, {}, {x - y, float_at(rt, q + 0x1Cu)}).f0;
                put_float(rt, r + 0x700u, r1 + float_at(rt, r + 0x700u));
                g = psp_mul(x, half);
            } else {
                g = psp_mul(x, half);
            }
        }
        float adjust = 0.0f;
        bool apply = true;
        if (u == zero && w == zero) apply = false;
        if (apply) {
            if (w < u) {
                const float r2 = call_setf(rt, ctx, 0x08B4A430u, {}, {u - w, float_at(rt, q + 0x18u)}).f0;
                put_float(rt, r + 0x6FCu, r2 + float_at(rt, r + 0x6FCu));
                adjust = psp_mul(w, half);
            } else if (u < w) {
                const float r2 = call_setf(rt, ctx, 0x08B4A430u, {}, {u - w, float_at(rt, q + 0x18u)}).f0;
                put_float(rt, r + 0x6FCu, r2 + float_at(rt, r + 0x6FCu));
                adjust = psp_mul(u, half);
            } else {
                adjust = psp_mul(u, half);
            }
            g = g + adjust;
        }
        put_float(rt, r + 0x18u, g + float_at(rt, r + 0x18u));
    }
    (void)call_set(rt, ctx, 0x0893C3E4u, {r + 0x1Cu, r + 0x28u, r + 0x34u, r + 0x6FCu, r + 0x700u, r + 0x704u});
    float sum_a = 0.0f, sum_b = 0.0f;
    for (std::uint32_t j = 0u; j != 3u; ++j) {
        const float f0 = float_at(rt, r + 0x6CCu + 4u * j);
        const float f1 = psp_mul(f0, float_at(rt, r + 0x4Cu + 4u * j));
        const float f2 = psp_mul(f0, float_at(rt, r + 0x58u + 4u * j));
        sum_a = sum_a + f1;
        sum_b = sum_b + f2;
    }
    float p = psp_mul(float_at(rt, r + 0x54u), sum_a) + psp_mul(sum_b, float_at(rt, r + 0x60u));
    if (0.0f < p) p = 0.0f;
    if (float_at(rt, r + 0x6D4u) < p) put_float(rt, r + 0x6D4u, p);
}

// func_0895B8C4(self, f12 = x) -> v0: 0 when func_0895B59C(self) answers zero, otherwise 1 after two weights are stored. r = self[8] (s0), q = self[0xC] (s2), w = r + 0x778 (s3, w[4] = w[8] = 0 first), T = D_08CF35A0 (0x08CF35A0). func_08B498AC(sp + 4, sp, f12 = r[0x51C]) fills the pair {sp[0], sp[4]}. With T[0x2C] != 0: t = x when T[0x30] != 0, else r[0x6F8];
// u = (r[0x6C4] * sp[0] - (r[0x6C8] - t * q[0x10]) * sp[4]) - r[0x6C4], d = (r[0x5FC] * q[0x318] - r[0x600] * q[0x31C]) - u (q[0x318], q[0x31C] are the floats at q + 0x270 + 0xA8 and + 0xAC); w[4] = 1.0f when T[0x38] <= d, 0.0f when d <= -T[0x34], else (d + T[0x34]) / (T[0x38] + T[0x34]).
// With T[0x3C] != 0: s = x when T[0x40] != 0, else r[0x6F8]; e = (s + s) * q[0x2C], a = func_08955300(self, 2)[0x34], b = func_08955300(self, 3)[0x34] - a; a negative e is negated together with b; d2 = b - e: w[8] = 1.0f when T[0x48] <= d2, 0.0f when d2 <= -T[0x44], else (d2 + T[0x44]) / (T[0x48] + T[0x44]). v0 = 1 on every path that gets past the first call.
// Not registered: 3000 dense race cases compared equal (0 mismatches) and none of them changed memory, so the paths that write are proven only by reading them against the asm by hand (the gate cannot see them).
[[maybe_unused]] void func_0895B8C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const float x = ctx.fpr[12];
    GuestFrame frame(ctx, 0x40u);
    if (call_set(rt, ctx, 0x0895B59Cu, {self}) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    ctx.gpr[3] = 0u;
    const std::uint32_t r = word(rt, self + 8u);
    const std::uint32_t w = r + 0x778u;
    put(rt, w + 4u, 0u);
    put(rt, w + 8u, 0u);
    const std::uint32_t q = word(rt, self + 0xCu);  // the delay slot of the jal
    (void)call_setf(rt, ctx, 0x08B498ACu, {frame.at(4u), frame.at(0u)}, {float_at(rt, r + 0x51Cu)});
    const std::uint32_t table = 0x08CF35A0u;
    const auto weight = [&](float value, float high, float band) {
        if (high <= value) return 1.0f;
        if (value <= -band) return 0.0f;
        return (value + band) / (high + band);
    };
    if (word(rt, table + 0x2Cu) != 0u) {
        const float t = word(rt, table + 0x30u) != 0u ? x : float_at(rt, r + 0x6F8u);
        const float rate = float_at(rt, q + 0x10u);
        const float p = float_at(rt, r + 0x6C8u) - psp_mul(t, rate);
        const float c = float_at(rt, r + 0x6C4u);
        const float u = (psp_mul(c, float_at(rt, frame.at(0u))) - psp_mul(p, float_at(rt, frame.at(4u)))) - c;
        const std::uint32_t block = q + 0x270u;
        const float left = psp_mul(float_at(rt, r + 0x5FCu), float_at(rt, block + 0xA8u));
        const float right = psp_mul(float_at(rt, r + 0x600u), float_at(rt, block + 0xACu));
        const float d = (left - right) - u;
        const float high = float_at(rt, table + 0x38u), band = float_at(rt, table + 0x34u);
        put_float(rt, w + 4u, weight(d, high, band));
    }
    ctx.gpr[3] = 1u;
    if (word(rt, table + 0x3Cu) != 0u) {
        const float s = word(rt, table + 0x40u) != 0u ? x : float_at(rt, r + 0x6F8u);
        float e = psp_mul(s + s, float_at(rt, q + 0x2Cu));
        const std::uint32_t first = call_set(rt, ctx, 0x08955300u, {self, 2u});
        const float a = float_at(rt, first + 0x34u);
        const std::uint32_t second = call_set(rt, ctx, 0x08955300u, {self, 3u});
        float b = float_at(rt, second + 0x34u) - a;
        if (e < 0.0f) {
            e = -e;
            b = -b;
        }
        const float d2 = b - e;
        put_float(rt, w + 8u, weight(d2, float_at(rt, table + 0x48u), float_at(rt, table + 0x44u)));
    }
    ctx.gpr[2] = 1u;
}

// func_0895C140(self): q = self[0xC], r = self[8] (s6), P = q + 0x270 (a block of per-side data: bytes at P + 0x14 + i, floats at P + 0x1C + 4 * i). When the byte P[0] == 7 func_08948324() runs first (a0 = self, a1 = 7). For the sides i = 0, 1 (a = 2 * i, b = a ^ 1) whose byte P[0x14 + i] - 6 is 0 or 1 and while r[0x6C4] is not below 0x4031C71D: g = sp[0] is func_0895B5B0(self, sp)'s answer when it answers non-zero, otherwise (r[0x6C4] not above 0x42480001)
// g = min(|r[0x520]| * 0x40747645, 1.0f); p = P[0x1C + 4 * i] * g (nothing when it is 0.0f); A = func_08955300(self, a), B = func_08955300(self, b), m = (A[0x34] + B[0x34]) * 0.5f, raised by m / 8 (0x3E000000) when r[0x520] > 0 and lowered by m / 8 when r[0x520] < 0; B[0x34] < m gives B[0x9C] += p * 0x3EE00000 and A[0x9C] -= p * 0x3F100000, m < B[0x34] gives B[0x9C] -= p * 0x3F100000 and A[0x9C] += p * 0x3EE00000.
// Not registered: 3000 dense race cases compared equal (0 mismatches) and none of them changed memory, so the paths that write are proven only by reading them against the asm by hand (the gate cannot see them).
[[maybe_unused]] void func_0895C140(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t q = word(rt, self + 0xCu), r = word(rt, self + 8u);
    GuestFrame frame(ctx, 0x40u);
    const std::uint32_t block = q + 0x270u;
    if (byte_u(rt, block) == 7u) (void)call_set(rt, ctx, 0x08948324u, {self, 7u});
    const std::uint32_t slot = frame.at(0u);
    for (std::uint32_t i = 0u; i != 2u; ++i) {
        const std::uint32_t a = 2u * i, b = a ^ 1u;
        if (byte_u(rt, block + i + 0x14u) - 6u > 1u) continue;
        put(rt, slot, 0u);
        if (float_at(rt, r + 0x6C4u) < std::bit_cast<float>(0x4031C71Du)) continue;
        float g;
        if (call_set(rt, ctx, 0x0895B5B0u, {self, slot}) != 0u) {
            g = float_at(rt, slot);
        } else {
            if (std::bit_cast<float>(0x42480001u) < float_at(rt, r + 0x6C4u)) continue;
            g = float_at(rt, r + 0x520u);
            put_float(rt, slot, g);
            if (g < 0.0f) {
                g = -g;
                put_float(rt, slot, g);
            }
            g = psp_mul(float_at(rt, slot), std::bit_cast<float>(0x40747645u));
            put_float(rt, slot, g);
            if (1.0f < g) {
                g = 1.0f;
                put_float(rt, slot, g);
            }
        }
        const float p = psp_mul(float_at(rt, block + 0x1Cu + 4u * i), g);
        if (p == 0.0f) continue;
        const std::uint32_t first = call_set(rt, ctx, 0x08955300u, {self, a});
        const std::uint32_t second = call_set(rt, ctx, 0x08955300u, {self, b});
        const float f4 = float_at(rt, second + 0x34u);
        const float side = float_at(rt, r + 0x520u);
        float m = psp_mul(float_at(rt, first + 0x34u) + f4, 0.5f);
        const float eighth = psp_mul(m, std::bit_cast<float>(0x3E000000u));
        if (0.0f < side) m = m + eighth;
        else if (side < 0.0f) m = m - eighth;
        const float big = psp_mul(p, std::bit_cast<float>(0x3F100000u)), small = psp_mul(p, std::bit_cast<float>(0x3EE00000u));
        if (f4 < m) {
            put_float(rt, second + 0x9Cu, small + float_at(rt, second + 0x9Cu));
            put_float(rt, first + 0x9Cu, float_at(rt, first + 0x9Cu) - big);
        } else if (m < f4) {
            put_float(rt, second + 0x9Cu, float_at(rt, second + 0x9Cu) - big);
            put_float(rt, first + 0x9Cu, small + float_at(rt, first + 0x9Cu));
        }
    }
    ctx.gpr[2] = 2u;  // the addiu v0, zero, 2 of the loop test
}

}  // namespace
}  // namespace hot_batch_96
}  // namespace gt::game

#define HOT96(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_96::name, gt::ReturnKind::kind)
#define HOT96N(address, name, kind) GT_DECOMP_NESTED(address, gt::game::hot_batch_96::name, gt::ReturnKind::kind)
// HOT96(0x088616A8u, func_088616A8, Void);  // HOT96: 3000 dense race cases (16,430 calls) and 98 fast-gate cases, none changed memory
// HOT96(0x0889B810u, func_0889B810, Word);  // HOT96: 3000 dense race cases (11,810 calls) and 87 fast-gate cases, none changed memory
HOT96(0x089109A0u, func_089109A0, Float);
HOT96(0x0893B494u, func_0893B494, Word);
// HOT96(0x0893CBCCu, func_0893CBCC, Void);  // HOT96: 3000 dense race cases (12,088 calls) and 83 fast-gate cases, none changed memory
// HOT96(0x0895B8C4u, func_0895B8C4, Word);  // HOT96: 3000 dense race cases (12,092 calls) and 83 fast-gate cases, none changed memory
// HOT96(0x0895C140u, func_0895C140, Word);  // HOT96: 3000 dense race cases (12,088 calls) and 83 fast-gate cases, none changed memory
