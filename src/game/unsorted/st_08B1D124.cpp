// Structured rewrites of functions from 08B1D124 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C93.hpp"
#include "gt/globals/08CD9.hpp"
#include "gt/globals/08D68.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B1D124 {

using namespace gt::game::structured;

} // namespace st_08B1D124
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B1D124;

// Calls the 8-byte callback stored in the table's entry for (a1, a2, a3) under the lock at +4, then returns whether one was found.
GT_FUNCTION(0x08B1D124u, invoke_callback_for_entry, Word, (Game &game, Ptr<Object_08B1CEF0> table, u32 key_a, u32 key_b, u32 key_c, u32 callback)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08ACD7F4_1> lock = address_of(table->mutex);
    gt_libc_page_heap_heap_lock(game, lock);
    const s32 index = static_cast<s32>(find_entry_index_by_64bit_key(game, table, key_a, key_b, key_c));
    u32 found = 0u;
    if (index >= 0) {
        const Ptr<Object_08B1D080_entry> entry = table->mutex.channel.waiters + static_cast<u32>(index) * 16u;
        found = 1u;
        const u32 arg0 = entry->f8;
        const u32 arg1 = entry->arg1;
        call_address(game, callback, {arg0, arg1});
    }
    gt_libc_page_heap_heap_unlock(game, lock);
    return found;
}

