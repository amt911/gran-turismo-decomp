// Functions from 0899C000 on, in address order.
#include "gt/functions/0896.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x0899C210u, func_0899C210, Word, (Game &game)) {
    return word(game, 0x08CF46E0u);
}

GT_FUNCTION(0x0899C21Cu, func_0899C21C, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF46E0u, answer);
    return result;
}

GT_FUNCTION(0x0899C240u, func_0899C240, Word, (Game &game)) {
    put(game, 0x08CF46E0u, 0u);
    return ((0x08CF46E0u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x0899C24Cu, func_0899C24C, Word, (Game &game)) {
    return func_0899C210(game);
}

GT_FUNCTION(0x0899C254u, func_0899C254, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF46CCu, 0x08CA47C4u, 0x2Cu, 0x0899C21Cu, 0x0899C650u, 0x0899C240u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x0899C2B0u, func_0899C2B0, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 member = a0 + 0x28u;
    if (member == a1) return;
    gt_core_holder_reset(game, member, word(game, a1));
}

GT_FUNCTION(0x0899C33Cu, func_0899C33C, Word, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_0899C24C(game);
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

GT_FUNCTION(0x0899C454u, func_0899C454, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089BA130(game, a0, a1);
}

GT_FUNCTION(0x0899C45Cu, func_0899C45C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089BA130(game, a0, a1);
}

GT_FUNCTION(0x0899C464u, func_0899C464, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089BA120(game, a0, a1);
}

GT_FUNCTION(0x0899C46Cu, func_0899C46C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089BA120(game, a0, a1);
}

GT_FUNCTION(0x0899C474u, func_0899C474, Void, (Game &game, u32 out, u32 source)) {
    func_089BA130(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_0899C33C(game, out, source);
}

GT_FUNCTION(0x0899C4B4u, func_0899C4B4, Void, (Game &game, u32 out, u32 source)) {
    func_089BA130(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_0899C33C(game, out, source);
}

// Deleting destructors: func_0899C4F4 (members +0x28 / +0x24, +0x20 released, func_089BA380, 44 bytes),
// func_08A852C4 (the +0x14 object deleted, func_08A780B0, 24 bytes), func_089B71CC (two vtables,
// members +0x134 / +0x130 / +0x12C, func_089A29E4, 384 bytes); script values func_08A654E4 /
// func_08A658E4 (28 bytes).
GT_FUNCTION(0x0899C4F4u, func_0899C4F4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBCAB0u);
    {
        Frame frame(game, 0x10u);
        (void)gt_core_holder_destroy(game, self + 0x28u);
        (void)gt_core_holder_destroy(game, self + 0x24u);
        if (const u32 object = word(game, self + 0x20u); object != 0u) (void)gt_core_object_release_weak(game, object);
        func_089BA380(game, self);
    }
    func_08A5BC54(game, self);
}

// func_0899C764: wrap_new4 (44 bytes, func_0899C6E0, func_089BA130).
GT_FUNCTION(0x0899C764u, func_0899C764, Void, (Game &game, u32 self, u32 a, u32 b, u32 c, u32 d)) {
    Frame frame(game, 0x30u);
    const u32 object = func_08A5BC20(game, 44u, 4u);
    (void)func_0899C6E0(game, object, a, b, c, d);
    put(game, frame.at(0u), object);
    func_089BA130(game, self, frame.at(0u));
}

// func_0899C97C(this, a, b, c, d): func_089BA130(this, &object) for a new 44-byte func_0899C900(a, b, c, d).
GT_FUNCTION(0x0899C97Cu, func_0899C97C, Void, (Game &game, u32 self, u32 a, u32 b, u32 c, u32 d)) {
    Frame frame(game, 0x30u);
    const u32 object = func_08A5BC20(game, 44u, 4u);
    (void)func_0899C900(game, object, a, b, c, d);
    put(game, frame.at(0u), object);
    func_089BA130(game, self, frame.at(0u));
}

GT_FUNCTION(0x0899CAF0u, func_0899CAF0, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CBCAB0u);
        gt_core_holder_destroy(game, self + 0x28u);
        gt_core_holder_destroy(game, self + 0x24u);
        const u32 member = word(game, self + 0x20u);
        if (member != 0u) gt_core_object_release_weak(game, member);
    }
    return func_089BA380(game, self);
}

// Behind a virtual guard (slot 0x10C) and a non-null object at self+0x24: builds a scratch word vector holding self+0x1C followed by the
// elements of the container at self+0x28, hands it to slot 0xCC of the object at self+0x24, then frees it. Always returns 1.
GT_FUNCTION(0x0899CB44u, func_0899CB44, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x50u);
    if (call_virtual(game, self, 0x10Cu, {self}).v0 == 0u) return 1u;
    if (word(game, self + 0x24u) == 0u) return 1u;
    const u32 source = self + 0x28u;
    const u32 container = word(game, source);
    if (container == 0u) gt_core_null_object_check(game);
    const u32 first_element = word(game, container + 0x14u);
    const s32 elements = static_cast<s32>(word(game, container + 0x18u) - first_element) >> 2;
    const u32 count = static_cast<u32>(elements) + 1u;
    const u32 bytes = count << 2;
    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(0x18u), 0u);
    put(game, frame.at(0x1Cu), 0u);
    const u32 block = func_08A5BC20(game, bytes, 4u);
    put(game, frame.at(0x1Cu), block + bytes);
    put(game, frame.at(0x14u), block);
    put(game, frame.at(0x18u), block);
    func_08A76AA0(game, frame.at(4u));
    func_08B85AF4(game, block, count, frame.at(4u));
    gt_core_holder_destroy(game, frame.at(4u));

    const u32 begin = word(game, frame.at(0x14u));
    put(game, frame.at(0x18u), begin + bytes);
    put(game, frame.at(8u), word(game, self + 0x1Cu));
    func_08A76AAC(game, frame.at(0xCu), frame.at(8u));
    if (begin != frame.at(0xCu)) gt_core_holder_reset(game, begin, word(game, frame.at(0xCu)));
    gt_core_holder_destroy(game, frame.at(0xCu));

    if (elements != 0) {
        u32 index = 0u;
        u32 cursor = 4u;
        do {
            const u32 vector = word(game, source);
            const u32 to = word(game, frame.at(0x14u)) + cursor;
            const u32 from = cursor - 4u + word(game, vector + 0x14u);
            ++index;
            cursor += 4u;
            if (to != from) gt_core_holder_reset(game, to, word(game, from));
        } while (index < static_cast<u32>(elements));
    }

    const u32 holder = frame.at(0x10u);
    func_08A76AA0(game, holder);
    const u32 object = word(game, self + 0x24u);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 table = word(game, object);
    const u32 begin_now = word(game, frame.at(0x14u));
    const u32 end_now = word(game, frame.at(0x18u));
    const u32 method = word(game, table + 0xCCu);
    low_word_before(game, table);
    high_word_before(game, begin_now);
    const u32 size_now = static_cast<u32>(static_cast<s32>(end_now - begin_now) >> 2);
    call_address(game, method, {object, holder, size_now, begin_now});
    gt_core_holder_destroy(game, holder);
    func_08B856B0(game, word(game, frame.at(0x14u)), word(game, frame.at(0x18u)), frame.at(0u));

    const u32 free_begin = word(game, frame.at(0x14u));
    if (free_begin != 0u) func_08A5BC54(game, free_begin);
    return 1u;
}

