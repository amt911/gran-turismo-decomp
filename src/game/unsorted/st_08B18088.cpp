// Structured rewrites of functions from 08B18088 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D68.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Updates the counter block of this+0x182C: when query_exit_game_flag() is non-zero the counter this[0x1858] is cleared and
// move_pending_nodes_to_list runs; otherwise a non-zero counter is decremented and pulse_first_waiter runs. Then tail-calls RecursiveLock_release(block).
GT_FUNCTION(0x08B18088u, update_counter_and_wake_waiters, Word, (Game &game, Ptr<Object_08B18088> self)) {
    const Ptr<Object_08ACD404_1> block = address_of(self->f182C);
    GT_FRAME(0x10u);
    RecursiveLock_acquire(game, block);
    if (query_exit_game_flag(game) != 0u) {
        self->f182C.node.f0 = 0u;
        move_pending_nodes_to_list(game, block);
    } else {
        const u32 count = self->f182C.node.f0;
        if (count != 0u) {
            self->f182C.node.f0 = count - 1u;
            pulse_first_waiter(game, block);
        }
    }
    frame.close();
    return static_cast<u32>(RecursiveLock_release(game, block));
}

// Maps a status code (signed) to a class: 4 for 0x80020321; 0xA for 0x80020193, 0x80020320, 0x80020323 or 0x80020324;
// 2 for 0x80020325; 0x15 otherwise. a1 is left as 0x80020000, and v0 and v1 both hold the class.
GT_FUNCTION(0x08B1830Cu, classify_status_code, Word, (Game &, u32 code)) {
    u32 result = 0x15u;
    if (code == 0x80020321u) {
        result = 4u;
    } else if (static_cast<s32>(code) > static_cast<s32>(0x80020321u)) {
        if (static_cast<s32>(code) >= static_cast<s32>(0x80020323u) && static_cast<s32>(code) <= static_cast<s32>(0x80020324u)) {
            result = 0xAu;
        } else if (code == 0x80020325u) {
            result = 2u;
        }
    } else if (code == 0x80020193u || code == 0x80020320u) {
        result = 0xAu;
    }
    return result;
}

// Tail-calls init_or_destroy_static_array with (1, 0xFFFF).
GT_FUNCTION(0x08B18898u, func_08B18898, Word, (Game &game)) {
    return init_or_destroy_static_array(game, 1u, 0xFFFFu);
}

// Tail-calls init_or_destroy_static_array with (0, 0xFFFF).
GT_FUNCTION(0x08B188A4u, func_08B188A4, Word, (Game &game)) {
    return init_or_destroy_static_array(game, 0u, 0xFFFFu);
}

// Tail-calls register_name_tables with (1, 0xFFFF).
GT_FUNCTION(0x08B18998u, func_08B18998, Void, (Game &game)) {
    register_name_tables(game, 1u, 0xFFFFu);
}

// Parses the signed decimal digits in [start, end) into a number: value = value * 10 + (digit - '0') for each byte.
GT_FUNCTION(0x08B18B98u, parse_decimal_digits, Word, (Game &game, Ptr<s8> start, Ptr<Object_08B18B98_1> end)) {
    u32 value = 0u;
    for (u32 cursor = start; cursor != end; ++cursor) {
        value = value * 10u + static_cast<u32>(*Ptr<s8>{cursor}) - 0x30u;
    }
    return value;
}

// Appends node to the list at list+0xC (head +0, tail +4, count +8, node next at +4), clearing node's next.
// v0 is node+4 (0 when node is null) and v1 the new count.
GT_FUNCTION(0x08B18DC4u, append_node_to_external_list, Void, (Game &game, Ptr<Object_08B18DC4> list, Ptr<Object_08B18DC4_1> node)) {
    const Ptr<Object_08B18DC4_1> tail = list->tail;
    list->tail = node;
    if (tail != 0u) tail->next = node;
    else list->head = node;
    const Ptr<u32> next_field = node != 0u ? node + 0x4u : 0u;
    *next_field = 0u;
    const u32 count = list->f14 + 1u;
    list->f14 = count;
}

// Appends node (next at +0) to the global list at 0x08D688EC and returns the new count in v0.
GT_FUNCTION(0x08B18E40u, append_to_global_list_2, Void, (Game &game, Ptr<Object_08B18E40> node)) {
    const Ptr<Object_08B18E40_list> list = &g_table_a_list;
    const Ptr<Object_08B18E40> tail = list->tail;
    list->tail = node;
    if (tail != 0u) tail->next = node;
    else list->head = node;
    node->next = 0u;
    const u32 count = list->f8 + 1u;
    list->f8 = count;
}

// Walks the list at 0x08D688FC (next at +4) and returns the first node whose virtual +0x14 returns key, or 0.
GT_FUNCTION(0x08B18F18u, find_node_by_id, Word, (Game &game, u32 key)) {
    GT_FRAME(0x10u);
    for (Ptr<Object_08B19244_1> node = g_table_b_list->f0; node != 0u; node = node->next) {
        const u32 id = call_virtual(game, node, 0x14u, {node}).v0;
        if (id == key) {
            return node;
        }
    }
    return 0u;
}

// Walks the list at 0x08D688FC (next at +4, payload at +8) and returns the first node whose payload compares equal to key
// (guest::strcmp returns 0), or 0 when the list ends.
GT_FUNCTION(0x08B18FA8u, find_node_by_name, Word, (Game &game, Ptr<u8> key)) {
    GT_FRAME(0x10u);
    for (Ptr<Object_08B18FA8_result> node = g_table_b_list->f0; node != 0u; node = node->next) {
        if (gt_libc_strcmp(game, node->name, key) == 0u) {
            return node;
        }
    }
    return 0u;
}

// Calls func_08B19354 on the pointer stored at *slot and returns its result when non-zero, otherwise 0.
GT_FUNCTION(0x08B1935Cu, find_in_held_scope, Word, (Game &game, Ptr<Object_08B1935C> slot, Ptr<u8> name)) {
    Ptr<Object_08B1928C_result> result = 0u;
    GT_FRAME(0x10u);
    const Ptr<Object_08B1928C> object = slot->f0;
    if (object != 0u) {
        if ((result = func_08B19354(game, object, name)) != 0u) return result;
    }
    return 0u;
}

// Tail-calls register_static_objects with (1, 0xFFFF).
GT_FUNCTION(0x08B19DBCu, func_08B19DBC, Word, (Game &game)) {
    return register_static_objects(game, 1u, 0xFFFFu);
}

} // namespace gt::game
