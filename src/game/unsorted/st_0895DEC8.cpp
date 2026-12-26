// Structured rewrites of functions from 0895DEC8 on, in address order (each was a register-style body before; same address, same behaviour).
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
static u32 forward_holders_053(Game &game, u32 a1, u32 mode, u32 source, u32 slot) {
    Frame frame(game, 0x30u);
    if (mode == 2u) {
        const u32 target_holder = frame.at(8u);
        const u32 first_holder = frame.at(4u);
        const u32 second_holder = frame.at(0u);
        func_08969244(game, target_holder, a1);
        func_08A0FD80(game, first_holder, source);
        func_08A0FD80(game, second_holder, source + 4u);
        const u32 object = word(game, target_holder);
        if (object == 0u) gt_core_null_object_check(game);
        call_virtual(game, object, slot, {object, 0u, word(game, first_holder), word(game, second_holder)});
        gt_core_holder_destroy(game, second_holder);
        gt_core_holder_destroy(game, first_holder);
        return gt_core_holder_destroy(game, target_holder);
    }
    if (mode != 3u) return 3u;
    const u32 target_holder = frame.at(0u);
    const u32 first_holder = frame.at(4u);
    const u32 second_holder = frame.at(8u);
    const u32 third_holder = frame.at(0xCu);
    func_08969244(game, target_holder, a1);
    func_089AB370(game, first_holder, source);
    func_08A0FD80(game, second_holder, source + 4u);
    func_08A0FD80(game, third_holder, source + 8u);
    const u32 object = word(game, target_holder);
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, slot, {object, word(game, first_holder), word(game, second_holder), word(game, third_holder)});
    gt_core_holder_destroy(game, third_holder);
    gt_core_holder_destroy(game, second_holder);
    gt_core_holder_destroy(game, first_holder);
    return gt_core_holder_destroy(game, target_holder);
}

