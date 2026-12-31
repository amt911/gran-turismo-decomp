// Functions that share the helpers of this file.
#include "gt/globals/08D77.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

u32 sign_byte(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<s8>(value))); }

// The byte at the read position of a stream (not consumed); past the buffer the stream's virtual 0x24 answers.
// What the original happens to hold in its second to fourth argument registers at the virtual calls of the streams.
struct Left {
    u32 second;
    u32 third;
    u32 fourth;
};

u32 peek_byte(Game &game, u32 stream, const Left &left) {
    const u32 cursor = word(game, stream + 8u);
    if (cursor < word(game, stream + 0xCu)) return u8_at(game, cursor);
    return call_virtual(game, stream, 0x24u, {stream, left.second, left.third, left.fourth}).v0;
}

// Consumes one byte of a stream; past the buffer the stream's virtual 0x28 does it.
void skip_byte(Game &game, u32 stream, const Left &left) {
    const u32 cursor = word(game, stream + 8u);
    if (cursor < word(game, stream + 0xCu)) {
        put(game, stream + 8u, cursor + 1u);
    } else {
        call_virtual(game, stream, 0x28u, {stream, left.second, left.third, left.fourth});
    }
}

struct NativeShape {
    u32 frame_size;    // the original's stack frame
    u32 first_table;   // descriptor offset of the name table given to the parser
    u32 second_table;  // descriptor offset of the table with the texts compared afterwards
    u32 count;         // words in both tables
    u32 output_word;   // word of `output` that receives the parser's index
};

