// Functions from 089E0000 on, in address order.
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// func_089E008C(this, p): bit 9 of +0x1B0 = func_08B20A54(&key, *p, 0) for key = func_08B20920(&key,
// the name at 0x08C8D41C).
GT_FUNCTION(0x089E008Cu, func_089E008C, Void, (Game &game, u32 self, u32 p)) {
    u32 kept_v1 = 0u;
    Frame frame(game, 0x20u);
    (void)func_08B20920(game, frame.at(0u), 0x08C8D41Cu);
    const u32 found = func_08B20A54(game, frame.at(0u), word(game, p), 0u);
    kept_v1 = (word(game, self + 0x1B0u) & ~0x200u) | ((found & 1u) << 9);
    put(game, self + 0x1B0u, kept_v1);
}

// func_089E00E4(this) -> the flags +0x1B0 with bit 6 set when the two boxes agree (each pair within
// 2^-23: +0x1E8/+0x200, +0x1EC/+0x1F4, +0x1F0/+0x1F8, +0x1FC/+0x204).
GT_FUNCTION(0x089E00E4u, func_089E00E4, Word, (Game &game, u32 self)) {
    const float epsilon = std::bit_cast<float>(0x34000000u);
    const auto apart = [&](u32 a, u32 b) {
        const float d = std::bit_cast<float>(std::bit_cast<u32>(float_at(game, self + a) - float_at(game, self + b)) & 0x7FFFFFFFu);
        return epsilon <= d;
    };
    const bool agree = !apart(488u, 512u) && !apart(492u, 500u) && !apart(496u, 504u) && !apart(508u, 516u);
    const u32 flags = (word(game, self + 432u) & ~0x40u) | (agree ? 0x40u : 0u);
    put(game, self + 432u, flags);
    return flags;
}

GT_FUNCTION(0x089E0270u, func_089E0270, Word, (Game &game, u32 first, u32 second, u32 third)) {
    (void)first;
    (void)second;
    (void)third;
    put8(game, first + 0x20Bu, third);
    put8(game, first + 0x20Au, second);
    return func_089E0188(game, first);
}

GT_FUNCTION(0x089E027Cu, func_089E027C, Word, (Game &game, u32 first, u32 second, u32 third)) {
    (void)first;
    (void)second;
    (void)third;
    put8(game, first + 0x209u, third);
    put8(game, first + 0x208u, second);
    return func_089E0188(game, first);
}

// func_089E0288(this): func_0896B0E4(this), the virtual +0x230 (this, 1), then func_089E00E4(this).
GT_FUNCTION(0x089E0288u, func_089E0288, Word, (Game &game, u32 self, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        (void)func_0896B0E4(game, self, a1);
        call_pointer(game, word(game, word(game, self) + 0x230u), {self, 1u});
    }
    return func_089E00E4(game, self);
}

// Base step, then forwards the three option bits of +0x1B0 when the name at +0x1A4 is not empty.
GT_FUNCTION(0x089E0478u, func_089E0478, Word, (Game &game, u32 self)) {
    const u32 name = self + 0x1A4u;
    u32 handle;
    u32 options;
    {
        Frame frame(game, 0x10u);
        func_089BA59C(game, self);
        const u32 length = word(game, word(game, self + 0x1A4u) - 0xCu);
        if (length == 0u) return length;
        handle = func_089BD4DC(game, self);
        options = word(game, self + 0x1B0u);
    }
    return func_089A5614(game, handle, name, (options >> 3) & 1u, (options >> 2) & 1u, (options >> 1) & 1u);
}

GT_FUNCTION(0x089E04ECu, func_089E04EC, Word, (Game &game, u32 a0)) {
    put(game, a0 + 0x228u, 1u);
    return 1u;
}

