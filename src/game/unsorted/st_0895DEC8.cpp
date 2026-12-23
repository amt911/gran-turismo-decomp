// Structured rewrites of functions from 0895DEC8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0895DEC8 {

using namespace gt::game::structured;

namespace {

// Common body of 0x08969500 and 0x08969880: mode 2 builds three holders from the two words at argument 3, mode 3 four
// holders from three words, and hands their contents to the virtual at `slot` of the first object.
static void forward_holders_053(Runtime &rt, AllegrexContext &ctx, u32 slot) {
    const u32 mode = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (mode == 2u) {
        const u32 target_holder = frame.at(8u);
        const u32 first_holder = frame.at(4u);
        const u32 second_holder = frame.at(0u);
        give(ctx, 2u);
        call(rt, ctx, 0x08969244u, {target_holder});
        call(rt, ctx, 0x08A0FD80u, {first_holder, source});
        call(rt, ctx, 0x08A0FD80u, {second_holder, source + 4u});
        const u32 object = word(rt, target_holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2880u});
        call_virtual(rt, ctx, object, slot, {object, 0u, word(rt, first_holder), word(rt, second_holder)});
        call(rt, ctx, guest::holder_destroy, {second_holder});
        call(rt, ctx, guest::holder_destroy, {first_holder});
        call(rt, ctx, guest::holder_destroy, {target_holder});
        return;
    }
    give(ctx, 3u);
    if (mode != 3u) return;
    const u32 target_holder = frame.at(0u);
    const u32 first_holder = frame.at(4u);
    const u32 second_holder = frame.at(8u);
    const u32 third_holder = frame.at(0xCu);
    call(rt, ctx, 0x08969244u, {target_holder});
    call(rt, ctx, 0x089AB370u, {first_holder, source});
    call(rt, ctx, 0x08A0FD80u, {second_holder, source + 4u});
    call(rt, ctx, 0x08A0FD80u, {third_holder, source + 8u});
    const u32 object = word(rt, target_holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2880u});
    call_virtual(rt, ctx, object, slot,
                 {object, word(rt, first_holder), word(rt, second_holder), word(rt, third_holder)});
    call(rt, ctx, guest::holder_destroy, {third_holder});
    call(rt, ctx, guest::holder_destroy, {second_holder});
    call(rt, ctx, guest::holder_destroy, {first_holder});
    call(rt, ctx, guest::holder_destroy, {target_holder});
}

} // namespace

