// Functions from 08A20000 on, in address order.
#include "gt/types/08A2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// func_08B0F824 with other constants:
GT_FUNCTION(0x08A203FCu, MSystemBGM_prev, Word, (Game &game, u32 a0)) {
    return func_08A202F0(game, a0, 0u, 0u, 4u);
}

GT_FUNCTION(0x08A20404u, MSystemBGM_next, Word, (Game &game, u32 a0)) {
    return func_08A202F0(game, a0, 0u, 0u, 3u);
}

GT_FUNCTION(0x08A2040Cu, MSystemBGM_pause, Word, (Game &game, u32 a0)) {
    return func_08A202F0(game, a0, 0u, 0u, 2u);
}

GT_FUNCTION(0x08A2041Cu, MSystemBGM_play, Word, (Game &game, u32 a0)) {
    return func_08A202F0(game, a0, 0u, 0u, 1u);
}

// Builds a display string from two properties of an object and assigns it to the output.
GT_FUNCTION(0x08A20424u, MSystemBGM_setContext, Word, (Game &game, u32 out, u32 context, Ptr<Object_08808608> key)) {
    Frame frame(game, 0x30u);
    const u32 sp = frame.at(0u);
    const Ptr<Object_08AC416C> formatter = func_08AC32A4(game);
    func_08A76ABC(game, sp + 4u, key);
    u32 object = word(game, sp + 4u);
    if (object == 0u) gt_core_null_object_check(game);
    u32 table = Ptr<Object_08A20424_object>(object)->f0;
    const Ptr<Object_08AC406C_1> name = call_pointer(game, Ptr<Object_08A20424_table>(table)->fDC, {object, 0u}).v0;
    object = word(game, sp + 4u);
    if (object == 0u) gt_core_null_object_check(game);
    table = Ptr<Object_08A20424_object_v2>(object)->f0;
    const u32 extra = call_pointer(game, Ptr<Object_08A20424_table_v2>(table)->fD8, {object}).v0;
    const u32 text = func_08AC416C(game, formatter, name, extra);
    adhoc_new_bool_object(game, sp, text);
    if (out != sp) gt_core_holder_reset(game, out, word(game, sp));
    gt_core_holder_destroy(game, sp);
    return gt_core_holder_destroy(game, sp + 4u);
}

// a0 = the caller's hidden return slot: 0x08AC32A4 takes a0 itself (the slot), 0x08AC3324 turns its answer into the
// value that 0x08A97A6C puts in the temporary on the stack; the slot copies it unless it is this frame, and the
// temporary is destroyed.
GT_FUNCTION(0x08A205ACu, MSystemBGM_finalize, Word, (Game &game, u32 slot)) {
    Frame frame(game, 0x20u);
    const u32 sp = frame.at(0u);
    const u32 first = func_08AC32A4(game);
    const u32 second = func_08AC3324(game, first);
    adhoc_new_bool_object(game, sp, second);
    if (slot != sp) gt_core_holder_reset(game, slot, word(game, sp));
    return gt_core_holder_destroy(game, sp);
}

GT_FUNCTION(0x08A20814u, func_08A20814, Word, (Game &game)) {
    return word(game, 0x08CF6484u);
}

GT_FUNCTION(0x08A20820u, func_08A20820, Word, (Game &game)) {
    return func_08A20814(game);
}

GT_FUNCTION(0x08A20828u, func_08A20828, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF6484u, answer);
    return result;
}

GT_FUNCTION(0x08A2084Cu, func_08A2084C, Word, (Game &game)) {
    put(game, 0x08CF6484u, 0u);
    return ((0x08CF6484u + 0x8000u) & 0xFFFF0000u);
}

// 0x08A20A2C (a0 = object): base constructor 0x08A76ACC(this), vtable 0x08CD0918 at +0, zeros at +0x14, +0x18, +0x1C;
// v0 = 0x08CD0918.
GT_FUNCTION(0x08A20A2Cu, func_08A20A2C, Word, (Game &game, Ptr<Object_08A20858> self)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f0 = 0x08CD0918u;
    self->f1C = 0u;
    self->f14 = 0u;
    self->f18 = 0u;
    return 0x08CD0918u;
}

GT_FUNCTION(0x08A20A68u, func_08A20A68, Void, (Game &game, Ptr<Object_08A20858> self)) {
    Frame frame(game, 0x10u);
    {
        func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
        self->f0 = 0x08CD0918u;
    }
    self->f1C = 0u;
    self->f14 = 0u;
    self->f18 = 0u;
}

