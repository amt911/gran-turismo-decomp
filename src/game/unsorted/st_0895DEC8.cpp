// Structured rewrites of functions from 0895DEC8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF3.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/0895.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Common body of 0x08969500 and 0x08969880: mode 2 builds three holders from the two words at argument 3, mode 3 four
// holders from three words, and hands their contents to the virtual at `slot` of the first object.
static u32 forward_holders_053(Game &game, u32 target_source, u32 mode, u32 source, u32 slot) {
    GT_FRAME(0x30u);
    if (mode == 2u) {
        GT_LOCAL(u32, target_holder, 8u);
        GT_LOCAL(u32, first_holder, 4u);
        GT_LOCAL(u32, second_holder, 0u);
        mWidget_holder_from(game, address_of(target_holder), target_source);
        mActor_holder_from_2(game, address_of(first_holder), source);
        mActor_holder_from_2(game, address_of(second_holder), source + 4u);
        const u32 object = target_holder;
        if (object == 0u) gt_core_null_object_check(game);
        call_virtual(game, object, slot, {object, 0u, first_holder, second_holder});
        gt_core_holder_destroy(game, &second_holder);
        gt_core_holder_destroy(game, &first_holder);
        return gt_core_holder_destroy(game, &target_holder);
    }
    if (mode != 3u) return 3u;
    GT_LOCAL(u32, target_holder, 0u);
    GT_LOCAL(u32, first_holder, 4u);
    GT_LOCAL(u32, second_holder, 8u);
    GT_LOCAL(u32, third_holder, 0xCu);
    mWidget_holder_from(game, address_of(target_holder), target_source);
    mRenderContext_holder_from(game, &first_holder, source);
    mActor_holder_from_2(game, address_of(second_holder), source + 4u);
    mActor_holder_from_2(game, address_of(third_holder), source + 8u);
    const u32 object = target_holder;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, slot, {object, first_holder, second_holder, third_holder});
    gt_core_holder_destroy(game, &third_holder);
    gt_core_holder_destroy(game, &second_holder);
    gt_core_holder_destroy(game, &first_holder);
    return gt_core_holder_destroy(game, &target_holder);
}

