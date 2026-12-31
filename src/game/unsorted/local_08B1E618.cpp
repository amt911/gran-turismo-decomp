// Functions that share the helpers of this file.
#include "gt/globals/08D68.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release(Game &game, u32 string, u32 scratch) {
    constexpr u32 kEmptyRep = &g_empty_string_rep;
    const u32 data = word(game, string);
    const u32 rep = data - 0xCu;
    if (rep == kEmptyRep) return;
    if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08C74884(game, rep);
}

} // namespace

GT_FUNCTION(0x08B1E618u, set_or_erase_string_value, Word, (Game &game, u32 key, Ptr<u8> value)) {
    constexpr u32 kMutex = &g_string_tree_mutex;
    constexpr u32 kTable = &g_string_tree;
    constexpr u32 kEnd = &g_string_tree_end;
    constexpr u32 kEmptyRep = &g_empty_string_rep;
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_28, 0x28u);
    GT_LOCAL(Object_08C4E950_1, key_string, 0x14u);

    gt_libc_page_heap_heap_lock(game, kMutex);
    construct_string_from_c_string_2(game, pointer_cast<u32>(&key_string), key, frame.at(0xAu));

    if (value == 0u) {
        const Ptr<Object_08B5F174> found = find_node_by_string_2(game, kTable, &key_string);
        if (found != kEnd) {
            const u32 node = unlink_tree_node_and_rebalance(game, found, kEnd);
            release(game, node + 0x14u, frame.at(2u));
            release(game, node + 0x10u, frame.at(1u));
            operator_delete(game, node);
            put(game, kTable + 0x14u, word(game, kTable + 0x14u) - 1u);
        }
        release(game, address_of(key_string), frame.at(0u));
        return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, kMutex));
    }

    const u32 value_string = frame.at(0x18u);
    GT_LOCAL(u32, lookup, 0x10u);
    construct_string_from_c_string_2(game, value_string, value, frame.at(9u));
    construct_string_from_c_string_2(game, &lookup, key, frame.at(8u));
    const Ptr<Object_08B5F174> hint = lower_bound_string_tree(game, kTable, pointer_cast<Object_08C4EF88_1>(&lookup));
    Ptr<Object_08B5F174> node = 0u;
    bool present = false;
    if (hint != kEnd) {
        node = hint;
        const Ptr<Object_08838DA8_1> key_data = lookup;
        const u32 key_length = word(game, key_data - 0xCu);
        const u32 node_length = word(game, hint->entry.f0 - 0xCu);
        put(game, frame.at(0x1Cu), key_length);
        put(game, frame.at(0x20u), node_length);
        const u32 shortest = node_length < key_length ? node_length : key_length;
        s32 order = static_cast<s32>(key_length - node_length);
        const u32 compared = gt_libc_memcmp(game, key_data, hint->entry.f0, shortest);
        if (compared != 0u) order = static_cast<s32>(compared);
        present = order >= 0;
    }
    if (!present) {
        GT_LOCAL(u32, pair_value, 0x24u);
        GT_LOCAL(u32, empty, 0xCu);
        empty = kEmptyRep + 0xCu;
        share_counted_buffer_3(game, address_of(pair_value), address_of(lookup));
        share_counted_buffer_3(game, address_of(local_28), address_of(empty));
        node = insert_string_key_with_hint_2(game, kTable, hint, address_of(pair_value));
        release(game, address_of(local_28), frame.at(7u));
        release(game, address_of(pair_value), frame.at(6u));
        release(game, address_of(empty), frame.at(5u));
    }
    const u32 length = gt_libc_strlen(game, value);
    assign_characters(game, node + 0x14u, value, length);
    release(game, address_of(lookup), frame.at(4u));
    release(game, value_string, frame.at(3u));
    release(game, address_of(key_string), frame.at(0u));
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, kMutex));
}

} // namespace gt::game
