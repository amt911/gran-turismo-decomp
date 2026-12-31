// Functions that share the helpers of this file.
#include "gt/globals/08CD5.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08C3.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_string(Game &game, u32 text_slot, u32 scratch) {
    const u32 text = word(game, text_slot);
    const u32 rep = text - 0xCu;
    if (rep == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, rep);
}

} // namespace

// 0x08AAA2C0 (this = a0): clear_all_containers(this) resets this + 8's map, then the 17 name entries of the table 0x08CDF7C4 ..
// 0x08CDF804 are inserted in ascending address order (each with its own descriptor word 0x08CD53A8 + 0x20 * i, its own
// string temporary at frame + 0x68 - 4 * i and its own scratch byte at frame + 0x23 - i for the constructor, frame + 0x11 - i
// for the release), and finally the index loop over the second table 0x08CFF7D8 (count re-read from 0x08CDF7C0 every round)
// writes the position into each node's second word.
// v0 = 0 on every exit: the count it loads when that is already 0, the `sltu` that ends the loop otherwise.
GT_FUNCTION(0x08AAA2C0u, register_all_named_entries, Void, (Game &game, Ptr<Object_08AA8F38> self)) {
    GT_FRAME(0xA0u);
    GT_LOCAL(Object_08B85EB8, local_24, 0x24u);
    const Ptr<Object_0896BF44> map = address_of(self->map);
    clear_all_containers(game, self);
    {
        u32 text_slot = frame.at(0x68u);
        u32 scratch = frame.at(0x23u);
        String_from_text(game, text_slot, g_named_entry_kind_15, scratch);
        const Ptr<Object_08AAA2C0_cell> cell = find_or_insert_string_key(game, map, text_slot);
        const Ptr<Object_08C312CC> node = static_cast<u32>(operator_new(game, 8u));
        node->method_table = methods_08CD53A8;
        node->f4 = 0u;
        cell->f0 = node;
        release_string(game, text_slot, scratch - 0x12u);
    }
    {
        u32 text_slot = frame.at(0x64u);
        u32 scratch = frame.at(0x22u);
        String_from_text(game, text_slot, g_08CDF800, scratch);
        const Ptr<Object_08AAA2C0_cell_v2> cell = find_or_insert_string_key(game, map, text_slot);
        const Ptr<Object_08C313E4> node = static_cast<u32>(operator_new(game, 8u));
        node->method_table = methods_08CD53C8;
        node->f4 = 0u;
        cell->f0 = node;
        release_string(game, text_slot, scratch - 0x12u);
    }
    {
        u32 text_slot = frame.at(0x60u);
        u32 scratch = frame.at(0x21u);
        String_from_text(game, text_slot, g_named_entry_kind_14, scratch);
        const Ptr<Object_08AAA2C0_cell_v11> cell = find_or_insert_string_key(game, map, text_slot);
        const Ptr<Object_08C3140C> node = static_cast<u32>(operator_new(game, 8u));
        node->method_table = methods_08CD53E8;
        node->f4 = 0u;
        cell->f0 = node;
        release_string(game, text_slot, scratch - 0x12u);
    }
    {
        u32 text_slot = frame.at(0x5Cu);
        u32 scratch = frame.at(0x20u);
        String_from_text(game, text_slot, g_named_entry_kind_13, scratch);
        const Ptr<Object_08AAA2C0_cell_v12> cell = find_or_insert_string_key(game, map, text_slot);
        const Ptr<Object_08C31404> node = static_cast<u32>(operator_new(game, 8u));
        node->method_table = methods_08CD5408;
        node->f4 = 0u;
        cell->f0 = node;
        release_string(game, text_slot, scratch - 0x12u);
    }
    {
        u32 text_slot = frame.at(0x58u);
        u32 scratch = frame.at(0x1Fu);
        String_from_text(game, text_slot, g_named_entry_kind_12, scratch);
        const Ptr<Object_08AAA2C0_cell_v13> cell = find_or_insert_string_key(game, map, text_slot);
        const Ptr<Object_08C313FC> node = static_cast<u32>(operator_new(game, 8u));
        node->method_table = methods_08CD5428;
        node->f4 = 0u;
        cell->f0 = node;
        release_string(game, text_slot, scratch - 0x12u);
    }
    {
        u32 text_slot = frame.at(0x54u);
        u32 scratch = frame.at(0x1Eu);
        String_from_text(game, text_slot, g_named_entry_kind_11, scratch);
        const Ptr<Object_08AAA2C0_cell_v14> cell = find_or_insert_string_key(game, map, text_slot);
        const Ptr<Object_08C313F4> node = static_cast<u32>(operator_new(game, 8u));
        node->method_table = methods_08CD5448;
        node->f4 = 0u;
        cell->f0 = node;
        release_string(game, text_slot, scratch - 0x12u);
    }
    {
        u32 text_slot = frame.at(0x50u);
        u32 scratch = frame.at(0x1Du);
        String_from_text(game, text_slot, g_08CDF7EC, scratch);
        const Ptr<Object_08AAA2C0_cell_v15> cell = find_or_insert_string_key(game, map, text_slot);
        const Ptr<Object_08C313DC> node = static_cast<u32>(operator_new(game, 8u));
        node->method_table = methods_08CD5468;
        node->f4 = 0u;
        cell->f0 = node;
        release_string(game, text_slot, scratch - 0x12u);
    }
    {
        u32 text_slot = frame.at(0x4Cu);
        u32 scratch = frame.at(0x1Cu);
        String_from_text(game, text_slot, g_08CDF7E8, scratch);
        const Ptr<Object_08AAA2C0_cell_v16> cell = find_or_insert_string_key(game, map, text_slot);
        const Ptr<Object_08C313D4> node = static_cast<u32>(operator_new(game, 8u));
        node->method_table = methods_08CD5488;
        node->f4 = 0u;
        cell->f0 = node;
        release_string(game, text_slot, scratch - 0x12u);
    }
    {
        u32 text_slot = frame.at(0x48u);
        u32 scratch = frame.at(0x1Bu);
        String_from_text(game, text_slot, g_08CDF7E4, scratch);
        const Ptr<Object_08AAA2C0_cell_v17> cell = find_or_insert_string_key(game, map, text_slot);
        const Ptr<Object_08C313CC> node = static_cast<u32>(operator_new(game, 8u));
        node->method_table = methods_08CD54A8;
        node->f4 = 0u;
        cell->f0 = node;
        release_string(game, text_slot, scratch - 0x12u);
    }
    {
        u32 text_slot = frame.at(0x44u);
        u32 scratch = frame.at(0x1Au);
        String_from_text(game, text_slot, g_08CDF7E0, scratch);
        const Ptr<Object_08AAA2C0_cell_v18> cell = find_or_insert_string_key(game, map, text_slot);
        const Ptr<Object_08C313C4> node = static_cast<u32>(operator_new(game, 8u));
        node->method_table = methods_08CD54C8;
        node->f4 = 0u;
        cell->f0 = node;
        release_string(game, text_slot, scratch - 0x12u);
    }
    {
        u32 text_slot = frame.at(0x40u);
        u32 scratch = frame.at(0x19u);
        String_from_text(game, text_slot, g_named_entry_kind_10, scratch);
        const Ptr<Object_08AAA2C0_cell_v3> cell = find_or_insert_string_key(game, map, text_slot);
        const Ptr<Object_08C313EC> node = static_cast<u32>(operator_new(game, 8u));
        node->method_table = methods_08CD54E8;
        node->f4 = 0u;
        cell->f0 = node;
        release_string(game, text_slot, scratch - 0x12u);
    }
    {
        u32 text_slot = frame.at(0x3Cu);
        u32 scratch = frame.at(0x18u);
        String_from_text(game, text_slot, g_08CDF7D8, scratch);
        const Ptr<Object_08AAA2C0_cell_v4> cell = find_or_insert_string_key(game, map, text_slot);
        const Ptr<Object_08C313BC> node = static_cast<u32>(operator_new(game, 8u));
        node->method_table = methods_08CD5508;
        node->f4 = 0u;
        cell->f0 = node;
        release_string(game, text_slot, scratch - 0x12u);
    }
    {
        u32 text_slot = frame.at(0x38u);
        u32 scratch = frame.at(0x17u);
        String_from_text(game, text_slot, g_named_entry_kind_0f, scratch);
        const Ptr<Object_08AAA2C0_cell_v5> cell = find_or_insert_string_key(game, map, text_slot);
        const Ptr<Object_08C31FB4> node = static_cast<u32>(operator_new(game, 8u));
        node->method_table = methods_08CD5528;
        node->f4 = 0u;
        cell->f0 = node;
        release_string(game, text_slot, scratch - 0x12u);
    }
    {
        u32 text_slot = frame.at(0x34u);
        u32 scratch = frame.at(0x16u);
        String_from_text(game, text_slot, g_named_entry_kind_0e, scratch);
        const Ptr<Object_08AAA2C0_cell_v6> cell = find_or_insert_string_key(game, map, text_slot);
        const Ptr<Object_08C33268> node = static_cast<u32>(operator_new(game, 8u));
        node->method_table = methods_08CD5548;
        node->f4 = 0u;
        cell->f0 = node;
        release_string(game, text_slot, scratch - 0x12u);
    }
    {
        u32 text_slot = frame.at(0x30u);
        u32 scratch = frame.at(0x15u);
        String_from_text(game, text_slot, g_named_entry_kind_0d, scratch);
        const Ptr<Object_08AAA2C0_cell_v7> cell = find_or_insert_string_key(game, map, text_slot);
        const Ptr<Object_08C32AFC> node = static_cast<u32>(operator_new(game, 8u));
        node->method_table = methods_08CD5568;
        node->f4 = 0u;
        cell->f0 = node;
        release_string(game, text_slot, scratch - 0x12u);
    }
    {
        u32 text_slot = frame.at(0x2Cu);
        u32 scratch = frame.at(0x14u);
        String_from_text(game, text_slot, g_named_entry_kind_0c, scratch);
        const Ptr<Object_08AAA2C0_cell_v8> cell = find_or_insert_string_key(game, map, text_slot);
        const Ptr<Object_08C32D1C> node = static_cast<u32>(operator_new(game, 8u));
        node->method_table = methods_08CD5588;
        node->f4 = 0u;
        cell->f0 = node;
        release_string(game, text_slot, scratch - 0x12u);
    }
    {
        u32 text_slot = frame.at(0x28u);
        u32 scratch = frame.at(0x13u);
        String_from_text(game, text_slot, g_named_entry_kind_0b, scratch);
        const Ptr<Object_08AAA2C0_cell_v9> cell = find_or_insert_string_key(game, map, text_slot);
        const Ptr<Object_08C32FCC> node = static_cast<u32>(operator_new(game, 8u));
        node->method_table = methods_08CD55A8;
        node->f4 = 0u;
        cell->f0 = node;
        release_string(game, text_slot, scratch - 0x12u);
    }
    u32 index = 0u;
    Ptr<u32> table = table_named_entries;
    if (g_named_entry_count != 0u) {
        do {
            String_from_text(game, &local_24, *table, frame.at(0x12u));
            const Ptr<Object_08AAA2C0_cell_v10> cell = find_or_insert_string_key(game, map, pointer_cast<u32>(&local_24));
            cell->f0->f4 = index;
            release_string(game, address_of(local_24), frame.at(0u));
            ++index;
            ++table;
        } while (index < g_named_entry_count);
    }
}

} // namespace gt::game
