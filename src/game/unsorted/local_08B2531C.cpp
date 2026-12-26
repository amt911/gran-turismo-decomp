// Functions that share the helpers of this file.
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

struct Stream {
    Game &game;
    u32 self;
    u32 bits = 0, input = 0, input_end = 0, window = 0, output = 0, output_end = 0;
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
GT_FUNCTION(0x08B2531Cu, func_08B2531C, Word, (Game &game, u32 self, u32 first_table, u32 second_table)) {
    Frame frame(game, 0x40u);
    Stream stream{game, self};
    const s32 root_bits_1 = s8_at(game, first_table + 2u);
    const s32 root_bits_2 = s8_at(game, second_table + 2u);
    stream.load();
    const u32 mask_1 = (1u << (static_cast<u32>(root_bits_1) & 31u)) - 1u;
    const u32 mask_2 = (1u << (static_cast<u32>(root_bits_2) & 31u)) - 1u;
    put(game, frame.at(0x0u), first_table + 4u);
    put(game, frame.at(0x4u), mask_2);
    put(game, frame.at(0x8u), static_cast<u32>(root_bits_2));
    put(game, frame.at(0xCu), static_cast<u32>(root_bits_1));
    u32 result = 0u;
    for (;;) {
        u32 entry = word(game, frame.at(0x0u)) + ((stream.bits & mask_1) << 2);
        s32 e = s8_at(game, entry + 2u);
        u32 value = u16_at(game, entry);
        if (e > 0) {
            u32 previous = word(game, frame.at(0xCu));
            for (;;) {
                stream.drop(previous);
                const u32 sub_mask = (1u << (static_cast<u32>(e) & 31u)) - 1u;
                entry = first_table + (value << 2) + ((stream.bits & sub_mask) << 2);
                previous = static_cast<u32>(e);
                e = s8_at(game, entry + 2u);
                value = u16_at(game, entry);
                if (!(e > 0)) break;
            }
        }
        stream.drop(u8_at(game, entry + 3u));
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
        entry = second_table + 4u + ((stream.bits & word(game, frame.at(0x4u))) << 2);
        e = s8_at(game, entry + 2u);
        value = u16_at(game, entry);
        if (e > 0) {
            u32 previous = word(game, frame.at(0x8u));
            for (;;) {
                stream.drop(previous);
                const u32 sub_mask = (1u << (static_cast<u32>(e) & 31u)) - 1u;
                entry = second_table + (value << 2) + ((stream.bits & sub_mask) << 2);
                previous = static_cast<u32>(e);
                e = s8_at(game, entry + 2u);
                value = u16_at(game, entry);
                if (!(e > 0)) break;
            }
        }
        stream.drop(u8_at(game, entry + 3u));
        if (e >= 0) break;
        const u32 distance_bits = ~static_cast<u32>(e);
        const u32 distance = (((1u << (distance_bits & 31u)) - 1u) & stream.bits) + value;
        stream.drop(distance_bits);
        if (stream.window != 0u) {
            u32 source = stream.window + ((stream.position - distance) & 0x7FFFu);
            u32 target = stream.window + stream.position;
            stream.position = (stream.position + length) & 0x7FFFu;
            const u32 wrap = stream.window + 0x8000u;
            const u32 stop = stream.window + stream.position;
            for (;;) {
                const u32 byte = u8_at(game, source);
                u32 next_source = source + 1u;
                u32 next_target = target + 1u;
                put8(game, target, byte);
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
            u32 source = stream.output - distance;
            const u32 end = source + length;
            do {
                const u32 byte = u8_at(game, source);
                put8(game, stream.output, byte);
                stream.output += 1u;
                source += 1u;
                stream.flush_if_full();
            } while (source != end);
        }
    }
    return result;
}

} // namespace gt::game
