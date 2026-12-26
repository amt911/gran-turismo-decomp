// Functions from 0898C000 on, in address order.
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Init of the object at a0: 0x0896BDF8 on it, vtable 0x08CBC030 at +0 and 0x08CBC26C at +0x38, 0x08984824 on +0xF0 and
// 0x089CC6C0 on +0x1E0, then +0x1F4 = 0x08D74FDC, zeroes at +0x1E4, +0x1EC, +0x1F0 (words) and +0x1E8..+0x1EB (bytes).
// Last, 0x0896A9C4 runs on the object with a1 = a2 = 0, a3 = &256.0f and a4 = &24.0f (both in the frame); its v0 is returned.
GT_FUNCTION(0x0898D484u, func_0898D484, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    func_0896BDF8(game, self);
    put(game, self, 0x08CBC030u);
    put(game, self + 0x38u, 0x08CBC26Cu);
    func_08984824(game, self + 0xF0u);
    func_089CC6C0(game, self + 0x1E0u);
    put(game, self + 0x1F4u, 0x08D74FD0u + 0xCu);
    put(game, self + 0x1E4u, 0u);
    put8(game, self + 0x1E8u, 0u);
    put8(game, self + 0x1E9u, 0u);
    put8(game, self + 0x1EAu, 0u);
    put8(game, self + 0x1EBu, 0u);
    put(game, self + 0x1ECu, 0u);
    put(game, self + 0x1F0u, 0u);
    put_float(game, frame.at(4u), 256.0f);
    put_float(game, frame.at(0u), 24.0f);
    func_0896A9C4(game, self, 0u, 0u, frame.at(4u), frame.at(0u));
}

GT_FUNCTION(0x0898D52Cu, func_0898D52C, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 512u, 4u);
    (void)func_0898D484(game, object);
    put(game, frame.at(0u), object);
    (void)func_08969190(game, frame.at(4u), frame.at(0u));
    if (out != frame.at(4u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(4u)));
    gt_core_holder_destroy(game, frame.at(4u));
}

GT_FUNCTION(0x0898D810u, func_0898D810, Word, (Game &game)) {
    return word(game, 0x08CF4370u);
}

GT_FUNCTION(0x0898D81Cu, func_0898D81C, Word, (Game &game)) {
    return func_0898D810(game);
}

GT_FUNCTION(0x0898D824u, func_0898D824, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF4370u, answer);
    return result;
}

GT_FUNCTION(0x0898D848u, func_0898D848, Word, (Game &game)) {
    put(game, 0x08CF4370u, 0u);
    return ((0x08CF4370u + 0x8000u) & 0xFFFF0000u);
}

// 0x0898D854: available = word(a0+0x4A8) - word(a0+0x4BC) - word(a0+0x4AC); not positive returns 0. Otherwise the
// cursor at +0x4BC advances by a1 when a1 is below that, or to the end otherwise, the flag byte at +0x4C0 becomes 1
// and the function returns 1.
GT_FUNCTION(0x0898D854u, func_0898D854, Word, (Game &game, u32 object, u32 a1)) {
    const u32 begin = word(game, object + 0x4BCu);
    const s32 available = static_cast<s32>(word(game, object + 0x4A8u) - begin - word(game, object + 0x4ACu));
    if (available <= 0) {
        return 0u;
    }
    const bool fits = static_cast<s32>(a1) < available;
    put(game, object + 0x4BCu, fits ? begin + a1 : begin + static_cast<u32>(available));
    put8(game, object + 0x4C0u, 1u);
    return 1u;
}

// Decrements the count at a0+0x4BC by a1 while the flag byte at a0+0x4C0 is set; clears both when the
// count reaches zero. Returns 1 when the count was decremented, else 0.
GT_FUNCTION(0x0898D8A0u, func_0898D8A0, Word, (Game &game, u32 a0, u32 a1)) {
    u32 result = 0u;
    if (u8_at(game, a0 + 0x4C0u) != 0u) {
        const u32 count = word(game, a0 + 0x4BCu);
        const u32 remaining = count - a1;
        if (static_cast<s32>(count) > 0) {
            put(game, a0 + 0x4BCu, remaining);
            result = 1u;
            if (static_cast<s32>(remaining) <= 0) {
                put8(game, a0 + 0x4C0u, 0u);
                put(game, a0 + 0x4BCu, 0u);
            }
        }
    }
    return result;
}

