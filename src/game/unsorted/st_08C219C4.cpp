// Structured rewrites of functions from 08C219C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B5.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls two members of the class of `self` through computed-offset descriptors: the offset at self+0x18 (low bit = virtual
// slot at self+0x14) selects the first member on *holder, the offset at self+0x20 (slot at self+0x1C) selects the second on the
// first result, into frame temporaries; copies the temporary at frame+4 into `destination` when different, then destroys both.
GT_FUNCTION(0x08C29CA4u, Class_08CD4228_get_value_via_member_chain, Word, (Game &game, Ptr<Object_08C29CA4> self, u32 destination, Ptr<Object_08C29CA4_2> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 first_adjust = self->first_adjust;
    const u32 base = holder->f0;
    const u32 first_member = self->first_member;
    const Ptr<Object_08C29CA4_target> first_target = base + static_cast<u32>(signed_of(first_adjust) >> 1);
    const u32 first_function = (first_adjust & 1u) != 0u ? word(game, first_target->base + first_member) : first_member;
    const u32 first_result = call_pointer(game, first_function, {first_target, first_member, base, first_adjust}).v0;
    const u32 second_adjust = self->second_adjust;
    const Ptr<Object_08C29CA4_target2> second_target = first_result + static_cast<u32>(signed_of(second_adjust) >> 1);
    const u32 second_member = self->second_member;
    const u32 second_function = (second_adjust & 1u) != 0u ? word(game, second_target->base + second_member) : second_member;
    call_pointer(game, second_function, {address_of(local_0), second_target});
    copy_holder_via_temporary(game, address_of(local_4), &local_0);
    if (destination != address_of(local_4)) gt_core_holder_reset(game, destination, local_4);
    gt_core_holder_destroy(game, &local_4);
    return gt_core_holder_destroy(game, &local_0);
}

// Vector append of *value: if `position` is the end and there is room, 0x08A76ABC copies the element in place;
// otherwise 0x08B8A03C grows. Returns the address of the element at index (position - begin) / 4.
GT_FUNCTION(0x08C2F2E4u, insert_holder, Void, (Game &game, Ptr<Object_08B8A03C> self, Ptr<Object_08B859C4_1> position, Ptr<u32> value)) {
    GT_FRAME(0x10u);
    Ptr<Object_08B859C4_1> end = self->end;
    const u32 capacity_end = self->capacity;
    if (end != capacity_end && end == position) {
        if (end != 0u) {
            Holder_copy_3(game, end, value);
            end = self->end;
        }
        self->end = end + 4u;
    } else {
        insert_into_holder_vector(game, self, position, value);
    }
}

// Finds the node for the key held by holder (a1) in the tree (a0), inserting one with 0x08C339E8 when the key is new;
// returns the node in v0 and in v1 the frame word whose low byte says whether it was inserted.
GT_FUNCTION(0x08C33AE8u, find_or_insert_unique_string_key, DoubleWord, (Game &game, Ptr<Object_08C339E8> tree, Ptr<Object_08C339E8_3> holder)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    Ptr<Object_08B5F174> node = pointer_cast<Object_08B5F174>(tree->header.parent.root);
    Ptr<Object_08B5F174> parent = address_of(tree->header);
    bool below = true;
    if (node != 0u) {
        const Ptr<Object_08838DA8_1> key = holder->text;
        while (true) {
            const u32 key_size = word(game, key - 0xCu);
            local_4 = key_size;
            const Ptr<Object_08838DA8_1> node_key = node->entry.f0;
            const u32 node_size = word(game, node_key - 0xCu);
            local_0 = node_size;
            const u32 shorter = node_size < key_size ? node_size : key_size;
            const u32 answer = gt_libc_memcmp(game, key, node_key, shorter);
            const s32 order = signed_of(answer != 0u ? answer : key_size - node_size);
            below = order < 0;
            const Ptr<Object_08B5F174> next = below ? Ptr<Object_08B5F174>(node->leftmost.leftmost) : Ptr<Object_08B5F174>(node->rightmost.f0);
            if (next == 0u) break;
            node = next;
        }
        parent = node;
    }
    Ptr<Object_08B5F174> result = node;
    u32 inserted = 0u;
    if (below && parent == tree->header.leftmost.leftmost) {
        result = insert_text_node_3(game, tree, 0u, parent, holder);
        inserted = 1u;
    } else {
        if (below) result = get_previous_tree_node(game, parent);
        const Ptr<Object_08838DA8_1> key = holder->text;
        const Ptr<Object_08838DA8_1> node_key = result->entry.f0;
        const u32 node_size = word(game, node_key - 0xCu);
        local_0 = node_size;
        const u32 key_size = word(game, key - 0xCu);
        local_4 = key_size;
        const u32 shorter = key_size < node_size ? key_size : node_size;
        const u32 answer = gt_libc_memcmp(game, node_key, key, shorter);
        const s32 order = signed_of(answer != 0u ? answer : node_size - key_size);
        if (order < 0) {
            result = insert_text_node_3(game, tree, 0u, parent, holder);
            inserted = 1u;
        }
    }
    put8(game, frame.at(0xCu), inserted);
    return pair(result, word(game, frame.at(0xCu)));
}

} // namespace gt::game
