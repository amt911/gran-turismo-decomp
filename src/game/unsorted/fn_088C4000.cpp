// Functions from 088C4000 on, in address order.
#include "gt/globals/08C89.hpp"
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08CE3.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088B.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// update_car_pair_proximity(this, other): pairs two cars' states (+0x2C) — flag_nearby_car_sectors, update_proximity_to_car and, when only
// this one qualifies (func_088BBB98), predict_box_collision_urgency — then by their counts (find_position_of_id of +0xC/+0x10)
// keep_nearest_along_direction and, one apart, the other's +0x10 byte and get_distance_along_direction's value into this's +0x24 record.
GT_FUNCTION(0x088C4754u, update_car_pair_proximity, Void, (Game &game, Ptr<Object_088BBB98> self, Ptr<Object_088BBB98> other)) {
    GT_FRAME(0x20u);
    (void)flag_nearby_car_sectors(game, self->f2C, other->f2C, self->car);
    const u32 qualifies = func_088BBB98(game, self);
    (void)update_proximity_to_car(game, self->f2C, other->f2C, other->car_id, qualifies, self->car);
    if (qualifies != 0u && func_088BBB98(game, other) == 0u)
        (void)predict_box_collision_urgency(game, self->f2C, other->f2C, other->car_id, qualifies, self->car);
    const u32 mine = find_position_of_id(game, self->fC, self->car_id);
    const u32 theirs = find_position_of_id(game, other->fC, other->car_id);
    if (static_cast<s32>(theirs + 1u) < static_cast<s32>(mine + 1u))
        (void)keep_nearest_along_direction(game, self, other);
    if (find_position_of_id(game, other->fC, other->car_id) + 1u == mine + 2u) {
        const Ptr<Object_088C38AC_2> record = self->car;
        record->other_car_id = static_cast<u8>(static_cast<u8>(other->car_id));
        record->distance_along_direction = get_distance_along_direction(game, self, other);
    }
}

GT_FUNCTION(0x088C49F0u, func_088C49F0, Word, (Game &)) {
    return data_08C89E64;
}

GT_FUNCTION(0x088C49FCu, func_088C49FC, Word, (Game &game, Ptr<Object_088BBA00_1> self)) {
    const Ptr<Object_088BB57C> inner = self->state;
    return u8_at(game, inner + 164u);
}

// get_value_capped_at_100() -> func_088C49FC(), at most 100 (unsigned).
GT_FUNCTION(0x088C4A08u, get_value_capped_at_100, Word, (Game &game, Ptr<Object_088BBA00_1> self)) {
    GT_FRAME(0x10u);
    const u32 value = func_088C49FC(game, self);
    return value < 101u ? value : 100u;
}

// Constants and small readers: func_088C4A30 (2.0), func_08A72780(stack, i) (&items[i]),
// func_089A8E94 (the float at +0x110 times 60).
GT_FUNCTION(0x088C4A30u, func_088C4A30, Float, (Game &)) {
    return 2.0f;
}

// 0x088C4B30 (a1 = value read as unsigned): 0x088C4AE0(...) gives a fraction that is subtracted from 1, and the product of
// that, the value converted to float (the original's fold-and-double sequence for a negative word) and -0.01 is returned
// plus 1.
GT_FUNCTION(0x088C4B30u, compute_percent_reduction_factor, Float, (Game &game, Ptr<Object_088BBA00_1> self, u32 value)) {
    GT_FRAME(0x10u);
    const float answer = get_third_table_fraction(game, self);
    const float scale = 1.0f - answer;
    float converted = static_cast<float>(static_cast<s32>(value));
    if (static_cast<s32>(value) < 0) {
        const u32 folded = (value >> 1) | (value & 1u);
        converted = 2.0f * static_cast<float>(static_cast<s32>(folded));
    }
    return (scale * converted) * -0.01f + 1.0f;
}

GT_FUNCTION(0x088C4BA4u, func_088C4BA4, Void, (Game &game, Ptr<Object_088BBA00_1> self, u32 value)) {
    const Ptr<Object_088BB57C> answer = self->state;
    answer->fA4 = static_cast<u8>(value);
}

// step_level_by_chance(self): level = func_088C49FC(self) (an unsigned count, 0..100); p = self[0x24]; x = |self[8][0x10] + self[8][0x14]| (the sum of two floats, negated when below 0), frac = x - (float)trunc(x). When the halfword p[0x48] & 0x19F is set: a = get_first_table_fraction(self) and the level steps up (by one while below 100) when
// frac < a * ((float)(100 - level) * 0.01f); else a = get_second_table_fraction(self) and the level steps down (by one while above 0) when frac < a * ((float)level * 0.01f). A set byte p[0xF] or p[0x6D] then clears the level; the tail call func_088C4BA4(self, level) ends it.
// Branches the compared cases do not take (checked against the asm by hand, branch targets and delay slots included): see the PR.
GT_FUNCTION(0x088C4BB0u, step_level_by_chance, Void, (Game &game, Ptr<Object_088BBA00_1> self)) {
    GT_FRAME(0x20u);
    u32 level = func_088C49FC(game, self);
    const Ptr<Object_088BC000_result> track = pointer_cast<Object_088BC000_result>(self->f4.scale_object);
    float x = track->x + track->y;
    const Ptr<Object_088BB57C> p = self->state;
    if (x < 0.0f) x = -x;
    const float whole = static_cast<float>(signed_of(truncated_word(x)));
    const float frac = x - whole;
    const u32 flags = p->behavior_flags & 0x19Fu;
    if (flags != 0u) {
        const float a = get_first_table_fraction(game, self);
        const float rest = static_cast<float>(0x64u - level);
        const float limit = hot::psp_mul(a, hot::psp_mul(rest, std::bit_cast<float>(0x3C23D70Au)));
        if (frac < limit) {
            if (level < 0x64u) ++level;
        }
    } else {
        const float a = get_second_table_fraction(game, self);
        const float have = static_cast<float>(level);
        const float limit = hot::psp_mul(a, hot::psp_mul(have, std::bit_cast<float>(0x3C23D70Au)));
        if (frac < limit) level -= (level != 0u) ? 1u : 0u;
    }
    if (p->mode != 0u || p->f6D != 0u) level = 0u;
    func_088C4BA4(game, self, level);
}

GT_FUNCTION(0x088C4D20u, func_088C4D20, Void, (Game &game, Ptr<Object_088BBA00_1> self)) {
    func_088C4BA4(game, self, 0u);
}

// fill_member_reference_record(this, x): with x: get_first_header_float(the member +0x10) when set, then x's +0x10 = this + 4, +0x0 = the float the call left (0.0 without it), +0xC =
// this + 8, +0x8 = this.
GT_FUNCTION(0x088C4D5Cu, fill_member_reference_record, Void, (Game &game, Ptr<Object_088C4D5C> self, Ptr<Object_088C4D5C_1> x)) {
    if (x == 0u) return;
    const Ptr<Object_08898918_1> member = self->track;
    float member_result = 0.0f;
    if (member != 0u) {
        GT_FRAME(0x10u);
        member_result = get_first_header_float(game, pointer_cast<Object_088FB028>(member));
    }
    x->f10 = self + 4u;
    x->member_result = std::bit_cast<u32>(member_result);
    x->fC = self + 8u;
    x->self = self;
}

