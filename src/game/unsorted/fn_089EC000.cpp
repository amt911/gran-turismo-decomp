// Functions from 089EC000 on, in address order.
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Increments the counter at +0x20.
GT_FUNCTION(0x089EC778u, func_089EC778, Word, (Game &game, u32 object)) {
    const u32 count = word(game, object + 0x20u) + 1u;
    put(game, object + 0x20u, count);
    return count;
}

// Decrements the counter at +0x20.
GT_FUNCTION(0x089EC788u, func_089EC788, Word, (Game &game, u32 object)) {
    const u32 count = word(game, object + 0x20u) - 1u;
    put(game, object + 0x20u, count);
    return count;
}

GT_FUNCTION(0x089EC798u, func_089EC798, Void, (Game &game, u32 a0)) {
    u32 answer = 0u;
    u32 kept_r25 = 0u;
    const u32 object = word(game, a0 + 0x10u);
    if (object == 0u) return;
    answer = word(game, object);
    kept_r25 = word(game, answer + 0x11Cu);
    call_address(game, kept_r25, {object});
}

// func_089ECAE0(this, holder): constructor of a text reader — vtable 0x08CCFA30, the source's two names
// (its virtual +0x108 into +0x4 / +0x8), line 1, the source value +0x10 (func_08A71E28), the rest cleared.
GT_FUNCTION(0x089ECAE0u, func_089ECAE0, Void, (Game &game, u32 self, u32 holder)) {
    put(game, self, 0x08CCFA30u);
    Frame frame(game, 0x10u);
    for (const u32 at : {4u, 8u}) {
        const u32 source = word(game, holder);
        if (source == 0u) (void)gt_core_null_object_check(game);
        (void)call_address(game, word(game, word(game, source) + 264u), {self + at, source});
    }
    put(game, self + 12u, 1u);
    (void)func_08A71E28(game, self + 16u, holder);
    put(game, self + 28u, 0u);
    put(game, self + 24u, 0u);
    put(game, self + 20u, 0u);
    put8(game, self + 44u, 0u);
    put(game, self + 32u, 0u);
    put8(game, self + 36u, 0u);
    put(game, self + 40u, 0u);
}

// 0x204 (0x089ECBAC, a0 = object, a1 = a source object): stores the vtable 0x08CCFA30 at +0, runs the source's virtual
// +0x108 twice - on the word at word(a1) with this+4, then with this+8 (an assert 0x08A5BB7C(0x08CA7CD0) when it is
// null) - sets +0xC to 1, 0x08A71E28(this + 0x10, a1), and clears +0x14..+0x1C, the byte at +0x24, +0x20, +0x28 and the
// byte at +0x2C. v0 = this + 0x14.
GT_FUNCTION(0x089ECBACu, func_089ECBAC, Word, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CCFA30u);
    const u32 first = word(game, source);
    if (first == 0u) gt_core_null_object_check(game);
    call_pointer(game, word(game, word(game, first) + 0x108u), {self + 4u, first});
    const u32 second = word(game, source);
    if (second == 0u) gt_core_null_object_check(game);
    call_pointer(game, word(game, word(game, second) + 0x108u), {self + 8u, second});
    put(game, self + 0xCu, 1u);
    func_08A71E28(game, self + 0x10u, source);
    const u32 block = self + 0x14u;  // the asm keeps this+0x14 in v0 and clears +8 / +4 of it
    put(game, block + 8u, 0u);
    put(game, block + 4u, 0u);
    put(game, self + 0x14u, 0u);
    put8(game, self + 0x2Cu, 0u);
    put(game, self + 0x20u, 0u);
    put8(game, self + 0x24u, 0u);
    put(game, self + 0x28u, 0u);
    return block;
}

// 0x089ECD64 (a0 = this): destructor of a container-like object: stores the vtable 0x08CCFA30, runs 0x089EC798(this), releases the vector at +0x14
// (0x08C0A850 over [+0x14 .. +0x1C), then 0x08A5BC54 with the byte size when it is non-null), the member at +0x10, and two reference-counted
// strings at +8 and +4 (header at pointer - 0xC; count word at -4 via 0x08B60804, freed through 0x08B8542C when it is not above zero).
GT_FUNCTION(0x089ECD64u, func_089ECD64, Void, (Game &game, u32 self)) {
    u32 answer = 0u;
    Frame frame(game, 0x20u);
    const u32 members = self + 0x14u;
    put(game, self, 0x08CCFA30u);
    func_089EC798(game, self);
    func_08C0A850(game, word(game, self + 0x14u), word(game, members + 4u));
    const u32 begin = word(game, self + 0x14u);
    if (begin != 0u) func_08A5BC54(game, begin);
    gt_core_holder_destroy(game, self + 0x10u);
    const u32 empty = 0x08D74FD0u;
    u32 header = word(game, self + 8u) - 0xCu;
    if (header != empty) {
        const u32 count = func_08B60804(game, header + 8u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) func_08B8542C(game, header);
    }
    answer = word(game, self + 4u);
    header = answer - 0xCu;
    if (header != empty) {
        const u32 count = func_08B60804(game, header + 8u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) func_08B8542C(game, header);
    }
}

