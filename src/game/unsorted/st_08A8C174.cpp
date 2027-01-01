// Structured rewrites of functions from 08A8C174 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// self = a0, a1, a2 forwarded. Takes the object at self+0x30 (reports 0x08CB1CC0 through 0x08A5BB7C when null) and
// tail-calls 0x08A90644(object, a1, a2).
GT_FUNCTION(0x08A8C5D0u, replace_table_entry_2, Void, (Game &game, Ptr<Object_08A8C5D0> self, u32 first, Ptr<Object_08A6167C> second)) {
    const Ptr<Object_08A90644> object = self->f30;
    {
        GT_FRAME(0x10u);
        if (object == 0u) gt_core_null_object_check(game);
    }
    replace_table_entry(game, object, first, second);
}

// self = a0. Builds a temporary holder at frame+0 with 0x08A76AB4(temp, 0x08CF6ED8); when self is not that holder,
// 0x08A5BAD8(self, word(temp)) resets it; then destroys the temporary (0x08A5B9EC).
GT_FUNCTION(0x08A8C6E4u, reset_to_global_holder, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, holder, 0u);
    Holder_copy(game, &holder, &g_empty_holder);
    if (self != address_of(holder)) {
        gt_core_holder_reset(game, self, holder);
    }
    return gt_core_holder_destroy(game, &holder);
}

// result = a0, self = a1, container_ref = a2, key = a3, tag = t0. Looks up key in container_ref's map at +0x24; when an
// entry is present and (tag == 8 or the node at entry+0x14 is of tag 8) it calls 0x08AAE5F0(container, key), else
// 0x08AAE214(result, &node) for a non-8 node. Otherwise copies a holder to frame+0x10 (0x08A5BAB8), makes a node of
// tag 5/1 (0x48 bytes, 0x08AAEBF0) or another tag (0x24 bytes, 0x08AAEB30), inserts it and stores the new holder
// with 0x08AAE678(container, key, &slot); then copies the slot into result (0x08AAE214) and releases it.
GT_FUNCTION(0x08A8D308u, find_or_create_child_entry, Void, (Game &game, Ptr<u32> result, Ptr<Object_08A192D4_1> self, Ptr<Object_08A8D308_2> container_ref, Ptr<u32> key, u32 tag)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08A5BAB8_1, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_08A5BAB8, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    const Ptr<Object_08AAE5F0> object = container_ref->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A8D308_found> found = func_08C2B010(game, address_of(object->child_map), pointer_cast<Object_08C2B010_1>(key));
    const Ptr<Object_08AAE5F0> container = container_ref->f0;
    if (container == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08B5F174> header = container + 0x28u;
    if (found != header) {
        if (tag == 8u) {
            const Ptr<Object_08AAE5F0> target = container_ref->f0;
            if (target == 0u) gt_core_null_object_check(game);
            remove_child_entry_from_map(game, target, key);
        } else {
            const Ptr<u32> node_ref = address_of(found->node);
            const Ptr<Object_08A8D308_node> node = found->node;
            if (node == 0u) gt_core_null_object_check(game);
            if (node->f14 != 8u) {
                func_08AAE214(game, result, node_ref);
                return;
            }
            const Ptr<Object_08AAE5F0> target = container_ref->f0;
            if (target == 0u) gt_core_null_object_check(game);
            remove_child_entry_from_map(game, target, key);
        }
    }
    GT_LOCAL(Object_08A5BAD8, slot, 0x10u);
    gt_core_holder_copy_2(game, pointer_cast<Object_08A5BAB8>(&slot), &g_empty_holder);
    if (tag == 5u || tag == 1u) {
        const u32 first = self->label;
        const Ptr<Object_08AAE288> node = allocate_memory(game, 0x48u, 4u);
        construct_derived_handle_object(game, node, container_ref, key, tag, address_of(self->f74), first);
        node->method_table = methods_08CD5618;
        node->tree.f10 = node + 0x28u;
        node->tree.f14 = 0u;
        node->tree.f4 = 0u;
        node->tree.subtree = 0u;
        node->tree.fC = node + 0x28u;
        node->f44 = 0u;
        node->elements.f0 = 0u;
        node->elements.count = 0u;
        local_4 = node;
        func_08AAE204(game, &local_C, address_of(local_4));
        if (address_of(slot) != address_of(local_C)) {
            gt_core_holder_reset(game, &slot, local_C);
        }
        gt_core_holder_destroy(game, &local_C);
    } else {
        const u32 second = self->label;
        const Ptr<Object_08AAE250> node = allocate_memory(game, 0x24u, 4u);
        construct_base_handle_object(game, node, container_ref, key, tag, address_of(self->f74), second);
        local_0.f0 = node;
        gt_core_holder_copy_2(game, &local_8, &local_0);
        gt_core_holder_reset(game, &slot, local_8.core_holder);
        gt_core_holder_destroy(game, &local_8.core_holder);
    }
    const Ptr<Object_08AAE5F0> target = container_ref->f0;
    if (target == 0u) gt_core_null_object_check(game);
    insert_key_value(game, target, key, &slot.core);
    func_08AAE214(game, result, &slot.core);
    gt_core_holder_destroy(game, &slot.core);
}

// self = a0. When the object at self+0x30 (reporting 0x08CB1E08 when null) has a non-empty range at +0x1C/+0x20, makes
// a 0x3C-byte block (0x08A5BC20 with 4), initialises it (0x08AB50FC), copies its holder into self+0x30 via a stack
// slot, and releases the slot. Then weak-releases the owner at self+0x14 (0x08A5B930) and clears it.
GT_FUNCTION(0x08A90888u, reset_code_and_release_owner, Void, (Game &game, Ptr<hCode> self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A5BAB8, slot, 4u);
    GT_LOCAL(Object_08A5BAB8_1, block_slot, 0u);
    const Ptr<u32> field = address_of(self->holder);
    const Ptr<Object_0897783C_object> object = *field;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 begin = object->begin;
    const u32 end = object->end;
    if (static_cast<s32>(end - begin) >> 2 != 0) {
        const Ptr<Object_08AB500C> block = allocate_memory(game, 0x3Cu, 4u);
        Class_08CD5798_construct_2(game, block);
        block_slot.f0 = block;
        gt_core_holder_copy_2(game, &slot, &block_slot);
        if (field != address_of(slot)) {
            gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(field), slot.core_holder);
        }
        gt_core_holder_destroy(game, &slot.core_holder);
    }
    const u32 owner = self->weak_reference;
    if (owner != 0u) gt_core_object_release_weak(game, owner);
    self->weak_reference = 0u;
}

} // namespace gt::game
