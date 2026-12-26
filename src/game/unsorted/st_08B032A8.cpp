// Structured rewrites of functions from 08B032A8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_08B032A8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B032A8;

// (object, point, direction, entry_out, exit_out): clips the parameter range [0, 1] against the planes of `object` (count in
// bits 12-15 of word(object+0x1FC), 16-byte records from object+0xE0, cursor at frame+0): d = 0x08C46364(0x08C45D84(&cursor),
// point), n = 0x08BBBEC4(0x08C45D7C(&cursor), direction); n == 0 rejects when d >= 0, else t = -d / n raises the entry when
// n < 0 or lowers the exit when n >= 0, and an entry at or above the exit rejects. Stores entry/exit when non-null; returns
// 1 when accepted, 0 when rejected.
GT_FUNCTION(0x08B032A8u, func_08B032A8, Word, (Game &game, u32 object, u32 point, u32 direction, u32 entry_out, u32 exit_out)) {
    Frame frame(game, 0x40u);
    const u32 begin = object + 0xE0u;
    float entry = 0.0f;
    float exit = 1.0f;
    const u32 end = object + 0xE0u + bit_field(word(game, object + 0x1FCu), 12u, 4u) * 16u;
    put(game, frame.at(0u), begin);
    if (end != begin) {
        for (;;) {
            const u32 plane = func_08C45D84(game, frame.at(0u));
            const float distance = func_08C46364(game, plane, point);
            const u32 normal = func_08C45D7C(game, frame.at(0u));
            const float slope = func_08BBBEC4(game, normal, direction);
            if (slope == 0.0f) {
                if (0.0f <= distance) {
                    return 0u;
                }
            } else {
                const float t = -distance / slope;
                if (slope < 0.0f) {
                    if (entry < t) entry = t;
                } else if (t < exit) {
                    exit = t;
                }
                if (!(exit > entry)) {
                    return 0u;
                }
            }
            const u32 next = word(game, frame.at(0u)) + 0x10u;
            put(game, frame.at(0u), next);
            if (end == next) break;
        }
    }
    if (entry_out != 0u) put_float(game, entry_out, entry);
    if (exit_out != 0u) put_float(game, exit_out, exit);
    return 1u;
}

// Fills `other`'s tables from `self` (f12 = scale): for each halfword index of the list at self+0x24 it calls 0x08AFEC54 on
// other->0 + 240*index with the records of self+0xC (stride 0x18) and marks the record's halfword 0xE4 as -1; then for each
// row at self+0x18 (weight, count) it copies `count` floats from self+0 (stride 0x70) to other->0x60 + 84*weight + 0x34.
// v0 ends as 4*rows without rows, 84*weight of the last row when its count is not positive, else 0.
GT_FUNCTION(0x08B058A0u, func_08B058A0, Void, (Game &game, u32 self, u32 other, float scale)) {
    Frame frame(game, 0x30u);
    u32 cursor = word(game, self + 0x24u);
    const u32 cursor_end = cursor + 2u * word(game, self + 0x34u);
    u32 record = word(game, self + 0xCu);
    while (cursor != cursor_end) {
        const u32 index = static_cast<u32>(s16_at(game, cursor));
        const u32 base = word(game, other) + index * 240u;
        func_08AFEC54(game, base, record, record + 0xCu, scale);
        cursor += 2u;
        record += 0x18u;
        put16(game, base + 0xE4u, 0xFFFFu);
    }
    u32 row = word(game, self + 0x18u);
    const u32 rows_end = row + word(game, self + 0x38u) * 4u;
    u32 source = word(game, self);
    while (row != rows_end) {
        const s32 weight = s16_at(game, row);
        u32 out = word(game, other + 0x60u) + static_cast<u32>(weight) * 84u + 0x34u;
        if (s16_at(game, row + 2u) > 0) {
            // The count is read again after every store.
            for (s32 k = 0; k < s16_at(game, row + 2u); ++k) {
                const float value = float_at(game, source + 0x60u);
                source += 0x70u;
                put_float(game, out, value);
                out += 4u;
            }
        }
        row += 4u;
    }
}

