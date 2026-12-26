// Functions that share the helpers of this file.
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
        func_08B272D4(game, compressor, value);
    } while (count != index);
}

// Emits the byte at `input` as a literal. Returns 1, or -1 when the output refused it.
u32 emit_literal(Game &game, u32 compressor, u32 input, u32 first) {
    if (func_08B273A0(game, compressor, first) == 0u) return 0xFFFFFFFFu;
    func_08B2740C(game, compressor, u8_at(game, input));
    copy_bytes(game, compressor, input, 1);
    return 1u;
}

} // namespace

// One LZ77 step of `compressor` on `input` with `available` bytes: emits a literal or a length/distance pair.
// Returns the number of input bytes covered, or -1 when the output refused a push.
GT_FUNCTION(0x08B2811Cu, func_08B2811C, Word, (Game &game, u32 compressor, u32 input, u32 available)) {
    Frame frame(game, 0x20u);
    const u32 first = u8_at(game, input);
    if (signed_of(available) < 3) return emit_literal(game, compressor, input, first);
    const u32 heads = word(game, compressor + 0x14u);
    u32 budget = word(game, compressor + 0x30u);
    s32 node = s16_at(game, heads + first * 2u);
    if (node < 0) return emit_literal(game, compressor, input, first);
    const s32 limit = signed_of(available) < 0x102 ? signed_of(available) : 0x102;
    const u32 position = u16_at(game, compressor + 0x1Cu);
    s32 best = 0;
    u32 best_node = 0xFFFFFFFFu;
    do {
        s32 distance = signed_of(position - static_cast<u32>(node));
        if (distance < 0) distance += 0x8000;
        const s32 length = distance + 1 < limit ? distance + 1 : limit;
        s32 remaining = length - 1;
        u32 index = (static_cast<u32>(node) + 1u) & 0x7FFFu;
        if (remaining != 0) {
            const u32 ring = word(game, compressor + 0x10u);
            u32 cursor = input + 1u;
            if (u8_at(game, cursor) == u8_at(game, ring + index)) {
                const u32 end = cursor + static_cast<u32>(remaining);
                do {
                    index = (index + 1u) & 0x7FFFu;
                    ++cursor;
                    --remaining;
                } while (cursor != end && u8_at(game, ring + index) == u8_at(game, cursor));
            }
        }
        s32 matched = length - remaining;
        if (remaining == 0) {
            // The whole candidate matched: the run may go on by repeating the input from its start.
            const u32 rest = static_cast<u32>(limit - length);
            const u32 next = input + static_cast<u32>(length);
            if (rest != 0u && u8_at(game, next) == first) {
                u32 extra = 1u;
                while (extra != rest && u8_at(game, next + extra) == u8_at(game, input + extra)) ++extra;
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
        node = s16_at(game, word(game, compressor + 0x18u) + static_cast<u32>(node) * 4u);
    } while (node >= 0);

    if (best < 3) return emit_literal(game, compressor, input, first);

    // The length symbol and its extra bits.
    const u32 length_class = u8_at(game, 0x08C93800u + static_cast<u32>(best) - 3u);
    const u32 symbol = length_class + 0x101u;
    const u32 length_bits = u8_at(game, 0x08C937C0u + length_class);
    if (func_08B273A0(game, compressor, symbol) == 0u) return 0xFFFFFFFFu;
    func_08B2740C(game, compressor, symbol);
    if (length_bits != 0u) {
        const u32 extra = ((1u << (length_bits & 31u)) - 1u) & (static_cast<u32>(best) - 3u);
        if (func_08B273A0(game, compressor, extra) == 0u) return 0xFFFFFFFFu;
    }

    // Binary search of the distance in the table of range starts, then the distance symbol and its extra bits.
    const u32 distance = ((u16_at(game, compressor + 0x1Cu) - best_node) & 0x7FFFu) + 1u;
    s32 low = 0;
    s32 high = 0x1E;
    s32 middle;
    while (true) {
        middle = static_cast<s8>((low + high) >> 1);
        const u32 range = 0x08C93900u + static_cast<u32>(middle) * 2u;
        if (distance < u16_at(game, range)) {
            high = middle;
        } else if (distance < u16_at(game, range + 2u)) {
            break;
        } else {
            low = static_cast<s8>(middle + 1);
        }
    }
    const u32 distance_class = static_cast<u32>(middle) & 0xFFu;
    const u32 distance_bits = u8_at(game, 0x08C937E0u + distance_class);
    if (func_08B273A0(game, compressor, distance_class) == 0u) return 0xFFFFFFFFu;
    func_08B27428(game, compressor, distance_class);
    if (distance_bits != 0u) {
        const u32 extra = ((1u << (distance_bits & 31u)) - 1u) & (distance - 1u);
        if (func_08B273A0(game, compressor, extra) == 0u) return 0xFFFFFFFFu;
    }
    copy_bytes(game, compressor, input, best);
    return static_cast<u32>(best);
}

} // namespace gt::game
