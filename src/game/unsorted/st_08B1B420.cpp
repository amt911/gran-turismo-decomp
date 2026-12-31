// Structured rewrites of functions from 08B1B420 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD9.hpp"
#include "gt/globals/08D68.hpp"
#include "gt/types/0892.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Advances a ring index of three slots (argument 0: index, +4 the slot to skip, +8 the previous index).
GT_FUNCTION(0x08B1BC20u, advance_three_slot_index, Void, (Game &game, Ptr<Object_08B1BC20> ring)) {
    const u32 current = ring->current_index;
    const u32 busy = ring->f4;
    ring->f8 = current;
    const s32 next = signed_of(current + 1u) % 3;
    ring->current_index = static_cast<u32>(next);
    if (static_cast<u32>(next) == busy) {
        const s32 after = (next + 1) % 3;
        ring->current_index = static_cast<u32>(after);
    }
}

// Looks up argument 1 with 0x08B1BE40 and tries 0x08B1C140 on the owner (argument 0) with what it found.
// When that fails, goes on to 0x08B1C158(owner, argument 1); otherwise returns what was found.
GT_FUNCTION(0x08B1C1A4u, find_key_value_with_fallback, Word, (Game &game, Ptr<u32> owner, Ptr<Object_08B1BE38> key)) {
    {
        GT_FRAME(0x10u);
        const u32 found = func_08B1BE40(game, key);
        if (func_08B1C140(game, owner, found) != 0u) {
            return found;
        }
    }
    return get_value_if_accepted_2(game, owner, key);
}

// Inserts the node (argument 0) into the ordered list of its owner (+8, head at +0xC), ordered by 0x08B7B8C4 of the keys at +4.
// Links: +0x10 previous, +0x14 next.
GT_FUNCTION(0x08B1DE24u, insert_node_sorted_by_name, Void, (Game &game, Ptr<Object_08B1DE24> node)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B1DE24_list> list = node->list;
    Ptr<Object_08B1DE24> next = list->fC;
    Ptr<Object_08B1DE24> previous = 0u;
    if (next == 0u) {
        list->fC = node;
    } else {
        for (;;) {
            if (signed_of(libc_strcasecmp(game, node->name, next->name)) <= 0) {
                if (previous == 0u) {
                    const Ptr<Object_08B1DE24_list> owner = node->list;
                    owner->fC = node;
                } else {
                    previous->next = node;
                }
                break;
            }
            const Ptr<Object_08B1DE24> following = next->next;
            previous = next;
            if (following == 0u) {
                next = 0u;
                previous->next = node;
                break;
            }
            next = following;
        }
    }
    node->next = next;
    node->prev = previous;
}

// Takes an item from the object's source (+0xC) or, unless the byte at 0x08D68AE0 is set, from its virtual +0xC,
// and hands it to its virtual +8.
GT_FUNCTION(0x08B1E14Cu, fetch_item_and_apply, Word, (Game &game, Ptr<Object_08B1E14C> object)) {
    u32 result = 0u;
    u32 item;
    {
        GT_FRAME(0x10u);
        item = find_object_by_name(game, object->item_name);
        if (item == 0u) {
            if (g_items_enabled != 0u) {
                return 0x08D70000u;
            }
            item = (result = call_virtual(game, object, 0xCu, {object, 0u}).v0);
            if (item == 0u) return result;
        }
    }
    const Ptr<Object_08B1E14C_table> table = object->table;
    low_word_before(game, table);
    return call_address(game, table->callback, {object, item}).v0;
}

// Static constructor / destructor of the object at 0x08D68AE8: argument 0 is 1 to build and 0 to tear down,
// argument 1 is the priority, which must be 0xFFFF.
GT_FUNCTION(0x08B1E484u, construct_or_destroy_static_list, Word, (Game &game, u32 construct, u32 priority)) {
    const Ptr<Object_08C4E874> object = pointer_cast<Object_08C4E874>(&g_string_tree);
    {
        GT_FRAME(0x10u);
        if (construct == 1u) {
            if (priority != 0xFFFFu) {
                return 0xFFFFu;
            }
            LightMutex_create(game, &g_string_tree_mutex);
            const u32 table = pointer_cast<Object_08B1E14C_table>(&g_string_tree_end);
            object->f10 = table;
            object->f14 = 0u;
            object->f4 = 0u;
            object->subtree = 0u;
            object->fC = table;
            return object;
        }
        if (construct != 0u) {
            return 1u;
        }
        if (priority != 0xFFFFu) {
            return 0xFFFFu;
        }
        destroy_string_tree_subtree(game, object, object->subtree);
    }
    return LightMutex_delete_mutex(game, &g_string_tree_mutex);
}

// Restarts the object (argument 0): notifies the old target, rebuilds it with 0x08B38568 (argument 1 passed on) under a
// guard, and gives it a table of 8-byte entries of -1, one per count at +4. Returns whether a target was built.
GT_FUNCTION(0x08B1EB50u, rebuild_target_and_entry_table, Word, (Game &game, Ptr<Object_08B1EB50> object, Ptr<u8> setting)) {
    GT_FRAME(0x40u);
    const Ptr<Object_08B376F4> old_target = object->target;
    if (old_target != 0u) call_virtual(game, old_target, 4u, {old_target, setting});
    const Ptr<Object_08B1EB50_old_table> old_table = object->table;
    if (old_table != 0u) operator_delete_array(game, old_table);
    object->f4 = 1u;
    object->table = 0u;
    put(game, frame.at(4u), object);
    for (u32 offset = 8u; offset <= 0x20u; offset += 4u) put(game, frame.at(offset), 0u);
    reserve_16_byte_element_capacity(game, frame.at(0x18u), 100u);
    const Ptr<Object_08B376F4> target = build_tables_from_source(game, frame.at(4u), setting);
    object->target = target;
    if (target != 0u) {
        const u32 count = object->f4;
        const Ptr<Object_08B1EB50_old_table> table = static_cast<u32>(operator_new_array(game, count * 8u));
        for (u32 i = 0u; i != count; ++i) {
            table[i].f0 = 0xFFFFFFFFu;
            table[i].f4 = 0xFFFFFFFFu;
        }
        object->table = table;
    }
    const Ptr<Object_08B376F4> current = object->target;
    const u32 built = current != 0u ? 1u : 0u;
    delete_arrays_in_range(game, word(game, frame.at(0x18u)), word(game, frame.at(0x1Cu)));
    const u32 guard_block = word(game, frame.at(0x18u));
    if (guard_block != 0u) {
        gt_libc_free(game, guard_block);
        return built;
    }
    return built;
}