// Gear choice for the car of `self` (argument 0): returns the gear to change to, or -1 to keep the current one.
// Argument 1 non-zero takes the gear straight from 0x0895DD80 instead of the shift-point logic.
void func_0895DEC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 automatic = argument(ctx, 1);
    const u32 keep = 0xFFFFFFFFu;
    GuestFrame frame(ctx, 0x40u);
    const u32 car = word(rt, self + 8u);
    const u32 state = word(rt, self + 0xCu);
    const u32 tuned = state + 0x270u;
    const u32 countdown = u8_at(rt, car + 0x512u);
    u32 gear = u8_at(rt, car + 0x5F8u);

    if (countdown != 0u) {
        gear = (countdown - 1u) & 0xFFu;
        put8(rt, car + 0x512u, gear);
        if (call(rt, ctx, 0x0895DC6Cu, {car}) == 2u && gear == 0u && s8_at(rt, car + 0x511u) != 0) {
            put8(rt, car + 0x512u, 1u);
        }
        give(ctx, keep);
        return;
    }
    if (s8_at(rt, car + 0x510u) != 0) {
        give(ctx, gear != 0u ? 0u : keep);
        return;
    }
    if (call(rt, ctx, 0x089557BCu, {self}) != 0u) {
        give(ctx, keep);
        return;
    }

    const float speed = float_at(rt, car + 0x6C4u);
    const float slow = float_of(0x3E8E38E4u);  // 1 / 3.6
    if (slow < speed && gear == 0u) {
        give(ctx, 1u);
        return;
    }
    const float pedal = float_at(rt, car + 0x530u);
    if (0.0f < pedal) {
        if (speed < slow) {
            give(ctx, gear != 1u ? 1u : keep);
            return;
        }
    } else if (speed < -slow && gear != 0u) {
        give(ctx, 0u);
        return;
    }
    if (signed_of(gear) > 0 && signed_of(gear) < signed_of(u8_at(rt, tuned + 0x10u))) {
        const float needed = static_cast<float>(signed_of(u16_at(rt, state + 0x23Cu) + 0x1F4u)) * float_of(0x3DD67750u);
        if (needed / float_at(rt, tuned + 0x80u + gear * 4u) < speed) {
            give(ctx, gear + 1u);
            return;
        }
    }

    const u32 kind = call(rt, ctx, 0x0895DC6Cu, {car});
    if (kind == 1u) {
        if (s8_at(rt, car + 0x511u) != 0) {
            give(ctx, keep);
            return;
        }
    } else if (kind == 2u) {
        const s32 request = s8_at(rt, car + 0x511u);
        if (request > 0 && signed_of(gear) < signed_of(u8_at(rt, state + 0x280u))) {
            put8(rt, car + 0x512u, 1u);
            give(ctx, gear + 1u);
            return;
        }
        if (request < 0 && signed_of(gear) >= 2) {
            put8(rt, car + 0x512u, 1u);
            give(ctx, gear - 1u);
            return;
        }
    }
    if (u8_at(rt, car + 0x5F9u) != 1u) {
        give(ctx, keep);
        return;
    }

    if (automatic != 0u) {
        if (gear == 0u) {
            give(ctx, keep);
            return;
        }
        const s32 wanted = signed_of(call(rt, ctx, 0x0895DD80u, {self, 0u}, {speed}));
        const s32 top = signed_of(u8_at(rt, state + 0x280u));
        const s32 next = wanted < top ? wanted : top;
        give(ctx, next != signed_of(gear) ? static_cast<u32>(next) : keep);
        return;
    }
    if (gear == 0u) {
        give(ctx, keep);
        return;
    }

    s32 upper_value;
    s32 score;
    if (gear == 1u) {
        if (u8_at(rt, tuned + 0x10u) == gear) {
            give(ctx, keep);
            return;
        }
        upper_value = signed_of(call(rt, ctx, 0x0895DD1Cu, {self, 1u}));
        score = -20000;
    } else {
        upper_value = 20000;
        if (signed_of(gear) < signed_of(u8_at(rt, tuned + 0x10u))) {
            upper_value = signed_of(call(rt, ctx, 0x0895DD1Cu, {self, gear}));
        }
        u32 total = call(rt, ctx, 0x0895DCB8u, {self, gear});
        if (pedal < float_of(0x3D4CCCCDu)) total += u8_at(rt, 0x08CDE236u) * 100u;
        if (float_of(0x3F4CCCCDu) < float_at(rt, car + 0x538u)) total += u8_at(rt, 0x08CDE237u) * 100u;
        if (0.25f < pedal) total -= u8_at(rt, 0x08CDE235u) * 100u;
        score = signed_of(total);
    }

    // The type byte at tuned + 0 says which of the four slots are checked: the first pair, the second or both.
    bool check_first_pair = false;
    bool check_second_pair = false;
    const u32 type = u8_at(rt, tuned);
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

    const s32 boundary = s16_at(rt, car + 0x58Eu);
    if (boundary < score) {
        const u32 previous = u8_at(rt, car + 0x5F8u) - 1u;
        if (u8_at(rt, tuned + 2u) != 1u || call(rt, ctx, 0x0895BBB4u, {tuned, static_cast<u32>(score)}) == 0u ||
            float_at(rt, car + 0x53Cu) <= float_of(0x3F4CCCCDu)) {
            give(ctx, previous);
            return;
        }
        const u32 wanted = call(rt, ctx, 0x0895DD80u, {self, 0u}, {float_at(rt, car + 0x6C4u)});
        give(ctx, signed_of(wanted) < signed_of(previous) ? wanted : keep);
        return;
    }
    if (upper_value >= boundary) {
        give(ctx, keep);
        return;
    }

    const u32 next_gear = u8_at(rt, car + 0x5F8u) + 1u;
    for (u32 slot = 0u; slot != 4u; ++slot) {
        const bool checked = slot < 2u ? check_first_pair : check_second_pair;
        if (!checked) continue;
        const u32 sample = call(rt, ctx, 0x08955300u, {self, slot});
        if (float_at(rt, sample + 0x54u) == 0.0f) {
            give(ctx, keep);
            return;
        }
        const u32 entry = call(rt, ctx, 0x0894268Cu, {state, slot, u8_at(rt, sample + 0xE9u)});
        if (float_at(rt, sample + 0x3Cu) < float_at(rt, entry + 0x164u) * float_at(rt, sample + 0x38u)) {
            give(ctx, keep);
            return;
        }
    }
    give(ctx, next_gear);
}