GT_FUNCTION(0x0899D000u, func_0899D000, Word, (Game &game)) {
    return word(game, 0x08CF470Cu);
}

GT_FUNCTION(0x0899D00Cu, func_0899D00C, Word, (Game &game)) {
    return func_0899D000(game);
}

GT_FUNCTION(0x0899D014u, func_0899D014, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF470Cu, answer);
    return result;
}

GT_FUNCTION(0x0899D038u, func_0899D038, Word, (Game &game)) {
    put(game, 0x08CF470Cu, 0u);
    return ((0x08CF470Cu + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x0899D044u, func_0899D044, Word, (Game &game, u32 a0)) {
    return (word(game, a0 + 0x13Cu) >> 1) & 1u;
}

GT_FUNCTION(0x0899D050u, func_0899D050, Word, (Game &game, u32 self, u32 a1)) {
    const u32 bit = a1 & 1u;
    const u32 value = (word(game, self + 0x13Cu) & ~(1u << 1)) | (bit << 1);
    put(game, self + 0x13Cu, value);
    return value;
}

GT_FUNCTION(0x0899D064u, func_0899D064, Float, (Game &game, u32 self)) {
    return float_at(game, self + 288u);
}

// 0x0899D06C: f1 = max(self->[0x124], f12); f0 = min(self->[0x128], f1) stored at +0x120; the flag word +0x13C gets bits 0x60.
GT_FUNCTION(0x0899D06Cu, func_0899D06C, Void, (Game &game, u32 self, float f0)) {
    float high = float_at(game, self + 0x124u);
    if (!(f0 < high)) high = f0;
    float value = float_at(game, self + 0x128u);
    if (!(value < high)) value = high;
    put_float(game, self + 0x120u, value);
    const u32 flags = word(game, self + 0x13Cu) | 0x60u;
    put(game, self + 0x13Cu, flags);
}

GT_FUNCTION(0x0899D0A8u, func_0899D0A8, Float, (Game &game, u32 self)) {
    return float_at(game, self + 292u);
}

GT_FUNCTION(0x0899D0B0u, func_0899D0B0, Void, (Game &game, u32 a0, float f0)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    answer = word(game, a0 + 0x13Cu);
    put(game, a0 + 0x12Cu, bits_of(f0));
    answer_2 = answer | (0x40u);
    put(game, a0 + 0x13Cu, answer_2);
    put(game, a0 + 0x124u, bits_of(f0));
}

GT_FUNCTION(0x0899D0C8u, func_0899D0C8, Float, (Game &game, u32 self)) {
    return float_at(game, self + 328u);
}

GT_FUNCTION(0x0899D0D0u, func_0899D0D0, Void, (Game &game, u32 a0, float f0)) {
    float kept_f0 = 0.0f;
    float kept_f1 = 0.0f;
    kept_f1 = float_at(game, a0 + 0x124u);
    if (!(f0 < kept_f1)) kept_f1 = f0;
    kept_f0 = float_at(game, a0 + 0x128u);
    if (!(kept_f0 < kept_f1)) kept_f0 = kept_f1;
    put(game, a0 + 0x148u, bits_of(kept_f0));
}

GT_FUNCTION(0x0899D100u, func_0899D100, Float, (Game &game, u32 self)) {
    return float_at(game, self + 332u);
}

// 0x0899D108: the same clamp as 0x0899D06C, the result stored at self + 0x14C; the flag word +0x13C gets bit 0x40.
GT_FUNCTION(0x0899D108u, func_0899D108, Void, (Game &game, u32 self, float f0)) {
    float high = float_at(game, self + 0x124u);
    if (!(f0 < high)) high = f0;
    float value = float_at(game, self + 0x128u);
    if (!(value < high)) value = high;
    put_float(game, self + 0x14Cu, value);
    const u32 flags = word(game, self + 0x13Cu) | 0x40u;
    put(game, self + 0x13Cu, flags);
}

GT_FUNCTION(0x0899D144u, func_0899D144, Float, (Game &game, u32 self)) {
    return float_at(game, self + 296u);
}

GT_FUNCTION(0x0899D14Cu, func_0899D14C, Void, (Game &game, u32 a0, float f0)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    answer = word(game, a0 + 0x13Cu);
    put(game, a0 + 0x130u, bits_of(f0));
    answer_2 = answer | (0x40u);
    put(game, a0 + 0x13Cu, answer_2);
    put(game, a0 + 0x128u, bits_of(f0));
}

GT_FUNCTION(0x0899D164u, func_0899D164, Float, (Game &game, u32 self)) {
    return float_at(game, self + 308u);
}

GT_FUNCTION(0x0899D16Cu, func_0899D16C, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x134u, std::bit_cast<u32>(f0));
}

// func_0899D2B4(this): after func_089BA59C, four named slots (+0x160..+0x16C) bound (func_08A7BFD0) to the
// symbols of 0x08CA4864, 0x08CA4870, 0x08CA4880 and 0x08CA4890.
GT_FUNCTION(0x0899D2B4u, func_0899D2B4, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    (void)func_089BA59C(game, self);
    const u32 names[4] = {0x08CA4864u, 0x08CA4870u, 0x08CA4880u, 0x08CA4890u};
    for (u32 i = 0; i < 4u; ++i) {
        const u32 symbol = frame.at(12u - 4u * i);
        (void)func_08A69B3C(game, symbol, names[i]);
        (void)func_08A7BFD0(game, self, self + 352u + 4u * i, symbol);
        func_08A69D68(game, symbol);
    }
}

GT_FUNCTION(0x0899D3CCu, func_0899D3CC, Word, (Game &game, u32 a0)) {
    return word(game, a0 + 0x13Cu) & 1u;
}

// 0x0899D3D8: a1 is classified by the answer of 0x0899D3CC (a0 passed on). Non-zero answer: 1 for a1 = 0xFEE6, 0xFF51 or
// 0xFF96 (above 0xFEE6, signed) and for 0xFEE4 (not above); zero answer: 1 for a1 = 0xFF52, 0xFF97 (above 0xFF52, signed)
// and for 0xFEE4 or 0xFEE5 (not above 0xFF52); else 0.
GT_FUNCTION(0x0899D3D8u, func_0899D3D8, Word, (Game &game, u32 a0, u32 a)) {
    u32 answer_2 = 0u;
    Frame frame(game, 0x10u);
    {
        const u32 result = func_0899D3CC(game, a0);
        answer_2 = result;
    }
    const u32 answer = answer_2;
    u32 result = 0u;
    if (answer != 0u) {
        if (a == 0xFEE6u) {
            result = 1u;
        } else if (static_cast<s32>(a) > static_cast<s32>(0xFEE6u)) {
            result = (a == 0xFF51u || a == 0xFF96u) ? 1u : 0u;
        } else {
            result = a == 0xFEE4u ? 1u : 0u;
        }
    } else {
        if (a == 0xFF52u) {
            result = 1u;
        } else if (static_cast<s32>(a) > static_cast<s32>(0xFF52u)) {
            result = a == 0xFF97u ? 1u : 0u;
        } else {
            result = (a + 0xFFFF011Cu) < 2u ? 1u : 0u;
        }
    }
    return result;
}

GT_FUNCTION(0x0899D5C0u, func_0899D5C0, Word, (Game &game, u32 self, u32 a1)) {
    const u32 bit = a1 & 1u;
    const u32 value = (word(game, self + 0x13Cu) & ~(1u << 0)) | (bit << 0);
    put(game, self + 0x13Cu, value);
    return value;
}

GT_FUNCTION(0x0899D5D4u, func_0899D5D4, Word, (Game &game, u32 self, u32 pointer, u32 argument_value)) {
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

GT_FUNCTION(0x0899D610u, func_0899D610, Void, (Game &game, u32 self, u32 source)) {
    // Assignment: the base part, then two flag bits and five floats.
    Frame frame(game, 0x10);
    func_08A0D0CC(game, self, source);
    if (source == 0) return;
    const u32 first = word(game, source + 0x13C);
    u32 flags = word(game, self + 0x13C);
    flags = (flags & ~1u) | (first & 1u);
    put(game, self + 0x13C, flags);
    const u32 second = (word(game, source + 0x13C) >> 1) & 1u;
    flags = (flags & ~2u) | (second << 1);
    put(game, self + 0x13C, flags);
    const u32 f0 = word(game, source + 0x138);
    const u32 f1 = word(game, source + 0x120);
    const u32 f2 = word(game, source + 0x124);
    const u32 f3 = word(game, source + 0x128);
    const u32 f4 = word(game, source + 0x134);
    put(game, self + 0x138, f0);
    put(game, self + 0x120, f1);
    put(game, self + 0x124, f2);
    put(game, self + 0x128, f3);
    put(game, self + 0x134, f4);
}

// Resets the state words, stops the current item and restarts through 0x089AB114 with the a1 object.
GT_FUNCTION(0x0899D8C4u, func_0899D8C4, Void, (Game &game, u32 self, u32 next)) {
    {
        Frame frame(game, 0x10u);
        const u32 flags = word(game, self + 0x13Cu);
        put(game, self + 0x15Cu, 0u);
        put(game, self + 0x13Cu, flags & ~0x8u);
        put(game, self + 0x158u, 0u);
        put(game, self + 0x154u, 0u);
        func_08A02244(game, self, next);
    }
    func_089AB114(game, next, 0u);
}

GT_FUNCTION(0x0899DA14u, func_0899DA14, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089A275C(game, a0, a1);
}

GT_FUNCTION(0x0899DA1Cu, func_0899DA1C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089A275C(game, a0, a1);
}

GT_FUNCTION(0x0899DA24u, func_0899DA24, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089A274C(game, a0, a1);
}

GT_FUNCTION(0x0899DA2Cu, func_0899DA2C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089A274C(game, a0, a1);
}

// Creates the panel's widgets by name (frame, up to three optional parts) and refreshes its layout.
GT_FUNCTION(0x0899DA34u, func_0899DA34, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x40u);
    const u32 owner = frame.at(0x10u);
    const u32 main_name = frame.at(0x8u);
    const u32 root_name = frame.at(0xCu);
    func_08A02218(game, self, a1);
    put(game, self + 0x158u, self);
    func_08969160(game, owner);
    func_08A69B3C(game, root_name, 0x08CA4950u);
    func_08A7BFD0(game, self, owner, root_name);
    func_08A69D68(game, root_name);
    const u32 main = word(game, frame.at(0x10u));
    if (main != 0u) {
        put(game, self + 0x154u, main);
        const u32 extra_name = frame.at(0x4u);
        put(game, main + 0xE0u, word(game, main + 0xE0u) & ~0x4000u);
        const u32 parent = word(game, self + 0x154u);
        put(game, self + 0x158u, parent);
        func_08A69B3C(game, main_name, 0x08CA4958u);
        func_08A7BFD0(game, parent, owner, main_name);
        func_08A69D68(game, main_name);
        const u32 inner = word(game, frame.at(0x10u));
        if (inner != 0u) {
            put(game, self + 0x158u, inner);
            func_08A69B3C(game, extra_name, 0x08CA4960u);
            func_08A7BFD0(game, inner, owner, extra_name);
            func_08A69D68(game, extra_name);
            const u32 leaf = word(game, frame.at(0x10u));
            if (leaf != 0u) put(game, self + 0x158u, leaf);
        }
    }
    const u32 holder = word(game, self + 0x158u);
    func_08A69B3C(game, frame.at(0x0u), 0x08CA4964u);
    func_08A7BFD0(game, holder, owner, frame.at(0x0u));
    func_08A69D68(game, frame.at(0x0u));
    const u32 last = word(game, frame.at(0x10u));
    if (last != 0u) put(game, self + 0x15Cu, last);
    const u32 flags = word(game, self + 0x13Cu);
    const float position = float_at(game, self + 0x120u);
    put(game, self + 0x13Cu, flags & ~0x8u);
    func_0899D0D0(game, self, position);
    func_0899D108(game, self, float_at(game, self + 0x120u));
    gt_core_holder_destroy(game, owner);
}

GT_FUNCTION(0x0899DCB4u, func_0899DCB4, Word, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_0899D00C(game);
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

GT_FUNCTION(0x0899DD60u, func_0899DD60, Void, (Game &game, u32 out, u32 source)) {
    func_089A274C(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_0899DCB4(game, out, source);
}

// 0x0899DF28: its own selection helper and assign tail.
GT_FUNCTION(0x0899DF28u, func_0899DF28, Word, (Game &game, u32 self, u32 handle)) {
    {
        Frame frame(game, 0x10u);
        func_089A274C(game, self, 0x08CF6ED8u);
    }
    return func_0899DCB4(game, self, handle);
}

GT_FUNCTION(0x0899DF68u, func_0899DF68, Word, (Game &game, u32 self, u32 slot)) {
    u32 result = 0u;
    result = 0u;
    Frame frame(game, 0x10u);
    const u32 obj = word(game, slot);
    if (obj != 0u) {
        const u32 r = func_0899D00C(game);
        if ((result = gt_game_isInstanceOf(game, obj, r)) != 0u) {
            gt_core_holder_reset(game, self, word(game, slot));
            return 1u;
        }
    }
    return result;
}

GT_FUNCTION(0x0899DFD4u, func_0899DFD4, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 block = frame.at(0u);
    const u32 object = func_08A5BC20(game, 0x170u, 4u);
    func_0899D908(game, object);
    put(game, block, object);
    return func_089A274C(game, out, block);
}

GT_FUNCTION(0x0899E024u, func_0899E024, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x170u, 0x4u);
    func_0899D908(game, object);
    put(game, frame.at(0u), object);
    func_089A274C(game, out, frame.at(0u));
}

GT_FUNCTION(0x0899E198u, func_0899E198, Void, (Game &game)) {
    const u32 argument_value = word(game, 0x08D76C2Cu + 0x8u);
    func_08BE9B60(game, 0x08D76C2Cu, argument_value);
}

GT_FUNCTION(0x0899E1E8u, func_0899E1E8, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 list = func_08BF4318(game);
    func_08BE9B60(game, list, word(game, list + 8u));
    put(game, list + 0x10u, list + 4u);
    put(game, list + 0x14u, 0u);
    put(game, list + 0xCu, list + 4u);
    put(game, list + 8u, 0u);
    return list + 4u;
}

GT_FUNCTION(0x0899E22Cu, func_0899E22C, Void, (Game &game)) {
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = func_08BF4318(game);
    }
    func_0899E074(game, object);
}

// Vtable stores at 0 and +0x38, four calls on the members at +0x160..+0x16C, tail call with this.
GT_FUNCTION(0x0899E24Cu, func_0899E24C, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CCB5F8u);
        put(game, self + 0x38u, 0x08CCB850u);
        gt_core_holder_destroy(game, self + 0x16Cu);
        gt_core_holder_destroy(game, self + 0x168u);
        gt_core_holder_destroy(game, self + 0x164u);
        gt_core_holder_destroy(game, self + 0x160u);
    }
    return func_089A29E4(game, self);
}