// Stores the two floats at a2/a2+4 into the 8-byte record at 0x1E0 + index*8 of self (the index being a1);
// then jumps to func_089E00E4 with v0 = that record, f0 the second float and f1 the first.
GT_FUNCTION(0x089E0550u, func_089E0550, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    float kept_f0 = 0.0f;
    float kept_f1 = 0.0f;
    kept_f1 = float_at(game, a2);
    const u32 offset = (a1 << 3) + 0x1E0u;
    const u32 record = a0 + offset;
    put(game, record + 8u, bits_of(kept_f1));
    kept_f0 = float_at(game, a2 + 4u);
    put(game, record + 0xCu, bits_of(kept_f0));
    func_089E00E4(game, a0);
}

// func_089E0570(out, source) -> out, after func_089E4C24(out, &source->member20C) under a lock.
GT_FUNCTION(0x089E0570u, func_089E0570, Void, (Game &game, u32 out, u32 source)) {
    constexpr u32 kCopyLock = 0x08CF55FCu;
    Frame frame(game, 0x10u);
    (void)gt_libc_page_heap_heap_lock(game, kCopyLock);
    (void)func_089E4C24(game, out, source + 0x20Cu);
    (void)gt_libc_page_heap_heap_unlock(game, kCopyLock);
}

// --- func_089E0B3C ---
// 0x089E0B3C (a0 = an object, a1 = a value object, a2 = a mode): with a zero mode nothing happens. The object's state
// (func_08A06EC8) picks the shape. State 1: the value's slot 0x108 is called with func_08A06E94(a0, 0)'s answer, then
// with flag 0x20 set, flag 0x40 clear, or |a0->+0x11C| at least 1.1920929e-07 the detail call func_089E0768 runs with
// no matrix (a3 = 0) and mode = (a0->+0x1A0 >> 6) & 3; otherwise func_089A8B20(a1, a1) gives a vector whose |+4| and
// |+0xC| are compared the same way, the last case being func_089E02C4(a0, a1, a2, mode). State 4: a frame 4x4 identity
// (func_089641C4 from func_08A06E94(a0, 0..3)) is passed to func_089E0768 as a3, with mode as t0. (On the one path
// where the asm jumps into the detail call past `a0 = a0`, a0 is the virtual callee's leftover — modelled as ctx.gpr[4].)
GT_FUNCTION(0x089E0B3Cu, func_089E0B3C, Void, (Game &game, u32 self, u32 value, u32 mode)) {
    Frame frame(game, 0x70u);
    if (mode == 0u) return;
    constexpr float kEpsilon = std::bit_cast<float>(0x34000000u);
    const auto detail = [&](u32 matrix, u32 first) {
        func_089E0768(game, first, value, mode, matrix, (word(game, self + 0x1A0u) >> 6) & 3u, 0.0f, 0.0f);
    };
    if (func_08A06EC8(game, self) != 1u) {
        if (func_08A06EC8(game, self) != 4u) return;
        for (u32 at = frame.at(0u); at != frame.at(0x40u); at += 0x10u) {
            put_float(game, at, 1.0f);
            put_float(game, at + 4u, 1.0f);
            put_float(game, at + 8u, 1.0f);
            put_float(game, at + 0xCu, 1.0f);
        }
        for (u32 index = 0u; index < 4u; ++index) {
            const u32 answer = func_08A06E94(game, self, index);
            func_089641C4(game, frame.at(index * 0x10u), answer);
        }
        detail(frame.at(0u), self);
        return;
    }
    const u32 entry = word(game, word(game, value) + 0x108u);
    const u32 argument_value = func_08A06E94(game, self, 0u);
    call_pointer(game, entry, {value, argument_value});
    const u32 flags = word(game, self + 0x1A0u);
    if ((flags & 0x20u) != 0u) {
        detail(0u, self);
        return;
    }
    if ((word(game, self + 0x1B0u) & 0x40u) == 0u) {
        detail(0u, self);
        return;
    }
    if (kEpsilon <= std::fabs(float_at(game, self + 0x11Cu))) {
        detail(0u, value);  // the asm reuses a0 as the virtual callee left it
        return;
    }
    const u32 result = func_089A8B20(game, value);
    if (kEpsilon <= std::fabs(float_at(game, result + 4u))) {
        detail(0u, self);
        return;
    }
    if (kEpsilon <= std::fabs(float_at(game, result + 0xCu))) {
        detail(0u, self);
        return;
    }
    func_089E02C4(game, self, value, mode, (word(game, self + 0x1A0u) >> 6) & 3u);
}

