// Functions from 08A34000 on, in address order.
#include "gt/globals/08CAC.hpp"
#include "gt/globals/08CAD.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFE.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A34088u, func_08A34088, Word, (Game &game)) {
    return g_08CF66D8;
}

GT_FUNCTION(0x08A34094u, func_08A34094, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    GT_FRAME(0x10u);
    answer = func_08A9212C(game); result = answer;
    g_08CF66D8 = answer;
    return result;
}

GT_FUNCTION(0x08A340B8u, func_08A340B8, Word, (Game &game)) {
    g_08CF66D8 = 0u;
    return ((data_08CFE6D8) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A340C4u, func_08A340C4, Word, (Game &game)) {
    return func_08A34088(game);
}

GT_FUNCTION(0x08A340CCu, func_08A340CC, Void, (Game &game, Ptr<Object_08A340CC> self, u32 value)) {
    self->f1C = value;
}

GT_FUNCTION(0x08A340D4u, func_08A340D4, Void, (Game &game, Ptr<Object_08A340D4> self, u32 value)) {
    self->f20 = value;
}

GT_FUNCTION(0x08A34148u, func_08A34148, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, &g_08CF66C4, text_08CACE28, 0x24u, 0x08A34094u, 0x08A34D28u, 0x08A340B8u);
    }
    return 0xFFFFu;
}

// 0x08A341A4 (a0 = the object): when word(obj+0x14) is set, calls 0x08B2E28C(that). Then builds a 16-byte record at sp:
// (0x08A340DC, word(obj+0x18), 0, word(obj+0x1C)); calls 0x08B2E7DC(sp, sp+8, word(obj+0x20), word(obj+0x1C)) and stores
// its result at obj+0x14 (v0 = that result).
GT_FUNCTION(0x08A341A4u, func_08A341A4, Void, (Game &game, Ptr<Object_08A341A4> object)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08B1BA0C> previous = object->f14;
    if (previous != 0u) func_08B2E28C(game, pointer_cast<Object_08B2E1AC>(previous));
    const u32 data = object->f18;
    const u32 size = object->f1C;
    const u32 extra = object->f20;
    put(game, frame.at(0u), 0x08A340DCu);
    put(game, frame.at(4u), data);
    put(game, frame.at(0xCu), size);
    put(game, frame.at(8u), 0u);
    object->f14 = func_08B2E7DC(game, frame.at(0u), frame.at(8u), extra);
}

GT_FUNCTION(0x08A34244u, func_08A34244, Void, (Game &game, u32 a0, Ptr<Object_08A34244_1> record)) {
    const u32 member = a0 + 0x18u;
    if (member == record) return;
    gt_core_holder_reset(game, member, record->f0);
}

GT_FUNCTION(0x08A34260u, func_08A34260, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return func_08A76AB4(game, target, source);
}

GT_FUNCTION(0x08A34268u, func_08A34268, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return func_08A76AB4(game, target, source);
}

GT_FUNCTION(0x08A34270u, func_08A34270, Word, (Game &game, u32 target, u32 source)) {
    return func_08A76AC4(game, target, source);
}

GT_FUNCTION(0x08A34278u, func_08A34278, Word, (Game &game, u32 target, u32 source)) {
    return func_08A76AC4(game, target, source);
}