GT_FUNCTION(0x089ECF44u, func_089ECF44, Void, (Game &game, u32 self, u32, u32 a2)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08B88F44(game, self, a2);
    }
}

// 0x089ECF70 (a0 = object, a2 = its argument): a1 = a2 for the callee; v0 = the caller's a0 (kept in s0).
GT_FUNCTION(0x089ECF70u, func_089ECF70, Word, (Game &game, u32 self, u32, u32 a2)) {
    Frame frame(game, 0x10u);
    func_08B88F44(game, self, a2);
    return self;
}

GT_FUNCTION(0x089ECF9Cu, func_089ECF9C, Word, (Game &game)) {
    return word(game, 0x08CF579Cu);
}

GT_FUNCTION(0x089ECFA8u, func_089ECFA8, Word, (Game &game)) {
    return func_089ECF9C(game);
}

GT_FUNCTION(0x089ECFB0u, func_089ECFB0, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF579Cu, answer);
    return result;
}

GT_FUNCTION(0x089ECFD4u, func_089ECFD4, Word, (Game &game)) {
    put(game, 0x08CF579Cu, 0u);
    return ((0x08CF579Cu + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x089ED020u, func_089ED020, Void, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        func_08993DEC(game, self, 0u);
        put(game, self + 0x38u, 0x08CC8EA0u);
        put(game, self, 0x08CC8C48u);
    }
}

GT_FUNCTION(0x089ED060u, func_089ED060, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF5788u, 0x08CA7CF8u, 0x150u, 0x089ECFB0u, 0x089ED4B4u, 0x089ECFD4u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x089ED0BCu, func_089ED0BC, Word, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, source);
    if (object == 0u) return 0u;
    const u32 type = func_089ECFA8(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, word(game, source));
    return 1u;
}

GT_FUNCTION(0x089ED1D4u, func_089ED1D4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08993BF4(game, a0, a1);
}

GT_FUNCTION(0x089ED1DCu, func_089ED1DC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08993BF4(game, a0, a1);
}

GT_FUNCTION(0x089ED1E4u, func_089ED1E4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08993C04(game, a0, a1);
}

GT_FUNCTION(0x089ED1ECu, func_089ED1EC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08993C04(game, a0, a1);
}

GT_FUNCTION(0x089ED1F4u, func_089ED1F4, Void, (Game &game, u32 out, u32 source)) {
    func_08993BF4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_089ED128(game, out, source);
}

// 0x089ED234: call 0x08993BF4(a0, 0x08CF6ED8); tail 0x089ED128(a0, a1).
GT_FUNCTION(0x089ED234u, func_089ED234, Word, (Game &game, u32 self, u32 other)) {
    {
        Frame frame(game, 0x10u);
        func_08993BF4(game, self, 0x08CF6ED8u);
    }
    return func_089ED128(game, self, other);
}

GT_FUNCTION(0x089ED2C4u, func_089ED2C4, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x150u, 0x4u);
    func_089ED020(game, object);
    put(game, frame.at(0u), object);
    func_08993BF4(game, out, frame.at(0u));
}

GT_FUNCTION(0x089ED314u, func_089ED314, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_089ED2C4(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

// Constructor step: installs both vtables, then jumps to the base step.
GT_FUNCTION(0x089ED354u, func_089ED354, Word, (Game &game, u32 self)) {
    put(game, self + 0x38u, 0x08CC8EA0u);
    put(game, self, 0x08CC8C48u);
    return func_08993ECC(game, self);
}

GT_FUNCTION(0x089ED370u, func_089ED370, Word, (Game &game, u32 self)) {
    put(game, self + 56u, 0x08CC8EA0u);
    put(game, self, 0x08CC8C48u);
    return func_08993ECC(game, self);
}

GT_FUNCTION(0x089ED38Cu, func_089ED38C, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self + 0x0u, 0x08CC8C48u);
        put(game, self + 0x38u, 0x08CC8EA0u);
        func_08993ECC(game, self);
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x089ED4C0u, func_089ED4C0, Word, (Game &game)) {
    return word(game, 0x08CF57B8u);
}

GT_FUNCTION(0x089ED4CCu, func_089ED4CC, Word, (Game &game)) {
    return func_089ED4C0(game);
}

GT_FUNCTION(0x089ED4D4u, func_089ED4D4, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF57B8u, answer);
    return result;
}