// func_089E0E68(this, a1): three optional children at this[0x210], this[0x220] and this[0x218]: the first one must answer its virtual slot 0x28 (else the function ends with
// v0 = 0); then func_089E0D60(this, a1, second) when the second exists and answers slot 0x28; func_089E0B3C(this, a1, first) always; and the tail call
// func_089E0DE4(this, a1, third) when the third exists and answers slot 0x28.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a missing first child (v0 untouched, v1 = 0), a first child answering 0 on slot 0x28 (v0 = 0), and the second and third children (the `beqz` lands on the next step / the epilogue; func_089E0D60 after the second's slot-0x28 check, the tail call func_089E0DE4 after the third's). Every compared case has only the first child.
GT_FUNCTION(0x089E0E68u, func_089E0E68, Void, (Game &game, u32 self, u32 other)) {
    {
        Frame frame(game, 0x10u);
        const u32 first = word(game, self + 0x210u);
        if (first == 0u) return;
        if (call_pointer(game, word(game, word(game, first) + 0x28u), {first}).v0 == 0u) return;
        const u32 second = word(game, self + 0x220u);
        if (second != 0u) {
            if (call_pointer(game, word(game, word(game, second) + 0x28u), {second}).v0 != 0u)
                func_089E0D60(game, self, other, word(game, self + 0x220u));
        }
        func_089E0B3C(game, self, other, word(game, self + 0x210u));
        const u32 third = word(game, self + 0x218u);
        if (third == 0u) return;
        if (call_pointer(game, word(game, word(game, third) + 0x28u), {third}).v0 == 0u) return;
    }
    func_089E0DE4(game, self, other, word(game, self + 0x218u));
}

GT_FUNCTION(0x089E0FECu, func_089E0FEC, Word, (Game &game, u32 self, u32 slot)) {
    u32 result = 0u;
    result = 0u;
    Frame frame(game, 0x10u);
    const u32 obj = word(game, slot);
    if (obj != 0u) {
        const u32 r = func_089DF9F0(game);
        if ((result = gt_game_isInstanceOf(game, obj, r)) != 0u) {
            gt_core_holder_reset(game, self, word(game, slot));
            return 1u;
        }
    }
    return result;
}

