// Functions that share the helpers of this file.
#include "gt/types/08A6.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Drops one reference of the string whose characters start at `data` and frees it at the last one. The shared empty string stays.
void release_string_r2277(Game &game, u32 data) {
    constexpr u32 kEmptyString = 0x08D74FD0u;
    const u32 header = data - 0xCu;
    if (header == kEmptyString) return;
    if (signed_of(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, header);
}

// The map's node for `key`, inserting one if there is none. Nodes are ordered by the hash at +0x14, then by the string at +0x10.
u32 map_node_r2277(Game &game, u32 map, u32 end_slot, u32 key, u32 hash_slot, u32 copy_slot, u32 length_slot, u32 node_length_slot) {
    const u32 found = func_08C34770(game, map, key);
    bool insert = found == word(game, end_slot);
    if (!insert) {
        const u32 hash = word(game, hash_slot);
        const u32 node_hash = word(game, found + 0x14u);
        if (hash < node_hash) {
            insert = true;
        } else if (!(node_hash < hash)) {
            const u32 key_data = word(game, key);
            const u32 key_length = word(game, key_data - 0xCu);
            put(game, length_slot, key_length);
            const u32 node_key = word(game, found + 0x10u);
            const u32 node_length = word(game, node_key - 0xCu);
            put(game, node_length_slot, node_length);
            const u32 shortest = node_length < key_length ? node_length : key_length;
            const s32 compared = signed_of(gt_libc_memcmp(game, key_data, node_key, shortest));
            const s32 order = compared != 0 ? compared : signed_of(key_length - node_length);
            insert = order < 0;
        }
    }
    if (!insert) return found;
    func_08B88F44(game, copy_slot, key);
    put(game, copy_slot + 4u, word(game, hash_slot));
    put(game, copy_slot + 8u, 0u);
    const u32 node = func_08C34C58(game, map, found, copy_slot);
    release_string_r2277(game, word(game, copy_slot));
    return node;
}

} // namespace

// (self, mode): mode 0 empties the slot self[record.index] of every record in the table at 0x08CDF80C and drops the node
// at +0x80. Any other mode creates a node per record, plus one for the string at 0x08CB3374 kept at +0x80, and files
// each in the map at +0x68 (the end marker is self+0x6C).
GT_FUNCTION(0x08AACE40u, func_08AACE40, Void, (Game &game, Ptr<Object_08AACE40> self, u32 mode)) {
    constexpr u32 kRecordTable = 0x08CDF80Cu;
    Frame frame(game, 0xB0u);

    if ((mode & 0xFFu) == 0u) {
        if (word(game, kRecordTable + 4u) != 0u) {
            const u32 holder = frame.at(0x10u);
            u32 record = kRecordTable;
            for (;;) {
                const u32 slot = self + word(game, record) * 4u;
                func_08A69798(game, holder, 0u);
                func_08A6A23C(game, slot, holder);
                func_08A69D68(game, holder);
                const u32 next_name = word(game, record + 0x10u);
                record += 0xCu;
                if (next_name == 0u) break;
            }
        }
        func_08A69D3C(game, self->f68.f4.f10.f4);
        return;
    }

    const Ptr<Object_08C345A8> map = address_of(self->f68);
    const u32 map_end = self + 0x6Cu;
    const u32 end_slot = frame.at(0x70u);
    put(game, end_slot, map_end);
    Ptr<u8> name = word(game, kRecordTable + 4u);
    if (name != 0u) {
        const u32 holder = frame.at(0x24u);
        const u32 key = frame.at(0x3Cu);
        u32 record = kRecordTable;
        do {
            func_08B85EB8(game, frame.at(0x28u), name, frame.at(0xFu));
            const Ptr<Object_08A69798_1> created = func_08A69520(game, 0xCu);
            const u32 record_index = word(game, record);
            created->f0 = 0u;
            func_08B88F44(game, created + 4u, frame.at(0x28u));
            created->f8 = record_index;
            release_string_r2277(game, word(game, frame.at(0x28u)));
            const u32 slot = self + word(game, record) * 4u;
            func_08A69798(game, holder, created);
            func_08A6A23C(game, slot, holder);
            func_08A69D68(game, holder);

            func_08B85EB8(game, frame.at(0x20u), word(game, record + 4u), frame.at(0xEu));
            func_08B88F44(game, key, frame.at(0x20u));
            const Ptr<u8> first_data = word(game, frame.at(0x20u));
            put(game, frame.at(0x40u), gt_game_crc32(game, 0u, first_data, word(game, first_data - 0xCu)));
            release_string_r2277(game, word(game, frame.at(0x20u)));
            const Ptr<Object_08AACE40_first_node> first_node = map_node_r2277(game, map, end_slot, key, frame.at(0x40u), frame.at(0x5Cu), frame.at(0x2Cu), frame.at(0x30u));
            first_node->f18 = created;
            release_string_r2277(game, word(game, key));

            func_08B85EB8(game, frame.at(0x1Cu), word(game, record + 8u), frame.at(0xDu));
            func_08B88F44(game, key, frame.at(0x1Cu));
            const Ptr<u8> second_data = word(game, frame.at(0x1Cu));
            put(game, frame.at(0x40u), gt_game_crc32(game, 0u, second_data, word(game, second_data - 0xCu)));
            release_string_r2277(game, word(game, frame.at(0x1Cu)));
            const Ptr<Object_08AACE40_second_node> second_node = map_node_r2277(game, map, end_slot, key, frame.at(0x40u), frame.at(0x50u), frame.at(0x30u), frame.at(0x2Cu));
            second_node->f18 = created;
            release_string_r2277(game, word(game, key));

            name = word(game, record + 0x10u);
            record += 0xCu;
        } while (name != 0u);
    }

    func_08B85EB8(game, frame.at(0x18u), 0x08CB3374u, frame.at(0xCu));
    const Ptr<Object_08AACE40_extra> extra = func_08A69520(game, 0xCu);
    extra->f0 = 0u;
    func_08B88F44(game, extra + 4u, frame.at(0x18u));
    extra->f8 = 0x1Au;
    const u32 extra_name = word(game, frame.at(0x18u));
    self->f68.f4.f10.f4 = extra;
    release_string_r2277(game, extra_name);
    func_08A69638(game, self->f68.f4.f10.f4);

    const u32 extra_key = frame.at(0x34u);
    func_08B85EB8(game, frame.at(0x14u), 0x08CB3374u, frame.at(0xBu));
    func_08B88F44(game, extra_key, frame.at(0x14u));
    const Ptr<u8> extra_data = word(game, frame.at(0x14u));
    put(game, frame.at(0x38u), gt_game_crc32(game, 0u, extra_data, word(game, extra_data - 0xCu)));
    release_string_r2277(game, word(game, frame.at(0x14u)));
    const Ptr<Object_08AACE40_extra_node> extra_node = map_node_r2277(game, map, end_slot, extra_key, frame.at(0x38u), frame.at(0x44u), frame.at(0x2Cu), frame.at(0x30u));
    extra_node->f18 = self->f68.f4.f10.f4;
    release_string_r2277(game, word(game, extra_key));
}

} // namespace gt::game
