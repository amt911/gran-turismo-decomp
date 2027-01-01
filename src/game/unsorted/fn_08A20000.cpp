// Functions from 08A20000 on, in address order.
#include "gt/globals/08CAA.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFE.hpp"
#include "gt/globals/08D74.hpp"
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
GT_FUNCTION(0x08A203FCu, MSystemBGM_prev, Word, (Game &game, u32 target)) {
    return get_flag_as_bool_object(game, target, 0u, 0u, 4u);
}

GT_FUNCTION(0x08A20404u, MSystemBGM_next, Word, (Game &game, u32 target)) {
    return get_flag_as_bool_object(game, target, 0u, 0u, 3u);
}

GT_FUNCTION(0x08A2040Cu, MSystemBGM_pause, Word, (Game &game, u32 target)) {
    return get_flag_as_bool_object(game, target, 0u, 0u, 2u);
}

GT_FUNCTION(0x08A2041Cu, MSystemBGM_play, Word, (Game &game, u32 target)) {
    return get_flag_as_bool_object(game, target, 0u, 0u, 1u);
}

// Builds a display string from two properties of an object and assigns it to the output.
GT_FUNCTION(0x08A20424u, MSystemBGM_setContext, Word, (Game &game, u32 out, u32 context, Ptr<u32> key)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32[2], sp, 0u);
    const Ptr<Object_08AC416C> formatter = func_08AC32A4(game);
    Holder_copy_3(game, address_of(sp[1]), key);
    u32 object = sp[1];
    if (object == 0u) gt_core_null_object_check(game);
    u32 table = Ptr<Object_08A20424_object>(object)->f0;
    const Ptr<Object_08AC406C_1> name = call_pointer(game, Ptr<Object_08A20424_table>(table)->fDC, {object, 0u}).v0;
    object = sp[1];
    if (object == 0u) gt_core_null_object_check(game);
    table = Ptr<Object_08A20424_object_v2>(object)->f0;
    const u32 extra = call_pointer(game, Ptr<Object_08A20424_table_v2>(table)->fD8, {object}).v0;
    const u32 text = load_member_record_from_buffer(game, formatter, name, extra);
    adhoc_new_bool_object(game, address_of(sp[0]), text);
    if (out != address_of(sp[0])) gt_core_holder_reset(game, out, sp[0]);
    gt_core_holder_destroy(game, &sp[0]);
    return gt_core_holder_destroy(game, &sp[1]);
}

// a0 = the caller's hidden return slot: 0x08AC32A4 takes a0 itself (the slot), 0x08AC3324 turns its answer into the
// value that 0x08A97A6C puts in the temporary on the stack; the slot copies it unless it is this frame, and the
// temporary is destroyed.
GT_FUNCTION(0x08A205ACu, MSystemBGM_finalize, Word, (Game &game, u32 slot)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, sp, 0u);
    const u32 first = func_08AC32A4(game);
    const u32 second = release_member_object(game, first);
    adhoc_new_bool_object(game, address_of(sp), second);
    if (slot != address_of(sp)) gt_core_holder_reset(game, slot, sp);
    return gt_core_holder_destroy(game, &sp);
}

GT_FUNCTION(0x08A20814u, mStreamPlayer_the_class, Word, (Game &game)) {
    return g_m_stream_player_class;
}

GT_FUNCTION(0x08A20820u, mStreamPlayer_holder_class, Word, (Game &game)) {
    return mStreamPlayer_the_class(game);
}

GT_FUNCTION(0x08A20828u, mStreamPlayer_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_stream_player_class = result;
    return result;
}

GT_FUNCTION(0x08A2084Cu, mStreamPlayer_forget_class, Word, (Game &game)) {
    g_m_stream_player_class = 0u;
    return ((data_stream_player_class_id) & 0xFFFF0000u);
}

