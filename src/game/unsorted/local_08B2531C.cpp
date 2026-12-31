// Functions that share the helpers of this file.
#include "gt/types/08B2.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

struct Stream {
    Game &game;
    u32 self;
    u32 bits = 0;
    u32 input = 0;
    u32 input_end = 0;
    u32 window = 0;
    u32 output = 0;
    u32 output_end = 0;
    s32 count = 0;
    u32 position = 0;

    void load() {
        bits = word(game, self + 4u);
        input = word(game, self + 8u);
        input_end = word(game, self + 0xCu);
        window = word(game, self + 0x10u);
        output = word(game, self + 0x18u);
        output_end = word(game, self + 0x1Cu);
        count = s16_at(game, self + 0x20u);
        position = u16_at(game, self + 0x22u);
    }
    void call_table(u32 slot, bool refill) {
        put(game, self + 4u, bits);
        if (refill) {
            put(game, self + 0xCu, input_end);
            put(game, self + 0x18u, output);
            put(game, self + 0x1Cu, output_end);
            put16(game, self + 0x20u, static_cast<u32>(count));
            put16(game, self + 0x22u, position);
            put(game, self + 8u, input_end);
        } else {
            put(game, self + 8u, input);
            put(game, self + 0xCu, input_end);
            put(game, self + 0x1Cu, output_end);
            put16(game, self + 0x20u, static_cast<u32>(count));
            put16(game, self + 0x22u, position);
            put(game, self + 0x18u, output_end);
        }
        call_virtual(game, self, slot, {self});
        load();
    }
    void drop(u32 n) {
        count -= static_cast<s32>(n);
        bits >>= (n & 31u);
        if (count < 0) {
            count += 16;
            if (input == input_end) call_table(8u, true);
            bits |= u16_at(game, input) << (static_cast<u32>(count) & 31u);
            input += 2u;
        }
    }
    void flush_if_full() {
        if (output == output_end) call_table(0xCu, false);
    }
    void store_final() {
        put16(game, self + 0x22u, position);
        put(game, self + 4u, bits);
        put(game, self + 8u, input);
        put(game, self + 0xCu, input_end);
        put(game, self + 0x18u, output);
        put(game, self + 0x1Cu, output_end);
        put16(game, self + 0x20u, static_cast<u32>(count));
    }
};

} // namespace

// Decodes a compressed block from the stream at `self` using the two Huffman tables, writing literals and copies to the output.
GT_FUNCTION(0x08B2531Cu, inflate_huffman_block, Word, (Game &game, Ptr<Object_08B24DA4> self, Ptr<Object_08B24DF8> first_table, Ptr<Object_08B2531C_2> second_table)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    Stream stream{game, self};
    const s32 root_bits_1 = first_table->entries[0u].f2;
    const s32 root_bits_2 = second_table->root_bits;
    stream.load();
    const u32 mask_1 = (1u << (static_cast<u32>(root_bits_1) & 31u)) - 1u;
    const u32 mask_2 = (1u << (static_cast<u32>(root_bits_2) & 31u)) - 1u;
    local_0 = first_table + 4u;
    local_4 = mask_2;
    local_8 = static_cast<u32>(root_bits_2);
    local_C = static_cast<u32>(root_bits_1);
    u32 result = 0u;
    for (;;) {
        Ptr<Object_08B2531C_entry> entry = local_0 + ((stream.bits & mask_1) << 2);
        s32 e = entry->f2;
        u32 value = entry->f0;
        if (e > 0) {
            u32 previous = local_C;
            for (;;) {
                stream.drop(previous);
                const u32 sub_mask = (1u << (static_cast<u32>(e) & 31u)) - 1u;
                entry = first_table + (value << 2) + ((stream.bits & sub_mask) << 2);
                previous = static_cast<u32>(e);
                e = entry->f2;
                value = entry->f0;
                if (!(e > 0)) break;
            }
        }
        stream.drop(entry->drop_count);
        if (e == 0) {
            if (value < 0x100u) {
                const u32 literal = value & 0xFFu;
                put8(game, stream.output, literal);
                stream.output += 1u;
                if (stream.window != 0u) {
                    put8(game, stream.window + stream.position, literal);
                    stream.position = (stream.position + 1u) & 0x7FFFu;
                }
                stream.flush_if_full();
                continue;
            }
            if (value == 0x100u) {
                stream.store_final();
                result = 1u;
            }
            break;
        }
        const u32 extra_bits = ~static_cast<u32>(e);
        const u32 length = (((1u << (extra_bits & 31u)) - 1u) & stream.bits) + value;
        stream.drop(extra_bits);
        if (length == 0u) break;
        entry = address_of(second_table->entries[stream.bits & local_4]);
        e = entry->f2;
        value = entry->f0;
        if (e > 0) {
            u32 previous = local_8;
            for (;;) {
                stream.drop(previous);
                const u32 sub_mask = (1u << (static_cast<u32>(e) & 31u)) - 1u;
                entry = second_table + (value << 2) + ((stream.bits & sub_mask) << 2);
                previous = static_cast<u32>(e);
                e = entry->f2;
                value = entry->f0;
                if (!(e > 0)) break;
            }
        }
        stream.drop(entry->drop_count);
        if (e >= 0) break;
        const u32 distance_bits = ~static_cast<u32>(e);
        const u32 distance = (((1u << (distance_bits & 31u)) - 1u) & stream.bits) + value;
        stream.drop(distance_bits);
        if (stream.window != 0u) {
            Ptr<u8> source = stream.window + ((stream.position - distance) & 0x7FFFu);
            Ptr<Object_08B2531C_next_target> target = stream.window + stream.position;
            stream.position = (stream.position + length) & 0x7FFFu;
            const u32 wrap = stream.window + 0x8000u;
            const u32 stop = stream.window + stream.position;
            for (;;) {
                const u32 byte = *source;
                Ptr<u8> next_source = address_of(source[1u]);
                Ptr<Object_08B2531C_next_target> next_target = target + 1u;
                target->f0 = byte;
                put8(game, stream.output, byte);
                stream.output += 1u;
                if (next_target == wrap) next_target = stream.window;
                if (next_source == wrap) next_source = stream.window;
                stream.flush_if_full();
                source = next_source;
                target = next_target;
                if (target == stop) break;
            }
        } else {
            Ptr<u8> source = stream.output - distance;
            const u32 end = source + length;
            do {
                const u32 byte = *source;
                put8(game, stream.output, byte);
                stream.output += 1u;
                ++source;
                stream.flush_if_full();
            } while (source != end);
        }
    }
    return result;
}

} // namespace gt::game