GT_FUNCTION(0x08A20AA4u, func_08A20AA4, Word, (Game &game, Ptr<Object_08A20858> self, u32 source)) {
    Frame frame(game, 0x10u);
    func_08A20858(game, self);
    const Ptr<Object_08A20858_object> result = func_08AB9EF0(game, source);
    self->f14 = result;
    return result != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08A20AE4u, func_08A20AE4, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF6470u, 0x08CAA7B8u, 0x20u, 0x08A20828u, 0x08A211B0u, 0x08A2084Cu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A20B40u, func_08A20B40, Void, (Game &game, Ptr<Object_08808608> out)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A20858> object = func_08A5BC20(game, 0x20u, 0x4u);
    func_08A20A68(game, object);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A20BFCu, func_08A20BFC, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A20C04u, func_08A20C04, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A20C0Cu, func_08A20C0C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A20C14u, func_08A20C14, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A20C1Cu, func_08A20C1C, Word, (Game &game, Ptr<Object_08808608> out, Ptr<Object_08A20C1C_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = func_08A20820(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    Frame frame(game, 0x30u);
    const u32 made = frame.at(0u);
    func_08A76AA0(game, made);
    u32 holds = 0u;
    const u32 value = word(game, made);
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, made);
    return holds;
}

GT_FUNCTION(0x08A20CC8u, func_08A20CC8, Void, (Game &game, Ptr<Object_08808608> out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A20C1C(game, out, source);
}

GT_FUNCTION(0x08A20D08u, func_08A20D08, Word, (Game &game, Ptr<Object_08808608> self, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, self, 0x08CF6ED8u);
    }
    return func_08A20C1C(game, self, argument_value);
}

// --- 0x08A20D48: MStreamPlayer::unload (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A20D48u, MStreamPlayer_unload, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    {
                                    const u32 holder = frame.at(0u);
                                    func_08A20CC8(game, holder, a1);
                                    const Ptr<Object_08A20858> object = word(game, holder);
                                    if (object == 0u) gt_core_null_object_check(game);
                                    func_08A20858(game, object + 0u);
                                    return gt_core_holder_destroy(game, holder);
                                }
}

GT_FUNCTION(0x08A20E80u, func_08A20E80, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08A20B40(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x08A20FDCu, func_08A20FDC, Word, (Game &game, Ptr<Object_08A20858> self)) {
    self->f0 = 0x08CD0918u;
    {
        Frame frame(game, 0x10u);
        func_08A20858(game, self);
    }
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

// func_08A21010(this): vtable 0x08CD0918, func_08A20858(this), func_08A780B0(this), then func_08A5BC54(this, 32, 4)
// (tail call).
GT_FUNCTION(0x08A21010u, func_08A21010, Void, (Game &game, Ptr<Object_08A20858> self)) {
    self->f0 = 0x08CD0918u;
    {
        Frame frame(game, 0x10u);
        (void)func_08A20858(game, self);
        (void)func_08A780B0(game, pointer_cast<Object_0881C378>(self));
    }
    func_08A5BC54(game, self);
}

// Reads a script call's arguments (name, two numbers, a flag), makes the result string and stores it.
GT_FUNCTION(0x08A211BCu, MStreamPlayer_start, Word, (Game &game, u32 destination, u32 context, s32 count, Ptr<Object_08A211BC_3> arguments)) {
    Frame frame(game, 0x40u);
    u32 extra = 0u;
    if (count > 0) {
        Ptr<Object_08A211BC_item> item = arguments->f0;
        if (item == 0u) gt_core_null_object_check(game);
        Ptr<Object_08A211BC_table> table = item->f0;
        u32 method = table->fC;
        low_word_before(game, table); call_address(game, method, {frame.at(0xC), item});
        float first = 0.0f, second = 1.0f;
        u32 third = 0u;
        if (count >= 2) {
            item = arguments->f4;
            if (item == 0u) gt_core_null_object_check(game);
            first = call_pointer(game, item->f0->f54, {item}).f0;
            if (count >= 3) {
                item = arguments->f8;
                if (item == 0u) gt_core_null_object_check(game);
                table = item->f0;
                method = table->f54;
                low_word_before(game, table);
                const GuestResult result = call_address(game, method, {item});
                second = result.f0;
                if (count >= 4) {
                    item = arguments->fC;
                    if (item == 0u) gt_core_null_object_check(game);
                    third = call_pointer(game, item->f0->f30, {item}).v0;
                }
            }
        }
        const u32 name = frame.at(8);
        func_08A20CC8(game, name, context);
        const Ptr<Object_08A208CC> object = word(game, name);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 made = func_08A208CC(game, object, word(game, frame.at(0xC)), third, first, second);
        extra = made;
        gt_core_holder_destroy(game, name);
        const u32 text = word(game, frame.at(0xC));
        const u32 rep = text - 0xCu;
        if (rep != 0x08D74FD0u) {
            const s32 left = static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu));
            if (left <= 0) func_08B8542C(game, rep);
        }
    }
    const u32 result = frame.at(4);
    adhoc_new_bool_object(game, result, extra);
    if (destination != result) gt_core_holder_reset(game, destination, word(game, result));
    return gt_core_holder_destroy(game, result);
}

