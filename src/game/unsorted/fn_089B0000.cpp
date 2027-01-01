// Functions from 089B0000 on, in address order.
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CA5.hpp"
#include "gt/globals/08CBB.hpp"
#include "gt/globals/08CC7.hpp"
#include "gt/globals/08CC9.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFC.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0882.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x089B0284u, set_grabbed_widget, Void, (Game &game, Ptr<Object_08809BB0_1> self, u32 object)) {
    {
        GT_FRAME(0x10u);
        {
            Ptr<Object_089B0284_slot> slot = self + 0x54u;
            u32 value = object;
            gt_libc_page_heap_heap_lock(game, data_state_lock);
            if (value != 0u) gt_core_object_retain_weak(game, value);
            const u32 old = slot->f0;
            if (old != 0u) gt_core_object_release_weak(game, old);
            slot->f0 = value;
        }
    }
    gt_libc_page_heap_heap_unlock(game, data_state_lock);
}

// Handle plumbing selected by a2. Mode 0: a handle is taken from 0x089AB370 into sp+8 and passed to 0x089AA544 (a zero handle
// first reports 0x08CA50C4); its result goes to sp+0, and 0x08A76AAC(sp+4, sp) fills sp+4, which is released after the
// original a0 is set through 0x08A5BAD8 when it differs from sp+4; then sp+4 and sp+8 are released. Mode 1: 0x08969244(sp+0xC,
// a3) fills sp+0xC, and 0x089B0284(handle, sp+0xC) uses the handle from sp+8, then sp+0xC and sp+8 are released. Any other
// mode returns 1 with no calls. v0 is that of the last call.
GT_FUNCTION(0x089B04FCu, mRenderContext_grab_widget, Word, (Game &game, u32 owner, u32 source, u32 mode, Ptr<Object_0880B184_2> arg3)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, handle_slot, 8u);

    if (mode == 0u) {
        mRenderContext_holder_from(game, &handle_slot, source);
        const Ptr<Object_08809BB0_1> handle = handle_slot;
        if (handle == 0u) gt_core_null_object_check(game);
        const u32 value = get_grabbed_widget_locked(game, handle);
        GT_LOCAL(u32, out_slot, 0u);
        GT_LOCAL(u32, temp_slot, 4u);
        out_slot = value;
        Holder_copy_2(game, address_of(temp_slot), address_of(out_slot));
        if (owner != address_of(temp_slot)) gt_core_holder_reset(game, owner, temp_slot);
        gt_core_holder_destroy(game, &temp_slot);
        return gt_core_holder_destroy(game, &handle_slot);
    }
    if (mode == 1u) {
        GT_LOCAL(u32, scratch, 0xCu);
        mRenderContext_holder_from(game, &handle_slot, source);
        mWidget_holder_from(game, address_of(scratch), arg3);
        const Ptr<Object_08809BB0_1> handle = handle_slot;
        if (handle == 0u) gt_core_null_object_check(game);
        set_grabbed_widget(game, handle, scratch);
        gt_core_holder_destroy(game, &scratch);
        return gt_core_holder_destroy(game, &handle_slot);
    }
    return 1u;
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------
// 0x089B06B0: rebuild the two records of an object under the library lock
// ---------------------------------------------------------------------------------------------------------------------------------------------------
// If the lock 0x08CF4A04 cannot be taken (0x08B3453C answers 0) nothing happens and v0 = 0. Otherwise the two lookups of the
// object (0x089AA5A0 and 0x089AA5FC) are made, each released again through 0x08A5BA08 when it answered non-zero. A lookup counts
// as valid when it is non-zero and its word at +4 is non-zero. Only when the two valid ones DIFFER does the function publish: for
// each valid side a 0x24-byte record is allocated (0x08A5BC20), constructed with (object, side) (0x08965984), given the vtable
// (0x08CC99B8 for the first lookup, 0x08CC76D8 for the second) and published through 0x089FF120 (a handle built on the frame at
// sp + 4 / sp whose first word holds the record) whose address then goes to 0x0897783C together with word(self + 0x14) - the
// announcement, re-read before the second record because the first construction may have changed it. Then both lookups are
// released (0x08A5B930) and the lock is left (0x08B3457C); v0 is that last call's.
// The asm's second copy of the "valid" test (0x089B0884: s1 = 0, then a 0x24-byte record constructed with a null side) is
// unreachable - it retests the condition that just brought control there - so it is not reproduced.
GT_FUNCTION(0x089B06B0u, update_entered_widget_and_notify, Void, (Game &game, Ptr<Object_08809BB0_1> self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    if (try_lock_mutex(game, data_outer_page_lock) == 0u) return;  // v0 = 0
    const u32 first = get_prelight_widget_locked(game, self);
    if (first != 0u) (void)gt_core_object_retain_weak(game, first);
    const u32 second = get_locked_live_object(game, self);
    if (second != 0u) (void)gt_core_object_retain_weak(game, second);
    // An object whose count at +4 is zero is gone: read again each time, since the calls in between can release it.
    const auto alive = [&](Ptr<Object_089B06B0_object_alive> object) { return object != 0u && object->f4 != 0u ? object.address : 0u; };
    const u32 valid_first = alive(first);
    if (valid_first != alive(second)) {
        if (valid_first != 0u) {
            const Ptr<Object_089771F4> notify = self->event_listener;
            const Ptr<mLeaveEvent> created = allocate_memory(game, 0x24u, 4u);
            mWidgetEvent_construct(game, pointer_cast<Object_08965984>(created), self, valid_first);
            created->method_table = methods_of_mLeaveEvent;
            const u32 handle = frame.at(4u);
            put(game, handle, created);
            func_089FF120(game, address_of(local_C), handle);
            push_event(game, notify, &local_C);
            gt_core_holder_destroy(game, &local_C);
        }
        replace_flagged_weak_object(game, self, alive(second));
        const u32 valid_second = alive(second);
        if (valid_second != 0u) {
            const Ptr<Object_089771F4> notify = self->event_listener;
            const Ptr<mEnterEvent> created = allocate_memory(game, 0x24u, 4u);
            mWidgetEvent_construct(game, pointer_cast<Object_08965984>(created), self, valid_second);
            created->method_table = methods_of_mEnterEvent;
            const u32 handle = frame.at(0u);
            put(game, handle, created);
            func_089FF120(game, address_of(local_8), handle);
            push_event(game, notify, &local_8);
            gt_core_holder_destroy(game, &local_8);
        }
    }
    if (second != 0u) (void)gt_core_object_release_weak(game, second);
    if (first != 0u) (void)gt_core_object_release_weak(game, first);
    gt_libc_page_heap_heap_unlock(game, data_outer_page_lock);
}

GT_FUNCTION(0x089B08E4u, set_locked_weak_reference, Word, (Game &game, Ptr<Object_08809BB0_1> self, u32 object)) {
    {
        GT_FRAME(0x10u);
        {
            Ptr<Object_089B08E4_slot> slot = self + 0x48u;
            u32 value = object;
            gt_libc_page_heap_heap_lock(game, data_state_lock);
            if (value != 0u) gt_core_object_retain_weak(game, value);
            const u32 old = slot->f0;
            if (old != 0u) gt_core_object_release_weak(game, old);
            slot->f0 = value;
        }
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, data_state_lock));
}

