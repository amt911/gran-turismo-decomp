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

GT_FUNCTION(0x08A34088u, mThread_the_class, Word, (Game &game)) {
    return g_m_thread_class;
}

GT_FUNCTION(0x08A34094u, mThread_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_thread_class = result;
    return result;
}

GT_FUNCTION(0x08A340B8u, mThread_forget_class, Word, (Game &game)) {
    g_m_thread_class = 0u;
    return ((data_thread_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A340C4u, mThread_holder_class, Word, (Game &game)) {
    return mThread_the_class(game);
}

GT_FUNCTION(0x08A340CCu, func_08A340CC, Void, (Game &game, Ptr<Object_08A340CC> self, u32 value)) {
    self->f1C = value;
}

GT_FUNCTION(0x08A340D4u, func_08A340D4, Void, (Game &game, Ptr<Object_08A340D4> self, u32 value)) {
    self->f20 = value;
}

GT_FUNCTION(0x08A34148u, mThread_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_thread_class_record, text_08CACE28, 0x24u, 0x08A34094u, 0x08A34D28u, 0x08A340B8u);
    }
    return 0xFFFFu;
}

// 0x08A341A4 (a0 = the object): when word(obj+0x14) is set, calls 0x08B2E28C(that). Then builds a 16-byte record at sp:
// (0x08A340DC, word(obj+0x18), 0, word(obj+0x1C)); calls 0x08B2E7DC(sp, sp+8, word(obj+0x20), word(obj+0x1C)) and stores
// its result at obj+0x14 (v0 = that result).
GT_FUNCTION(0x08A341A4u, restart_thread, Void, (Game &game, Ptr<Object_08A341A4> object)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08B1BA0C> previous = object->previous_thread;
    if (previous != 0u) destroy_and_delete_thread(game, pointer_cast<Object_08B2E1AC>(previous));
    const u32 data = object->f18;
    const u32 size = object->size;
    const u32 extra = object->extra;
    put(game, frame.at(0u), 0x08A340DCu);
    put(game, frame.at(4u), data);
    put(game, frame.at(0xCu), size);
    put(game, frame.at(8u), 0u);
    object->previous_thread = create_thread_record(game, frame.at(0u), frame.at(8u), extra);
}

GT_FUNCTION(0x08A34244u, set_held_member, Void, (Game &game, u32 owner, Ptr<Object_08A34244_1> record)) {
    const u32 member = owner + 0x18u;
    if (member == record) return;
    gt_core_holder_reset(game, member, record->member);
}

GT_FUNCTION(0x08A34260u, func_08A34260, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A34268u, func_08A34268, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A34270u, func_08A34270, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A34278u, func_08A34278, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A34318u, mThread_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_08A34318_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = mThread_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x08A343C4u, mThread_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mThread_take_or_empty(game, out, source);
}

// --- 0x08A34404: MThread::join (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A34404u, MThread_join, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    mThread_holder_from(game, &holder, source);
                                    const Ptr<Object_08A3412C> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    join_thread_if_present(game, object + 0u);
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

// --- 0x08A34450: MThread::start (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A34450u, MThread_start, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    mThread_holder_from(game, &holder, source);
                                    const Ptr<Object_08A341A4> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    start_thread_2(game, object + 0u);
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

// --- 0x08A3449C (frame 0x40): a1 = key, a2 = mode 1 / 2 / 3, a3 = a record with up to three members (+4, +8 for the later modes). Each mode opens
// a scope for the key, null-checks what it produced (assert 0x08CACE80), and hands it on: mode 1 to 0x08A34244 with a3; mode 2 the same, then a second scope
// whose object gets the +4 member's virtual (slot 0x3C) answer; mode 3 the same plus a third scope for the +8 member. Any other mode returns v0 = 3.
GT_FUNCTION(0x08A3449Cu, apply_record_members_by_mode, Word, (Game &game, u32, u32 key, u32 mode, u32 record)) {
    u32 result = 0u;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_14, 0x14u);
    // opens a scope on the frame slot, returns the object it holds (asserting when null)
    auto open_scope = [&](u32 slot) {
        mThread_holder_from(game, frame.at(slot), key);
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
        set_held_member(game, object, record);
        return gt_core_holder_destroy(game, &local_14);
    } else if (mode == 2u || mode == 3u) {
        const u32 first_slot = mode == 2u ? 0x10u : 0x08u;
        const u32 second_slot = mode == 2u ? 0x0Cu : 0x04u;
        const u32 first = open_scope(first_slot);
        set_held_member(game, first, record);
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

GT_FUNCTION(0x08A346DCu, mThread_holder_from_2, Word, (Game &game, Ptr<u32> slot, u32 object)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, slot, &g_empty_holder);
    }
    return mThread_take_or_empty(game, slot, object);
}

