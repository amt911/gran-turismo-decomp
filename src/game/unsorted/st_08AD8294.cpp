// Structured rewrites of functions from 08AD8294 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C90.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/08AD.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AD8294 {

using namespace gt::game::structured;

namespace {

// Unlinks `node` from whatever circular list it is in (+0 next, +4 previous) and puts it at the front of the list at `anchor`.
static void move_to_front_109(Game &game, u32 node, u32 anchor) {
    const u32 next = word(game, node);
    put(game, node + 0xCu, 0u);
    if (next != node) {
        put(game, next + 4u, word(game, node + 4u));
        const u32 previous = word(game, node + 4u);
        put(game, node + 4u, node);
        put(game, previous, next);
        put(game, node, node);
    }
    const u32 front = word(game, anchor);
    put(game, node + 4u, anchor);
    put(game, front + 4u, node);
    const u32 link = word(game, node + 4u);
    put(game, node, front);
    put(game, link, node);
}

} // namespace

} // namespace st_08AD8294
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AD8294;

// (list, wanted, out): steps through `list` with 0x08AD8754, decoding each name with 0x08AD85F0 until one equals `wanted`;
// that decoded value goes to 0x08B7BB6C(out, value) and the result is 1. Returns 0 when there is no match.
GT_FUNCTION(0x08AD8800u, find_name_in_list, Word, (Game &game, Ptr<s8> cursor, Ptr<u8> wanted, u32 out)) {
    GT_FRAME(0x820u);
    if (cursor == 0u) {
        return 0u;
    }
    GT_LOCAL(s8, token, 0u);
    GT_LOCAL(u8, decoded, 0x400u);
    u32 value;
    do {
        cursor = read_next_nonempty_token(game, cursor, pointer_cast<u8>(&token));
        if (*cursor == 0 && token == 0) {
            return 0u;
        }
        value = copy_next_token(game, &token, &decoded, table_08C908A4, text_08C908A8);
    } while (gt_libc_strcmp(game, &decoded, wanted) != 0u);
    libc_strcpy(game, out, value);
    return 1u;
}

// Shutdown, when the flag at 0x08D405FC is set: releases every node of the list at 0x08D40600 with 0x08ADA528, frees the block
// at +0x24 with 0x08AD85C8 and clears the state.
GT_FUNCTION(0x08AD9FF0u, shutdown_entry_system, Void, (Game &game)) {
    constexpr Ptr<Object_08AD9FF0_state> state = &g_entry_system_state;
    constexpr Ptr<Object_08AD9FF0_list> list = pointer_cast<Object_08AD9FF0_list>(&g_entry_list);
    GT_FRAME(0x10u);
    const u32 active = state->f0;
    if (active == 0u) {
        return;
    }
    while (true) {
        Ptr<Object_08AD9FF0_node> node = list->head;
        if (signed_of(node->f8) < 0) node = 0u;
        if (node == 0u) break;
        release_entry_reference(game, node->f8);
    }
    call_hook_if_non_null(game, state->hook);
    state->f0 = 0u;
    state->f28 = 0u;
    for (u32 offset = 4u; offset <= 0x24u; offset += 4u) put(game, state + offset, 0u);
}

// Releases a reference to the entry `id` (and then to each parent id at +0x12): when its count at +0x10 runs out the node goes to
// the free list at 0x08D40610, its block at +0x18 is freed and its callback at +0x44 runs.
GT_FUNCTION(0x08ADA528u, release_entry_reference, Void, (Game &game, u32 id)) {
    GT_FRAME(0x20u);
    while (true) {
        const Ptr<Object_08ADA528_node> node = get_active_entry(game, id, text_08C90C44);
        if (node == 0u) break;
        call_enter_hook(game);
        const u32 remaining = node->reference_count - 1u;
        node->reference_count = remaining;
        u32 block = 0u;
        u32 callback = 0u;
        u32 callback_first = 0u;
        u32 callback_second = 0u;
        s32 parent = -1;
        if (static_cast<s16>(remaining) <= 0) {
            block = node->block;
            callback = node->callback;
            callback_first = node->first_callback;
            parent = node->parent;
            callback_second = node->second_callback;
            move_to_front_109(game, node, &g_block_entry_list);
        }
        call_leave_hook(game);
        if (block != 0u) {
            callback_first = 0u;
            call_hook_if_non_null(game, block);
        }
        if (callback != 0u) call_pointer(game, callback, {callback_first, callback_second});
        if (parent < 0) break;
        id = static_cast<u32>(parent);
    }
}

// (id, offset, destination, length): when the entry `id` exists, copies `length` bytes from `offset` in pieces limited by
// 0x08ADAB7C, each found by 0x08ADAA34. Returns the number of bytes copied.
GT_FUNCTION(0x08ADADC8u, copy_from_entry_at_offset, Word, (Game &game, u32 id, u32 offset, u32 destination, s32 length, u32, u32, u32, u32)) {
    GT_FRAME(0x30u);
    s32 done = 0;
    if (get_active_entry(game, id, text_08C90CE4) != 0u) {
        while (done < length) {
            const u32 position = offset + static_cast<u32>(done);
            const s32 room = signed_of(get_contiguous_size_at_offset(game, id, position));
            const s32 rest = signed_of(static_cast<u32>(length) - static_cast<u32>(done));
            const Ptr<Object_0880D054_2> target = destination + static_cast<u32>(done);
            const s32 piece = rest < room ? rest : signed_of(get_contiguous_size_at_offset(game, id, position));
            if (piece <= 0) break;
            done = signed_of(static_cast<u32>(done) + static_cast<u32>(piece));
            const Ptr<u8> source = get_read_pointer_at_offset(game, id, position);
            gt_libc_memcpy(game, target, source, static_cast<u32>(piece));
        }
    }
    return static_cast<u32>(done);
}

// Sets the flag byte +0x17 of the entry `id`: 0 when another flagged entry of the list at 0x08D40604 (other than its parent)
// overlaps its range [+0x1C, +0x1C + +0x20), otherwise 1. Returns the flag, or 0 when there is no entry.
GT_FUNCTION(0x08ADB138u, flag_entry_without_overlap, Word, (Game &game, u32 id)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADB138_record> record = get_active_entry(game, id, text_08C90D30);
    if (record == 0u) {
        return 0u;
    }
    const u32 size = record->size;
    const s32 begin = record->begin;
    call_enter_hook(game);
    const s32 end = signed_of(static_cast<u32>(begin) + size);
    Ptr<Object_08ADB138_next> node = g_entry_node_head;
    if (signed_of(node->f8) < 0) node = 0u;
    bool overlapped = false;
    while (node != 0u) {
        if (record != node) {
            const u32 node_id = node->f8;
            if (static_cast<u32>(record->node_id) != node_id) {
                const s32 start = node->f1C;
                const u32 node_size = node->size;
                const bool starts_inside = start >= begin && start < end;
                const bool covers_begin = begin >= start && begin < signed_of(static_cast<u32>(start) + node_size);
                if ((starts_inside || covers_begin) && node->f17 != 0) {
                    overlapped = true;
                    break;
                }
            }
        }
        Ptr<Object_08ADB138_next> next = node->next;
        if (signed_of(next->f8) < 0) next = 0u;
        node = next;
    }
    const u32 flag = overlapped ? 0u : 1u;
    if (!overlapped) record->f17 = flag;
    call_leave_hook(game);
    return flag;
}

} // namespace gt::game

