// Structured rewrites of functions from 08B05444 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B05444 {

using namespace gt::game::structured;

// Sets the four float arguments (f12-f15) from the flag bit 4 at self+0xE2 (identity or swap), calls 0x08B5A838, 0x08B569A0,
// builds a 64-bit value from 0x08C45F08(self, self+0x20) into the frame records for 0x08C46184, runs 0x08B566BC on the record
// and finishes with 0x08B053E8(self->0xD8) and 0x08B56940.
void func_08B05444(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x70u);
    const bool flagged = (u16_at(rt, self + 0xE2u) & 4u) != 0u;
    call_full(rt, ctx, 0x08B5A838u, {}, {flagged ? 0.0f : 1.0f, flagged ? 1.0f : 0.0f, 0.0f, 1.0f});
    call(rt, ctx, 0x08B569A0u);
    const u64 value = call_wide(rt, ctx, 0x08C45F08u, {self, self + 0x20u});
    const u32 low = static_cast<u32>(value), high = static_cast<u32>(value >> 32);
    put(rt, frame.at(0x50u), low);
    put(rt, frame.at(0x54u), high);
    put(rt, frame.at(0u), low);
    put(rt, frame.at(4u), high);
    call(rt, ctx, 0x08C46184u, {frame.at(8u), low, high});
    call(rt, ctx, 0x08B566BCu, {frame.at(8u)});
    call(rt, ctx, 0x08B053E8u, {word(rt, self + 0xD8u)});
    call(rt, ctx, 0x08B56940u);
}

// Converts the input record at `input` (float argument f12 is the scale) into two 64-bit values, through 0x08C45EA8 and
// the scratch record built by 0x08BBBECC, and writes them with 0x08C46508 to `out` and `out+0xC`; v0 is that last call's result.
void func_08B057F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 input = argument(ctx, 1);
    const float scale = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    const u32 record = frame.at(0x10u);
    const u64 first = call_wide(rt, ctx, 0x08C45EA8u, {input});
    const u32 first_low = static_cast<u32>(first), first_high = static_cast<u32>(first >> 32);
    put(rt, frame.at(0xCu), first_high);
    put(rt, frame.at(0x20u), first_low);
    put(rt, frame.at(0x24u), first_high);
    put(rt, frame.at(8u), first_low);
    call(rt, ctx, 0x08BBBECCu, {record, first_low, frame.at(0xCu)});
    call(rt, ctx, 0x08C46508u, {out, record});
    const GuestResult second = call_full(rt, ctx, 0x08C45EA8u, {input + 0xCu}, {scale});
    const u32 second_low = second.v0, second_high = second.v1;
    put(rt, frame.at(4u), second_high);
    put(rt, frame.at(0x20u), second_low);
    put(rt, frame.at(0x24u), second_high);
    put(rt, frame.at(0u), second_low);
    call(rt, ctx, 0x08BBBECCu, {record, second_low, frame.at(4u)});
    call(rt, ctx, 0x08C46508u, {out + 0xCu, record});
}

// Fills `other`'s tables from `self` (f12 = scale): for each halfword index of the list at self+0x24 it calls 0x08AFEC54 on
// other->0 + 240*index with the records of self+0xC (stride 0x18) and marks the record's halfword 0xE4 as -1; then for each
// row at self+0x18 (weight, count) it copies `count` floats from self+0 (stride 0x70) to other->0x60 + 84*weight + 0x34.
// v0 ends as 4*rows without rows, 84*weight of the last row when its count is not positive, else 0.
void func_08B058A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    const float scale = float_argument(ctx, 0);
    u32 cursor = word(rt, self + 0x24u);
    const u32 cursor_end = cursor + 2u * word(rt, self + 0x34u);
    u32 record = word(rt, self + 0xCu);
    while (cursor != cursor_end) {
        const u32 index = static_cast<u32>(s16_at(rt, cursor));
        const u32 base = word(rt, other) + index * 240u;
        call(rt, ctx, 0x08AFEC54u, {base, record, record + 0xCu}, {scale});
        cursor += 2u;
        record += 0x18u;
        put16(rt, base + 0xE4u, 0xFFFFu);
    }
    u32 row = word(rt, self + 0x18u);
    const u32 rows_end = row + word(rt, self + 0x38u) * 4u;
    u32 source = word(rt, self);
    u32 result = word(rt, self + 0x38u) * 4u;
    while (row != rows_end) {
        const s32 weight = s16_at(rt, row);
        const s32 count = s16_at(rt, row + 2u);
        u32 out = word(rt, other + 0x60u) + static_cast<u32>(weight) * 84u + 0x34u;
        result = static_cast<u32>(weight) * 84u;
        if (count > 0) {
            for (s32 k = 0; k < count; ++k) {
                const float value = float_at(rt, source + 0x60u);
                source += 0x70u;
                put_float(rt, out, value);
                out += 4u;
            }
            result = 0u;
        }
        row += 4u;
    }
    give(ctx, result);
}

