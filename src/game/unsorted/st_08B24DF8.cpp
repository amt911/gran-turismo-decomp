// Structured rewrites of functions from 08B24DF8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B2.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B24DF8 {

using namespace gt::game::structured;

namespace {

// The successor of `code` when it counts from its top bit downwards, `bit` being that top bit.
static u32 next_reversed_zr463(u32 code, s32 bit) {
    while ((code & static_cast<u32>(bit)) != 0u) {
        code ^= static_cast<u32>(bit);
        bit >>= 1;
    }
    return code ^ static_cast<u32>(bit);
}

} // namespace

} // namespace st_08B24DF8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B24DF8;

// Builds a multi-level Huffman decoding table at `table` from the `count` code lengths at `symbols`: `limit` entries at most,
// `root_bits` bits in the first level; symbols from `split` on take op and value from the pairs at `extra`. Returns the entries used, or -1.
GT_FUNCTION(0x08B24DF8u, build_huffman_table, Word,
            (Game &game, Ptr<Object_08B24DF8> table, u32 limit, Ptr<u8> symbols, s32 count, s32 root_bits, u32 extra, s32 split)) {
    GT_FRAME(0x170u);
    Saved saved(game.rt, game.ctx, frame, {{16, 0x140}, {17, 0x144}, {18, 0x148}, {19, 0x14C},
                                 {20, 0x150}, {21, 0x154}, {22, 0x158}, {23, 0x15C}, {30, 0x160}});
    put(game, frame.at(0x128u), extra);
    put(game, frame.at(0x124u), limit);
    if (extra == 0u) split = 0x7FFFFFFF;
    // One 16-byte node per code length: list head +0, list tail +2, start of the last run +4, and for a table its base +6,
    // top code bit +8, next code +0xA, free entries +0xC and parent +0xE.
    for (u32 node = frame.at(0u); node != frame.at(0x110u); node += 0x10u) {
        put16(game, node, 0xFFFFu);
        put16(game, node + 2u, 0xFFFFu);
        put16(game, node + 4u, 0xFFFFu);
        put16(game, node + 6u, 0u);
        put16(game, node + 8u, 0u);
        put16(game, node + 0xAu, 0u);
        put16(game, node + 0xCu, 0u);
        put16(game, node + 0xEu, 0u);
    }
    const u32 locals = frame.at(0u);  // frame.at follows sp, which the block below lowers
    // One record per symbol: the next symbol of the same length +0, the length of a run of consecutive ones +2.
    Frame records(game, (static_cast<u32>(count) * 4u + 0x1Eu) & ~15u);
    put(game, locals + 0x12Cu, records.at(0u));
    if (count > 0) {
        u32 record = records.at(0u);
        for (s32 i = 0; i != count; ++i, record += 4u) {
            const u32 length = symbols[i];
            const u32 index = static_cast<u32>(static_cast<s16>(i));
            const u32 node = locals + length * 16u;
            if (length == 0u) continue;
            const s32 tail = s16_at(game, node + 2u);
            put16(game, record, 0xFFFFu);
            const Ptr<u16> tail_record = static_cast<u32>(tail) * 4u + word(game, locals + 0x12Cu);
            put16(game, record + 2u, 0u);
            put16(game, node + 2u, index);
            if (tail < 0) {
                put16(game, node + 4u, index);
                put16(game, node, index);
                continue;
            }
            *tail_record = index;
            if (i != tail + 1) {
                const s32 run_start = s16_at(game, node + 4u);
                put16(game, node + 4u, index);
                put16(game, static_cast<u32>(run_start) * 4u + word(game, locals + 0x12Cu) + 2u, static_cast<u32>(tail - run_start + 1));
            }
        }
    }
    s32 shortest = 0;
    while (shortest != 17 && s16_at(game, locals + static_cast<u32>(shortest) * 16u + 4u) < 0) ++shortest;
    const s32 root = shortest < root_bits ? root_bits : shortest;
    const Ptr<Object_08B24DF8_root_node> root_node = locals + static_cast<u32>(root) * 16u;
    // The entries used stay in frame memory, as `shortest` does: a root node of 17 bits or more overlaps them.
    const Ptr<Object_08B24DF8_used> used = locals + 0x11Cu;
    put(game, locals + 0x120u, static_cast<u32>(shortest));
    const u32 first_total = (1u << (root & 31)) + 1u;
    const bool too_small = word(game, locals + 0x124u) < first_total;
    used->f0 = first_total;
    table->entries[0u].f0 = 1u;
    root_node->f8 = 1u << ((root - 1) & 31);
    root_node->fC = 1u << (root & 31);
    table->entries[0u].f2 = static_cast<u32>(root);
    table->entries[0u].f3 = 0u;
    root_node->f6 = 1u;
    root_node->fA = 0u;
    if (too_small) {
        return 0xFFFFFFFFu;
    }
    shortest = s32_at(game, locals + 0x120u);
    s32 filled = shortest;
    if (shortest < 17) {
        put(game, locals + 0x110u, static_cast<u32>(root - shortest));
        s32 current = root;  // the node of the table being filled
        s32 base = 0, top_bit = 0, free_entries = 0;
        u32 code = 0u;
        for (s32 length = shortest; length != 17; ++length, put(game, locals + 0x110u, word(game, locals + 0x110u) - 1u)) {
            const u32 node = locals + static_cast<u32>(length) * 16u;
            const s32 run_start = s16_at(game, node + 4u);
            const s32 tail = s16_at(game, node + 2u);
            if (run_start < 0) continue;
            s32 parent_index = length;
            u32 shift = 0u;
            if (length < root) {
                shift = word(game, locals + 0x110u);
                parent_index = root;
            }
            const Ptr<Object_08B24DF8_parent> parent = locals + static_cast<u32>(parent_index) * 16u;
            put(game, locals + 0x118u, parent);
            put(game, locals + 0x114u, static_cast<u32>(parent->fE));
            const Ptr<Object_08B24DF8_run_record> run_record = static_cast<u32>(run_start) * 4u + word(game, locals + 0x12Cu);
            base = parent->f6;
            top_bit = parent->f8;
            code = static_cast<u32>(parent->fA);
            free_entries = parent->fC;
            s32 symbol = s16_at(game, node);
            run_record->f2 = static_cast<u32>(tail - run_start + 1);
            const s32 copies = signed_of(1u << (shift & 31u));
            u32 bits = static_cast<u32>(length) - word(game, locals + 0x114u);
            do {
                const Ptr<Object_08B24DF8_pair> values = word(game, locals + 0x128u);
                const s32 run = s16_at(game, static_cast<u32>(symbol) * 4u + word(game, locals + 0x12Cu) + 2u);
                Ptr<Object_08B24DF8_pair> pair = values + static_cast<u32>(symbol - split) * 4u;
                s32 done = 0;
                do {
                    if (free_entries == 0) {
                        // Open a sub-table for the codes of this length under the current table.
                        const Ptr<Object_08B24DF8_current_node> current_node = locals + static_cast<u32>(current) * 16u;
                        const s32 next_code = current_node->fA;
                        const s32 current_base = current_node->f6;
                        const Ptr<Object_08B24DF8_entry> link = address_of(table->entries[current_base + next_code]);
                        const u32 total = used->f0;
                        link->f0 = total;
                        const s32 sub_bits = length - current;
                        base = signed_of(total);
                        free_entries = signed_of(1u << (sub_bits & 31));
                        const u32 next_total = total + static_cast<u32>(free_entries);
                        const bool full = word(game, locals + 0x124u) < next_total;
                        top_bit = signed_of(1u << ((sub_bits - 1) & 31));
                        used->f0 = next_total;
                        link->f3 = 0u;
                        link->f2 = static_cast<u32>(sub_bits);
                        if (full) {
                            return 0xFFFFFFFFu;
                        }
                        put(game, locals + 0x114u, static_cast<u32>(current));
                        bits = static_cast<u32>(sub_bits);
                        current = length;
                        code = 0u;
                    }
                    u32 value = static_cast<u32>(symbol);
                    u32 op = 0u;
                    if (symbol >= split) {
                        const u32 stored_op = pair->f0;
                        value = pair->f2;
                        op = ~stored_op;
                    }
                    if (copies > 0) {
                        for (s32 i = 0; i != copies; ++i) {
                            const Ptr<Object_08B24DF8_entry> entry = address_of(table->entries[static_cast<u32>(base) + code]);
                            entry->f3 = bits;
                            entry->f0 = value;
                            entry->f2 = op;
                            code = next_reversed_zr463(code, top_bit);
                        }
                    }
                    free_entries = signed_of(static_cast<u32>(free_entries) - static_cast<u32>(copies));
                    if (free_entries == 0) {
                        // The table is full: step back to the nearest one that still has room.
                        s32 level = length;
                        u32 left_field = node - 4u;
                        for (;;) {
                            --level;
                            if (level < root) break;
                            const s32 left = Ptr<Object_08B24DF8_left_field>(left_field)->f0 - 1;
                            if (left != -1) {
                                const s32 bit = s16_at(game, left_field - 4u);
                                const s32 next_code = s16_at(game, left_field - 2u);
                                Ptr<Object_08B24DF8_left_field>(left_field)->f0 = static_cast<u32>(left);
                                put16(game, left_field - 2u, next_reversed_zr463(static_cast<u32>(next_code), bit));
                                if (left != 0) break;
                            }
                            left_field -= 0x10u;
                        }
                        current = level;
                    }
                    ++done;
                    ++symbol;
                    ++pair;
                } while (done != run);
                symbol = s16_at(game, static_cast<u32>(symbol) * 4u + word(game, locals + 0x12Cu) - 4u);
            } while (symbol >= 0);
            filled = length;
            const Ptr<Object_08B24DF8_written> written = word(game, locals + 0x118u);
            written->fE = word(game, locals + 0x114u);
            written->f6 = static_cast<u32>(base);
            written->f8 = static_cast<u32>(top_bit);
            written->fA = code;
            written->fC = static_cast<u32>(free_entries);
        }
        shortest = s32_at(game, locals + 0x120u);
        if (filled < shortest) {
            return used->f0;
        }
    }
    // Mark the entries no code reached as invalid.
    s32 level = shortest;
    do {
        const u32 node = locals + static_cast<u32>(level) * 16u;
        const s32 left = s16_at(game, node + 0xCu);
        const s32 base = s16_at(game, node + 6u);
        const s32 top_bit = s16_at(game, node + 8u);
        u32 code = static_cast<u32>(s16_at(game, node + 0xAu));
        for (s32 i = 0; i != left; ++i) {
            const Ptr<Object_08B24DF8_entry> entry = address_of(table->entries[code + static_cast<u32>(base)]);
            entry->f3 = 0u;
            entry->f0 = 0xFFFFu;
            entry->f2 = 0u;
            code = next_reversed_zr463(code, top_bit);
        }
        ++level;
    } while (filled >= level);
    return used->f0;
}

} // namespace gt::game
