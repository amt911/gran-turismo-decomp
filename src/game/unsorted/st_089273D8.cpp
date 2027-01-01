// Structured rewrites of functions from 089273D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0891.hpp"
#include "gt/types/0892.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0892.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Address of one of two members of the object (argument 0): +0x2010 when the byte at +0x204C is set, else +0x1FD4.
GT_FUNCTION(0x089273D8u, func_089273D8, Word, (Game &game, Ptr<Object_0891FC34_3> object)) {
    return object->record_selector != 0u ? object + 0x2010u : object + 0x1FD4u;
}

// Calls virtual +0xC with 0x20 on the member 0x089273D8 picks for the owner (argument 0). When it answers nonzero, the
// owner's counter at +0x2050 advances, wrapping to 0 at 2, and the result is 1; else 0.
GT_FUNCTION(0x08927E4Cu, cycle_counter_on_query, Word, (Game &game, Ptr<Object_0891FC34_3> owner)) {
    GT_FRAME(0x10u);
    const u32 member = func_089273D8(game, owner);
    if (call_virtual(game, member, 0xCu, {member, 0x20u}).v0 == 0u) {
        return 0u;
    }
    const u32 count = owner->mode_counter + 1u;
    owner->mode_counter = count;
    if (signed_of(count) >= 2) owner->mode_counter = 0u;
    return 1u;
}

// Calls 0x088DF13C on argument 1 with the word at +0x1FB0 of argument 0; true when the result has a nonzero word at +0x54.
GT_FUNCTION(0x08927EACu, has_entry_data_field, Word, (Game &game, Ptr<Object_0891FC34_3> object, Ptr<Object_08865F04_2> target)) {
    GT_FRAME(0x10u);
    const u32 key = object->f1FB0;
    const Ptr<Object_08927EAC_found> found = get_entry_data(game, target, key);
    return found->has_entry_data != 0u ? 1u : 0u;
}

// Reciprocal of the integer at +0x94 of the block 0x089277B4 returns for argument 0.
GT_FUNCTION(0x08928124u, get_reciprocal_record_value, Float, (Game &game, Ptr<Object_0891FC34_3> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08928124_block> block = func_089277B4(game, self);
    return 1.0f / static_cast<float>(block->record_value);
}

// When the predicates on the record (argument 1) and on the object (argument 0) all answer and the record's entry that
// 0x088DA5F4 finds has a zero word at +0x10, continues in 0x089281E4(object, 0).
GT_FUNCTION(0x089289D0u, reset_mode_if_entry_idle, Word, (Game &game, Ptr<Object_0891FC34_3> object, Ptr<Object_08865F04_2> record)) {
    u32 result = 0u;
    {
        GT_FRAME(0x10u);
        if ((result = RaceParameter_online_on(game, record + 4u)) == 0u) return result;
        if ((result = is_neither_flag_set(game, object)) == 0u) return result;
        if ((result = forward_to_object_method(game, object)) == 0u) return result;
        const u32 index = func_089275A8(game, object);
        if (signed_of(index) < 0) return index;
        const Ptr<Object_089289D0_entry> entry = find_selected_object_in_range(game, record, index);
        if (entry == 0u || entry->mode != 0u) return entry;
    }
    return set_mode_and_apply(game, object, 0u);
}

// The angle in degrees at +0x80 of the block 0x08927120 returns for argument 0, in radians.
GT_FUNCTION(0x08928D44u, get_angle_in_radians, Float, (Game &game, Ptr<Object_0891FC34_3> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08928D44_block> block = func_08927120(game, self);
    return block->angle_degrees * float_of(0x3C8EFA35u);
}

// Resets the pair at argument 0: word +0 to zero and float +4 to 0.1.
GT_FUNCTION(0x089298A8u, func_089298A8, Void, (Game &game, Ptr<Object_089298A8> pair)) {
    pair->f4 = 0.1f;
    pair->f0 = 0u;
}

// Resets the object (argument 0): 0x0892B440 on it, then clears +0x20..+0x28, the pair at +0x2C and +0x34..+0x38.
GT_FUNCTION(0x08929980u, clear_input_record, Void, (Game &game, Ptr<Object_0892991C> object)) {
    GT_FRAME(0x10u);
    clear_input_state(game, pointer_cast<Object_0892B440>(object));
    object->f20 = 0u;
    object->held = 0u;
    object->f28 = 0u;
    func_089298A8(game, address_of(object->f2C));
    object->tail_second = 0u;
    object->count = 0u;
}

// 0x08929ADC with 0 and 0xFFFF.
GT_FUNCTION(0x08929C38u, func_08929C38, Void, (Game &game)) {
    init_or_release_shared_objects(game, 0u, 0xFFFFu);
}

// 0x08929ADC with 1 and 0xFFFF.
GT_FUNCTION(0x08929C44u, func_08929C44, Void, (Game &game)) {
    init_or_release_shared_objects(game, 1u, 0xFFFFu);
}

// 0x08929F14 with 1 and 0xFFFF.
GT_FUNCTION(0x08929FC0u, func_08929FC0, Void, (Game &game)) {
    init_or_destroy_static_globals(game, 1u, 0xFFFFu);
}

// 0x08929F14 with 0 and 0xFFFF.
GT_FUNCTION(0x08929FCCu, func_08929FCC, Void, (Game &game)) {
    init_or_destroy_static_globals(game, 0u, 0xFFFFu);
}

} // namespace gt::game
