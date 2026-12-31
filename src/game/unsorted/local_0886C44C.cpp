// Functions that share the helpers of this file.
#include "gt/globals/08D75.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_counted_map(Game &game, u32 text, u32 slot) {
    const u32 header = text - 0xCu;
    if (header == data_shared_empty_cell) return;
    const s32 count = static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
    if (count <= 0) free_memory_3(game, header);
}

} // namespace

// 0x0886C44C (a0 = object, a1 = key source, a2 = value text): makes a frame key string from a1 (0x08B93CD8) and looks it up in the string map
// at word(a0 + 4) + 0x1F4 (0x08B93E98 finds the node, comparing the lengths and 0x08B36170 on the common part); a missing key inserts a node
// (key, empty value: 0x08B9432C twice, 0x08B94A58) and the value text (length 0x08B35F60) is assigned to the node's string at +0x14
// (0x08B945C4). The frame strings are released. v0 = the last call's result.
GT_FUNCTION(0x0886C44Cu, set_string_map_value, Void, (Game &game, Ptr<Object_0886C44C> self, u32 key_source, Ptr<u8> value)) {
    GT_FRAME(0x50u);
    const Ptr<Object_0886C44C_owner> owner = self->owner;
    GT_LOCAL(Object_08B93CD8, key, 0xCu);
    String_construct_characters(game, &key, key_source, frame.at(4u));
    const Ptr<Object_0896BF44> map = address_of(owner->string_map);
    const Ptr<Object_08B5F174> found = find_lower_bound_string_key(game, map, address_of(key));
    Ptr<Object_08B5F174> node = found;
    bool insert = true;
    if (owner + 0x1F8u != found) {
        const Ptr<Object_08838DA8_1> text = key.string_data;
        const u32 key_length = word(game, text - 0xCu);
        put(game, frame.at(0x10u), key_length);
        const u32 node_length = word(game, found->entry.f0 - 0xCu);
        // The two lengths live in the frame and the smaller one is picked by address.
        const Ptr<Object_0886C44C_shorter> shorter = node_length < key_length ? frame.at(0x14u) : frame.at(0x10u);
        put(game, frame.at(0x14u), node_length);
        s32 order = static_cast<s32>(key_length - node_length);
        const u32 common = shorter->common;
        const u32 compared = gt_libc_memcmp(game, text, found->entry.f0, common);
        if (compared != 0u) order = static_cast<s32>(compared);
        insert = order < 0;
    }
    if (insert) {
        const u32 pair_value = frame.at(0x18u);
        put(game, frame.at(8u), table_shared_text);
        copy_construct_string(game, pair_value, pointer_cast<Object_088B0AA0>(&key));
        copy_construct_string(game, frame.at(0x1Cu), frame.at(8u));
        node = insert_string_key_with_hint(game, map, found, pair_value);
        release_counted_map(game, word(game, frame.at(0x1Cu)), frame.at(3u));
        release_counted_map(game, word(game, pair_value), frame.at(2u));
        release_counted_map(game, word(game, frame.at(8u)), frame.at(1u));
    }
    const u32 length = gt_libc_strlen(game, value);
    assign_chars_2(game, node + 0x14u, value, length);
    release_counted_map(game, key.string_data, frame.at(0u));
}

} // namespace gt::game