// Calls 0x08B49D7C with f13 * f12 and writes six floats through arguments 0-5: two values scaled by f16 and f15 over f14,
// their doubles, and the constants 0.3 and 0.7.
void func_0895EE04(Runtime &rt, AllegrexContext &ctx) {
    const u32 first_out = argument(ctx, 0);
    const u32 second_out = argument(ctx, 1);
    const u32 first_double_out = argument(ctx, 2);
    const u32 second_double_out = argument(ctx, 3);
    const u32 low_out = argument(ctx, 4);
    const u32 high_out = argument(ctx, 5);
    const float divisor = float_argument(ctx, 2);
    const float first_factor = float_argument(ctx, 3);
    const float second_factor = float_argument(ctx, 4);
    const float input = psp_mul(float_argument(ctx, 1), float_argument(ctx, 0));
    GuestFrame frame(ctx, 0x30u);
    const float result = call_float(rt, ctx, 0x08B49D7Cu, {}, {input});
    const float doubled = result + result;
    const float low = float_of(0x3E99999Au);
    const float inverse = low / divisor;
    const float two = float_of(0x3FFFFFFFu);
    const float second_scaled = psp_mul(doubled, second_factor);
    const float first_scaled = psp_mul(doubled, first_factor);
    const float second = psp_mul(inverse, second_scaled / divisor);
    const float first = psp_mul(first_scaled / divisor, inverse);
    put_float(rt, first_out, first);
    put_float(rt, second_out, second);
    put_float(rt, first_double_out, psp_mul(float_at(rt, first_out), two));
    put_float(rt, second_double_out, psp_mul(float_at(rt, second_out), two));
    put_float(rt, low_out, low);
    put_float(rt, high_out, float_of(0x3F333333u));
}

// Destructor of an object holding two shared pointers (+0 and +8): detaches each one (0x08B34888, 0x08B34B24 on a member
// of the pointee), clears it and releases its block; the very last destroy is a tail call.
void func_0896275C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 last_block = 0u;
    u32 destroy = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        if (word(rt, self) != 0u) {
            call(rt, ctx, 0x08B34888u, {word(rt, self) + 0x6Cu});
            const u32 object = word(rt, self);
            const u32 block = word(rt, self + 4u);
            put(rt, self, 0u);
            put(rt, self + 4u, 0u);
            call(rt, ctx, 0x08B34B24u, {object + 0x6Cu});
            release_block(rt, ctx, block);
        }
        if (word(rt, self + 8u) == 0u) return;
        call(rt, ctx, 0x08B34888u, {word(rt, self + 8u) + 0x40u});
        const u32 object = word(rt, self + 8u);
        const u32 block = word(rt, self + 0xCu);
        put(rt, self + 8u, 0u);
        put(rt, self + 0xCu, 0u);
        call(rt, ctx, 0x08B34B24u, {object + 0x40u});
        if (block == 0u || !count_down(rt, ctx, block + 4u)) return;
        call_virtual(rt, ctx, block, 8u, {block});
        if (!count_down(rt, ctx, block + 8u)) return;
        const u32 table = word(rt, block);
        give(ctx, table);
        destroy = word(rt, table + 0xCu);
        last_block = block;
    }
    tail_call(ctx, destroy, {last_block});
}