GT_FUNCTION(0x089ED4F8u, func_089ED4F8, Word, (Game &game)) {
    put(game, 0x08CF57B8u, 0u);
    return ((0x08CF57B8u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x089ED544u, func_089ED544, Void, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        func_089FE458(game, self, 0u);
        put(game, self + 0x38u, 0x08CC89B0u);
        put(game, self, 0x08CC8758u);
    }
}

GT_FUNCTION(0x089ED584u, func_089ED584, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF57A4u, 0x08CA7D68u, 0x140u, 0x089ED4D4u, 0x089ED9D8u, 0x089ED4F8u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x089ED5E0u, func_089ED5E0, Word, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, source);
    if (object == 0u) return 0u;
    const u32 type = func_089ED4CC(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, word(game, source));
    return 1u;
}

GT_FUNCTION(0x089ED6F8u, func_089ED6F8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FE8D8(game, a0, a1);
}

GT_FUNCTION(0x089ED700u, func_089ED700, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FE8D8(game, a0, a1);
}

GT_FUNCTION(0x089ED708u, func_089ED708, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FE8E8(game, a0, a1);
}

GT_FUNCTION(0x089ED710u, func_089ED710, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FE8E8(game, a0, a1);
}

GT_FUNCTION(0x089ED718u, func_089ED718, Void, (Game &game, u32 out, u32 source)) {
    func_089FE8D8(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_089ED64C(game, out, source);
}

GT_FUNCTION(0x089ED758u, func_089ED758, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_089FE8D8(game, self, 0x08CF6ED8u);
    }
    return func_089ED64C(game, self, argument_value);
}

GT_FUNCTION(0x089ED7E8u, func_089ED7E8, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x140u, 0x4u);
    func_089ED544(game, object);
    put(game, frame.at(0u), object);
    func_089FE8D8(game, out, frame.at(0u));
}

GT_FUNCTION(0x089ED838u, func_089ED838, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_089ED7E8(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

// Constructor step: installs both vtables, then jumps to the base step.
GT_FUNCTION(0x089ED878u, func_089ED878, Word, (Game &game, u32 self)) {
    put(game, self + 0x38u, 0x08CC89B0u);
    put(game, self, 0x08CC8758u);
    return func_089FE990(game, self);
}

GT_FUNCTION(0x089ED894u, func_089ED894, Word, (Game &game, u32 self)) {
    put(game, self + 56u, 0x08CC89B0u);
    put(game, self, 0x08CC8758u);
    return func_089FE990(game, self);
}

GT_FUNCTION(0x089ED8B0u, func_089ED8B0, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self + 0x0u, 0x08CC8758u);
        put(game, self + 0x38u, 0x08CC89B0u);
        func_089FE990(game, self);
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x089ED9E4u, func_089ED9E4, Word, (Game &game)) {
    return word(game, 0x08CF57E4u);
}

GT_FUNCTION(0x089ED9F0u, func_089ED9F0, Word, (Game &game)) {
    return func_089ED9E4(game);
}

GT_FUNCTION(0x089ED9F8u, func_089ED9F8, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF57E4u, answer);
    return result;
}