// 0x0898D910 (a0 = the object, a1 = ?, a2 = a holder; v0 = 0 by default, else 2): the holder's code at +0x28 selects a step: 0xFF52 and 0xFF97 run
// 0x0898D854(object, 1), 0xFF54 and 0xFF99 run 0x0898D8A0(object, 1), 0xFF55 runs 0x0898D854(object, 0x10) and 0xFF56 runs 0x0898D8A0(object,
// 0x10); every one of them answers 2. Code 0xFF1B clears the object's word +0x4BC and byte +0x4C0 when that byte is set, also answering 2.
GT_FUNCTION(0x0898D910u, func_0898D910, Word, (Game &game, u32 object, u32, u32 holder)) {
    Frame frame(game, 0x10u);
    const u32 code = word(game, holder + 0x28u);
    u32 answer = 0u;
    if (code == 0xFF52u || code == 0xFF97u) {
        func_0898D854(game, object, 0x1u);
        answer = 0x2u;
    } else if (code == 0xFF54u || code == 0xFF99u) {
        func_0898D8A0(game, object, 0x1u);
        answer = 0x2u;
    } else if (code == 0xFF55u) {
        func_0898D854(game, object, 0x10u);
        answer = 0x2u;
    } else if (code == 0xFF56u) {
        func_0898D8A0(game, object, 0x10u);
        answer = 0x2u;
    } else if (code == 0xFF1Bu) {
        if (u8_at(game, object + 0x4C0u) != 0u) {
            put(game, object + 0x4BCu, 0u);
            put8(game, object + 0x4C0u, 0u);
        }
        answer = 0x2u;
    }
    return answer;
}

// 0x0898D9E8: adds a3 to the accumulator at a1, subtracting a2 once when the sum is not below a2 and clamping
// a negative result by adding a2; v0 = 1 when the sum was below a2, 0 otherwise.
GT_FUNCTION(0x0898D9E8u, func_0898D9E8, Void, (Game &game, u32, u32 address, u32 modulus, u32 a3)) {
    u32 value = word(game, address) + a3;
    const bool below = static_cast<s32>(value) < static_cast<s32>(modulus);
    put(game, address, value);
    if (!below) {
        value -= modulus;
        put(game, address, value);
    }
    if (static_cast<s32>(value) < 0) put(game, address, modulus + value);
}

GT_FUNCTION(0x0898DA18u, func_0898DA18, Word, (Game &game, u32 self, u32 pointer, u32 argument_value)) {
    const u32 packed = word(game, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(game, pointer + 0x4u);
        const u32 slot = word(game, object) + offset;
        method = word(game, slot);
        low_word_before(game, slot); low_word_before(game, slot);
    } else {
        method = word(game, pointer + 0x4u);
        low_word_before(game, adjustment); low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

GT_FUNCTION(0x0898DA54u, func_0898DA54, Word, (Game &game, u32 self, u32 first, u32 second)) {
    Frame frame(game, 0x10u);
    u32 accepted = 1u;
    if (func_0897D5D0(game, self + 0x38u, first, second) == 0u &&
        func_0897D5D0(game, self + 0x130u, first, second) == 0u) {
        accepted = 0u;
    }
    return accepted;
}

GT_FUNCTION(0x0898E0C4u, func_0898E0C4, Word, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_0898D81C(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, word(game, source));
        return 1u;
    }
    Frame frame(game, 0x30u);
    const u32 made = frame.at(0u);
    func_08A76AA0(game, made);
    u32 holds = 0u;
    const u32 value = word(game, made);
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, made);
    return holds;
}

