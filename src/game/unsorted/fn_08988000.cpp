// Functions from 08988000 on, in address order.
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08988ED8u, func_08988ED8, Word, (Game &game)) {
    return word(game, 0x08CF42F4u);
}

GT_FUNCTION(0x08988EE4u, func_08988EE4, Word, (Game &game)) {
    return func_08988ED8(game);
}

GT_FUNCTION(0x08988EECu, func_08988EEC, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF42F4u, answer);
    return result;
}

GT_FUNCTION(0x08988F10u, func_08988F10, Word, (Game &game)) {
    put(game, 0x08CF42F4u, 0u);
    return ((0x08CF42F4u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08988F1Cu, func_08988F1C, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 490u);
}

GT_FUNCTION(0x08988F24u, func_08988F24, Void, (Game &game, u32 self, u32 value)) {
    put8(game, self + 490u, value);
}

GT_FUNCTION(0x08988F2Cu, func_08988F2C, Word, (Game &, u32 self)) {
    return self + 256u;
}

GT_FUNCTION(0x08988F34u, func_08988F34, Float, (Game &game, u32 self)) {
    return float_at(game, self + 312u);
}

GT_FUNCTION(0x08988F3Cu, func_08988F3C, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x00000138u, std::bit_cast<u32>(f0));
}

// func_08988F44(this, x): x's virtual +0x110 (x, +0x1E4), func_08983F74(this + 0xF0, x),
// func_089A9478(x, this + 0x1F4), func_08983440(this + 0xF0), then x's virtual +0x114.
GT_FUNCTION(0x08988F44u, func_08988F44, Word, (Game &game, u32 self, u32 x)) {
    u32 answer = 0u;
    {
        Frame frame(game, 0x10u);
        (void)call_address(game, word(game, word(game, x) + 0x110u), {x, word(game, self + 0x1E4u)});
        (void)func_08983F74(game, self + 0xF0u, x);
        (void)func_089A9478(game, x, self + 0x1F4u);
        func_08983440(game, self + 0xF0u);
    }
    low_word_before(game, word(game, x)); answer = word(game, x);
    low_word_before(game, answer);
    return call_address(game, word(game, answer + 0x114u), {x}).v0;
}

GT_FUNCTION(0x08988FBCu, func_08988FBC, Word, (Game &game, u32 self, u32 pointer, u32 argument_value)) {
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

// func_0897E52C with other constants:
GT_FUNCTION(0x08988FF8u, func_08988FF8, Word, (Game &game, u32 self, u32 first, u32 second)) {
    Frame frame(game, 0x10u);
    u32 accepted = 1u;
    if (func_0897D5D0(game, self + 0x38u, first, second) == 0u &&
        func_0897D5D0(game, self + 0xF0u, first, second) == 0u) {
        accepted = 0u;
    }
    return accepted;
}

GT_FUNCTION(0x08989264u, func_08989264, Void, (Game &game, u32 self, u32 source)) {
    // Assignment: the base part, a sub-object, the owned object's contents and two fields.
    Frame frame(game, 0x10);
    func_0896E9F4(game, self, source);
    if (source == 0) return;
    func_0898449C(game, self + 0xF0, source + 0xF0);
    const u32 owned = word(game, self + 0x1E0);
    if (owned == 0) gt_core_null_object_check(game);
    const u32 table = word(game, owned);
    const u32 other = word(game, source + 0x1E0);
    call_pointer(game, word(game, table + 0x18), {owned, other});
    const u32 flag = u8_at(game, source + 0x1E9);
    const u32 value = word(game, source + 0x1E4);
    put8(game, self + 0x1E9, flag);
    put(game, self + 0x1E4, value);
}

GT_FUNCTION(0x089892ECu, func_089892EC, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 old = u8_at(game, a0 + 0x1E9u);
    const u32 next_a1 = a1 & (0xFFu);
    if (old == next_a1) return;
    put8(game, a0 + 0x1B4u, 1u);
    put8(game, a0 + 0x1E9u, next_a1);
}

GT_FUNCTION(0x0898930Cu, func_0898930C, Void, (Game &game, u32 a0)) {
    func_089892EC(game, a0, 1u);
}

GT_FUNCTION(0x08989314u, func_08989314, Void, (Game &game, u32 self)) {
    // Advances the object's timers when it is active, otherwise only raises its pending flag.
    {
        Frame frame(game, 0x10u);
        if (func_08988F1C(game, self) == 0u) {
            if ((word(game, self + 0xE4u) & 4u) != 0u) put8(game, self + 0x1B4u, 1u);
            return;
        }
        func_08988F24(game, self, 0u);
        if (u8_at(game, self + 0x128u) == 0u && u8_at(game, self + 0x126u) != 0u) put(game, self + 0x1ECu, 0u);
        const u32 reset = u8_at(game, self + 0x1E9u);
        if (reset != 0u) {
            put(game, self + 0x1ECu, 0u);
            put(game, self + 0x1F0u, 0u);
        }
    }
    const float next_f0 = float_at(game, self + 0x1ECu);
    const float next_f1 = float_at(game, self + 0x1F0u);
    func_08966CF0(game, self, next_f0, next_f1);
}

GT_FUNCTION(0x089893DCu, func_089893DC, Word, (Game &game, u32 a0)) {
    const u32 member = word(game, a0 + 0x1E0u);
    {
        Frame frame(game, 0x10u);
        if (member == 0u) gt_core_null_object_check(game);
    }
    return func_089CBF68(game, member);
}

GT_FUNCTION(0x08989414u, func_08989414, Word, (Game &game, u32 a0)) {
    const u32 member = word(game, a0 + 0x1E0u);
    {
        Frame frame(game, 0x10u);
        if (member == 0u) gt_core_null_object_check(game);
    }
    return func_089CBF70(game, member);
}

GT_FUNCTION(0x0898944Cu, func_0898944C, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 name = word(game, a1 + 0x1E0u);
    if (name == 0u) gt_core_null_object_check(game);
    func_089CBFE4(game, self, name);
}

// 0x089894E4 (a0 = object, a1): the object at +0x1E0 is null-checked (assert 0x08CA39B4), then a tail call of
// 0x089CC7A8(object, a1).
GT_FUNCTION(0x089894E4u, func_089894E4, Void, (Game &game, u32 a0, u32 argument_value)) {
    const u32 object = word(game, a0 + 0x1E0u);
    {
        Frame frame(game, 0x10u);
        if (object == 0u) gt_core_null_object_check(game);
    }
    func_089CC7A8(game, object, argument_value);
}

GT_FUNCTION(0x08989594u, func_08989594, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08969180(game, a0, a1);
}

GT_FUNCTION(0x0898959Cu, func_0898959C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08969180(game, a0, a1);
}

GT_FUNCTION(0x089895A4u, func_089895A4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08969190(game, a0, a1);
}

GT_FUNCTION(0x089895ACu, func_089895AC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08969190(game, a0, a1);
}

GT_FUNCTION(0x089895B4u, func_089895B4, Word, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, source);
    if (object == 0u) return 0u;
    const u32 type = func_08988EE4(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, word(game, source));
    return 1u;
}