// Gear choice for the car of `self` (argument 0): returns the gear to change to, or -1 to keep the current one.
// Argument 1 non-zero takes the gear straight from 0x0895DD80 instead of the shift-point logic.
GT_FUNCTION(0x0895DEC8u, choose_gear, Word, (Game &game, Ptr<Car> self, u32 automatic)) {
    const u32 keep = 0xFFFFFFFFu;
    GT_FRAME(0x40u);
    const Ptr<CarState> car = self->state;
    const Ptr<CarRecord> state = self->record;
    const Ptr<Object_0893EB08> tuned = address_of(state->vehicle_state);
    const u32 countdown = car->f512;
    u32 gear = car->gear;

    if (countdown != 0u) {
        gear = (countdown - 1u) & 0xFFu;
        car->f512 = gear;
        if (func_0895DC6C(game) == 2u && gear == 0u && car->rearm_flag != 0) {
            car->f512 = 1u;
        }
        return keep;
    }
    if (car->drive_direction != 0) {
        return gear != 0u ? 0u : keep;
    }
    if (func_089557BC(game, self) != 0u) {
        return keep;
    }

    const float speed = car->speed;
    const float slow = float_of(0x3E8E38E4u);  // 1 / 3.6
    if (slow < speed && gear == 0u) {
        return 1u;
    }
    const float pedal = car->throttle;
    if (0.0f < pedal) {
        if (speed < slow) {
            return gear != 1u ? 1u : keep;
        }
    } else if (speed < -slow && gear != 0u) {
        return 0u;
    }
    if (signed_of(gear) > 0 && signed_of(gear) < signed_of(tuned->gear_count)) {
        const float needed = static_cast<float>(signed_of(state->engine.limit + 0x1F4u)) * float_of(0x3DD67750u);
        if (needed / tuned->gear_speeds[gear] < speed) {
            return gear + 1u;
        }
    }

    const u32 kind = func_0895DC6C(game);
    if (kind == 1u) {
        if (car->rearm_flag != 0) {
            return keep;
        }
    } else if (kind == 2u) {
        const s32 request = car->rearm_flag;
        if (request > 0 && signed_of(gear) < signed_of(state->vehicle_state.gear_count)) {
            car->f512 = 1u;
            return gear + 1u;
        }
        if (request < 0 && signed_of(gear) >= 2) {
            car->f512 = 1u;
            return gear - 1u;
        }
    }
    if (car->f5F9 != 1u) {
        return keep;
    }

    if (automatic != 0u) {
        if (gear == 0u) {
            return keep;
        }
        const s32 wanted = signed_of(get_gear_for_engine_speed(game, self, 0u, speed));
        const s32 top = signed_of(state->vehicle_state.gear_count);
        const s32 next = wanted < top ? wanted : top;
        return next != signed_of(gear) ? static_cast<u32>(next) : keep;
    }
    if (gear == 0u) {
        return keep;
    }

    s32 upper_value;
    s32 score;
    if (gear == 1u) {
        if (tuned->gear_count == gear) {
            return keep;
        }
        upper_value = signed_of(get_scaled_gear_value_a(game, self, 1u));
        score = -20000;
    } else {
        upper_value = 20000;
        if (signed_of(gear) < signed_of(tuned->gear_count)) {
            upper_value = signed_of(get_scaled_gear_value_a(game, self, gear));
        }
        u32 total = get_scaled_entry_halfword(game, self, gear);
        if (pedal < float_of(0x3D4CCCCDu)) total += g_gear_low_pedal_bonus * 100u;
        if (float_of(0x3F4CCCCDu) < car->brake) total += g_gear_high_brake_bonus * 100u;
        if (0.25f < pedal) total -= g_gear_high_pedal_penalty * 100u;
        score = signed_of(total);
    }

    // The type byte at tuned + 0 says which of the four slots are checked: the first pair, the second or both.
    bool check_first_pair = false;
    bool check_second_pair = false;
    const u32 type = tuned->drivetrain_type;
    if (type < 0xCu) {
        const u32 type_bit = 1u << type;
        if ((type_bit & 0xA06u) != 0u) {
            check_first_pair = true;
        } else if ((type_bit & 0x508u) != 0u) {
            check_first_pair = true;
            check_second_pair = true;
        } else if ((type_bit & 0xF1u) != 0u) {
            check_second_pair = true;
        }
    }

    const s32 boundary = car->rpm_limit;
    if (boundary < score) {
        const u32 previous = car->gear - 1u;
        if (tuned->driven_axle != 1u || func_0895BBB4(game, tuned) == 0u ||
            car->brake_input <= float_of(0x3F4CCCCDu)) {
            return previous;
        }
        const u32 wanted = get_gear_for_engine_speed(game, self, 0u, car->speed);
        return signed_of(wanted) < signed_of(previous) ? wanted : keep;
    }
    if (upper_value >= boundary) {
        return keep;
    }

    const u32 next_gear = car->gear + 1u;
    for (u32 slot = 0u; slot != 4u; ++slot) {
        const bool checked = slot < 2u ? check_first_pair : check_second_pair;
        if (!checked) continue;
        const Ptr<Object_0895DEC8_sample> sample = get_indexed_state_member(game, self, slot);
        if (sample->f54 == 0.0f) {
            return keep;
        }
        const Ptr<Object_0895DEC8_entry> entry = get_slot_by_row_and_column(game, state, slot, sample->column);
        if (sample->f3C < entry->f164 * sample->f38) {
            return keep;
        }
    }
    return next_gear;
}

// Destructor of an object holding two shared pointers (+0 and +8): detaches each one (0x08B34888, 0x08B34B24 on a member
// of the pointee), clears it and releases its block; the very last destroy is a tail call.
GT_FUNCTION(0x0896275Cu, destroy_two_shared_pointer_members, Void, (Game &game, Ptr<Object_088D8B20_1> self)) {
    Ptr<Object_088D8B20_previous> last_block = 0u;
    u32 destroy = 0u;
    {
        GT_FRAME(0x10u);
        if (self->f0 != 0u) {
            RecursiveLock_acquire(game, address_of(self->f0->f6C));
            const Ptr<Object_08863348_first_data> object = self->f0;
            const Ptr<Object_088D8B20_previous> block = self->first_previous.previous;
            self->f0 = 0u;
            self->first_previous.previous = 0u;
            RecursiveLock_release(game, address_of(object->f6C));
            release_block(game, block);
        }
        if (self->middle == 0u) return;
        RecursiveLock_acquire(game, address_of(self->middle->f40));
        const Ptr<Object_088D8B20_middle> object = self->middle;
        const Ptr<Object_088D8B20_previous> block = self->second_previous.previous;
        self->middle = 0u;
        self->second_previous.previous = 0u;
        RecursiveLock_release(game, address_of(object->f40));
        if (block == 0u || !count_down(game, block + 4u)) return;
        call_virtual(game, block, 8u, {block});
        if (!count_down(game, block + 8u)) return;
        const Ptr<Object_0896275C_table> table = block->table;
        destroy = table->destroy;
        last_block = block;
    }
    call_address(game, destroy, {last_block});
}

