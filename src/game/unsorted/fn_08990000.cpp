// Functions from 08990000 on, in address order.
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CA3.hpp"
#include "gt/globals/08CA4.hpp"
#include "gt/globals/08CC8.hpp"
#include "gt/globals/08CCC.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFC.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0882.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x0899000Cu, clear_text_lines, Void, (Game &game, Ptr<Object_0899000C> self)) {
    constexpr u32 kEmptyStringChars = &g_empty_string_table;
    constexpr u32 kEmptyStringRep = &g_empty_string_sentinel;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 flags = self->flags;
    const u32 saved_bit = (flags >> 14) & 1u;
    self->flags = flags & ~(1u << 14);
    self->f220 = 0u;
    self->f224 = 0u;
    self->f4A8 = 0u;
    self->f4AC = 0u;
    self->f4B0 = 0u;
    self->f4B4 = 1u;
    self->f4B8 = 0u;
    self->f4BC = 0u;
    self->f4C0 = 0u;
    self->f1F4 = 1u;
    self->f168 = 0u;
    self->f16C = 0u;
    self->f166 = 1u;
    self->f120 = 1u;
    self->flags |= 0x00040000u;
    u32 slot = self + 0x228u;
    for (u32 index = 0u; index < 0x80u; ++index, slot += 4u) {
        local_4 = kEmptyStringChars;
        String_assign(game, slot, &local_4);
        const u32 chars = local_4;
        if (chars - 0xCu != kEmptyStringRep) {
            const u32 answer = exchange_and_add(game, chars - 4u, 0xFFFFFFFFu);
            if (static_cast<s32>(answer) <= 0) {
                String_free_block(game, chars - 0xCu);
            }
        }
    }
    const u32 final_flags = (self->flags & ~(1u << 14)) | (saved_bit << 14);
    self->flags = final_flags;
}

GT_FUNCTION(0x08990144u, MTextBoxFace_clear, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mTextBoxFace_holder_from(game, address_of(local_0), source);
    const Ptr<Object_0899000C> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    clear_text_lines(game, object);
    return gt_core_holder_destroy(game, &local_0);
}

// Registers the text box face's script callbacks and replaces the object's stored text handle.
GT_FUNCTION(0x08990190u, mTextBoxFace_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x20u);
    const u32 slot = frame.at(4u);
    const u32 virtual_target = self->method_table->registration_method;
    String_from_text(game, slot, text_08CA3CB8, frame.at(1u));
    call_address(game, virtual_target, {self, slot});
    const u32 data = word(game, frame.at(4u));
    const u32 representation = data - 0xCu;
    if (representation != &g_empty_string_sentinel) {
        const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
        if (remaining <= 0) String_free_block(game, representation);
    }
    const Ptr<Object_08808D54> handle = mScrollRange_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, handle);
    register_method_by_symbol(game, self, &g_method_symbol, 0x089910CCu);
    register_native_method(game, self, text_08CA3D1C, 0x08990144u);
    register_native_method(game, self, text_08CA3D24, 0x0898E358u);
    register_attribute(game, self, text_08CA3D2C, 0x0898E41Cu, 0x0898E2F4u);
    register_attribute(game, self, text_08CA3D34, 0x0898E480u, 0x0898E480u);
    register_attribute(game, self, text_08CA3D3C, 0x0898E594u, 0x0898E594u);
    register_attribute(game, self, text_08CA3D44, 0x089905CCu, 0x089905CCu);
    register_attribute(game, self, text_08CA3D4C, 0x0898E6A4u, 0x0898E6A4u);
    register_attribute(game, self, text_08CA3D5C, 0x0898E7B0u, 0x0898E7B0u);
    register_attribute(game, self, text_08CA3D70, 0x0898E8B8u, 0x0898E8B8u);
    register_attribute(game, self, text_08CA3D84, 0x0898E9C0u, 0x0898E9C0u);
    register_attribute(game, self, text_08CA3D90, 0x0898EAC8u, 0x0898EAC8u);
    register_attribute(game, self, text_08CA3D9C, 0x0898EBD0u, 0x0898EBD0u);
    register_attribute(game, self, text_08CA3DA8, 0x0898ECCCu, 0x0898ECCCu);
    register_attribute(game, self, text_08CA3DB0, 0x0898EDC8u, 0x0898EDC8u);
    register_attribute(game, self, text_08CA3DB8, 0x0898EF54u, 0x0898EF54u);
    register_attribute(game, self, text_08CA3DC0, 0x0898F064u, 0x0898F064u);
    register_attribute(game, self, text_08CA3DD4, 0x0898F168u, 0x0898F168u);
    register_attribute(game, self, text_08CA3DE8, 0x0898F26Cu, 0x0898F26Cu);
    register_attribute(game, self, text_08CA3DF8, 0x0898F360u, 0x0898F360u);
    register_attribute(game, self, text_08CA3E08, 0x0898F454u, 0x0898F454u);
    register_attribute(game, self, text_08CA3E10, 0x0898F54Cu, 0x0898F54Cu);
    register_attribute(game, self, text_08CA3E18, 0x0898F644u, 0x0898F644u);
    register_attribute(game, self, text_08CA3E28, 0x0898F738u, 0x0898F738u);
    register_attribute(game, self, text_08CA3E38, 0x0898F85Cu, 0x0898F85Cu);
    register_attribute(game, self, text_08CA3E48, 0x0898F95Cu, 0x0898F95Cu);
    register_attribute(game, self, text_08CA3E58, 0x0898FA50u, 0x0898FA50u);
    register_attribute(game, self, text_08CA3E68, 0x0898FB74u, 0x0898FB74u);
    register_attribute(game, self, text_08CA3E78, 0x0898FC74u, 0x0898FC74u);
    register_attribute(game, self, text_08CA3E84, 0x0898FD68u, 0x0898FD68u);
    register_attribute(game, self, text_08CA3E94, 0x0898FE70u, 0x0898FE70u);
    return register_native_method(game, self, text_08CA3EA0, 0x0898E210u);
}

GT_FUNCTION(0x089909FCu, func_089909FC, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_empty_textbox_face_property_map(game);
    }
    func_089908D8(game, object);
}

// Takes the reader's count and the object `other`, adds up the signed bytes at self+0x428 along the cursor into self+0x4A8, splits the
// measured value of self into whole steps (+0x4AC) and remainder (+0x4B0), then updates according to the mode at +0x4B4.
GT_FUNCTION(0x08990D6Cu, mTextBoxFace_draw_clipped_lines, Word, (Game &game, Ptr<mTextBoxFace> self, Ptr<Object_08809BB0_1> other)) {
    constexpr Ptr<Object_08990D6C_game_global> game_global = pointer_cast<Object_08990D6C_game_global>(&g_game_global);
    GT_FRAME(0x40u);
    GT_LOCAL(Object_0898D9E8_1, local_0, 0u);
    const u32 count = read_stream_lines(game, self);
    push_screen_bounds_clip(game, other);
    apply_object_draw_settings(game, self + 0x130u, other);
    u32 cursor = self->begin_index.ring_index;
    u32 total = 0u;
    local_0.ring_index = cursor;
    if (cursor != self->end_index.ring_index) {
        do {
            total += static_cast<u32>(self->line_counts[cursor]);
            advance_ring_index(game, self, &local_0, 0x80u, 1u);
            cursor = local_0.ring_index;
        } while (cursor != self->end_index.ring_index);
    }
    self->total_count = total;
    get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(self), 0u, 0u, 0u, pointer_cast<float>(&local_0));
    Ptr<Object_08990D6C_global> global = game_global->f0;
    const float divisor = psp_mul(global->f68 + 14.0f, global->scale);
    self->content_count = truncated_word(float_of(local_0.ring_index) / divisor);
    get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(self), 0u, 0u, 0u, pointer_cast<float>(&local_0));
    global = game_global->f0;
    const float steps = static_cast<float>(signed_of(self->content_count));
    const u32 mode = self->mode;
    const float factor = psp_mul(global->f68 + 14.0f, global->scale);
    self->y_position = float_of(local_0.ring_index) - psp_mul(steps, factor);
    if (mode == 0u) {
        draw_log_lines(game, self);
    } else if (mode == 1u) {
        const u32 flag = self->advance_flag;
        self->scroll_position += static_cast<float>(static_cast<s32>(count));
        if (flag != 0u) self->cursor_offset = count + self->cursor_offset;
        get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(self), 0u, 0u, 0u, pointer_cast<float>(&local_0));
        draw_scrolling_lines(game, self, float_of(local_0.ring_index));
    }
    fetch_renderer_floats(game, self + 0x130u);
    return pop_stacked_item(game, other);
}