GT_FUNCTION(0x08989620u, func_08989620, Word, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_08988EE4(game);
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

GT_FUNCTION(0x089896CCu, func_089896CC, Void, (Game &game, u32 out, u32 source)) {
    func_08969190(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08989620(game, out, source);
}

// 0x089897D0: a temporary on the stack (0x089896CC fills it), its word must be non-null (0x08CA39F0 names it), the
// region at +0xF0 of it is reset (0x089833D0(object, 0, 0)) and the temporary is destroyed.
GT_FUNCTION(0x089897D0u, MTextFace_TransientReset, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 sp = frame.at(0u);
    func_089896CC(game, sp, a1);
    const u32 object = word(game, sp);
    if (object == 0u) gt_core_null_object_check(game);
    func_089833D0(game, object + 0xF0u);
    return gt_core_holder_destroy(game, sp);
}

GT_FUNCTION(0x089898DCu, func_089898DC, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_08969190(game, self, 0x08CF6ED8u);
    }
    return func_08989620(game, self, argument_value);
}

// State-gated: func_0898A188 (after func_089BA5D4, state 1), func_0898A1D4 (after func_08969B48, state 2).
GT_FUNCTION(0x0898A188u, func_0898A188, Word, (Game &game, u32 self)) {
    u32 kept_v1 = 0u;
    {
        Frame frame(game, 0x10u);
        (void)func_089BA5D4(game, self);
    }
    kept_v1 = u8_at(game, self + 0x1E8u);
    if (kept_v1 == 1u) return func_0898A0CC(game, self, 0x08C8C0C4u);
    return 1u;
}

GT_FUNCTION(0x0898A1D4u, func_0898A1D4, Word, (Game &game, u32 self)) {
    u32 kept_v1 = 0u;
    {
        Frame frame(game, 0x10u);
        (void)func_08969B48(game, self);
    }
    kept_v1 = u8_at(game, self + 0x1E8u);
    if (kept_v1 == 2u) return func_0898A0CC(game, self, 0x08C8C0C4u);
    return 2u;
}

GT_FUNCTION(0x0898AA7Cu, func_0898AA7C, Void, (Game &game)) {
    const u32 argument_value = word(game, 0x08D76B14u + 0x8u);
    func_08BE9B60(game, 0x08D76B14u, argument_value);
}

GT_FUNCTION(0x0898AACCu, func_0898AACC, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 list = func_08BF0630(game);
    func_08BE9B60(game, list, word(game, list + 8u));
    put(game, list + 0x10u, list + 4u);
    put(game, list + 0x14u, 0u);
    put(game, list + 0xCu, list + 4u);
    put(game, list + 8u, 0u);
    return list + 4u;
}

GT_FUNCTION(0x0898AB10u, func_0898AB10, Void, (Game &game)) {
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = func_08BF0630(game);
    }
    func_0898A958(game, object);
}

} // namespace gt::game