GT_FUNCTION(0x089E1058u, func_089E1058, Word, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_089DF9F0(game);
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

GT_FUNCTION(0x089E1104u, func_089E1104, Void, (Game &game, u32 out, u32 source)) {
    func_08A0815C(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_089E1058(game, out, source);
}

GT_FUNCTION(0x089E1144u, func_089E1144, Word, (Game &game, u32 self, u32 name)) {
    {
        Frame frame(game, 0x10u);
        func_08A0815C(game, self, 0x08CF6ED8u);
    }
    return func_089E1058(game, self, name);
}

GT_FUNCTION(0x089E1184u, func_089E1184, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0816C(game, a0, a1);
}

GT_FUNCTION(0x089E118Cu, func_089E118C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0816C(game, a0, a1);
}

GT_FUNCTION(0x089E1194u, func_089E1194, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0815C(game, a0, a1);
}

GT_FUNCTION(0x089E119Cu, func_089E119C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0815C(game, a0, a1);
}

// Calls a float getter of the script object and sets two values (1.0 and the result) on the target.
GT_FUNCTION(0x089E11A4u, func_089E11A4, Void, (Game &game, u32, u32 a1, u32 count, u32 holder)) {
    Frame frame(game, 0x30u);
    if (static_cast<s32>(count) <= 0) return;
    func_089E1104(game, frame.at(0x0u), a1);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 table = word(game, object);
    const float answer = call_pointer(game, word(game, table + 0x54u), {object}).f0;
    const float value = answer;
    const u32 target = word(game, frame.at(0x0u));
    put_float(game, frame.at(0xCu), 1.0f);
    put_float(game, frame.at(0x10u), value);
    put(game, frame.at(0x4u), 0u);
    put_float(game, frame.at(0x8u), value);
    if (target == 0u) gt_core_null_object_check(game);
    func_089E0550(game, target, 0u, frame.at(0x4u));
    const u32 again = word(game, frame.at(0x0u));
    if (again == 0u) gt_core_null_object_check(game);
    func_089E0550(game, again, 1u, frame.at(0xCu));
    gt_core_holder_destroy(game, frame.at(0x0u));
}

// func_089E17B8(out, _, mode, holder): bit 1 of +0x1B0 of the object func_089E1104 gives — read as a bool value
// (mode 0) or set from the held object's virtual +0x30 (mode 1).
GT_FUNCTION(0x089E17B8u, func_089E17B8, Void, (Game &game, u32 out, u32 a1, u32 mode, u32 holder)) {
    Frame frame(game, 0x20u);
    if (mode == 0u) {
        (void)func_089E1104(game, frame.at(4u), a1);
        const u32 object = word(game, frame.at(4u));
        if (object == 0u) (void)gt_core_null_object_check(game);
        (void)adhoc_new_bool_object(game, frame.at(8u), (word(game, object + 432u) >> 1) & 1u);
        if (out != frame.at(8u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(8u)));
        (void)gt_core_holder_destroy(game, frame.at(8u));
        gt_core_holder_destroy(game, frame.at(4u));
    } else if (mode == 1u) {
        (void)func_089E1104(game, frame.at(0u), a1);
        const u32 object = word(game, frame.at(0u));
        if (object == 0u) (void)gt_core_null_object_check(game);
        const u32 source = word(game, holder);
        if (source == 0u) (void)gt_core_null_object_check(game);
        const u32 value = call_pointer(game, word(game, word(game, source) + 0x30u), {source}).v0;
        put(game, object + 432u, (word(game, object + 432u) & ~2u) | ((value & 1u) << 1));
        gt_core_holder_destroy(game, frame.at(0u));
    }
}

// func_089E1ABC(this): after func_0896D6A4, clears +0x224 / +0x228 and resets the six textures
// +0x20C..+0x220 to null values (func_089E4C14).
GT_FUNCTION(0x089E1ABCu, func_089E1ABC, Void, (Game &game, u32 self, u32 a1)) {
    constexpr u32 kNullValue = 0x08CF6ED8u;
    Frame frame(game, 0x40u);
    (void)func_0896D6A4(game, self, a1);
    put(game, self + 548u, 0u);
    put(game, self + 552u, 0u);
    for (const auto [member, slot] : {std::pair{528u, 20u}, std::pair{524u, 16u}, std::pair{536u, 12u}, std::pair{532u, 8u},
                                      std::pair{544u, 4u}, std::pair{540u, 0u}}) {
        (void)func_089E4C14(game, frame.at(slot), kNullValue);
        if (self + member != frame.at(slot)) (void)gt_core_holder_reset(game, self + member, word(game, frame.at(slot)));
        gt_core_holder_destroy(game, frame.at(slot));
    }
}

// func_089E1C90(self, flag): three value objects are copied from self + 0x20C / +0x214 / +0x21C into frame +0x18 / +0x1C /
// +0x20 (func_089E4C24). For each of the three strings at self + 0x1A4 / +0x1A8 / +0x1AC, when `flag` is set or the copied
// object's first word is zero: an empty string gives a fresh value (func_089E4C14(temp, 0x08CF6ED8)), a non-empty one
// func_089A50A0(temp, func_089BD4DC(self), &string, bit 3, bit 2, bit 1 of self->+0x1B0); the result is assigned to the
// copy. Then under the lock 0x08CF55FC the three copies are assigned back (skipped when they are the same objects),
// self->+0x224 = 1, and the copies are destroyed.
GT_FUNCTION(0x089E1C90u, func_089E1C90, Word, (Game &game, u32 self, u32 a1)) {
    const u32 flag = a1 & 0xFFu;
    Frame frame(game, 0x60u);
    const u32 first = frame.at(0x18u);
    const u32 second = frame.at(0x1Cu);
    const u32 third = frame.at(0x20u);
    const u32 lock = 0x08CF55FCu;
    func_089E4C24(game, first, self + 0x20Cu);
    func_089E4C24(game, second, self + 0x214u);
    func_089E4C24(game, third, self + 0x21Cu);
    const auto rebuild = [&](u32 copy, u32 string_slot, u32 full_temporary, u32 empty_temporary) {
        if (flag == 0u && word(game, copy) != 0u) return;
        if (word(game, word(game, string_slot) - 0xCu) == 0u) {
            func_089E4C14(game, empty_temporary, 0x08CF6ED8u);
            gt_core_holder_reset(game, copy, word(game, empty_temporary));
            gt_core_holder_destroy(game, empty_temporary);
            return;
        }
        const u32 owner = func_089BD4DC(game, self);
        const u32 bits = word(game, self + 0x1B0u);
        func_089A50A0(game, full_temporary, owner, string_slot, (bits >> 3) & 1u, (bits >> 2) & 1u, (bits >> 1) & 1u);
        gt_core_holder_reset(game, copy, word(game, full_temporary));
        gt_core_holder_destroy(game, full_temporary);
    };
    rebuild(first, self + 0x1A4u, frame.at(0x14u), frame.at(0x10u));
    rebuild(second, self + 0x1A8u, frame.at(0xCu), frame.at(8u));
    rebuild(third, self + 0x1ACu, frame.at(4u), frame.at(0u));
    gt_libc_page_heap_heap_lock(game, lock);
    if (self + 0x20Cu != first) gt_core_holder_reset(game, self + 0x20Cu, word(game, first));
    if (self + 0x214u != second) gt_core_holder_reset(game, self + 0x214u, word(game, second));
    if (self + 0x21Cu != third) gt_core_holder_reset(game, self + 0x21Cu, word(game, third));
    put(game, self + 0x224u, 1u);
    gt_libc_page_heap_heap_unlock(game, lock);
    gt_core_holder_destroy(game, third);
    gt_core_holder_destroy(game, second);
    return gt_core_holder_destroy(game, first);
}

// func_089E1F4C(this, const panel *source): copy — base func_08A09F84, the three strings +0x1A4..+0x1AC,
// flag bits 1-5 and 7-9 of +0x1B0, the block +0x1C0 (func_089641C4, +0x1D0), ten words +0x1E0.. and four
// bytes +0x208...
GT_FUNCTION(0x089E1F4Cu, func_089E1F4C, Void, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x20u);
    (void)func_08A09F84(game, self, source);
    if (source == 0u) return;
    for (const u32 at : {420u, 424u, 428u}) (void)func_08B855E0(game, self + at, source + at);
    u32 flags = word(game, self + 432u);
    for (const unsigned bit : {1u, 2u, 3u, 4u, 5u, 7u, 8u, 9u}) {
        flags = (flags & ~(1u << bit)) | (((word(game, source + 432u) >> bit) & 1u) << bit);
        put(game, self + 432u, flags);
    }
    if (self + 448u != source + 448u) {
        (void)func_089641C4(game, self + 448u, source + 448u);
        put(game, self + 464u, word(game, source + 464u));
    }
    for (u32 at = 480u; at <= 516u; at += 4u) put(game, self + at, word(game, source + at));
    for (u32 at = 520u; at <= 523u; ++at) put8(game, self + at, u8_at(game, source + at));
}

// func_089E20D0(this): constructor — base func_08A08C20, vtables 0x08CBC4E0 / 0x08CBC71C, flags +0x1B0
// (bits 3-5 and 7-9 cleared, 0x46 set), three empty strings, the null values +0x20C..+0x220 (func_089E4C14),
// scales 1 and the rest cleared.
GT_FUNCTION(0x089E20D0u, func_089E20D0, Void, (Game &game, u32 self)) {
    constexpr u32 kEmptyString = 0x08D74FDCu;
    constexpr u32 kNullValue = 0x08CF6ED8u;
    Frame frame(game, 0x10u);
    (void)func_08A08C20(game, self);
    const u32 flags = word(game, self + 432u);
    put(game, self, 0x08CBC4E0u);
    put(game, self + 56u, 0x08CBC71Cu);
    put(game, self + 428u, kEmptyString);
    put(game, self + 432u, ((flags & ~0x38u) | 70u) & ~0x380u);
    put(game, self + 420u, kEmptyString);
    put(game, self + 424u, kEmptyString);
    put(game, self + 448u, 0u);
    put(game, self + 464u, 0xFFFFFFFFu);
    put_float(game, self + 460u, 1.0f);
    for (const u32 at : {452u, 456u, 480u, 484u}) put(game, self + at, 0u);
    put8(game, self + 521u, 1u);
    put8(game, self + 520u, 1u);
    put8(game, self + 522u, 0u);
    put8(game, self + 523u, 0u);
    for (u32 at = 524u; at <= 544u; at += 4u) (void)func_089E4C14(game, self + at, kNullValue);
    put_float(game, self + 516u, 1.0f);
    put(game, self + 548u, 1u);
    for (const u32 at : {552u, 488u, 492u}) put(game, self + at, 0u);
    put_float(game, self + 496u, 1.0f);
    put(game, self + 500u, 0u);
    put_float(game, self + 504u, 1.0f);
    put_float(game, self + 508u, 1.0f);
    put(game, self + 512u, 0u);
}

GT_FUNCTION(0x089E2350u, func_089E2350, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x230u, 0x4u);
    func_089E2210(game, object);
    put(game, frame.at(0u), object);
    func_08A0815C(game, out, frame.at(0u));
}