// Class_08CC32D0_get_query_track_distance(this, query) -> get_distance_along_track_3(+0x10, query + 8, location) for the query's location; an
// unset one (+0x4 not positive) is looked up first by cast_down_to_floor at the point raised by 1000 (0 when
// that fails).
GT_FUNCTION(0x088C4DBCu, Class_08CC32D0_get_query_track_distance, Float, (Game &game, Ptr<Object_088C4D5C> self, Ptr<Object_088C4DBC_1> query)) {
    GT_FRAME(0x60u);
    GT_LOCAL(Object_088FBA1C_2, local_0, 0u);
    GT_LOCAL(Vector3, local_8, 8u);
    GT_LOCAL(Object_088D2D10_1, local_14, 0x14u);
    u32 low = query->low;
    u32 high = query->high;
    if (static_cast<s32>(high) <= 0) {
        local_14.f34 = 0xFFFFFFFFu;
        local_14.f30 = 0u;
        bits(local_8.x) = bits(query->f8.x);
        bits(local_8.y) = std::bit_cast<u32>(query->f8.y + 1000.0f);
        bits(local_8.z) = bits(query->f8.z);
        if (cast_down_to_floor(game, self->track, &local_14, &local_8) == 0u) {
            return 0.0f;
        }
        high = local_14.f34;
        low = local_14.f30;
    }
    local_0.low = low;
    local_0.high = high;
    return get_distance_along_track_3(game, self->track, address_of(query->f8), &local_0);
}

// Class_08CC32D0_locate_point_on_track(self, argument, float *out) -> y of locate_point_on_track_pair(&pair, the object at +0x10, argument); x into *out.
GT_FUNCTION(0x088C4E68u, Class_08CC32D0_locate_point_on_track, Float, (Game &game, Ptr<Object_088C4D5C> self, u32 argument, Ptr<u32> out, float scalar)) {
    const Ptr<Object_08898918_1> object = self->track;
    GT_FRAME(0x20u);
    GT_LOCAL(Object_088FAC80, local_0, 0u);
    (void)locate_point_on_track_pair(game, &local_0, object, argument, scalar);
    if (out != 0u) *out = bits(local_0.f0);
    return local_0.track_position;
}

GT_FUNCTION(0x088C4EB0u, func_088C4EB0, Word, (Game &game, Ptr<Object_088C4D5C> self)) {
    return get_second_table_count(game, self->track);
}

GT_FUNCTION(0x088C4EB8u, Class_08CC32D0_copy_second_table_entry, Word, (Game &game, Ptr<Object_088C4D5C> self, u32 index, Ptr<Object_088C4EB8_2> output)) {
    // Copies the indexed 4-float entry out; returns whether the index was valid.
    GT_FRAME(0x10);
    const s32 count = static_cast<s32>(get_second_table_count(game, self->track));
    u32 found = 0;
    if (static_cast<s32>(index) >= 0 && static_cast<s32>(index) < count) {
        const Ptr<Object_088C4EB8_entry> entry = get_second_table_entry(game, self->track, index);
        found = 1;
        output->f0 = entry->f0;
        output->f4 = entry->f4;
        output->f8 = entry->f8;
        output->fC = entry->fC;
    }
    return found;
}

// Class_08CC32D0_probe_ground_at_contact(this, x) -> Class_08CC2EE8_probe_ground_under_contact(&local, x) on a local (func_088AFAF0 / func_088AFB14) holding
// the object at +0x10.
GT_FUNCTION(0x088C4F3Cu, Class_08CC32D0_probe_ground_at_contact, Word, (Game &game, Ptr<Object_088C4D5C> self, Ptr<Object_088AEFD4_1> x)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_088AF0B0, local_0, 0u);
    (void)func_088AFAF0(game, &local_0);
    local_0.f4 = self->track;
    const u32 result = Class_08CC2EE8_probe_ground_under_contact(game, pointer_cast<Object_088AEFD4>(&local_0), x);
    (void)func_088AFB14(game, pointer_cast<Object_088AEFD4>(&local_0));
    return result;
}

GT_FUNCTION(0x088C4F94u, func_088C4F94, Word, (Game &game, Ptr<Object_088C4D5C> self)) {
    return get_point_count(game, self->track);
}

// The float of element a1 of the list at +0x10, or 0 when the index is out of range.
GT_FUNCTION(0x088C4F9Cu, Class_08CC32D0_get_point_value_or_zero, Float, (Game &game, Ptr<Object_088C4D5C> self, s32 index)) {
    bool inside = false;
    {
        GT_FRAME(0x10u);
        const s32 count = static_cast<s32>(get_point_count(game, self->track));
        inside = index >= 0 && index < count;
    }
    if (!inside) {
        return 0.0f;
    }
    return get_point_fourth_float(game, self->track, static_cast<u32>(index));
}

// Class_08CC32D0_copy_point_position(this, i, out) -> 1 and the 3 floats of record i of the list get_point_address(the member +0x10, i) copied to out when
// 0 <= i < get_point_count(member) and out is set; else 0.
GT_FUNCTION(0x088C4FFCu, Class_08CC32D0_copy_point_position, Word, (Game &game, Ptr<Object_088C4D5C> self, u32 index, Ptr<Object_088C4FFC_2> out)) {
    GT_FRAME(0x10u);
    const u32 count = get_point_count(game, self->track);
    if (static_cast<s32>(index) < 0 || !(static_cast<s32>(index) < static_cast<s32>(count))) return 0u;
    const Ptr<Object_088C4FFC_record> record = get_point_address(game, self->track, index);
    if (record == 0u || out == 0u) return 0u;
    out->f0 = record->f0;
    out->f4 = record->f4;
    out->f8 = record->f8;
    return 1u;
}

// func_088C50B8 with other constants:
GT_FUNCTION(0x088C50ACu, func_088C50AC, Word, (Game &game, Ptr<Object_088C50AC> self, u32 object, u32 mode)) {
    self->f4 = 0u;
    self->f0 = 0u;
    return call_virtual_with_eight(game, self, object, mode);
}

// func_088C50B8(this): clears the words at +0x4 and +0x0, then call_virtual_with_eight(this).
GT_FUNCTION(0x088C50B8u, func_088C50B8, Void, (Game &game, Ptr<Object_088C50B8> self, u32 object, u32 mode)) {
    self->f4 = 0u;
    self->count = 0u;
    call_virtual_with_eight(game, self, object, mode);
}

GT_FUNCTION(0x088C50C4u, func_088C50C4, Word, (Game &game, Ptr<Object_088C50C4> self, u32 index)) {
    return self->base_offset + (index << 6);
}