GT_FUNCTION(0x089EDA1Cu, func_089EDA1C, Word, (Game &game)) {
    put(game, 0x08CF57E4u, 0u);
    return ((0x08CF57E4u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x089EDA28u, func_089EDA28, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 612u, value);
}

GT_FUNCTION(0x089EDABCu, func_089EDABC, Word, (Game &, u32 self)) {
    return self + 568u;
}

GT_FUNCTION(0x089EDAC4u, func_089EDAC4, Word, (Game &, u32 self)) {
    return self + 572u;
}

// Advances a ping-pong animation value between 0 and 1, pausing or looping at the ends.
GT_FUNCTION(0x089EDACCu, func_089EDACC, Void, (Game &game, u32 self)) {
    const float speed = float_at(game, self + 0x25Cu);
    if (speed == 0.0f) return;
    const float position = speed + float_at(game, self + 0x258u);
    const float limit = static_cast<float>(static_cast<s32>(word(game, self + 0x264u)));
    const auto byte = [&game, self](u32 offset) { return static_cast<u32>(u8_at(game, self + offset)); };
    if (limit < position) {
        put_float(game, self + 0x258u, position);
        const u32 reverses = byte(0x261u);
        if (reverses != 0u) {
            put_float(game, self + 0x258u, limit);
            put_float(game, self + 0x25Cu, -speed);
            return;
        }
        const u32 loops = byte(0x260u);
        if (loops == 0u) {
            put_float(game, self + 0x25Cu, 0.0f);
            put_float(game, self + 0x258u, limit);
            return;
        }
        const u32 waited = word(game, self + 0xE68u) + 1u;
        const u32 over = static_cast<s32>(word(game, self + 0xE6Cu)) < static_cast<s32>(waited) ? 1u : 0u;
        put(game, self + 0xE68u, waited);
        if (over == 0u) {
            put_float(game, self + 0x258u, position - speed);
        } else {
            put_float(game, self + 0x258u, 1.0f);
            put(game, self + 0xE68u, 0u);
        }
        return;
    }
    put_float(game, self + 0x258u, position);
    if (!(position < 1.0f)) return;
    const u32 reverses = byte(0x261u);
    if (reverses != 0u) {
        put_float(game, self + 0x258u, 1.0f);
        put_float(game, self + 0x25Cu, -speed);
        return;
    }
    const u32 loops = byte(0x260u);
    if (loops == 0u) {
        put_float(game, self + 0x25Cu, 0.0f);
        put_float(game, self + 0x258u, 1.0f);
        return;
    }
    const u32 waited = word(game, self + 0xE68u) + 1u;
    const u32 over = static_cast<s32>(word(game, self + 0xE6Cu)) < static_cast<s32>(waited) ? 1u : 0u;
    put(game, self + 0xE68u, waited);
    if (over == 0u) {
        put_float(game, self + 0x258u, position - speed);
    } else {
        put_float(game, self + 0x258u, limit);
        put(game, self + 0xE68u, 0u);
    }
}

// func_089A8E94 with other constants:
GT_FUNCTION(0x089EDBD4u, func_089EDBD4, Float, (Game &game, u32 a0)) {
    return hot::psp_mul(float_at(game, a0 + 0x25Cu), 60.0f);
}

// Stores f12 / 60 at +0x25C.
GT_FUNCTION(0x089EDBE8u, func_089EDBE8, Void, (Game &game, u32 a0, float f0)) {
    const float frames = 60.0f;
    const float next_f0 = f0 / frames;
    put_float(game, a0 + 0x25Cu, next_f0);
}

GT_FUNCTION(0x089EDBFCu, func_089EDBFC, Word, (Game &game, u32 self, u32 pointer, u32 argument_value)) {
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

// Module event handler: (1, 0xFFFF) builds the static objects and registers eight name/handler pairs; (0, 0xFFFF) tears down.
GT_FUNCTION(0x089EDC38u, func_089EDC38, Void, (Game &game, u32 phase, u32 priority)) {
    if (phase == 1) {
        if (priority != 0xFFFF) return;
        Frame frame(game, 0x50);
        const u32 sp = frame.at(0);
        func_08A92114(game, 0x08CF57D0u, 0x08CA7E14u, 0xE70u, 0x089ED9F8u, 0x089EF564u, 0x089EDA1Cu);
        func_08B28D34(game, 0x08CF587Cu);
        func_08B20920(game, 0x08CF5874u, 0x08C8D7DCu);
        func_08B20920(game, 0x08CF586Cu, 0x08C8D7CCu);
        func_0897D534(game, 0x08CF57C0u, 0x08CA7E14u, 0x089EFE94u, 0x089EF234u);
        const auto add = [&](u32 pair_value, u32 slot, u32 object, u32 text) {
            const u32 high = word(game, pair_value + 4);
            const u32 low = word(game, pair_value);
            put(game, slot, low);
            put(game, slot + 4, high);
            func_08C0AAC4(game, object, text, slot);
        };
        add(0x08C8D838u, sp + 0x38, 0x08CF585Cu, 0x08CA7E20u);
        add(0x08C8D830u, sp + 0x30, 0x08CF584Cu, 0x08CA7E2Cu);
        add(0x08C8D828u, sp + 0x28, 0x08CF583Cu, 0x08CA7E38u);
        add(0x08C8D820u, sp + 0x20, 0x08CF582Cu, 0x08CA7E44u);
        add(0x08C8D818u, sp + 0x18, 0x08CF581Cu, 0x08CA7E50u);
        add(0x08C8D810u, sp + 0x10, 0x08CF580Cu, 0x08CA7E5Cu);
        add(0x08C8D808u, sp + 8, 0x08CF57FCu, 0x08CA7E68u);
        add(0x08C8D800u, sp, 0x08CF57ECu, 0x08CA7E78u);
        return;
    }
    if (phase == 0 && priority == 0xFFFF) func_08B28BE0(game);
}

// 0x089EDF44: the position of a value along a table of widths: the target is the mean of the first (n - 1) widths (words from
// +0xA6C, n = word +0x264) times (float +0x258 - 1); the result is 1 for each whole width the target passes plus the fraction of
// the one it falls in.
GT_FUNCTION(0x089EDF44u, func_089EDF44, Float, (Game &game, u32 object)) {
    const s32 count = static_cast<s32>(word(game, object + 0x264u));
    const s32 widths = count - 1;
    float sum = 0.0f;
    for (s32 index = 0; index < widths; ++index) sum = sum + float_at(game, object + 0xA6Cu + 4u * static_cast<u32>(index));
    const float mean = sum / static_cast<float>(count);
    const float target = hot::psp_mul(mean, float_at(game, object + 0x258u) - 1.0f);
    float result = 1.0f;
    float lower = 0.0f;
    for (s32 index = 0; index < widths; ++index) {
        const float width = float_at(game, object + 0xA6Cu + 4u * static_cast<u32>(index));
        const float upper = width + lower;
        if (target < upper) {
            result = result + (target - lower) / width;
            break;
        }
        lower = upper;
        result = result + 1.0f;
    }
    return result;
}

GT_FUNCTION(0x089EE028u, func_089EE028, Word, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_089ED9F0(game);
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

// func_089EE140(this, a1): func_089E119C(this, 0x08CF6ED8), then func_089EE028(this, a1).
GT_FUNCTION(0x089EE140u, func_089EE140, Void, (Game &game, u32 self, u32 second)) {
    {
        Frame frame(game, 0x10u);
        func_089E119C(game, self, 0x08CF6ED8u);
    }
    func_089EE028(game, self, second);
}

GT_FUNCTION(0x089EE180u, func_089EE180, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_089E119C(game, self, 0x08CF6ED8u);
    }
    return func_089EE028(game, self, argument_value);
}

GT_FUNCTION(0x089EE1C0u, func_089EE1C0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089E118C(game, a0, a1);
}

GT_FUNCTION(0x089EE1C8u, func_089EE1C8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089E118C(game, a0, a1);
}

GT_FUNCTION(0x089EE1D0u, func_089EE1D0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089E119C(game, a0, a1);
}

GT_FUNCTION(0x089EE1D8u, func_089EE1D8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089E119C(game, a0, a1);
}

// Looks up an entry and, when it is the tagged kind, loads it into the object.
GT_FUNCTION(0x089EE1E0u, func_089EE1E0, Word, (Game &game, u32, u32 a1, s32 index, u32 key)) {
    Frame frame(game, 0x20u);
    func_089EE140(game, frame.at(4u), a1);
    u32 object;
    if (index > 0) {
        func_08A449B8(game, frame.at(0u), key);
        u32 entry = word(game, frame.at(0u));
        if (entry == 0u) gt_core_null_object_check(game);
        entry = word(game, entry + 0x14u);
        gt_core_holder_destroy(game, frame.at(0u));
        if (entry != 0u) {
            if (word(game, entry) != 0x544E504Du) {
                return gt_core_holder_destroy(game, frame.at(4u));
            }
            const u32 loader = word(game, frame.at(4u));
            if (loader == 0u) gt_core_null_object_check(game);
            func_089EDA30(game, loader, entry + 8u);
        }
    }
    object = word(game, frame.at(4u));
    u32 checked = object;
    if (object == 0u) {
        gt_core_null_object_check(game);
        checked = word(game, frame.at(4u));
    }
    if (checked == 0u) gt_core_null_object_check(game);
    func_089EDEDC(game, object, word(game, checked + 0x264u));
    return gt_core_holder_destroy(game, frame.at(4u));
}

// func_089EE2E4(self): func_089E0288(self); then for each of the two strings self->+0x238 / +0x23C that is not empty,
// unless the object at +0x240 / +0x244 is set and its virtual slot 0x28 agrees, that object is rebuilt:
// func_089A50A0(temp, func_089BD4DC(self), &string, 0, 0, 1) makes a value object that goes there.
GT_FUNCTION(0x089EE2E4u, func_089EE2E4, Word, (Game &game, u32 self, u32 a1)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x20u);
    result = func_089E0288(game, self, a1);
    for (u32 part = 0u; part < 2u; ++part) {
        const u32 text = self + 0x238u + part * 4u;
        const u32 slot = self + 0x240u + part * 4u;
        answer = word(game, word(game, text) - 0xCu); result = answer;
        if (answer == 0u) continue;
        const u32 object = word(game, slot);
        if (object != 0u && (result = call_virtual(game, object, 0x28u, {object}).v0) != 0u) continue;
        const u32 temporary = frame.at(part == 0u ? 4u : 0u);
        const u32 owner = func_089BD4DC(game, self);
        func_089A50A0(game, temporary, owner, text, 0u, 0u, 1u);
        {
            if (slot != temporary) gt_core_holder_reset(game, slot, word(game, temporary));
            result = gt_core_holder_destroy(game, temporary);
        }
    }
    return result;
}

// func_089EE408(self): func_089E1ABC(self); then func_089E4C14(temp, 0x08CF6ED8) twice, the first value object going to
// self + 0x240 and the second to self + 0x244.
GT_FUNCTION(0x089EE408u, func_089EE408, Word, (Game &game, u32 self, u32 a1)) {
    constexpr u32 kSource = 0x08CF6ED8u;
    Frame frame(game, 0x30u);
    func_089E1ABC(game, self, a1);
    func_089E4C14(game, frame.at(4u), kSource);
    {
        u32 target = self + 0x240u;
        u32 temporary = frame.at(4u);
        if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
        gt_core_holder_destroy(game, temporary);
    }
    func_089E4C14(game, frame.at(0u), kSource);
    {
        u32 target = self + 0x244u;
        u32 temporary = frame.at(0u);
        if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
        return gt_core_holder_destroy(game, temporary);
    }
}

// 0x089EE49C (a0 = object, a1 = object with a vtable at +0x0). Builds three stack objects through
// 0x089E4BB8, asks the a1 object for a context (0x08A06E94) and calls its +0x108 method, releases
// each stack object whose virtual +0x28 says it is done, then dispatches on the int at +0x22C into
// one of four value writers; the tail releases the three objects and leaves v0 as the last release's.
GT_FUNCTION(0x089EE49Cu, func_089EE49C, Word, (Game &game, u32 self, u32 object)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x80u);

    answer = u8_at(game, self + 0xA68u); result = answer;
    if (answer != 0u) return result;

    const u32 temporary = frame.at(0x2Cu);
    const u32 scratch = frame.at(0x08u);

    const u32 method = word(game, word(game, object) + 0x108u);  // the first call's delay slot
    const u32 context_arg = func_08A06E94(game, self, 0u);
    low_word_before(game, context_arg); call_address(game, method, {object, context_arg});

    for (u32 slot = temporary; slot != frame.at(0x38u); slot += 4u) func_089E4BB8(game, slot);
    func_089E0570(game, frame.at(0x04u), self);
    {
        u32 temporary = frame.at(0x04u);
        if (temporary != temporary) gt_core_holder_reset(game, temporary, word(game, temporary));
        gt_core_holder_destroy(game, temporary);
    }

    if (frame.at(0x30u) != self + 0x240u)
        gt_core_holder_reset(game, frame.at(0x30u), word(game, self + 0x240u));
    if (frame.at(0x34u) != self + 0x244u)
        gt_core_holder_reset(game, frame.at(0x34u), word(game, self + 0x244u));

    // Drop the three stack objects whose virtual +0x28 answers 0, releasing each one.
    u32 index = 0u;
    u32 slot = temporary;
    do {
        const u32 element = word(game, slot);
        index += 1u;
        if (element != 0u) {
            const u32 alive = call_virtual(game, element, 0x28u, {element}).v0;
            if (alive == 0u) {
                func_089E4C14(game, frame.at(0x00u), 0x08CF6ED8u);
                {
                    u32 temporary = frame.at(0x00u);
                    if (slot != temporary) gt_core_holder_reset(game, slot, word(game, temporary));
                    gt_core_holder_destroy(game, temporary);
                }
            }
        }
        slot += 4u;
    } while (index != 3u);

    float scale = static_cast<float>(static_cast<s32>(word(game, self + 0x264u)));
    if (u8_at(game, self + 0x262u) != 0u) scale = float_at(game, self + 0x258u);
    if (word(game, self + 0x230u) == 1u) scale = func_089EDF44(game, self);
    call_virtual(game, object, 0x110u, {object, (word(game, self + 0x1A0u) >> 6) & 3u});

    const u32 point = frame.at(0x24u);
    switch (word(game, self + 0x22Cu)) {
    case 0: {
        const float level = float_at(game, self + 0x234u);
        const u32 count = truncated_word(scale);  // trunc.w.s, mfc1
        func_0896A35C(game, self, 0u, 0u, scratch, 0u);
        const float first = float_at(game, scratch);
        func_0896A35C(game, self, 0u, 0u, 0u, scratch);
        const float second = float_at(game, scratch);
        put_float(game, point, first);
        put_float(game, frame.at(0x28u), second);
        func_089AA1C0(game, object, self + 0x268u, count, point, temporary, level);
        break;
    }
    case 1: {
        const float level = float_at(game, self + 0x234u);
        const u32 count = truncated_word(scale);  // trunc.w.s, mfc1
        func_0896A35C(game, self, 0u, 0u, scratch, 0u);
        const float first = float_at(game, scratch);
        func_0896A35C(game, self, 0u, 0u, 0u, scratch);
        const float second = float_at(game, scratch);
        put_float(game, frame.at(0x1Cu), first);
        put_float(game, frame.at(0x20u), second);
        func_089AA334(game, object, self + 0x268u, count, frame.at(0x1Cu), temporary, level);
        break;
    }
    case 2: {
        const float level = float_at(game, self + 0x234u);
        func_0896A35C(game, self, 0u, 0u, scratch, 0u);
        const float first = float_at(game, scratch);
        func_0896A35C(game, self, 0u, 0u, 0u, scratch);
        const float second = float_at(game, scratch);
        put_float(game, frame.at(0x14u), first);
        put_float(game, frame.at(0x18u), second);
        func_089AC618(game, object, self + 0x268u, frame.at(0x14u), temporary, scale, level, float_at(game, self + 0x248u), float_at(game, self + 0x24Cu), float_at(game, self + 0x250u), float_at(game, self + 0x254u));
        break;
    }
    case 3: {
        // No float argument here: this path sets only a2 (the truncated value), not f12.
        const u32 count = truncated_word(scale);  // trunc.w.s, mfc1
        func_0896A35C(game, self, 0u, 0u, scratch, 0u);
        const float first = float_at(game, scratch);
        func_0896A35C(game, self, 0u, 0u, 0u, scratch);
        const float second = float_at(game, scratch);
        put_float(game, frame.at(0x0Cu), first);
        put_float(game, frame.at(0x10u), second);
        func_089A90B4(game, object, self + 0x268u, count, frame.at(0x0Cu));
        break;
    }
    default: break;
    }

    call_virtual(game, object, 0x114u, {object});
    for (u32 release = frame.at(0x34u);; release -= 4u) {
        result = gt_core_holder_destroy(game, release);
        if (release == temporary) break;
    }
    return result;
}