// Parses one name from the input, then matches the rest of the input against the text that follows the name in the second
// table. Returns the input position (stream and peeked byte); sets bits 2 (end reached / not) and 4 (mismatch) of *flags.
u64 script_native(Game &game, const NativeShape &shape, u32 context, u32 input, u32 limit, u32 object, u32 flags, u32 output) {
    Frame frame(game, shape.frame_size);
    const u32 table = frame.at(0x1Cu);
    const u32 slot_output = frame.at(shape.frame_size - 0x4Cu);
    const u32 slot_value = frame.at(shape.frame_size - 0x40u);
    const u32 slot_other = frame.at(shape.frame_size - 0x3Cu);
    const u32 slot_length = frame.at(shape.frame_size - 0x48u);
    const u32 slot_cursor = frame.at(shape.frame_size - 0x50u);

    const u32 input_stream = word(game, input);
    const u32 limit_stream = word(game, limit);
    const u32 input_byte = word(game, input + 4u);
    u32 limit_byte = word(game, limit + 4u);

    put(game, slot_output, output);
    const u32 index = LocaleId_index_of(game, &g_time_format_facet);
    const u32 holder = word(game, object + 0x6Cu);
    const u32 entries = word(game, holder + 8u);
    put(game, slot_value, 0u);
    put(game, slot_other, 0u);
    u32 entry = 0u;
    if (index < entries) entry = word(game, word(game, holder + 4u) + index * 4u);
    if (entry == 0u) {
        const u32 status = static_cast<u32>(func_08B5A9FC(game));
        if (status == 0u) put(game, flags, word(game, flags) | 2u);
        put(game, slot_value, input_byte);
        put(game, slot_other, context);
        return pair(word(game, slot_value), word(game, slot_other));
    }

    get_entry_for_locale_id(game, object + 0x6Cu);
    const u32 descriptor = word(game, entry + 8u);
    for (u32 i = 0u; i < shape.count; ++i) put(game, table + 4u * i, word(game, descriptor + shape.first_table + 4u * i));
    put(game, frame.at(0x18u), input_byte);
    put(game, frame.at(0x14u), input_stream);
    put(game, frame.at(0x10u), limit_byte);
    put(game, frame.at(0x0Cu), limit_stream);
    const u64 parsed = match_input_name(game, context, frame.at(0x14u), frame.at(0x0Cu), frame.at(0u), table, shape.count, object, flags);
    u32 stream = static_cast<u32>(parsed);
    const u32 parsed_byte = static_cast<u32>(parsed >> 32);
    const u32 flags_now = word(game, flags);
    Left left{stream, flags_now, 0u};
    put(game, frame.at(shape.frame_size - 0x60u), stream);
    put(game, frame.at(shape.frame_size - 0x5Cu), parsed_byte);
    put(game, frame.at(0x14u), stream);
    put(game, frame.at(0x18u), parsed_byte);

    u32 byte = parsed_byte;          // the peeked byte of the input, -1: not read yet
    u32 end_stream = limit_stream;   // where the input stops
    u32 end_byte = limit_byte;
    if (flags_now == 0u) {
        u32 current = parsed_byte;
        if (stream == 0u) {
            current = 0xFFFFFFFFu;
        } else if (parsed_byte == 0xFFFFFFFFu) {
            current = peek_byte(game, stream, left);
            byte = current;
            if (current == 0xFFFFFFFFu) stream = 0u;
        }
        end_stream = 0u;
        u32 second = 0xFFFFFFFFu;
        if (limit_stream != 0u) {
            if (limit_byte == 0xFFFFFFFFu) {
                limit_byte = peek_byte(game, limit_stream, left);
                if (limit_byte != 0xFFFFFFFFu) end_stream = limit_stream;
            } else {
                end_stream = limit_stream;
            }
            if (end_stream != 0u) second = limit_byte;
        }
        end_byte = limit_byte;

        bool write_index = true;
        if ((current == 0xFFFFFFFFu) != (second == 0xFFFFFFFFu)) {
            const u32 selected_entry = table + 4u * word(game, frame.at(0u));
            const u32 length = gt_libc_strlen(game, word(game, selected_entry));
            const u32 walker = word(game, entry + 8u);
            for (u32 i = 0u; i < shape.count; ++i) put(game, table + 4u * i, word(game, walker + shape.second_table + 4u * i));
            const u32 text = word(game, selected_entry);
            const u32 terminator = static_cast<u32>(s8_at(game, text + length));
            u32 expected = 0xFFFFFFFFu;
            left.second = 0xFFFFFFFFu;
            if (stream != 0u) {
                if (byte == 0xFFFFFFFFu) {
                    byte = peek_byte(game, stream, left);
                    if (byte != 0xFFFFFFFFu) {
                        expected = sign_byte(byte);
                    } else {
                        stream = 0u;
                    }
                } else {
                    expected = sign_byte(byte);
                }
            }
            if (terminator == expected) {
                const u32 full_length = gt_libc_strlen(game, text);
                put(game, slot_length, full_length);
                u32 position = length;
                u32 next = byte;
                u32 other = limit_byte;
                if (length < full_length) {
                    put(game, slot_cursor, text + length);
                    for (;;) {
                        u32 previous = next;
                        if (stream == 0u) {
                            next = 0xFFFFFFFFu;
                        } else if (next == 0xFFFFFFFFu) {
                            next = peek_byte(game, stream, left);
                            previous = next;
                            if (next == 0xFFFFFFFFu) stream = 0u;
                        }
                        u32 probe = 0xFFFFFFFFu;
                        if (end_stream != 0u) {
                            if (other == 0xFFFFFFFFu) {
                                other = peek_byte(game, end_stream, left);
                                if (other == 0xFFFFFFFFu) end_stream = 0u;
                            }
                            probe = other;
                        }
                        if ((next == 0xFFFFFFFFu) == (probe == 0xFFFFFFFFu)) {
                            next = previous;
                            break;
                        }
                        const u32 text_byte = static_cast<u32>(s8_at(game, word(game, slot_cursor)));
                        next = previous;
                        u32 expect = 0xFFFFFFFFu;
                        if (stream != 0u) {
                            if (previous == 0xFFFFFFFFu) {
                                const u32 fetched = peek_byte(game, stream, left);
                                if (fetched != 0xFFFFFFFFu) {
                                    next = fetched;
                                    expect = sign_byte(fetched);
                                } else {
                                    stream = 0u;
                                }
                            } else {
                                expect = sign_byte(previous);
                            }
                        }
                        if (text_byte != expect) break;
                        if (stream != 0u) {
                            left.fourth = word(game, slot_cursor);
                            skip_byte(game, stream, left);
                            next = 0xFFFFFFFFu;
                        }
                        ++position;
                        const u32 cursor = word(game, slot_cursor) + 1u;
                        const u32 end = word(game, slot_length);
                        put(game, slot_cursor, cursor);
                        left.fourth = cursor;
                        if (end == position) break;
                    }
                }
                const u32 end = word(game, slot_length);
                const u32 state = word(game, flags);
                left.third = state;
                left.fourth = word(game, slot_output);
                byte = next;
                end_byte = other;
                if (end != position) {
                    left.third = state | 4u;
                    put(game, flags, left.third);
                    write_index = false;
                } else {
                    write_index = state == 0u;
                }
            } else {
                left.third = word(game, flags);
                left.fourth = word(game, slot_output);
                write_index = left.third == 0u;
            }
        } else {
            left.third = word(game, flags);
            left.fourth = word(game, slot_output);
            write_index = left.third == 0u;
        }
        if (write_index) {
            const u32 target = word(game, slot_output);
            put(game, target + 4u * shape.output_word, word(game, frame.at(0u)));
        }
    }

    u32 first = 0xFFFFFFFFu;
    if (stream != 0u) {
        if (byte == 0xFFFFFFFFu) {
            byte = peek_byte(game, stream, left);
            if (byte == 0xFFFFFFFFu) stream = 0u;
        }
        first = byte;
    }
    u32 last = 0xFFFFFFFFu;
    if (end_stream != 0u) last = end_byte != 0xFFFFFFFFu ? end_byte : peek_byte(game, end_stream, left);
    if ((first == 0xFFFFFFFFu) == (last == 0xFFFFFFFFu)) put(game, flags, word(game, flags) | 2u);
    put(game, slot_value, stream);
    put(game, slot_other, byte);
    return pair(word(game, slot_value), word(game, slot_other));
}

} // namespace

// Matches a name of the input (context, input pair, end pair) against the object's entry: 7 names, index to output[6].
GT_FUNCTION(0x08C5E4B0u, TimeGet_do_get_weekday, DoubleWord, (Game &game, u32 context, u32 input, u32 limit, Ptr<Object_08C5C4B4_6> object, u32 flags, u32 output)) {
    constexpr NativeShape shape{0xA0u, 0x48u, 0x2Cu, 7u, 6u};
    return script_native(game, shape, context, input, limit, object, flags, output);
}

// The same with 12 names, index to output[4].
GT_FUNCTION(0x08C5EB14u, TimeGet_do_get_monthname, DoubleWord, (Game &game, u32 context, u32 input, u32 limit, Ptr<Object_08C5C4B4_6> object, u32 flags, u32 output)) {
    constexpr NativeShape shape{0xB0u, 0x94u, 0x64u, 0xCu, 4u};
    return script_native(game, shape, context, input, limit, object, flags, output);
}

} // namespace gt::game