GT_FUNCTION(0x089E23A0u, func_089E23A0, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_089E2350(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

// 0x089E23E0 (size 0x230): func_089E2210, then func_08A0815C(this, &block).
GT_FUNCTION(0x089E23E0u, func_089E23E0, Word, (Game &game, u32 container)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x230u, 4u);
    func_089E2210(game, object);
    put(game, frame.at(0u), object);
    return func_08A0815C(game, container, frame.at(0u));
}

// Script-binding setup of the class object `self`: lets its virtual +0x108 use the class name, takes the shared object of
// 0x08A06E14 into self+0x38 and registers the methods and properties (name, handlers).
GT_FUNCTION(0x089E2860u, func_089E2860, Word, (Game &game, u32 self)) {
    Frame frame(game, 0xC0u);

    const u32 table = word(game, self);
    const u32 method = word(game, table + 0x108u);
    func_08B85EB8(game, frame.at(4u), 0x08CA77A4u, frame.at(1u));
    call_pointer(game, method, {self, frame.at(4u)});

    const u32 text = word(game, frame.at(4u));
    const u32 header = text - 0xCu;
    if (header != 0x08D74FD0u && static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) <= 0) func_08B8542C(game, header);

    const u32 shared = func_08A06E14(game);
    if (shared != 0u) gt_core_object_retain_weak(game, shared);
    const u32 previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, shared);

    const auto bind_function = [&](u32 name, u32 handler) { func_08B87108(game, self, name, handler); };
    const auto bind_property = [&](u32 name, u32 handler) { func_08B878E8(game, self, name, handler, handler); };
    const auto bind_setter = [&](u32 name, u32 handler) { func_08BEEBB4(game, self, name, 0u, handler); };
    // Two constant word pairs are copied to the stack and passed by address.
    const auto copy_pairs = [&](u32 slot_a, u32 source_a, u32 slot_b, u32 source_b) {
        const u32 high_a = word(game, source_a + 4u), high_b = word(game, source_b + 4u);
        const u32 low_a = word(game, source_a), low_b = word(game, source_b);
        put(game, frame.at(slot_a), low_a);
        put(game, frame.at(slot_a + 4u), high_a);
        put(game, frame.at(slot_b), low_b);
        put(game, frame.at(slot_b + 4u), high_b);
    };

    func_08B8850C(game, self, 0x08CF6F14u, 0x089E23A0u);
    bind_function(0x08CA7838u, 0x089E3334u);
    bind_function(0x08CA7848u, 0x089E3334u);
    const u32 high = word(game, 0x08C8D604u), low = word(game, 0x08C8D600u);
    put(game, frame.at(0xACu), high);
    put(game, frame.at(0xA8u), low);
    func_08C08714(game, self, 0x08CA7858u, frame.at(0xA8u));
    bind_property(0x08CA761Cu, 0x089E3334u);
    bind_property(0x08CA7864u, 0x089E30BCu);
    bind_property(0x08CA7874u, 0x089E35ACu);
    bind_setter(0x08CA7880u, 0x089E2788u);
    bind_property(0x08CA765Cu, 0x089E17B8u);
    bind_property(0x08CA766Cu, 0x089E18BCu);
    bind_property(0x08CA7664u, 0x089E19BCu);
    bind_setter(0x08CA788Cu, 0x089E11A4u);
    bind_setter(0x08CA789Cu, 0x089E126Cu);
    bind_setter(0x08CA78ACu, 0x089E1334u);
    bind_setter(0x08CA78BCu, 0x089E13FCu);
    copy_pairs(0xA0u, 0x08C8D5F8u, 0x98u, 0x08C8D5F0u);
    func_08C08434(game, self, 0x08CA76BCu, frame.at(0xA0u), frame.at(0x98u));
    copy_pairs(0x90u, 0x08C8D5E8u, 0x88u, 0x08C8D5E0u);
    func_08C08434(game, self, 0x08CA76CCu, frame.at(0x90u), frame.at(0x88u));
    copy_pairs(0x80u, 0x08C8D5D8u, 0x78u, 0x08C8D5D0u);
    func_08C08434(game, self, 0x08CA76DCu, frame.at(0x80u), frame.at(0x78u));
    copy_pairs(0x70u, 0x08C8D5C8u, 0x68u, 0x08C8D5C0u);
    func_08C085B0(game, self, 0x08CA76ECu, frame.at(0x70u), frame.at(0x68u));
    copy_pairs(0x60u, 0x08C8D5B8u, 0x58u, 0x08C8D5B0u);
    func_08C082B8(game, self, 0x08CA76FCu, frame.at(0x60u), frame.at(0x58u));
    copy_pairs(0x50u, 0x08C8D5A8u, 0x48u, 0x08C8D5A0u);
    func_08C082B8(game, self, 0x08CA7708u, frame.at(0x50u), frame.at(0x48u));
    bind_function(0x08CA78CCu, 0x089E14C4u);
    copy_pairs(0x40u, 0x08C8D598u, 0x38u, 0x08C8D590u);
    func_08C08434(game, self, 0x08CA7694u, frame.at(0x40u), frame.at(0x38u));
    copy_pairs(0x30u, 0x08C8D588u, 0x28u, 0x08C8D580u);
    func_08C08434(game, self, 0x08CA76A8u, frame.at(0x30u), frame.at(0x28u));
    copy_pairs(0x20u, 0x08C8D578u, 0x18u, 0x08C8D570u);
    func_08C082B8(game, self, 0x08CA7714u, frame.at(0x20u), frame.at(0x18u));
    copy_pairs(0x10u, 0x08C8D568u, 0x08u, 0x08C8D560u);
    return func_08C082B8(game, self, 0x08CA771Cu, frame.at(0x10u), frame.at(0x08u));
}

GT_FUNCTION(0x089E2ED4u, func_089E2ED4, Void, (Game &game)) {
    const u32 argument_value = word(game, 0x08D76E7Cu + 0x8u);
    func_08BE9B60(game, 0x08D76E7Cu, argument_value);
}

GT_FUNCTION(0x089E2F24u, func_089E2F24, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 list = func_08C0919C(game);
    func_08BE9B60(game, list, word(game, list + 8u));
    put(game, list + 0x10u, list + 4u);
    put(game, list + 0x14u, 0u);
    put(game, list + 0xCu, list + 4u);
    put(game, list + 8u, 0u);
    return list + 4u;
}

GT_FUNCTION(0x089E2F68u, func_089E2F68, Void, (Game &game)) {
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = func_08C0919C(game);
    }
    func_089E2DB0(game, object);
}

} // namespace gt::game