GT_FUNCTION(0x08A34318u, func_08A34318, Word, (Game &game, Ptr<u32> out, Ptr<Object_08A34318_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = func_08A340C4(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    func_08A76AA0(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x08A343C4u, func_08A343C4, Void, (Game &game, Ptr<u32> out, u32 source)) {
    func_08A76AB4(game, out, &g_08CF6ED8);  // a holder that holds nothing
    func_08A34318(game, out, source);
}

// --- 0x08A34404: MThread::join (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A34404u, MThread_join, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    func_08A343C4(game, &holder, source);
                                    const Ptr<Object_08A3412C> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    func_08A3412C(game, object + 0u);
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

// --- 0x08A34450: MThread::start (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A34450u, MThread_start, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    func_08A343C4(game, &holder, source);
                                    const Ptr<Object_08A341A4> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    func_08A3420C(game, object + 0u);
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

// --- 0x08A3449C (frame 0x40): a1 = key, a2 = mode 1 / 2 / 3, a3 = a record with up to three members (+4, +8 for the later modes). Each mode opens
// a scope for the key, null-checks what it produced (assert 0x08CACE80), and hands it on: mode 1 to 0x08A34244 with a3; mode 2 the same, then a second scope
// whose object gets the +4 member's virtual (slot 0x3C) answer; mode 3 the same plus a third scope for the +8 member. Any other mode returns v0 = 3.
GT_FUNCTION(0x08A3449Cu, func_08A3449C, Word, (Game &game, u32, u32 key, u32 mode, u32 record)) {
    u32 result = 0u;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_14, 0x14u);
    // opens a scope on the frame slot, returns the object it holds (asserting when null)
    auto open_scope = [&](u32 slot) {
        func_08A343C4(game, frame.at(slot), key);
        const u32 object = word(game, frame.at(slot));
        if (object == 0u) gt_core_null_object_check(game);
        return object;
    };
    auto member_answer = [&](u32 offset) {
        const u32 member = word(game, record + offset);
        if (member == 0u) gt_core_null_object_check(game);
        return call_virtual(game, member, 0x3Cu, {member}).v0;
    };
    if (mode == 1u) {
        const u32 object = open_scope(0x14u);
        func_08A34244(game, object, record);
        return gt_core_holder_destroy(game, &local_14);
    } else if (mode == 2u || mode == 3u) {
        const u32 first_slot = mode == 2u ? 0x10u : 0x08u;
        const u32 second_slot = mode == 2u ? 0x0Cu : 0x04u;
        const u32 first = open_scope(first_slot);
        func_08A34244(game, first, record);
        gt_core_holder_destroy(game, frame.at(first_slot));
        const Ptr<Object_08A340CC> second = open_scope(second_slot);
        const u32 answer = member_answer(4u);
        func_08A340CC(game, second, answer);
        result = gt_core_holder_destroy(game, frame.at(second_slot));
        if (mode == 3u) {
            const Ptr<Object_08A340D4> third = open_scope(0x00u);
            const u32 third_answer = member_answer(8u);
            func_08A340D4(game, third, third_answer);
            return gt_core_holder_destroy(game, frame.at(0x00u));
        }
    } else {
        return 3u;
    }
    return result;
}

GT_FUNCTION(0x08A346DCu, func_08A346DC, Word, (Game &game, Ptr<u32> slot, u32 object)) {
    {
        GT_FRAME(0x10u);
        func_08A76AB4(game, slot, &g_08CF6ED8);
    }
    return func_08A34318(game, slot, object);
}

GT_FUNCTION(0x08A3471Cu, func_08A3471C, Word, (Game &game, u32 self, Ptr<Object_08A3471C_1> slot)) {
    u32 result = 0u;
    result = 0u;
    GT_FRAME(0x10u);
    const u32 obj = slot->f0;
    if (obj != 0u) {
        const u32 r = func_08A340C4(game);
        if ((result = gt_game_isInstanceOf(game, obj, r)) != 0u) {
            gt_core_holder_reset(game, self, slot->f0);
            return 1u;
        }
    }
    return result;
}

// 0x08A347FC: with a2 == 0 it looks the object up into the frame slot sp+4 (0x08A343C4, a3 kept), asserts it non-null (0x08A5BB7C with
// 0x08CACE80), releases the object's +0x18 block through 0x08A5BAD8 when that block is not self, then releases sp+4 (0x08A5B9EC).
// With a2 == 1 it looks the object up into sp+0, asserts it, calls 0x08A34244(object, a3) and releases sp+0. Other a2 values do nothing.
GT_FUNCTION(0x08A347FCu, func_08A347FC, Word, (Game &game, u32 target, u32 source, u32 mode, u32 argument_value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    if (mode == 0u) {
        func_08A343C4(game, &local_4, source);
        const Ptr<Object_08A347FC_owner> owner = local_4;
        if (owner == 0u) gt_core_null_object_check(game);
        if (owner + 0x18u != target) gt_core_holder_reset(game, target, owner->f18);
        return gt_core_holder_destroy(game, &local_4);
    }
    if (mode == 1u) {
        func_08A343C4(game, &local_0, source);
        const u32 owner = local_0;
        if (owner == 0u) gt_core_null_object_check(game);
        func_08A34244(game, owner, argument_value);
        return gt_core_holder_destroy(game, &local_0);
    }
    return 1u;
}

// Handle plumbing selected by a2. Mode 0: the handle at sp+4 comes from 0x08A343C4 (a zero handle first reports 0x08CACE80);
// 0x08A85B1C(sp+8, handle+0x1C) fills sp+8, which is then passed to 0x08A5BAD8 when a0 differs from it, and sp+8 and sp+4
// are released. Mode 1: the handle at sp sets source (its +0 word is the object's method table: the object is the word at a3,
// zero reports 0x08CACE20); the object's method at vtable+0x3C is called with the object, then 0x08A340CC(handle, result) and
// sp is released. Other modes return 1 with no calls. v0 is that of the last call.
GT_FUNCTION(0x08A348C0u, func_08A348C0, Word, (Game &game, u32 owner, u32 source, u32 mode, Ptr<Object_08A348C0_3> value)) {
    GT_FRAME(0x20u);

    if (mode == 0u) {
        GT_LOCAL(u32, handle_slot, 4u);
        GT_LOCAL(u32, out, 8u);
        func_08A343C4(game, &handle_slot, source);
        const Ptr<Object_08A348C0_handle> handle = handle_slot;
        if (handle == 0u) gt_core_null_object_check(game);
        adhoc_new_integer_object(game, address_of(out), handle->f1C);
        if (owner != address_of(out)) gt_core_holder_reset(game, owner, out);
        gt_core_holder_destroy(game, &out);
        return gt_core_holder_destroy(game, &handle_slot);
    }
    if (mode == 1u) {
        GT_LOCAL(u32, slot, 0u);
        func_08A343C4(game, &slot, source);
        const Ptr<Object_08A340CC> handle = slot;
        if (handle == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08A348C0_object> object = value->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 method = object->f0->f3C;
        const u32 result = call_pointer(game, method, {object}).v0;
        func_08A340CC(game, handle, result);
        return gt_core_holder_destroy(game, &slot);
    }
    return 1u;
}

// Handle plumbing selected by a2. Mode 0: the handle at sp+4 comes from 0x08A343C4 (a zero handle first reports 0x08CACE80);
// 0x08A85B1C(sp+8, handle+0x20) fills sp+8, which is then passed to 0x08A5BAD8 when a0 differs from it, and sp+8 and sp+4
// are released. Mode 1: the handle at sp sets source (its +0 word is the object's method table: the object is the word at a3,
// zero reports 0x08CACE20); the object's method at vtable+0x3C is called with the object, then 0x08A340CC(handle, result) and
// sp is released. Other modes return 1 with no calls. v0 is that of the last call.
GT_FUNCTION(0x08A349BCu, func_08A349BC, Word, (Game &game, u32 owner, u32 source, u32 mode, Ptr<Object_08A349BC_3> value)) {
    GT_FRAME(0x20u);

    if (mode == 0u) {
        GT_LOCAL(u32, handle_slot, 4u);
        GT_LOCAL(u32, out, 8u);
        func_08A343C4(game, &handle_slot, source);
        const Ptr<Object_08A349BC_handle> handle = handle_slot;
        if (handle == 0u) gt_core_null_object_check(game);
        adhoc_new_integer_object(game, address_of(out), handle->f20);
        if (owner != address_of(out)) gt_core_holder_reset(game, owner, out);
        gt_core_holder_destroy(game, &out);
        return gt_core_holder_destroy(game, &handle_slot);
    }
    if (mode == 1u) {
        GT_LOCAL(u32, slot, 0u);
        func_08A343C4(game, &slot, source);
        const Ptr<Object_08A340D4> handle = slot;
        if (handle == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08A349BC_object> object = value->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 method = object->f0->f3C;
        const u32 result = call_pointer(game, method, {object}).v0;
        func_08A340D4(game, handle, result);
        return gt_core_holder_destroy(game, &slot);
    }
    return 1u;
}

// 0x08A34AB8 (a0 = object): vtable 0x08CD1B20, the member at +0x14 released by 0x08B2E28C if set, 0x08A5B9EC on the
// member at +0x18, then a tail call 0x08A780B0 with the object.
GT_FUNCTION(0x08A34AB8u, func_08A34AB8, Word, (Game &game, Ptr<Object_08A34AB8> self)) {
    GT_FRAME(0x10u);
    const u32 member = self->f14;
    self->f0 = methods_08CD1B20;
    if (member != 0u) func_08B2E28C(game, member);
    gt_core_holder_destroy(game, address_of(self->f18));
    frame.close();
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A34D34u, func_08A34D34, Word, (Game &game)) {
    return g_08CF66F4;
}

GT_FUNCTION(0x08A34D40u, func_08A34D40, Word, (Game &game)) {
    return func_08A34D34(game);
}

GT_FUNCTION(0x08A34D48u, func_08A34D48, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    GT_FRAME(0x10u);
    answer = func_08A9212C(game); result = answer;
    g_08CF66F4 = answer;
    return result;
}

GT_FUNCTION(0x08A34D6Cu, func_08A34D6C, Word, (Game &game)) {
    g_08CF66F4 = 0u;
    return ((data_08CFE6F4) & 0xFFFF0000u);
}

// func_08A34DA8(this): f12 = this's float at +0x24, f13 = 0.0, f14 = 1.0 and the tail call func_08A34D78(this).
// Branches: none that the compared cases skip (a straight line, or every branch took both ways).
GT_FUNCTION(0x08A34DA8u, func_08A34DA8, Void, (Game &game, Ptr<Object_08A34DA8> self, u32 key)) {
    const float next_f0 = self->f24;
    const float next_f2 = 1.0f;
    const float next_f1 = 0.0f;
    func_08A34D78(game, self, key, next_f0, next_f1, next_f2);
}

GT_FUNCTION(0x08A34EACu, func_08A34EAC, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, &g_08CF66E0, text_08CACEC0, 0x28u, 0x08A34D48u, 0x08A35EE0u, 0x08A34D6Cu);
    }
    return 0xFFFFu;
}

// func_08A34F44(this, name): unless name is 0x08CACEF4 (func_08B35FD8), func_08A3A348(+0x1C, name).
GT_FUNCTION(0x08A34F44u, func_08A34F44, Void, (Game &game, Ptr<Object_08A34F44> self, Ptr<u8> name)) {
    u32 answer = 0u;
    u32 target;
    {
        GT_FRAME(0x10u);
        answer = gt_libc_strcmp(game, name, text_08CACEF4);
        if (answer == 0u) return;
        target = self->f1C;
        if (target == 0u) (void)gt_core_null_object_check(game);
    }
    func_08A3A348(game, target, name);
}

// 0x08A35114 (a0 = object): 0x08A34E98(object, 0), 0x08A35088(object), then a tail call of 0x08A3A6FC with the word at
// +0x1C (read after both calls; a null one trips the assert 0x08CACEC8 first).
GT_FUNCTION(0x08A35114u, func_08A35114, Void, (Game &game, Ptr<Object_08A34DBC> self)) {
    u32 member;
    {
        GT_FRAME(0x10u);
        func_08A34E98(game, self, 0u);
        func_08A35088(game, self);
        member = self->f1C;
        if (member == 0u) gt_core_null_object_check(game);
    }
    func_08A3A6FC(game, member);
}

// 0x08A35160 (a0 = object, a1 = an argument): 0x08A35114(a0, a1) first; the member at +0x1C must be non-null
// (0x08CACEC8 names it) and goes to 0x08A3A73C with a1 and a third argument 0 in a tail call.
GT_FUNCTION(0x08A35160u, func_08A35160, Void, (Game &game, Ptr<Object_08A34DBC> self, u32 argument_value)) {
    GT_FRAME(0x10u);
    func_08A35114(game, self);
    const Ptr<Object_08A3A480> object = self->f1C;
    if (object == 0u) gt_core_null_object_check(game);
    frame.close();
    func_08A3A73C(game, object, argument_value, 0u);
}

// func_08A351B4(self, first, second): func_08A3A73C(self->+0x18, first, 0), then a tail jump to
// func_08A3A66C(self->+0x18, second); a null +0x18 trips the library assert at 0x08CACEC8.
GT_FUNCTION(0x08A351B4u, func_08A351B4, Void, (Game &game, Ptr<Object_08A351B4> self, u32 first, u32 second)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A3A480> object = self->f18;
    if (object == 0u) gt_core_null_object_check(game);
    func_08A3A73C(game, object, first, 0u);
    const Ptr<Object_08A3A480> other = self->f18;
    if (other == 0u) gt_core_null_object_check(game);
    frame.close();
    func_08A3A66C(game, other, second);
}

GT_FUNCTION(0x08A353E0u, func_08A353E0, Void, (Game &game, Ptr<u32> out, Ptr<Object_08A353E0_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return;
    }
    const u32 type = func_08A34D40(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    func_08A76AA0(game, address_of(made));
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
    }
    gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08A3548Cu, func_08A3548C, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return func_08A76AB4(game, target, source);
}

GT_FUNCTION(0x08A35494u, func_08A35494, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return func_08A76AB4(game, target, source);
}

GT_FUNCTION(0x08A3549Cu, func_08A3549C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A76AC4(game, target, source);
}

GT_FUNCTION(0x08A354A4u, func_08A354A4, Word, (Game &game, u32 target, u32 source)) {
    return func_08A76AC4(game, target, source);
}

GT_FUNCTION(0x08A354ACu, func_08A354AC, Void, (Game &game, Ptr<u32> out, u32 source)) {
    func_08A76AB4(game, out, &g_08CF6ED8);  // a holder that holds nothing
    func_08A353E0(game, out, source);
}

GT_FUNCTION(0x08A354ECu, func_08A354EC, Void, (Game &game, Ptr<u32> out, u32 source)) {
    func_08A76AB4(game, out, &g_08CF6ED8);  // a holder that holds nothing
    func_08A353E0(game, out, source);
}

// 0x08A3552C (a0 = this): 0x08A76ACC(this), vtable 0x08CCE588, the members at +0x14 and +0x18 built by 0x08A3AB20, the one
// at +0x1C by 0x08A3A91C(self + 0x1C, self + 0x14), then float +0x24 = 1 and word +0x20 = 0.
GT_FUNCTION(0x08A3552Cu, func_08A3552C, Word, (Game &game, Ptr<Object_08A34DBC> self)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f0 = methods_08CCE588;
    const Ptr<u32> first = address_of(self->f14);
    func_08A3AB20(game, first);
    func_08A3AB20(game, self + 0x18u);
    result = func_08A3A91C(game, self + 0x1Cu, first);
    put_float(game, self + 0x24u, 1.0f);
    put(game, self + 0x20u, 0u);
    return result;
}

// --- 0x08A355FC: MSound::unload (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A355FCu, MSound_unload, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    func_08A354EC(game, &holder, source);
                                    const Ptr<Object_08A34DBC> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    func_08A35114(game, object + 0u);
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

// --- 0x08A35694: MSound::stopStream (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A35694u, MSound_stopStream, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    func_08A354EC(game, &holder, source);
                                    const Ptr<Object_08A3533C> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    func_08A3533C(game, object + 0u);
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

// func_08A35774(_, a, n, b): with n > 0: func_08A3A9D0(&local, b), a holder made by func_08A354EC(&holder, a) (func_08A5BB7C(message)
// when null) whose object's +0x1C takes the local; both released.
GT_FUNCTION(0x08A35774u, func_08A35774, Void, (Game &game, u32, u32 a, u32 count, u32 b)) {
    if (static_cast<s32>(count) <= 0) return;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local, 4u);
    (void)func_08A3A9D0(game, &local, b);
    (void)func_08A354EC(game, &local_0, a);
    const u32 object = local_0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    if (object + 28u != address_of(local)) (void)gt_core_holder_reset(game, object + 28u, local);
    (void)gt_core_holder_destroy(game, &local_0);
    (void)gt_core_holder_destroy(game, &local);
}

// 0x08A35894 (a0 = an object): installs the vtable 0x08CCE588 (in the first call's delay slot), 0x08A35114(object), closes
// the members at +0x1C, +0x18 and +0x14, 0x08A780B0(object), tail call 0x08A5BC54(object, 0x28, 4).
GT_FUNCTION(0x08A35894u, func_08A35894, Void, (Game &game, Ptr<Object_08A34DBC> self)) {
    {
        GT_FRAME(0x10u);
        self->f0 = methods_08CCE588;
        func_08A35114(game, self);
        gt_core_holder_destroy(game, self + 0x1Cu);
        gt_core_holder_destroy(game, self + 0x18u);
        gt_core_holder_destroy(game, address_of(self->f14));
        func_08A780B0(game, pointer_cast<Object_0881C378>(self));
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08A35978u, func_08A35978, Word, (Game &game, u32 destination, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    func_08A354EC(game, &local_0, source);
    const Ptr<Object_08A35978_object> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    if (destination != object + 0x14u)
        gt_core_holder_reset(game, destination, object->f14);
    return gt_core_holder_destroy(game, &local_0);
}

// func_08A359DC(this): a holder made by func_08A354EC (func_08A5BB7C(message) when its object is null); unless this is
// the object's +0x18, func_08A5BAD8(this, the object's +0x18); the holder released (func_08A5B9EC).
GT_FUNCTION(0x08A359DCu, func_08A359DC, Void, (Game &game, u32 self, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)func_08A354EC(game, &local_0, source);
    const Ptr<Object_08A359DC_object> object = local_0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    if (self != object + 24u) (void)gt_core_holder_reset(game, self, object->f18);
    (void)gt_core_holder_destroy(game, &local_0);
}

// func_08A35A40(holder *out): out = the +0x1C value of the object func_08A354EC gives.
GT_FUNCTION(0x08A35A40u, func_08A35A40, Void, (Game &game, u32 out, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)func_08A354EC(game, &local_0, source);
    const Ptr<Object_08A35A40_object> object = local_0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    if (out != object + 28u) (void)gt_core_holder_reset(game, out, object->f1C);
    gt_core_holder_destroy(game, &local_0);
}

// func_08A35AA4(holder *out, a, n, holder): the target func_08A354EC gives; with n > 0 its float +0x24 takes
// the held object's (virtual +0x54), else out = func_08A87EEC of it.
GT_FUNCTION(0x08A35AA4u, func_08A35AA4, Void, (Game &game, u32 out, u32 source, u32 count, Ptr<Object_08A35AA4_3> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    if (static_cast<s32>(count) > 0) {
        (void)func_08A354EC(game, &local_8, source);
        const Ptr<Object_08A35AA4_target> target = local_8;
        if (target == 0u) (void)gt_core_null_object_check(game);
        const Ptr<Object_08A35AA4_held> held = holder->f0;
        if (held == 0u) (void)gt_core_null_object_check(game);
        target->f24 = call_pointer(game, held->f0->f54, {held}).f0;
        gt_core_holder_destroy(game, &local_8);
        return;
    }
    (void)func_08A354EC(game, &local_0, source);
    const Ptr<Object_08A35AA4_target_v2> target = local_0;
    if (target == 0u) (void)gt_core_null_object_check(game);
    (void)adhoc_new_float_object(game, address_of(local_4), target->f24);
    if (out != address_of(local_4)) (void)gt_core_holder_reset(game, out, local_4);
    (void)gt_core_holder_destroy(game, &local_4);
    gt_core_holder_destroy(game, &local_0);
}

// Loads a named script resource list entry by entry and stores the joined text in the destination string.
GT_FUNCTION(0x08A35EECu, MSound_getEffectCodeList, Void, (Game &game, u32 destination, u32, s32 count, Ptr<Object_08A35EEC_3> arguments)) {
    if (count <= 0) return;
    GT_FRAME(0xD0u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u8, local_18, 0x18u);
    const Ptr<Object_08A35EEC_item> item = arguments->f0;
    if (item == 0u) gt_core_null_object_check(game);
    call_pointer(game, item->f0->fC, {address_of(local_10), item});
    const u32 set = func_08ABC318(game, local_10, 0u);
    if (set != 0u) {
        func_08A98A70(game, &local_14);
        u32 index = 0u;
        for (;;) {
            const u32 more = func_08ABBE60(game, &local_18, 0x80u, set, index);
            const Ptr<Object_08A35EEC_list> list = local_14;
            if (more == 0u) break;
            if (list == 0u) gt_core_null_object_check(game);
            func_08B85EB8(game, pointer_cast<Object_08B85EB8>(&local_8), &local_18, frame.at(2));
            const Ptr<Object_08B8A03C> vector = address_of(list->f14);
            func_08A6D2D4(game, &local_C, &local_8);
            Ptr<Object_08B859C4_1> end = vector->f4;
            const u32 capacity = vector->f8;
            if (end == capacity) {
                func_08B8A03C(game, vector, list->f14.f4, &local_C);
            } else {
                Ptr<Object_08B859C4_1> next = 4u;
                if (end != 0u) {
                    func_08A76ABC(game, end, &local_C);
                    end = vector->f4;
                    next = end + 4u;
                }
                vector->f4 = next;
            }
            gt_core_holder_destroy(game, &local_C);
            const u32 text = local_8;
            const u32 rep = text - 0xCu;
            if (rep != &g_08D74FD0) {
                const s32 left = static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu));
                if (left <= 0) func_08B8542C(game, rep);
            }
            ++index;
        }
        GT_LOCAL(u32, result, 0x14u);
        if (destination != address_of(result)) gt_core_holder_reset(game, destination, result);
        gt_core_holder_destroy(game, &result);
    } else {
        GT_LOCAL(u32, result, 4u);
        func_08A983D8(game, &result, &g_08CF6ED8);
        if (destination != address_of(result)) gt_core_holder_reset(game, destination, result);
        gt_core_holder_destroy(game, &result);
    }
    const u32 text = local_10;
    const u32 rep = text - 0xCu;
    if (rep != &g_08D74FD0) {
        const s32 left = static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu));
        if (left <= 0) func_08B8542C(game, rep);
    }
}

// 0x08A36104: with two or more entries in the list at a3: the virtual +0xC of entry 0 writes frame+8, that of entry 1 writes frame+0xC;
// func_08A354EC(frame+4, a1) fills frame+4 and func_08A351B4(*frame+4, frame+8, frame+0xC) takes it (null pointers go through 0x08CACF04).
// Then func_08A5B9EC releases frame+4, and the two pieces at frame+0xC and frame+8 are released with func_08B60804 and func_08B8542C
// unless they are the empty header 0x08D74FD0.
GT_FUNCTION(0x08A36104u, MSound_startStream, Void, (Game &game, u32, u32 arg1, s32 count, Ptr<Object_08A36104_3> list)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    if (count >= 2) {
        const Ptr<Object_08A36104_first> first = list->f0;
        if (first == 0u) gt_core_null_object_check(game);
        call_pointer(game, first->f0->fC, {address_of(local_8), first});
        const Ptr<Object_08A36104_second> second = list->f4;
        if (second == 0u) gt_core_null_object_check(game);
        call_pointer(game, second->f0->fC, {frame.at(0xCu), second});
        func_08A354EC(game, &local_4, arg1);
        const Ptr<Object_08A351B4> pointer = local_4;
        if (pointer == 0u) gt_core_null_object_check(game);
        func_08A351B4(game, pointer, local_8, word(game, frame.at(0xCu)));
        gt_core_holder_destroy(game, &local_4);
        const u32 data1 = word(game, frame.at(0xCu));
        const u32 header1 = data1 - 0xCu;
        if (header1 != &g_08D74FD0) {
            const u32 c1 = func_08B60804(game, data1 - 0x4u, 0xFFFFFFFFu);
            if (static_cast<s32>(c1) <= 0) func_08B8542C(game, header1);
        }
        const u32 data2 = local_8;
        const u32 header2 = data2 - 0xCu;
        if (header2 != &g_08D74FD0) {
            const u32 c2 = func_08B60804(game, data2 - 0x4u, 0xFFFFFFFFu);
            if (static_cast<s32>(c2) <= 0) func_08B8542C(game, header2);
        }
    }
}

// Walks the list at a3 when a2 > 0. A non-null entry goes through its vtable slot 0xC first; then 08A354EC, 08A34E98 and
// 08A5B9EC run on the pieces, with 08A5BB7C as the guard for a null head (0x08CACF04). A tail check against 0x08D74FD0 calls
// 08B60804 and 08B8542C. a2 <= 0 does nothing (the saved registers are still restored).
GT_FUNCTION(0x08A3650Cu, MSound_playSingle, Void, (Game &game, u32, u32 context, u32 count, Ptr<Object_08A3650C_3> list)) {
    GT_FRAME(0x20u);
    if (static_cast<s32>(count) <= 0) return;
    const Ptr<Object_08A3650C_entry> entry = list->f0;
    if (entry == 0u) {
        GT_LOCAL(u32, holder, 8u);
        func_08A354EC(game, &holder, context);
        const Ptr<Object_08A34DBC> object = holder;
        if (object == 0u) gt_core_null_object_check(game);
        func_08A34E98(game, object, 0u);
        gt_core_holder_destroy(game, &holder);
        return;
    }
    const u32 text_out = frame.at(0xCu);
    const Ptr<Object_08A3650C_vtable> vtable = entry->f0;
    call_pointer(game, vtable->fC, {text_out, entry});
    GT_LOCAL(u32, holder, 4u);
    func_08A354EC(game, &holder, context);
    const Ptr<Object_08A34DBC> object = holder;
    u32 text = word(game, text_out);
    if (object == 0u) {
        gt_core_null_object_check(game);
        text = word(game, text_out);
    }
    func_08A34E98(game, object, text);
    gt_core_holder_destroy(game, &holder);
    const u32 released = word(game, text_out);
    constexpr u32 empty_header = &g_08D74FD0;
    const u32 header = released - 0xCu;
    if (header != empty_header) {
        if (static_cast<s32>(func_08B60804(game, released - 4u, 0xFFFFFFFFu)) <= 0) {
            func_08B8542C(game, header);
        }
    }
}

GT_FUNCTION(0x08A36CECu, func_08A36CEC, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    func_08A36C3C(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08A36D2Cu, func_08A36D2C, Word, (Game &game)) {
    return g_08CF6710;
}

GT_FUNCTION(0x08A36D38u, func_08A36D38, Word, (Game &game)) {
    return func_08A36D2C(game);
}

GT_FUNCTION(0x08A36D40u, func_08A36D40, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    GT_FRAME(0x10u);
    answer = func_08A9212C(game); result = answer;
    g_08CF6710 = answer;
    return result;
}

GT_FUNCTION(0x08A36D64u, func_08A36D64, Word, (Game &game)) {
    g_08CF6710 = 0u;
    return ((data_08CFE710) & 0xFFFF0000u);
}

// 0x08A36D70: 0x08A76ACC(a0), the vtable 0x08CD1C30 at +0, then a tail call of 0x08B487AC(a0 + 0x14).
GT_FUNCTION(0x08A36D70u, func_08A36D70, Void, (Game &game, Ptr<Object_08A36D70> self)) {
    GT_FRAME(0x10u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f0 = methods_08CD1C30;
    frame.close();
    func_08B487AC(game, address_of(self->f14));
}

GT_FUNCTION(0x08A36DA4u, func_08A36DA4, Void, (Game &game, Ptr<Object_08A36D70> self)) {
    {
        GT_FRAME(0x10u);
        {
            func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
            self->f0 = methods_08CD1C30;
        }
    }
    func_08B487AC(game, address_of(self->f14));
}

GT_FUNCTION(0x08A36DD8u, func_08A36DD8, Void, (Game &)) {
}

GT_FUNCTION(0x08A36DE0u, func_08A36DE0, Void, (Game &game, Ptr<Object_08A36DE0> self)) {
    func_08B487B8(game, address_of(self->f14));
}

GT_FUNCTION(0x08A36DE8u, func_08A36DE8, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, &g_08CF66FC, text_08CAD098, 0x1Cu, 0x08A36D40u, 0x08A37398u, 0x08A36D64u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A36E58u, func_08A36E58, Void, (Game &game, Ptr<u32> out, Ptr<Object_08A36E58_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return;
    }
    const u32 type = func_08A36D38(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    func_08A76AA0(game, address_of(made));
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
    }
    gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08A36F70u, func_08A36F70, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return func_08A76AB4(game, target, source);
}

GT_FUNCTION(0x08A36F78u, func_08A36F78, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return func_08A76AB4(game, target, source);
}

GT_FUNCTION(0x08A36F80u, func_08A36F80, Word, (Game &game, u32 target, u32 source)) {
    return func_08A76AC4(game, target, source);
}

GT_FUNCTION(0x08A36F88u, func_08A36F88, Word, (Game &game, u32 target, u32 source)) {
    return func_08A76AC4(game, target, source);
}

GT_FUNCTION(0x08A36F90u, func_08A36F90, Void, (Game &game, Ptr<u32> out, u32 source)) {
    func_08A76AB4(game, out, &g_08CF6ED8);  // a holder that holds nothing
    func_08A36E58(game, out, source);
}

GT_FUNCTION(0x08A36FD0u, func_08A36FD0, Void, (Game &game, Ptr<u32> out, u32 source)) {
    func_08A76AB4(game, out, &g_08CF6ED8);  // a holder that holds nothing
    func_08A36E58(game, out, source);
}

GT_FUNCTION(0x08A37010u, MRText_unload, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)func_08A36FD0(game, &local_0, source);
    const Ptr<Object_08A36DE0> object = local_0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    (void)func_08A36DE0(game, object);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A370ACu, func_08A370AC, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A36D70> object = func_08A5BC20(game, 0x1Cu, 0x4u);
    func_08A36DA4(game, object);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A370FCu, func_08A370FC, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    func_08A370AC(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08A371A0u, func_08A371A0, Word, (Game &game, Ptr<Object_08A36D70> self)) {
    {
        GT_FRAME(0x10u);
        self->f0 = methods_08CD1C30;
        func_08B48804(game, address_of(self->f14));
    }
    return func_08A780B0(game, self + 0x0u);
}

GT_FUNCTION(0x08A371D8u, func_08A371D8, Word, (Game &game, Ptr<Object_08A36D70> self)) {
    self->f0 = methods_08CD1C30;
    {
        GT_FRAME(0x10u);
        func_08B48804(game, address_of(self->f14));
    }
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

// Destroy an object with an embedded sub-object (18 instructions): this[0] = vtable; func_08B48804(this + 0x14); func_08A780B0(this); free (this, 0x1C, 4).
// v0 / v1 / f0 are func_08A780B0's.
// Branches: none, the function is straight-line.
GT_FUNCTION(0x08A37210u, func_08A37210, Void, (Game &game, Ptr<Object_08A36D70> self)) {
    self->f0 = methods_08CD1C30;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        func_08B48804(game, address_of(self->f14));
        result = call_address(game, 0x08A780B0u, {self});
    }
    func_08A5BC54(game, self);
}

// Builds a composed string from two parts of the source and assigns it to the output (when the count is 2 or more).
GT_FUNCTION(0x08A373A4u, MRText_get, Void, (Game &game, u32 out, u32 subject, s32 count, Ptr<u32> parts)) {
    GT_FRAME(0x40u);
    if (count < 2) return;
    GT_LOCAL(u32, first_ref, 0x10u);
    func_08A6C410(game, &first_ref, parts);
    GT_LOCAL(u32, second_ref, 0x14u);
    GT_LOCAL(u32, name_ref, 4u);
    func_08A6C410(game, &second_ref, parts + 0x4u);
    func_08A36FD0(game, &name_ref, subject);
    const Ptr<Object_08A3713C_1> name = name_ref;
    u32 first = first_ref;
    if (name == 0u) {
        gt_core_null_object_check(game);
        first = first_ref;
    }
    if (first == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A3713C_2> first_value = func_08A6BF80(game, first);
    const u32 second = second_ref;
    if (second == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A3713C_3> second_value = func_08A6BF80(game, second);
    GT_LOCAL(u32, built, 8u);
    GT_LOCAL(u32, result, 0xCu);
    func_08A3713C(game, address_of(built), name, first_value, second_value);
    func_08A6D2D4(game, &result, &built);
    const u32 text = result;
    if (out != address_of(result)) gt_core_holder_reset(game, out, text);
    gt_core_holder_destroy(game, &result);
    const u32 data = built;
    if (data - 0xCu != &g_08D74FD0) {
        const u32 refs = func_08B60804(game, data - 0x4u, 0xFFFFFFFFu);
        if (static_cast<s32>(refs) <= 0) func_08B8542C(game, data - 0xCu);
    }
    gt_core_holder_destroy(game, &name_ref);
    gt_core_holder_destroy(game, &second_ref);
    gt_core_holder_destroy(game, &first_ref);
}

GT_FUNCTION(0x08A375F0u, func_08A375F0, Word, (Game &game)) {
    return g_08CF672C;
}

GT_FUNCTION(0x08A375FCu, func_08A375FC, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    GT_FRAME(0x10u);
    answer = func_08A9212C(game); result = answer;
    g_08CF672C = answer;
    return result;
}

GT_FUNCTION(0x08A37620u, func_08A37620, Word, (Game &game)) {
    g_08CF672C = 0u;
    return ((data_08CFE72C) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A3762Cu, func_08A3762C, Word, (Game &game)) {
    return func_08A375F0(game);
}

GT_FUNCTION(0x08A37634u, MRecorder_open, Void, (Game &)) {
}

GT_FUNCTION(0x08A3763Cu, MRecorder_close, Void, (Game &)) {
}

GT_FUNCTION(0x08A37644u, MRecorder_start, Void, (Game &)) {
}

GT_FUNCTION(0x08A3764Cu, MRecorder_stop, Void, (Game &)) {
}

GT_FUNCTION(0x08A37654u, func_08A37654, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, &g_08CF6718, text_08CAD160, 0x1Cu, 0x08A375FCu, 0x08A37AD8u, 0x08A37620u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A376B0u, func_08A376B0, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return func_08A76AB4(game, target, source);
}

GT_FUNCTION(0x08A376B8u, func_08A376B8, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return func_08A76AB4(game, target, source);
}

GT_FUNCTION(0x08A376C0u, func_08A376C0, Word, (Game &game, u32 target, u32 source)) {
    return func_08A76AC4(game, target, source);
}

GT_FUNCTION(0x08A376C8u, func_08A376C8, Word, (Game &game, u32 target, u32 source)) {
    return func_08A76AC4(game, target, source);
}

GT_FUNCTION(0x08A3777Cu, func_08A3777C, Word, (Game &game, Ptr<u32> slot, u32 object)) {
    {
        GT_FRAME(0x10u);
        func_08A76AB4(game, slot, &g_08CF6ED8);
    }
    return func_08A376D0(game, slot, object);
}

// 0x08A377BC: jal 0x08A76AB4(output, 0x08CF6ED8); then tail 0x08A376D0(output, a1).
GT_FUNCTION(0x08A377BCu, func_08A377BC, Word, (Game &game, Ptr<u32> output, u32 a1)) {
    {
        GT_FRAME(0x10u);
        func_08A76AB4(game, output, &g_08CF6ED8);
    }
    return func_08A376D0(game, output, a1);
}

// func_08A1C8A8 with other constants:
GT_FUNCTION(0x08A37AE4u, func_08A37AE4, Word, (Game &game, Ptr<Object_08A378C8> self)) {
    u32 result = 0u;
    constexpr u32 kHi0x08D7 = 0x08D70000u;
    GT_FRAME(0x10u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f0 = methods_08CD17F0;
    const u32 sub = static_cast<u32>(func_08B62344(game, 1u));
    self->f14 = sub;
    const u32 flag = static_cast<u32>(g_08D77160);
    const Ptr<Object_08C1B394> slot = &g_08D77168;
    result = kHi0x08D7;
    if (flag == 0u) {
        const u32 registered = static_cast<u32>(func_08B6441C(game, &g_08D77160)); result = registered;
        if (registered != 0u) {
            slot->f0 = methods_08CD1E30;
            result = static_cast<u32>(func_08B64494(game, pointer_cast<Object_08B64494>(&g_08D77160)));
        }
    }
    self->f18 = slot;
    return result;
}

GT_FUNCTION(0x08A37C2Cu, func_08A37C2C, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A378C8> object = func_08A5BC20(game, 0x1Cu, 0x4u);
    func_08A37B88(game, object);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A37C7Cu, func_08A37C7C, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    func_08A37C2C(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// 0x08A13E20 (size 0x7C0): func_08A12C54, then func_089C15F4(this, &block).
// 0x08A37CBC (size 0x1C): func_08A37B88, then func_08A76AB4(this, &block).
GT_FUNCTION(0x08A37CBCu, func_08A37CBC, Word, (Game &game, Ptr<u32> container)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A378C8> object = func_08A5BC20(game, 0x1Cu, 4u);
    func_08A37B88(game, object);
    put(game, frame.at(0u), object);
    return func_08A76AB4(game, container, frame.at(0u));
}

GT_FUNCTION(0x08A37D0Cu, func_08A37D0C, Word, (Game &game)) {
    return g_08CF6748;
}

GT_FUNCTION(0x08A37D18u, func_08A37D18, Word, (Game &game)) {
    return func_08A37D0C(game);
}

GT_FUNCTION(0x08A37D20u, func_08A37D20, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    GT_FRAME(0x10u);
    answer = func_08A9212C(game); result = answer;
    g_08CF6748 = answer;
    return result;
}

GT_FUNCTION(0x08A37D44u, func_08A37D44, Word, (Game &game)) {
    g_08CF6748 = 0u;
    return ((data_08CFE748) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A37D50u, func_08A37D50, Void, (Game &)) {
}

// 0x08A37D58 (a0 = object): base constructor 0x08A76ACC(this), vtable 0x08CD16E0 at +0, then the tail call
// 0x08B1EDE0(this + 0x14, 0x12345678) with v0 = 0x08CD16E0.
GT_FUNCTION(0x08A37D58u, func_08A37D58, Word, (Game &game, Ptr<Object_08A37D58> self)) {
    GT_FRAME(0x10u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f0 = methods_08CD16E0;
    frame.close();
    return func_08B1EDE0(game, self + 0x14u, 0x12345678u);
}

GT_FUNCTION(0x08A37D94u, func_08A37D94, Void, (Game &game, Ptr<Object_08A37D58> self)) {
    {
        GT_FRAME(0x10u);
        func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
        self->f0 = methods_08CD16E0;
    }
    func_08B1EDE0(game, self + 0x14u, 0x12345678u);
}

GT_FUNCTION(0x08A37E34u, func_08A37E34, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, &g_08CF6734, text_08CAD234, 0x9DCu, 0x08A37D20u, 0x08A38A20u, 0x08A37D44u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A37EC8u, func_08A37EC8, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return func_08A76AB4(game, target, source);
}

GT_FUNCTION(0x08A37ED0u, func_08A37ED0, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return func_08A76AB4(game, target, source);
}

GT_FUNCTION(0x08A37ED8u, func_08A37ED8, Word, (Game &game, u32 target, u32 source)) {
    return func_08A76AC4(game, target, source);
}

GT_FUNCTION(0x08A37EE0u, func_08A37EE0, Word, (Game &game, u32 target, u32 source)) {
    return func_08A76AC4(game, target, source);
}

GT_FUNCTION(0x08A37F8Cu, func_08A37F8C, Word, (Game &game, Ptr<u32> out, Ptr<Object_08A37F8C_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = func_08A37D18(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    func_08A76AA0(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

} // namespace gt::game