// 0x0899E2A8 (a0 = an object): installs the vtables 0x08CCB5F8 and 0x08CCB850 (at +0x38), closes the members at +0x16C,
// +0x168, +0x164 and +0x160 and ends in a tail call 0x089A29E4(object).
GT_FUNCTION(0x0899E2A8u, func_0899E2A8, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CCB5F8u);
        put(game, self + 0x38u, 0x08CCB850u);
        gt_core_holder_destroy(game, self + 0x16Cu);
        gt_core_holder_destroy(game, self + 0x168u);
        gt_core_holder_destroy(game, self + 0x164u);
        gt_core_holder_destroy(game, self + 0x160u);
    }
    return func_089A29E4(game, self);
}

// func_0899E304(this): deleting destructor — vtables 0x08CCB5F8 / 0x08CCB850, values +0x16C..+0x160, base
// func_089A29E4, 368 bytes.
GT_FUNCTION(0x0899E304u, func_0899E304, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCB5F8u);
    put(game, self + 56u, 0x08CCB850u);
    {
        Frame frame(game, 0x10u);
        for (const u32 at : {364u, 360u, 356u, 352u}) (void)gt_core_holder_destroy(game, self + at);
        func_089A29E4(game, self);
    }
    func_08A5BC54(game, self);
}