// 0x08A20A2C (a0 = object): base constructor 0x08A76ACC(this), vtable 0x08CD0918 at +0, zeros at +0x14, +0x18, +0x1C;
// v0 = 0x08CD0918.
GT_FUNCTION(0x08A20A2Cu, mStreamPlayer_construct_2, Word, (Game &game, Ptr<mStreamPlayer> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mStreamPlayer;
    self->f1C = 0u;
    self->f14 = 0u;
    self->count = 0u;
    return methods_of_mStreamPlayer;
}

GT_FUNCTION(0x08A20A68u, mStreamPlayer_construct, Void, (Game &game, Ptr<mStreamPlayer> self)) {
    GT_FRAME(0x10u);
    {
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
        self->method_table = methods_of_mStreamPlayer;
    }
    self->f1C = 0u;
    self->f14 = 0u;
    self->count = 0u;
}

GT_FUNCTION(0x08A20AA4u, load_from_source, Word, (Game &game, Ptr<mStreamPlayer> self, u32 source)) {
    GT_FRAME(0x10u);
    detach_and_stop_playback(game, self);
    const Ptr<Object_08A20858_object> result = find_first_accepting_object(game, source);
    self->f14 = result;
    return result != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08A20AE4u, mStreamPlayer_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_stream_player_class_record, text_08CAA7B8, 0x20u, 0x08A20828u, 0x08A211B0u, 0x08A2084Cu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A20B40u, mStreamPlayer_new_object, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<mStreamPlayer> object = allocate_memory(game, 0x20u, 0x4u);
    mStreamPlayer_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A20BFCu, func_08A20BFC, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A20C04u, func_08A20C04, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A20C0Cu, func_08A20C0C, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A20C14u, func_08A20C14, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A20C1Cu, mStreamPlayer_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_08A20C1C_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = mStreamPlayer_holder_class(game);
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

GT_FUNCTION(0x08A20CC8u, mStreamPlayer_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mStreamPlayer_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A20D08u, mStreamPlayer_holder_from_2, Word, (Game &game, Ptr<u32> self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    return mStreamPlayer_take_or_empty(game, self, argument_value);
}

// --- 0x08A20D48: MStreamPlayer::unload (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A20D48u, MStreamPlayer_unload, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    mStreamPlayer_holder_from(game, &holder, source);
                                    const Ptr<mStreamPlayer> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    detach_and_stop_playback(game, object + 0u);
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

GT_FUNCTION(0x08A20E80u, mStreamPlayer_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mStreamPlayer_new_object(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08A20FDCu, mStreamPlayer_destroy, Word, (Game &game, Ptr<mStreamPlayer> self)) {
    self->method_table = methods_of_mStreamPlayer;
    {
        GT_FRAME(0x10u);
        detach_and_stop_playback(game, self);
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

// mStreamPlayer_destroy_and_free(this): vtable 0x08CD0918, detach_and_stop_playback(this), SlotObject_destroy(this), then free_memory(this, 32, 4)
// (tail call).
GT_FUNCTION(0x08A21010u, mStreamPlayer_destroy_and_free, Void, (Game &game, Ptr<mStreamPlayer> self)) {
    self->method_table = methods_of_mStreamPlayer;
    {
        GT_FRAME(0x10u);
        (void)detach_and_stop_playback(game, self);
        (void)SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    }
    free_memory(game, self);
}

// Reads a script call's arguments (name, two numbers, a flag), makes the result string and stores it.
GT_FUNCTION(0x08A211BCu, MStreamPlayer_start, Word, (Game &game, u32 destination, u32 context, s32 count, Ptr<Object_08A211BC_3> arguments)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_C, 0xCu);
    u32 extra = 0u;
    if (count > 0) {
        Ptr<Object_08A211BC_item> item = arguments->first_item;
        if (item == 0u) gt_core_null_object_check(game);
        Ptr<Object_08A211BC_table> table = item->method_table;
        u32 method = table->first_method;
        low_word_before(game, table); call_address(game, method, {frame.at(0xC), item});
        float first = 0.0f, second = 1.0f;
        u32 third = 0u;
        if (count >= 2) {
            item = arguments->second_item;
            if (item == 0u) gt_core_null_object_check(game);
            first = call_pointer(game, item->method_table->second_method, {item}).f0;
            if (count >= 3) {
                item = arguments->third_item;
                if (item == 0u) gt_core_null_object_check(game);
                table = item->method_table;
                method = table->second_method;
                low_word_before(game, table);
                const GuestResult result = call_address(game, method, {item});
                second = result.f0;
                if (count >= 4) {
                    item = arguments->fC;
                    if (item == 0u) gt_core_null_object_check(game);
                    third = call_pointer(game, item->method_table->f30, {item}).v0;
                }
            }
        }
        GT_LOCAL(u32, name, 8u);
        mStreamPlayer_holder_from(game, &name, context);
        const Ptr<Object_08A208CC> object = name;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 made = start_playback(game, object, local_C, third, first, second);
        extra = made;
        gt_core_holder_destroy(game, &name);
        const u32 text = local_C;
        const u32 rep = text - 0xCu;
        if (rep != &g_empty_string_sentinel) {
            const s32 left = static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
            if (left <= 0) String_free_block(game, rep);
        }
    }
    GT_LOCAL(u32, result, 4u);
    adhoc_new_bool_object(game, address_of(result), extra);
    if (destination != address_of(result)) gt_core_holder_reset(game, destination, result);
    return gt_core_holder_destroy(game, &result);
}

GT_FUNCTION(0x08A214C8u, mSoundEffect_the_class, Word, (Game &game)) {
    return g_m_sound_effect_class;
}

GT_FUNCTION(0x08A214D4u, mSoundEffect_holder_class, Word, (Game &game)) {
    return mSoundEffect_the_class(game);
}

GT_FUNCTION(0x08A214DCu, mSoundEffect_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_sound_effect_class = result;
    return result;
}

GT_FUNCTION(0x08A21500u, mSoundEffect_forget_class, Word, (Game &game)) {
    g_m_sound_effect_class = 0u;
    return ((data_sound_effect_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A21594u, func_08A21594, Void, (Game &)) {
}

GT_FUNCTION(0x08A2159Cu, release_held_sound_objects, Void, (Game &game, Ptr<mSoundEffect> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ABBEF8> first = self->first_sound;
    if (first != 0u) {
        set_held_object_flag(game, first, 0u);
        self->first_sound = 0u;
    }
    const u32 second = self->second_sound;
    if (second != 0u) {
        release_held_sound(game, second);
        self->second_sound = 0u;
    }
}

// ---- 0x08A215F0: 0x08A2159C(this); r = 0x08ABC318(a1, 1); this->+0x14 = r; v0 = (r != 0). ----
GT_FUNCTION(0x08A215F0u, replace_held_sound_2, Void, (Game &game, Ptr<mSoundEffect> self, u32 arg)) {
    GT_FRAME(0x10u);
    release_held_sound_objects(game, self);
    const u32 result = find_first_handler_result(game, arg, 1u);
    self->second_sound = result;
}

GT_FUNCTION(0x08A21634u, mSoundEffect_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_sound_effect_class_record, text_08CAA8BC, 0x20u, 0x08A214DCu, 0x08A21C3Cu, 0x08A21500u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A21690u, mSoundEffect_new_object, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<mSoundEffect> object = allocate_memory(game, 0x20u, 0x4u);
    mSoundEffect_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A2174Cu, func_08A2174C, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A21754u, func_08A21754, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A2175Cu, func_08A2175C, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A21764u, func_08A21764, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A2176Cu, mSoundEffect_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_08A2176C_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = mSoundEffect_holder_class(game);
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

// 0x08A21858 (a0, a1 = object): 0x08A76AB4(a0, 0x08CF6ED8); tail 0x08A2176C(a0, a1).
GT_FUNCTION(0x08A21858u, mSoundEffect_holder_from_2, Word, (Game &game, Ptr<u32> object, u32 second)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, object, &g_empty_holder);
    }
    return mSoundEffect_take_or_empty(game, object, second);
}

GT_FUNCTION(0x08A218E8u, mSoundEffect_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mSoundEffect_new_object(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// ---- 0x08A21A4C ----
// Constructor: vtable 0x08CD0808 at +0 (in the first call's delay slot), 0x08A2159C(this), then 0x08A780B0(this).
GT_FUNCTION(0x08A21A4Cu, mSoundEffect_destroy_2, Word, (Game &game, Ptr<mSoundEffect> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_of_mSoundEffect;
    release_held_sound_objects(game, self);
    frame.close();
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A21A80u, mSoundEffect_destroy, Word, (Game &game, Ptr<mSoundEffect> self)) {
    self->method_table = methods_of_mSoundEffect;
    {
        GT_FRAME(0x10u);
        release_held_sound_objects(game, self);
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

// Converts the first argument to a string (with two or more, asks the second for a value first).
GT_FUNCTION(0x08A21C48u, MSoundEffect_play, Void, (Game &game, u32, u32 self, s32 count, Ptr<Object_08A21C48_3> values)) {
    if (count <= 0) return;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    mSoundEffect_holder_from(game, &local_4, self);
    const Ptr<Object_08A21C48_source> source = values->f0;
    if (source == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A21C48_table> table = source->f0;
    const u32 method = table->fC;
    call_address(game, method, {frame.at(8u), source});
    if (count >= 2) {
        const Ptr<Object_08A21C48_other> other = values->f4;
        if (other == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08A21C48_otherTable> otherTable = other->method_table;
        call_pointer(game, otherTable->method, {other});
        if (local_4 == 0u) gt_core_null_object_check(game);
    } else if (local_4 == 0u) {
        gt_core_null_object_check(game);
        if (local_4 == 0u) gt_core_null_object_check(game);
    }
    const u32 text = word(game, frame.at(8u));
    const u32 header = text - 0xCu;
    if (header != &g_empty_string_sentinel) {
        if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0)
            String_free_block(game, header);
    }
    gt_core_holder_destroy(game, &local_4);
}

GT_FUNCTION(0x08A21E28u, mSoundContext_the_class, Word, (Game &game)) {
    return g_m_sound_context_class;
}

GT_FUNCTION(0x08A21E34u, mSoundContext_holder_class, Word, (Game &game)) {
    return mSoundContext_the_class(game);
}

GT_FUNCTION(0x08A21E3Cu, mSoundContext_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_sound_context_class = result;
    return result;
}

GT_FUNCTION(0x08A21E60u, mSoundContext_forget_class, Word, (Game &game)) {
    g_m_sound_context_class = 0u;
    return ((data_sound_context_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A21E6Cu, mSoundContext_construct, Void, (Game &game, Ptr<mSoundContext> self)) {
    {
        GT_FRAME(0x10u);
        {
            SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
            self->method_table = methods_of_mSoundContext;
        }
    }
    get_global_instance(game, address_of(self->global_instance));
}

// 0x08A21EA0: 0x08A76ACC(a0), the vtable 0x08CBE7F8 at +0, then a tail call of 0x08AB8644(a0 + 0x14).
GT_FUNCTION(0x08A21EA0u, mSoundContext_construct_2, Void, (Game &game, Ptr<mSoundContext> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mSoundContext;
    frame.close();
    get_global_instance(game, address_of(self->global_instance));
}

GT_FUNCTION(0x08A21ED4u, mSoundContext_setEQ, Void, (Game &)) {
}

GT_FUNCTION(0x08A21EDCu, mSoundContext_getEQ, Void, (Game &)) {
}

GT_FUNCTION(0x08A21F84u, func_08A21F84, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A21F8Cu, func_08A21F8C, Void, (Game &game, Ptr<u32> target, u32 kEmptyName)) {
    Holder_copy(game, target, kEmptyName);
}

GT_FUNCTION(0x08A21F94u, func_08A21F94, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A21F9Cu, func_08A21F9C, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A21FA4u, mSoundContext_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_08A21FA4_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = mSoundContext_holder_class(game);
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

GT_FUNCTION(0x08A22050u, mSoundContext_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mSoundContext_take_or_empty(game, out, source);
}

// 0x08A22090 (a0, a1, a2 = a count, a3 = pointer to two objects): a temporary at sp comes from 0x08A22050 and is
// destroyed; with a count of 2 or more the two objects' virtuals +0x54 (a float) and +0x30 run and 0x08AB87C0 gets the
// temporary's +0x14 with them.
GT_FUNCTION(0x08A22090u, mSoundContext_setStereoPanWidth, Word, (Game &game, u32, u32 arg1, u32 count, Ptr<Object_08A22090_3> objects)) {
    u32 loaded = 0u;
    u32 held_value = 0u;
    u32 kept_s0 = 0u;
    float kept_f20 = 0.0f;
    GT_FRAME(0x30u);
    // The prologue's stores before the first jal (sw s2 / s1 / s0 / ra, swc1 f20 in its delay slot): the caller's
    // values, still in the registers at entry, so they are the memory state at that call.
    put(game, frame.at(0x18u), loaded);
    put(game, frame.at(0x14u), held_value);
    put(game, frame.at(0x10u), kept_s0);
    // The delay slot's `swc1 $f20, 0x20($sp)`: a bit copy of f20, as the original (`bit_cast`; a byte-wise memcpy would
    // leave the bits of a NaN unconstrained to the solver, and this word is compared at the first call).
    put(game, frame.at(0x20u), std::bit_cast<u32>(kept_f20));
    // Every call here keeps v0/v1/f0 as the callee left them (`call_result`, not `call`): `mov.s $f20, $f0` copies the
    // 0x54 virtual's f0, and a callee that leaves f0 alone (the 0x08A5BB7C stub) hands back the caller's — the caller's
    // f0 after the previous jal, not the one it had at entry, so a call that drops f0 lets a stale value reach f12.
    mSoundContext_holder_from(game, frame.at(0u), arg1);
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
    const u32 value = call_pointer(game, second->method_table->f30, {second}).v0;
    return func_08AB87C0(game, address_of(temporary->f14), value, scale);
}

GT_FUNCTION(0x08A22164u, mSoundContext_holder_from_2, Word, (Game &game, Ptr<u32> slot, u32 object)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, slot, &g_empty_holder);
    }
    return mSoundContext_take_or_empty(game, slot, object);
}

GT_FUNCTION(0x08A22210u, mSoundContext_master_output_gain, Word, (Game &game, u32, u32 source, u32 argc, Ptr<Object_08A22210_3> argv)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    mSoundContext_holder_from(game, &local_0, source);  // the cast of self: the Ref at sp
    const Ptr<Object_08A22210_self> self = local_0;
    if (self == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0890F664_1> destination = address_of(self->destination);  // the release call's delay slot reads it
    const u32 result = gt_core_holder_destroy(game, &local_0);
    if (static_cast<s32>(argc) <= 0) return result;
    const Ptr<Object_08A22210_object> object = argv->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A22210_table> table = object->method_table;          // lw v1, 0x0(s0)
    const u32 method = table->method;  // lw v0, 0x54(v1): the jalr's target
    const float value = call_pointer(game, method, {object}).f0;
    return func_08AB87B4(game, destination, value);
}

GT_FUNCTION(0x08A22304u, mSoundContext_new_object_2, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<mSoundContext> object = allocate_memory(game, 0x18u, 0x4u);
    mSoundContext_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A22354u, mSoundContext_destroy_2, Word, (Game &game, Ptr<mSoundContext> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mSoundContext;
        func_08AB86A8(game);
    }
    return SlotObject_destroy(game, self + 0x0u);
}

GT_FUNCTION(0x08A2238Cu, mSoundContext_destroy, Word, (Game &game, Ptr<mSoundContext> self)) {
    self->method_table = methods_of_mSoundContext;
    {
        GT_FRAME(0x10u);
        func_08AB86A8(game);
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A223C4u, mSoundContext_destroy_and_free, Void, (Game &game, Ptr<mSoundContext> self)) {
    {
        GT_FRAME(0x10u);
        {
            self->method_table = methods_of_mSoundContext;
            func_08AB86A8(game);
            SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
        }
    }
    free_memory(game, self);
}

// create_sized_context(out, n, x): a holder made by mSoundContext_new_object_2; with n > 0 the object *x (gt_core_null_object_check(message) when null) gives
// the size through its virtual +0x3C (else 128); func_08AB86B0(the holder's object + 0x14, size); the holder is assigned to out and released.
GT_FUNCTION(0x08A2240Cu, create_sized_context, Void, (Game &game, u32 out, u32 n, Ptr<Object_08A2240C_2> x)) {
    GT_FRAME(0x30u);
    (void)mSoundContext_new_object_2(game, frame.at(0u));
    Ptr<Object_08A2240C_object> object = word(game, frame.at(0u));
    if (static_cast<s32>(n) > 0) {
        object = x->f0;
        if (object == 0u) (void)gt_core_null_object_check(game);
        call_pointer(game, object->method_table->f3C, {object});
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
GT_FUNCTION(0x08A22E08u, mSoundContext_spu_effect_feedback, Void, (Game &game, u32 out, u32 second, u32 count, Ptr<Object_08A22CF0_3> holder)) {
    get_or_set_effect_value(game, out, second, count, holder, text_08CAAAC0, 0x10u);
}

// mSoundContext_spu_effect_feedback with other constants:
GT_FUNCTION(0x08A22E18u, mSoundContext_spu_effect_delay, Void, (Game &game, u32 out, u32 second, u32 count, Ptr<Object_08A22CF0_3> holder)) {
    get_or_set_effect_value(game, out, second, count, holder, text_08CAAAC0, 0xCu);
}

GT_FUNCTION(0x08A22E28u, mSoundContext_spu_effect_depth, Void, (Game &game, u32 out, u32 second, u32 count, Ptr<Object_08A22CF0_3> holder)) {
    get_or_set_effect_value(game, out, second, count, holder, text_08CAAAC0, 0x4u);
}

// When count > 0: reads the current record's settings and writes four text fields and one float field of the panel.
GT_FUNCTION(0x08A23118u, mSoundContext_getOutputModeParameter, Void, (Game &game, u32 output, u32, s32 count, Ptr<Object_08A23118_3> holder)) {
    GT_FRAME(0xE0);
    const u32 sp = frame.at(0);
    if (count <= 0) return;
    for (u32 offset = 0; offset < 0x88; offset += 4) put(game, sp + 0x20 + offset, 0);
    const u32 manager = find_first_handler_answer(game, text_08CAAC44);
    if (manager == 0) return;
    if (forward_query_to_object_2(game, manager, sp + 0x20) == 0) return;
    const Ptr<Object_08A23118_object> object = holder->f0;
    if (object == 0) gt_core_null_object_check(game);
    const u32 index = call_pointer(game, object->method_table->f3C, {object}).v0;
    ArrayObject_make(game, sp + 0x1C, 5);
    const Ptr<Object_08A23118_record> record = index * 0x44 + sp;
    const u32 packed = record->packed;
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
    const u32 formatted = find_value_by_numeric_key(game, pointer_cast<Object_08B20968>(&g_m_sound_context_output_mode_map), value);
    String_from_text(game, sp + 0xC, formatted, sp + 1);
    StringObject_make(game, sp + 0x10, sp + 0xC);
    text = word(game, sp + 0x10);
    if (field != sp + 0x10) gt_core_holder_reset(game, field, text);
    gt_core_holder_destroy(game, sp + 0x10);
    const u32 temporary = word(game, sp + 0xC);
    if (temporary - 0xC != &g_empty_string_sentinel && static_cast<s32>(exchange_and_add(game, temporary - 4, 0xFFFFFFFFu)) <= 0)
        String_free_block(game, temporary - 0xC);
    field = word(game, word(game, sp + 0x1C) + 0x14) + 0xC;
    adhoc_new_integer_object(game, sp + 8, record->integer_value);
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

GT_FUNCTION(0x08A2379Cu, mEngineSound_the_class, Word, (Game &game)) {
    return g_m_engine_sound_class;
}

GT_FUNCTION(0x08A238A0u, func_08A238A0, Void, (Game &game, Ptr<Object_08A23838> object)) {
    delete_held_objects(game, object);
}

GT_FUNCTION(0x08A2397Cu, mEngineSound_holder_class, Word, (Game &game)) {
    return mEngineSound_the_class(game);
}

GT_FUNCTION(0x08A23984u, mEngineSound_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_engine_sound_class = result;
    return result;
}

GT_FUNCTION(0x08A239A8u, mEngineSound_forget_class, Word, (Game &game)) {
    g_m_engine_sound_class = 0u;
    return ((data_engine_sound_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A239B4u, func_08A239B4, Float, (Game &game, Ptr<Object_08A239B4> self)) {
    return self->f14->f88;
}

GT_FUNCTION(0x08A239C0u, mEngineSound_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_engine_sound_class_record, text_08CAAC94, 0x1Cu, 0x08A23984u, 0x08A242ECu, 0x08A239A8u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A23A1Cu, func_08A23A1C, Void, (Game &game, Ptr<Object_08A23A1C> self, u32 size)) {
    reallocate_aligned_buffer(game, self->buffer, size);
}

GT_FUNCTION(0x08A23A24u, func_08A23A24, Void, (Game &game, Ptr<Object_08A23A24> self)) {
    free_buffer_3(game, self->buffer);
}

GT_FUNCTION(0x08A23A2Cu, func_08A23A2C, Void, (Game &game, Ptr<Object_08A23A2C> self)) {
    func_08A238A0(game, self->f14);
}

GT_FUNCTION(0x08A23A34u, func_08A23A34, Void, (Game &game, Ptr<Object_08A23A34> self)) {
    delete_held_objects(game, self->f14);
}

GT_FUNCTION(0x08A23A3Cu, func_08A23A3C, Void, (Game &game, Ptr<Object_08A23A3C> self, float value)) {
    func_08A23944(game, self->f14, value);
}

GT_FUNCTION(0x08A23A44u, func_08A23A44, Void, (Game &game, Ptr<Object_08A23A44> self, float value)) {
    func_08A2394C(game, self->f14, value);
}

GT_FUNCTION(0x08A23A4Cu, func_08A23A4C, Void, (Game &game, Ptr<Object_08A23A4C> self, float value)) {
    func_08A23974(game, self->f14, value);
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

GT_FUNCTION(0x08A23A78u, func_08A23A78, Void, (Game &game, Ptr<Object_08A23A78> self, float value)) {
    func_08A23954(game, self->f14, value);
}

GT_FUNCTION(0x08A23A80u, func_08A23A80, Void, (Game &game, Ptr<Object_08A23A80> self, float value)) {
    func_08A2395C(game, self->f14, value);
}

GT_FUNCTION(0x08A23A88u, func_08A23A88, Void, (Game &game, Ptr<Object_08A23A88> self, float value)) {
    func_08A23964(game, self->f14, value);
}

GT_FUNCTION(0x08A23A90u, func_08A23A90, Void, (Game &game, Ptr<Object_08A23A90> self, float value)) {
    func_08A2396C(game, self->f14, value);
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
    restart_voices(game, self->voice_object);
}

GT_FUNCTION(0x08A23BA8u, func_08A23BA8, Word, (Game &game, Ptr<Object_08A23BA8> self, Ptr<u32> a1)) {
    return String_assign(game, address_of(self->f14->f64), a1);
}

GT_FUNCTION(0x08A23BB4u, func_08A23BB4, Word, (Game &game, Ptr<Object_08A23BB4> self, Ptr<u32> a1)) {
    return String_assign(game, address_of(self->f14->f68), a1);
}

GT_FUNCTION(0x08A23BC0u, func_08A23BC0, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A23BC8u, func_08A23BC8, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A23BD0u, func_08A23BD0, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A23BD8u, func_08A23BD8, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A23BE0u, mEngineSound_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_08A23BE0_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = mEngineSound_holder_class(game);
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

// ---- the `as class` casts ----
// (a0 = the output holder, a1 = the source holder.)
GT_FUNCTION(0x08A23C8Cu, mEngineSound_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    constexpr u32 kEmptyHolder = &g_empty_holder;
    GT_FRAME(0x10u);
    Holder_copy(game, out, kEmptyHolder);
    frame.close();
    mEngineSound_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A23CCCu, mEngineSound_holder_from_2, Word, (Game &game, Ptr<u32> slot, u32 object)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, slot, &g_empty_holder);
    }
    return mEngineSound_take_or_empty(game, slot, object);
}

// --- 0x08A23D78: MEngineSound::stop (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A23D78u, MEngineSound_stop, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    mEngineSound_holder_from(game, &holder, source);
                                    const Ptr<Object_08A23A34> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    func_08A23A34(game, object + 0u);
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

// --- 0x08A23DC4: MEngineSound::play (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A23DC4u, MEngineSound_play, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    mEngineSound_holder_from(game, &holder, source);
                                    const Ptr<Object_08A23BA0> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    func_08A23BA0(game, object + 0u);
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

GT_FUNCTION(0x08A23FD8u, get_second_string, Word, (Game &game, u32 value, Ptr<Object_08A23FD8_1> object)) {
    GT_FRAME(0x10u);
    {
        const u32 self = value;
        String_copy(game, self, address_of(object->second_string_holder->f68));
        return self;
    }
}

} // namespace gt::game