// When argument 1 is positive, stores at +0x18 of the manager the answer of virtual +0x3C of the object at *argument 2;
// puts the value +0x18 had on entry, as an integer object, into the holder at argument 0.
GT_FUNCTION(0x0896444Cu, exchange_manager_value, Word, (Game &game, u32 holder, s32 count, Ptr<Object_0896444C_2> reference)) {
    GT_FRAME(0x30u);
    const Ptr<Object_0896444C_manager> manager = g_global_manager;
    const u32 previous = manager->f18;
    if (count > 0) {
        const u32 object = reference->f0;
        if (object == 0u) gt_core_null_object_check(game);
        manager->f18 = call_virtual(game, object, 0x3Cu, {object}).v0;
    }
    GT_LOCAL(u32, result, 0u);
    adhoc_new_integer_object(game, address_of(result), previous);
    if (holder != address_of(result)) gt_core_holder_reset(game, holder, result);
    return gt_core_holder_destroy(game, &result);
}

// Accessor of the flag byte at 0x08CF38F0: operation 0 puts it (0 / 1) into the holder at argument 0, operation 1 sets it
// from virtual +0x3C of the object at *argument 2; other operations only answer 1.
GT_FUNCTION(0x089644E4u, access_global_flag, Word, (Game &game, u32 holder, u32 operation, Ptr<Object_089644E4_2> reference)) {
    GT_FRAME(0x20u);
    if (operation == 0u) {
        GT_LOCAL(u32, result, 0u);
        adhoc_new_integer_object(game, address_of(result), g_global_flag != 0u ? 1u : 0u);
        if (holder != address_of(result)) gt_core_holder_reset(game, holder, result);
        return gt_core_holder_destroy(game, &result);
    }
    if (operation != 1u) {
        return 1u;
    }
    const u32 object = reference->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 flag = call_virtual(game, object, 0x3Cu, {object}).v0 != 0u ? 1u : 0u;
    g_global_flag = flag;
    return flag;
}

// If 0x08966174 accepts the object, writes arguments 1-4 (negatives as 0) into the four halfwords at +0x28 of its data
// block (+0x80) and sets bit 2 of the flags at +0xE4 for each one that changes.
GT_FUNCTION(0x089668D8u, set_padding, Word, (Game &game, Ptr<Object_08808D54> self, s32 first, s32 second, s32 third, s32 fourth)) {
    u32 returned = 0u;
    GT_FRAME(0x20u);
    if ((returned = mWidget_get_packing(game, pointer_cast<Object_08965BE0>(self))) == 0u) return returned;
    const s32 values[4] = {first > 0 ? first : 0, second > 0 ? second : 0, third > 0 ? third : 0,
                           fourth > 0 ? fourth : 0};
    Ptr<Object_0896B0E4_result> data = self->pack_options;
    Ptr<Object_0896B0E4_result> result = 0u;
    for (u32 i = 0u; i < 4u; ++i) {
        const Ptr<s16> field = address_of(data->padding[i]);
        const s32 current = *field;
        result = static_cast<u32>(current);
        if (values[i] == current) continue;
        *field = static_cast<u32>(values[i]);
        result = self->layout_flags | 4u;
        if (i < 3u) data = self->pack_options;
        self->layout_flags = result;
    }
    return result;
}

// Script method: argument 2 is the value count (2 or 3), argument 3 the values; calls virtual +0x1C0 of the target object
// with them. Any other count answers 3.
GT_FUNCTION(0x08969500u, MWidget_insertActor, Word, (Game &game, u32, u32 target, u32 mode, Ptr<Object_08969500_3> source)) {
    return forward_holders_053(game, target, mode, source, 0x1C0u);
}

// Script method: argument 2 is the value count (2 or 3), argument 3 the values; calls virtual +0x1CC of the target object
// with them. Any other count answers 3.
GT_FUNCTION(0x08969880u, MWidget_replaceActor, Word, (Game &game, u32, u32 target, u32 mode, Ptr<Object_08969500_3> source)) {
    return forward_holders_053(game, target, mode, source, 0x1CCu);
}

} // namespace gt::game
