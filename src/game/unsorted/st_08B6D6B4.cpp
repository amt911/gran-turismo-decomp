// Structured rewrites of functions from 08B6D6B4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B6D6B4 {

using namespace gt::game::structured;

// ldexp / scalbn on the soft-float library: (a0:a1 = a double x, a2 = n). Returns the 64-bit result in v0:v1.
void func_08B6E74C(Runtime &rt, AllegrexContext &ctx) {
    const u32 n = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    u32 lo = argument(ctx, 0);
    u32 hi = argument(ctx, 1);
    // 0x08B71394: lo:hi = a * b.
    const auto multiply = [&](u32 a_lo, u32 a_hi, u32 b_lo, u32 b_hi) {
        const u64 product = call_wide(rt, ctx, 0x08B71394u, {a_lo, a_hi, b_lo, b_hi});
        lo = static_cast<u32>(product);
        hi = static_cast<u32>(product >> 32);
    };
    // copysign(c, x) * c, result in v0:v1.
    const auto scaled = [&](u32 c_lo, u32 c_hi) {
        const u64 signed_c = call_wide(rt, ctx, 0x08B6EE10u, {c_lo, c_hi, lo, hi});
        multiply(static_cast<u32>(signed_c), static_cast<u32>(signed_c >> 32), c_lo, c_hi);
        give_pair(ctx, lo, hi);
    };
    s32 exponent = static_cast<s32>((hi >> 20) & 0x7FFu);
    if (exponent == 0) {
        if (((hi & 0x7FFFFFFFu) | lo) == 0u) {
            give_pair(ctx, lo, hi);
            return;
        }
        multiply(lo, hi, word(rt, 0x08CB68E0u), word(rt, 0x08CB68E4u));
        exponent = static_cast<s32>((hi >> 20) & 0x7FFu) - 54;
        if (signed_of(n) < static_cast<s32>(0xFFFF3CB0u)) {
            multiply(lo, hi, word(rt, 0x08CB68E8u), word(rt, 0x08CB68ECu));
            give_pair(ctx, lo, hi);
            return;
        }
    }
    if (exponent == 0x7FF) {
        const u64 sum = call_wide(rt, ctx, 0x08B71328u, {lo, hi, lo, hi});
        give_pair(ctx, static_cast<u32>(sum), static_cast<u32>(sum >> 32));
        return;
    }
    exponent += signed_of(n);
    if (!(exponent < 2047)) {
        scaled(word(rt, 0x08CB68F0u), word(rt, 0x08CB68F4u));
        return;
    }
    if (exponent > 0) {
        give_pair(ctx, lo, (hi & ~0x7FF00000u) | (static_cast<u32>(exponent) << 20));
        return;
    }
    if (exponent < -53) {
        if (static_cast<s32>(0xC350u) < signed_of(n)) scaled(word(rt, 0x08CB68F0u), word(rt, 0x08CB68F4u));
        else scaled(word(rt, 0x08CB68E8u), word(rt, 0x08CB68ECu));
        return;
    }
    multiply(lo, (hi & ~0x7FF00000u) | (static_cast<u32>(exponent + 54) << 20), word(rt, 0x08CB68F8u),
             word(rt, 0x08CB68FCu));
    give_pair(ctx, lo, hi);
}

// (a, b, c, d): stores the four words in the frame, converts (a, b) into sp + 0x10 and (c, d) into sp + 0x28 with
// 0x08B72314, flips sp + 0x2C, combines the two with 0x08B70F70 into sp + 0x40 and hands the result to 0x08B72030.
void func_08B712B0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x70u);
    put(rt, frame.at(0u), argument(ctx, 0));
    put(rt, frame.at(4u), argument(ctx, 1));
    put(rt, frame.at(8u), argument(ctx, 2));
    put(rt, frame.at(0xCu), argument(ctx, 3));
    call(rt, ctx, 0x08B72314u, {frame.at(0u), frame.at(0x10u)});
    call(rt, ctx, 0x08B72314u, {frame.at(8u), frame.at(0x28u)});
    put(rt, frame.at(0x2Cu), word(rt, frame.at(0x2Cu)) ^ 1u);
    const u32 result = call(rt, ctx, 0x08B70F70u, {frame.at(0x10u), frame.at(0x28u), frame.at(0x40u)});
    call(rt, ctx, 0x08B72030u, {result});
}

// Builds a 0x20-byte record at sp (a0, a1, a2, t0, t1 in the words at +0, +4, +8, +0x10, +0x14) and passes it to 0x08B72030.
void func_08B71E98(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0u), argument(ctx, 0));
    put(rt, frame.at(4u), argument(ctx, 1));
    put(rt, frame.at(8u), argument(ctx, 2));
    put(rt, frame.at(0x10u), argument(ctx, 4));
    put(rt, frame.at(0x14u), argument(ctx, 5));
    call(rt, ctx, 0x08B72030u, {frame.at(0u)});
}

// (record, out): clears a 0x4E8-byte frame buffer with memset, sets the buffer's +0x4D0 to record + 1, runs 0x08B7394C on
// the buffer and its 0x4E8 record; returns 0 when that fails or the record kind is 2; else walks the 8-byte entries from
// sp + 0x4EC to sp + 0xE84 into out (bytes at +0x4E0, words at +0x10) and copies the record's fields into out; returns out.
void func_08B73CB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    GuestFrame frame(ctx, 0xEC0u);
    call(rt, ctx, guest::memset, {frame.at(0u), 0u, 0x4E8u});
    put(rt, frame.at(0x4D0u), record + 1u);
    const u32 failed = call(rt, ctx, 0x08B7394Cu, {frame.at(0u), frame.at(0x4E8u)});
    const u32 kind = word(rt, frame.at(0xE90u));
    give(ctx, kind);  // v1
    if (failed != 0u || kind == 2u) {
        give(ctx, 0u);
        return;
    }
    const u32 end = frame.at(0xE84u);
    u32 source = frame.at(0x4ECu);
    u32 cell = out;
    u32 slot = out;
    do {
        const u32 flag = u8_at(rt, source);
        put8(rt, cell + 0x4E0u, flag);
        if (flag == 1u || flag == 2u) put(rt, slot + 0x10u, word(rt, source - 4u));
        else put(rt, slot + 0x10u, 0u);
        source += 8u;
        cell += 1u;
        slot += 4u;
    } while (source != end);
    put(rt, out + 8u, word(rt, frame.at(0xE84u)));
    put16(rt, out + 0x4DCu, word(rt, frame.at(0xE88u)));
    put16(rt, out + 0x4DEu, word(rt, frame.at(0xEA4u)));
    put(rt, out + 0xCu, word(rt, frame.at(0x4E4u)));
    put(rt, out + 4u, word(rt, frame.at(0xEACu)));
    give(ctx, out);
}

} // namespace st_08B6D6B4
} // namespace gt::game

GT_DECOMP(0x08B6E74Cu, gt::game::st_08B6D6B4::func_08B6E74C, gt::ReturnKind::Word);
GT_DECOMP(0x08B712B0u, gt::game::st_08B6D6B4::func_08B712B0, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08B71E98u, gt::game::st_08B6D6B4::func_08B71E98, gt::ReturnKind::Word);
GT_DECOMP(0x08B73CB8u, gt::game::st_08B6D6B4::func_08B73CB8, gt::ReturnKind::Word);
