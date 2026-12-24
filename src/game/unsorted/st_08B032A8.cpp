// Structured rewrites of functions from 08B032A8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B032A8 {

using namespace gt::game::structured;

namespace {

// The packed word at block +0x6C: `low` in bits 0-11, `middle` in bits 12-21, ones in bits 22-31.
static void put_packed_word_r177(Runtime &rt, u32 block, u32 low, u32 middle) {
    u32 packed = word(rt, block + 0x6Cu);
    packed = with_bit_field(packed, low, 0u, 12u);
    packed = with_bit_field(packed, middle, 12u, 10u);
    packed = with_bit_field(packed, 0x3FFu, 22u, 10u);
    put(rt, block + 0x6Cu, packed);
}

} // namespace

// (object, point, direction, entry_out, exit_out): clips the parameter range [0, 1] against the planes of `object` (count in
// bits 12-15 of word(object+0x1FC), 16-byte records from object+0xE0, cursor at frame+0): d = 0x08C46364(0x08C45D84(&cursor),
// point), n = 0x08BBBEC4(0x08C45D7C(&cursor), direction); n == 0 rejects when d >= 0, else t = -d / n raises the entry when
// n < 0 or lowers the exit when n >= 0, and an entry at or above the exit rejects. Stores entry/exit when non-null; returns
// 1 when accepted, 0 when rejected.
void func_08B032A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 point = argument(ctx, 1);
    const u32 direction = argument(ctx, 2);
    const u32 entry_out = argument(ctx, 3);
    const u32 exit_out = argument(ctx, 4);
    GuestFrame frame(ctx, 0x40u);
    const u32 begin = object + 0xE0u;
    float entry = 0.0f;
    float exit = 1.0f;
    const u32 end = object + 0xE0u + bit_field(word(rt, object + 0x1FCu), 12u, 4u) * 16u;
    put(rt, frame.at(0u), begin);
    if (end != begin) {
        for (;;) {
            const u32 plane = call(rt, ctx, 0x08C45D84u, {frame.at(0u)});
            const float distance = call_float(rt, ctx, 0x08C46364u, {plane, point});
            const u32 normal = call(rt, ctx, 0x08C45D7Cu, {frame.at(0u)});
            const float slope = call_float(rt, ctx, 0x08BBBEC4u, {normal, direction});
            if (slope == 0.0f) {
                if (0.0f <= distance) {
                    give(ctx, 0u);
                    return;
                }
            } else {
                const float t = -distance / slope;
                if (slope < 0.0f) {
                    if (entry < t) entry = t;
                } else if (t < exit) {
                    exit = t;
                }
                if (!(exit > entry)) {
                    give(ctx, 0u);
                    return;
                }
            }
            const u32 next = word(rt, frame.at(0u)) + 0x10u;
            put(rt, frame.at(0u), next);
            if (end == next) break;
        }
    }
    if (entry_out != 0u) put_float(rt, entry_out, entry);
    if (exit_out != 0u) put_float(rt, exit_out, exit);
    give(ctx, 1u);
}