// Calls 0x08B1FCD4(object, argument 1) with the object's mutex (+0xC) held and returns its result.
GT_FUNCTION(0x08B1F7B4u, remove_node_if_present_locked, Word, (Game &game, u32 object, u32 value)) {
    GT_FRAME(0x10u);
    const u32 lock = object + 0xCu;
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 result = remove_node_if_present(game, object, value);
    gt_libc_page_heap_heap_unlock(game, lock);
    return result;
}

// Builds the object (argument 0) from a record (argument 1) whose kind is the halfword at +2: kinds 1..7 and the 8 groups
// of 7 from 0x10 pick a slot; a scratch entry is filled and passed to 0x08B215B8. Returns the object.
GT_FUNCTION(0x08B20A78u, build_packet_from_record, Void, (Game &game, u32 object, Ptr<Object_0892A7F0_2> record)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08B215B8_3, local_0, 0u);
    const u32 kind = record->key;
    const u32 index = kind - 1u;
    const u32 grouped = kind - 0x10u;
    u32 slot = 0u;
    if (index < 7u) {
        slot = index;
    } else if (grouped < 0x38u) {
        slot = grouped % 7u;
    }
    const u32 source = func_08B21894(game, pointer_cast<Object_08B21894>(record));
    func_08B217A0(game, &local_0.f0);
    const u32 flags = grouped < 0x38u ? 0x4Bu : 0u;
    local_0.bit_count = 0x4Bu;
    if (slot != 0u) {
        copy_bit_range(game, pointer_cast<Object_08B217AC>(&local_0), source, 0x4Bu, flags, 0u);
    } else if (kind == 0x48u) {
        copy_bit_range(game, pointer_cast<Object_08B217AC>(&local_0), source, 0x4Bu, 0u, 0u);
    }
    build_packet(game, object, slot, address_of(record->f4), &local_0, 0u);
}

// Static constructor / destructor of the two objects at 0x08D68B50 and 0x08D68B60: argument 0 is 1 to build and 0 to
// destroy (in reverse order), argument 1 is the priority, which must be 0xFFFF.
GT_FUNCTION(0x08B212D8u, construct_or_destroy_static_objects, Word, (Game &game, u32 construct, u32 priority)) {
    const Ptr<Object_08B20D10> first = &g_two_entry_table;
    {
        GT_FRAME(0x10u);
        if (construct != 1u) {
            u32 result = 0xFFFFu;
            if (construct == 0u && priority == 0xFFFFu) {
                for (u32 object = first + 0x10u;; object -= 0x10u) {
                    result = call_virtual(game, object, 0u, {object}).v0;
                    if (object == first) break;
                }
            }
            return result;
        }
        if (priority != 0xFFFFu) {
            return 0xFFFFu;
        }
        Class_08CD94F8_construct(game, first, 0u);
    }
    return Class_08CD94F8_construct(game, first + 0x10u, 1u);
}

// Constructor of the object in argument 0: its vtable, the members at +4, +0x34 and +0x40, and an empty holder at +0x5C.
GT_FUNCTION(0x08B21B8Cu, Class_08CD9538_construct, Void, (Game &game, Ptr<Object_0892B9DC> object)) {
    GT_FRAME(0x10u);
    object->method_table = methods_08CD9538;
    LightMutex_create(game, address_of(object->mutex));
    object->mutex.channel.waiters = 0u;
    object->mutex.channel.f4 = 0u;
    func_08C4FB18(game, object + 0x34u, object);
    Class_08CD95B0_construct(game, object + 0x40u);
    const u32 table = pointer_cast<Object_08B1EB50_old_table>(&g_default_packet);
    object->mutex.channel.node.f8.count = table;
    put(game, object + 0x6Cu, 0u);
    object->mutex.channel.node.f4 = table;
    object->mutex.channel.node.f8.interrupt_state = 0u;
    put(game, object + 0x68u, 0u);
}

// Under the container's mutex (+4): when the stamp (argument 3 signed high part, argument 2 unsigned low part) is past the
// one kept at +0x44 / +0x40 and there is an entry at +0x38, asks 0x08B23FA0(argument 1, entry). Returns 1 if it agreed.
GT_FUNCTION(0x08B23DA8u, is_newer_path_match, Word, (Game &game, Ptr<Object_08B23DA8> container, u32 handler, u32 low, s32 high)) {
    GT_FRAME(0x20u);
    const u32 lock = container + 4u;
    gt_libc_page_heap_heap_lock(game, lock);
    u32 accepted = 0u;
    const u32 entry = container->entry;
    if (entry != 0u) {
        const s32 limit = container->limit;
        if (limit < high || (limit == high && container->low < low)) {
            accepted = is_path_prefix(game, handler, entry) != 0u ? 1u : 0u;
        }
    }
    gt_libc_page_heap_heap_unlock(game, lock);
    return accepted;
}

} // namespace gt::game
