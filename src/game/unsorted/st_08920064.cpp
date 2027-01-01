// Structured rewrites of functions from 08920064 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8A.hpp"
#include "gt/globals/08CF2.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/0892.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08920064 {

using namespace gt::game::structured;

namespace {

// A virtual call that answers with a float: `object->vtable[slot / 4](arguments...)`.
static float virtual_float_750(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments,
                               std::initializer_list<float> floats = {}) {
    return call_float(rt, ctx, word(rt, word(rt, object) + slot), arguments, floats);
}

} // namespace

} // namespace st_08920064
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08920064;

// Arguments: a1 = an object, a2 = an index. When the index is not negative and 0x088DC90C(object, index) answers 1, goes on
// into 0x088DCD90(object, index); otherwise returns 0.
GT_FUNCTION(0x08920064u, get_vehicle_if_type_one, Word, (Game &game, Ptr<Object_0891FC34_3>, Ptr<Object_08865F04_2> object, u32 index)) {
    bool forward = false;
    {
        GT_FRAME(0x10u);
        if (signed_of(index) >= 0) forward = get_entry_type(game, object, index) == 1u;
    }
    if (forward) {
        return get_entry_vehicle_2(game, object, index);
    } else {
        return 0u;
    }
}

// Arguments: a0 = the owner, a1 = a kind. Without an object at owner+0x244 returns 0. Kinds 0x1A-0x1D, 0x1F and 0x20 ask that
// object (virtual +0xC0) and return whether the answer is nonzero; every other kind returns 1.
GT_FUNCTION(0x089200F4u, is_slot_kind_allowed_by_object, Word, (Game &game, Ptr<Object_0891FC34_3> owner, u32 kind)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08920064_result> object = owner->target_vehicle;
    if (object == 0u) {
        return 0u;
    }
    if (kind - 0x1Au < 4u || kind == 0x1Fu || kind == 0x20u) {
        const u32 answer = call_virtual(game, object, 0xC0u, {object}).v0;
        return answer != 0u ? 1u : 0u;
    }
    return 1u;
}

// Dead zone: f12 = value, f13 = gain, f14 = result inside the zone, f15 = half width of the zone. Outside it returns the
// excess over the edge, rescaled by 1 / (1 - width), times the gain.
GT_FUNCTION(0x089202A0u, apply_dead_zone, Float, (Game &, float value, float gain, float inside, float width)) {
    float excess;
    if (value < -width) {
        excess = width + value;
    } else if (width < value) {
        excess = value - width;
    } else {
        return inside;
    }
    return psp_mul(psp_mul(excess, 1.0f / (1.0f - width)), gain);
}

// Calls 0x08921944(1, 0xFFFF).
GT_FUNCTION(0x089219DCu, func_089219DC, Word, (Game &game)) {
    return init_static_vector_constants(game, 1u, 0xFFFFu);
}

// Fills the record a0 for the owner a1 and the kind a2, and returns the record. +0..+0x14 are six floats, +0x18 a scale,
// +0x1C a flags word; they come from the owner's object at +0x244 (virtual +0xC8) or from defaults.
GT_FUNCTION(0x08921AF0u, fill_view_record, Void, (Game &game, Ptr<Object_08921AF0> record, Ptr<Object_0891FC34_3> owner, u32 kind)) {
    GT_FRAME(0x40u);
    const u32 default_flags = g_default_flags;
    for (u32 offset = 0u; offset < 0x18u; offset += 4u) put(game, record + offset, 0u);
    record->f18 = 50.0f;
    record->default_flags = default_flags;
    bits(record->f18) = bits(owner->f1F8);
    const u32 state = is_slot_usable(game, owner, kind);
    const bool known_kind = signed_of(kind) < 30;
    if (state == 1u) {
        if (known_kind) {
            const Ptr<Object_08920064_result> object = owner->target_vehicle;
            const u32 shape = frame.at(0u);
            call_virtual(game, object, 0xC8u, {shape, object, kind});
            const u32 scale = word(game, shape + 0x18u);
            const u32 third = word(game, shape + 8u);
            const u32 fourth = word(game, shape + 0xCu);
            const u32 fifth = word(game, shape + 0x10u);
            const u32 sixth = word(game, shape + 0x14u);
            const u32 first = word(game, shape);
            const u32 second = word(game, shape + 4u);
            bits(record->f8) = third;
            bits(record->f4) = second;
            bits(record->fC) = fourth;
            record->f0 = first;
            record->f14 = sixth;
            record->f10 = fifth;
            bits(record->f18) = scale;
            if (kind == 6u) {
                const float height = record->f8;
                const float side = record->f4;
                record->fC = -0.1f;
                record->f8 = height + 3.4f;
                record->f4 = side + 0.8f;
            }
            if (record->f18 <= 0.0f) bits(record->f18) = bits(owner->f1F8);
        }
    } else if (known_kind) {
        if (is_slot_kind_allowed_by_object(game, owner, kind) == 1u) {
            record->f4 = 1.0f;
            record->default_flags = (default_flags & ~1u) | 0x14u;
            record->f0 = 0u;
            record->f8 = 0.0f;
        }
    }
}

// Forwards to 0x08922DF4 with the member at a0+0x200 as the second argument.
GT_FUNCTION(0x08922EB0u, func_08922EB0, Word, (Game &game, Ptr<Object_08922DF4> object)) {
    return set_camera_from_pose(game, object, address_of(object->camera_pose));
}

// Clears the bits of the mask clear_mask in the words +0x30 and +0x38 of the object a0; returns the new +0x30.
GT_FUNCTION(0x08925BCCu, clear_flag_bits, Void, (Game &game, Ptr<Object_08925BCC> object, u32 clear_mask)) {
    const u32 kept = ~clear_mask;
    const u32 low = object->low_flag_bits & kept;
    const u32 high = object->f38 & kept;
    object->f38 = high;
    object->low_flag_bits = low;
}

// Calls 0x08B2213C(element, key, index) for the current element (0x268 bytes each, array at a0+4, index at a0+0xC).
GT_FUNCTION(0x08925CA0u, Class_08CC6078_is_current_bit_in_second_only, Word, (Game &game, Ptr<Object_08925A90> self, u32 key)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08865F04_1> base = self->record_table;
    const u32 index = self->record_index;
    return is_bit_in_second_only(game, base + index * 0x268u, key);
}

// Returns the low byte of 0x08B21410(part+0xF4, value, part, index), where part is at +0x60 of the current element (0x268 bytes
// each, array at a0+4, index at a0+0xC).
GT_FUNCTION(0x08925CD4u, Class_08CC6078_is_current_part_bit_set, Word, (Game &game, Ptr<Object_08925A90> self, u32 value)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08865F04_1> base = self->record_table;
    const u32 index = self->record_index;
    const Ptr<Object_08925CD4_part> part = pointer_cast<Object_08925CD4_part>(base[index].record);
    const u32 result = is_bit_set_2(game, part->bit_flags, value);
    return result & 0xFFu;
}

// Calls 0x08926454(1, 0xFFFF).
GT_FUNCTION(0x0892647Cu, func_0892647C, Word, (Game &game)) {
    return init_static_magic_value(game, 1u, 0xFFFFu);
}

// Adds one to the counter at 0x08CF28BC and returns the value it had.
GT_FUNCTION(0x08927128u, func_08927128, Word, (Game &game)) {
    const u32 before = g_08CF28BC;
    g_08CF28BC = before + 1u;
    return before;
}

} // namespace gt::game