GT_FUNCTION(0x089EE86Cu, func_089EE86C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089EE49C(game, a0, a1);
}

// func_08A35AA4 with other constants:
GT_FUNCTION(0x089EE874u, func_089EE874, Void, (Game &game, u32 out, u32 a1, u32 a2, u32 holder)) {
    Frame frame(game, 0x20u);
    if (static_cast<s32>(a2) > 0) {
        (void)func_089EE140(game, frame.at(8u), a1);
        const u32 target = word(game, frame.at(8u));
        if (target == 0u) (void)gt_core_null_object_check(game);
        const u32 held = word(game, holder);
        if (held == 0u) (void)gt_core_null_object_check(game);
        put_float(game, target + 564u, call_pointer(game, word(game, word(game, held) + 84u), {held}).f0);
        gt_core_holder_destroy(game, frame.at(8u));
        return;
    }
    (void)func_089EE140(game, frame.at(0u), a1);
    const u32 target = word(game, frame.at(0u));
    if (target == 0u) (void)gt_core_null_object_check(game);
    (void)adhoc_new_float_object(game, frame.at(4u), float_at(game, target + 564u));
    if (out != frame.at(4u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(4u)));
    (void)gt_core_holder_destroy(game, frame.at(4u));
    gt_core_holder_destroy(game, frame.at(0u));
}