// Registers the script members of `object`: sets its name through method 0x108, takes a weak reference to the shared
// handle at +0x38 (releasing the previous one), then registers the functions and values under their names.
GT_FUNCTION(0x0899E370u, func_0899E370, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x30u);
    const u32 text = frame.at(4u);
    const u32 set_name = word(game, word(game, object) + 0x108u);
    func_08B85EB8(game, text, 0x08CA496Cu, frame.at(1u));
    call_address(game, set_name, {object, text});
    const u32 data = word(game, text);
    if (data - 0xCu != 0x08D74FD0u) {
        const s32 remaining = static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu));
        if (remaining <= 0) func_08B8542C(game, data - 0xCu);
    }
    const u32 handle = func_089A24E4(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const u32 previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, handle);
    func_08B8850C(game, object, 0x08CF6F14u, 0x0899E668u);
    func_08B878E8(game, object, 0x08CA48B8u, 0x0899E6A8u, 0x0899E6A8u);
    func_08B878E8(game, object, 0x08CA48DCu, 0x0899E7A8u, 0x0899E7A8u);
    func_08B878E8(game, object, 0x08CA4978u, 0x0899E8A8u, 0x0899E8A8u);
    func_08B878E8(game, object, 0x08CA4988u, 0x0899E9A8u, 0x0899E9A8u);
    func_08B878E8(game, object, 0x08CA4990u, 0x0899EB14u, 0x0899EB14u);
    func_08B878E8(game, object, 0x08CA48E4u, 0x0899EC14u, 0x0899EC14u);
    func_08B878E8(game, object, 0x08CA48E8u, 0x0899ED14u, 0x0899ED14u);
    func_08B878E8(game, object, 0x08CA49A0u, 0x0899EE14u, 0x0899EE14u);
    func_08B878E8(game, object, 0x08CA49ACu, 0x0899EF08u, 0x0899EF08u);
    func_08B878E8(game, object, 0x08CA49B8u, 0x0899EFFCu, 0x0899EFFCu);
    func_08B878E8(game, object, 0x08CA48ECu, 0x0899F2D4u, 0x0899F2D4u);
    func_08B878E8(game, object, 0x08CA48F4u, 0x0899F3D4u, 0x0899F3D4u);
    func_08B878E8(game, object, 0x08CA4950u, 0x0899F4C8u, 0x0899F4C8u);
    func_08B8D51C(game, object, 0x08CA49C0u, 0x0899F5CCu, 0u);
    put(game, frame.at(0x10u), word(game, 0x08C8C4DCu));
    put(game, frame.at(0x14u), word(game, 0x08C8C4E0u));
    put(game, frame.at(0x8u), word(game, 0x08C8C4D4u));
    put(game, frame.at(0xCu), word(game, 0x08C8C4D8u));
    func_08BF44D0(game, object, 0x08CA48ACu, frame.at(0x10u), frame.at(0x8u));
    func_08B87108(game, object, 0x08CA49C8u, 0x0899DE64u);
    func_08B87108(game, object, 0x08CA49D4u, 0x0899DDA0u);
    return func_08B87108(game, object, 0x08CA49E0u, 0x0899FCE8u);
}