// refresh_focused_widget(this): the record flags (bytes +0xFC set, +0xF8 and +0xF9 clear): set_topmost_focused_widget(this, get_locked_live_object(this)), else get_focused_widget_locked and
// set_locked_weak_reference(this, .); then update_entered_widget_and_notify(this) and update_focus_and_notify(this) (tail call).
GT_FUNCTION(0x089B0950u, refresh_focused_widget, Void, (Game &game, Ptr<Object_08809BB0_1> self)) {
    {
        GT_FRAME(0x10u);
        const bool fresh = self->cursor_visible != 0u && self->first_locked == 0u && self->second_locked == 0u;
        if (fresh) {
            const Ptr<Object_08808D54> value = get_locked_live_object(game, self);
            (void)set_topmost_focused_widget(game, self, value);
        } else {
            const u32 value = get_focused_widget_locked(game, self);
            (void)set_locked_weak_reference(game, self, value);
        }
        (void)update_entered_widget_and_notify(game, self);
    }
    update_focus_and_notify(game, self);
}

// mRenderContext_construct(this, a1): a constructor. SlotObject_construct(this); this[0] = D_08CBB598; this[0x14] = a1; the fields take the zeros, -1 (this[0x5C], this[0xB4]), 1 (the bytes this[0x60], 0x6E, 0xF8, 0xF9, 0x120, 0x138), 5 (this[0x70]), 2 (this[0x124]), floats (this[0xA8] / this[0xAC] = D_08CDE764 / D_08CDE760, this[0xD8] = this[0xDC] = 0.5f, this[0xE0] = -22.5f, this[0xE4] / this[0xE8] = those globals times 0.5f, this[0x110] = 0.0166667f,
// this[0x160] and the three words after it = 1.0f); this[0x17C] = this + 0x178 (and this[0x178] too); mRootTransition_new_object_for_2(this + 0x68, 0) and mProject_new_object(this + 0xB8, ..) run in between, this[0x58] and this[0xB0] take two blocks from gt_libc_memalign(0x10, 0x400) / gt_libc_memalign(0x10, 0x1000). $f0-$f3 end as the original leaves them. v0 = the second block.
GT_FUNCTION(0x089B0EACu, mRenderContext_construct, Void, (Game &game, Ptr<Object_089A8CA8> self, u32 argument)) {
    GT_FRAME(0x20u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = pointer_cast<Object_089A8CA8_0>(methods_of_mRenderContext);
    self->f14 = argument;
    self->f18.f8 = 0u;
    self->f18.f4 = 0u;
    self->f24.f8 = 0u;
    self->f24.f4 = 0u;
    self->f30.f8 = 0u;
    self->f30.f4 = 0u;
    self->f18.f0 = 0u;
    self->f5C = 0xFFFFFFFFu;
    self->f60 = 1u;
    self->f24.f0 = 0u;
    self->f30.f0 = 0u;
    self->f3C = 0u;
    for (const u32 offset : {0x40u, 0x44u, 0x48u, 0x4Cu, 0x50u, 0x54u, 0x58u}) put(game, self + offset, 0u);
    self->f64 = 0u;  // the delay slot of the jal
    mRootTransition_new_object_for_2(game, address_of(self->root_transition), 0u);
    self->event_mask = 5u;
    put8(game, self + 0x6Eu, 1u);
    put8(game, self + 0x6Cu, 0u);
    put8(game, self + 0x6Du, 0u);
    put(game, self + 0x74u, 0u);
    put(game, self + 0x7Cu, 0u);
    put(game, self + 0x78u, 0u);
    put(game, self + 0x88u, 0u);
    put(game, self + 0x84u, 0u);
    put(game, self + 0x94u, 0u);
    put(game, self + 0x90u, 0u);
    put(game, self + 0x80u, 0u);
    put(game, self + 0x8Cu, 0u);
    const float first_constant = g_default_width, second_constant = g_default_height;
    self->fA4 = 0u;
    self->default_height = second_constant;
    self->default_width = first_constant;
    self->fA0 = 0u;
    self->fB4 = 0xFFFFFFFFu;
    self->fB0 = 0u;  // the delay slot of the jal
    mProject_new_object(game, address_of(self->project));
    const float half = std::bit_cast<float>(0x3F000000u), one = std::bit_cast<float>(0x3F800000u);
    self->fBC = 0u;
    self->fC0 = 0u;
    put(game, self + 0xC4u, 0u);
    put(game, self + 0xD4u, 0u);
    put(game, self + 0xCCu, 0u);
    put(game, self + 0xD0u, 0u);
    put_float(game, self + 0xD8u, half);
    put_float(game, self + 0xDCu, half);
    put_float(game, self + 0xE0u, std::bit_cast<float>(0xC1B40000u));
    put(game, self + 0xC8u, 0u);
    put_float(game, self + 0xE4u, hot::psp_mul(g_default_width, half));
    self->f110 = float_of(0x3C888889u);
    self->fE8 = hot::psp_mul(g_default_height, half);
    self->f108 = 0u;
    self->f10C = 0u;
    self->f124 = 2u;
    self->follow_cursor_x = 1u;
    self->follow_cursor_y = 1u;
    self->f120 = 1u;
    self->fEC = 0u;
    self->fF0 = 0u;
    self->fF4 = 0u;
    self->fFA = 0u;
    self->fFB = 0u;
    self->cursor_visible = 0u;
    self->fFD = 0u;
    self->f114 = 0u;
    self->f118 = 0u;
    self->f11C = 0u;
    self->visible_children.f8 = 0u;
    self->visible_children.end = 0u;
    self->visible_children.begin = 0u;
    self->f138 = 1u;
    self->f13C = 0u;
    self->f140.f0 = 0u;
    self->f140.fC = 0u;
    self->f140.f4 = 0u;
    self->f140.f8 = 0u;
    self->f150 = 0u;
    self->f151 = 0u;
    self->f152 = 0u;
    self->f160.f4 = one;
    self->f160.fC = one;
    self->f160.f8 = one;
    self->f160.f0 = one;
    self->f170 = 0u;
    self->f174 = 0u;
    self->f178.next = address_of(self->f178);
    self->f178.prev = address_of(self->f178);  // the delay slot of the jal
    const u32 first_block = static_cast<u32>(gt_libc_memalign(game, 0x10u, 0x400u));
    self->buffer = first_block;
    const u32 second_block = static_cast<u32>(gt_libc_memalign(game, 0x10u, 0x1000u));
    self->fB0 = second_block;
}

// 0x089B1124 (a0 = object, a1 = flag word): zero-initialises the object's fields, sets the vtable 0x08CBB598 and
// the defaults, calls the sub-initialisers and two allocators (func_331840 = 0x08B35840). v0 = the last allocation.
GT_FUNCTION(0x089B1124u, mRenderContext_construct_2, Word, (Game &game, Ptr<Object_089A8CA8> self, u32 arg)) {
    u32 result = 0u;
    GT_FRAME(0x20u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = pointer_cast<Object_089A8CA8_0>(methods_of_mRenderContext);
    self->f14 = arg;
    self->f18.f8 = 0u;
    self->f18.f4 = 0u;
    self->f24.f8 = 0u;
    self->f24.f4 = 0u;
    self->f30.f8 = 0u;
    self->f30.f4 = 0u;
    self->f18.f0 = 0u;
    self->f5C = 0xFFFFFFFFu;
    self->f60 = 1u;
    self->f24.f0 = 0u;
    self->f30.f0 = 0u;
    self->f3C = 0u;
    for (u32 off = 0x40u; off <= 0x58u; off += 4u) put(game, self + off, 0u);
    self->f64 = 0u;
    mRootTransition_new_object_for_2(game, address_of(self->root_transition), 0u);

    self->event_mask = 5u;
    put8(game, self + 0x6Eu, 1u);
    put8(game, self + 0x6Cu, 0u);
    put8(game, self + 0x6Du, 0u);
    put(game, self + 0x74u, 0u);
    put(game, self + 0x7Cu, 0u);
    put(game, self + 0x78u, 0u);
    put(game, self + 0x88u, 0u);
    put(game, self + 0x84u, 0u);
    put(game, self + 0x94u, 0u);
    put(game, self + 0x90u, 0u);
    put(game, self + 0x80u, 0u);
    put(game, self + 0x8Cu, 0u);

    const float default_width = g_default_width;
    const float default_height = g_default_height;
    self->fA4 = 0u;
    self->default_height = default_height;
    self->default_width = default_width;
    self->fA0 = 0u;
    self->fB4 = 0xFFFFFFFFu;
    self->fB0 = 0u;
    mProject_new_object(game, address_of(self->project));

    const float half = std::bit_cast<float>(0x3F000000u);
    const float neg22_5 = std::bit_cast<float>(0xC1B40000u);
    const float one = std::bit_cast<float>(0x3F800000u);
    self->fBC = 0u;
    self->fC0 = 0u;
    put(game, self + 0xC4u, 0u);
    put(game, self + 0xD4u, 0u);
    put(game, self + 0xCCu, 0u);
    put(game, self + 0xD0u, 0u);

    put_float(game, self + 0xD8u, half);
    put_float(game, self + 0xDCu, half);
    put_float(game, self + 0xE0u, neg22_5);
    put(game, self + 0xC8u, 0u);
    put_float(game, self + 0xE4u, g_default_width * half);
    self->f110 = std::bit_cast<float>(0x3C888889u);
    self->fE8 = g_default_height * half;
    self->f108 = 0u;
    self->f10C = 0u;
    self->f124 = 2u;
    self->follow_cursor_x = 1u;
    self->follow_cursor_y = 1u;
    self->f120 = 1u;
    self->fEC = 0u;
    self->fF0 = 0u;
    self->fF4 = 0u;
    self->fFA = 0u;
    self->fFB = 0u;
    self->cursor_visible = 0u;
    self->fFD = 0u;
    self->f114 = 0u;
    self->f118 = 0u;
    self->f11C = 0u;

    const Ptr<Object_089ABBB0_list> t0Block = address_of(self->visible_children);
    t0Block->f8 = 0u;
    t0Block->end = 0u;
    t0Block->begin = 0u;
    self->f138 = 1u;
    self->f13C = 0u;
    self->f140.f0 = 0u;

    const Ptr<Object_089B1124_v3Block> v3Block = address_of(self->f140);
    v3Block->fC = 0u;
    v3Block->f4 = 0u;
    v3Block->f8 = 0u;
    self->f150 = 0u;
    self->f151 = 0u;
    self->f152 = 0u;

    const Ptr<Object_089B1124_a2Block> a2Block = address_of(self->f160);
    a2Block->f4 = one;
    a2Block->fC = one;
    a2Block->f8 = one;
    self->f160.f0 = one;
    self->f170 = 0u;
    self->f174 = 0u;
    const Ptr<Object_08BF8B64> a3Block = address_of(self->f178);
    self->f178.next = a3Block;
    a3Block->prev = a3Block;
    self->buffer = static_cast<u32>(gt_libc_memalign(game, 0x10u, 0x400u));
    self->fB0 = (result = static_cast<u32>(gt_libc_memalign(game, 0x10u, 0x1000u)));
    // v0 is the second allocation's result (no epilogue write).
    return result;
}

// ---- 0x089B14F0 ----
GT_FUNCTION(0x089B14F0u, close_pages, Void, (Game &game, Ptr<Object_08809BB0_1> self, Ptr<Object_088219F8> source, Ptr<Object_089AFA10_2> third)) {
    constexpr u32 kGameGlobal = &g_game_global;
    constexpr u32 kOuterLock = data_outer_page_lock;
    constexpr u32 kCopyLock = data_page_list_lock;
    constexpr u32 kVisitorTable = methods_08CCEA78;
    constexpr u32 kBaseVisitorTable = methods_08CCFD88;
    constexpr u32 kHandlerTable = methods_08CCEA88;
    constexpr u32 kHandlerCallback = 0x08BF8A7Cu;
    GT_FRAME(0x80u);
    GT_LOCAL(u32[2], local_8, 8u);
    const u32 vector = frame.at(0x10u);
    const u32 visitor = frame.at(0x1Cu);
    const u32 map = frame.at(0x20u);
    const u32 header = frame.at(0x24u);
    GT_LOCAL(u32, key_at, 4u);

    gt_libc_page_heap_heap_lock(game, kOuterLock);
    put(game, vector, 0u);
    put(game, vector + 4u, 0u);
    put(game, vector + 8u, 0u);
    gt_libc_page_heap_heap_lock(game, kCopyLock);
    if (vector != source) assign_word_vector(game, vector, pointer_cast<Object_089AFA10_2>(source));
    gt_libc_page_heap_heap_unlock(game, kCopyLock);

    const u32 last = word(game, frame.at(0x14u));
    for (Ptr<u32> cursor = word(game, vector); cursor != last; ++cursor) {
        gt_core_object_retain(game, *cursor);
        const Ptr<Object_089B14F0_entry> entry = *cursor;
        entry->flags |= 0x200u;
    }

    put(game, frame.at(0x40u), mRenderContext_get_cursor_visible(game, self));
    mRenderContext_set_cursor_visible(game, self, 0u);
    process_crossing_events(game, self, source, third);

    Ptr<Object_089B14F0_cursor_v2> cursor = word(game, frame.at(0x14u));
    const u32 first = word(game, vector);
    while (cursor != first) {
        const u32 item = word(game, cursor - 4u);
        const Ptr<Object_089B14F0_cursor_v2> position = cursor - 4u;
        put(game, visitor, kBaseVisitorTable);
        put(game, frame.at(0x34u), 0u);
        put(game, header, 0u);
        put(game, frame.at(0x28u), 0u);
        put(game, frame.at(0x2Cu), header);
        put(game, frame.at(0x30u), header);
        key_at = mNodeEvent_the_class(game);
        Ptr<Object_08B5F174> node = find_event_tree_lower_bound(game, map, address_of(key_at));
        if (node == header || key_at < node->entry.f0) {
            local_8[0] = key_at;
            local_8[1] = 0u;
            node = hint_insert_first_tree_family(game, map, node, address_of(local_8[0]));
        }
        const Ptr<Object_08A5D460> handler = static_cast<u32>(operator_new(game, 0xCu));
        handler->function = kHandlerCallback;
        handler->method_table = kHandlerTable;
        handler->adjustment = 0u;
        node->entry.key = handler;
        put(game, frame.at(0x38u), item);
        put(game, visitor, kVisitorTable);
        func_089A931C(game, self, visitor);
        const u32 object = position->f0;
        call_virtual(game, object, 0x164u, {object, self});
        func_089A9314(game, self, visitor);
        gt_core_object_release(game, position->f0);
        put(game, visitor, kVisitorTable);
        destroy_tree_object_registry(game, visitor);
        cursor = position;
    }

    func_08A5BC6C(game);
    func_08A4D2F8(game, word(game, kGameGlobal));
    u32 child = self->fBC;
    self->time_low = 0u;
    self->time_high = 0u;
    if (child != 0u) {
        call_virtual(game, child, 0x164u, {child, self});
        child = self->fBC;
        call_virtual(game, child, 0x160u, {child, self});
    }
    mRenderContext_set_cursor_visible(game, self, word(game, frame.at(0x40u)));
    func_08BF8B48(game, word(game, vector), word(game, frame.at(0x14u)));
    const u32 storage = word(game, vector);
    if (storage != 0u) free_memory(game, storage);
    gt_libc_page_heap_heap_unlock(game, kOuterLock);
}

// 0x089B17AC: a2 = a0 + 0x18, a1 = a0 + 0x30; j 0x089B14F0 (a2 first, a1 in the delay slot; a0 unchanged).
GT_FUNCTION(0x089B17ACu, func_089B17AC, Void, (Game &game, Ptr<Object_08809BB0_1> self)) {
    close_pages(game, self, self + 0x30u, address_of(self->navigation_state));
}

GT_FUNCTION(0x089B1820u, MRenderContext_clearPage, Void, (Game &game, u32, u32 source, u32 skip_clear)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    if (skip_clear == 0u) {
        mRenderContext_holder_from(game, &slot, source);
        const Ptr<Object_08809BB0_1> object = slot;
        if (object == 0u) gt_core_null_object_check(game);
        func_089B17AC(game, object);
        gt_core_holder_destroy(game, &slot);
    }
}

// ----------------------------------------------------------------------------------------------------------------------------------------------------
// 0x089B1874 (self, list, key, source): filters a pointer list and merges it with a second one. The local vector of kept pointers is reserved
// for the source's count (0x08BFB8DC(&vector, count)) and filled with the source pointers whose word at +0x60 has bit 0x80 clear (the fast
// path stores at the end word and bumps it, a full one goes to 0x08BFB9D8(&vector, end, &source[i])). When nothing was kept the whole block is
// skipped. Otherwise the global lock 0x08CF4AA4 is taken (0x08B344E0 / 0x08B3457C), list is copied into a second local vector
// (0x08BFBB38(&copy, list)), an array of count pairs is allocated (0x08A5BC20(total * 8, 4)) and 0x08BF9240(pairs, total, &pair, &tag) builds
// it: first every copied element with its running index as the second word, except the one equal to `key`, which takes the index after a gap of
// the kept vector's size (that gap index is remembered); then the kept vector's elements fill the gap from there, keeping the same running
// index. 0x08BF933C(&temporary, pairs, end) ranges over the result and 08BFA640 / 08BFA8F8 close it. The kept elements are then offered self
// through their virtual word 0x160, the lock is taken again, list is resized to `total` (0x08BF9B6C when it is bigger, 0x08BFB68C with a zero
// element when it is smaller) and the pairs' first words are copied into list's array as words, the lock released, and the three vectors
// destroyed (0x08BF8BC4 / 0x08BF8B48 and the deallocations 0x08A5BC54). The value left in the result register is that last deallocation's, or
// the capacity difference the original shifts into it when the kept vector's begin is null.
GT_FUNCTION(0x089B1874u, merge_unflagged_entries_into_list, Void, (Game &game, Ptr<Object_08809BB0_1> self, Ptr<Object_088219F8> list, u32 key, Ptr<Object_089B1874_3> source)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_08BF9240_2, local_8, 8u);
    GT_LOCAL(Object_08BFA998, local_10, 0x10u);
    const u32 source_count = static_cast<u32>(static_cast<s32>((source->f4 - source->begin)) >> 2);
    local_10.f4 = 0u;
    local_10.f0 = 0u;
    local_10.f8 = 0u;
    reserve_pointer_vector(game, &local_10, source_count);
    for (u32 i = 0; i != source_count; ++i) {
        const Ptr<Object_08BFB9D8_2> entry = source->begin + (i << 2);
        const Ptr<Object_089B1874_element> element = entry->element;
        if ((element->f60 & 0x80u) != 0u) continue;
        const Ptr<Object_089B1874_end> kept_end = local_10.f4;
        if (kept_end == local_10.f8) {
            insert_word_into_pointer_vector(game, pointer_cast<Object_089AFA10_2>(&local_10), kept_end, entry);
            continue;
        }
        if (kept_end != 0u) kept_end->element = element;
        local_10.f4 = kept_end + 4u;
    }
    if (local_10.f0 != local_10.f4) {
        put(game, frame.at(0x1Cu), 0u);
        put(game, frame.at(0x20u), 0u);
        put(game, frame.at(0x24u), 0u);
        gt_libc_page_heap_heap_lock(game, data_page_list_lock);
        if (frame.at(0x1Cu) != list) (void)assign_word_vector(game, frame.at(0x1Cu), pointer_cast<Object_089AFA10_2>(list));
        gt_libc_page_heap_heap_unlock(game, data_page_list_lock);
        const u32 copied_count = static_cast<u32>(static_cast<s32>((word(game, frame.at(0x20u)) - word(game, frame.at(0x1Cu)))) >> 2);
        const u32 kept_count = static_cast<u32>(static_cast<s32>((local_10.f4 - local_10.f0)) >> 2);
        const u32 total = copied_count + kept_count;
        put(game, frame.at(0x28u), 0u);
        put(game, frame.at(0x2Cu), 0u);
        put(game, frame.at(0x30u), 0u);
        const Ptr<Object_08BF9240> storage = allocate_memory(game, total << 3, 4u);
        put(game, frame.at(0x30u), storage + (total << 3));
        put(game, frame.at(0x28u), storage);
        put(game, frame.at(0x2Cu), storage);
        local_8.f0 = 0u;
        local_8.f4 = 0u;
        fill_n_pairs_3(game, storage, total, &local_8);
        const Ptr<Object_08BF8FC0_1> pairs = word(game, frame.at(0x28u));  // reloaded after the call
        const Ptr<Object_08BF8FC0_1> pairs_end = (total << 3) + pairs;
        put(game, frame.at(0x2Cu), pairs_end);
        // The original reloads the vector words and the pair base from the frame on every iteration.
        u32 next_index = 0u;
        u32 gap_start = static_cast<u32>(static_cast<s32>((word(game, frame.at(0x20u)) - word(game, frame.at(0x1Cu)))) >> 2);
        for (u32 i = 0; i < static_cast<u32>(static_cast<s32>((word(game, frame.at(0x20u)) - word(game, frame.at(0x1Cu)))) >> 2); ++i) {
            const u32 element = word(game, word(game, frame.at(0x1Cu)) + (i << 2));
            const Ptr<Object_089B1874_pair_base> pair_base = word(game, frame.at(0x28u));
            u32 slot = next_index;
            if (element == key) {
                gap_start = next_index;
                slot = next_index + static_cast<u32>(static_cast<s32>((local_10.f4 - local_10.f0)) >> 2);
            }
            pair_base[slot].f4 = slot;
            pair_base[slot].f0 = element;
            next_index = slot + 1u;
        }
        for (u32 i = 0; i < static_cast<u32>(static_cast<s32>((local_10.f4 - local_10.f0)) >> 2); ++i) {
            const u32 element = word(game, local_10.f0 + (i << 2));
            const Ptr<Object_089B1874_pair_base_v2> pair_base = word(game, frame.at(0x28u));
            pair_base[gap_start + i].f4 = gap_start + i;
            pair_base[gap_start + i].f0 = element;
        }
        construct_pair_container(game, frame.at(0x34u), pairs, pairs_end);
        if (word(game, frame.at(0x3Cu)) != 0u)
            stable_sort_with_buffer(game, pairs, pairs_end, word(game, frame.at(0x3Cu)), word(game, frame.at(0x38u)));
        else
            stable_sort_in_place(game, pairs, pairs_end);
        func_08BF8B58(game, word(game, frame.at(0x3Cu)));
        for (Ptr<u32> cursor = local_10.f0; cursor != local_10.f4; ++cursor) {
            const Ptr<Object_089B1874_element_v2> element = *cursor;
            call_pointer(game, element->f0->f160, {element, self});
        }
        gt_libc_page_heap_heap_lock(game, data_page_list_lock);
        const u32 list_count = static_cast<u32>(static_cast<s32>((list->end - list->begin)) >> 2);
        local_4 = 0u;
        if (total < list_count) {
            erase_render_page_word_range(game, pointer_cast<Object_08BF9B6C>(list), list->begin + (total << 2), list->end);
        } else {
            fill_insert_words(game, list, list->end, total - list_count, &local_4);
        }
        for (u32 i = 0; i != total; ++i) bits(list->begin->f0[i]) = word(game, pairs + (i << 3));
        gt_libc_page_heap_heap_unlock(game, data_page_list_lock);
        func_08BF8BC4(game, word(game, frame.at(0x28u)), word(game, frame.at(0x2Cu)));
        const u32 pairs_storage = word(game, frame.at(0x28u));
        if (pairs_storage != 0u) (void)free_memory(game, pairs_storage);
        func_08BF8B48(game, word(game, frame.at(0x1Cu)), word(game, frame.at(0x20u)));
        const u32 copy_begin = word(game, frame.at(0x1Cu));
        if (copy_begin != 0u) (void)free_memory(game, copy_begin);
    }
    func_08BF8B48(game, local_10.f0, local_10.f4);
    const u32 kept_begin = local_10.f0;
    if (kept_begin != 0u)
        free_memory(game, kept_begin);
    else
        {}
}

// 0x089B1CC8 (a0 = object, a1, a2): 0x089B1874(object, object + 0x30, a1, a2); tail 0x089AFA10(object, object + 0x30,
// object + 0x18).
GT_FUNCTION(0x089B1CC8u, merge_entries_and_process_crossings, Void, (Game &game, Ptr<Object_08809BB0_1> self, u32 second, u32 third)) {
    const Ptr<Object_088219F8> block = self + 0x30u;
    {
        GT_FRAME(0x10u);
        merge_unflagged_entries_into_list(game, self, block, second, third);
    }
    process_crossing_events(game, self, block, address_of(self->navigation_state));
}

// 0x089B1FCC (a0 = object, a1): 0x089B1874(object, object + 0x30, 0, a1); the same tail call.
GT_FUNCTION(0x089B1FCCu, append_entries_and_process_crossings, Void, (Game &game, Ptr<Object_08809BB0_1> self, u32 second)) {
    const Ptr<Object_088219F8> block = self + 0x30u;
    {
        GT_FRAME(0x10u);
        merge_unflagged_entries_into_list(game, self, block, 0u, second);
    }
    process_crossing_events(game, self, block, address_of(self->navigation_state));
}

// Pushes a page of count elements from source onto the render context, taking the page argument and leaving a0 unused.
GT_FUNCTION(0x089B2014u, MRenderContext_pushPage, Void, (Game &game, u32, u32 argument, u32 count, Ptr<Object_0880B184_2> source)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(Object_0880B184_2, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    if (static_cast<s32>(count) <= 0) return;
    put(game, frame.at(0x1Cu), 0u);
    put(game, frame.at(0x20u), 0u);
    put(game, frame.at(0x24u), 0u);
    u32 object = source->f0;
    if (object == 0u) {
        gt_core_null_object_check(game);
        object = source->f0;
    }
    if (call_virtual(game, object, 0x78u, {object}).v0 != 0u) {
        object = source->f0;
        if (object == 0u) {
            gt_core_null_object_check(game);
            object = source->f0;
        }
        count = call_virtual(game, object, 0x7Cu, {object}).v0;
        const Ptr<u8> end = word(game, frame.at(0x20u));
        const Ptr<u8> begin = word(game, frame.at(0x1Cu));
        const u32 capacity = (end - begin) >> 2;
        local_8 = 0u;
        if (count < capacity) {
            erase_render_page_word_range(game, frame.at(0x1Cu), begin + count * 4u, end);
        } else {
            fill_insert_words(game, frame.at(0x1Cu), end, count - capacity, &local_8);
        }
        for (u32 index = 0u; count != 0u;) {
            const u32 element = source->f0;
            const Ptr<u32> slot = word(game, frame.at(0x1Cu)) + index * 4u;
            if (element == 0u) gt_core_null_object_check(game);
            call_virtual(game, element, 0x84u, {address_of(local_14), element, index});
            mRootWindow_holder_from(game, address_of(local_18), &local_14);
            *slot = local_18;
            gt_core_holder_destroy(game, &local_18);
            gt_core_holder_destroy(game, &local_14.f0);
            ++index;
            if (count == index) break;
        }
    } else {
        const Ptr<u8> end = word(game, frame.at(0x20u));
        const Ptr<u8> begin = word(game, frame.at(0x1Cu));
        const u32 capacity = (end - begin) >> 2;
        local_4 = 0u;
        if (count < capacity) {
            erase_render_page_word_range(game, frame.at(0x1Cu), begin + count * 4u, end);
        } else {
            fill_insert_words(game, frame.at(0x1Cu), end, count - capacity, &local_4);
        }
        Ptr<Object_0880B184_2> cursor = source;
        for (u32 index = 0u; count != 0u;) {
            const Ptr<u32> slot = word(game, frame.at(0x1Cu)) + index * 4u;
            mRootWindow_holder_from(game, address_of(local_10), cursor);
            *slot = local_10;
            gt_core_holder_destroy(game, &local_10);
            ++index;
            ++cursor;
            if (count == index) break;
        }
    }
    mRenderContext_holder_from(game, &local_C, argument);
    const Ptr<Object_08809BB0_1> container = local_C;
    if (container == 0u) gt_core_null_object_check(game);
    append_entries_and_process_crossings(game, container, frame.at(0x1Cu));
    gt_core_holder_destroy(game, &local_C);
    func_08BF8B48(game, word(game, frame.at(0x1Cu)), word(game, frame.at(0x20u)));
    const u32 begin = word(game, frame.at(0x1Cu));
    if (begin != 0u) free_memory(game, begin);
}

// 0x089B22A4 (a0 = object, a1 = value): 0x089AB800 on the object, then three calls on the pair (+0x30, +0x18) — the
// value goes into the second one as a3 with a2 = 0 — then 0x089AB8A8 on the object (a tail call).
GT_FUNCTION(0x089B22A4u, replace_pages, Void, (Game &game, Ptr<Object_08809BB0_1> self, u32 value)) {
    const Ptr<Object_089AFA10_2> second_area = address_of(self->navigation_state);
    const Ptr<Object_088219F8> first_area = self + 0x30u;
    GT_FRAME(0x20u);
    mRenderContext_syncOutRootTransition(game, self);
    close_pages(game, self, first_area, second_area);
    merge_unflagged_entries_into_list(game, self, first_area, 0u, value);
    process_crossing_events(game, self, first_area, second_area);
    frame.close();
    mRenderContext_pageInRootTransition(game, self);
}

// Script binding of `self`'s class: calls its virtual +0x108 for a temporary string, renews the weak reference at +0x38 with
// the object from 0x08A76A94, then registers every method and attribute (name, handler or 8-byte descriptor).
GT_FUNCTION(0x089B25B4u, mRenderContext_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x100u);
    const u32 name_slot = frame.at(4u);
    const u32 virtual_method = self->method_table->registration_method;
    String_from_text(game, name_slot, text_08CA50C4, frame.at(1u));
    call_pointer(game, virtual_method, {self, name_slot});
    const u32 text = word(game, name_slot);
    const u32 header = text - 0xCu;
    if (header != &g_empty_string_sentinel && signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) {
        String_free_block(game, header);
    }

    const Ptr<Object_08808D54> created = hObject_the_class(game);
    if (created != 0u) gt_core_object_retain_weak(game, created);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, created);

    const auto method = [&](u32 name, u32 handler) { return register_native_method(game, self, name, handler); };
    const auto attribute = [&](u32 name, u32 handler) { register_attribute(game, self, name, handler, handler); };
    // Copies one 8-byte constant describing a property to the stack and gives the copy.
    const auto property = [&](u32 offset, Ptr<Object_089B25B4_source_property> source) {
        const u32 high = source->f4;
        const u32 low = source->f0;
        const u32 copy = frame.at(offset);
        put(game, copy, low);
        put(game, copy + 4u, high);
        return copy;
    };
    // The same with two constants (the copies are 8 bytes apart).
    const auto property_pair = [&](auto registrar, u32 name, u32 offset, Ptr<Object_089B25B4_first_source_property_pair> first_source, Ptr<Object_089B25B4_second_source_property_pair> second_source) {
        const u32 first_high = first_source->f4;
        const u32 second_high = second_source->f4;
        const u32 first_low = first_source->f0;
        const u32 second_low = second_source->f0;
        const u32 first = frame.at(offset);
        const u32 second = frame.at(offset - 8u);
        put(game, first, first_low);
        put(game, first + 4u, first_high);
        put(game, second, second_low);
        put(game, second + 4u, second_high);
        registrar(game, self, name, first, second);
    };

    method(text_08CA5200, 0x089B2324u);
    method(text_08CA520C, 0x089B2014u);
    method(text_08CA5218, 0x089B1D10u);
    method(text_08CA5224, 0x089AFE00u);
    method(text_08CA5230, 0x089B1820u);
    func_08BFB644(game, self, text_08CA523C, property(0xE0u, pointer_cast<Object_089B25B4_source_property>(method_08C8C8D8)));
    func_08BFB644(game, self, text_08CA524C, property(0xD8u, pointer_cast<Object_089B25B4_source_property>(method_08C8C8D0)));
    register_mrendercontext_bound_method(game, self, text_08CA525C, property(0xD0u, pointer_cast<Object_089B25B4_source_property>(method_08C8C8C8)));
    register_mrendercontext_bound_method(game, self, text_08CA526C, property(0xC8u, pointer_cast<Object_089B25B4_source_property>(method_08C8C8C0)));
    method(text_08CA527C, 0x089AB5D8u);
    method(text_08CA5284, 0x089AEF20u);
    method(text_08CA528C, 0x089AECECu);
    method(text_08CA5298, 0x089AEBE4u);
    method(text_08CA52A8, 0x089A890Cu);
    method(text_08CA52B0, 0x089A890Cu);
    method(text_08CA52B8, 0x089AB54Cu);
    method(text_08CA52C4, 0x089AB4F4u);
    method(text_08CA52D8, 0x089AB49Cu);
    method(text_08CA52EC, 0x089AB444u);
    method(text_08CA52FC, 0x089AB3ECu);
    method(text_08CA530C, 0x089AF064u);
    method(text_08CA5318, 0x089AF1CCu);
    func_08BFCC68(game, self, text_08CA5324, property(0xC0u, &g_render_context_source_property_b));
    func_08BFCC68(game, self, text_08CA5334, property(0xB8u, &g_render_context_source_property_a));
    method(text_08CA5344, 0x089AEB0Cu);
    method(text_08CA5350, 0x089AD804u);
    register_attribute_with_one_handler(game, self, text_08CA5364, 0x089AD804u, 0u);
    method(text_08CA536C, 0x089AE690u);
    method(text_08CA5378, 0x089AE57Cu);
    method(text_08CA5388, 0x089AD88Cu);
    method(text_08CA5398, 0x089AB3B0u);
    method(text_08CA53A8, 0x089AD9FCu);
    method(text_08CA53BC, 0x089ADA98u);
    method(text_08CA53D0, 0x089ABA7Cu);
    property_pair(func_08BFB06C, text_08CA53E8, 0xB0u, pointer_cast<Object_089B25B4_first_source_property_pair>(method_08C8C8A8), pointer_cast<Object_089B25B4_second_source_property_pair>(method_08C8C8A0));
    property_pair(func_08BFB4E0, text_08CA53F0, 0xA0u, pointer_cast<Object_089B25B4_first_source_property_pair>(method_08C8C898), pointer_cast<Object_089B25B4_second_source_property_pair>(method_08C8C890));
    attribute(text_08CA53FC, 0x089ADB38u);
    property_pair(func_08BFB06C, text_08CA5404, 0x90u, pointer_cast<Object_089B25B4_first_source_property_pair>(method_08C8C888), pointer_cast<Object_089B25B4_second_source_property_pair>(method_08C8C880));
    attribute(text_08CA540C, 0x089ADC30u);
    attribute(text_08CA541C, 0x089A8918u);
    attribute(text_08CA5428, 0x089ADD40u);
    property_pair(func_08BFB364, text_08CA5440, 0x80u, pointer_cast<Object_089B25B4_first_source_property_pair>(method_08C8C878), pointer_cast<Object_089B25B4_second_source_property_pair>(method_08C8C870));
    property_pair(func_08BFB1E8, text_08CA5448, 0x70u, pointer_cast<Object_089B25B4_first_source_property_pair>(method_08C8C868), pointer_cast<Object_089B25B4_second_source_property_pair>(method_08C8C860));
    property_pair(func_08BFB06C, text_08CA5450, 0x60u, pointer_cast<Object_089B25B4_first_source_property_pair>(method_08C8C858), pointer_cast<Object_089B25B4_second_source_property_pair>(method_08C8C850));
    attribute(text_08CA5460, 0x089ADE38u);
    attribute(text_08CA5474, 0x089B04FCu);
    register_fixed_function_member(game, self, text_08CA5480, 0u, 0x089AB9FCu);
    register_fixed_function_member(game, self, text_08CA5490, 0u, 0x089AFF8Cu);
    register_attribute_with_one_handler(game, self, text_08CA54A0, 0x089ADF28u, 0u);
    method(text_08CA54AC, 0x089ADF70u);
    func_08BFCFA0(game, self, text_08CA54C0, property(0x50u, pointer_cast<Object_089B25B4_source_property>(method_08C8C848)));
    property_pair(func_08BFB06C, text_08CA54D4, 0x48u, pointer_cast<Object_089B25B4_first_source_property_pair>(method_08C8C840), pointer_cast<Object_089B25B4_second_source_property_pair>(method_08C8C838));
    property_pair(func_08BFB06C, text_08CA54E4, 0x38u, pointer_cast<Object_089B25B4_first_source_property_pair>(method_08C8C830), pointer_cast<Object_089B25B4_second_source_property_pair>(method_08C8C828));
    func_08BFCE04(game, self, text_08CA54F4, property(0x28u, pointer_cast<Object_089B25B4_source_property>(method_08C8C820)));
    func_08BFCC68(game, self, text_08CA5504, property(0x20u, pointer_cast<Object_089B25B4_source_property>(method_08C8C818)));
    func_08BFCC68(game, self, text_08CA551C, property(0x18u, pointer_cast<Object_089B25B4_source_property>(method_08C8C810)));
    func_08BFCC68(game, self, text_08CA5534, property(0x10u, pointer_cast<Object_089B25B4_source_property>(method_08C8C808)));
    func_08BFCC68(game, self, text_08CA554C, property(0x08u, pointer_cast<Object_089B25B4_source_property>(method_08C8C800)));
    return method(text_08CA5564, 0x089AC020u);
}

