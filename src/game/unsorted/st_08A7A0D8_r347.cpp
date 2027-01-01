// Structured rewrites of functions from 08A7A0D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB1.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Dictionary (self+0x10 -> tree): insert or update `key` (a1) with the Ref at `value` (a2), or erase the node when *value is
// null; a tree whose node count reaches 0 after an update or erase is destroyed and the dictionary's tree cleared.
GT_FUNCTION(0x08A7A0D8u, set_or_erase_entry_2, Void, (Game &game, Ptr<Object_08A7A0D8> self, Ptr<u32> key, Ptr<Object_08A7546C_2> value)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, empty_ref, 0u);
    GT_LOCAL(u32, empty_ref2, 4u);
    GT_LOCAL(u32, symbol, 8u);
    GT_LOCAL(u32, symbol2, 0xCu);
    GT_LOCAL(u32, symbol3, 0x10u);
    GT_LOCAL(u32, symbol4, 0x14u);
    const auto insert_node = [&](Ptr<Object_089BA6E8_2> tree, Ptr<Object_08B5F174> hint, Ptr<u32> empty, Ptr<u32> name, Ptr<u32> copy) {
        Holder_make_empty(game, empty);
        Symbol_copy(game, name, key);
        Holder_copy_3(game, copy, empty);
        const Ptr<Object_08B5F174> node = insert_hinted_tree_value(game, tree, hint, name);
        gt_core_holder_destroy(game, copy);
        Symbol_release(game, name);
        gt_core_holder_destroy(game, empty);
        return node;
    };
    const auto assign_value = [&](Ptr<Object_08B5F174> node) {
        const Ptr<u32> holder = node + 0x14u;
        if (value != holder) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(holder), value->f0);
    };
    if (self->f10 == 0u) {
        if (value->f0 == 0u) {
            return;
        }
        const Ptr<Object_089BA6E8_2> header = allocate_memory(game, 0x240u, 4u);
        const Ptr<Object_08B5F174> end = header + 4u;
        header->member_list.key = 0u;
        header->member_list.f0 = 0u;
        header->member_list.f4 = 0u;
        header->member_list.f8 = pointer_cast<Object_08B93AE8_result>(end);
        header->member_list.fC = pointer_cast<Object_08B93AE8_result>(end);
        self->f10 = header;
        const Ptr<Object_08B5F174> hint = find_tree_lower_bound(game, header, key);
        Ptr<Object_08B5F174> node = hint;
        if (hint == end || *key < hint->entry.f0)
            node = insert_node(header, hint, &empty_ref, &symbol, &symbol2);
        else
            {}
        assign_value(node);
        return;
    }
    const Ptr<Object_08B5F174> found = find_exact_tree_node(game, self->f10, key);
    const Ptr<Object_089BA6E8_2> tree = self->f10;
    const Ptr<Object_08B5F174> end = tree + 4u;
    if (found == end) {
        if (value->f0 == 0u) {
            return;
        }
        const Ptr<Object_08B5F174> hint = find_tree_lower_bound(game, tree, key);
        Ptr<Object_08B5F174> node = hint;
        if (hint == end || *key < hint->entry.f0)
            node = insert_node(tree, hint, &empty_ref2, &symbol3, &symbol4);
        else
            {}
        assign_value(node);
        return;
    }
    const Ptr<Object_089F09EC_1> holder = found + 0x14u;
    if (value->f0 != 0u) {
        bool dispatched = false;
        if (holder->string_data != 0u) {
            const Ptr<Object_08A7A0D8_object> object = pointer_cast<Object_08A7A0D8_object>(holder->string_data);
            if (call_virtual(game, object, 0x28u, {object}).v0 != 0u) {
                const Ptr<Object_08A7A0D8_object> target = pointer_cast<Object_08A7A0D8_object>(holder->string_data);
                if (target == 0u) gt_core_null_object_check(game);
                call_virtual(game, target, 0x64u, {target, value});
                dispatched = true;
            }
        }
        if (!dispatched && value != holder) {
            gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(holder), value->f0);
        }
    } else {
        const Ptr<Object_08A7A0D8_removed> removed = unlink_tree_node_and_rebalance(game, found, end);
        gt_core_holder_destroy(game, removed + 0x14u);
        Symbol_release(game, address_of(removed->symbol));
        free_memory(game, removed);
        tree->member_list.key -= 1u;
    }
    const Ptr<Object_089BA6E8_2> current = self->f10;
    const Ptr<Object_089BA6E8_2> count = current->member_list.key;
    if (count != 0u) return;
    self->f10 = 0u;
    if (current == 0u) return;
    destroy_symbol_keyed_subtree(game, current, current->member_list.f4);
    free_memory(game, current);
}

