// Functions that share the helpers of this file.
#include "gt/globals/08C93.hpp"
#include "gt/types/08B2.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Feeds `count` bytes of the input into the compressor (at least one).
void copy_bytes(Game &game, u32 compressor, u32 input, s32 count) {
    s32 index = 0;
    do {
        const u32 value = u8_at(game, input + static_cast<u32>(index));
        ++index;
        insert_window_byte(game, compressor, value);
    } while (count != index);
}

// Emits the byte at `input` as a literal. Returns 1, or -1 when the output refused it.
u32 emit_literal(Game &game, u32 compressor, u32 input, u32 first) {
    if (append_halfword(game, compressor, first) == 0u) return 0xFFFFFFFFu;
    count_literal_symbol(game, compressor, u8_at(game, input));
    copy_bytes(game, compressor, input, 1);
    return 1u;
}

} // namespace

// One LZ77 step of `compressor` on `input` with `available` bytes: emits a literal or a length/distance pair.
// Returns the number of input bytes covered, or -1 when the output refused a push.
GT_FUNCTION(0x08B2811Cu, compress_lz77_step, Word, (Game &game, Ptr<Object_08B272A0> compressor, Ptr<u8> input, u32 available)) {
    GT_FRAME(0x20u);
    const u32 first = *input;
    if (signed_of(available) < 3) return emit_literal(game, compressor, input, first);
    const Ptr<Object_08B27F4C_1> heads = compressor->match_table;
    u32 budget = compressor->budget;
    s32 node = s16(heads->head_table[first]);
    if (node < 0) return emit_literal(game, compressor, input, first);
    const s32 limit = signed_of(available) < 0x102 ? signed_of(available) : 0x102;
    const u32 position = compressor->window_position;
    s32 best = 0;
    u32 best_node = 0xFFFFFFFFu;
    do {
        s32 distance = signed_of(position - static_cast<u32>(node));
        if (distance < 0) distance += 0x8000;
        const s32 length = distance + 1 < limit ? distance + 1 : limit;
        s32 remaining = length - 1;
        u32 index = (static_cast<u32>(node) + 1u) & 0x7FFFu;
        if (remaining != 0) {
            const Ptr<u8> ring = compressor->window_ring;
            u32 cursor = input + 1u;
            if (*Ptr<u8>{cursor} == ring[index]) {
                const u32 end = cursor + static_cast<u32>(remaining);
                do {
                    index = (index + 1u) & 0x7FFFu;
                    ++cursor;
                    --remaining;
                } while (cursor != end && u32(ring[index]) == *Ptr<u8>{cursor});
            }
        }
        s32 matched = length - remaining;
        if (remaining == 0) {
            // The whole candidate matched: the run may go on by repeating the input from its start.
            const u32 rest = static_cast<u32>(limit - length);
            const Ptr<u8> next = address_of(input[length]);
            if (rest != 0u && u32(*next) == first) {
                u32 extra = 1u;
                while (extra != rest && u32(next[extra]) == input[extra]) ++extra;
                matched += signed_of(extra);
            }
        }
        budget -= static_cast<u32>(matched);
        if (best < matched) {
            best = matched;
            best_node = static_cast<u32>(node);
            if (matched >= 0x102) break;
        }
        if (signed_of(budget) < 0) break;
        node = s16(compressor->node_table[node].index);
    } while (node >= 0);

    if (best < 3) return emit_literal(game, compressor, input, first);

    // The length symbol and its extra bits.
    const u32 length_class = u8_at(game, data_length_class_table + static_cast<u32>(best) - 3u);
    const u32 symbol = length_class + 0x101u;
    const u32 length_bits = table_lz77_length_codes[length_class];
    if (append_halfword(game, compressor, symbol) == 0u) return 0xFFFFFFFFu;
    count_literal_symbol(game, compressor, symbol);
    if (length_bits != 0u) {
        const u32 extra = ((1u << (length_bits & 31u)) - 1u) & (static_cast<u32>(best) - 3u);
        if (append_halfword(game, compressor, extra) == 0u) return 0xFFFFFFFFu;
    }

    // Binary search of the distance in the table of range starts, then the distance symbol and its extra bits.
    const u32 distance = ((u32(compressor->window_position) - best_node) & 0x7FFFu) + 1u;
    s32 low = 0;
    s32 high = 0x1E;
    s32 middle;
    while (true) {
        middle = static_cast<s8>((low + high) >> 1);
        const Ptr<Object_08B2811C_range> range = data_compression_ranges + static_cast<u32>(middle) * 2u;
        if (distance < u32(range->first_limit)) {
            high = middle;
        } else if (distance < u32(range->second_limit)) {
            break;
        } else {
            low = static_cast<s8>(middle + 1);
        }
    }
    const u32 distance_class = static_cast<u32>(middle) & 0xFFu;
    const u32 distance_bits = table_lz77_distance_codes[distance_class];
    if (append_halfword(game, compressor, distance_class) == 0u) return 0xFFFFFFFFu;
    count_distance_code(game, compressor, distance_class);
    if (distance_bits != 0u) {
        const u32 extra = ((1u << (distance_bits & 31u)) - 1u) & (distance - 1u);
        if (append_halfword(game, compressor, extra) == 0u) return 0xFFFFFFFFu;
    }
    copy_bytes(game, compressor, input, best);
    return static_cast<u32>(best);
}

} // namespace gt::game