// func_089EE95C(target, a1, count, holder): a value object made by func_089EE140 holds a record r (its word; func_08A5BB7C
// (0x08CA7EB4) when 0). With count > 0, r->+0x258 = holder->+0's virtual slot 0x54 (a float; func_08A5BB7C(0x08CA7E0C)
// first when that object is 0); otherwise func_08A85B1C(temp, trunc(r->+0x258)) builds a value object that goes to target.
GT_FUNCTION(0x089EE95Cu, func_089EE95C, Word, (Game &game, u32 target, u32 a1, u32 a2, u32 holder)) {
    Frame frame(game, 0x20u);
    if (signed_of(a2) > 0) {
        const u32 source = frame.at(0u);
        func_089EE140(game, source, a1);
        const u32 record = word(game, source);
        if (record == 0u) gt_core_null_object_check(game);
        const u32 object = word(game, holder);
        if (object == 0u) gt_core_null_object_check(game);
        const float answer = call_virtual(game, object, 0x54u, {object}).f0;
        put_float(game, record + 0x258u, answer);
        return gt_core_holder_destroy(game, source);
    }
    const u32 source = frame.at(4u);
    const u32 temporary = frame.at(8u);
    func_089EE140(game, source, a1);
    const u32 record = word(game, source);
    if (record == 0u) gt_core_null_object_check(game);
    adhoc_new_integer_object(game, temporary, truncated_word(float_at(game, record + 0x258u)));
    {
        if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
        gt_core_holder_destroy(game, temporary);
    }
    return gt_core_holder_destroy(game, source);
}

