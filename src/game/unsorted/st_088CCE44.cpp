// Structured rewrites of functions from 088CCE44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDD.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Looks up the object at word[a0 + 4] with 0x088DA5F4 and tail-calls its virtual +8 method with (object, 0).
GT_FUNCTION(0x088CE770u, Class_08CC3660_call_selected_object_with_zero, Word, (Game &game, Ptr<Object_08867D0C_1> holder, u32 limit)) {
    u32 result = 0u;
    u32 object;
    {
        GT_FRAME(0x10u);
        object = (result = find_selected_object_in_range(game, holder->owner, limit));
    }
    if (object == 0u) return result;
    return call_pointer(game, Ptr<Object_088CE770_object>(object)->f0->f8, {object, 0u}).v0;
}

// Looks up the object at word[a0 + 4] with 0x088DA5F4 and tail-calls its virtual +8 method with (object, 1).
GT_FUNCTION(0x088CE7B0u, Class_08CC3660_call_selected_object_with_one, Word, (Game &game, Ptr<Object_08867D0C_1> holder, u32 limit)) {
    u32 result = 0u;
    u32 object;
    {
        GT_FRAME(0x10u);
        object = (result = find_selected_object_in_range(game, holder->owner, limit));
    }
    if (object == 0u) return result;
    return call_pointer(game, Ptr<Object_088CE7B0_object>(object)->f0->f8, {object, 1u}).v0;
}

// Initialises the object: zeroes the header and members, builds the sub-objects through 0x088CEA34, 0x088CEA60 and
// 0x088CEA7C (with 0x08CDD21C), then tail-calls 0x088CED68.
GT_FUNCTION(0x088CEDC4u, initialize_all_fields, Word, (Game &game, Ptr<Object_088CEA34> object)) {
    {
        GT_FRAME(0x10u);
        object->countdown_timer = 0x78u;
        object->context_object = 0u;
        object->second_context = 0u;
        object->owner_object = 0u;
        object->fourth_context = 0u;
        object->slot_key = 0u;
        object->state = 0u;
        object->phase = 0u;
        object->quiet_flag = 0u;
        object->active_flag = 0u;
        object->f134 = 0u;
        object->entry_threshold = 0u;
        reset_scalar_fields(game, object);
        clear_six_words_2(game, object);
        object->short_divisor = 1.0f;
        object->progress_measure = 0.0f;
        object->rate_seed = 0.0f;
        object->start_value = 0.0f;
        object->progress = 0.0f;
        object->scale = 0.0f;
        object->increment = 0.0f;
        object->reference_progress = 0.0f;
        decode_parameter_record(game, object, &g_parameter_record);
        object->measure_threshold = 0u;
        object->expected_result = 0u;
        object->previous_active_flag = 0u;
    }
    return clear_words_and_float_table(game, object);
}

// Stores the four words at +0, +4, +8, +0xC, clears +0x124, +0xA0 and the bytes +0xA4, +0xA5, and tail-calls
// 0x088CEA34 with the object.
GT_FUNCTION(0x088CEF14u, bind_context_pointers, Void, (Game &game, Ptr<Object_088CEA34> object, Ptr<Object_08865F04_2> first, Ptr<Object_08861CB0_1> second, Ptr<Object_0888B208> third, Ptr<Object_088CEF14_4> fourth)) {
    object->context_object = first;
    object->second_context = second;
    object->owner_object = third;
    object->fourth_context = fourth;
    object->entry_threshold = 0u;
    object->measure_threshold = 0u;
    object->expected_result = 0u;
    object->previous_active_flag = 0u;
    reset_scalar_fields(game, object);
}

// Updates the object's mode and counter and fills the floats at +0x138/+0x13C from the handle of word[+0xC] according
// to the mode; v0 = 4, 1, the handle's byte or the last call's result.
GT_FUNCTION(0x088CF328u, update_mode_and_tagged_floats, Void, (Game &game, Ptr<Object_088CEA34> object)) {
    GT_FRAME(0x10u);
    if (object->ratio_mode == 2u) {
        const u32 next = object->counter + 1u;
        const bool below = static_cast<s32>(next) < static_cast<s32>(object->entry_threshold);
        object->counter = next;
        if (!below) {
            if (object->quiet_flag == 0u) {
                object->ratio_mode = 4u;
                return;
            }
            object->counter = 0u;
        }
    }
    const u32 quiet = object->active_flag;
    if (quiet != 0u) {
        object->short_divisor = 100.0f;
        object->f138 = 0.0f;
        return;
    }
    const Ptr<Object_088FD9AC> handle = func_088FE2FC(game, object->fourth_context);
    if (handle == 0u) return;
    const u32 mode = object->ratio_mode;
    if (mode == 0u || mode == 2u) {
        object->f138 = get_first_tagged_float(game, handle, object->counter);
        object->short_divisor = get_tagged_float_difference(game, handle, object->counter);
        return;
    }
    if (mode != 1u) {
        return;
    }
    object->f138 = get_second_tagged_float(game, handle, object->counter);
    object->current_value = 0.0f;
}