GT_FUNCTION(0x0898E170u, func_0898E170, Void, (Game &game, u32 out, u32 source)) {
    func_0899537C(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_0898E0C4(game, out, source);
}

// 0x0898E1B0: its own selection helper and assign tail.
GT_FUNCTION(0x0898E1B0u, func_0898E1B0, Word, (Game &game, u32 self, u32 handle)) {
    {
        Frame frame(game, 0x10u);
        func_0899537C(game, self, 0x08CF6ED8u);
    }
    return func_0898E0C4(game, self, handle);
}

GT_FUNCTION(0x0898E1F0u, func_0898E1F0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_0899538C(game, a0, a1);
}

GT_FUNCTION(0x0898E1F8u, func_0898E1F8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_0899538C(game, a0, a1);
}

GT_FUNCTION(0x0898E200u, func_0898E200, Word, (Game &game, u32 a0, u32 a1)) {
    return func_0899537C(game, a0, a1);
}

GT_FUNCTION(0x0898E208u, func_0898E208, Word, (Game &game, u32 a0, u32 a1)) {
    return func_0899537C(game, a0, a1);
}

// func_0898E268(self, source): the string at self+0x12C is assigned from a frame temporary, built by func_08A399C0(temp,
// 0x08CF6ED8) when *source is 0 and by func_08A39AF0(temp) otherwise; the temporary is destroyed.
GT_FUNCTION(0x0898E268u, func_0898E268, Void, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 member = self + 0x12Cu;
    if (word(game, source) == 0u) {
        func_08A399C0(game, frame.at(4u), 0x08CF6ED8u);
        if (member != frame.at(4u)) gt_core_holder_reset(game, member, word(game, frame.at(4u)));
        gt_core_holder_destroy(game, frame.at(4u));
        return;
    }
    func_08A39AF0(game, frame.at(0u), source);
    if (member != frame.at(0u)) gt_core_holder_reset(game, member, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
}

// 0x0898E358 (a0 = an out record, a1 = unused, a2 unused, a3 = a pointer to an object): 0x0898E170(&temporary),
// 0x0898D8D4(temporary, object's virtual at +0x3C), released, then the result through 0x08A85B1C into a stack slot given to a0.
GT_FUNCTION(0x0898E358u, MTextBoxFace_scroll, Word, (Game &game, u32 out, u32 a1, u32, u32 object_pointer)) {
    Frame frame(game, 0x30u);
    const u32 slot = frame.at(4u);
    func_0898E170(game, slot, a1);
    const u32 temporary = word(game, slot);
    if (temporary == 0u) gt_core_null_object_check(game);
    const u32 object = word(game, object_pointer);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_virtual(game, object, 0x3Cu, {object}).v0;
    const u32 result = func_0898D8D4(game, temporary, value);
    gt_core_holder_destroy(game, slot);
    adhoc_new_integer_object(game, frame.at(0u), result);
    if (out != frame.at(0u)) gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x0898E41Cu, func_0898E41C, Word, (Game &game, u32 destination, u32 a1)) {
    Frame frame(game, 0x20u);
    func_0898E170(game, frame.at(0u), a1);
    const u32 object = word(game, frame.at(0u));
    if (object == 0u) gt_core_null_object_check(game);
    if (destination != object + 0x12Cu)
        gt_core_holder_reset(game, destination, word(game, object + 0x12Cu));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// 0x0898F454 (a0 = the output string, a1 unused, a2 = a count, a3 = pointer to the source object): the 0x08981620 shape, but
// the looked-up object's field block sits at +0x130 (the flag byte at +0x1F4, the floats at +0x1EC and +0x170), so it is
// written out instead of going through update_float_field.
GT_FUNCTION(0x0898F454u, func_0898F454, Word, (Game &game, u32 out, u32 a1, u32 count, u32 source)) {
    Frame frame(game, 0x20u);
    if (static_cast<s32>(count) > 0) {
        const u32 handle = frame.at(0u);
        func_0898E170(game, handle, a1);
        const u32 holder = word(game, handle);
        if (holder == 0u) gt_core_null_object_check(game);
        const u32 object = word(game, source);
        if (object == 0u) gt_core_null_object_check(game);
        const float value = call_pointer(game, word(game, word(game, object) + 0x54u), {object}).f0;
        const u32 fields = holder + 0x130u;
        put8(game, fields + 0xC4u, 1u);
        put_float(game, fields + 0xBCu, value);
        put_float(game, fields + 0x40u, value);
        return gt_core_holder_destroy(game, handle);
    }
    const u32 handle = frame.at(4u);
    func_0898E170(game, handle, a1);
    const u32 object = word(game, handle);
    if (object == 0u) gt_core_null_object_check(game);
    const float value = float_at(game, object + 0x1ECu);
    const u32 text = frame.at(8u);
    adhoc_new_float_object(game, text, value);
    // The original loads a1 = the temporary's word in the `beq` delay slot, so it holds that value at the next call
    // whether or not the assignment runs (its $a1 is not the previous callee's anymore); the decompiled side has to
    // set it the same way, before the branch.
    const u32 appended = word(game, text);
    if (out != text) gt_core_holder_reset(game, out, appended);
    gt_core_holder_destroy(game, text);
    return gt_core_holder_destroy(game, handle);
}

GT_FUNCTION(0x0898FF78u, func_0898FF78, Void, (Game &game)) {
    const u32 argument_value = word(game, 0x08D76B3Cu + 0x8u);
    func_08BE9B60(game, 0x08D76B3Cu, argument_value);
}

GT_FUNCTION(0x0898FFC8u, func_0898FFC8, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 list = func_08BF08A8(game);
    func_08BE9B60(game, list, word(game, list + 8u));
    put(game, list + 0x10u, list + 4u);
    put(game, list + 0x14u, 0u);
    put(game, list + 0xCu, list + 4u);
    put(game, list + 8u, 0u);
    return list + 4u;
}

} // namespace gt::game