GT_FUNCTION(0x0899E668u, func_0899E668, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_0899E024(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

// count > 0: reads two floats from the object built from arg (virtual slot 0x84, then 0x54) into the holder (func_0899D0B0 / 14C).
// Otherwise: appends the two floats of a new object to the holder's vector at +0x14 and copies the filled holder to *result.
GT_FUNCTION(0x0899EFFCu, func_0899EFFC, Word, (Game &game, u32 result, u32 source, u32 count, u32 arg)) {
    Frame frame(game, 0x40u);
    if (static_cast<s32>(count) > 0) {
        const u32 holder_slot = frame.at(0x14u);
        const u32 object_slot = frame.at(0x10u);
        func_0899DD60(game, holder_slot, source);
        func_08A98674(game, object_slot, arg);
        u32 holder = 0u;
        u32 object = 0u;
        const auto load = [&]() {
            holder = word(game, holder_slot);
            object = word(game, object_slot);
            if (holder == 0u) {
                gt_core_null_object_check(game);
                object = word(game, object_slot);
            }
            if (object == 0u) gt_core_null_object_check(game);
        };
        const auto read_float = [&](u32 temporary, u32 selector) {
            const u32 table = word(game, object);
            const u32 method = word(game, table + 0x84u);
            low_word_before(game, table);
            high_word_before(game, method);
            call_address(game, method, {temporary, object, selector});
            const u32 value = word(game, temporary);
            if (value == 0u) gt_core_null_object_check(game);
            return call_virtual(game, value, 0x54u, {value}).f0;
        };
        load();
        const u32 low = frame.at(0xCu);
        float amount = read_float(low, 0u);
        func_0899D0B0(game, holder, amount);
        gt_core_holder_destroy(game, low);
        load();
        const u32 high = frame.at(8u);
        amount = read_float(high, 1u);
        func_0899D14C(game, holder, amount);
        gt_core_holder_destroy(game, high);
        gt_core_holder_destroy(game, object_slot);
        return gt_core_holder_destroy(game, holder_slot);
    }
    const u32 object_slot = frame.at(0x10u);
    const u32 holder_slot = frame.at(0x14u);
    func_0899DD60(game, object_slot, source);
    func_08A98A70(game, holder_slot);
    u32 holder = 0u;
    u32 object = 0u;
    const auto load = [&]() {
        holder = word(game, holder_slot);
        object = word(game, object_slot);
        if (holder == 0u) {
            gt_core_null_object_check(game);
            object = word(game, object_slot);
        }
        if (object == 0u) gt_core_null_object_check(game);
    };
    const auto append = [&](u32 temporary) {
        const u32 vector = holder + 0x14u;
        const u32 end = word(game, vector + 4u);
        if (end == word(game, vector + 8u)) {
            func_08B8A03C(game, vector, end, temporary);
            return;
        }
        if (end != 0u) func_08A76ABC(game, end, temporary);
        put(game, vector + 4u, word(game, vector + 4u) + 4u);
    };
    load();
    const u32 temporary = frame.at(4u);
    adhoc_new_float_object(game, temporary, func_0899D0A8(game, object));
    append(temporary);
    gt_core_holder_destroy(game, temporary);
    load();
    const u32 temporary2 = frame.at(0u);
    adhoc_new_float_object(game, temporary2, func_0899D144(game, object));
    append(temporary2);
    gt_core_holder_destroy(game, temporary2);
    if (result != holder_slot) gt_core_holder_reset(game, result, word(game, holder_slot));
    gt_core_holder_destroy(game, holder_slot);
    return gt_core_holder_destroy(game, object_slot);
}

// func_0899F658(this): func_089BA5D4(this), then the smart pointers +0x160..+0x16C reset.
GT_FUNCTION(0x0899F658u, func_0899F658, Void, (Game &game, u32 self)) {
    constexpr u32 kNullValue = 0x08CF6ED8u;
    {
        Frame frame(game, 0x40u);
        (void)func_089BA5D4(game, self);
    }
    {
        std::initializer_list<u32> offsets = {352u, 356u, 360u, 364u};
        Frame frame(game, 0x40u);
        u32 slot = static_cast<u32>(offsets.size() - 1u) * 4u;
        for (const u32 offset : offsets) {
            const u32 temporary = frame.at(slot);
            (void)func_08A76AAC(game, temporary, kNullValue);
            if (self + offset != temporary) (void)gt_core_holder_reset(game, self + offset, word(game, temporary));
            gt_core_holder_destroy(game, temporary);
            slot -= 4u;
        }
    }
}

// func_0899F8F4(this, x): func_08A00FA4(this, x) and the pending steps (flags +0x13C bits 5 / 6:
// func_0899F764 / func_0899F82C); then, with a track (+0x158) and a thumb (+0x15C), the scroll position
// eases (func_08B29034 of +0x140 towards +0x120 at 0.3) and the thumb is placed at its share of the free
// length along the axis func_0899D3CC picks (sizes func_0896A35C, position func_0896A9C4).
GT_FUNCTION(0x0899F8F4u, func_0899F8F4, Void, (Game &game, u32 self, u32 x)) {
    Frame frame(game, 0x30u);
    (void)func_08A00FA4(game, self, x);
    if ((word(game, self + 316u) & 32u) != 0u) {
        put(game, self + 316u, word(game, self + 316u) & ~32u);
        (void)func_0899F764(game, self, x);
    }
    if ((word(game, self + 316u) & 64u) != 0u) {
        put(game, self + 316u, word(game, self + 316u) & ~64u);
        (void)func_0899F82C(game, self, x);
    }
    const u32 track = word(game, self + 344u);
    if (track == 0u || word(game, self + 348u) == 0u) return;
    const auto length = [&](u32 widget) {
        const bool horizontal = func_0899D3CC(game, self) != 0u;
        (void)func_0896A35C(game, widget, 0u, 0u, horizontal ? frame.at(0u) : 0u, horizontal ? 0u : frame.at(0u));
        return float_at(game, frame.at(0u));
    };
    const float track_length = length(track);
    const float thumb_length = length(word(game, self + 348u));
    (void)func_08B29034(game, self + 320u, float_at(game, self + 288u), std::bit_cast<float>(0x3E99999Au));
    const float low = float_at(game, self + 300u);
    const float range = float_at(game, self + 304u) - low;
    if (!(0.0f < range)) return;
    const float offset = hot::psp_mul((float_at(game, self + 328u) - low) / range, track_length - thumb_length);
    const bool horizontal = func_0899D3CC(game, self) != 0u;
    put_float(game, frame.at(0u), offset);
    (void)func_0896A9C4(game, word(game, self + 348u), horizontal ? frame.at(0u) : 0u, horizontal ? 0u : frame.at(0u), 0u, 0u);
}

GT_FUNCTION(0x0899FCC8u, func_0899FCC8, Void, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    answer = word(game, a0 + 0x13Cu) & 8u;
    if (answer != 0u) return;
    func_0899FAB0(game, a0, a1);
}

} // namespace gt::game