// Builds the three 0x70-byte blocks of the object (a0), one per axis, from the two sources a2 and a3; a1 and t0 go into
// the blocks' packed words and calls, f12 / f13 to 0x08B05F9C. Returns 3.
GT_FUNCTION(0x08B063FCu, func_08B063FC, Word,
            (Game &game, u32 object, u32 extra, u32 source, u32 other, u32 middle, float scale, float cap)) {
    Frame frame(game, 0x90u);

    const u64 difference = func_08BAC270(game, source + 0x18u, other + 0x20u);
    const u32 difference_low = static_cast<u32>(difference), difference_high = static_cast<u32>(difference >> 32);
    put(game, frame.at(0x18u), difference_low);
    put(game, frame.at(0x1Cu), difference_high);
    put(game, frame.at(0x40u), difference_low);
    put(game, frame.at(0x44u), difference_high);
    const u64 projected = func_08C4AC98(game, frame.at(0x18u), source + 0xCu);
    const u32 pair = static_cast<u32>(projected);
    const u32 third = static_cast<u32>(projected >> 32);
    put(game, frame.at(0x24u), third);
    put(game, frame.at(0x40u), pair);
    put(game, frame.at(0x44u), third);
    put(game, frame.at(0x20u), pair);
    func_08BAC428(game, frame.at(0x34u), word(game, pair), word(game, pair + 4u));
    func_08BAC428(game, frame.at(0x28u), frame.at(0x34u), word(game, frame.at(0x24u)));

    for (u32 axis = 0u; axis < 3u; ++axis) {
        const u32 block = object + axis * 0x70u;
        for (u32 i = 0u; i < 3u; ++i) put_float(game, block + i * 4u, i == axis ? 1.0f : 0.0f);
        const u64 vector = func_08BAE264(game, source + 0xCu, block);
        const u32 low = static_cast<u32>(vector), high = static_cast<u32>(vector >> 32);
        put(game, frame.at(0x40u), low);
        put(game, frame.at(0x44u), high);
        put(game, frame.at(0x10u - axis * 8u), low);
        put(game, frame.at(0x14u - axis * 8u), high);
        func_08BAE2B0(game, block + 0xCu, low, high);
        const float sample = float_at(game, source + 0x34u + axis * 4u);
        const float weight = float_at(game, frame.at(0x28u + axis * 4u));
        put_float(game, block + 0x68u, float_of(0xFF7FFFFFu));
        put_float(game, block + 0x60u, sample);
        const float result = func_08B05F9C(game, block, other, scale, cap, weight);
        put_float(game, block + 0x64u, result);
        put_packed_word_r177(game, block, 0xFFFu, middle);
        func_08B062BC(game, block, other, extra);
    }
    return 3u;
}

// Fills `self` from `src`: copies a 12-byte header, converts it with 0x08BAE264/0x08BAE2B0 into self+0xC, runs 0x08B0603C
// (f12, f13) storing its float at self+0x64, packs the bit fields from t0/t1 at self+0x6C and calls 0x08B062BC. If the float
// at src+0x28 is non-zero it also builds two sub-objects at self+0x70 and self+0xE0 from 0x08B0562C's triples, each with
// the copy, two 0x08BBBEC4 heights summed at +0x64 and the packed word from t1/t0. Returns 3 then, else 1.
GT_FUNCTION(0x08B066B8u, func_08B066B8, Word,
            (Game &game, u32 self, u32 array, u32 src, u32 other, u32 field0, u32 field1, float first, float second)) {
    Frame frame(game, 0x90u);
    const u32 x = word(game, src), y = word(game, src + 4u), z = word(game, src + 8u);
    put(game, self, x);
    put(game, self + 4u, y);
    put(game, frame.at(0x44u), array);
    put(game, self + 8u, z);
    put(game, frame.at(0x48u), field0);
    put(game, frame.at(0x4Cu), field1);
    // Converts the triple at `triple` into base+0xC; the two words pass through the frame, the second copy at `slot`.
    const auto convert = [&](u32 base, u64 value, u32 slot) {
        const u32 low = static_cast<u32>(value), high = static_cast<u32>(value >> 32);
        put(game, frame.at(0x30u), low);
        put(game, frame.at(0x34u), high);
        put(game, frame.at(slot), low);
        put(game, frame.at(slot + 4u), high);
        func_08BAE2B0(game, base + 0x0Cu, low, high);
    };
    convert(self, func_08BAE264(game, src + 0xCu, src), 0x10u);
    const float top = float_at(game, src + 0x34u);
    put(game, self + 0x68u, 0u);
    put_float(game, self + 0x60u, top);
    const float scored = func_08B0603C(game, self, src, other, first, second);
    put_float(game, self + 0x64u, scored);
    put_packed_word_r177(game, self, 0xFFFu, word(game, frame.at(0x48u)));
    func_08B062BC(game, self, other, word(game, frame.at(0x44u)));
    const float scale = float_at(game, src + 0x28u);
    if (scale == 0.0f) {
        return 1u;
    }
    func_08B0562C(game, src, frame.at(0x18u), frame.at(0x24u));
    // One sub-object from the triple in the frame at `triple`, with its top value from src+`top_offset`.
    const auto build_extra = [&](u32 base, u32 triple, u32 top_offset, u32 slot) {
        const u32 point_x = word(game, frame.at(triple));
        const u32 point_z = word(game, frame.at(triple + 8u));
        const u32 point_y = word(game, frame.at(triple + 4u));
        put(game, base, point_x);
        put(game, base + 8u, point_z);
        put(game, base + 4u, point_y);
        if (top_offset == 0x38u) put(game, frame.at(0x40u), other + 0x38u);
        convert(base, func_08BAE264(game, src + 0xCu, frame.at(triple)), slot);
        const float height = float_at(game, src + top_offset);
        put_float(game, base + 0x68u, scale);
        put_float(game, base + 0x60u, height);
        const float one = func_08BBBEC4(game, base, word(game, frame.at(0x40u)));
        const float two = func_08BBBEC4(game, base + 0x0Cu, other + 0x50u);
        const u32 low = word(game, frame.at(0x4Cu));
        put_float(game, base + 0x64u, one + two);
        put_packed_word_r177(game, base, low, word(game, frame.at(0x48u)));
        func_08B062BC(game, base, other, word(game, frame.at(0x44u)));
    };
    build_extra(self + 0x70u, 0x18u, 0x38u, 0x08u);
    build_extra(self + 0xE0u, 0x24u, 0x3Cu, 0x00u);
    return 3u;
}

} // namespace gt::game
