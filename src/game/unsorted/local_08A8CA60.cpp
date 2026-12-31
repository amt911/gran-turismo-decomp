// Functions that share the helpers of this file.
#include "gt/globals/08CB1.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Append a value to a list, growing it when full; returns the limit or the grow call's result.
u32 push_value(Game &game, u32 list, u32 value, u32 slot) {
    u32 end = word(game, list + 4u);
    const u32 limit = word(game, list + 8u);
    if (end == limit) {
        return insert_word_with_sized_allocator(game, list, end, slot);
    }
    if (end != 0u) {
        put(game, end, value);
        end = word(game, list + 4u);
    }
    put(game, list + 4u, end + 4u);
    return limit;
}

// Add message to the list at self + head_offset, keyed by the word at key_pointer.
u32 add_to_keyed_list(Game &game, u32 self, u32 key_pointer, u32 head_offset, u32 message) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 key = word(game, key_pointer);
    const u32 current = g_empty_symbol;
    const u32 head = self + head_offset;
    if (key == current) {
        const u32 first = word(game, head);
        if (first == head) {
            const u32 table = word(game, self);
            const u32 target = word(game, table + 0x108u);
            low_word_before(game, table);
            high_word_before(game, target);
            return call_address(game, target, {self, message}).v0;
        }
        const u32 node = word(game, head + 4u);
        const u32 list = node + 0xCu;
        const u32 created = func_08A65A54(game, 0u);
        const u32 value = register_and_append_entry(game, self, created);
        put(game, frame.at(4u), value);
        return push_value(game, list, value, frame.at(4u));
    }
    const u32 first = word(game, head);
    if (head == first) return head;
    u32 node = word(game, head + 4u);
    for (;;) {
        const u32 node_key = word(game, node + 8u);
        if (key == node_key) break;
        if (first == node) return node_key;
        node = word(game, node + 4u);
    }
    const u32 list = node + 0xCu;
    const u32 created = func_08A65A54(game, 0u);
    const u32 value = register_and_append_entry(game, self, created);
    local_0 = value;
    return push_value(game, list, value, address_of(local_0));
}

} // namespace

// Adds the fixed message to the keyed list at self + 0x3C, using the key at key_pointer.
GT_FUNCTION(0x08A8CA60u, add_to_keyed_list_2, Word, (Game &game, Ptr<Object_08A8C628> self, u32 key_pointer)) {
    return add_to_keyed_list(game, self, key_pointer, 0x3Cu, text_08CB1D14);
}

// Adds the fixed message to the keyed list at self + 0x34, using the key at key_pointer.
GT_FUNCTION(0x08A8CBA8u, add_to_other_keyed_list, Word, (Game &game, Ptr<Object_08A8C628> self, u32 key_pointer)) {
    return add_to_keyed_list(game, self, key_pointer, 0x34u, text_08CB1D38);
}

} // namespace gt::game
