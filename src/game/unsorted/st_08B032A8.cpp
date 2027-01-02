// Structured rewrites of functions from 08B032A8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08C4.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/shared.hpp"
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
static void put_packed_word_r177(Game &game, u32 block, u32 low, u32 middle) {
    u32 packed = word(game, block + 0x6Cu);
    packed = with_bit_field(packed, low, 0u, 12u);
    packed = with_bit_field(packed, middle, 12u, 10u);
    packed = with_bit_field(packed, 0x3FFu, 22u, 10u);
    put(game, block + 0x6Cu, packed);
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
GT_FUNCTION(0x08B032A8u, clip_segment_to_planes, Word, (Game &game, Ptr<Object_08B032A8> object, Ptr<Vector4> point, Ptr<Object_08B032A8_2> direction, Ptr<float> entry_out, Ptr<float> exit_out)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08C45D7C, local_0, 0u);
    const u32 begin = object + 0xE0u;
    float entry = 0.0f;
    float exit = 1.0f;
    const u32 end = object + 0xE0u + bit_field(object->f1FC, 12u, 4u) * 16u;
    local_0.f0 = begin;
    if (end != begin) {
        for (;;) {
            const Ptr<Vector4> plane = func_08C45D84(game, pointer_cast<Object_08C45D84>(&local_0));
            const float distance = func_08C46364(game, plane, point);
            const Ptr<Object_08B032A8_normal> normal = func_08C45D7C(game, &local_0);
            const float slope = func_08BBBEC4(game, address_of(normal->normal), address_of(direction->direction));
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
            const u32 next = local_0.f0 + 0x10u;
            local_0.f0 = next;
            if (end == next) break;
        }
    }
    if (entry_out != 0u) *entry_out = entry;
    if (exit_out != 0u) *exit_out = exit;
    return 1u;
}

// Fills `other`'s tables from `self` (f12 = scale): for each halfword index of the list at self+0x24 it calls 0x08AFEC54 on
// other->0 + 240*index with the records of self+0xC (stride 0x18) and marks the record's halfword 0xE4 as -1; then for each
// row at self+0x18 (weight, count) it copies `count` floats from self+0 (stride 0x70) to other->0x60 + 84*weight + 0x34.
// v0 ends as 4*rows without rows, 84*weight of the last row when its count is not positive, else 0.
GT_FUNCTION(0x08B058A0u, apply_impulses_and_store_values, Void, (Game &game, Ptr<Object_089AFA10_2> self, Ptr<Object_08AFD994_1> other, float scale)) {
    GT_FRAME(0x30u);
    Ptr<s16> cursor = word(game, self + 0x24u);
    const Ptr<s16> cursor_end = address_of(cursor[self->item_count]);
    Ptr<Object_08AFEC54_1> record = self->records;
    while (cursor != cursor_end) {
        const u32 index = static_cast<u32>(*cursor);
        const Ptr<Object_08AFD524> base = other->record_array.begin + index * 240u;
        apply_impulse(game, base, record, record + 0xCu, scale);
        ++cursor;
        ++record;
        base->assigned_index = 0xFFFFu;
    }
    Ptr<Object_08B058A0_row> row = self->rows;
    const Ptr<Object_08B058A0_row> rows_end = row + self->row_count * 4u;
    Ptr<Object_08B00E90_base> source = pointer_cast<Object_08B00E90_base>(self->begin);
    while (row != rows_end) {
        const s32 weight = row->weight;
        Ptr<float> out = address_of(other->node_array.begin->records[weight].f34[0u]);
        if (row->f2 > 0) {
            // The count is read again after every store.
            for (s32 k = 0; k < row->f2; ++k) {
                const float value = source->neighbours[0u].f60;
                ++source;
                *out = value;
                ++out;
            }
        }
        ++row;
    }
}

// Builds the three 0x70-byte blocks of the object (a0), one per axis, from the two sources a2 and a3; a1 and t0 go into
// the blocks' packed words and calls, f12 / f13 to 0x08B05F9C. Returns 3.
GT_FUNCTION(0x08B063FCu, build_one_body_axis_constraints, Word,
            (Game &game, Ptr<Object_08B057F0_1> object, Ptr<Object_08AFEC54_1> extra, Ptr<Object_08B014BC_1> source, Ptr<Object_08AFD524> other, u32 middle, float scale, float cap)) {
    GT_FRAME(0x90u);
    GT_LOCAL(u32[4], local_18, 0x18u);

    const u64 difference = func_08BAC270(game, source + 0x18u, other + 0x20u);
    const u32 difference_low = static_cast<u32>(difference);
    const u32 difference_high = static_cast<u32>(difference >> 32);
    local_18[0] = difference_low;
    local_18[1] = difference_high;
    put(game, frame.at(0x40u), difference_low);
    put(game, frame.at(0x44u), difference_high);
    const u64 projected = func_08C4AC98(game, address_of(local_18[0]), source + 0xCu);
    const Ptr<Object_08B063FC_pair> pair = static_cast<u32>(projected);
    const u32 third = static_cast<u32>(projected >> 32);
    local_18[3] = third;
    put(game, frame.at(0x40u), pair);
    put(game, frame.at(0x44u), third);
    local_18[2] = pair;
    subtract_vectors(game, frame.at(0x34u), pair->f0, pair->f4);
    subtract_vectors(game, frame.at(0x28u), frame.at(0x34u), local_18[3]);

    for (u32 axis = 0u; axis < 3u; ++axis) {
        const Ptr<Object_08B057F0_1> block = object + axis * 0x70u;
        for (u32 i = 0u; i < 3u; ++i) put_float(game, block + i * 4u, i == axis ? 1.0f : 0.0f);
        const u64 vector = func_08BAE264(game, source + 0xCu, block);
        const Ptr<Vector3> low = static_cast<u32>(vector);
        const Ptr<Vector3> high = static_cast<u32>(vector >> 32);
        put(game, frame.at(0x40u), low);
        put(game, frame.at(0x44u), high);
        put(game, frame.at(0x10u - axis * 8u), low);
        put(game, frame.at(0x14u - axis * 8u), high);
        compute_cross_product(game, address_of(block->second_vector), low, high);
        const float sample = source->records[0u].f34[axis];
        const float weight = float_at(game, frame.at(0x28u + axis * 4u));
        block->f68 = float_of(0xFF7FFFFFu);
        block->length = sample;
        const float result = compute_dot_sum_minus_clamp(game, block, other, scale, cap, weight);
        block->f64 = result;
        put_packed_word_r177(game, block, 0xFFFu, middle);
        prepare_one_body_constraint(game, block, other, extra);
    }
    return 3u;
}

