// Structured rewrites of functions from 08B24DF8 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Builds a multi-level Huffman decoding table at `table` from the `count` code lengths at `symbols`: `limit` entries at most,
// `root_bits` bits in the first level; symbols from `split` on take op and value from the pairs at `extra`. Returns the entries used, or -1.
void func_08B24DF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const u32 limit = argument(ctx, 1);
    const u32 symbols = argument(ctx, 2);
    const s32 count = signed_of(argument(ctx, 3));
    const s32 root_bits = signed_of(argument(ctx, 4));
    const u32 extra = argument(ctx, 5);
    s32 split = signed_of(argument(ctx, 6));
    GuestFrame frame(ctx, 0x170u);
    Saved saved(rt, ctx, frame, {{16, 0x140}, {17, 0x144}, {18, 0x148}, {19, 0x14C},
                                 {20, 0x150}, {21, 0x154}, {22, 0x158}, {23, 0x15C}, {30, 0x160}});
    put(rt, frame.at(0x128u), extra);
    put(rt, frame.at(0x124u), limit);
    if (extra == 0u) split = 0x7FFFFFFF;
    // One 16-byte node per code length: list head +0, list tail +2, start of the last run +4, and for a table its base +6,
    // top code bit +8, next code +0xA, free entries +0xC and parent +0xE.
    for (u32 node = frame.at(0u); node != frame.at(0x110u); node += 0x10u) {
        put16(rt, node, 0xFFFFu);
        put16(rt, node + 2u, 0xFFFFu);
        put16(rt, node + 4u, 0xFFFFu);
        put16(rt, node + 6u, 0u);
        put16(rt, node + 8u, 0u);
        put16(rt, node + 0xAu, 0u);
        put16(rt, node + 0xCu, 0u);
        put16(rt, node + 0xEu, 0u);
    }
    const u32 locals = frame.at(0u);  // frame.at follows sp, which the block below lowers
    // One record per symbol: the next symbol of the same length +0, the length of a run of consecutive ones +2.
    GuestFrame records(ctx, (static_cast<u32>(count) * 4u + 0x1Eu) & ~15u);
    put(rt, locals + 0x12Cu, records.at(0u));
    if (count > 0) {
        u32 record = records.at(0u);
        for (s32 i = 0; i != count; ++i, record += 4u) {
            const u32 length = u8_at(rt, symbols + static_cast<u32>(i));
            const u32 index = static_cast<u32>(static_cast<s16>(i));
            const u32 node = locals + length * 16u;
            if (length == 0u) continue;
            const s32 tail = s16_at(rt, node + 2u);
            put16(rt, record, 0xFFFFu);
            const u32 tail_record = static_cast<u32>(tail) * 4u + word(rt, locals + 0x12Cu);
            put16(rt, record + 2u, 0u);
            put16(rt, node + 2u, index);
            if (tail < 0) {
                put16(rt, node + 4u, index);
                put16(rt, node, index);
                continue;
            }
            put16(rt, tail_record, index);
            if (i != tail + 1) {
                const s32 run_start = s16_at(rt, node + 4u);
                put16(rt, node + 4u, index);
                put16(rt, static_cast<u32>(run_start) * 4u + word(rt, locals + 0x12Cu) + 2u,
                      static_cast<u32>(tail - run_start + 1));
            }
        }
    }
    s32 shortest = 0;
    while (shortest != 17 && s16_at(rt, locals + static_cast<u32>(shortest) * 16u + 4u) < 0) ++shortest;
    const s32 root = shortest < root_bits ? root_bits : shortest;
    const u32 root_node = locals + static_cast<u32>(root) * 16u;
    // The entries used stay in frame memory, as `shortest` does: a root node of 17 bits or more overlaps them.
    const u32 used = locals + 0x11Cu;
    put(rt, locals + 0x120u, static_cast<u32>(shortest));
    const u32 first_total = (1u << (root & 31)) + 1u;
    const bool too_small = word(rt, locals + 0x124u) < first_total;
    put(rt, used, first_total);
    put16(rt, table, 1u);
    put16(rt, root_node + 8u, 1u << ((root - 1) & 31));
    put16(rt, root_node + 0xCu, 1u << (root & 31));
    put8(rt, table + 2u, static_cast<u32>(root));
    put8(rt, table + 3u, 0u);
    put16(rt, root_node + 6u, 1u);
    put16(rt, root_node + 0xAu, 0u);
    if (too_small) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    shortest = s32_at(rt, locals + 0x120u);
    s32 filled = shortest;
    if (shortest < 17) {
        put(rt, locals + 0x110u, static_cast<u32>(root - shortest));
        s32 current = root;  // the node of the table being filled
        s32 base = 0, top_bit = 0, free_entries = 0;
        u32 code = 0u;
        for (s32 length = shortest; length != 17; ++length, put(rt, locals + 0x110u, word(rt, locals + 0x110u) - 1u)) {
            const u32 node = locals + static_cast<u32>(length) * 16u;
            const s32 run_start = s16_at(rt, node + 4u);
            const s32 tail = s16_at(rt, node + 2u);
            if (run_start < 0) continue;
            s32 parent_index = length;
            u32 shift = 0u;
            if (length < root) {
                shift = word(rt, locals + 0x110u);
                parent_index = root;
            }
            const u32 parent = locals + static_cast<u32>(parent_index) * 16u;
            put(rt, locals + 0x118u, parent);
            put(rt, locals + 0x114u, static_cast<u32>(s16_at(rt, parent + 0xEu)));
            const u32 run_record = static_cast<u32>(run_start) * 4u + word(rt, locals + 0x12Cu);
            base = s16_at(rt, parent + 6u);
            top_bit = s16_at(rt, parent + 8u);
            code = static_cast<u32>(s16_at(rt, parent + 0xAu));
            free_entries = s16_at(rt, parent + 0xCu);
            s32 symbol = s16_at(rt, node);
            put16(rt, run_record + 2u, static_cast<u32>(tail - run_start + 1));
            const s32 copies = signed_of(1u << (shift & 31u));
            u32 bits = static_cast<u32>(length) - word(rt, locals + 0x114u);
            do {
                const u32 values = word(rt, locals + 0x128u);
                const s32 run = s16_at(rt, static_cast<u32>(symbol) * 4u + word(rt, locals + 0x12Cu) + 2u);
                u32 pair = values + static_cast<u32>(symbol - split) * 4u;
                s32 done = 0;
                do {
                    if (free_entries == 0) {
                        // Open a sub-table for the codes of this length under the current table.
                        const u32 current_node = locals + static_cast<u32>(current) * 16u;
                        const s32 next_code = s16_at(rt, current_node + 0xAu);
                        const s32 current_base = s16_at(rt, current_node + 6u);
                        const u32 link = table + static_cast<u32>(current_base + next_code) * 4u;
                        const u32 total = word(rt, used);
                        put16(rt, link, total);
                        const s32 sub_bits = length - current;
                        base = signed_of(total);
                        free_entries = signed_of(1u << (sub_bits & 31));
                        const u32 next_total = total + static_cast<u32>(free_entries);
                        const bool full = word(rt, locals + 0x124u) < next_total;
                        top_bit = signed_of(1u << ((sub_bits - 1) & 31));
                        put(rt, used, next_total);
                        put8(rt, link + 3u, 0u);
                        put8(rt, link + 2u, static_cast<u32>(sub_bits));
                        if (full) {
                            give(ctx, 0xFFFFFFFFu);
                            return;
                        }
                        put(rt, locals + 0x114u, static_cast<u32>(current));
                        bits = static_cast<u32>(sub_bits);
                        current = length;
                        code = 0u;
                    }
                    u32 value = static_cast<u32>(symbol);
                    u32 op = 0u;
                    if (symbol >= split) {
                        const u32 stored_op = u16_at(rt, pair);
                        value = u16_at(rt, pair + 2u);
                        op = ~stored_op;
                    }
                    if (copies > 0) {
                        for (s32 i = 0; i != copies; ++i) {
                            const u32 entry = table + (static_cast<u32>(base) + code) * 4u;
                            put8(rt, entry + 3u, bits);
                            put16(rt, entry, value);
                            put8(rt, entry + 2u, op);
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
                            const s32 left = s16_at(rt, left_field) - 1;
                            if (left != -1) {
                                const s32 bit = s16_at(rt, left_field - 4u);
                                const s32 next_code = s16_at(rt, left_field - 2u);
                                put16(rt, left_field, static_cast<u32>(left));
                                put16(rt, left_field - 2u, next_reversed_zr463(static_cast<u32>(next_code), bit));
                                if (left != 0) break;
                            }
                            left_field -= 0x10u;
                        }
                        current = level;
                    }
                    ++done;
                    ++symbol;
                    pair += 4u;
                } while (done != run);
                symbol = s16_at(rt, static_cast<u32>(symbol) * 4u + word(rt, locals + 0x12Cu) - 4u);
            } while (symbol >= 0);
            filled = length;
            const u32 written = word(rt, locals + 0x118u);
            put16(rt, written + 0xEu, word(rt, locals + 0x114u));
            put16(rt, written + 6u, static_cast<u32>(base));
            put16(rt, written + 8u, static_cast<u32>(top_bit));
            put16(rt, written + 0xAu, code);
            put16(rt, written + 0xCu, static_cast<u32>(free_entries));
        }
        shortest = s32_at(rt, locals + 0x120u);
        if (filled < shortest) {
            give(ctx, word(rt, used));
            return;
        }
    }
    // Mark the entries no code reached as invalid.
    s32 level = shortest;
    do {
        const u32 node = locals + static_cast<u32>(level) * 16u;
        const s32 left = s16_at(rt, node + 0xCu);
        const s32 base = s16_at(rt, node + 6u);
        const s32 top_bit = s16_at(rt, node + 8u);
        u32 code = static_cast<u32>(s16_at(rt, node + 0xAu));
        for (s32 i = 0; i != left; ++i) {
            const u32 entry = table + (code + static_cast<u32>(base)) * 4u;
            put8(rt, entry + 3u, 0u);
            put16(rt, entry, 0xFFFFu);
            put8(rt, entry + 2u, 0u);
            code = next_reversed_zr463(code, top_bit);
        }
        ++level;
    } while (filled >= level);
    give(ctx, word(rt, used));
}

} // namespace st_08B24DF8
} // namespace gt::game

GT_DECOMP(0x08B24DF8u, gt::game::st_08B24DF8::func_08B24DF8, gt::ReturnKind::Word);