// 0x08990F2C (a0 = this): base 0x08994FD4, vtable 0x08CCC840, +0x38 = 0x08CCCA9C, 0x08A399C0(this+0x12C, 0x08CF6ED8),
// 0x08984824(this+0x130), the 0x80-entry table of 0x08D74FDC at +0x228, the flags at +0x4A8..+0x4C0 and +0x130-relative
// ones, and bit 0x40000 set in word(this+0xE0). v0 = 1.
GT_FUNCTION(0x08990F2Cu, mTextBoxFace_construct_2, Word, (Game &game, Ptr<mTextBoxFace> self)) {
    GT_FRAME(0x10u);
    mScrollRange_construct(game, pointer_cast<mScrollRange>(self));
    self->method_table = methods_of_mTextBoxFace;
    self->f38.method_table = pointer_cast<Object_0897D5D0_0>(methods_08CCCA9C);
    func_08A399C0(game, address_of(self->stream_holder), &g_empty_holder);
    const Ptr<Object_0897D5D0> inner = self + 0x130u;
    Class_08CCE158_construct_2(game, inner);
    self->begin_index.ring_index = 0u;
    self->end_index.ring_index = 0u;
    for (u32 i = 0u; i < 0x80u; ++i) put(game, self + 0x228u + i * 4u, &g_empty_string_table);
    self->total_count = 0u;
    self->content_count = 0u;
    self->y_position = 0.0f;
    self->mode = 1u;
    self->scroll_position = 0.0f;
    self->cursor_offset = 0u;
    self->advance_flag = 0u;
    inner->is_multiline = 1u;
    put8(game, inner + 0x38u, 0u);
    put(game, inner + 0x3Cu, 0u);
    put8(game, inner + 0x36u, 1u);
    const u32 flags = word(game, self + 0xE0u) | 0x00040000u;
    self->f38.right_vector.end = 1u;
    put(game, self + 0xE0u, flags);
    return 1u;
}

// create_text_box_face(this): allocates a 1232-byte object (allocate_memory(1232, 4)), constructs it (mTextBoxFace_construct), wraps
// it in a local holder (func_0899537C), hands the holder's pointer to this (gt_core_holder_reset) unless this is the
// local itself, then releases the local (gt_core_holder_destroy).
GT_FUNCTION(0x089910CCu, create_text_box_face, Void, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, holder, 4u);
    const Ptr<mTextBoxFace> object = allocate_memory(game, 1232u, 4u);
    (void)mTextBoxFace_construct(game, object);
    local_0 = object;
    (void)func_0899537C(game, address_of(holder), address_of(local_0));
    if (self != address_of(holder)) (void)gt_core_holder_reset(game, self, holder);
    (void)gt_core_holder_destroy(game, &holder);
}

GT_FUNCTION(0x089915F0u, mSyncTimer_the_class, Word, (Game &game)) {
    return g_sync_timer_class;
}

GT_FUNCTION(0x089915FCu, mSyncTimer_holder_class, Word, (Game &game)) {
    return mSyncTimer_the_class(game);
}

GT_FUNCTION(0x08991604u, mSyncTimer_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_sync_timer_class = result;
    return result;
}

