// Functions that share the helpers of this file.
#include "gt/globals/08CB3.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D74.hpp"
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
    constexpr u32 kEmptyString = &g_empty_string_sentinel;
    const u32 header = data - 0xCu;
    if (header == kEmptyString) return;
    if (signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, header);
}

// The map's node for `key`, inserting one if there is none. Nodes are ordered by the hash at +0x14, then by the string at +0x10.
u32 map_node_r2277(Game &game, u32 map, u32 end_slot, u32 key, u32 hash_slot, u32 copy_slot, u32 length_slot, u32 node_length_slot) {
    const u32 found = find_lower_bound_by_key(game, map, key);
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
    String_copy(game, copy_slot, key);
    put(game, copy_slot + 4u, word(game, hash_slot));
    put(game, copy_slot + 8u, 0u);
    const u32 node = insert_hinted_word_text_node(game, map, found, copy_slot);
    release_string_r2277(game, word(game, copy_slot));
    return node;
}

} // namespace

// (self, mode): mode 0 empties the slot self[record.index] of every record in the table at 0x08CDF80C and drops the node
// at +0x80. Any other mode creates a node per record, plus one for the string at 0x08CB3374 kept at +0x80, and files
// each in the map at +0x68 (the end marker is self+0x6C).
GT_FUNCTION(0x08AACE40u, register_or_release_records, Void, (Game &game, Ptr<Object_08AACE40> self, u32 mode)) {
    constexpr u32 kRecordTable = data_record_table;
    GT_FRAME(0xB0u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_20, 0x20u);
    GT_LOCAL(u32, local_28, 0x28u);
    GT_LOCAL(u32, local_2C, 0x2Cu);
    GT_LOCAL(u32, local_30, 0x30u);
    GT_LOCAL(u32, local_38, 0x38u);
    GT_LOCAL(u32, local_40, 0x40u);

    if ((mode & 0xFFu) == 0u) {
        if (word(game, kRecordTable + 4u) != 0u) {
            GT_LOCAL(Object_08A69798, holder, 0x10u);
            u32 record = kRecordTable;
            for (;;) {
                const u32 slot = self + word(game, record) * 4u;
                set_and_retain_node(game, &holder, 0u);
                assign_reference_2(game, slot, pointer_cast<Object_08A6A23C_1>(&holder));
                Symbol_release(game, pointer_cast<u32>(&holder));
                const u32 next_name = word(game, record + 0x10u);
                record += 0xCu;
                if (next_name == 0u) break;
            }
        }
        release_name_reference(game, self->f68.header.entry.key);
        return;
    }

    const Ptr<Object_08C345A8> map = address_of(self->f68);
    const u32 map_end = self + 0x6Cu;
    GT_LOCAL(u32, end_slot, 0x70u);
    end_slot = map_end;
    u32 name = word(game, kRecordTable + 4u);
    if (name != 0u) {
        GT_LOCAL(Object_08A69798, holder, 0x24u);
        const u32 key = frame.at(0x3Cu);
        u32 record = kRecordTable;
        do {
            String_from_text(game, pointer_cast<Object_08B85EB8>(&local_28), name, frame.at(0xFu));
            const Ptr<Object_08A69798_1> created = func_08A69520(game, 0xCu);
            const u32 record_index = word(game, record);
            created->f0 = 0u;
            String_copy(game, created + 4u, &local_28);
            created->record_index = record_index;
            release_string_r2277(game, local_28);
            const u32 slot = self + word(game, record) * 4u;
            set_and_retain_node(game, &holder, created);
            assign_reference_2(game, slot, pointer_cast<Object_08A6A23C_1>(&holder));
            Symbol_release(game, pointer_cast<u32>(&holder));

            String_from_text(game, pointer_cast<Object_08B85EB8>(&local_20), word(game, record + 4u), frame.at(0xEu));
            String_copy(game, key, &local_20);
            const Ptr<u8> first_data = local_20;
            local_40 = gt_game_crc32(game, 0u, first_data, word(game, first_data - 0xCu));
            release_string_r2277(game, local_20);
            const Ptr<Object_08AACE40_first_node> first_node = map_node_r2277(game, map, address_of(end_slot), key, address_of(local_40), frame.at(0x5Cu), address_of(local_2C), address_of(local_30));
            first_node->f18 = created;
            release_string_r2277(game, word(game, key));

            String_from_text(game, pointer_cast<Object_08B85EB8>(&local_1C), word(game, record + 8u), frame.at(0xDu));
            String_copy(game, key, &local_1C);
            const Ptr<u8> second_data = local_1C;
            local_40 = gt_game_crc32(game, 0u, second_data, word(game, second_data - 0xCu));
            release_string_r2277(game, local_1C);
            const Ptr<Object_08AACE40_second_node> second_node = map_node_r2277(game, map, address_of(end_slot), key, address_of(local_40), frame.at(0x50u), address_of(local_30), address_of(local_2C));
            second_node->f18 = created;
            release_string_r2277(game, word(game, key));

            name = word(game, record + 0x10u);
            record += 0xCu;
        } while (name != 0u);
    }

    String_from_text(game, pointer_cast<Object_08B85EB8>(&local_18), text_08CB3374, frame.at(0xCu));
    const Ptr<Object_08AACE40_extra> extra = func_08A69520(game, 0xCu);
    extra->f0 = 0u;
    String_copy(game, extra + 4u, &local_18);
    extra->f8 = 0x1Au;
    const u32 extra_name = local_18;
    self->f68.header.entry.key = extra;
    release_string_r2277(game, extra_name);
    increment_reference_count(game, self->f68.header.entry.key);

    const u32 extra_key = frame.at(0x34u);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&local_14), text_08CB3374, frame.at(0xBu));
    String_copy(game, extra_key, &local_14);
    const Ptr<u8> extra_data = local_14;
    local_38 = gt_game_crc32(game, 0u, extra_data, word(game, extra_data - 0xCu));
    release_string_r2277(game, local_14);
    const Ptr<Object_08AACE40_extra_node> extra_node = map_node_r2277(game, map, address_of(end_slot), extra_key, address_of(local_38), frame.at(0x44u), address_of(local_2C), address_of(local_30));
    extra_node->extra_record = self->f68.header.entry.key;
    release_string_r2277(game, word(game, extra_key));
}

} // namespace gt::game