GT_FUNCTION(0x08A3471Cu, mThread_take_if_class, Word, (Game &game, u32 self, Ptr<Object_08A3471C_1> slot)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    const u32 obj = slot->f0;
    if (obj != 0u) {
        const u32 r = mThread_holder_class(game);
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
GT_FUNCTION(0x08A347FCu, mThread_entry, Word, (Game &game, u32 target, u32 source, u32 mode, u32 argument_value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    if (mode == 0u) {
        mThread_holder_from(game, &local_4, source);
        const Ptr<Object_08A347FC_owner> owner = local_4;
        if (owner == 0u) gt_core_null_object_check(game);
        if (owner + 0x18u != target) gt_core_holder_reset(game, target, owner->thread);
        return gt_core_holder_destroy(game, &local_4);
    }
    if (mode == 1u) {
        mThread_holder_from(game, &local_0, source);
        const u32 owner = local_0;
        if (owner == 0u) gt_core_null_object_check(game);
        set_held_member(game, owner, argument_value);
        return gt_core_holder_destroy(game, &local_0);
    }
    return 1u;
}

// Handle plumbing selected by a2. Mode 0: the handle at sp+4 comes from 0x08A343C4 (a zero handle first reports 0x08CACE80);
// 0x08A85B1C(sp+8, handle+0x1C) fills sp+8, which is then passed to 0x08A5BAD8 when a0 differs from it, and sp+8 and sp+4
// are released. Mode 1: the handle at sp sets source (its +0 word is the object's method table: the object is the word at a3,
// zero reports 0x08CACE20); the object's method at vtable+0x3C is called with the object, then 0x08A340CC(handle, result) and
// sp is released. Other modes return 1 with no calls. v0 is that of the last call.
GT_FUNCTION(0x08A348C0u, mThread_stack_size, Word, (Game &game, u32 owner, u32 source, u32 mode, Ptr<Object_08A348C0_3> value)) {
    GT_FRAME(0x20u);

    if (mode == 0u) {
        GT_LOCAL(u32, handle_slot, 4u);
        GT_LOCAL(u32, out, 8u);
        mThread_holder_from(game, &handle_slot, source);
        const Ptr<Object_08A348C0_handle> handle = handle_slot;
        if (handle == 0u) gt_core_null_object_check(game);
        adhoc_new_integer_object(game, address_of(out), handle->f1C);
        if (owner != address_of(out)) gt_core_holder_reset(game, owner, out);
        gt_core_holder_destroy(game, &out);
        return gt_core_holder_destroy(game, &handle_slot);
    }
    if (mode == 1u) {
        GT_LOCAL(u32, slot, 0u);
        mThread_holder_from(game, &slot, source);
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
GT_FUNCTION(0x08A349BCu, mThread_priority, Word, (Game &game, u32 owner, u32 source, u32 mode, Ptr<Object_08A349BC_3> value)) {
    GT_FRAME(0x20u);

    if (mode == 0u) {
        GT_LOCAL(u32, handle_slot, 4u);
        GT_LOCAL(u32, out, 8u);
        mThread_holder_from(game, &handle_slot, source);
        const Ptr<Object_08A349BC_handle> handle = handle_slot;
        if (handle == 0u) gt_core_null_object_check(game);
        adhoc_new_integer_object(game, address_of(out), handle->f20);
        if (owner != address_of(out)) gt_core_holder_reset(game, owner, out);
        gt_core_holder_destroy(game, &out);
        return gt_core_holder_destroy(game, &handle_slot);
    }
    if (mode == 1u) {
        GT_LOCAL(u32, slot, 0u);
        mThread_holder_from(game, &slot, source);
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
GT_FUNCTION(0x08A34AB8u, mThread_destroy_2, Word, (Game &game, Ptr<mThread> self)) {
    GT_FRAME(0x10u);
    const u32 member = self->f14;
    self->method_table = methods_of_mThread;
    if (member != 0u) destroy_and_delete_thread(game, member);
    gt_core_holder_destroy(game, address_of(self->core_holder));
    frame.close();
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A34D34u, mSound_the_class, Word, (Game &game)) {
    return g_msound_class;
}

GT_FUNCTION(0x08A34D40u, mSound_holder_class, Word, (Game &game)) {
    return mSound_the_class(game);
}

GT_FUNCTION(0x08A34D48u, mSound_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_msound_class = result;
    return result;
}

GT_FUNCTION(0x08A34D6Cu, mSound_forget_class, Word, (Game &game)) {
    g_msound_class = 0u;
    return ((data_sound_class_id) & 0xFFFF0000u);
}

// func_08A34DA8(this): f12 = this's float at +0x24, f13 = 0.0, f14 = 1.0 and the tail call play_sound_with_floats(this).
// Branches: none that the compared cases skip (a straight line, or every branch took both ways).
GT_FUNCTION(0x08A34DA8u, func_08A34DA8, Void, (Game &game, Ptr<Object_08A34DA8> self, u32 key)) {
    const float next_f0 = self->next_value;
    const float next_f2 = 1.0f;
    const float next_f1 = 0.0f;
    play_sound_with_floats(game, self, key, next_f0, next_f1, next_f2);
}

GT_FUNCTION(0x08A34EACu, mSound_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_sound_class_record, text_08CACEC0, 0x28u, 0x08A34D48u, 0x08A35EE0u, 0x08A34D6Cu);
    }
    return 0xFFFFu;
}

// start_named_playback_2(this, name): unless name is 0x08CACEF4 (gt_libc_strcmp), start_named_playback(+0x1C, name).
GT_FUNCTION(0x08A34F44u, start_named_playback_2, Void, (Game &game, Ptr<Object_08A34F44> self, Ptr<u8> name)) {
    u32 target;
    {
        GT_FRAME(0x10u);
        const u32 answer = gt_libc_strcmp(game, name, text_08CACEF4);
        if (answer == 0u) return;
        target = self->f1C;
        if (target == 0u) (void)gt_core_null_object_check(game);
    }
    start_named_playback(game, target, name);
}

// 0x08A35114 (a0 = object): 0x08A34E98(object, 0), 0x08A35088(object), then a tail call of 0x08A3A6FC with the word at
// +0x1C (read after both calls; a null one trips the assert 0x08CACEC8 first).
GT_FUNCTION(0x08A35114u, stop_and_unload_music, Void, (Game &game, Ptr<mSound> self)) {
    u32 member;
    {
        GT_FRAME(0x10u);
        func_08A34E98(game, self, 0u);
        stop_music_immediately(game, self);
        member = self->music;
        if (member == 0u) gt_core_null_object_check(game);
    }
    unload_source(game, member);
}

// 0x08A35160 (a0 = object, a1 = an argument): 0x08A35114(a0, a1) first; the member at +0x1C must be non-null
// (0x08CACEC8 names it) and goes to 0x08A3A73C with a1 and a third argument 0 in a tail call.
GT_FUNCTION(0x08A35160u, load_music_source, Void, (Game &game, Ptr<mSound> self, u32 argument_value)) {
    GT_FRAME(0x10u);
    stop_and_unload_music(game, self);
    const Ptr<mMusic> object = self->music;
    if (object == 0u) gt_core_null_object_check(game);
    frame.close();
    replace_source(game, object, argument_value, 0u);
}

// start_music_stream(self, first, second): replace_source(self->+0x18, first, 0), then a tail jump to
// restart_with_stored_params(self->+0x18, second); a null +0x18 trips the library assert at 0x08CACEC8.
GT_FUNCTION(0x08A351B4u, start_music_stream, Void, (Game &game, Ptr<Object_08A351B4> self, u32 first, u32 second)) {
    GT_FRAME(0x20u);
    const Ptr<mMusic> object = self->f18;
    if (object == 0u) gt_core_null_object_check(game);
    replace_source(game, object, first, 0u);
    const Ptr<mMusic> other = self->f18;
    if (other == 0u) gt_core_null_object_check(game);
    frame.close();
    restart_with_stored_params(game, other, second);
}

GT_FUNCTION(0x08A353E0u, mSound_take_or_empty, Void, (Game &game, Ptr<u32> out, Ptr<Object_08A353E0_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return;
    }
    const u32 type = mSound_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
    }
    gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08A3548Cu, func_08A3548C, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A35494u, func_08A35494, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A3549Cu, func_08A3549C, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A354A4u, func_08A354A4, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A354ACu, mSound_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mSound_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A354ECu, mSound_holder_from_2, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mSound_take_or_empty(game, out, source);
}

// 0x08A3552C (a0 = this): 0x08A76ACC(this), vtable 0x08CCE588, the members at +0x14 and +0x18 built by 0x08A3AB20, the one
// at +0x1C by 0x08A3A91C(self + 0x1C, self + 0x14), then float +0x24 = 1 and word +0x20 = 0.
GT_FUNCTION(0x08A3552Cu, mSound_construct_2, Word, (Game &game, Ptr<mSound> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mSound;
    const Ptr<u32> first = address_of(self->f14);
    mMusic_new_object(game, first);
    mMusic_new_object(game, self + 0x18u);
    const u32 result = func_08A3A91C(game, self + 0x1Cu, first);
    put_float(game, self + 0x24u, 1.0f);
    put(game, self + 0x20u, 0u);
    return result;
}

// --- 0x08A355FC: MSound::unload (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A355FCu, MSound_unload, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    mSound_holder_from_2(game, &holder, source);
                                    const Ptr<mSound> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    stop_and_unload_music(game, object + 0u);
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

// --- 0x08A35694: MSound::stopStream (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A35694u, MSound_stopStream, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    mSound_holder_from_2(game, &holder, source);
                                    const Ptr<Object_08A3533C> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    unload_stream(game, object + 0u);
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

// set_sound_music(_, a, n, b): with n > 0: mMusic_holder_from(&local, b), a holder made by mSound_holder_from_2(&holder, a) (gt_core_null_object_check(message)
// when null) whose object's +0x1C takes the local; both released.
GT_FUNCTION(0x08A35774u, set_sound_music, Void, (Game &game, u32, u32 a, u32 count, u32 b)) {
    if (static_cast<s32>(count) <= 0) return;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local, 4u);
    (void)mMusic_holder_from(game, &local, b);
    (void)mSound_holder_from_2(game, &local_0, a);
    const u32 object = local_0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    if (object + 28u != address_of(local)) (void)gt_core_holder_reset(game, object + 28u, local);
    (void)gt_core_holder_destroy(game, &local_0);
    (void)gt_core_holder_destroy(game, &local);
}

// 0x08A35894 (a0 = an object): installs the vtable 0x08CCE588 (in the first call's delay slot), 0x08A35114(object), closes
// the members at +0x1C, +0x18 and +0x14, 0x08A780B0(object), tail call 0x08A5BC54(object, 0x28, 4).
GT_FUNCTION(0x08A35894u, mSound_destroy_and_free, Void, (Game &game, Ptr<mSound> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mSound;
        stop_and_unload_music(game, self);
        gt_core_holder_destroy(game, self + 0x1Cu);
        gt_core_holder_destroy(game, self + 0x18u);
        gt_core_holder_destroy(game, address_of(self->f14));
        SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08A35978u, mSound_midi, Word, (Game &game, u32 destination, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mSound_holder_from_2(game, &local_0, source);
    const Ptr<Object_08A35978_object> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    if (destination != object + 0x14u)
        gt_core_holder_reset(game, destination, object->midi);
    return gt_core_holder_destroy(game, &local_0);
}

// mSound_stream(this): a holder made by mSound_holder_from_2 (gt_core_null_object_check(message) when its object is null); unless this is
// the object's +0x18, gt_core_holder_reset(this, the object's +0x18); the holder released (gt_core_holder_destroy).
GT_FUNCTION(0x08A359DCu, mSound_stream, Void, (Game &game, u32 self, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)mSound_holder_from_2(game, &local_0, source);
    const Ptr<Object_08A359DC_object> object = local_0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    if (self != object + 24u) (void)gt_core_holder_reset(game, self, object->stream);
    (void)gt_core_holder_destroy(game, &local_0);
}

// mSound_default(holder *out): out = the +0x1C value of the object mSound_holder_from_2 gives.
GT_FUNCTION(0x08A35A40u, mSound_default, Void, (Game &game, u32 out, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)mSound_holder_from_2(game, &local_0, source);
    const Ptr<Object_08A35A40_object> object = local_0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    if (out != object + 28u) (void)gt_core_holder_reset(game, out, object->f1C);
    gt_core_holder_destroy(game, &local_0);
}

// mSound_menu_se_volume(holder *out, a, n, holder): the target mSound_holder_from_2 gives; with n > 0 its float +0x24 takes
// the held object's (virtual +0x54), else out = adhoc_new_float_object of it.
GT_FUNCTION(0x08A35AA4u, mSound_menu_se_volume, Void, (Game &game, u32 out, u32 source, u32 count, Ptr<Object_08A35AA4_3> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    if (static_cast<s32>(count) > 0) {
        (void)mSound_holder_from_2(game, &local_8, source);
        const Ptr<Object_08A35AA4_target> target = local_8;
        if (target == 0u) (void)gt_core_null_object_check(game);
        const Ptr<Object_08A35AA4_held> held = holder->f0;
        if (held == 0u) (void)gt_core_null_object_check(game);
        target->f24 = call_pointer(game, held->f0->f54, {held}).f0;
        gt_core_holder_destroy(game, &local_8);
        return;
    }
    (void)mSound_holder_from_2(game, &local_0, source);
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
    const Ptr<Object_08A35EEC_item> item = arguments->item;
    if (item == 0u) gt_core_null_object_check(game);
    call_pointer(game, item->method_table->fC, {address_of(local_10), item});
    const u32 set = find_first_handler_result(game, local_10, 0u);
    if (set != 0u) {
        hArray_new_object(game, &local_14);
        u32 index = 0u;
        for (;;) {
            const u32 more = find_effect_code_listener_entry(game, &local_18, 0x80u, set, index);
            const Ptr<Object_08A35EEC_list> list = local_14;
            if (more == 0u) break;
            if (list == 0u) gt_core_null_object_check(game);
            String_from_text(game, pointer_cast<Object_08B85EB8>(&local_8), &local_18, frame.at(2));
            const Ptr<Object_08B8A03C> vector = address_of(list->vector);
            StringObject_make(game, &local_C, &local_8);
            Ptr<Object_08B859C4_1> end = vector->end;
            const u32 capacity = vector->capacity;
            if (end == capacity) {
                insert_into_holder_vector(game, vector, list->vector.end, &local_C);
            } else {
                Ptr<Object_08B859C4_1> next = 4u;
                if (end != 0u) {
                    Holder_copy_3(game, end, &local_C);
                    end = vector->end;
                    next = end + 4u;
                }
                vector->end = next;
            }
            gt_core_holder_destroy(game, &local_C);
            const u32 text = local_8;
            const u32 rep = text - 0xCu;
            if (rep != &g_empty_string_sentinel) {
                const s32 left = static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
                if (left <= 0) String_free_block(game, rep);
            }
            ++index;
        }
        GT_LOCAL(u32, result, 0x14u);
        if (destination != address_of(result)) gt_core_holder_reset(game, destination, result);
        gt_core_holder_destroy(game, &result);
    } else {
        GT_LOCAL(u32, result, 4u);
        func_08A983D8(game, &result, &g_empty_holder);
        if (destination != address_of(result)) gt_core_holder_reset(game, destination, result);
        gt_core_holder_destroy(game, &result);
    }
    const u32 text = local_10;
    const u32 rep = text - 0xCu;
    if (rep != &g_empty_string_sentinel) {
        const s32 left = static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
        if (left <= 0) String_free_block(game, rep);
    }
}

// 0x08A36104: with two or more entries in the list at a3: the virtual +0xC of entry 0 writes frame+8, that of entry 1 writes frame+0xC;
// mSound_holder_from_2(frame+4, a1) fills frame+4 and start_music_stream(*frame+4, frame+8, frame+0xC) takes it (null pointers go through 0x08CACF04).
// Then gt_core_holder_destroy releases frame+4, and the two pieces at frame+0xC and frame+8 are released with exchange_and_add and String_free_block
// unless they are the empty header 0x08D74FD0.
GT_FUNCTION(0x08A36104u, MSound_startStream, Void, (Game &game, u32, u32 arg1, s32 count, Ptr<Object_08A36104_3> list)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    if (count >= 2) {
        const Ptr<Object_08A36104_first> first = list->f0;
        if (first == 0u) gt_core_null_object_check(game);
        call_pointer(game, first->method_table->fC, {address_of(local_8), first});
        const Ptr<Object_08A36104_second> second = list->f4;
        if (second == 0u) gt_core_null_object_check(game);
        call_pointer(game, second->f0->fC, {frame.at(0xCu), second});
        mSound_holder_from_2(game, &local_4, arg1);
        const Ptr<Object_08A351B4> pointer = local_4;
        if (pointer == 0u) gt_core_null_object_check(game);
        start_music_stream(game, pointer, local_8, word(game, frame.at(0xCu)));
        gt_core_holder_destroy(game, &local_4);
        const u32 data1 = word(game, frame.at(0xCu));
        const u32 header1 = data1 - 0xCu;
        if (header1 != &g_empty_string_sentinel) {
            const u32 c1 = exchange_and_add(game, data1 - 0x4u, 0xFFFFFFFFu);
            if (static_cast<s32>(c1) <= 0) String_free_block(game, header1);
        }
        const u32 data2 = local_8;
        const u32 header2 = data2 - 0xCu;
        if (header2 != &g_empty_string_sentinel) {
            const u32 c2 = exchange_and_add(game, data2 - 0x4u, 0xFFFFFFFFu);
            if (static_cast<s32>(c2) <= 0) String_free_block(game, header2);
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
        mSound_holder_from_2(game, &holder, context);
        const Ptr<mSound> object = holder;
        if (object == 0u) gt_core_null_object_check(game);
        func_08A34E98(game, object, 0u);
        gt_core_holder_destroy(game, &holder);
        return;
    }
    const u32 text_out = frame.at(0xCu);
    const Ptr<Object_08A3650C_vtable> vtable = entry->method_table;
    call_pointer(game, vtable->fC, {text_out, entry});
    GT_LOCAL(u32, holder, 4u);
    mSound_holder_from_2(game, &holder, context);
    const Ptr<mSound> object = holder;
    u32 text = word(game, text_out);
    if (object == 0u) {
        gt_core_null_object_check(game);
        text = word(game, text_out);
    }
    func_08A34E98(game, object, text);
    gt_core_holder_destroy(game, &holder);
    const u32 released = word(game, text_out);
    constexpr u32 empty_header = &g_empty_string_sentinel;
    const u32 header = released - 0xCu;
    if (header != empty_header) {
        if (static_cast<s32>(exchange_and_add(game, released - 4u, 0xFFFFFFFFu)) <= 0) {
            String_free_block(game, header);
        }
    }
}

GT_FUNCTION(0x08A36CECu, get_shared_instance_holder, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    get_shared_instance(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08A36D2Cu, mRText_the_class, Word, (Game &game)) {
    return g_mrtext_class;
}

GT_FUNCTION(0x08A36D38u, mRText_holder_class, Word, (Game &game)) {
    return mRText_the_class(game);
}

GT_FUNCTION(0x08A36D40u, mRText_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_mrtext_class = result;
    return result;
}

GT_FUNCTION(0x08A36D64u, mRText_forget_class, Word, (Game &game)) {
    g_mrtext_class = 0u;
    return ((data_rtext_class_id) & 0xFFFF0000u);
}

// 0x08A36D70: 0x08A76ACC(a0), the vtable 0x08CD1C30 at +0, then a tail call of 0x08B487AC(a0 + 0x14).
GT_FUNCTION(0x08A36D70u, mRText_construct_2, Void, (Game &game, Ptr<mRText> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mRText;
    frame.close();
    func_08B487AC(game, address_of(self->f14));
}

GT_FUNCTION(0x08A36DA4u, mRText_construct, Void, (Game &game, Ptr<mRText> self)) {
    {
        GT_FRAME(0x10u);
        {
            SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
            self->method_table = methods_of_mRText;
        }
    }
    func_08B487AC(game, address_of(self->f14));
}

GT_FUNCTION(0x08A36DD8u, func_08A36DD8, Void, (Game &)) {
}

GT_FUNCTION(0x08A36DE0u, func_08A36DE0, Void, (Game &game, Ptr<Object_08A36DE0> self)) {
    release_owned_buffer_2(game, address_of(self->owned_buffer));
}

GT_FUNCTION(0x08A36DE8u, mRText_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_rtext_class_record, text_08CAD098, 0x1Cu, 0x08A36D40u, 0x08A37398u, 0x08A36D64u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A36E58u, mRText_take_or_empty, Void, (Game &game, Ptr<u32> out, Ptr<Object_08A36E58_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return;
    }
    const u32 type = mRText_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
    }
    gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08A36F70u, func_08A36F70, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A36F78u, func_08A36F78, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A36F80u, func_08A36F80, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A36F88u, func_08A36F88, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A36F90u, mRText_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mRText_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A36FD0u, mRText_holder_from_2, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mRText_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A37010u, MRText_unload, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)mRText_holder_from_2(game, &local_0, source);
    const Ptr<Object_08A36DE0> object = local_0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    (void)func_08A36DE0(game, object);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A370ACu, mRText_new_object_2, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<mRText> object = allocate_memory(game, 0x1Cu, 0x4u);
    mRText_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A370FCu, mRText_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mRText_new_object_2(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08A371A0u, mRText_destroy_2, Word, (Game &game, Ptr<mRText> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mRText;
        func_08B48804(game, address_of(self->f14));
    }
    return SlotObject_destroy(game, self + 0x0u);
}

GT_FUNCTION(0x08A371D8u, mRText_destroy, Word, (Game &game, Ptr<mRText> self)) {
    self->method_table = methods_of_mRText;
    {
        GT_FRAME(0x10u);
        func_08B48804(game, address_of(self->f14));
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

// Destroy an object with an embedded sub-object (18 instructions): this[0] = vtable; func_08B48804(this + 0x14); SlotObject_destroy(this); free (this, 0x1C, 4).
// v0 / v1 / f0 are SlotObject_destroy's.
// Branches: none, the function is straight-line.
GT_FUNCTION(0x08A37210u, mRText_destroy_and_free, Void, (Game &game, Ptr<mRText> self)) {
    self->method_table = methods_of_mRText;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        func_08B48804(game, address_of(self->f14));
        result = call_address(game, 0x08A780B0u, {self});
    }
    free_memory(game, self);
}

// Builds a composed string from two parts of the source and assigns it to the output (when the count is 2 or more).
GT_FUNCTION(0x08A373A4u, MRText_get, Void, (Game &game, u32 out, u32 subject, s32 count, Ptr<u32> parts)) {
    GT_FRAME(0x40u);
    if (count < 2) return;
    GT_LOCAL(u32, first_ref, 0x10u);
    convert_to_string(game, &first_ref, parts);
    GT_LOCAL(u32, second_ref, 0x14u);
    GT_LOCAL(u32, name_ref, 4u);
    convert_to_string(game, &second_ref, parts + 0x4u);
    mRText_holder_from_2(game, &name_ref, subject);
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
    look_up_text(game, address_of(built), name, first_value, second_value);
    StringObject_make(game, &result, &built);
    const u32 text = result;
    if (out != address_of(result)) gt_core_holder_reset(game, out, text);
    gt_core_holder_destroy(game, &result);
    const u32 data = built;
    if (data - 0xCu != &g_empty_string_sentinel) {
        const u32 refs = exchange_and_add(game, data - 0x4u, 0xFFFFFFFFu);
        if (static_cast<s32>(refs) <= 0) String_free_block(game, data - 0xCu);
    }
    gt_core_holder_destroy(game, &name_ref);
    gt_core_holder_destroy(game, &second_ref);
    gt_core_holder_destroy(game, &first_ref);
}

GT_FUNCTION(0x08A375F0u, mRecorder_the_class, Word, (Game &game)) {
    return g_mrecorder_class;
}

GT_FUNCTION(0x08A375FCu, mRecorder_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_mrecorder_class = result;
    return result;
}

GT_FUNCTION(0x08A37620u, mRecorder_forget_class, Word, (Game &game)) {
    g_mrecorder_class = 0u;
    return ((data_recorder_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A3762Cu, mRecorder_holder_class, Word, (Game &game)) {
    return mRecorder_the_class(game);
}

GT_FUNCTION(0x08A37634u, MRecorder_open, Void, (Game &)) {
}

GT_FUNCTION(0x08A3763Cu, MRecorder_close, Void, (Game &)) {
}

GT_FUNCTION(0x08A37644u, MRecorder_start, Void, (Game &)) {
}

GT_FUNCTION(0x08A3764Cu, MRecorder_stop, Void, (Game &)) {
}

GT_FUNCTION(0x08A37654u, mRecorder_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_recorder_class_record, text_08CAD160, 0x1Cu, 0x08A375FCu, 0x08A37AD8u, 0x08A37620u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A376B0u, func_08A376B0, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A376B8u, func_08A376B8, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A376C0u, func_08A376C0, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A376C8u, func_08A376C8, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A3777Cu, mRecorder_holder_from, Word, (Game &game, Ptr<u32> slot, u32 object)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, slot, &g_empty_holder);
    }
    return mRecorder_take_or_empty(game, slot, object);
}

// 0x08A377BC: jal 0x08A76AB4(output, 0x08CF6ED8); then tail 0x08A376D0(output, a1).
GT_FUNCTION(0x08A377BCu, mRecorder_holder_from_2, Word, (Game &game, Ptr<u32> output, u32 a1)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, output, &g_empty_holder);
    }
    return mRecorder_take_or_empty(game, output, a1);
}

// mUsbPspCommPSP_construct_2 with other constants:
GT_FUNCTION(0x08A37AE4u, mRecorder_construct_2, Word, (Game &game, Ptr<mRecorder> self)) {
    constexpr u32 kHi0x08D7 = 0x08D70000u;
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mRecorder;
    const u32 sub = static_cast<u32>(operator_new(game, 1u));
    self->f14 = sub;
    const u32 flag = static_cast<u32>(g_m_recorder_is_ready);
    const Ptr<Object_08C1B394> slot = &g_m_recorder_instance;
    u32 result = kHi0x08D7;
    if (flag == 0u) {
        const u32 registered = static_cast<u32>(cxa_guard_acquire(game, &g_m_recorder_is_ready)); result = registered;
        if (registered != 0u) {
            slot->method_table = methods_08CD1E30;
            result = static_cast<u32>(cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_m_recorder_is_ready)));
        }
    }
    self->f18 = slot;
    return result;
}

GT_FUNCTION(0x08A37C2Cu, mRecorder_new_object, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<mRecorder> object = allocate_memory(game, 0x1Cu, 0x4u);
    mRecorder_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A37C7Cu, mRecorder_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mRecorder_new_object(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// 0x08A13E20 (size 0x7C0): Class_08CD0418_construct, then func_089C15F4(this, &block).
// 0x08A37CBC (size 0x1C): mRecorder_construct, then Holder_copy(this, &block).
GT_FUNCTION(0x08A37CBCu, mRecorder_new_object_2, Word, (Game &game, Ptr<u32> container)) {
    GT_FRAME(0x20u);
    const Ptr<mRecorder> object = allocate_memory(game, 0x1Cu, 4u);
    mRecorder_construct(game, object);
    put(game, frame.at(0u), object);
    return Holder_copy(game, container, frame.at(0u));
}

GT_FUNCTION(0x08A37D0Cu, mRandom_the_class, Word, (Game &game)) {
    return g_mrandom_class;
}

GT_FUNCTION(0x08A37D18u, mRandom_holder_class, Word, (Game &game)) {
    return mRandom_the_class(game);
}

GT_FUNCTION(0x08A37D20u, mRandom_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_mrandom_class = result;
    return result;
}

GT_FUNCTION(0x08A37D44u, mRandom_forget_class, Word, (Game &game)) {
    g_mrandom_class = 0u;
    return ((data_random_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A37D50u, func_08A37D50, Void, (Game &)) {
}

// 0x08A37D58 (a0 = object): base constructor 0x08A76ACC(this), vtable 0x08CD16E0 at +0, then the tail call
// 0x08B1EDE0(this + 0x14, 0x12345678) with v0 = 0x08CD16E0.
GT_FUNCTION(0x08A37D58u, mRandom_construct_2, Word, (Game &game, Ptr<mRandom> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mRandom;
    frame.close();
    return func_08B1EDE0(game, self + 0x14u, 0x12345678u);
}

GT_FUNCTION(0x08A37D94u, mRandom_construct, Void, (Game &game, Ptr<mRandom> self)) {
    {
        GT_FRAME(0x10u);
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
        self->method_table = methods_of_mRandom;
    }
    func_08B1EDE0(game, self + 0x14u, 0x12345678u);
}

GT_FUNCTION(0x08A37E34u, mRandom_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_random_class_record, text_08CAD234, 0x9DCu, 0x08A37D20u, 0x08A38A20u, 0x08A37D44u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A37EC8u, func_08A37EC8, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A37ED0u, func_08A37ED0, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A37ED8u, func_08A37ED8, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A37EE0u, func_08A37EE0, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A37F8Cu, mRandom_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_08A37F8C_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = mRandom_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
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