// Gear choice for the car of `self` (argument 0): returns the gear to change to, or -1 to keep the current one.
// Argument 1 non-zero takes the gear straight from 0x0895DD80 instead of the shift-point logic.
GT_FUNCTION(0x0895DEC8u, func_0895DEC8, Word, (Game &game, u32 self, u32 automatic)) {
    const u32 keep = 0xFFFFFFFFu;
    Frame frame(game, 0x40u);
    const u32 car = word(game, self + 8u);
    const u32 state = word(game, self + 0xCu);
    const u32 tuned = state + 0x270u;
    const u32 countdown = u8_at(game, car + 0x512u);
    u32 gear = u8_at(game, car + 0x5F8u);

    if (countdown != 0u) {
        gear = (countdown - 1u) & 0xFFu;
        put8(game, car + 0x512u, gear);
        if (func_0895DC6C(game) == 2u && gear == 0u && s8_at(game, car + 0x511u) != 0) {
            put8(game, car + 0x512u, 1u);
        }
        return keep;
    }
    if (s8_at(game, car + 0x510u) != 0) {
        return gear != 0u ? 0u : keep;
    }
    if (func_089557BC(game, self) != 0u) {
        return keep;
    }

    const float speed = float_at(game, car + 0x6C4u);
    const float slow = float_of(0x3E8E38E4u);  // 1 / 3.6
    if (slow < speed && gear == 0u) {
        return 1u;
    }
    const float pedal = float_at(game, car + 0x530u);
    if (0.0f < pedal) {
        if (speed < slow) {
            return gear != 1u ? 1u : keep;
        }
    } else if (speed < -slow && gear != 0u) {
        return 0u;
    }
    if (signed_of(gear) > 0 && signed_of(gear) < signed_of(u8_at(game, tuned + 0x10u))) {
        const float needed = static_cast<float>(signed_of(u16_at(game, state + 0x23Cu) + 0x1F4u)) * float_of(0x3DD67750u);
        if (needed / float_at(game, tuned + 0x80u + gear * 4u) < speed) {
            return gear + 1u;
        }
    }

    const u32 kind = func_0895DC6C(game);
    if (kind == 1u) {
        if (s8_at(game, car + 0x511u) != 0) {
            return keep;
        }
    } else if (kind == 2u) {
        const s32 request = s8_at(game, car + 0x511u);
        if (request > 0 && signed_of(gear) < signed_of(u8_at(game, state + 0x280u))) {
            put8(game, car + 0x512u, 1u);
            return gear + 1u;
        }
        if (request < 0 && signed_of(gear) >= 2) {
            put8(game, car + 0x512u, 1u);
            return gear - 1u;
        }
    }
    if (u8_at(game, car + 0x5F9u) != 1u) {
        return keep;
    }

    if (automatic != 0u) {
        if (gear == 0u) {
            return keep;
        }
        const s32 wanted = signed_of(func_0895DD80(game, self, 0u, speed));
        const s32 top = signed_of(u8_at(game, state + 0x280u));
        const s32 next = wanted < top ? wanted : top;
        return next != signed_of(gear) ? static_cast<u32>(next) : keep;
    }
    if (gear == 0u) {
        return keep;
    }

    s32 upper_value;
    s32 score;
    if (gear == 1u) {
        if (u8_at(game, tuned + 0x10u) == gear) {
            return keep;
        }
        upper_value = signed_of(func_0895DD1C(game, self, 1u));
        score = -20000;
    } else {
        upper_value = 20000;
        if (signed_of(gear) < signed_of(u8_at(game, tuned + 0x10u))) {
            upper_value = signed_of(func_0895DD1C(game, self, gear));
        }
        u32 total = func_0895DCB8(game, self, gear);
        if (pedal < float_of(0x3D4CCCCDu)) total += u8_at(game, 0x08CDE236u) * 100u;
        if (float_of(0x3F4CCCCDu) < float_at(game, car + 0x538u)) total += u8_at(game, 0x08CDE237u) * 100u;
        if (0.25f < pedal) total -= u8_at(game, 0x08CDE235u) * 100u;
        score = signed_of(total);
    }

    // The type byte at tuned + 0 says which of the four slots are checked: the first pair, the second or both.
    bool check_first_pair = false;
    bool check_second_pair = false;
    const u32 type = u8_at(game, tuned);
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

    const s32 boundary = s16_at(game, car + 0x58Eu);
    if (boundary < score) {
        const u32 previous = u8_at(game, car + 0x5F8u) - 1u;
        if (u8_at(game, tuned + 2u) != 1u || func_0895BBB4(game, tuned) == 0u ||
            float_at(game, car + 0x53Cu) <= float_of(0x3F4CCCCDu)) {
            return previous;
        }
        const u32 wanted = func_0895DD80(game, self, 0u, float_at(game, car + 0x6C4u));
        return signed_of(wanted) < signed_of(previous) ? wanted : keep;
    }
    if (upper_value >= boundary) {
        return keep;
    }

    const u32 next_gear = u8_at(game, car + 0x5F8u) + 1u;
    for (u32 slot = 0u; slot != 4u; ++slot) {
        const bool checked = slot < 2u ? check_first_pair : check_second_pair;
        if (!checked) continue;
        const u32 sample = func_08955300(game, self, slot);
        if (float_at(game, sample + 0x54u) == 0.0f) {
            return keep;
        }
        const u32 entry = func_0894268C(game, state, slot, u8_at(game, sample + 0xE9u));
        if (float_at(game, sample + 0x3Cu) < float_at(game, entry + 0x164u) * float_at(game, sample + 0x38u)) {
            return keep;
        }
    }
    return next_gear;
}

// Destructor of an object holding two shared pointers (+0 and +8): detaches each one (0x08B34888, 0x08B34B24 on a member
// of the pointee), clears it and releases its block; the very last destroy is a tail call.
GT_FUNCTION(0x0896275Cu, func_0896275C, Void, (Game &game, u32 self)) {
    u32 last_block = 0u;
    u32 destroy = 0u;
    {
        Frame frame(game, 0x10u);
        if (word(game, self) != 0u) {
            func_08B34888(game, word(game, self) + 0x6Cu);
            const u32 object = word(game, self);
            const u32 block = word(game, self + 4u);
            put(game, self, 0u);
            put(game, self + 4u, 0u);
            func_08B34B24(game, object + 0x6Cu);
            release_block(game, block);
        }
        if (word(game, self + 8u) == 0u) return;
        func_08B34888(game, word(game, self + 8u) + 0x40u);
        const u32 object = word(game, self + 8u);
        const u32 block = word(game, self + 0xCu);
        put(game, self + 8u, 0u);
        put(game, self + 0xCu, 0u);
        func_08B34B24(game, object + 0x40u);
        if (block == 0u || !count_down(game, block + 4u)) return;
        call_virtual(game, block, 8u, {block});
        if (!count_down(game, block + 8u)) return;
        const u32 table = word(game, block);
        destroy = word(game, table + 0xCu);
        last_block = block;
    }
    call_address(game, destroy, {last_block});
}