// Writes at a0 the point at a1 plus (1 - t) * pair / 2, with pair = (a1+8, a1+0xC) and t = f12, and t * pair at a0+8
// and a0+0xC. Returns a0. All loads happen before the stores, as in the original.
GT_FUNCTION(0x089B30A8u, scale_box_about_center, Void, (Game &game, Ptr<Vector4> out, Ptr<Vector4> base, float t)) {
    const float pair_x = base->z;
    const float pair_y = base->w;
    const float point_x = base->x;
    const float point_y = base->y;
    const float half = std::bit_cast<float>(0x3F000000u);
    const float scaled_x = hot::psp_mul(pair_x, t);
    const float scaled_y = hot::psp_mul(pair_y, t);
    const float out_x = hot::psp_mul(pair_x - scaled_x, half) + point_x;
    const float out_y = hot::psp_mul(pair_y - scaled_y, half) + point_y;
    out->z = scaled_x;
    out->w = scaled_y;
    out->x = out_x;
    out->y = out_y;
}

GT_FUNCTION(0x089B3404u, mProject_the_class, Word, (Game &game)) {
    return g_project_class;
}

GT_FUNCTION(0x089B3410u, mProject_holder_class, Word, (Game &game)) {
    return mProject_the_class(game);
}

GT_FUNCTION(0x089B3418u, mProject_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_project_class = result;
    return result;
}