// When the word at object+0x34 is set, calls 0x08B05B1C on the object `count` times (count = word at object+0x40, f12 = scale)
// and tail-calls 0x08B058A0(object, argument, f12); otherwise returns 0.
void func_08B05D24(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    const float scale = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    bool tail = false;
    give(ctx, word(rt, object + 0x34u));
    if (word(rt, object + 0x34u) != 0u) {
        const s32 count = signed_of(word(rt, object + 0x40u));
        if (count > 0) {
            s32 done = 0;
            do {
                call(rt, ctx, 0x08B05B1Cu, {object}, {scale});
                done += 1;
            } while (done < signed_of(word(rt, object + 0x40u)));
        }
        tail = true;
    }
    if (tail) tail_call(ctx, 0x08B058A0u, {object, other});
}

// Fills `self` from `src`: copies a 12-byte header, converts it with 0x08BAE264/0x08BAE2B0 into self+0xC, runs 0x08B0603C
// (f12, f13) storing its float at self+0x64, packs the bit fields from t0/t1 at self+0x6C and calls 0x08B062BC. If the float
// at src+0x28 is non-zero it also builds two sub-objects at self+0x70 and self+0xE0 from 0x08B0562C's triples, each with
// the copy, two 0x08BBBEC4 heights summed at +0x64 and the packed word from t1/t0. Returns 3 then, else 1.
void func_08B066B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 array = argument(ctx, 1);
    const u32 src = argument(ctx, 2);
    const u32 other = argument(ctx, 3);
    const u32 field0 = argument(ctx, 4);
    const u32 field1 = argument(ctx, 5);
    const float first = float_argument(ctx, 0);
    const float second = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x90u);
    put(rt, self + 0x00u, word(rt, src + 0x00u));
    put(rt, self + 0x04u, word(rt, src + 0x04u));
    put(rt, self + 0x08u, word(rt, src + 0x08u));
    const u64 header = call_wide(rt, ctx, 0x08BAE264u, {src + 0xCu, src});
    call(rt, ctx, 0x08BAE2B0u, {self + 0x0Cu, static_cast<u32>(header), static_cast<u32>(header >> 32)});
    put(rt, self + 0x68u, 0u);
    put_float(rt, self + 0x60u, float_at(rt, src + 0x34u));
    const float scored = call_float(rt, ctx, 0x08B0603Cu, {self, src, other}, {first, second});
    put_float(rt, self + 0x64u, scored);
    u32 packed = word(rt, self + 0x6Cu);
    packed = with_bit_field(packed, 0xFFFu, 0u, 12u);
    packed = with_bit_field(packed, field0, 12u, 10u);
    packed = with_bit_field(packed, 0x3FFu, 22u, 10u);
    put(rt, self + 0x6Cu, packed);
    call(rt, ctx, 0x08B062BCu, {self, other, array});
    const float scale = float_at(rt, src + 0x28u);
    if (scale == 0.0f) {
        give(ctx, 1u);
        return;
    }
    call(rt, ctx, 0x08B0562Cu, {src, frame.at(0x18u), frame.at(0x24u)});
    const auto build_extra = [&](u32 base, u32 triple, float top) {
        put(rt, base + 0x00u, word(rt, triple + 0x00u));
        put(rt, base + 0x04u, word(rt, triple + 0x04u));
        put(rt, base + 0x08u, word(rt, triple + 0x08u));
        const u64 copy = call_wide(rt, ctx, 0x08BAE264u, {src + 0xCu, triple});
        call(rt, ctx, 0x08BAE2B0u, {base + 0x0Cu, static_cast<u32>(copy), static_cast<u32>(copy >> 32)});
        put(rt, base + 0x68u, bits_of(scale));
        put_float(rt, base + 0x60u, top);
        const float one = call_float(rt, ctx, 0x08BBBEC4u, {base, other + 0x38u});
        const float two = call_float(rt, ctx, 0x08BBBEC4u, {base + 0x0Cu, other + 0x50u});
        put_float(rt, base + 0x64u, one + two);
        u32 bits = word(rt, base + 0x6Cu);
        bits = with_bit_field(bits, field1, 0u, 12u);
        bits = with_bit_field(bits, field0, 12u, 10u);
        bits = with_bit_field(bits, 0x3FFu, 22u, 10u);
        put(rt, base + 0x6Cu, bits);
        call(rt, ctx, 0x08B062BCu, {base, other, array});
    };
    build_extra(self + 0x70u, frame.at(0x18u), float_at(rt, src + 0x38u));
    build_extra(self + 0xE0u, frame.at(0x24u), float_at(rt, src + 0x3Cu));
    give(ctx, 3u);
}

} // namespace st_08B05444
} // namespace gt::game

GT_DECOMP(0x08B05444u, gt::game::st_08B05444::func_08B05444, gt::ReturnKind::Word);
GT_DECOMP(0x08B057F0u, gt::game::st_08B05444::func_08B057F0, gt::ReturnKind::Word);
GT_DECOMP(0x08B058A0u, gt::game::st_08B05444::func_08B058A0, gt::ReturnKind::Word);
GT_DECOMP(0x08B05D24u, gt::game::st_08B05444::func_08B05D24, gt::ReturnKind::Word);
GT_DECOMP(0x08B066B8u, gt::game::st_08B05444::func_08B066B8, gt::ReturnKind::Word);
