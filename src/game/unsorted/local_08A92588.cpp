// Functions that share the helpers of this file.
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08B7.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Builds an entry from `seed` into the holder `result`, copies it into `out` and destroys both holders.
u32 build_entry(Game &game, u32 out, u32 key, u32 seed, u32 temporary, u32 result) {
    func_08A924F0(game, temporary, seed);
    build_named_value_wrapper_2(game, result, key, temporary);
    if (out != result) gt_core_holder_reset(game, out, word(game, result));
    gt_core_holder_destroy(game, result);
    return gt_core_holder_destroy(game, temporary);
}

} // namespace

// Lookup-or-create of the entry for `key` in `map`, stored in the holder `out`. The key word at 0x08CF6F08 builds from the
// node at map+0x38 directly; the one at 0x08CF6F14 is never created.
GT_FUNCTION(0x08A92588u, hClass_find_or_create_entry, Word, (Game &game, Ptr<Object_089675A0> map, Ptr<Object_08A92588_1> out, Ptr<u32> key)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_14, 0x14u);
    if (*key == g_hclass_key) {
        const Ptr<Object_08808D54> root = word(game, map + 0x38u);
        Ptr<Object_08808D54> chosen = 0u;
        if (root != 0u && root->f4 != 0u) chosen = root;
        local_C = chosen;
        return build_entry(game, out, key, address_of(local_C), frame.at(0x10u), address_of(local_14));
    }
    func_08A7D708(game, map, out, key);
    const u32 existing = out->existing;
    if (existing != 0u) return existing;
    if (*key == g_method_symbol) return 0x08CF0000u;
    const Ptr<Object_08808D54> node = word(game, map + 0x38u);
    if (node == 0u) return 0x08CF0000u;
    if (node->f4 == 0u) return 0u;
    const Ptr<Object_08A92588_found> found = func_08A7BCC0(game, node);
    const u32 found_key = found->f0;
    if (*key != found_key) {
        call_virtual(game, node, 0x10Cu, {node, out, key});
    } else {
        local_0 = node;
        build_entry(game, out, key, address_of(local_0), frame.at(4u), address_of(local_8));
    }
    return store_cache_entry_locked(game, pointer_cast<Object_08808D54>(map), key, out);
}

// Tears down the arena unless it is the main one: frees its chains, tables and buffers, runs its callback and frees the data
// of the flagged records, then ends in 0x08B7ADCC on the record chain.
GT_FUNCTION(0x08B7AE14u, destroy_arena, Void, (Game &game, Ptr<Object_08B35E30> arena)) {
    GT_FRAME(0x20u);
    if (g_default_thread_data == arena) return;
    const Ptr<Object_08B7AE14_block> block = arena->block;
    if (block != 0u) {
        block->f4 = arena->f44;
        block->f8 = 1u << (arena->f44 & 31u);
        free_block_2(game, arena, pointer_cast<Object_08B82318_1>(block));
    }
    Ptr<Object_08B81630_1> node = arena->f48;
    while (node != 0u) {
        const Ptr<Object_08B81630_1> next = node->next;
        free_block_2(game, arena, pointer_cast<Object_08B82318_1>(node));
        node = next;
    }
    Ptr<Object_08B7AE14_table> table = arena->block_table;
    if (table != 0u) {
        for (u32 i = 0u; i < 15u; ++i) {
            Ptr<Object_08B7AE14_entry> entry = pointer_cast<Object_08B7AE14_entry>(table[i].head);
            if (entry == 0u) continue;
            do {
                const Ptr<Object_08B7AE14_entry> next = entry->f0;
                func_08B354A4(game, arena, entry);
                entry = next;
            } while (entry != 0u);
            table = arena->block_table;
        }
        func_08B354A4(game, arena, table);
    }
    Ptr<Object_08B7AE14_next> ring = arena->ring;
    const u32 sentinel = arena + 0x14Cu;
    if (ring != 0u && ring != sentinel) {
        do {
            const Ptr<Object_08B7AE14_next> next = ring->next;
            func_08B354A4(game, arena, ring);
            ring = next;
        } while (ring != sentinel);
    }
    const u32 buffer = arena->buffer;
    u32 second = buffer;  // what the second argument register holds when the callback is called
    if (buffer != 0u) second = call_address(game, 0x08B354A4u, {arena, buffer}).a1;
    if (arena->initialized == 0u) return;
    call_pointer(game, arena->destroy_callback, {arena, second});
    for (Ptr<Object_08B783B8_result> chain = address_of(arena->stream_pool); chain != 0u; chain = chain->next) {
        const u32 count = chain->count;
        Ptr<Object_08B784B0_result> record = chain->records;
        if (signed_of(count - 1u) < 0) continue;
        u32 done = 0u;
        do {
            const u32 flag = record->flags & 0x80u;
            ++done;
            if (flag != 0u) {
                const u32 data = record->f10;
                if (data != 0u) {
                    func_08B354A4(game, arena, data);
                    record->f10 = 0u;
                }
            }
            ++record;
        } while (count != done);
    }
    const u32 head = arena->stream_pool.next;
    if (head == 0u) return;
    frame.close();
    apply_to_chain_in_reverse(game, arena, head);
}

} // namespace gt::game