GT_FUNCTION(0x08991628u, mSyncTimer_forget_class, Word, (Game &game)) {
    g_sync_timer_class = 0u;
    return ((data_sync_timer_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x0899166Cu, mSyncTimer_construct, Void, (Game &game, Ptr<mSyncTimer> self)) {
    GT_FRAME(0x10u);
    {
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
        self->method_table = methods_of_mSyncTimer;
    }
    self->f18 = 0u;
    self->f14 = 0u;
}

// Adds 1/60 to the timer unless it is stopped.
GT_FUNCTION(0x089916A4u, advance_timer, Void, (Game &game, Ptr<Object_089916A4> self)) {
    const u32 stopped = self->f18;
    if (stopped == 0u) self->timer += std::bit_cast<float>(0x3C888889u);
}

GT_FUNCTION(0x089916D0u, func_089916D0, Void, (Game &game, Ptr<Object_089916D0> self)) {
    self->f18 = 0u;
}

// Sets the flag at +0x18 and clears +0x14.
GT_FUNCTION(0x089916D8u, func_089916D8, Word, (Game &game, Ptr<Object_089916D8> object)) {
    object->f18 = 1u;
    object->f14 = 0u;
    return 1u;
}

GT_FUNCTION(0x089916E8u, mSyncTimer_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_sync_timer_class_record, text_08CA3F64, 0x1Cu, 0x08991604u, 0x0899185Cu, 0x08991628u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08991744u, mSyncTimer_new_object, Word, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<mSyncTimer> object = allocate_memory(game, 0x1Cu, 0x4u);
    mSyncTimer_construct(game, object);
    put(game, frame.at(0u), object);
    return Holder_copy(game, out, frame.at(0u));
}

GT_FUNCTION(0x08991868u, func_08991868, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08991870u, func_08991870, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08991878u, func_08991878, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08991880u, func_08991880, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08991888u, mSyncTimer_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08991888_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mSyncTimer_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

// 0x089919A0: the 0x08CF6ED8 selection, then the assign tail.
GT_FUNCTION(0x089919A0u, mSyncTimer_holder_from, Word, (Game &game, Ptr<u32> self, u32 handle)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    return mSyncTimer_take_or_empty(game, self, handle);
}

// 0x089919E0: byte-identical body to 0x089919A0.
GT_FUNCTION(0x089919E0u, mSyncTimer_holder_from_2, Word, (Game &game, Ptr<u32> self, u32 handle)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    return mSyncTimer_take_or_empty(game, self, handle);
}

GT_FUNCTION(0x08991A20u, mSyncTimer_new_object_2, Word, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const u32 block = frame.at(0u);
    const Ptr<mSyncTimer> object = allocate_memory(game, 0x1Cu, 4u);
    mSyncTimer_construct(game, object);
    put(game, block, object);
    return Holder_copy(game, out, block);
}

GT_FUNCTION(0x08991A70u, func_08991A70, Word, (Game &game, Ptr<mSyncTimer> self)) {
    self->method_table = methods_of_mSyncTimer;
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08991A80u, mSyncTimer_destroy, Word, (Game &game, Ptr<mSyncTimer> self)) {
    self->method_table = methods_of_mSyncTimer;
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08991A90u, mSyncTimer_destroy_and_free, Void, (Game &game, Ptr<mSyncTimer> self)) {
    self->method_table = methods_of_mSyncTimer;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08991ACCu, mSequenceActor_the_class, Word, (Game &game)) {
    return g_sequence_actor_class;
}

GT_FUNCTION(0x08991AD8u, mSequenceActor_holder_class, Word, (Game &game)) {
    return mSequenceActor_the_class(game);
}

GT_FUNCTION(0x08991AE0u, mSequenceActor_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_sequence_actor_class = result;
    return result;
}

GT_FUNCTION(0x08991B04u, mSequenceActor_forget_class, Word, (Game &game)) {
    g_sequence_actor_class = 0u;
    return ((data_sequence_actor_class_id) & 0xFFFF0000u);
}

// mSequenceActor_forward_to_child_and_base(this): the virtual +0x1B8 of the object at +0x9C when set, then mActor_set_flag_clear_lower_flag(this).
GT_FUNCTION(0x08991B98u, mSequenceActor_forward_to_child_and_base, Word, (Game &game, Ptr<mSequenceActor> self)) {
    const Ptr<Object_08991E44_result> object = self->current_child;
    if (object != 0u) {
        GT_FRAME(0x10u);
        call_slot(game, object, 0x1B8u, {object});
    }
    return mActor_set_flag_clear_lower_flag(game, pointer_cast<Object_08A10A88>(self));
}

GT_FUNCTION(0x08991BD8u, mSequenceActor_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_sequence_actor_class_record, text_08CA3FD4, 0xA4u, 0x08991AE0u, 0x089922D0u, 0x08991B04u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08991C34u, mSequenceActor_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08991C34_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mSequenceActor_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08991D4Cu, func_08991D4C, Word, (Game &game, u32 target, u32 source)) {
    return func_089FFC94(game, target, source);
}

GT_FUNCTION(0x08991D54u, func_08991D54, Word, (Game &game, u32 target, u32 source)) {
    return func_089FFC94(game, target, source);
}

GT_FUNCTION(0x08991D5Cu, func_08991D5C, Word, (Game &game, u32 target, u32 source)) {
    return func_089FFC84(game, target, source);
}

GT_FUNCTION(0x08991D64u, func_08991D64, Word, (Game &game, u32 target, u32 source)) {
    return func_089FFC84(game, target, source);
}

GT_FUNCTION(0x08991D6Cu, mSequenceActor_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_089FFC94(game, out, &g_empty_holder);  // a holder that holds nothing
    mSequenceActor_take_or_empty(game, out, source);
}

// 0x08991DAC: its own selection helper and assign tail.
GT_FUNCTION(0x08991DACu, mSequenceActor_holder_from_2, Word, (Game &game, u32 self, u32 handle)) {
    {
        GT_FRAME(0x10u);
        func_089FFC94(game, self, &g_empty_holder);
    }
    return mSequenceActor_take_or_empty(game, self, handle);
}

// mSequenceActor_call_attachment_virtuals(this): virtual +0x198 of each attachment (+0x84, next +0x54), then this's virtual +0x19C.
GT_FUNCTION(0x08991DECu, mSequenceActor_call_attachment_virtuals, Void, (Game &game, Ptr<mSequenceActor> self)) {
    {
        GT_FRAME(0x10u);
        for (Ptr<Object_08991E44_result> item = self->area.head; item != 0u; item = item->next)
            call_slot(game, item, 0x198u, {item});
    }
    call_slot(game, self, 0x19Cu, {self});
}

// 0x08991E44 (a0 = object): releases the chain the object's word at +0x84 heads (each node through the virtual at
// +0x19C of its own vtable, the next one at its +0x54), then asks the object's virtual at +0x1A4 and stores the word at
// +0x10 of the object's +0x78 area when it answered non-zero, the word at (+0x78)+0xC otherwise, into +0x9C.
GT_FUNCTION(0x08991E44u, release_nodes_and_select_current, Word, (Game &game, Ptr<mSequenceActor> self)) {
    const Ptr<Object_08991E44_area> area = address_of(self->area);
    GT_FRAME(0x10u);
    for (Ptr<Object_08991E44_result> node = area->head; node != 0u; node = node->next) {
        const Ptr<Object_08991E44_table> table = node->table;
        const u32 release = table->f19C;
        low_word_before(game, table); call_address(game, release, {node});
    }
    const u32 asked = call_virtual(game, self, 0x1A4u, {self}).v0;
    const Ptr<Object_08991E44_result> stored = asked != 0u ? Ptr<Object_08991E44_result>(area->f10) : Ptr<Object_08991E44_result>(area->head);
    self->current_child = stored;
    return stored;
}

// mSequenceActor_advance(this, x) -> whether the step is done: with the flag 0x40000 of +0x60, the current child
// (+0x9C) is prepared (virtual +0x1B4 / +0x1B0 by the flag 0x80000, unless its own 0x40000 is set) and
// stepped (virtual +0x1AC); a finished child is closed (+0x1B8) and the next one (+0x50 / +0x54 by this's
// virtual +0x1A4) taken. With no child left, the repeat count +0xA0 against +0x94 restarts it
// (release_nodes_and_select_current).
GT_FUNCTION(0x08991EC4u, mSequenceActor_advance, Word, (Game &game, Ptr<mSequenceActor> self, u32 x)) {
    const u32 flags = self->flags;
    if ((flags & 0x40000u) == 0u) return 1u;
    GT_FRAME(0x10u);
    const auto method = [&](Ptr<Object_08991EC4_object_method> object, u32 offset) { return word(game, object->f0 + offset); };
    if (Ptr<Object_08991E44_result> child = self->current_child; child != 0u) {
        if ((child->flags & 0x40000u) == 0u) {
            (void)call_pointer(game, method(pointer_cast<Object_08991EC4_object_method>(child), (flags & 0x80000u) != 0u ? 436u : 432u), {child});
            child = self->current_child;
        }
        if (call_pointer(game, method(pointer_cast<Object_08991EC4_object_method>(child), 428u), {child, x}).v0 != 0u) {
            child = self->current_child;
            (void)call_pointer(game, method(pointer_cast<Object_08991EC4_object_method>(child), 440u), {child});
            const u32 forward = call_pointer(game, method(pointer_cast<Object_08991EC4_object_method>(self), 420u), {self}).v0;
            child = self->current_child;
            self->current_child = word(game, child + (forward != 0u ? 80u : 84u));
        }
        if (self->current_child != 0u) {
            return 0u;
        }
    }
    if (const u32 limit = self->loop_count; limit != 0u) {
        const u32 count = self->current_index + 1u;
        self->current_index = count;
        if (!(count < limit)) {
            return 1u;
        }
    }
    (void)release_nodes_and_select_current(game, self);
    return 0u;
}

// mSequenceActor_release_nodes_and_reset(this) -> release_nodes_and_select_current(this), clearing +0xA0 after.
GT_FUNCTION(0x08991FE0u, mSequenceActor_release_nodes_and_reset, Word, (Game &game, Ptr<mSequenceActor> self)) {
    u32 result;
    {
        GT_FRAME(0x10u);
        result = release_nodes_and_select_current(game, self);
    }
    self->current_index = 0u;
    return result;
}

GT_FUNCTION(0x08992090u, mSequenceActor_new_object, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const u32 block = frame.at(0u);
    const Ptr<mSequenceActor> object = allocate_memory(game, 0xA4u, 4u);
    mSequenceActor_construct(game, object);
    put(game, block, object);
    return func_089FFC94(game, out, block);
}

GT_FUNCTION(0x089920E0u, mSequenceActor_new_object_2, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<mSequenceActor> object = allocate_memory(game, 0xA4u, 0x4u);
    mSequenceActor_construct(game, object);
    put(game, frame.at(0u), object);
    func_089FFC94(game, out, frame.at(0u));
}

GT_FUNCTION(0x08992130u, mSequenceActor_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mSequenceActor_new_object_2(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// Constructor step: installs both vtables, then jumps to the base step.
GT_FUNCTION(0x08992170u, mSequenceActor_destroy_2, Word, (Game &game, Ptr<mSequenceActor> self)) {
    self->secondary_method_table = methods_08CCC4F0;
    self->method_table = methods_of_mSequenceActor;
    return mCompositeActor_destroy_2(game, pointer_cast<mCompositeActor>(self));
}

GT_FUNCTION(0x0899218Cu, mSequenceActor_destroy, Word, (Game &game, Ptr<mSequenceActor> self)) {
    self->secondary_method_table = methods_08CCC4F0;
    self->method_table = methods_of_mSequenceActor;
    return mCompositeActor_destroy_2(game, pointer_cast<mCompositeActor>(self));
}

GT_FUNCTION(0x089921A8u, mSequenceActor_destroy_and_free, Void, (Game &game, Ptr<mSequenceActor> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mSequenceActor;
        self->secondary_method_table = methods_08CCC4F0;
        mCompositeActor_destroy_2(game, pointer_cast<mCompositeActor>(self));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x089922DCu, mScrolledWindow_the_class, Word, (Game &game)) {
    return g_scrolled_window_class;
}

GT_FUNCTION(0x089922E8u, mScrolledWindow_holder_class, Word, (Game &game)) {
    return mScrolledWindow_the_class(game);
}

GT_FUNCTION(0x089922F0u, mScrolledWindow_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_scrolled_window_class = result;
    return result;
}

GT_FUNCTION(0x08992314u, mScrolledWindow_forget_class, Word, (Game &game)) {
    g_scrolled_window_class = 0u;
    return ((data_scrolled_window_class_id) & 0xFFFF0000u);
}

// Lays out the children of a panel inside its margins, leaving room for the two anchors (self[0x124] takes a band at the top or bottom, self[0x128] one
// at the left or right), then runs mComposite_apply_to_each_child. Only the latter when func_089673F4 answers 0.
// The child self[0x120] is kept clear of both bands, each anchor only of the other one's, and any other child gets the whole area inside the margins.
// The fast gate does not take every branch of the anchors and of the choice by child; those were read against the asm by hand.
GT_FUNCTION(0x08992320u, mScrolledWindow_layout_children, Void, (Game &game, Ptr<Object_08965BE0> self, Ptr<Object_08809BB0_1> flag)) {
    GT_FRAME(0x70u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(float, local_18, 0x18u);
    GT_LOCAL(float, local_1C, 0x1Cu);
    GT_LOCAL(Vector4, local_20, 0x20u);
    if (func_089673F4(game, pointer_cast<Object_089673F4>(self)) != 0u) {
        get_rectangle(game, self, address_of(local_8), address_of(local_C), address_of(local_10), address_of(local_14));
        get_rectangle_by_mode(game, self, 0u, 0u, &local_0, &local_4);
        const auto whole = [&](Ptr<u32> at) { return static_cast<float>(signed_of(*at)); };
        const float right_margin = whole(&local_C), bottom_margin = whole(&local_14);
        const Ptr<Object_08808D54> anchor_a = self->anchor_a;
        const float right = local_0 - right_margin;
        const float bottom = local_4 - bottom_margin;
        const float left = whole(&local_8);
        const float top = whole(&local_10);
        float bottom_band = 0.0f, top_band = 0.0f, right_band = 0.0f, left_band = 0.0f;
        if (anchor_a != 0u && are_both_checks_passed(game, self, pointer_cast<Object_08965BE0>(anchor_a)) != 0u) {
            get_size_2(game, pointer_cast<Object_08965BE0>(self->anchor_a), &local_18, &local_1C);
            get_padding(game, self->anchor_a, 0u, 0u, &local_10, &local_14);
            const u32 margins = local_10 + local_14;
            local_1C = static_cast<float>(signed_of(margins)) + local_1C;
            const u32 kind = mWidget_get_pack_side(game, self->anchor_a);
            const float gap = self->gap_y;
            const float height = local_1C;
            if (kind == 3u) {
                top_band = 0.0f;
                bottom_band = gap + height;
            } else {
                bottom_band = 0.0f;
                top_band = gap + height;
            }
        }
        const Ptr<Object_08808D54> anchor_b = self->anchor_b;
        if (anchor_b != 0u && are_both_checks_passed(game, self, pointer_cast<Object_08965BE0>(anchor_b)) != 0u) {
            get_size_2(game, pointer_cast<Object_08965BE0>(self->anchor_b), &local_18, &local_1C);
            get_padding(game, self->anchor_b, &local_8, &local_C, 0u, 0u);
            const u32 margins = local_8 + local_C;
            local_18 = static_cast<float>(signed_of(margins)) + local_18;
            const u32 kind = mWidget_get_pack_side(game, self->anchor_b);
            const float gap = self->gap_x;
            const float width = local_18;
            if (kind != 2u) {
                right_band = 0.0f;
                left_band = gap + width;
            } else {
                left_band = 0.0f;
                right_band = gap + width;
            }
        }
        func_08A16EA4(game, address_of(local_20));
        Ptr<Object_08808D54> child = self->first_child;
        if (child != 0u) {
            do {
                if (are_both_checks_passed(game, self, pointer_cast<Object_08965BE0>(child)) != 0u) {
                    float start_x, end_x, start_y, end_y;
                    if (child == self->current_child) {
                        start_x = left_band + left;
                        end_x = right - right_band;
                        start_y = top_band + top;
                        end_y = bottom - bottom_band;
                    } else if (child == self->anchor_a) {
                        start_x = left_band + left;
                        end_x = right - right_band;
                        start_y = top;
                        end_y = bottom;
                    } else if (child == self->anchor_b) {
                        start_x = left;
                        end_x = right;
                        start_y = top_band + top;
                        end_y = bottom - bottom_band;
                    } else {
                        start_x = left;
                        end_x = right;
                        start_y = top;
                        end_y = bottom;
                    }
                    func_08A17414(game, &local_20, child, start_x, end_x, start_y, end_y);
                }
                child = func_08968A38(game, child);
            } while (child != 0u);
        }
    }
    mComposite_apply_to_each_child(game, pointer_cast<Object_08A01C30>(self), flag);
}

GT_FUNCTION(0x0899268Cu, mScrolledWindow_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_scrolled_window_class_record, text_08CA404C, 0x140u, 0x089922F0u, 0x08992F5Cu, 0x08992314u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x089926E8u, mScrolledWindow_take_if_class, Word, (Game &game, u32 out, Ptr<Object_089926E8_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mScrolledWindow_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08992800u, func_08992800, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0D868(game, target, source);
}

GT_FUNCTION(0x08992808u, func_08992808, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0D868(game, target, source);
}

GT_FUNCTION(0x08992810u, func_08992810, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0D858(game, target, source);
}

GT_FUNCTION(0x08992818u, func_08992818, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0D858(game, target, source);
}

GT_FUNCTION(0x08992820u, mScrolledWindow_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_08A0D868(game, out, &g_empty_holder);  // a holder that holds nothing
    mScrolledWindow_take_or_empty(game, out, source);
}

// 0x08992860 (a0, a1 = object): 0x08A0D868(a0, 0x08CF6ED8); tail 0x08992754(a0, a1).
GT_FUNCTION(0x08992860u, mScrolledWindow_holder_from_2, Word, (Game &game, u32 object, u32 second)) {
    {
        GT_FRAME(0x10u);
        func_08A0D868(game, object, &g_empty_holder);
    }
    return mScrolledWindow_take_or_empty(game, object, second);
}

// 0x089928A0 (a0 = the owner with a count at +0xF4 and three slots at +0x120..+0x128, a1 = the stop value): clears the three
// slots, then walks the list at +0xF4 (0x08968A38 gives the next). Each entry that is not the stop value fills the first free
// slot after a 0x08994488 / 0x089ECF9C / 0x089767AC test and 0x08A76F20. Afterwards the filled slots are released with
// 0x08A0EE4C, 0x08994C00 or 0x08994574, 0x08993480 and 0x08A5B9EC.
GT_FUNCTION(0x089928A0u, bind_scroll_children, Word, (Game &game, Ptr<Object_08965BE0> owner, u32 stop)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    Ptr<Object_08808D54> node = owner->first_child;
    owner->current_child = 0u;
    owner->anchor_a = 0u;
    owner->anchor_b = 0u;
    const auto claim = [&](Ptr<Object_08808D54> entry) {
        if (owner->current_child == 0u) {
            const u32 q = mScrollable_the_class(game);
            if (gt_game_isInstanceOf(game, entry, q) != 0u) {
                owner->current_child = entry;
                return;
            }
        }
        if (owner->anchor_a == 0u) {
            const u32 q = mHScrollbar_the_class(game);
            if (gt_game_isInstanceOf(game, entry, q) != 0u) {
                owner->anchor_a = entry;
                return;
            }
        }
        if (owner->anchor_b == 0u) {
            const u32 q = mVScrollbar_the_class(game);
            if (gt_game_isInstanceOf(game, entry, q) != 0u) owner->anchor_b = entry;
        }
    };
    while (node != 0u) {
        if (node != stop) claim(node);
        node = func_08968A38(game, node);
    }
    const Ptr<Object_08808D54> answer = owner->current_child;
    Ptr<Object_08808D54> result = answer;
    if (answer != 0u) {
        if (owner->anchor_a != 0u) {
            mAdjustment_new_object_2(game, &local_0);
            set_h_adjustment(game, owner->current_child, local_0);
            set_node(game, owner->anchor_a, local_0);
            gt_core_holder_destroy(game, &local_0);
        }
        const Ptr<Object_08808D54> answer_2 = owner->anchor_b;
        result = answer_2;
        if (answer_2 != 0u) {
            mAdjustment_new_object_2(game, &local_0);
            set_v_adjustment(game, owner->current_child, local_0);
            set_node(game, owner->anchor_b, local_0);
            return gt_core_holder_destroy(game, &local_0);
        }
    }
    return result;
}

// mScrolledWindow_load_and_bind_scroll_children(this, x): as mScrollbar_walk_descendants_and_assign_slots, ending in bind_scroll_children(this, r).
GT_FUNCTION(0x089929ECu, mScrolledWindow_load_and_bind_scroll_children, Word, (Game &game, Ptr<Object_08965BE0> self, Ptr<Object_089929EC_1> x)) {
    u32 result = 0u;
    u32 answer = 0u;
    {
        GT_FRAME(0x10u);
        (void)mComposite_walk_descendants_and_set_flag(game, pointer_cast<Object_08A00574>(self), x);
        answer = call_pointer(game, x->f0->f16C, {x}).v0; result = answer;
    }
    if (answer != 0u) return bind_scroll_children(game, self, answer);
    return result;
}

GT_FUNCTION(0x08992A4Cu, mScrolledWindow_reset_scroll_children_binding, Word, (Game &game, Ptr<Object_08965BE0> self)) {
    {
        GT_FRAME(0x10u);
        (void)func_08A009BC(game, pointer_cast<Object_08A009BC>(self));
    }
    return bind_scroll_children(game, self, 0u);
}

// mScrolledWindow_reload_and_bind_scroll_children(this): mComposite_set_owner_and_reload_object(this), then bind_scroll_children(this, 0) (tail call).
GT_FUNCTION(0x08992A78u, mScrolledWindow_reload_and_bind_scroll_children, Void, (Game &game, Ptr<Object_08965BE0> self, u32 extra)) {
    {
        GT_FRAME(0x10u);
        (void)mComposite_set_owner_and_reload_object(game, pointer_cast<Object_08A02110>(self), extra);
    }
    bind_scroll_children(game, self, 0u);
}

// Sizes the container `self` from its children (list at +0xF4) and its three special ones (+0x120/+0x124/+0x128, offset at
// +0x134/+0x138), and hands the size to 0x08966CF0 when it is above zero. The result register is left as last written.
GT_FUNCTION(0x08992AA4u, mScrolledWindow_update_size_from_children, Void, (Game &game, Ptr<Object_08965BE0> self, Ptr<Object_08809BB0_1> arg)) {
    GT_FRAME(0x60u);
    const auto at = [&](u32 offset) { return frame.at(offset); };
    mComposite_update_children_inherit_flags(game, pointer_cast<Object_08A00AB0>(self), arg);
    if (move_flag_bit_up(game, pointer_cast<Object_08968DE4>(self)) == 0u) return;
    float max_x = 0.0f;
    float max_y = 0.0f;
    // Adds the sum of the bounds at 0xC/0x10 (x) and 0x14/0x18 (y) to the pair at `slot`.
    const auto add_bounds = [&](u32 slot) {
        const s32 sum_x = s32_at(game, at(0xCu)) + s32_at(game, at(0x10u));
        const s32 sum_y = s32_at(game, at(0x14u)) + s32_at(game, at(0x18u));
        const float x = static_cast<float>(sum_x) + float_at(game, at(slot));
        const float y = static_cast<float>(sum_y) + float_at(game, at(slot + 4u));
        put_float(game, at(slot), x);
        put_float(game, at(slot + 4u), y);
    };
    for (Ptr<Object_08808D54> child = self->first_child; child != 0u; child = func_08968A38(game, child)) {
        if (child == self->current_child || child == self->anchor_a || child == self->anchor_b) continue;
        if (are_both_checks_passed(game, self, pointer_cast<Object_08965BE0>(child)) == 0u) continue;
        get_size_2(game, pointer_cast<Object_08965BE0>(child), at(4u), at(8u));
        get_padding(game, child, at(0xCu), at(0x10u), at(0x14u), at(0x18u));
        add_bounds(4u);
        get_start_flags(game, child, at(0u), at(1u));
        const float x = float_at(game, at(4u));
        const float y = float_at(game, at(8u));
        if (max_x < x) max_x = x;
        if (max_y < y) max_y = y;
    }
    // The special child at self + field, when there is one and it is accepted: its bounds go to the pair at `slot`.
    const auto add_special = [&](Ptr<Object_08808D54> child, u32 field, u32 slot) {
        if (child == 0u || are_both_checks_passed(game, self, pointer_cast<Object_08965BE0>(child)) == 0u) return;
        get_size_2(game, word(game, self + field), at(slot), at(slot + 4u));
        get_padding(game, word(game, self + field), at(0xCu), at(0x10u), at(0x14u), at(0x18u));
        add_bounds(slot);
    };
    Ptr<Object_08808D54> special = self->current_child;
    put(game, at(0x1Cu), 0u);
    put(game, at(0x20u), 0u);
    add_special(special, 0x120u, 0x1Cu);
    special = self->anchor_a;
    put(game, at(0x24u), 0u);
    put(game, at(0x28u), 0u);
    add_special(special, 0x124u, 0x24u);
    special = self->anchor_b;
    put_float(game, at(0x2Cu), 0.0f);
    put_float(game, at(0x30u), 0.0f);
    add_special(special, 0x128u, 0x2Cu);
    const float third_x = float_at(game, at(0x2Cu));
    const float third_y = float_at(game, at(0x30u));
    const float first_x = float_at(game, at(0x1Cu));
    const float second_x = float_at(game, at(0x24u));
    const float wider = first_x < second_x ? second_x : first_x;
    const float first_y = float_at(game, at(0x20u));
    const float taller = first_y < third_y ? third_y : first_y;
    put_float(game, at(4u), wider);
    const float off_x = self->gap_x;
    const float off_y = self->gap_y;
    const float second_y = float_at(game, at(0x28u));
    const float width = wider + (off_x + third_x);
    const float height = taller + (off_y + second_y);
    put_float(game, at(4u), width);
    put_float(game, at(8u), height);
    const float out_x = max_x < width ? width : max_x;
    const float out_y = max_y < height ? height : max_y;
    if (!(0.0f < out_x) && !(0.0f < out_y)) return;
    call_address(game, 0x08A0D048u, {self, at(0xCu), at(0x10u), at(0x14u), at(0x18u)}, {wider, taller});
    const s32 sum_x = s32_at(game, at(0xCu)) + s32_at(game, at(0x10u));
    const s32 sum_y = s32_at(game, at(0x14u)) + s32_at(game, at(0x18u));
    set_second_float_pair(game, self, out_x + static_cast<float>(sum_x), out_y + static_cast<float>(sum_y));
}

// mScrolledWindow_construct with other constants:
GT_FUNCTION(0x08992F68u, mScrolledWindow_construct_2, Word, (Game &game, Ptr<Object_08965BE0> self)) {
    GT_FRAME(0x10u);
    mBox_construct_2(game, pointer_cast<mBox>(self));
    self->method_table = pointer_cast<Object_08965BE0_0>(methods_of_mScrolledWindow);
    self->second_method_table = methods_08CCC2F0;
    for (const u32 offset : {0x138u, 0x120u, 0x124u, 0x128u, 0x12Cu, 0x130u, 0x134u}) put(game, self + offset, 0u);
    return methods_of_mScrolledWindow;
}

GT_FUNCTION(0x08992FC0u, mScrolledWindow_construct, Void, (Game &game, Ptr<Object_08965BE0> self)) {
    GT_FRAME(0x10u);
    mBox_construct_2(game, pointer_cast<mBox>(self));
    self->method_table = pointer_cast<Object_08965BE0_0>(methods_of_mScrolledWindow);
    self->second_method_table = methods_08CCC2F0;
    for (const u32 offset : {0x138u, 0x120u, 0x124u, 0x128u, 0x12Cu, 0x130u, 0x134u}) put(game, self + offset, 0u);
}

GT_FUNCTION(0x08993018u, mScrolledWindow_new_object, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08965BE0> object = allocate_memory(game, 0x140u, 0x4u);
    mScrolledWindow_construct(game, object);
    put(game, frame.at(0u), object);
    func_08A0D868(game, out, frame.at(0u));
}

GT_FUNCTION(0x08993068u, mScrolledWindow_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mScrolledWindow_new_object(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x089930A8u, mScrolledWindow_new_object_2, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const u32 block = frame.at(0u);
    const Ptr<Object_08965BE0> object = allocate_memory(game, 0x140u, 4u);
    mScrolledWindow_construct(game, object);
    put(game, block, object);
    return func_08A0D868(game, out, block);
}

// Vtable stores at 0 and +0x38; a call on the member at +0x130 and one on the member at +0x12C, each only when non-null; tail call with this.
GT_FUNCTION(0x089930F8u, mScrolledWindow_destroy_2, Word, (Game &game, Ptr<Object_08965BE0> self)) {
    {
        GT_FRAME(0x10u);
        const u32 first = self->first_weak_ref;
        self->method_table = pointer_cast<Object_08965BE0_0>(methods_of_mScrolledWindow);
        self->second_method_table = methods_08CCC2F0;
        if (first != 0u) gt_core_object_release_weak(game, first);
        const u32 second = self->second_weak_ref;
        if (second != 0u) gt_core_object_release_weak(game, second);
    }
    return mBox_destroy_2(game, pointer_cast<mBox>(self));
}

// mScrolledWindow_destroy_and_free(this): deleting destructor — vtables 0x08CCC098 / 0x08CCC2F0, references +0x130 and +0x12C
// released, base mBox_destroy_2, 320 bytes freed.
GT_FUNCTION(0x089931C0u, mScrolledWindow_destroy_and_free, Void, (Game &game, Ptr<Object_08965BE0> self)) {
    self->method_table = pointer_cast<Object_08965BE0_0>(methods_of_mScrolledWindow);
    self->second_method_table = methods_08CCC2F0;
    {
        GT_FRAME(0x10u);
        if (const u32 a = self->first_weak_ref; a != 0u) (void)gt_core_object_release_weak(game, a);
        if (const u32 b = self->second_weak_ref; b != 0u) (void)gt_core_object_release_weak(game, b);
        mBox_destroy_2(game, pointer_cast<mBox>(self));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08993234u, mScrollbar_the_class, Word, (Game &game)) {
    return g_scrollbar_class;
}

GT_FUNCTION(0x08993240u, mScrollbar_holder_class, Word, (Game &game)) {
    return mScrollbar_the_class(game);
}

GT_FUNCTION(0x08993248u, mScrollbar_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_scrollbar_class = result;
    return result;
}

GT_FUNCTION(0x0899326Cu, mScrollbar_forget_class, Word, (Game &game)) {
    g_scrollbar_class = 0u;
    return ((data_scrollbar_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08993278u, mScrollbar_call_member, Word, (Game &game, u32 self, Ptr<Object_08993278_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->packed;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_08993278_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->offset;
        const Ptr<Object_08993278_slot> slot = object->f0 + offset;
        method = slot->method;
        low_word_before(game, slot);
    } else {
        method = pointer->offset;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

// Copy assignment: the base, then the words at +0x134 and +0x128 and the byte at +0x124.
GT_FUNCTION(0x089932B4u, mScrollbar_copy_from, Void, (Game &game, Ptr<Object_089932B4> self, Ptr<Object_089932B4_1> source)) {
    GT_FRAME(0x10u);
    mBox_copy_from(game, self, pointer_cast<Object_0896E9F4_1>(source));
    if (source == 0u) return;
    const u32 first = source->f134;
    const u8 flag = source->f124;
    const u32 second = source->f128;
    self->f134 = first;
    self->f124 = flag;
    self->f128 = second;
}

// Mode 1 with value 0xFFFF registers the object at 0x08CF43E0 and its three named entries; mode 0 with 0xFFFF ends in
// 0x08B28DC4(0x08CF442C). Otherwise the result is 0xFFFF for modes 0 and 1, and 1 for any other mode.
GT_FUNCTION(0x08993304u, mScrollbar_enlist_class, Word, (Game &game, u32 mode, u32 value)) {
    GT_FRAME(0x30u);
    if (mode == 1u) {
        if (value != 0xFFFFu) return 0xFFFFu;
        ClassRecord_enlist(game, &g_scrollbar_class_record, text_08CA40C0, 0x150u, 0x08993248u, 0x089940B0u, 0x0899326Cu);
        LightMutex_create(game, &g_scrollbar_node_mutex);
        func_0897D534(game, &g_scrollbar_registry_entry, text_08CA40C0, 0x08994274u, 0x08994230u);
        // each call gets a copy, on the frame, of a pair of words
        const auto add_entry = [&](Ptr<Object_08993304_source_add_entry> source, u32 slot, Ptr<Object_08BF0960> name, u32 label) {
            const u32 first = source->f0;
            const u32 second = source->f4;
            put(game, frame.at(slot), first);
            put(game, frame.at(slot + 4u), second);
            return initialize_list_node(game, name, label, frame.at(slot));
        };
        add_entry(pointer_cast<Object_08993304_source_add_entry>(method_08C8C184), 0x10u, &g_scrollbar_source_entry_3, text_08CA40CC);
        add_entry(pointer_cast<Object_08993304_source_add_entry>(method_08C8C17C), 0x8u, &g_scrollbar_source_entry_2, text_08CA40D8);
        return add_entry(pointer_cast<Object_08993304_source_add_entry>(method_08C8C174), 0x0u, &g_scrollbar_source_entry_1, text_08CA40E0);
    }
    if (mode != 0u) return 1u;
    if (value != 0xFFFFu) return 0xFFFFu;
    frame.close();
    return LightMutex_delete_mutex(game, &g_scrollbar_node_mutex);
}

// Holder swap under the lock 0x08CF442C: replace_holder on the object's +0x144 with a1, then tail-call the unlock 0x08B3457C.
GT_FUNCTION(0x08993480u, set_node, Void, (Game &game, Ptr<Object_08808D54> self, u32 value)) {
    {
        GT_FRAME(0x10u);
        {
            Ptr<Object_08993480_slot> slot = address_of(self->node_slot);
            gt_libc_page_heap_heap_lock(game, &g_scrollbar_node_mutex);
            if (value != 0u) gt_core_object_retain_weak(game, value);
            const u32 old = slot->node;
            if (old != 0u) gt_core_object_release_weak(game, old);
            slot->node = value;
        }
    }
    gt_libc_page_heap_heap_unlock(game, &g_scrollbar_node_mutex);
}

// mScrollbar_update_size_from_children(this): lays out this's children (+0xF4, next func_08968A38) that are_both_checks_passed accepts —
// the three special ones (+0x138 / +0x13C / +0x140) on the line layout (add_item_to_line, started from +0x120
// by construct_bound_accumulator), the rest on the free one (grow_extent_to_fit) — then sizes this to the larger of the two
// (set_second_float_pair_oriented).
GT_FUNCTION(0x089934ECu, mScrollbar_update_size_from_children, Void, (Game &game, Ptr<Object_08966DA4> self, Ptr<Object_08809BB0_1> argument)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A17D7C, line, 8u);
    GT_LOCAL(Object_08A16CFC, free, 0u);
    (void)mComposite_update_children_inherit_flags(game, pointer_cast<Object_08A00AB0>(self), argument);
    if (move_flag_bit_up(game, pointer_cast<Object_08968DE4>(self)) == 0u) return;
    (void)construct_bound_accumulator(game, pointer_cast<Object_08A17BD0>(&line), self + 288u);
    (void)func_08A16CFC(game, &free);
    for (Ptr<Object_08808D54> child = self->first_child; child != 0u; child = func_08968A38(game, child)) {
        if (are_both_checks_passed(game, pointer_cast<Object_08965BE0>(self), pointer_cast<Object_08965BE0>(child)) == 0u) continue;
        if (child == self->row_heights.begin || child == self->row_heights.end || child == self->row_heights.f8)
            (void)add_item_to_line(game, &line, child);
        else
            (void)grow_extent_to_fit(game, pointer_cast<Object_08A16D08>(&free), child);
    }
    (void)add_spacing_and_margins(game, pointer_cast<Object_08A17F08>(&line), self);
    (void)add_margins_to_size(game, pointer_cast<Object_08A16DC0>(&free), self);
    float width = line.width;
    if (const float other = float_of(free.width); !(other < width)) width = other;
    float height = line.height;
    if (const float other = float_of(free.height); !(other < height)) height = other;
    set_second_float_pair_oriented(game, pointer_cast<Object_08A17B68>(&line), self, width, height);
}

// mScrollbar_layout_children(this, arg): when func_089673F4(this) answers non-zero a transform is built (construct_layout_transform(sp + 0x18, this + 0x120), func_08A16EA4(sp + 8), fit_layout(sp + 0x18, this), get_content_rectangle(sp + 8, this)) and every child c of this[0xF4] (next = func_08968A38(c)) for which are_both_checks_passed(this, c) answers non-zero is handled by the kind of c: this[0x138] == c: place_item_in_line(sp + 0x18, c) and
// get_rectangle_maybe_transposed(sp + 0x18, c, this + 0x148, 0, this + 0x14C, 0); c == this[0x13C] or this[0x140]: place_item_in_line(sp + 0x18, c); anything else: layout_in_rectangle(sp + 8, c). Then k = get_valid_node(this) (nothing more when 0): mWidget_set_active(this[0x140], k[0x1D]) (when the object is non-null) and mWidget_set_active(this[0x13C], k[0x1C]); height_ratio = k[0x18], width_ratio = k[0x14] (callee-saved floats, restored); s2 = 1 when this[0x134] is 0 or
// when it is 1 and height_ratio < 1.0f. With this[0x138] non-zero construct_layout_transform(sp + 0x18, this + 0x120) is rebuilt and apply_optional_rect(sp + 0x18, this[0x138], sp, 0, sp + 4, 0) runs with sp[0] = this[0x148] + width_ratio * this[0x14C] and sp[4] = height_ratio * this[0x14C]; a non-zero s2 ends with mComposite_apply_to_each_child(this, arg). v0 = the last callee's.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (child == word(rt, self + 0x138u)) {`; `} else if (child == word(rt, self + 0x13Cu) || child == word(rt, self + 0x140u)) {`; `} else {`; `if (kind == 0u) return;`; `if (word(rt, self + 0x140u) != 0u) (void)call_set(rt, ctx, 0x089687D8u, {word(rt, self + 0x140u), byte_u(rt...`; `if (word(rt, self + 0x13Cu) != 0u) (void)call_set(rt, ctx, 0x089687D8u, {word(rt, self + 0x13Cu), byte_u(rt...`; `if (word(rt, self + 0x138u) != 0u) {`
GT_FUNCTION(0x089936C4u, mScrollbar_layout_children, Void, (Game &game, Ptr<Object_08966DA4> self, Ptr<Object_08809BB0_1> arg)) {
    GT_FRAME(0x60u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(Object_08A17B38, transform, 0x18u);
    GT_LOCAL(Vector4, local, 8u);
    if (func_089673F4(game, pointer_cast<Object_089673F4>(self)) != 0u) {
        construct_layout_transform(game, pointer_cast<Object_08A17C10>(&transform), self + 0x120u);
        func_08A16EA4(game, address_of(local));
        fit_layout(game, pointer_cast<Object_08A17C80>(&transform), self);
        get_content_rectangle(game, &local, self);
        Ptr<Object_08808D54> child = self->first_child;
        while (child != 0u) {
            if (are_both_checks_passed(game, pointer_cast<Object_08965BE0>(self), pointer_cast<Object_08965BE0>(child)) != 0u) {
                if (child == self->row_heights.begin) {
                    place_item_in_line(game, &transform, child);
                    get_rectangle_maybe_transposed(game, pointer_cast<Object_08A18010>(&transform), address_of(self->row_heights.begin->f0[0u]), self + 0x148u, 0u, self + 0x14Cu, 0u);
                } else if (child == self->row_heights.end || child == self->row_heights.f8) {
                    place_item_in_line(game, &transform, child);
                } else {
                    layout_in_rectangle(game, &local, child);
                }
            }
            child = func_08968A38(game, child);
        }
    }
    const Ptr<Object_08993668_result> kind = get_valid_node(game, self);
    if (kind == 0u) return;
    if (self->row_heights.f8 != 0u) (void)mWidget_set_active(game, self->row_heights.f8, kind->other_row_active);
    if (self->row_heights.end != 0u) (void)mWidget_set_active(game, pointer_cast<Object_08808D54>(self->row_heights.end), kind->end_active);
    const float height_ratio = kind->height_ratio, width_ratio = kind->width_ratio;
    const u32 mode = self->column_widths.f8;
    bool finish = mode == 0u;
    if (mode == 1u) finish = height_ratio < 1.0f;
    if (self->row_heights.begin != 0u) {
        construct_layout_transform(game, pointer_cast<Object_08A17C10>(&transform), self + 0x120u);
        const float scale = float_of(self->column_flags.f8), base = float_at(game, self + 0x148u);
        local_0 = base + hot::psp_mul(width_ratio, scale);
        local_4 = hot::psp_mul(height_ratio, scale);  // the delay slot of the jal
        apply_optional_rect(game, &transform, self->row_heights.begin, address_of(local_0), 0u, address_of(local_4), 0u);
    }
    if (finish) (void)mComposite_apply_to_each_child(game, pointer_cast<Object_08A01C30>(self), arg);
}

GT_FUNCTION(0x08993928u, mScrollbar_take_or_empty, Void, (Game &game, u32 out, Ptr<Object_08993928_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return;
    }
    const u32 type = mScrollbar_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->f0);
        return;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
    }
    gt_core_holder_destroy(game, &made);
}

// mScrollbar_walk_descendants_and_assign_slots(this, x): mComposite_walk_descendants_and_set_flag(this, x), then assign_named_child_slots(this, r) for r = x's virtual +0x16C.
GT_FUNCTION(0x08993B3Cu, mScrollbar_walk_descendants_and_assign_slots, Void, (Game &game, Ptr<Object_089939D4> self, Ptr<Object_089929EC_1> x)) {
    u32 answer = 0u;
    {
        GT_FRAME(0x10u);
        (void)mComposite_walk_descendants_and_set_flag(game, pointer_cast<Object_08A00574>(self), x);
        answer = call_pointer(game, x->f0->f16C, {x}).v0;
    }
    if (answer != 0u) assign_named_child_slots(game, self, answer);
}

// mScrollbar_reset_named_child_slots(this): func_08A009BC(this), then assign_named_child_slots(this, 0).
GT_FUNCTION(0x08993B9Cu, mScrollbar_reset_named_child_slots, Void, (Game &game, Ptr<Object_089939D4> self)) {
    {
        GT_FRAME(0x10u);
        (void)func_08A009BC(game, pointer_cast<Object_08A009BC>(self));
    }
    assign_named_child_slots(game, self, 0u);
}

// mScrollbar_reload_and_assign_child_slots(this): mComposite_set_owner_and_reload_object(this), then assign_named_child_slots(this, 0).
GT_FUNCTION(0x08993BC8u, mScrollbar_reload_and_assign_child_slots, Void, (Game &game, Ptr<Object_089939D4> self, u32 extra)) {
    {
        GT_FRAME(0x10u);
        (void)mComposite_set_owner_and_reload_object(game, pointer_cast<Object_08A02110>(self), extra);
    }
    assign_named_child_slots(game, self, 0u);
}

GT_FUNCTION(0x08993BF4u, func_08993BF4, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0D868(game, target, source);
}

GT_FUNCTION(0x08993BFCu, func_08993BFC, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0D868(game, target, source);
}

GT_FUNCTION(0x08993C04u, func_08993C04, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0D858(game, target, source);
}

GT_FUNCTION(0x08993C0Cu, func_08993C0C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0D858(game, target, source);
}

GT_FUNCTION(0x08993C14u, mScrollbar_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_08A0D868(game, out, &g_empty_holder);  // a holder that holds nothing
    mScrollbar_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08993C54u, mScrollbar_holder_from_2, Void, (Game &game, u32 out, u32 source)) {
    func_08A0D868(game, out, &g_empty_holder);  // a holder that holds nothing
    mScrollbar_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08993C94u, func_08993C94, Word, (Game &game, u32 target)) {
    return func_08A0D868(game, target, &g_empty_holder);
}

GT_FUNCTION(0x08993CA0u, func_08993CA0, Word, (Game &game, u32 target)) {
    return func_08A0D868(game, target, &g_empty_holder);
}

// mScrollbar_construct(this, x): constructor — base mBox_construct_2, vtables 0x08CC89D0 / 0x08CC8C28, the member at
// +0x120 built from x (func_08A17B10), +0x134..+0x14C cleared.
GT_FUNCTION(0x08993DECu, mScrollbar_construct, Void, (Game &game, Ptr<mScrollbar> self, u32 x)) {
    {
        GT_FRAME(0x10u);
        (void)mBox_construct_2(game, pointer_cast<mBox>(self));
        self->method_table = methods_of_mScrollbar;
        self->second_method_table = methods_08CC8C28;
        (void)func_08A17B10(game, address_of(self->f120), x);
    }
    for (const u32 at : {332u, 308u, 312u, 316u, 320u, 324u, 328u}) put(game, self + at, 0u);
}

// 0x08993E5C (a0 = this, a1 = a parameter): 0x08A0D658(this, a1), then vtable 0x08CC89D0 at +0 and the table
// 0x08CC8C28 at +0x38 (stored in the `jal` delay slot, before the callee), the member at +0x120 built by
// 0x08A17B10(self + 0x120, a1) with its word = a1, and words +0x134..+0x14C zeroed (+0x14C first).
// v0 = 0x08CC8C28: 0x08A17B10 is a leaf that never writes v0, so the caller's word survives the call.
GT_FUNCTION(0x08993E5Cu, mScrollbar_construct_2, Void, (Game &game, Ptr<mScrollbar> self, u32 argument_value)) {
    GT_FRAME(0x10u);
    mBox_construct_2(game, pointer_cast<mBox>(self));
    self->method_table = methods_of_mScrollbar;
    self->second_method_table = methods_08CC8C28;
    func_08A17B10(game, address_of(self->f120), argument_value);
    self->f14C = 0u;
    self->f134 = 0u;
    self->f138 = 0u;
    self->f13C = 0u;
    self->f140 = 0u;
    self->f144 = 0u;
    self->f148 = 0u;
}

// Destructors with two vtables: mScrollbar_destroy_2 (gt_core_object_release_weak(the object at +0x144) when set, then
// mBox_destroy_2(this)); mScrollRange_construct (after mScrollable_construct_2, clears +0x120..+0x128).
GT_FUNCTION(0x08993ECCu, mScrollbar_destroy_2, Word, (Game &game, Ptr<mScrollbar> self)) {
    const u32 object = self->f144;
    self->method_table = methods_of_mScrollbar;
    self->second_method_table = methods_08CC8C28;
    if (object != 0u) {
        GT_FRAME(0x10u);
        gt_core_object_release_weak(game, object);
    }
    return mBox_destroy_2(game, pointer_cast<mBox>(self));
}

} // namespace gt::game