GT_FUNCTION(0x089EF1E4u, func_089EF1E4, Void, (Game &game)) {
    const u32 argument_value = word(game, 0x08D76ECCu + 0x8u);
    func_08BE9B60(game, 0x08D76ECCu, argument_value);
}

GT_FUNCTION(0x089EF234u, func_089EF234, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 list = func_08C0B2D8(game);
    func_08BE9B60(game, list, word(game, list + 8u));
    put(game, list + 0x10u, list + 4u);
    put(game, list + 0x14u, 0u);
    put(game, list + 0xCu, list + 4u);
    put(game, list + 8u, 0u);
    return list + 4u;
}

// Registers the script class of `self`: names it (virtual slot 0x108), takes a weak reference to the object of func_089DF9E4
// into +0x38 in place of the old one, then binds every method name to its native functions. Gives what the last binding gives.
GT_FUNCTION(0x089EF278u, func_089EF278, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 text = frame.at(4u);
    const u32 set_name = word(game, word(game, self) + 0x108u);
    func_08B85EB8(game, text, 0x08CA7EB4u, frame.at(1u));
    call_address(game, set_name, {self, text});
    const u32 data = word(game, text);
    const u32 representation = data - 0xCu;
    if (representation != 0x08D74FD0u) {
        if (static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) <= 0) func_08B8542C(game, representation);
    }
    const u32 handle = func_089DF9E4(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const u32 previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, handle);
    func_08B8850C(game, self, 0x08CF6F14u, 0x08C0B370u);
    func_08B878E8(game, self, 0x08CA7F3Cu, 0x089EF70Cu, 0x089EF70Cu);
    func_08B878E8(game, self, 0x08CA7E2Cu, 0x089EE874u, 0x089EE874u);
    func_08B878E8(game, self, 0x08CA7DC8u, 0x089EED04u, 0x089EED04u);
    func_08BEEBB4(game, self, 0x08CA7F44u, 0u, 0x089EE1E0u);
    func_08B87108(game, self, 0x08CA7F4Cu, 0x089EEA4Cu);
    func_08B878E8(game, self, 0x08CA7E68u, 0x089EFF1Cu, 0x089EFF1Cu);
    func_08B878E8(game, self, 0x08CA7E78u, 0x089F00BCu, 0x089F00BCu);
    func_08B878E8(game, self, 0x08CA7F5Cu, 0x089EF570u, 0x089EF570u);
    func_08B878E8(game, self, 0x08CA7E38u, 0x08C0B1D0u, 0x08C0ADECu);
    func_08B878E8(game, self, 0x08CA7E44u, 0x08C0B19Cu, 0x08C0ADB8u);
    func_08B878E8(game, self, 0x08CA7E50u, 0x08C0B168u, 0x08C0AD84u);
    func_08B878E8(game, self, 0x08CA7E5Cu, 0x08C0B134u, 0x08C0AD50u);
    func_08B878E8(game, self, 0x08CA7F68u, 0x08C0B02Cu, 0x08C0AC18u);
    func_08B878E8(game, self, 0x08CA7F70u, 0x08C0AFF8u, 0x08C0ABE4u);
    func_08B878E8(game, self, 0x08CA7F7Cu, 0x08C0AFC4u, 0x08C0ABB0u);
    func_08B878E8(game, self, 0x08CA7F8Cu, 0x08C0B100u, 0x08C0AD1Cu);
    func_08B878E8(game, self, 0x08CA7F98u, 0x089EE95Cu, 0x089EE95Cu);
    return func_08B878E8(game, self, 0x08CA7FA0u, 0x08C0B2A4u, 0x08C0AEF0u);
}