// When argument 1 is positive, stores at +0x18 of the manager the answer of virtual +0x3C of the object at *argument 2;
// puts the value +0x18 had on entry, as an integer object, into the holder at argument 0.
GT_FUNCTION(0x0896444Cu, func_0896444C, Word, (Game &game, u32 holder, s32 count, u32 reference)) {
    Frame frame(game, 0x30u);
    const u32 manager = word(game, 0x08CFFAACu);
    const u32 previous = word(game, manager + 0x18u);
    if (count > 0) {
        const u32 object = word(game, reference);
        if (object == 0u) gt_core_null_object_check(game);
        put(game, manager + 0x18u, call_virtual(game, object, 0x3Cu, {object}).v0);
    }
    const u32 result = frame.at(0u);
    adhoc_new_integer_object(game, result, previous);
    if (holder != result) gt_core_holder_reset(game, holder, word(game, result));
    return gt_core_holder_destroy(game, result);
}

// Accessor of the flag byte at 0x08CF38F0: operation 0 puts it (0 / 1) into the holder at argument 0, operation 1 sets it
// from virtual +0x3C of the object at *argument 2; other operations only answer 1.
GT_FUNCTION(0x089644E4u, func_089644E4, Word, (Game &game, u32 holder, u32 operation, u32 reference)) {
    Frame frame(game, 0x20u);
    if (operation == 0u) {
        const u32 result = frame.at(0u);
        adhoc_new_integer_object(game, result, u8_at(game, 0x08CF38F0u) != 0u ? 1u : 0u);
        if (holder != result) gt_core_holder_reset(game, holder, word(game, result));
        return gt_core_holder_destroy(game, result);
    }
    if (operation != 1u) {
        return 1u;
    }
    const u32 object = word(game, reference);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 flag = call_virtual(game, object, 0x3Cu, {object}).v0 != 0u ? 1u : 0u;
    put8(game, 0x08CF38F0u, flag);
    return flag;
}

// If 0x08966174 accepts the object, writes arguments 1-4 (negatives as 0) into the four halfwords at +0x28 of its data
// block (+0x80) and sets bit 2 of the flags at +0xE4 for each one that changes.
GT_FUNCTION(0x089668D8u, func_089668D8, Word, (Game &game, u32 self, s32 first, s32 second, s32 third, s32 fourth)) {
    u32 returned = 0u;
    Frame frame(game, 0x20u);
    if ((returned = func_08966174(game, self)) == 0u) return returned;
    const s32 values[4] = {first > 0 ? first : 0, second > 0 ? second : 0, third > 0 ? third : 0,
                           fourth > 0 ? fourth : 0};
    u32 data = word(game, self + 0x80u);
    u32 result = 0u;
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 field = data + 0x28u + i * 2u;
        const s32 current = s16_at(game, field);
        result = static_cast<u32>(current);
        if (values[i] == current) continue;
        put16(game, field, static_cast<u32>(values[i]));
        result = word(game, self + 0xE4u) | 4u;
        if (i < 3u) data = word(game, self + 0x80u);
        put(game, self + 0xE4u, result);
    }
    return result;
}

// Script method: argument 2 is the value count (2 or 3), argument 3 the values; calls virtual +0x1C0 of the target object
// with them. Any other count answers 3.
GT_FUNCTION(0x08969500u, MWidget_insertActor, Word, (Game &game, u32, u32 a1, u32 mode, u32 source)) {
    return forward_holders_053(game, a1, mode, source, 0x1C0u);
}

// Script method: argument 2 is the value count (2 or 3), argument 3 the values; calls virtual +0x1CC of the target object
// with them. Any other count answers 3.
GT_FUNCTION(0x08969880u, MWidget_replaceActor, Word, (Game &game, u32, u32 a1, u32 mode, u32 source)) {
    return forward_holders_053(game, a1, mode, source, 0x1CCu);
}

} // namespace gt::game