GT_FUNCTION(0x08A214C8u, func_08A214C8, Word, (Game &game)) {
    return word(game, 0x08CF64A0u);
}

GT_FUNCTION(0x08A214D4u, func_08A214D4, Word, (Game &game)) {
    return func_08A214C8(game);
}

GT_FUNCTION(0x08A214DCu, func_08A214DC, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF64A0u, answer);
    return result;
}

GT_FUNCTION(0x08A21500u, func_08A21500, Word, (Game &game)) {
    put(game, 0x08CF64A0u, 0u);
    return ((0x08CF64A0u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A21594u, func_08A21594, Void, (Game &)) {
}

GT_FUNCTION(0x08A2159Cu, func_08A2159C, Void, (Game &game, Ptr<Object_08A2150C> self)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_08ABBEF8> first = self->f18;
    if (first != 0u) {
        func_08ABBEF8(game, first, 0u);
        self->f18 = 0u;
    }
    const u32 second = self->f14;
    if (second != 0u) {
        func_08ABC584(game, second);
        self->f14 = 0u;
    }
}

// ---- 0x08A215F0: 0x08A2159C(this); r = 0x08ABC318(a1, 1); this->+0x14 = r; v0 = (r != 0). ----
GT_FUNCTION(0x08A215F0u, func_08A215F0, Void, (Game &game, Ptr<Object_08A2150C> self, u32 arg)) {
    Frame frame(game, 0x10u);
    func_08A2159C(game, self);
    const u32 result = func_08ABC318(game, arg, 1u);
    self->f14 = result;
}

GT_FUNCTION(0x08A21634u, func_08A21634, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF648Cu, 0x08CAA8BCu, 0x20u, 0x08A214DCu, 0x08A21C3Cu, 0x08A21500u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A21690u, func_08A21690, Void, (Game &game, Ptr<Object_08808608> out)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A2150C> object = func_08A5BC20(game, 0x20u, 0x4u);
    func_08A21550(game, object);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A2174Cu, func_08A2174C, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A21754u, func_08A21754, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A2175Cu, func_08A2175C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A21764u, func_08A21764, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A2176Cu, func_08A2176C, Word, (Game &game, Ptr<Object_08808608> out, Ptr<Object_08A2176C_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = func_08A214D4(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    Frame frame(game, 0x30u);
    const u32 made = frame.at(0u);
    func_08A76AA0(game, made);
    u32 holds = 0u;
    const u32 value = word(game, made);
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, made);
    return holds;
}

// 0x08A21858 (a0, a1 = object): 0x08A76AB4(a0, 0x08CF6ED8); tail 0x08A2176C(a0, a1).
GT_FUNCTION(0x08A21858u, func_08A21858, Word, (Game &game, Ptr<Object_08808608> object, u32 second)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, object, 0x08CF6ED8u);
    }
    return func_08A2176C(game, object, second);
}

GT_FUNCTION(0x08A218E8u, func_08A218E8, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08A21690(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

// ---- 0x08A21A4C ----
// Constructor: vtable 0x08CD0808 at +0 (in the first call's delay slot), 0x08A2159C(this), then 0x08A780B0(this).
GT_FUNCTION(0x08A21A4Cu, func_08A21A4C, Word, (Game &game, Ptr<Object_08A2150C> self)) {
    Frame frame(game, 0x10u);
    self->f0 = 0x08CD0808u;
    func_08A2159C(game, self);
    frame.close();
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A21A80u, func_08A21A80, Word, (Game &game, Ptr<Object_08A2150C> self)) {
    self->f0 = 0x08CD0808u;
    {
        Frame frame(game, 0x10u);
        func_08A2159C(game, self);
    }
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

// Converts the first argument to a string (with two or more, asks the second for a value first).
GT_FUNCTION(0x08A21C48u, MSoundEffect_play, Void, (Game &game, u32, u32 a1, s32 count, Ptr<Object_08A21C48_3> values)) {
    if (count <= 0) return;
    Frame frame(game, 0x30u);
    func_08A21818(game, frame.at(4u), a1);
    const Ptr<Object_08A21C48_source> source = values->f0;
    if (source == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A21C48_table> table = source->f0;
    const u32 method = table->fC;
    call_address(game, method, {frame.at(8u), source});
    if (count >= 2) {
        const Ptr<Object_08A21C48_other> other = values->f4;
        if (other == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08A21C48_otherTable> otherTable = other->f0;
        call_pointer(game, otherTable->f54, {other});
        if (word(game, frame.at(4u)) == 0u) gt_core_null_object_check(game);
    } else if (word(game, frame.at(4u)) == 0u) {
        gt_core_null_object_check(game);
        if (word(game, frame.at(4u)) == 0u) gt_core_null_object_check(game);
    }
    const u32 text = word(game, frame.at(8u));
    const u32 header = text - 0xCu;
    if (header != 0x08D74FD0u) {
        if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) <= 0)
            func_08B8542C(game, header);
    }
    gt_core_holder_destroy(game, frame.at(4u));
}

GT_FUNCTION(0x08A21E28u, func_08A21E28, Word, (Game &game)) {
    return word(game, 0x08CF64BCu);
}

GT_FUNCTION(0x08A21E34u, func_08A21E34, Word, (Game &game)) {
    return func_08A21E28(game);
}

GT_FUNCTION(0x08A21E3Cu, func_08A21E3C, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF64BCu, answer);
    return result;
}

GT_FUNCTION(0x08A21E60u, func_08A21E60, Word, (Game &game)) {
    put(game, 0x08CF64BCu, 0u);
    return ((0x08CF64BCu + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A21E6Cu, func_08A21E6C, Void, (Game &game, Ptr<Object_08A21E6C> self)) {
    {
        Frame frame(game, 0x10u);
        {
            func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
            self->f0 = 0x08CBE7F8u;
        }
    }
    func_08AB8644(game, address_of(self->f14));
}

// 0x08A21EA0: 0x08A76ACC(a0), the vtable 0x08CBE7F8 at +0, then a tail call of 0x08AB8644(a0 + 0x14).
GT_FUNCTION(0x08A21EA0u, func_08A21EA0, Void, (Game &game, Ptr<Object_08A21E6C> self)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f0 = 0x08CBE7F8u;
    frame.close();
    func_08AB8644(game, address_of(self->f14));
}

GT_FUNCTION(0x08A21ED4u, func_08A21ED4, Void, (Game &)) {
}

GT_FUNCTION(0x08A21EDCu, func_08A21EDC, Void, (Game &)) {
}

GT_FUNCTION(0x08A21F84u, func_08A21F84, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A21F8Cu, func_08A21F8C, Void, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A21F94u, func_08A21F94, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A21F9Cu, func_08A21F9C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A21FA4u, func_08A21FA4, Word, (Game &game, Ptr<Object_08808608> out, Ptr<Object_08A21FA4_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = func_08A21E34(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    Frame frame(game, 0x30u);
    const u32 made = frame.at(0u);
    func_08A76AA0(game, made);
    u32 holds = 0u;
    const u32 value = word(game, made);
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, made);
    return holds;
}

GT_FUNCTION(0x08A22050u, func_08A22050, Void, (Game &game, Ptr<Object_08808608> out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A21FA4(game, out, source);
}

// 0x08A22090 (a0, a1, a2 = a count, a3 = pointer to two objects): a temporary at sp comes from 0x08A22050 and is
// destroyed; with a count of 2 or more the two objects' virtuals +0x54 (a float) and +0x30 run and 0x08AB87C0 gets the
// temporary's +0x14 with them.
GT_FUNCTION(0x08A22090u, func_08A22090, Word, (Game &game, u32, u32 arg1, u32 count, Ptr<Object_08A22090_3> objects)) {
    u32 kept_s2 = 0u;
    u32 kept_s1 = 0u;
    u32 kept_s0 = 0u;
    float kept_f20 = 0.0f;
    Frame frame(game, 0x30u);
    // The prologue's stores before the first jal (sw s2 / s1 / s0 / ra, swc1 f20 in its delay slot): the caller's
    // values, still in the registers at entry, so they are the memory state at that call.
    put(game, frame.at(0x18u), kept_s2);
    put(game, frame.at(0x14u), kept_s1);
    put(game, frame.at(0x10u), kept_s0);
    // The delay slot's `swc1 $f20, 0x20($sp)`: a bit copy of f20, as the original (`bit_cast`; a byte-wise memcpy would
    // leave the bits of a NaN unconstrained to the solver, and this word is compared at the first call).
    put(game, frame.at(0x20u), std::bit_cast<u32>(kept_f20));
    // Every call here keeps v0/v1/f0 as the callee left them (`call_result`, not `call`): `mov.s $f20, $f0` copies the
    // 0x54 virtual's f0, and a callee that leaves f0 alone (the 0x08A5BB7C stub) hands back the caller's — the caller's
    // f0 after the previous jal, not the one it had at entry, so a call that drops f0 lets a stale value reach f12.
    func_08A22050(game, frame.at(0u), arg1);
    const Ptr<Object_08A22090_temporary> temporary = word(game, frame.at(0u));
    if (temporary == 0u) gt_core_null_object_check(game);
    gt_core_holder_destroy(game, frame.at(0u));
    if (static_cast<s32>(count) < 2) {
        return 1u;  // the asm's `slti` result is still in v0 on this path
    }
    const u32 first = objects->f0;
    if (first == 0u) gt_core_null_object_check(game);
    const float scale = call_slot(game, first, 0x54u, {first}).f0;
    const Ptr<Object_08A22090_second> second = objects->f4;
    if (second == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, second->f0->f30, {second}).v0;
    return func_08AB87C0(game, address_of(temporary->f14), value, scale);
}

GT_FUNCTION(0x08A22164u, func_08A22164, Word, (Game &game, Ptr<Object_08808608> slot, u32 object)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, slot, 0x08CF6ED8u);
    }
    return func_08A21FA4(game, slot, object);
}

GT_FUNCTION(0x08A22210u, func_08A22210, Word, (Game &game, u32, u32 a1, u32 argc, Ptr<Object_08A22210_3> argv)) {
    u32 result = 0u;
    Frame frame(game, 0x30u);
    func_08A22050(game, frame.at(0), a1);  // the cast of self: the Ref at sp
    const Ptr<Object_08A22210_self> self = word(game, frame.at(0));
    if (self == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0890F664_1> destination = address_of(self->f14);  // the release call's delay slot reads it
    result = gt_core_holder_destroy(game, frame.at(0));
    if (static_cast<s32>(argc) <= 0) return result;
    const Ptr<Object_08A22210_object> object = argv->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A22210_table> table = object->f0;          // lw v1, 0x0(s0)
    const u32 method = table->f54;  // lw v0, 0x54(v1): the jalr's target
    const float value = call_pointer(game, method, {object}).f0;
    return func_08AB87B4(game, destination, value);
}

GT_FUNCTION(0x08A22304u, func_08A22304, Void, (Game &game, Ptr<Object_08808608> out)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A21E6C> object = func_08A5BC20(game, 0x18u, 0x4u);
    func_08A21E6C(game, object);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A22354u, func_08A22354, Word, (Game &game, Ptr<Object_08A21E6C> self)) {
    {
        Frame frame(game, 0x10u);
        self->f0 = 0x08CBE7F8u;
        func_08AB86A8(game);
    }
    return func_08A780B0(game, self + 0x0u);
}

GT_FUNCTION(0x08A2238Cu, func_08A2238C, Word, (Game &game, Ptr<Object_08A21E6C> self)) {
    self->f0 = 0x08CBE7F8u;
    {
        Frame frame(game, 0x10u);
        func_08AB86A8(game);
    }
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A223C4u, func_08A223C4, Void, (Game &game, Ptr<Object_08A21E6C> self)) {
    {
        Frame frame(game, 0x10u);
        {
            self->f0 = 0x08CBE7F8u;
            func_08AB86A8(game);
            func_08A780B0(game, pointer_cast<Object_0881C378>(self));
        }
    }
    func_08A5BC54(game, self);
}

// func_08A2240C(out, n, x): a holder made by func_08A22304; with n > 0 the object *x (func_08A5BB7C(message) when null) gives
// the size through its virtual +0x3C (else 128); func_08AB86B0(the holder's object + 0x14, size); the holder is assigned to out and released.
GT_FUNCTION(0x08A2240Cu, func_08A2240C, Void, (Game &game, u32 out, u32 n, Ptr<Object_08A2240C_2> x)) {
    Frame frame(game, 0x30u);
    (void)func_08A22304(game, frame.at(0u));
    Ptr<Object_08A2240C_object> object = word(game, frame.at(0u));
    if (static_cast<s32>(n) > 0) {
        object = x->f0;
        if (object == 0u) (void)gt_core_null_object_check(game);
        call_pointer(game, object->f0->f3C, {object});
        object = word(game, frame.at(0u));  // the size came from *x; the holder's object is the one resized
    }
    if (object == 0u) (void)gt_core_null_object_check(game);
    (void)func_08AB86B0(game, object + 20u);
    {
        u32 source = frame.at(0u);
        if (out != source) (void)gt_core_holder_reset(game, out, word(game, source));
        (void)gt_core_holder_destroy(game, source);
    }
}

// Calls 08A22CF0 with the table at 08CAAAC0 and its 16 entries.
GT_FUNCTION(0x08A22E08u, func_08A22E08, Void, (Game &game, u32 a0, u32 a1, u32 a2, Ptr<Object_08A22CF0_3> a3)) {
    func_08A22CF0(game, a0, a1, a2, a3, 0x08CAAAC0u, 0x10u);
}

// func_08A22E08 with other constants:
GT_FUNCTION(0x08A22E18u, func_08A22E18, Void, (Game &game, u32 a0, u32 a1, u32 a2, Ptr<Object_08A22CF0_3> a3)) {
    func_08A22CF0(game, a0, a1, a2, a3, 0x08CAAAC0u, 0xCu);
}

GT_FUNCTION(0x08A22E28u, func_08A22E28, Void, (Game &game, u32 a0, u32 a1, u32 a2, Ptr<Object_08A22CF0_3> a3)) {
    func_08A22CF0(game, a0, a1, a2, a3, 0x08CAAAC0u, 0x4u);
}

// When count > 0: reads the current record's settings and writes four text fields and one float field of the panel.
GT_FUNCTION(0x08A23118u, func_08A23118, Void, (Game &game, u32 output, u32, s32 count, Ptr<Object_08A23118_3> holder)) {
    Frame frame(game, 0xE0);
    const u32 sp = frame.at(0);
    if (count <= 0) return;
    for (u32 offset = 0; offset < 0x88; offset += 4) put(game, sp + 0x20 + offset, 0);
    const u32 manager = func_08ABC2B8(game, 0x08CAAC44u);
    if (manager == 0) return;
    if (func_08ABC608(game, manager, sp + 0x20) == 0) return;
    const Ptr<Object_08A23118_object> object = holder->f0;
    if (object == 0) gt_core_null_object_check(game);
    const u32 index = call_pointer(game, object->f0->f3C, {object}).v0;
    func_08A98C1C(game, sp + 0x1C, 5);
    const Ptr<Object_08A23118_record> record = index * 0x44 + sp;
    const u32 packed = record->f20;
    u32 field = word(game, word(game, sp + 0x1C) + 0x14);
    adhoc_new_integer_object(game, sp + 0x18, packed & 0x3FF);
    u32 text = word(game, sp + 0x18);
    if (field != sp + 0x18) gt_core_holder_reset(game, field, text);
    gt_core_holder_destroy(game, sp + 0x18);
    field = word(game, word(game, sp + 0x1C) + 0x14) + 4;
    adhoc_new_integer_object(game, sp + 0x14, (packed >> 10) & 0x3F);
    text = word(game, sp + 0x14);
    if (field != sp + 0x14) gt_core_holder_reset(game, field, text);
    gt_core_holder_destroy(game, sp + 0x14);
    const u32 value = record->f24;
    field = word(game, word(game, sp + 0x1C) + 0x14) + 8;
    const Ptr<u8> formatted = func_08B20968(game, 0x08CF64C4u, value);
    func_08B85EB8(game, sp + 0xC, formatted, sp + 1);
    func_08A6D2D4(game, sp + 0x10, sp + 0xC);
    text = word(game, sp + 0x10);
    if (field != sp + 0x10) gt_core_holder_reset(game, field, text);
    gt_core_holder_destroy(game, sp + 0x10);
    const u32 temporary = word(game, sp + 0xC);
    if (temporary - 0xC != 0x08D74FD0u && static_cast<s32>(func_08B60804(game, temporary - 4, 0xFFFFFFFFu)) <= 0)
        func_08B8542C(game, temporary - 0xC);
    field = word(game, word(game, sp + 0x1C) + 0x14) + 0xC;
    adhoc_new_integer_object(game, sp + 8, record->f28);
    text = word(game, sp + 8);
    if (field != sp + 8) gt_core_holder_reset(game, field, text);
    gt_core_holder_destroy(game, sp + 8);
    const float amount = record->f30;
    field = word(game, word(game, sp + 0x1C) + 0x14) + 0x10;
    adhoc_new_float_object(game, sp + 4, amount);
    text = word(game, sp + 4);
    if (field != sp + 4) gt_core_holder_reset(game, field, text);
    gt_core_holder_destroy(game, sp + 4);
    if (output != sp + 0x1C) gt_core_holder_reset(game, output, word(game, sp + 0x1C));
    gt_core_holder_destroy(game, sp + 0x1C);
}

GT_FUNCTION(0x08A2379Cu, func_08A2379C, Word, (Game &game)) {
    return word(game, 0x08CF64E8u);
}

GT_FUNCTION(0x08A238A0u, func_08A238A0, Void, (Game &game, Ptr<Object_08A23838> a0)) {
    func_08A23838(game, a0);
}

GT_FUNCTION(0x08A2397Cu, func_08A2397C, Word, (Game &game)) {
    return func_08A2379C(game);
}

GT_FUNCTION(0x08A23984u, func_08A23984, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF64E8u, answer);
    return result;
}

GT_FUNCTION(0x08A239A8u, func_08A239A8, Word, (Game &game)) {
    put(game, 0x08CF64E8u, 0u);
    return ((0x08CF64E8u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A239B4u, func_08A239B4, Float, (Game &game, Ptr<Object_08A239B4> self)) {
    return self->f14->f88;
}

GT_FUNCTION(0x08A239C0u, func_08A239C0, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF64D4u, 0x08CAAC94u, 0x1Cu, 0x08A23984u, 0x08A242ECu, 0x08A239A8u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A23A1Cu, func_08A23A1C, Void, (Game &game, Ptr<Object_08A23A1C> self, u32 a1)) {
    func_08A237EC(game, self->f14, a1);
}

GT_FUNCTION(0x08A23A24u, func_08A23A24, Void, (Game &game, Ptr<Object_08A23A24> self)) {
    func_08A237A8(game, self->f14);
}

GT_FUNCTION(0x08A23A2Cu, func_08A23A2C, Void, (Game &game, Ptr<Object_08A23A2C> self)) {
    func_08A238A0(game, self->f14);
}

GT_FUNCTION(0x08A23A34u, func_08A23A34, Void, (Game &game, Ptr<Object_08A23A34> self)) {
    func_08A23838(game, self->f14);
}

GT_FUNCTION(0x08A23A3Cu, func_08A23A3C, Void, (Game &game, Ptr<Object_08A23A3C> self, float f0)) {
    func_08A23944(game, self->f14, f0);
}

GT_FUNCTION(0x08A23A44u, func_08A23A44, Void, (Game &game, Ptr<Object_08A23A44> self, float f0)) {
    func_08A2394C(game, self->f14, f0);
}

GT_FUNCTION(0x08A23A4Cu, func_08A23A4C, Void, (Game &game, Ptr<Object_08A23A4C> self, float f0)) {
    func_08A23974(game, self->f14, f0);
}

GT_FUNCTION(0x08A23A54u, func_08A23A54, Float, (Game &game, Ptr<Object_08A23A54> self)) {
    return self->f14->f74;
}

GT_FUNCTION(0x08A23A60u, func_08A23A60, Float, (Game &game, Ptr<Object_08A23A60> self)) {
    return self->f14->f80;
}

GT_FUNCTION(0x08A23A6Cu, func_08A23A6C, Float, (Game &game, Ptr<Object_08A23A6C> self)) {
    return self->f14->f70;
}

GT_FUNCTION(0x08A23A78u, func_08A23A78, Void, (Game &game, Ptr<Object_08A23A78> self, float f0)) {
    func_08A23954(game, self->f14, f0);
}

GT_FUNCTION(0x08A23A80u, func_08A23A80, Void, (Game &game, Ptr<Object_08A23A80> self, float f0)) {
    func_08A2395C(game, self->f14, f0);
}

GT_FUNCTION(0x08A23A88u, func_08A23A88, Void, (Game &game, Ptr<Object_08A23A88> self, float f0)) {
    func_08A23964(game, self->f14, f0);
}

GT_FUNCTION(0x08A23A90u, func_08A23A90, Void, (Game &game, Ptr<Object_08A23A90> self, float f0)) {
    func_08A2396C(game, self->f14, f0);
}

GT_FUNCTION(0x08A23A98u, func_08A23A98, Float, (Game &game, Ptr<Object_08A23A98> self)) {
    return self->f14->f78;
}

GT_FUNCTION(0x08A23AA4u, func_08A23AA4, Float, (Game &game, Ptr<Object_08A23AA4> self)) {
    return self->f14->f84;
}

GT_FUNCTION(0x08A23AB0u, func_08A23AB0, Float, (Game &game, Ptr<Object_08A23AB0> self)) {
    return self->f14->f7C;
}

GT_FUNCTION(0x08A23BA0u, func_08A23BA0, Void, (Game &game, Ptr<Object_08A23BA0> self)) {
    func_08A23ABC(game, self->f14);
}

GT_FUNCTION(0x08A23BA8u, func_08A23BA8, Word, (Game &game, Ptr<Object_08A23BA8> a0, Ptr<Object_08808608> a1)) {
    return func_08B855E0(game, address_of(a0->f14->f64), a1);
}

GT_FUNCTION(0x08A23BB4u, func_08A23BB4, Word, (Game &game, Ptr<Object_08A23BB4> a0, Ptr<Object_08808608> a1)) {
    return func_08B855E0(game, address_of(a0->f14->f68), a1);
}

GT_FUNCTION(0x08A23BC0u, func_08A23BC0, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A23BC8u, func_08A23BC8, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A23BD0u, func_08A23BD0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A23BD8u, func_08A23BD8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A23BE0u, func_08A23BE0, Word, (Game &game, Ptr<Object_08808608> out, Ptr<Object_08A23BE0_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = func_08A2397C(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    Frame frame(game, 0x30u);
    const u32 made = frame.at(0u);
    func_08A76AA0(game, made);
    u32 holds = 0u;
    const u32 value = word(game, made);
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, made);
    return holds;
}

// ---- the `as class` casts ----
// (a0 = the output holder, a1 = the source holder.)
GT_FUNCTION(0x08A23C8Cu, func_08A23C8C, Void, (Game &game, Ptr<Object_08808608> out, u32 source)) {
    constexpr u32 kEmptyHolder = 0x08CF6ED8u;
    Frame frame(game, 0x10u);
    func_08A76AB4(game, out, kEmptyHolder);
    frame.close();
    func_08A23BE0(game, out, source);
}

GT_FUNCTION(0x08A23CCCu, func_08A23CCC, Word, (Game &game, Ptr<Object_08808608> slot, u32 object)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, slot, 0x08CF6ED8u);
    }
    return func_08A23BE0(game, slot, object);
}

// --- 0x08A23D78: MEngineSound::stop (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A23D78u, MEngineSound_stop, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    {
                                    const u32 holder = frame.at(0u);
                                    func_08A23C8C(game, holder, a1);
                                    const Ptr<Object_08A23A34> object = word(game, holder);
                                    if (object == 0u) gt_core_null_object_check(game);
                                    func_08A23A34(game, object + 0u);
                                    return gt_core_holder_destroy(game, holder);
                                }
}

// --- 0x08A23DC4: MEngineSound::play (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A23DC4u, MEngineSound_play, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    {
                                    const u32 holder = frame.at(0u);
                                    func_08A23C8C(game, holder, a1);
                                    const Ptr<Object_08A23BA0> object = word(game, holder);
                                    if (object == 0u) gt_core_null_object_check(game);
                                    func_08A23BA0(game, object + 0u);
                                    return gt_core_holder_destroy(game, holder);
                                }
}

GT_FUNCTION(0x08A23FD8u, func_08A23FD8, Word, (Game &game, u32 a0, Ptr<Object_08A23FD8_1> a1)) {
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        func_08B88F44(game, self, address_of(a1->f14->f68));
        return self;
    }
}

} // namespace gt::game