// find_key_index_near(table, start = a1; f12 = x, f13 = w): a search in the table whose count is table[0] and whose rows (64 bytes each, base
// table[4], read by the leaf func_088C50C4(table, i) = base + 64 i) hold a float at +0x14; half = w * 0.5f. The answer is an index (the leaf's
// calls change no memory).
// start > 0 and start < count - 1: x >= row(start) gives start + 1; x < row(start - 1) gives start - 1; else start. start >= count - 1: x >=
// row(count - 1) or x < half gives 0; x < row(count - 2) gives start - 1; else start.
// start < 0: the first row i (from 0, up to the count) with x < row(i), else 0 (0 for an empty table). start == 0: half <= x: x <= half gives
// 0, else row(count - 1) <= x gives 0 and otherwise count - 1; half > x: x < row(0) gives 0 else 1.
// Branches the compared cases do not take (checked against the asm by hand, branch targets and delay slots included): see the PR.
GT_FUNCTION(0x088C50D4u, find_key_index_near, Word, (Game &game, Ptr<Object_088C50B8> table, u32 start, float x, float period)) {
    GT_FRAME(0x20u);
    const float half = hot::psp_mul(period, std::bit_cast<float>(0x3F000000u));
    const u32 count = table->count;
    const auto row = [&](u32 index) { return float(Ptr<Object_088C50D4_given>(func_088C50C4(game, pointer_cast<Object_088C50C4>(table), index))->f14); };
    u32 result;
    if (signed_of(start) > 0) {
        const u32 last = count - 1u;
        if (signed_of(start) < signed_of(last)) {
            if (row(start) <= x) {
                result = start + 1u;
            } else if (x < row(start - 1u)) {
                result = start - 1u;
            } else {
                result = start;
            }
        } else if (row(last) <= x) {
            result = 0u;
        } else if (x < half) {
            result = 0u;
        } else if (x < row(count - 2u)) {
            result = start - 1u;
        } else {
            result = start;
        }
    } else if (start != 0u) {
        result = 0u;
        if (signed_of(count) > 0) {
            for (u32 i = 0u;;) {
                if (x < row(i)) {
                    result = i;
                    break;
                }
                ++i;
                if (i == count) break;
            }
        }
    } else if (half <= x) {
        if (x <= half) {
            result = 0u;
        } else {
            result = row(count - 1u) <= x ? 0u : count - 1u;
        }
    } else {
        result = x < row(0u) ? 0u : 1u;
    }
    return result;
}

// skip_marked_records_forward(this, i) -> the index after i (wrapping at the count +0x0), skipping one more when the
// entry after a -127 marker (func_088C50C4's byte +0x2) is itself a marker; i itself unless it is one.
GT_FUNCTION(0x088C5324u, skip_marked_records_forward, Word, (Game &game, Ptr<u32> self, u32 value)) {
    auto i = static_cast<s32>(value);
    GT_FRAME(0x10u);
    auto marker = [&](s32 index) {
        const Ptr<Object_088C5324_entry> entry = func_088C50C4(game, pointer_cast<Object_088C50C4>(self), static_cast<u32>(index));
        return s32(entry->skip_count);
    };
    auto wrap = [](s32 index, s32 count) { return index < count ? index : index - count; };
    const s32 first = marker(i);
    if (first < -126) {
        const auto count = static_cast<s32>(*self);
        i = wrap(i + 1, count);
        if (first == -127 && marker(i) < -126) i = wrap(i + 1, count);
    }
    return static_cast<u32>(i);
}

GT_FUNCTION(0x088C53C8u, create_object, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0889867C_1> object = static_cast<u32>(operator_new(game, 8u));
    (void)construct_object_with_child_block(game, object);
    return object;
}

GT_FUNCTION(0x088C53FCu, call_object_handler, Void, (Game &game, u32, Ptr<Object_088C53FC_1> object)) {
    if (object == 0u) return;
    const u32 handler = object->f0->f4;
    call_address(game, handler, {object});
}

// 0x088C541C: element `a1` of the array at a0 + 0x10 (count at a0 + 0xC); 0 when the array is missing, a1 is
// negative or past the count.
GT_FUNCTION(0x088C541Cu, get_array_element, Word, (Game &game, Ptr<Object_088C541C> self, s32 index)) {
    const Ptr<u32> array = self->array;
    u32 value = 0u;
    if (array != 0u && index >= 0 && index < static_cast<s32>(self->count)) {
        value = array[index];
    }
    return value;
}

// 0x088C544C: element `a1` of the array at a0 + 0x10 (count at a0 + 0xC); 0 when the array is missing, a1 is
// negative or past the count.
GT_FUNCTION(0x088C544Cu, get_array_entry, Word, (Game &game, Ptr<Object_088C544C> self, s32 index)) {
    const Ptr<u32> array = self->array;
    Ptr<Object_088C544C_result> value = 0u;
    if (array != 0u && index >= 0 && index < static_cast<s32>(self->count)) {
        value = array[index];
    }
    return value;
}

GT_FUNCTION(0x088C557Cu, get_row_value_offset_one, Word, (Game &game, Ptr<Object_088C541C> self, Ptr<float> out, u32 index)) {
    GT_FRAME(0x10u);
    return get_row_value_by_key(game, self, index + 1u, out);
}

GT_FUNCTION(0x088C55A0u, get_row_value_offset_four, Word, (Game &game, Ptr<Object_088C541C> self, Ptr<float> out, u32 index)) {
    GT_FRAME(0x10u);
    return get_row_value_by_key(game, self, index + 4u, out);
}

GT_FUNCTION(0x088C5658u, get_element_pair, Word, (Game &game, Ptr<Object_088C541C> self, u32 index, Ptr<Object_088C5658_2> destination)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    destination->first_element = func_088C547C(game, self, index);
    destination->second_element = (result = func_088C5494(game, self, index));
    return result;
}