GT_FUNCTION(0x089EFBF0u, func_089EFBF0, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0xE70u, 0x4u);
    func_089EFB10(game, object);
    put(game, frame.at(0u), object);
    func_089E119C(game, out, frame.at(0u));
}

// 0x089EFC90 (a0 = self): 0x089E20D0(self), vtable 0x08CBF080 at +0, 0x08CBF2BC at +0x38, the float / word fields down
// to +0x262, a 0x100-iteration spin, then +0x264, +0xA68, +0xE68 and +0xE6C cleared. The spin's last `bnel` is not
// taken, so its delay does not run and v0 ends at 0.
GT_FUNCTION(0x089EFC90u, func_089EFC90, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_089E20D0(game, self);
    put(game, self, 0x08CBF080u);
    put(game, self + 0x38u, 0x08CBF2BCu);
    put_float(game, self + 0x234u, 2.0f);
    put(game, self + 0x22Cu, 1u);
    put(game, self + 0x23Cu, 0x08D74FDCu);
    put(game, self + 0x238u, 0x08D74FDCu);
    put(game, self + 0x230u, 0u);
    func_089E4C14(game, self + 0x240u, 0x08CF6ED8u);
    func_089E4C14(game, self + 0x244u, 0x08CF6ED8u);
    put_float(game, self + 0x254u, 1.0f);
    put_float(game, self + 0x258u, -1.0f);
    put(game, self + 0x248u, 0u);
    put_float(game, self + 0x24Cu, 1.0f);
    put(game, self + 0x250u, 0u);
    put(game, self + 0x25Cu, 0u);
    put8(game, self + 0x260u, 0u);
    put8(game, self + 0x261u, 0u);
    put8(game, self + 0x262u, 0u);
    u32 spin = 0x100u;
    do {
        spin -= 1u;
    } while (spin != 0u);
    put(game, self + 0x264u, 0u);
    put8(game, self + 0xA68u, 0u);
    put(game, self + 0xE68u, 0u);
    put(game, self + 0xE6Cu, 0u);
    return spin;
}

GT_FUNCTION(0x089EFE94u, func_089EFE94, Void, (Game &game)) {
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = func_08C0B2D8(game);
    }
    func_089EFD70(game, object);
}

} // namespace gt::game