// Fills `self` from `src`: copies a 12-byte header, converts it with 0x08BAE264/0x08BAE2B0 into self+0xC, runs 0x08B0603C
// (f12, f13) storing its float at self+0x64, packs the bit fields from t0/t1 at self+0x6C and calls 0x08B062BC. If the float
// at src+0x28 is non-zero it also builds two sub-objects at self+0x70 and self+0xE0 from 0x08B0562C's triples, each with
// the copy, two 0x08BBBEC4 heights summed at +0x64 and the packed word from t1/t0. Returns 3 then, else 1.
GT_FUNCTION(0x08B066B8u, build_one_body_constraints, Word,
            (Game &game, Ptr<Object_08B057F0_1> self, Ptr<Object_08AFEC54_1> array, Ptr<Object_08B014BC_1> src, Ptr<Object_08AFD524> other, u32 field0, u32 field1, float first, float second)) {
    GT_FRAME(0x90u);
    const u32 x = word(game, src);
    const u32 y = word(game, src + 4u);
    const u32 z = word(game, src + 8u);
    bits(self->first_vector.x) = x;
    bits(self->first_vector.y) = y;
    put(game, frame.at(0x44u), array);
    bits(self->first_vector.z) = z;
    put(game, frame.at(0x48u), field0);
    put(game, frame.at(0x4Cu), field1);
    // Converts the triple at `triple` into base+0xC; the two words pass through the frame, the second copy at `slot`.
    const auto convert = [&](Ptr<Object_08B057F0_1> base, u64 value, u32 slot) {
        const Ptr<Vector3> low = static_cast<u32>(value);
        const Ptr<Vector3> high = static_cast<u32>(value >> 32);
        put(game, frame.at(0x30u), low);
        put(game, frame.at(0x34u), high);
        put(game, frame.at(slot), low);
        put(game, frame.at(slot + 4u), high);
        compute_cross_product(game, address_of(base->second_vector), low, high);
    };
    convert(self, func_08BAE264(game, src + 0xCu, src), 0x10u);
    const float top = src->records[0u].f34[0u];
    self->f68 = 0.0f;
    self->length = top;
    const float scored = compute_two_product_total(game, self, src, other, first, second);
    self->f64 = scored;
    put_packed_word_r177(game, self, 0xFFFu, word(game, frame.at(0x48u)));
    prepare_one_body_constraint(game, self, other, word(game, frame.at(0x44u)));
    const float scale = src->records[0u].f28;
    if (scale == 0.0f) {
        return 1u;
    }
    build_basis_vector_2(game, pointer_cast<Object_08B0562C>(src), frame.at(0x18u), frame.at(0x24u));
    // One sub-object from the triple in the frame at `triple`, with its top value from src+`top_offset`.
    const auto build_extra = [&](Ptr<Object_08B057F0_1> base, u32 triple, u32 top_offset, u32 slot) {
        const u32 point_x = word(game, frame.at(triple));
        const u32 point_z = word(game, frame.at(triple + 8u));
        const u32 point_y = word(game, frame.at(triple + 4u));
        bits(base->first_vector.x) = point_x;
        bits(base->first_vector.z) = point_z;
        bits(base->first_vector.y) = point_y;
        if (top_offset == 0x38u) put(game, frame.at(0x40u), other + 0x38u);
        convert(base, func_08BAE264(game, src + 0xCu, frame.at(triple)), slot);
        const float height = float_at(game, src + top_offset);
        base->f68 = scale;
        base->length = height;
        const float one = func_08BBBEC4(game, address_of(base->first_vector), word(game, frame.at(0x40u)));
        const float two = func_08BBBEC4(game, address_of(base->second_vector), address_of(other->f50));
        const u32 low = word(game, frame.at(0x4Cu));
        base->f64 = one + two;
        put_packed_word_r177(game, base, low, word(game, frame.at(0x48u)));
        prepare_one_body_constraint(game, base, other, word(game, frame.at(0x44u)));
    };
    build_extra(self + 0x70u, 0x18u, 0x38u, 0x08u);
    build_extra(self + 0xE0u, 0x24u, 0x3Cu, 0x00u);
    return 3u;
}

} // namespace gt::game