// Inserts the 64-bit key (a2, a3) with value (t0, t1) into the sorted table under the lock at +4,
// shifting the 16-byte entries up; returns whether it was added.
GT_FUNCTION(0x08B1D348u, insert_entry_sorted, Void, (Game &game, Ptr<Object_08B1CEF0> table, Ptr<u8>, u32 key_low, u32 key_high, u32 value_low, u32 value_high)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08ACD7F4_1> lock = address_of(table->mutex);
    gt_libc_page_heap_heap_lock(game, lock);
    const s32 found = static_cast<s32>(find_entry_index_by_64bit_key(game, table, 0u, key_low, key_high));
    if (found < 0) {
        const u32 position = ~static_cast<u32>(found);
        const u32 count = table->mutex.channel.head;
        const u32 entry = table->mutex.channel.waiters + position * 16u;
        if (position != count) gt_libc_memmove(game, entry + 0x10u, entry, (count - position) * 16u);
        put(game, entry + 8u, value_low);
        put(game, entry + 0xCu, value_high);
        put(game, entry, key_low);
        put(game, entry + 4u, key_high);
        table->mutex.channel.head = table->mutex.channel.head + 1u;
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// Looks up the value entry for key a0 and converts it to a word: float (kind 4), two-word integer
// (kind 5), or the word at +8; a missing entry returns a1.
GT_FUNCTION(0x08B1D900u, get_uint_by_path, Word, (Game &game, u32 key, u32 fallback)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B1D900_holder> holder = find_node_by_path(game, &g_global_tree, key);
    u32 result = fallback;
    if (holder != 0u) {
        const Ptr<Object_08B1D900_entry> entry = holder->entry;
        if (entry != 0u) {
            const u32 kind = entry->kind;
            if (kind < 6u) {
                if (kind == 4u) {
                    const float value = entry->value_low;
                    constexpr float kTwoTo31 = 2147483648.0f;  // 0x4F000000
                    result = static_cast<u32>(gt::trunc_word(value));
                    if (kTwoTo31 <= value) result = static_cast<u32>(gt::trunc_word(value - kTwoTo31)) | 0x80000000u;
                } else if (kind == 5u) {
                    result = convert_double_to_uint32(game, bits(entry->value_low), entry->value_high);
                } else {
                    result = bits(entry->value_low);
                }
            }
        }
    }
    return result;
}

// Constructor: sets the vtable, links the object into the list at 0x08D773E8, stores key a1 and
// flag a2, and tail-calls 0x08B1E1C0.
GT_FUNCTION(0x08B1E1E0u, Class_08CD9370_construct, Word, (Game &game, Ptr<Object_08B1E11C> object, u32 key, u32 flag)) {
    object->method_table = methods_08CD9370;
    const Ptr<Object_08B1E1E0_node> node = address_of(object->node);
    node->f4 = object;
    object->node.next = g_kind_items_list;
    g_kind_items_list = node;
    object->f10 = flag;
    object->fC = key;
    return apply_item_if_enabled(game, object);
}

// Constructor (same as 08B1E1E0): sets the vtable, links the object into the list at 0x08D773E8,
// stores key a1 and flag a2, and tail-calls 0x08B1E1C0.
GT_FUNCTION(0x08B1E334u, Class_08CD9370_construct_4, Void, (Game &game, Ptr<Object_08B1E11C> object, u32 key, u32 flag)) {
    object->method_table = methods_08CD9370;
    const Ptr<Object_08B1E1E0_node> node = address_of(object->node);
    node->f4 = object;
    object->node.next = g_kind_items_list;
    g_kind_items_list = node;
    object->f10 = flag;
    object->fC = key;
    apply_item_if_enabled(game, object);
}

// Releases the inner object at +8 if nonzero, then tail-calls the vtable slot 4 of the object at +0 (v0 = its vtable); a null object gives v0 = 0.
GT_FUNCTION(0x08B1E998u, func_08B1E998, Word, (Game &game, Ptr<Object_08B1E998> self)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        const u32 inner = self->f8;
        if (inner != 0u) operator_delete_array(game, inner);
        object = self->f0;
    }
    if (object == 0u) {
        return 0u;
    }
    const Ptr<Object_08B1E998_vtable> vtable = Ptr<Object_08B1E998_object>(object)->f0;
    const u32 target = vtable->f4;
    low_word_before(game, vtable);
    return call_address(game, target, {object}).v0;
}

// Under the lock at +8, swaps the pair (a1, a3) at +0/+4 to (a2, t0) if it matches; returns whether it swapped.
GT_FUNCTION(0x08B1F5DCu, compare_and_swap_pair, Word,
            (Game &game, Ptr<Object_08B1F1C4> self, u32 expected_first, u32 desired_first, u32 expected_second, u32 desired_second)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08B2C2C8> lock = address_of(self->f8);
    enter_critical_section(game, lock);
    u32 swapped = 0u;
    if (self->f0 == expected_first && self->f4 == expected_second) {
        self->f0 = desired_first;
        swapped = 1u;
        self->f4 = desired_second;
    }
    leave_critical_section(game, lock);
    return swapped;
}

// Initializes the object at a0: copies two 0x100-byte tables and a 0x20-byte table, zeroes the last, sets fields; returns 5.
GT_FUNCTION(0x08B201E0u, initialize_key_state, Word, (Game &game, Ptr<Object_08B201E0> self)) {
    GT_FRAME(0x10u);
    self->f0 = 0xFFFFFFFFu;
    self->f4 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    for (u32 i = 0u; i < 0x100u; i += 4u) put(game, self + 0x10u + i, word(game, data_key_state_initial_b + i));
    self->f110 = 0u;
    for (u32 i = 0u; i < 0x100u; i += 4u) put(game, self + 0x114u + i, word(game, data_key_state_initial_a + i));
    for (u32 i = 0u; i < 0x20u; i += 4u) put(game, self + 0x214u + i, word(game, data_initial_key_state + i));
    gt_libc_memset(game, address_of(self->f214), 0u, 0x20u);
    self->f234 = 0x14u;
    self->f238 = 5u;
    self->f24C = 0u;
    self->f23C = 0u;
    self->f240 = 0u;
    self->f244 = 0u;
    self->f248 = 0u;
    return 5u;
}

// Initializes the object at a0: copies two 0x100-byte tables and a 0x20-byte table, zeroes the last, sets fields; returns 5.
GT_FUNCTION(0x08B20330u, initialize_key_state_2, Word, (Game &game, Ptr<Object_08B20330> self)) {
    GT_FRAME(0x10u);
    self->f0 = 0xFFFFFFFFu;
    self->f4 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    for (u32 i = 0u; i < 0x100u; i += 4u) put(game, self + 0x10u + i, word(game, data_key_state_initial_b + i));
    self->f110 = 0u;
    for (u32 i = 0u; i < 0x100u; i += 4u) put(game, self + 0x114u + i, word(game, data_key_state_initial_a + i));
    for (u32 i = 0u; i < 0x20u; i += 4u) put(game, self + 0x214u + i, word(game, data_initial_key_state + i));
    gt_libc_memset(game, address_of(self->f214), 0u, 0x20u);
    self->f234 = 0x14u;
    self->f238 = 5u;
    self->f24C = 0u;
    self->f23C = 0u;
    self->f240 = 0u;
    self->f244 = 0u;
    self->f248 = 0u;
    return 5u;
}

} // namespace gt::game