// Smart-pointer assignment: when destination (a1) is not the holder at self+0x14, tail-jumps to 0x08A5BAD8 (retain new, release old).
GT_FUNCTION(0x08A7B42Cu, Class_08CD40C8_copy_held_value, Word, (Game &game, Ptr<Object_08A7B42C> self, u32 destination)) {
    const Ptr<u32> holder = address_of(self->held_object);
    if (holder == destination) return holder;
    return gt_core_holder_reset(game, destination, *holder);
}

// For a1 == 0xFFFF: a0 == 1 calls 0x08B28DCC(0x08CFF450) then tail-calls 0x08A92114 with six constants; a0 == 0
// tail-calls 0x08B28DC4(0x08CFF450, 0xFFFF). v0 is 0xFFFF for a0 == 0 or 1, else 1.
GT_FUNCTION(0x08A7BD0Cu, hModule_enlist_class, Word, (Game &game, u32 selector, u32 priority)) {
    u32 result = 0u;
    u32 target = 0u;
    {
        GT_FRAME(0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{31u, 0x0u}});
        result = 1u;
        if (selector == 1u) {
            result = 0xFFFFu;
            if (priority == 0xFFFFu) {
                result = LightMutex_create(game, &g_attach_cache_lock);
                target = 0x08A92114u;
            }
        } else if (selector == 0u) {
            result = 0xFFFFu;
            if (priority == 0xFFFFu) target = 0x08B28DC4u;
        }
    }
    if (target == 0x08A92114u)
        return ClassRecord_enlist(game, &g_class_record_module, text_08CB131C, 0x38u, 0x08A7BC90u, 0x08A7F134u, 0x08A7BCB4u);
    else if (target == 0x08B28DC4u)
        return LightMutex_delete_mutex(game, &g_attach_cache_lock);
    return result;
}

// Sets the holder `out` (a1) to a bool object: self's 64-bit value (+0x1C:+0x18) is below the one returned by *ptr's (a3)
// virtual +0x40, signed on the high word. Built in a frame temporary that is dropped afterwards.
GT_FUNCTION(0x08A83AC0u, pair_less_than_holder, Word, (Game &game, Ptr<Object_08A83AC0> self, u32 out, u32, Ptr<Object_08A83AC0_3> ptr)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 object = ptr->f0;
    const u32 low = self->f18;
    const u32 high = self->f1C;
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult both = call_virtual(game, object, 0x40u, {object});
    const u32 result_lo = both.v0;
    const u32 result_hi = both.v1;
    u32 flag = 0u;
    if (signed_of(high) < signed_of(result_hi)) flag = 1u;
    else if (high == result_hi && low < result_lo) flag = 1u;
    adhoc_new_bool_object(game, address_of(local_0), flag);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// Resets the shared pointer at self+0x18 to `destination` (a1) through holder_reset unless it already is that pointer.
GT_FUNCTION(0x08A84990u, hLocalVariable_get_held_value, Word, (Game &game, Ptr<hLocalVariable> self, u32 destination)) {
    const Ptr<u32> holder = address_of(self->value_holder);
    if (holder == destination) return holder;
    return gt_core_holder_reset(game, destination, *holder);
}

// Adds 1.0 to the float at self+0x14, has 0x08A87EEC build an object from the OLD value in a frame slot, assigns it to the
// holder `out` (a1) unless that is the slot, then destroys the slot.
GT_FUNCTION(0x08A888F0u, increment_float_member_postfix, Word, (Game &game, Ptr<Object_08A888F0> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const float previous = self->f14;
    self->f14 = previous + 1.0f;
    adhoc_new_float_object(game, address_of(local_0), previous);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace gt::game