GT_FUNCTION(0x088C56A8u, Class_08CC3348_destroy_and_free, Void, (Game &game, Ptr<Object_0889867C_1> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = pointer_cast<Object_0889867C_1_0>(methods_08CC3348);
        const Ptr<Object_088C541C> member = self->array;
        if (member != 0u) {
            member->method_table = methods_08CC33A8;
            operator_delete(game, member);
        }
        self->method_table = pointer_cast<Object_0889867C_1_0>(methods_08CC33C0);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x088C5700u, func_088C5700, Word, (Game &game, Ptr<Object_0889867C_1> self)) {
    const Ptr<Object_088C541C> inner = self->array;
    return inner->f14;
}

GT_FUNCTION(0x088C570Cu, func_088C570C, Float, (Game &game, Ptr<Object_0889867C_1> self)) {
    return self->array->f8;
}

// Class_08CC3348_has_array_element(this) -> whether get_array_element(this->ptr4) is non-zero.
GT_FUNCTION(0x088C5718u, Class_08CC3348_has_array_element, Word, (Game &game, Ptr<Object_0889867C_1> self, u32 index)) {
    GT_FRAME(0x10u);
    return get_array_element(game, self->array, index) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x088C5738u, func_088C5738, Word, (Game &game, Ptr<Object_0889867C_1> self)) {
    return self->array;
}

// Field 0x4u of the object at +0x4.
GT_FUNCTION(0x088C5740u, func_088C5740, Word, (Game &game, Ptr<Object_0889867C_1> self)) {
    const Ptr<Object_088C541C> object = self->array;
    return object->f4;
}

GT_FUNCTION(0x088C574Cu, func_088C574C, Word, (Game &game, Ptr<Object_088C574C> self, u32 index)) {
    return func_088C547C(game, self->f4, index);
}

GT_FUNCTION(0x088C5754u, func_088C5754, Word, (Game &game, Ptr<Object_088C5754> self, u32 index)) {
    return func_088C5494(game, self->f4, index);
}

// Class_08CC3348_get_previous_row_value_offset_four with other constants:
GT_FUNCTION(0x088C575Cu, Class_08CC3348_get_previous_row_value_offset_one, Word, (Game &game, Ptr<Object_0889867C_1> self, Ptr<float> out)) {
    const Ptr<Object_088C541C> object = self->array;
    GT_FRAME(0x10u);
    return get_row_value_offset_one(game, object, out, 0xFFFFFFFFu);
}

GT_FUNCTION(0x088C577Cu, Class_08CC3348_get_current_row_value_offset_one, Word, (Game &game, Ptr<Object_0889867C_1> self, Ptr<float> out)) {
    const Ptr<Object_088C541C> object = self->array;
    GT_FRAME(0x10u);
    return get_row_value_offset_one(game, object, out, 0u);
}

GT_FUNCTION(0x088C579Cu, Class_08CC3348_get_next_row_value_offset_one, Word, (Game &game, Ptr<Object_0889867C_1> self, Ptr<float> out)) {
    GT_FRAME(0x10u);
    return get_row_value_offset_one(game, self->array, out, 1u);
}

GT_FUNCTION(0x088C57BCu, Class_08CC3348_get_previous_row_value_offset_four, Word, (Game &game, Ptr<Object_0889867C_1> self, Ptr<float> out)) {
    const Ptr<Object_088C541C> object = self->array;
    GT_FRAME(0x10u);
    return get_row_value_offset_four(game, object, out, 0xFFFFFFFFu);
}

GT_FUNCTION(0x088C57DCu, Class_08CC3348_get_current_row_value_offset_four, Word, (Game &game, Ptr<Object_0889867C_1> self, Ptr<float> out)) {
    const Ptr<Object_088C541C> object = self->array;
    GT_FRAME(0x10u);
    return get_row_value_offset_four(game, object, out, 0u);
}

GT_FUNCTION(0x088C57FCu, Class_08CC3348_get_next_row_value_offset_four, Word, (Game &game, Ptr<Object_0889867C_1> self, Ptr<float> out)) {
    GT_FRAME(0x10u);
    return get_row_value_offset_four(game, self->array, out, 1u);
}

GT_FUNCTION(0x088C581Cu, func_088C581C, Word, (Game &game, Ptr<Object_0889867C_1> self)) {
    return get_extra_row_count(game, self->array);
}

GT_FUNCTION(0x088C5824u, func_088C5824, Float, (Game &game, Ptr<Object_0889867C_1> self, u32 index)) {
    return get_extra_row_value(game, self->array, index);
}

GT_FUNCTION(0x088C582Cu, func_088C582C, Word, (Game &game, Ptr<Object_0889867C_1> self, u32 index, Ptr<Object_088C5658_2> destination)) {
    return get_element_pair(game, self->array, index, destination);
}

GT_FUNCTION(0x088C6304u, initialize_track_line, Word, (Game &game, Ptr<Object_088C544C> self, Ptr<Object_088C6304_1> source)) {
    GT_FRAME(0x10u);
    self->lane_object = source->lane_object;
    const float kept_f0 = source->f0;
    self->frame_time = kept_f0;
    const u32 result = prepare_track_line_tables(game, self, source->f4, source->fC, source->f10);
    self->f14 = result;
    return result;
}

GT_FUNCTION(0x088C634Cu, func_088C634C, Word, (Game &game, Ptr<Object_0889867C_1> self, Ptr<Object_088C6304_1> source)) {
    return initialize_track_line(game, pointer_cast<Object_088C544C>(self->array), source);
}

// destroy_object_and_child with other constants:
GT_FUNCTION(0x088C6354u, Class_08CC3348_destroy, Word, (Game &game, Ptr<Object_0889867C_1> self)) {
    GT_FRAME(0x10u);
    self->method_table = pointer_cast<Object_0889867C_1_0>(methods_08CC3348);
    const Ptr<Object_088C541C> child = self->array;
    if (child != 0u) {
        child->method_table = methods_08CC33A8;
        operator_delete(game, child);
    }
    self->method_table = pointer_cast<Object_0889867C_1_0>(methods_08CC33C0);
    return methods_08CC33C0;
}

// Stores the vtable 0x08CC3348 at *this, then (if +4 is set) the child gets vtable 0x08CC33A8 and operator_delete on it;
// finally *this gets the vtable 0x08CC33C0, which is the result.
GT_FUNCTION(0x088C63A8u, destroy_object_and_child, Word, (Game &game, Ptr<Object_088C63A8> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CC3348;
    const Ptr<Object_088C541C> child = self->child;
    if (child != 0u) {
        child->method_table = methods_08CC33A8;
        operator_delete(game, child);
    }
    self->method_table = methods_08CC33C0;
    return methods_08CC33C0;
}

GT_FUNCTION(0x088C63FCu, construct_object_with_child_block, Void, (Game &game, Ptr<Object_0889867C_1> self)) {
    GT_FRAME(0x10u);
    self->method_table = pointer_cast<Object_0889867C_1_0>(methods_08CC3348);
    const Ptr<Object_088C541C> block = static_cast<u32>(operator_new(game, 0x18u));
    block->method_table = methods_08CC3420;
    for (const u32 offset : {4u, 8u, 0xCu, 0x10u}) put(game, block + offset, 0u);
    block->f14 = 0u;
    self->array = block;
}

// 0x088C64AC (a0 = path, a1 = target, a2 = out point (2 floats + 1), a3 = out angle, f12 = t): interpolates along a straight segment
// (byte at +0 clear) or an arc (the else branch: radius +0x18, angle +0x24) towards the target; writes the point to a2 and the heading to a3.
GT_FUNCTION(0x088C64ACu, interpolate_path_segment, Void, (Game &game, Ptr<Object_088C64AC> path, Ptr<Object_088C64AC> target, Ptr<Vector3> out_point, Ptr<float> out_angle, float t)) {
    GT_FRAME(0x60u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    float x0 = path->x;
    float y0 = path->y;
    float x1 = target->x;
    float y1 = target->y;
    const u32 answer = path->f0;
    if (answer == 0u) {
        if (out_point != 0u) {
            const float dx = x1 - x0;
            const float dy = y1 - y0;
            out_point->x = x0 + hot::psp_mul(t, dx);
            out_point->y = y0 + hot::psp_mul(t, dy);
        }
        if (out_angle != 0u) {
            const float r = compute_arctangent2(game, -(x1 - x0), y1 - y0);
            *out_angle = r;
        }
    } else {
        const float start_angle = path->heading; // f28
        compute_sine_cosine(game, address_of(local_0), &local_4, start_angle);
        const float sine = local_0;
        const float radius = path->radius; // f24
        const float cosine = local_4;
        const float negated = -sine;
        local_0 = negated;
        const float center_x = x0 - hot::psp_mul(radius, cosine); // f27
        const float center_y = y0 + hot::psp_mul(negated, radius); // f26
        float from_angle = compute_arctangent2(game, center_x - x0, y0 - center_y); // f21
        float to_angle = compute_arctangent2(game, center_x - x1, y1 - center_y); // f1
        // The first result is moved into f21 in the delay slot of the second call; f1 takes the second.
        if (0.0f < radius) {
            if (to_angle < from_angle) to_angle = to_angle + std::bit_cast<float>(0x40C90FDBu);
        } else {
            if (from_angle < to_angle) from_angle = from_angle + std::bit_cast<float>(0x40C90FDBu);
        }
        to_angle = to_angle - from_angle;
        if (out_point != 0u) {
            float sweep = radius;
            const float heading = from_angle + hot::psp_mul(t, to_angle);
            if (radius < 0.0f) sweep = -radius;
            compute_sine_cosine(game, address_of(local_8), &local_C, heading);
            const float sin2 = local_8;
            const float cos2 = local_C;
            out_point->x = center_x - hot::psp_mul(sweep, sin2);
            out_point->y = center_y + hot::psp_mul(sweep, cos2);
        }
        if (out_angle != 0u) {
            *out_angle = start_angle;
            if (!(radius == 0.0f)) {
                float turn = hot::psp_mul(t, path->turn);
                turn = turn / radius;
                *out_angle = start_angle + turn;
            }
        }
    }
    if (out_point != 0u) {
        const float z0 = path->z;
        const float z1 = target->z;
        out_point->z = z0 + hot::psp_mul(z1 - z0, t);
    }
}

// Finds the two points of the provider's list around the requested position and, as the request's flags ask,
// writes the point interpolated between them, a direction from their x and y, and two words of each.
GT_FUNCTION(0x088C686Cu, sample_path_at_distance, Word, (Game &game, u32, Ptr<Object_088C686C_1> provider, Ptr<Object_088C686C_2> request)) {
    GT_FRAME(0x40u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(Object_088C50B8, iterator, 8u);
    if ((request->flags & 2u) != 0u) {
        request->f20 = 0xFFFFFFFFu;
        request->f24 = 0xFFFFFFFFu;
        request->f18 = 0xFFFFFFFFu;
        request->f1C = 0xFFFFFFFFu;
    }
    const Ptr<Object_088C686C_table> table = provider->f0;
    const float length = call_pointer(game, table->f14, {provider}).f0;
    float position = float_of(request->position) + float_of(request->f14);
    if (position < 0.0f) position = position + length;
    else if (length <= position) position = position - length;
    if (position < length * 0.5f) position = position + length;
    func_088C50B8(game, &iterator, provider, request->f8);
    const u32 count = iterator.count;
    const Ptr<Object_088C686C_first_point> first_point = func_088C50C4(game, pointer_cast<Object_088C50C4>(&iterator), 0u);
    if (position < float_of(first_point->key)) {
        return 0xFFFFFFFFu;
    }
    const u32 last = count - 1u;
    const Ptr<Object_088C686C_last_point> last_point = func_088C50C4(game, pointer_cast<Object_088C50C4>(&iterator), last);
    if (float_of(last_point->key) <= position) {
        return 0xFFFFFFFFu;
    }
    float ratio = 0.0f;
    u32 index = 0u;
    u32 next_index = 0u;
    if (static_cast<s32>(last) > 0) {
        u32 probe = 0u;
        for (;;) {
            const Ptr<Object_088C686C_here> here = func_088C50C4(game, pointer_cast<Object_088C50C4>(&iterator), probe);
            next_index = probe + 1u;
            const Ptr<Object_088C686C_there> there = func_088C50C4(game, pointer_cast<Object_088C50C4>(&iterator), next_index);
            const float here_key = float_of(here->key);
            if (here_key <= position) {
                const float there_key = float_of(there->key);
                if (position < there_key) {
                    ratio = (position - here_key) / (there_key - here_key);
                    index = probe;
                    break;
                }
            }
            if (last == next_index) {
                index = probe;
                break;
            }
            probe = next_index;
        }
    }
    const Ptr<Object_088C64AC> start = func_088C50C4(game, pointer_cast<Object_088C50C4>(&iterator), index);
    const Ptr<Object_088C64AC> end = func_088C50C4(game, pointer_cast<Object_088C50C4>(&iterator), next_index);
    u32 flags = request->flags;
    if ((flags & 1u) != 0u) {
        // linear interpolation from start to end
        const float start_x = float(start->x);
        const float start_y = float(start->y);
        const float delta_y = float(end->y) - start_y;
        const float delta_x = float(end->x) - start_x;
        request->position_y = std::bit_cast<u32>(start_y + ratio * delta_y);
        request->position_x = std::bit_cast<u32>(start_x + ratio * delta_x);
        const float start_z = float(start->z);
        const float delta_z = float(end->z) - start_z;
        request->f30 = std::bit_cast<u32>(start_z + ratio * delta_z);
    }
    if ((flags & 4u) != 0u) {
        const float dx = float(end->x) - float(start->x);
        const float dy = float(end->y) - float(start->y);
        const float angle = compute_arctangent2(game, -dx, dy);
        compute_sine_cosine(game, frame.at(0u), &local_4, angle);
        const float sine = std::bit_cast<float>(word(game, (frame.at(0u))));
        const float cosine = std::bit_cast<float>(word(game, (address_of(local_4))));
        flags = request->flags;
        request->cosine = std::bit_cast<u32>(cosine);
        request->negative_sine = std::bit_cast<u32>(-sine);
        request->f3C = 0u;
    }
    if ((flags & 2u) != 0u) {
        request->f18 = start->f38;
        request->f1C = start->f3C;
        request->f20 = end->f38;
        request->f24 = end->f3C;
    }
    return index;
}

// 0x088C6CB8 (a0 = a record: word +0 the element count, +4 the array of 0x40-byte elements whose float at +0x14 is
// ordered, 0x088C50C4(elements, index) answering an element; a1 = the start index, a2 / a3 = two output words, f12 =
// the value being located): with fewer than 2 elements it tail-calls 0x088C6B34 with the same arguments (f12 too).
// Otherwise, when the second-to-last element's value is not above the last's, a value below the first element answers
// (last, 0) type 1, one not below element count-2 answers (count-2, 0) type 2, and the spiral (offsets 0, +1, -2,
// +3, ... around a1) answers (predecessor, element) type 3 for the element whose predecessor is above the value and
// which is not; count+1 steps without one answer 0. v0 = the type, or the tail callee's answer.
GT_FUNCTION(0x088C6CB8u, find_cyclic_key_interval, Word, (Game &game, Ptr<Object_088C6B34> self, u32 start, Ptr<Object_088C6B34_2> low_out, Ptr<Object_088C6B34_3> high_out, float value)) {
    GT_FRAME(0x40u);
    const u32 count = self->count;
    if (static_cast<s32>(count) < 2) {
        frame.close();
        return find_key_interval(game, self, start, low_out, high_out, value);
    }
    const Ptr<Object_088C6CB8_last> last = func_088C50C4(game, pointer_cast<Object_088C50C4>(self), count - 1u);
    const float last_value = last->key;
    const Ptr<Object_088C6CB8_second_last> second_last = func_088C50C4(game, pointer_cast<Object_088C50C4>(self), count - 2u);
    if (!(second_last->f14 <= last_value)) {
        const Ptr<Object_088C6CB8_first> first = func_088C50C4(game, pointer_cast<Object_088C50C4>(self), 0u);
        if (value < first->f14) {
            high_out->index = count - 1u;
            low_out->f0 = 0u;
            return 1u;
        }
        const Ptr<Object_088C6CB8_wrap_element> wrap_element = func_088C50C4(game, pointer_cast<Object_088C50C4>(self), count - 2u);
        if (wrap_element->key <= value) {
            high_out->index = count - 2u;
            low_out->f0 = 0u;
            return 2u;
        }
        s32 position = static_cast<s32>(start);
        u32 step = 0u;
        for (;;) {
            u32 offset = 0u - step;  // negu
            if ((step & 1u) != 0u) offset = step;
            position = static_cast<s32>(static_cast<u32>(position) + offset);
            step += 1u;
            u32 wrapped = static_cast<u32>(position);
            if (position < 0) {
                wrapped = count + static_cast<u32>(position);
            } else if (!(position < static_cast<s32>(count))) {
                wrapped = static_cast<u32>(position) - count;
            }
            u32 previous = wrapped - 1u;  // the beqz delay slot computes it either way
            if (static_cast<s32>(previous) < 0) previous += count;
            if (wrapped != 0u) {
                const Ptr<Object_088C6CB8_before> before = func_088C50C4(game, pointer_cast<Object_088C50C4>(self), previous);
                if (!(value < before->key)) {
                    const Ptr<Object_088C6CB8_current> current = func_088C50C4(game, pointer_cast<Object_088C50C4>(self), wrapped);
                    if (!(current->key <= value)) {  // bc1fl: taken when the compare is false
                        high_out->index = previous;
                        low_out->f0 = wrapped;
                        return 3u;
                    }
                }
            }
            if (static_cast<s32>(count) < static_cast<s32>(step)) {
                return 0u;
            }
        }
    }
    frame.close();
    return find_key_interval(game, self, start, low_out, high_out, value);
}

GT_FUNCTION(0x088C6EB4u, sample_path_at_distance_2, Word, (Game &game, u32, Ptr<Object_088C6EB4_1> provider, Ptr<Object_088C6EB4_2> request)) {
    constexpr u32 kFindBracketLoop = 0x088C6CB8u;
    constexpr u32 kFindBracket = 0x088C6B34u;
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(float, local_10, 0x10u);
    GT_LOCAL(Object_088C50C4, iterator, 0x14u);
    local_0 = 0u;
    local_4 = 0u;
    if ((request->flags & 2u) != 0u) {
        request->f20 = 0xFFFFFFFFu;
        request->f24 = 0xFFFFFFFFu;
        request->f18 = 0xFFFFFFFFu;
        request->f1C = 0xFFFFFFFFu;
    }
    const Ptr<Object_088C6EB4_table> table = provider->method_table;
    const float length = call_pointer(game, table->length_method, {provider}).f0;
    float position = float_of(request->f10) + float_of(request->f14);
    if (position < 0.0f) position = position + length;
    else if (length <= position) position = position - length;
    func_088C50B8(game, pointer_cast<Object_088C50B8>(&iterator), provider, request->f8);
    const u32 finder = (request->flags & 0x40u) != 0u ? kFindBracketLoop : kFindBracket;
    const u32 bracket = call_pointer(game, finder, {address_of(iterator), request->fC, address_of(local_0), address_of(local_4)}, {position}).v0;
    const Ptr<Object_088C64AC> first = func_088C50C4(game, &iterator, local_4);
    const Ptr<Object_088C64AC> second = func_088C50C4(game, &iterator, local_0);
    u32 flags = request->flags;
    if ((flags & 5u) != 0u) {
        float numerator;
        float span;
        if (bracket == 2u) {
            const float second_key = float(second->distance);
            const float first_key = float(first->distance);
            const float far_key = length + second_key;
            numerator = position - first_key;
            span = far_key - first_key;
        } else if (bracket == 3u) {
            const float first_key = float(first->distance);
            const float second_key = float(second->distance);
            numerator = position - first_key;
            span = second_key - first_key;
        } else if (bracket != 1u) {
            return 0xFFFFFFFFu;
        } else {
            const float second_key = float(second->distance);
            const float first_key = float(first->distance);
            const float wrapped = position + length;
            const float far_key = length + second_key;
            numerator = wrapped - first_key;
            span = far_key - first_key;
        }
        const float ratio = numerator / span;
        const float refined = advance_position_by_angle_error(game, pointer_cast<Object_088C66E4>(provider), first, second, position, ratio, span);
        flags = request->flags;
        const Ptr<Vector3> out_position = (flags & 1u) != 0u ? address_of(request->f28) : nullptr;
        const Ptr<float> out_direction = (flags & 4u) != 0u ? frame.at(8u) : 0u;
        interpolate_path_segment(game, first, second, out_position, out_direction, refined);
        flags = request->flags;
        if ((flags & 4u) != 0u) {
            compute_sine_cosine(game, frame.at(0xCu), &local_10, std::bit_cast<float>(word(game, (frame.at(8u)))));
            const float sine = std::bit_cast<float>(word(game, (frame.at(0xCu))));
            const float cosine = std::bit_cast<float>(word(game, (address_of(local_10))));
            flags = request->flags;
            request->cosine = std::bit_cast<u32>(cosine);
            request->f34 = std::bit_cast<u32>(-sine);
            request->f3C = 0u;
        }
    }
    if ((flags & 2u) != 0u) {
        request->f18 = first->f38;
        request->f1C = first->f3C;
        request->f20 = second->f38;
        request->f24 = second->f3C;
    }
    return local_4;
}

GT_FUNCTION(0x088C711Cu, sample_path_ahead_weighted, Word, (Game &game, u32, Ptr<Object_088C711C_1> provider, Ptr<Object_088C711C_2> request)) {
    constexpr u32 kFindBracketLoop = 0x088C6CB8u;
    constexpr u32 kFindBracket = 0x088C6B34u;
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(float, local_10, 0x10u);
    GT_LOCAL(Object_088C50B8, iterator, 0x14u);
    local_0 = 0u;
    local_4 = 0u;
    if ((request->flags & 2u) != 0u) {
        request->f20 = 0xFFFFFFFFu;
        request->f24 = 0xFFFFFFFFu;
        request->f18 = 0xFFFFFFFFu;
        request->f1C = 0xFFFFFFFFu;
    }
    const Ptr<Object_088C711C_table> table = provider->method_table;
    const float length = call_address(game, table->length_method, {provider}).f0;
    float position = float_of(request->f10);
    if (position < 0.0f) position = position + length;
    else if (length <= position) position = position - length;
    func_088C50B8(game, &iterator, provider, request->f8);
    const u32 finder = (request->flags & 0x40u) != 0u ? kFindBracketLoop : kFindBracket;
    const u32 bracket = call_address(game, finder, {address_of(iterator), request->fC, address_of(local_0), address_of(local_4)}, {position}).v0;
    Ptr<Object_088C64AC> first = func_088C50C4(game, pointer_cast<Object_088C50C4>(&iterator), local_4);
    Ptr<Object_088C64AC> second = func_088C50C4(game, pointer_cast<Object_088C50C4>(&iterator), local_0);
    float numerator;
    float span;
    if (bracket == 2u) {
        const float far_key = length + float(second->distance);
        const float first_key = float(first->distance);
        numerator = position - first_key;
        span = far_key - first_key;
    } else if (bracket == 3u) {
        const float first_key = float(first->distance);
        const float second_key = float(second->distance);
        numerator = position - first_key;
        span = second_key - first_key;
    } else if (bracket == 1u) {
        const float second_key = float(second->distance);
        numerator = (position + length) - float(first->distance);
        span = (length + second_key) - float(first->distance);
    } else {
        return 0xFFFFFFFFu;
    }
    if (!(0.0f < span)) {
        return 0xFFFFFFFFu;
    }
    const float ratio = numerator / span;
    const float refined = advance_position_by_angle_error(game, pointer_cast<Object_088C66E4>(provider), first, second, position, ratio, span);
    const float scaled = span * refined;
    const float first_weight = float(first->turn);
    float remaining = float_of(request->remaining_distance);
    float spent = first_weight * (span - scaled);
    spent = spent / span;
    float step;
    Ptr<Object_088C64AC> from = first;
    Ptr<Object_088C64AC> to = second;
    if (remaining <= spent) {
        step = scaled + (span * remaining) / first_weight;
    } else {
        u32 index = local_0;
        float weight = spent;
        u32 count = 0u;
        Ptr<Object_088C64AC> next = second;
        for (;;) {
            local_4 = index;
            index += 1u;
            const s32 points = static_cast<s32>(iterator.count);
            remaining = remaining - weight;
            local_0 = index;
            if (!(static_cast<s32>(index) < points)) {
                local_0 = 0u;
                index = 0u;
            }
            next = func_088C50C4(game, pointer_cast<Object_088C50C4>(&iterator), index);
            const u32 stored = local_0;
            if (stored != 0u) {
                span = float(next->distance) - float(second->distance);
            } else {
                span = (length + float(next->distance)) - float(second->distance);
            }
            index = stored;
            count += 1u;
            if (count == 1000u) {
                from = second;
                to = next;
                step = 0.0f;
                break;
            }
            weight = float(second->turn);
            if (remaining <= weight) {
                from = second;
                to = next;
                step = 0.0f + (span * remaining) / weight;
                break;
            }
            second = next;
        }
    }
    u32 flags = request->flags;
    if ((flags & 5u) != 0u) {
        const float interp = step / span;
        const Ptr<Vector3> out_position = (flags & 1u) != 0u ? address_of(request->out_position) : nullptr;
        const Ptr<float> out_direction = (flags & 4u) != 0u ? frame.at(8u) : 0u;
        interpolate_path_segment(game, from, to, out_position, out_direction, interp);
        flags = request->flags;
        if ((flags & 4u) != 0u) {
            compute_sine_cosine(game, frame.at(0xCu), &local_10, std::bit_cast<float>(word(game, (frame.at(8u)))));
            const float sine = std::bit_cast<float>(word(game, (frame.at(0xCu))));
            const float cosine = std::bit_cast<float>(word(game, (address_of(local_10))));
            flags = request->flags;
            request->cosine = std::bit_cast<u32>(cosine);
            request->negative_sine = std::bit_cast<u32>(-sine);
            request->f3C = 0u;
        }
    }
    if ((flags & 2u) != 0u) {
        request->f18 = from->f38;
        request->f1C = from->f3C;
        request->f20 = to->f38;
        request->f24 = to->f3C;
    }
    return local_4;
}

// Class_08CC3420_handle_search_request(this, source, request *r) -> whether the request was handled: its flags (+0x0) mark the
// slot (+0x50, 0x20) and clear the result (+0x4C, 0x10); kinds 0 / 1 / 2 (+0x4) run sample_path_at_distance_2 /
// sample_path_ahead_weighted / sample_path_at_distance, and with flag 0x10 a non-negative answer becomes the result (func_088C50B8
// with +0x8, func_088C50C4). 0 for no source, an inactive one (virtual +0x8), no flags or another kind.
GT_FUNCTION(0x088C7474u, Class_08CC3420_handle_search_request, Word, (Game &game, Ptr<Object_088C544C> self, Ptr<Object_088C7474_1> source, Ptr<Object_088C7474_2> request)) {
    u32 result = 0u;
    if (source == 0u) return 0u;
    GT_FRAME(0x30u);
    GT_LOCAL(Object_088C50B8, local_0, 0u);
    if ((result = call_pointer(game, source->method_table->f8, {source}).v0) == 0u) return result;
    low_word_before(game, 0u);   // the answer is v1 (`move v0, v1` at the end): 0 on the early exits below
    u32 flags = request->f0;
    if (flags == 0u) return 0u;
    if ((flags & 32u) != 0u) request->f50 = 1u;
    if ((flags & 16u) != 0u) request->f4C = 0u;
    auto answer = static_cast<s32>(-1);
    if ((flags & 23u) != 0u) {
        const u32 kind = request->kind;
        u32 handler;
        if (kind == 1u) handler = 0x088C711Cu;
        else if (kind == 2u) handler = 0x088C686Cu;
        else if (kind == 0u) handler = 0x088C6EB4u;
        else return 0u;
        answer = static_cast<s32>(call_pointer(game, handler, {self, source, request}).v0);
        flags = request->f0;
    }
    if ((flags & 16u) == 0u) return 1u;
    request->f4C = 0u;
    if (answer < 0) return 1u;
    (void)func_088C50B8(game, &local_0, source, request->f8);
    request->f4C = func_088C50C4(game, pointer_cast<Object_088C50C4>(&local_0), static_cast<u32>(answer));
    return 1u;
}

GT_FUNCTION(0x088C7684u, Class_08CC3348_find_first_accepted_choice, Word, (Game &game, Ptr<Object_0889867C_1> self, u32 row)) {
    // First of the up to eight choices of row a1 that the object accepts, else -1.
    if (row >= 0xAu) row = 6u;
    GT_FRAME(0x20u);
    u32 entry = data_accepted_choice_table + (row << 3);
    for (u32 count = 0u; count != 8u; ++count) {
        const u32 choice = static_cast<u32>(*Ptr<s8>{entry});
        ++entry;
        if (choice == 0xFFFFFFFFu) break;
        if (call_pointer(game, self->method_table->f18, {self, choice}).v0 != 0u) {
            return choice;
        }
    }
    return 0xFFFFFFFFu;
}

// Class_08CC3348_pick_fallback_for_mode_one(this, kind) -> the gear mode this accepts (virtual +0x18): for kind 1, 6 when allowed; for
// kinds 1 and 6, 2 when allowed; else -1.
GT_FUNCTION(0x088C7734u, Class_08CC3348_pick_fallback_for_mode_one, Word, (Game &game, Ptr<Object_0889867C_1> self, u32 kind)) {
    if (kind != 1u && kind != 6u) return 0xFFFFFFFFu;
    GT_FRAME(0x10u);
    if (kind == 1u && call_pointer(game, self->method_table->f18, {self, 6u}).v0 != 0u) {
        return 6u;
    }
    const bool allows_two = call_pointer(game, self->method_table->f18, {self, 2u}).v0 != 0u;
    return allows_two ? 2u : 0xFFFFFFFFu;
}

// Class_08CC3348_pick_fallback_for_mode_two(this, kind): gear_mode for kind 2 with 1 as the fallback mode.
GT_FUNCTION(0x088C77B4u, Class_08CC3348_pick_fallback_for_mode_two, Word, (Game &game, Ptr<Object_0889867C_1> self, u32 kind)) {
    if (kind != 2u && kind != 6u) return 0xFFFFFFFFu;
    GT_FRAME(0x10u);
    if (kind == 2u && call_pointer(game, self->method_table->f18, {self, 6u}).v0 != 0u) {
        low_word_before(game, 6u); return 6u;
    }
    if (call_pointer(game, self->method_table->f18, {self, 1u}).v0 != 0u) return 1u;
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x088C7834u, func_088C7834, Void, (Game &game, Ptr<Object_088C7834> self)) {
    self->f8 = 0u;
    self->f4 = 0u;
    self->f0 = 0u;
}

GT_FUNCTION(0x088C7844u, set_source_and_find_entries, Void, (Game &game, Ptr<Object_088C7844> self, Ptr<Object_088C7844_1> source)) {
    GT_FRAME(0x10u);
    self->source = 0u;
    if (source != 0u) {
        self->source = source;
        self->first_entry_index = find_entry_index_by_name(game, source, text_08CA0A60);
        self->f10 = find_entry_index_by_name(game, self->source, text_08CA0A70);
    }
}

GT_FUNCTION(0x088C789Cu, func_088C789C, Void, (Game &)) {
}

// Sets the global flag.
GT_FUNCTION(0x088C78A4u, func_088C78A4, Void, (Game &game)) {
    g_strip_draw_guard = 1u;
}

GT_FUNCTION(0x088C78B4u, func_088C78B4, Void, (Game &game)) {
    func_088C7834(game, pointer_cast<Object_088C7834>(&g_track_strip_table));
}

// Toggles a global flag.
GT_FUNCTION(0x088C78C0u, func_088C78C0, Word, (Game &game)) {
    const u32 flag = 1u - g_strip_draw_guard;
    g_strip_draw_guard = flag;
    return flag;
}

// func_088C97A4 with other constants:
GT_FUNCTION(0x088C78D8u, func_088C78D8, Void, (Game &game, u32, u32, u32 guard_value)) {
    g_strip_draw_guard = guard_value & 255u;
}

// func_088C97B4 with other constants:
GT_FUNCTION(0x088C78E8u, func_088C78E8, Word, (Game &game)) {
    return g_strip_draw_guard != 0u ? 1u : 0u;
}

GT_FUNCTION(0x088C78F8u, func_088C78F8, Void, (Game &)) {
}

GT_FUNCTION(0x088C7900u, func_088C7900, Void, (Game &)) {
}

GT_FUNCTION(0x088C7908u, func_088C7908, Void, (Game &game, Ptr<u32>, Ptr<Object_088C7844_1> source)) {
    set_source_and_find_entries(game, pointer_cast<Object_088C7844>(&g_track_strip_table), source);
}

GT_FUNCTION(0x088C7914u, func_088C7914, Void, (Game &game, float value)) {
    g_08CE30E8 = std::bit_cast<u32>(value);
}

// 0x088C7920: copies the 3-float vector at source into dest and sets dest.w = 1.0f (f0 = 1.0f).
GT_FUNCTION(0x088C7920u, copy_vector_as_point, Void, (Game &game, Ptr<Vector3> source, Ptr<Object_088C7920_1> dest)) {
    const float x = source->x;
    const float y = source->y;
    const float z = source->z;
    const float w_component = 1.0f;
    dest->w_component = bits_of(w_component);
    dest->x = bits_of(x);
    dest->y = bits_of(y);
    dest->z = bits_of(z);
}

GT_FUNCTION(0x088C7F64u, func_088C7F64, Word, (Game &game)) {
    const u32 value = static_cast<u32>(g_08CE3BB0);
    if (value == 0u) {
        GT_FRAME(0x10u);
        if (static_cast<u32>(cxa_guard_acquire(game, &g_08CE3BB0)) != 0u) {
            if (false) put8(game, &g_08CE3BBC, static_cast<u8>(0u));
            else g_08CE3BBC = 0u;
            g_method_table_1 = methods_08CC3438;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08CE3BB0));
            (void)libc_atexit(game, 0x088C8940u);
        }
    }
    return &g_method_table_1;
}

// Static-backed setups: func_088C7FD8 (func_088C7908), func_088CA5BC (func_088C97D0).
GT_FUNCTION(0x088C7FD8u, func_088C7FD8, Void, (Game &game, Ptr<u32> self, Ptr<Object_088C7FD8_1> arg)) {
    {
        GT_FRAME(0x20u);
        if (g_08CE3BA8 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08CE3BA8)) != 0u) {
            g_method_table_2 = methods_08CC3468;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08CE3BA8));
            (void)libc_atexit(game, 0x088C8954u);
        }
        func_088C7908(game, self, arg->f1C);
    }
    func_08AF1DC8(game, arg->f4, &g_method_table_2, 0x10000u);
}

} // namespace gt::game
