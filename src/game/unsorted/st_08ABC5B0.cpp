// Structured rewrites of functions from 08ABC5B0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD6.hpp"
#include "gt/globals/08CDC.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Virtual call (slot +0x30) on the object that *holder points to, or -1 when holder or the object is null.
GT_FUNCTION(0x08ABC5B0u, query_held_object_with_value, Word, (Game &game, Ptr<Object_08ABC5B0> holder, u32 value)) {
    if (holder == 0u) {
        return 0xFFFFFFFFu;
    }
    const Ptr<Object_08ABC5B0_object> object = holder->held_object;
    if (object == 0u) {
        return 0xFFFFFFFFu;
    }
    const Ptr<Object_08ABC5B0_table> table = object->method_table;
    const u32 method = table->query_method;
    low_word_before(game, table);
    return call_address(game, method, {object, holder, value}).v0;
}

// Calls slot +0x28 on the first word of self; a null self returns untouched and a zero first word returns with v0 = 0.
GT_FUNCTION(0x08ABCC1Cu, stop_handle_immediately, Void, (Game &game, Ptr<Object_08ABCC1C> self)) {
    if (self == 0u) return;
    const Ptr<Object_08ABCC1C_child> child = self->child;
    if (child == 0u) return;
    const Ptr<Object_08ABCC1C_table> table = child->f0;
    call_address(game, table->method, {child, self});
}

// Tail-calls 0x08ABD144 with the pointer stored at 0x08CFFABC.
GT_FUNCTION(0x08ABD180u, func_08ABD180, Void, (Game &game)) {
    call_listed_functions(game, g_callback_list);
}

// Tail-calls 0x08ABD144 with the pointer stored at 0x08CFFAB8.
GT_FUNCTION(0x08ABD18Cu, func_08ABD18C, Void, (Game &game)) {
    call_listed_functions(game, g_second_callback_list);
}

// Tail-calls 0x08ABD6BC with (1, 0xFFFF).
GT_FUNCTION(0x08ABD70Cu, func_08ABD70C, Word, (Game &game)) {
    return init_or_destroy_cd1d88_static_object(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08ABD6BC with (0, 0xFFFF).
GT_FUNCTION(0x08ABD718u, func_08ABD718, Word, (Game &game)) {
    return init_or_destroy_cd1d88_static_object(game, 0u, 0xFFFFu);
}

// Returns the 64-bit value stored at 0x08CDC588.
GT_FUNCTION(0x08ABD78Cu, func_08ABD78C, DoubleWord, (Game &game)) {
    return pair(g_08CDC588, g_08CDC58C);
}

// Tail-calls 0x08ABDF94 with (1, 0xFFFF).
GT_FUNCTION(0x08ABDFF0u, func_08ABDFF0, Void, (Game &game)) {
    run_static_init_destroy_2(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08ABDF94 with (0, 0xFFFF).
GT_FUNCTION(0x08ABDFFCu, func_08ABDFFC, Void, (Game &game)) {
    run_static_init_destroy_2(game, 0u, 0xFFFFu);
}

// Initialises the structure at self with the value argument: sets its vtable and float field, clears the 16x4 word table at
// self+0x1C, calls 0x08B28DCC, 0x08ABF694 and the heap lock on self+0x11C, fills each row's first word with value, then unlocks.
GT_FUNCTION(0x08ABF30Cu, Class_08CD6390_construct_2, Void, (Game &game, Ptr<Object_08869CCC_1> self, u32 value)) {
    GT_FRAME(0x20u);
    self->method_table = pointer_cast<Object_08869254_table>(methods_08CD6390);
    self->f8 = 1.0f;
    self->f4 = 0u;
    const Ptr<Object_08ABEAEC_slot_base> table = address_of(self->pools);
    for (u32 row = 0u; row < 0x10u; ++row) {
        for (u32 column = 0u; column < 4u; ++column) put(game, table + 0x10u * row + 4u * column, 0u);
    }
    const Ptr<Object_08ACD7F4_1> tail = address_of(table->tail);
    LightMutex_create(game, tail);
    construct_empty(game, self + 0x144u);
    self->pools.tail.channel.first_node = 0u;
    gt_libc_page_heap_heap_lock(game, tail);
    for (u32 row = 0u; row < 0x10u; ++row) table->slots[row].capacity = value;
    frame.close();
    gt_libc_page_heap_heap_unlock(game, tail);
}

// Unlinks the node at the index in header+0xC from the 8-byte node array at nodes: a null previous link (+0x18) means the
// header's head (+4) takes the next link (+0x1C) and vice versa with the header's tail (+8); then clears the node's links.
GT_FUNCTION(0x08ABF7ECu, unlink_node_2, Void, (Game &game, Ptr<Object_08ABF6E0> header, Ptr<Object_08ABF7EC_1> nodes)) {
    u32 index = header->index;
    u32 node = nodes + index * 8u;
    const Ptr<Object_08ABF7EC_prev> prev = word(game, node + 0x18u);
    if (prev != 0u) {
        prev->prev_links[index].f0 = word(game, node + 0x1Cu);
        index = header->index;
    } else {
        header->f4 = word(game, node + 0x1Cu);
    }
    node = nodes + index * 8u;
    const Ptr<Object_08ABF7EC_next> next = word(game, node + 0x1Cu);
    if (next != 0u) {
        next->next_links[index].f0 = word(game, node + 0x18u);
        index = header->index;
    } else {
        header->f8 = word(game, node + 0x18u);
    }
    nodes->nodes[index].f0 = 0u;
    nodes->nodes[index].f4 = 0u;
}

// Tail-calls 0x08B221B4 with the pointer at self+0x58, or returns 0 when it is null.
GT_FUNCTION(0x08ABFBA0u, append_to_member_list, Word, (Game &game, Ptr<Object_08ABFBA0> self, u32 a1)) {
    const u32 object = self->f58;
    if (object == 0u) return object;
    return append_object_node_locked(game, object, a1);
}

} // namespace gt::game
