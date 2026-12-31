// Functions that share the helpers of this file.
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/stream_failure.hpp"


namespace gt::game {

using namespace structured;

namespace {

// The number facet cached in `slot`; on the first use builds one from the stream's locale, installs it and reads the slot again.
u32 number_cache(Game &game, u32 ios, u32 slot, u32 index) {
    const u32 cache = word(game, slot);
    if (cache != 0u) return cache;
    const u32 locale_at = ios + 0x6Cu;
    const u32 built = static_cast<u32>(operator_new(game, 0x68u));
    put(game, built, methods_08CDBAD8);
    put(game, built + 4u, 0u);
    put(game, built + 8u, 0u);
    put(game, built + 0xCu, 0u);
    put8(game, built + 0x10u, 0u);
    put(game, built + 0x14u, 0u);
    put(game, built + 0x18u, 0u);
    put(game, built + 0x1Cu, 0u);
    put(game, built + 0x20u, 0u);
    put8(game, built + 0x24u, 0u);
    put8(game, built + 0x25u, 0u);
    put8(game, built + 0x64u, 0u);
    {
        const OnException unfinished([&] { delete_unfinished(game, built); });
        func_08C661C4(game, built, locale_at);
    }
    install_slot_entry(game, word(game, locale_at), built, index);
    return word(game, slot);
}

// Writes the base prefix (octal zero or hexadecimal 0x) before the digits, storing the new length and giving it in `length` (the
// digit count the original keeps in a register, which the last byte written can no longer change); returns the new start of the text.
u32 base_prefix(Game &game, u32 flags, bool nonzero, u32 literals, u32 text, u32 length_at, u32 &length) {
    length = word(game, length_at);
    if ((flags & 0x200u) == 0u || !nonzero) return text;
    if ((flags & 0x4Au) == 0x40u) {
        const u32 zero = u8_at(game, literals + 4u);
        text -= 1u;
        put8(game, text, zero);
        length += 1u;
        put(game, length_at, length);
        return text;
    }
    const u32 letter = u8_at(game, literals + bit_field(flags, 14, 1) + 2u);
    put8(game, text - 1u, letter);
    text -= 2u;
    const u32 zero = u8_at(game, literals + 4u);
    length += 2u;
    put(game, length_at, length);
    put8(game, text, zero);
    return text;
}

// Writes the text to the output iterator kept in the frame and returns the iterator {stream buffer, failed}.
u64 write_out(Game &game, u32 locals, u32 ios, u32 text, u32 length) {
    u32 failed = word(game, locals + 0x10u);  // tested before the width is cleared, read again after it
    put(game, ios + 8u, 0u);
    if (failed == 0u) {
        const u32 sink = word(game, locals + 0x14u);
        const u32 written = call_virtual(game, sink, 0x30u, {sink, text, length, 0u}).v0;
        failed = written != length ? 1u : word(game, locals + 0x10u);
    } else {
        failed = word(game, locals + 0x10u);
    }
    put8(game, locals + 8u, failed);
    const u32 stream = word(game, locals + 0x14u);
    const u32 state = word(game, locals + 8u);
    put(game, locals + 0x20u, stream);
    put(game, locals + 0x24u, state);
    const u32 result_stream = word(game, locals + 0x20u);
    return pair(result_stream, word(game, locals + 0x24u));
}

// num_put of a 64-bit integer: formats it with sign (if signed), base prefix, grouping and padding, writes it, returns the iterator.
u64 put_number(Game &game, u32 self, u32 iterator, u32 ios, u32 fill_byte, u32 low, u32 high, bool is_signed) {
    const u32 fill = static_cast<u32>(static_cast<s32>(static_cast<s8>(fill_byte)));
    Frame frame(game, 0x70u);
    // `at` follows the stack pointer, which moves below: the locals keep this address.
    const u32 locals = frame.at(0u);
    auto &[runtime, context] = game;
    const SavedAndReloaded saved(runtime, context, frame, {{16u, 0x40u}, {17u, 0x44u}, {18u, 0x48u}, {19u, 0x4Cu},
                                                         {20u, 0x50u}, {21u, 0x54u}, {22u, 0x58u}, {23u, 0x5Cu},
                                                         {30u, 0x60u}, {31u, 0x64u}});
    const u32 stream = word(game, iterator);
    const u32 stream_failed = u8_at(game, iterator + 4u);
    put(game, locals + 0x18u, self);
    put(game, locals + 0x1Cu, fill);
    put(game, locals + 0x14u, stream);
    put(game, locals + 0x10u, stream_failed);
    const u32 index = LocaleId_index_of(game, &g_number_format_facet);
    const u32 facets = word(game, word(game, ios + 0x6Cu) + 0xCu);
    put(game, locals + 0x20u, 0u);
    put(game, locals + 0x24u, 0u);
    const u32 cache = number_cache(game, ios, facets + index * 4u, index);

    const u32 flags = word(game, ios + 0xCu);
    Frame digits_room(game, 0x40u);
    const u32 buffer = digits_room.at(0u);
    const u32 literals = cache + 0x26u;
    const bool negative = is_signed && signed_of(high) < 0;
    u64 magnitude = pair(low, high);
    if (negative) magnitude = 0u - magnitude;
    // The second argument is the unused half of the register pair.
    u32 length = write_uint64_digits_backwards(game, buffer + 0x28u, buffer + 0x28u, static_cast<u32>(magnitude), static_cast<u32>(magnitude >> 32),
                               literals, flags);
    const u32 grouping_used = u8_at(game, cache + 0x10u);
    u32 text = buffer - length + 0x28u;
    put(game, locals, length);

    // The two buffers below are cut from the stack only when needed (a frame of 0 bytes leaves it where it is).
    Frame grouped_room(game, grouping_used != 0u ? (length * 2u + 0x20u) & ~15u : 0u);
    if (grouping_used != 0u) {
        const u32 grouped = grouped_room.at(0u) + 2u;
        const u32 separator = static_cast<u32>(s8_at(game, cache + 0x25u));
        const u32 grouping = word(game, cache + 8u);
        const u32 grouping_size = word(game, cache + 0xCu);
        group_digits_and_get_length(game, word(game, locals + 0x18u), grouping, grouping_size, separator, ios, grouped, text, locals);
        text = grouped;
    }

    s32 width = 0;
    bool width_read = false;
    const u32 base = flags & 0x4Au;
    const bool nonzero = (low | high) != 0u;
    if (base == 0x40u || base == 8u) {
        text = base_prefix(game, flags, nonzero, literals, text, locals, length);
    } else if (negative) {
        const u32 count = word(game, locals);
        const u32 minus = u8_at(game, literals);
        text -= 1u;
        put8(game, text, minus);
        length = count + 1u;
        put(game, locals, length);
    } else if (is_signed && nonzero && (flags & 0x800u) != 0u) {
        const u32 plus = u8_at(game, literals + 1u);
        text -= 1u;
        const u32 count = word(game, locals);
        put8(game, text, plus);
        width = s32_at(game, ios + 8u);  // on this path the width is read before the length is stored
        width_read = true;
        length = count + 1u;
        put(game, locals, length);
    } else {
        length = word(game, locals);
    }

    if (!width_read) width = s32_at(game, ios + 8u);
    Frame padded_room(game, signed_of(length) < width ? (static_cast<u32>(width) + 0x1Eu) & ~15u : 0u);
    if (signed_of(length) < width) {
        // Pads to the field width in a new stack buffer.
        const u32 padded = padded_room.at(0u);
        write_padded_number_set_length(game, word(game, locals + 0x18u), word(game, locals + 0x1Cu), static_cast<u32>(width), ios, padded, text,
                      locals);
        length = word(game, locals);
        text = padded;
    }
    return write_out(game, locals, ios, text, length);
}

} // namespace

// num_put of a signed 64-bit integer (low:high): self = locale facet, iterator = {stream buffer, failed}, ios, fill character.
GT_FUNCTION(0x08C677D4u, put_signed_long_long, DoubleWord, (Game &game, Ptr<Object_08C59E90> self, u32 iterator, Ptr<Object_08B659B4> ios, u32 fill, u32 low, u32 high)) {
    return put_number(game, self, iterator, ios, fill, low, high, true);
}

// num_put of an unsigned 64-bit integer (low:high): self = locale facet, iterator = {stream buffer, failed}, ios, fill character.
GT_FUNCTION(0x08C67BD8u, put_unsigned_long_long, DoubleWord, (Game &game, Ptr<Object_08C59E90> self, u32 iterator, Ptr<Object_08B659B4> ios, u32 fill, u32 low, u32 high)) {
    return put_number(game, self, iterator, ios, fill, low, high, false);
}

} // namespace gt::game