// Converts the object's word +0xAC to float, divides by the result of 0x088FB028(0x088FE518(word[+0xC])), stores the
// quotient at +0xDC and a level 0..4 at +0xE0 (v0 = the level).
GT_FUNCTION(0x088CF7DCu, update_count_ratio_level, Void, (Game &game, Ptr<Object_088CEA34> object)) {
    GT_FRAME(0x10u);
    const u32 handle = func_088FE518(game, pointer_cast<Object_088FE518>(object->fourth_context));
    const float divisor = get_first_header_float(game, handle);
    const s32 count = signed_of(object->held_count);
    const float ratio = static_cast<float>(count) / divisor;
    if (ratio < 0.25f) {
        object->fE0 = 0u;
    } else if (ratio < 0.5f) {
        object->fE0 = 1u;
    } else if (ratio < 0.75f) {
        object->fE0 = 2u;
    } else if (ratio < 1.0f) {
        object->fE0 = 3u;
    } else {
        object->fE0 = 4u;
    }
    object->count_ratio = static_cast<float>(count) / divisor;
}

// Looks up an entry through 0x088DA788(word[self], word[self + 0x10]); when its +0x14 and +0x18 words match and entry[0]
// is not below entry[+0xC], asks the handle of word[+0xC] for a distance and returns 1 when it is positive, else 0.
GT_FUNCTION(0x088CFCD4u, has_positive_turn_orientation, Word, (Game &game, Ptr<Object_088CEA34> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0888C228_1> entry = get_slot_subobject(game, self->context_object, self->slot_key);
    u32 result = 0u;
    if (entry->current_lap == entry->f18 && !(entry->current_position < entry->limit_position)) {
        const Ptr<Object_088FD9AC> handle = func_088FE2FC(game, self->fourth_context);
        if (handle != 0u) {
            if (self->active_flag != 0u) {
                if (static_cast<s32>(entry->f18) >= 2) {
                    const u32 owner = func_088FE518(game, pointer_cast<Object_088FE518>(self->fourth_context));
                    if (static_cast<s32>(get_turn_orientation_2(game, owner, 0.0f, entry->previous_position, entry->current_position)) > 0) {
                        result = 1u;
                    }
                }
            } else {
                const u32 owner = func_088FE518(game, pointer_cast<Object_088FE518>(self->fourth_context));
                const float zero = get_last_tagged_float(game, handle);
                if (static_cast<s32>(get_turn_orientation_2(game, owner, zero, entry->previous_position, entry->current_position)) > 0) {
                    result = 1u;
                }
            }
        }
    }
    return result;
}

// Calls 0x088D04FC(object + 0x98, object + 0x88), then tail-calls 0x088D04F0(object + 0x88).
GT_FUNCTION(0x088D0674u, transfer_and_reset_record, Void, (Game &game, Ptr<Object_088D0590> self)) {
    const Ptr<Object_088D04F0> second = address_of(self->source_record);
    {
        GT_FRAME(0x10u);
        func_088D04FC(game, address_of(self->transfer_record), second);
    }
    func_088D04F0(game, second);
}

// Calls 0x088FB100(clock, 0) with the floats at object + 0 and + 4; sets byte +0x3C to 0 when the result is >= 0 (not NaN),
// else 1; v0 = 1.
GT_FUNCTION(0x088D0A60u, update_negative_difference_flag, Void, (Game &game, Ptr<Object_0888C228_1> object, Ptr<Object_08898918_1> clock)) {
    GT_FRAME(0x10u);
    const float result = get_wrapped_difference_2(game, pointer_cast<Object_088FB100>(clock), 0u, object->current_position, object->previous_position);
    object->negative_difference_flag = 0.0f <= result ? 0u : 1u;
}

} // namespace gt::game
