// Structured rewrites of functions from 08979C60 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08979C60 {

using namespace gt::game::structured;

namespace {

static void release_key_text_r509(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    give(ctx, &g_empty_string_sentinel);  // the shared empty string
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_08979C60
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08979C60;

// When the flag at self + 0x198 is set, calls virtual +0xCC of each non-null object of the four at +0x19C
// with (name, 1, value), where value is taken from the view 0x08977260 gives.
GT_FUNCTION(0x08979C60u, invoke_tick_callbacks, Void, (Game &game, Ptr<Object_089771F4> self)) {
    GT_FRAME(0x30u);
    const u32 enabled = self->enabled;
    if (enabled == 0u) return;
    GT_LOCAL(u32, view_slot, 0u);
    GT_LOCAL(u32, converted, 4u);
    GT_LOCAL(u32, name, 8u);
    GT_LOCAL(Object_08A5BAD8, value, 0xCu);
    Holder_copy_2(game, address_of(name), &g_empty_holder);
    Holder_make_empty(game, address_of(value));
    view_slot = func_08977260(game, pointer_cast<Object_08977260>(self));
    func_089AB244(game, &converted, address_of(view_slot));
    gt_core_holder_reset(game, &value, converted);
    gt_core_holder_destroy(game, &converted);
    for (u32 i = 0u; i < 4u; ++i) {
        const Ptr<Object_08979C60_object> object = self->tick_callbacks[i];
        if (object == 0u) continue;
        const Ptr<Object_08979C60_table> table = object->f0;
        low_word_before(game, table);
        call_address(game, table->method, {object, address_of(name), 1u, address_of(value)});
    }
    gt_core_holder_destroy(game, &value.core);
    gt_core_holder_destroy(game, &name);
}

// List owner, index: an index below the count (virtual +0x1C8) erases that 40-byte element of the list at +0xA8.
// Any other index appends a new item, built on the stack, at the end of the list.
GT_FUNCTION(0x089A1F58u, mScalarInterpolator_insert_element_at_index, Word, (Game &game, Ptr<mScalarInterpolator> self, u32 index)) {
    GT_FRAME(0x40u);
    const Ptr<Object_08BE5A78> list = address_of(self->records);
    if (signed_of(index) >= 0) {
        const u32 count = call_virtual(game, self, 0x1C8u, {self, index}).v0;
        if (signed_of(index) < signed_of(count)) {
            const Ptr<Object_089A0774> element = list->begin + index * 40u;
            return append_vector_element_in_place(game, list, element, element);
        }
    }
    GT_LOCAL(u32[10], item, 0u);
    Class_08CCF440_construct_2(game, pointer_cast<Object_089D76A8>(&item[0]));
    const Ptr<Object_089A0774> end = pointer_cast<Object_089A0774>(list->end);
    const Ptr<Object_089A0774> capacity = pointer_cast<Object_089A0774>(list->capacity);
    item[0] = methods_08CCE6E0;
    item[8] = 0u;
    item[9] = 0u;
    if (end == capacity) {
        insert_vector_element_with_reallocation(game, list, end, pointer_cast<Object_089A0774>(&item[0]));
    } else {
        Ptr<Object_089A0774> last = end;
        if (end != 0u) {
            const u32 field_0c = item[3];
            const u32 field_10 = item[4];
            const u32 field_04 = item[1];
            bits(end->fC) = field_0c;
            const u32 field_14 = item[5];
            bits(end->f10) = field_10;
            bits(end->f14) = field_14;
            const u32 field_18 = item[6];
            const u32 field_1c = item[7];
            const u32 field_08 = item[2];
            end->f4[0u] = field_04;
            end->f4[1u] = field_08;
            bits(end->f18) = field_18;
            bits(end->f1C) = field_1c;
            const u32 field_24 = item[9];
            const u32 field_20 = item[8];
            end->method_table = pointer_cast<Object_089A0774_0>(methods_08CCE6E0);
            bits(end->f24) = field_24;
            bits(end->f20) = field_20;
            last = pointer_cast<Object_089A0774>(list->end);
        }
        list->end = last + 40u;
    }
    item[0] = methods_08CCE6E0;
    return func_089D6684(game, &item[0]);
}

// Stores the shared value *value_at (weak reference) under the string key in the map at owner + 0x154, inserting
// the key if it is missing. A key that already holds a live value is left alone.
GT_FUNCTION(0x089A4EFCu, insert_weak_ref_if_expired, Void, (Game &game, Ptr<Object_089A41A8> owner, Ptr<u32> key, Ptr<u32> value_at)) {
    GT_FRAME(0x40u);
    const Ptr<Object_0897783C_object> offered = *value_at;
    if (offered == 0u) return;
    const Ptr<Object_0896BF44> map = address_of(owner->map);
    const Ptr<Object_089A4EFC_found> found = find_weak_ref_entry(game, map, key);
    const u32 end = owner + 0x158u;
    u32 slot;
    if (found != end) {
        slot = found + 0x14u;
        const Ptr<Object_089A4EFC_held> held = found->f14;
        if (held != 0u) {
            const u32 uses = held->use_count;
            if (uses != 0u) return;
        }
    } else {
        Ptr<Object_08B5F174> node = find_weak_ref_tree_lower_bound(game, map, key);
        bool insert = node == end;
        if (!insert) {
            const Ptr<Object_08838DA8_1> text = *key;
            const u32 length = word(game, text - 0xCu);
            put(game, frame.at(4u), length);
            const u32 node_length = word(game, node->entry.f0 - 0xCu);
            const Ptr<Object_089A4EFC_shorter_at_> shorter_at = node_length < length ? frame.at(8u) : frame.at(4u);
            put(game, frame.at(8u), node_length);
            const u32 shorter = shorter_at->shorter_value;
            s32 order = signed_of(gt_libc_memcmp(game, text, node->entry.f0, shorter));
            if (order == 0) order = signed_of(length - node_length);
            insert = order < 0;
        }
        if (insert) {
            const u32 entry = frame.at(0xCu);  // {key string, weak pointer}
            String_copy(game, entry, key);
            put(game, entry + 4u, 0u);
            node = insert_weak_ref_hinted(game, map, node, entry);
            const u32 pending = word(game, entry + 4u);
            if (pending != 0u) gt_core_object_release_weak(game, pending);
            release_key_text_r509(game.rt, game.ctx, word(game, entry), frame.at(0u));
        }
        slot = node + 0x14u;
    }
    const Ptr<Object_0897783C_object> value = *value_at;
    if (value != 0u) gt_core_object_retain_weak(game, value);
    const Ptr<Object_0897783C_object> old = word(game, slot);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, slot, value);
}

// Re-points the weak reference at self + 0x50 to what 0x089A95D0 finds for source (only if 0x089BD4DC and 0x089AAC8C
// agree). With no source, or nothing at word(self + 0x40) + 4, the reference is released and cleared.
GT_FUNCTION(0x089AFE84u, repoint_weak_reference_from_source, Void, (Game &game, Ptr<Object_08809BB0_1> self, Ptr<Object_08808D54> source)) {
    GT_FRAME(0x10u);
    bool linked = false;
    if (source != 0u) {
        const Ptr<Object_08808D54> link = self->navigation_state.f28;
        if (link != 0u) {
            const u32 target = link->f4;
            linked = target != 0u;
        }
    }
    if (!linked) {
        const Ptr<Object_08808D54> held = self->navigation_state.row_count;
        if (held != 0u) gt_core_object_release_weak(game, held);
        self->navigation_state.row_count = 0u;
        return;
    }
    const u32 wanted = resolve_cached_live_target(game, pointer_cast<Object_089BD4DC>(source));
    if (mRenderContext_getRootWindow(game, self) != wanted) return;
    const Ptr<Object_08808D54> found = find_flagged_descendant(game, source);
    if (found != 0u) gt_core_object_retain_weak(game, found);
    const Ptr<Object_08808D54> held = self->navigation_state.row_count;
    if (held != 0u) gt_core_object_release_weak(game, held);
    self->navigation_state.row_count = found;
}

// Under the lock at 0x08CF4A04 (nothing if it is not taken): takes two handles of the owner. A handle is live when its
// +4 is set; if the live ones differ, the first is reported, 0x089B0044 gets the second, and the second is reported.
GT_FUNCTION(0x089B00BCu, update_focus_and_notify, Void, (Game &game, Ptr<Object_08809BB0_1> owner)) {
    GT_FRAME(0x30u);
    if (try_lock_mutex(game, data_outer_page_lock) == 0u) return;
    const Ptr<Object_089F5948_2> first = get_first_live_link(game, pointer_cast<Object_089AA48C>(owner));
    if (first != 0u) gt_core_object_retain_weak(game, first);
    const Ptr<Object_08808D54> second = get_focused_widget_locked(game, owner);
    if (second != 0u) gt_core_object_retain_weak(game, second);

    const Ptr<Object_089F5948_2> live_first = first != 0u && first->f4 != 0u ? first : nullptr;
    const Ptr<Object_08808D54> live_second = second != 0u && second->f4 != 0u ? second : nullptr;
    if (live_first != live_second) {
        if (first != 0u && first->f4 != 0u) {
            const Ptr<Object_089771F4> listener = owner->event_listener;
            GT_LOCAL(u32, event, 4u);
            send_focus_leave_event(game, address_of(event), owner, first);
            push_event(game, listener, &event);
            gt_core_holder_destroy(game, &event);
        }
        const Ptr<Object_08808D54> current = second != 0u && second->f4 != 0u ? second : nullptr;
        replace_held_object_2(game, owner, current);
        if (second != 0u && second->f4 != 0u) {
            const Ptr<Object_089771F4> listener = owner->event_listener;
            GT_LOCAL(u32, event, 0u);
            send_focus_enter_event(game, address_of(event), owner, second);
            push_event(game, listener, &event);
            gt_core_holder_destroy(game, &event);
        }
    }
    if (second != 0u) gt_core_object_release_weak(game, second);
    if (first != 0u) gt_core_object_release_weak(game, first);
    gt_libc_page_heap_heap_unlock(game, data_outer_page_lock);
}

} // namespace gt::game