// When argument 1 is positive, stores at +0x18 of the manager the answer of virtual +0x3C of the object at *argument 2;
// puts the value +0x18 had on entry, as an integer object, into the holder at argument 0.
void func_0896444C(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 reference = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 manager = word(rt, 0x08CFFAACu);
    const u32 previous = word(rt, manager + 0x18u);
    if (count > 0) {
        const u32 object = word(rt, reference);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA230Cu});
        put(rt, manager + 0x18u, call_virtual(rt, ctx, object, 0x3Cu, {object}));
    }
    const u32 result = frame.at(0u);
    call(rt, ctx, guest::new_integer_object, {result, previous});
    if (holder != result) call(rt, ctx, guest::holder_reset, {holder, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
}

// Accessor of the flag byte at 0x08CF38F0: operation 0 puts it (0 / 1) into the holder at argument 0, operation 1 sets it
// from virtual +0x3C of the object at *argument 2; other operations only answer 1.
void func_089644E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 operation = argument(ctx, 1);
    const u32 reference = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    if (operation == 0u) {
        const u32 result = frame.at(0u);
        call(rt, ctx, guest::new_integer_object, {result, u8_at(rt, 0x08CF38F0u) != 0u ? 1u : 0u});
        if (holder != result) call(rt, ctx, guest::holder_reset, {holder, word(rt, result)});
        call(rt, ctx, guest::holder_destroy, {result});
        return;
    }
    if (operation != 1u) {
        give(ctx, 1u);
        return;
    }
    const u32 object = word(rt, reference);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA230Cu});
    const u32 flag = call_virtual(rt, ctx, object, 0x3Cu, {object}) != 0u ? 1u : 0u;
    put8(rt, 0x08CF38F0u, flag);
    give(ctx, flag);
}

// If 0x08966174 accepts the object, writes arguments 1-4 (negatives as 0) into the four halfwords at +0x28 of its data
// block (+0x80) and sets bit 2 of the flags at +0xE4 for each one that changes.
void func_089668D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const s32 first = signed_of(argument(ctx, 1));
    const s32 second = signed_of(argument(ctx, 2));
    const s32 third = signed_of(argument(ctx, 3));
    const s32 fourth = signed_of(argument(ctx, 4));
    GuestFrame frame(ctx, 0x20u);
    if (call(rt, ctx, 0x08966174u, {self}) == 0u) return;
    const s32 values[4] = {first > 0 ? first : 0, second > 0 ? second : 0, third > 0 ? third : 0,
                           fourth > 0 ? fourth : 0};
    u32 data = word(rt, self + 0x80u);
    u32 result = 0u;
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 field = data + 0x28u + i * 2u;
        const s32 current = s16_at(rt, field);
        result = static_cast<u32>(current);
        if (values[i] == current) continue;
        put16(rt, field, static_cast<u32>(values[i]));
        result = word(rt, self + 0xE4u) | 4u;
        if (i < 3u) data = word(rt, self + 0x80u);
        put(rt, self + 0xE4u, result);
    }
    give(ctx, result);
}

// Script method: argument 2 is the value count (2 or 3), argument 3 the values; calls virtual +0x1C0 of the target object
// with them. Any other count answers 3.
void func_08969500(Runtime &rt, AllegrexContext &ctx) {
    forward_holders_053(rt, ctx, 0x1C0u);
}

// Script method: argument 2 is the value count (2 or 3), argument 3 the values; calls virtual +0x1CC of the target object
// with them. Any other count answers 3.
void func_08969880(Runtime &rt, AllegrexContext &ctx) {
    forward_holders_053(rt, ctx, 0x1CCu);
}

} // namespace st_0895DEC8
} // namespace gt::game

GT_DECOMP(0x0895DEC8u, gt::game::st_0895DEC8::func_0895DEC8, gt::ReturnKind::Word);
GT_DECOMP(0x0895EE04u, gt::game::st_0895DEC8::func_0895EE04, gt::ReturnKind::Word);
GT_DECOMP(0x0896275Cu, gt::game::st_0895DEC8::func_0896275C, gt::ReturnKind::Void);
GT_DECOMP(0x0896444Cu, gt::game::st_0895DEC8::func_0896444C, gt::ReturnKind::Word);
GT_DECOMP(0x089644E4u, gt::game::st_0895DEC8::func_089644E4, gt::ReturnKind::Word);
GT_DECOMP(0x089668D8u, gt::game::st_0895DEC8::func_089668D8, gt::ReturnKind::Word);
GT_DECOMP(0x08969500u, gt::game::st_0895DEC8::func_08969500, gt::ReturnKind::Word);
GT_DECOMP(0x08969880u, gt::game::st_0895DEC8::func_08969880, gt::ReturnKind::Word);