// Fills `other`'s tables from `self` (f12 = scale): for each halfword index of the list at self+0x24 it calls 0x08AFEC54 on
// other->0 + 240*index with the records of self+0xC (stride 0x18) and marks the record's halfword 0xE4 as -1; then for each
// row at self+0x18 (weight, count) it copies `count` floats from self+0 (stride 0x70) to other->0x60 + 84*weight + 0x34.
// v0 ends as 4*rows without rows, 84*weight of the last row when its count is not positive, else 0.
void func_08B058A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    const float scale = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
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
        u32 out = word(rt, other + 0x60u) + static_cast<u32>(weight) * 84u + 0x34u;
        result = static_cast<u32>(weight) * 84u;
        if (s16_at(rt, row + 2u) > 0) {
            // The count is read again after every store.
            for (s32 k = 0; k < s16_at(rt, row + 2u); ++k) {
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

// As 0x08B0603C with four products: vectors a0 +0 / +0xC against block a2 and +0x18 / +0x24 against block a3.
// a1 is the record with the factors; f12 scales the floor, f13 caps the record's limit.
void func_08B060E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 vectors = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 first_block = argument(ctx, 2);
    const u32 second_block = argument(ctx, 3);
    const float scale = float_argument(ctx, 0);
    const float cap = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const float product0 = call_float(rt, ctx, 0x08BBBEC4u, {vectors, first_block + 0x38u});
    const float product1 = call_float(rt, ctx, 0x08BBBEC4u, {vectors + 0xCu, first_block + 0x50u});
    const float product2 = call_float(rt, ctx, 0x08BBBEC4u, {vectors + 0x18u, second_block + 0x38u});
    const float product3 = call_float(rt, ctx, 0x08BBBEC4u, {vectors + 0x24u, second_block + 0x50u});
    const float total = (product0 + product1) + (product2 + product3);
    float limit = float_at(rt, record + 0x30u);
    if (!(limit < cap)) limit = cap;
    const float floor_value = psp_mul(-limit, scale);
    const float scaled = psp_mul(total, float_at(rt, record + 0x2Cu));
    const float clamped = scaled < floor_value ? scaled : floor_value;
    give_float(ctx, clamped + total);
}

// Builds the three 0x70-byte blocks of the object (a0), one per axis, from the two sources a2 and a3; a1 and t0 go into
// the blocks' packed words and calls, f12 / f13 to 0x08B05F9C. Returns 3.
void func_08B063FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 extra = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 other = argument(ctx, 3);
    const u32 middle = argument(ctx, 4);
    const float scale = float_argument(ctx, 0);
    const float cap = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x90u);

    const u64 difference = call_wide(rt, ctx, 0x08BAC270u, {source + 0x18u, other + 0x20u});
    const u32 difference_low = static_cast<u32>(difference), difference_high = static_cast<u32>(difference >> 32);
    put(rt, frame.at(0x18u), difference_low);
    put(rt, frame.at(0x1Cu), difference_high);
    put(rt, frame.at(0x40u), difference_low);
    put(rt, frame.at(0x44u), difference_high);
    const u64 projected = call_wide(rt, ctx, 0x08C4AC98u, {frame.at(0x18u), source + 0xCu});
    const u32 pair = static_cast<u32>(projected);
    const u32 third = static_cast<u32>(projected >> 32);
    put(rt, frame.at(0x24u), third);
    put(rt, frame.at(0x40u), pair);
    put(rt, frame.at(0x44u), third);
    put(rt, frame.at(0x20u), pair);
    call(rt, ctx, 0x08BAC428u, {frame.at(0x34u), word(rt, pair), word(rt, pair + 4u)});
    call(rt, ctx, 0x08BAC428u, {frame.at(0x28u), frame.at(0x34u), word(rt, frame.at(0x24u))});

    for (u32 axis = 0u; axis < 3u; ++axis) {
        const u32 block = object + axis * 0x70u;
        for (u32 i = 0u; i < 3u; ++i) put_float(rt, block + i * 4u, i == axis ? 1.0f : 0.0f);
        const u64 vector = call_wide(rt, ctx, 0x08BAE264u, {source + 0xCu, block});
        const u32 low = static_cast<u32>(vector), high = static_cast<u32>(vector >> 32);
        put(rt, frame.at(0x40u), low);
        put(rt, frame.at(0x44u), high);
        put(rt, frame.at(0x10u - axis * 8u), low);
        put(rt, frame.at(0x14u - axis * 8u), high);
        call(rt, ctx, 0x08BAE2B0u, {block + 0xCu, low, high});
        const float sample = float_at(rt, source + 0x34u + axis * 4u);
        const float weight = float_at(rt, frame.at(0x28u + axis * 4u));
        put_float(rt, block + 0x68u, float_of(0xFF7FFFFFu));
        put_float(rt, block + 0x60u, sample);
        const float result = call_float(rt, ctx, 0x08B05F9Cu, {block, other}, {scale, cap, weight});
        put_float(rt, block + 0x64u, result);
        put_packed_word_r177(rt, block, 0xFFFu, middle);
        call(rt, ctx, 0x08B062BCu, {block, other, extra});
    }
    give(ctx, 3u);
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
    const u32 x = word(rt, src), y = word(rt, src + 4u), z = word(rt, src + 8u);
    put(rt, self, x);
    put(rt, self + 4u, y);
    put(rt, frame.at(0x44u), array);
    put(rt, self + 8u, z);
    put(rt, frame.at(0x48u), field0);
    put(rt, frame.at(0x4Cu), field1);
    // Converts the triple at `triple` into base+0xC; the two words pass through the frame, the second copy at `slot`.
    const auto convert = [&](u32 base, u64 value, u32 slot) {
        const u32 low = static_cast<u32>(value), high = static_cast<u32>(value >> 32);
        put(rt, frame.at(0x30u), low);
        put(rt, frame.at(0x34u), high);
        put(rt, frame.at(slot), low);
        put(rt, frame.at(slot + 4u), high);
        call(rt, ctx, 0x08BAE2B0u, {base + 0x0Cu, low, high});
    };
    convert(self, call_wide(rt, ctx, 0x08BAE264u, {src + 0xCu, src}), 0x10u);
    const float top = float_at(rt, src + 0x34u);
    put(rt, self + 0x68u, 0u);
    put_float(rt, self + 0x60u, top);
    const float scored = call_float(rt, ctx, 0x08B0603Cu, {self, src, other}, {first, second});
    put_float(rt, self + 0x64u, scored);
    put_packed_word_r177(rt, self, 0xFFFu, word(rt, frame.at(0x48u)));
    call(rt, ctx, 0x08B062BCu, {self, other, word(rt, frame.at(0x44u))});
    const float scale = float_at(rt, src + 0x28u);
    if (scale == 0.0f) {
        give(ctx, 1u);
        return;
    }
    call(rt, ctx, 0x08B0562Cu, {src, frame.at(0x18u), frame.at(0x24u)});
    // One sub-object from the triple in the frame at `triple`, with its top value from src+`top_offset`.
    const auto build_extra = [&](u32 base, u32 triple, u32 top_offset, u32 slot) {
        const u32 point_x = word(rt, frame.at(triple));
        const u32 point_z = word(rt, frame.at(triple + 8u));
        const u32 point_y = word(rt, frame.at(triple + 4u));
        put(rt, base, point_x);
        put(rt, base + 8u, point_z);
        put(rt, base + 4u, point_y);
        if (top_offset == 0x38u) put(rt, frame.at(0x40u), other + 0x38u);
        convert(base, call_wide(rt, ctx, 0x08BAE264u, {src + 0xCu, frame.at(triple)}), slot);
        const float height = float_at(rt, src + top_offset);
        put_float(rt, base + 0x68u, scale);
        put_float(rt, base + 0x60u, height);
        const float one = call_float(rt, ctx, 0x08BBBEC4u, {base, word(rt, frame.at(0x40u))});
        const float two = call_float(rt, ctx, 0x08BBBEC4u, {base + 0x0Cu, other + 0x50u});
        const u32 low = word(rt, frame.at(0x4Cu));
        put_float(rt, base + 0x64u, one + two);
        put_packed_word_r177(rt, base, low, word(rt, frame.at(0x48u)));
        call(rt, ctx, 0x08B062BCu, {base, other, word(rt, frame.at(0x44u))});
    };
    build_extra(self + 0x70u, 0x18u, 0x38u, 0x08u);
    build_extra(self + 0xE0u, 0x24u, 0x3Cu, 0x00u);
    give(ctx, 3u);
}

} // namespace st_08B032A8
} // namespace gt::game

GT_DECOMP(0x08B032A8u, gt::game::st_08B032A8::func_08B032A8, gt::ReturnKind::Word);
GT_DECOMP(0x08B058A0u, gt::game::st_08B032A8::func_08B058A0, gt::ReturnKind::Word);
GT_DECOMP(0x08B060E8u, gt::game::st_08B032A8::func_08B060E8, gt::ReturnKind::Float);
GT_DECOMP(0x08B063FCu, gt::game::st_08B032A8::func_08B063FC, gt::ReturnKind::Word);
GT_DECOMP(0x08B066B8u, gt::game::st_08B032A8::func_08B066B8, gt::ReturnKind::Word);