GT_FUNCTION(0x089B343Cu, mProject_forget_class, Word, (Game &game)) {
    g_project_class = 0u;
    return ((data_project_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x089B3448u, mProject_call_member, Word, (Game &game, Ptr<Object_089B3448> self, Ptr<Object_089B3448_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->f8;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_089B3448_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->offset;
        const Ptr<Object_089B3448_slot> slot = object->slots + offset;
        method = slot->method;
        low_word_before(game, slot);
    } else {
        method = pointer->offset;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

GT_FUNCTION(0x089B3484u, func_089B3484, Void, (Game &game, u32 self, Ptr<Object_089B3448> context)) {
    GT_FRAME(0x10u);
    func_08A037A4(game, self, context + 0x11Cu);
}

// Walks self+0xF4 through func_08968E68 until a node has bit 0x10 of its word +0x60; answers 1 then, 0 when the walk ends.
GT_FUNCTION(0x089B34F8u, has_flagged_node, Word, (Game &game, Ptr<Object_089B34F8> self)) {
    GT_FRAME(0x10u);
    Ptr<Object_08808D54> node = self->first_node;
    if (node == 0u) {
        return 0u;
    }
    for (;;) {
        if ((node->flags & 0x10u) != 0u) {
            return 1u;
        }
        const Ptr<Object_08808D54> next = func_08968E68(game, node);
        if (next == 0u) {
            return 0u;
        }
        node = next;
    }
}

// hBinaryWriter_writeBool with other constants:
GT_FUNCTION(0x089B3558u, func_089B3558, Void, (Game &game, Ptr<Object_089B34B0> object, u32 a1)) {
    set_flag_on_list_nodes(game, object, a1 & 0xFFu);
}

// get_directory(this, x) -> this, after get_directory_part(this, x + 0x118).
GT_FUNCTION(0x089B3560u, get_directory, Void, (Game &game, u32 self, Ptr<Object_089B3560_1> object)) {
    {
        GT_FRAME(0x10u);
        (void)get_directory_part(game, self, address_of(object->f118));
    }
}

GT_FUNCTION(0x089B358Cu, func_089B358C, Void, (Game &game, Ptr<Object_089B3448> self)) {
    release_owned_buffer_2(game, self + 0x120u);
}

// mProject_init_and_load_localized_file with other constants:
GT_FUNCTION(0x089B3594u, mProject_destroy_project_tree_by_mode, Void, (Game &game, Ptr<Object_089B3448> self)) {
    {
        GT_FRAME(0x10u);
        mNode_destroy_tree_if_mode_one(game, pointer_cast<Object_08969B48>(self));
    }
    func_089B358C(game, self);
}

// func_089B3688(self, first, second) -> find_value_for_key(self + 0x120, *first, second->f0).
GT_FUNCTION(0x089B3688u, func_089B3688, Word, (Game &game, Ptr<Object_089B3448> self, Ptr<u32> first, Ptr<Object_089B3688_2> second)) {
    return find_value_for_key(game, self + 0x120u, *first, second->f0);
}

GT_FUNCTION(0x089B3698u, mProject_take_if_class, Word, (Game &game, u32 out, Ptr<Object_089B3698_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mProject_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

// mProject_notify_all_and_require_script(this): the virtual +0x130 of the object at +0x11C when set, then mNode_notify_items_and_require_script(this).
GT_FUNCTION(0x089B3704u, mProject_notify_all_and_require_script, Void, (Game &game, Ptr<Object_089B3448> self)) {
    const u32 object = self->f11C;
    if (object != 0u) {
        GT_FRAME(0x10u);
        call_slot(game, object, 0x130u, {object});
    }
    mNode_notify_items_and_require_script(game, self);
}

GT_FUNCTION(0x089B3744u, mProject_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_089B3744_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = mProject_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

// mProject_destroy_project_and_clear_holder(this): func_08A004D0, then +0x11C = func_08A03794's null value.
GT_FUNCTION(0x089B37F0u, mProject_destroy_project_and_clear_holder, Void, (Game &game, Ptr<Object_089B3448> self)) {
    constexpr u32 kNullValue = &g_empty_holder;
    {
        GT_FRAME(0x20u);
        (void)func_08A004D0(game, self);
    }
    {
        Ptr<u32> out = self + 284u;
        GT_FRAME(0x20u);
        GT_LOCAL(u32, local_0, 0u);
        (void)func_08A03794(game, &local_0, kNullValue);
        if (out != address_of(local_0)) (void)gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), local_0);
        gt_core_holder_destroy(game, &local_0);
    }
}

GT_FUNCTION(0x089B3840u, mProject_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_08A013D0(game, out, &g_empty_holder);  // a holder that holds nothing
    mProject_take_or_empty(game, out, source);
}

GT_FUNCTION(0x089B390Cu, mProject_holder_from_2, Word, (Game &game, u32 self, u32 name)) {
    {
        GT_FRAME(0x10u);
        func_08A013D0(game, self, &g_empty_holder);
    }
    return mProject_take_or_empty(game, self, name);
}

GT_FUNCTION(0x089B394Cu, func_089B394C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A013C0(game, target, source);
}

GT_FUNCTION(0x089B3954u, func_089B3954, Word, (Game &game, u32 target, u32 source)) {
    return func_08A013C0(game, target, source);
}

GT_FUNCTION(0x089B395Cu, func_089B395C, Void, (Game &game, u32 target, u32 source)) {
    func_08A013D0(game, target, source);
}

GT_FUNCTION(0x089B3964u, func_089B3964, Word, (Game &game, u32 target, u32 source)) {
    return func_08A013D0(game, target, source);
}

// set_and_define_held_object(this, const holder *h): the holder +0x11C takes h; with an object, set_reference_and_cached_word(it, +0xE8)
// and define_holder_by_name(this, +0x11C).
GT_FUNCTION(0x089B396Cu, set_and_define_held_object, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_089B396C_1> h)) {
    {
        GT_FRAME(0x10u);
        if (self + 284u != h) (void)gt_core_holder_reset(game, self + 284u, h->held_object);
        const Ptr<Object_08808D54> object = self->held_object.f0;
        if (object == 0u) return;
        (void)set_reference_and_cached_word(game, object, address_of(self->child_list));
    }
    define_holder_by_name(game, self, address_of(self->held_object));
}

GT_FUNCTION(0x089B39DCu, get_string_member, Void, (Game &game, u32 self, Ptr<Object_089B3448> object)) {
    {
        GT_FRAME(0x10u);
        (void)String_copy(game, self, address_of(object->string));
    }
}

GT_FUNCTION(0x089B3A08u, func_089B3A08, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_project_map_root;
    StringTree_erase_subtree(game, &g_project_property_map, argument_value);
}

GT_FUNCTION(0x089B3A58u, func_089B3A58, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = get_project_property_map(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

// mMovieFace_movie_name with other constants:
GT_FUNCTION(0x089B3CE4u, MProject_getDir, Word, (Game &game, u32 out, u32 project)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_C, 0xCu);
    mProject_holder_from(game, address_of(local_4), project);
    const Ptr<Object_089B3560_1> object = local_4;
    if (object == 0u) gt_core_null_object_check(game);
    get_directory(game, frame.at(8u), object);
    StringObject_make(game, &local_C, frame.at(8u));
    u32 release_arg = frame.at(8u);
    if (out != address_of(local_C)) {
        release_arg = local_C;
        gt_core_holder_reset(game, out, release_arg);
    }
    gt_core_holder_destroy(game, &local_C);
    const u32 temporary = word(game, frame.at(8u));
    const u32 head = temporary - 0xCu;
    if (head != &g_empty_string_sentinel) {
        const u32 remaining = exchange_and_add(game, temporary - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(remaining) <= 0) String_free_block(game, head);
    }
    return gt_core_holder_destroy(game, &local_4);
}

// 0x089B3F78 (a0 = the object, a destructor): the vtables 0x08CBB320 at *this and 0x08CBB578 at +0x38, 0x08B48804(this
// + 0x120) and 0x08A5B9EC(this + 0x11C), then the block at +0x118 released like 0x08B87CAC does, and 0x08A0298C(this).
GT_FUNCTION(0x089B3F78u, mProject_destroy, Word, (Game &game, Ptr<Object_089B3448> self)) {
    GT_FRAME(0x20u);
    self->method_table = pointer_cast<Object_089B3448_0>(methods_of_mProject);
    self->second_method_table = methods_08CBB578;
    func_08B48804(game, self + 0x120u);
    gt_core_holder_destroy(game, self + 0x11Cu);
    const u32 block = self->string;
    const u32 inner = block - 0xCu;
    if (inner != &g_empty_string_sentinel) {
        const u32 reference = exchange_and_add(game, block - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(reference) <= 0) String_free_block(game, inner);
    }
    return mComposite_destroy_2(game, pointer_cast<mComposite>(self));
}

} // namespace gt::game
