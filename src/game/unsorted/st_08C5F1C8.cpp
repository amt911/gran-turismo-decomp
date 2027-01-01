// Structured rewrites of functions from 08C5F1C8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDB.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/08C6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/game/stream_failure.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C5F1C8 {

using namespace gt::game::structured;

namespace {

// The stream state object inside a stream: its offset is stored 0xC bytes before the vtable.
static u32 ios_of_450(Runtime &rt, u32 stream) { return stream + word(rt, word(rt, stream) - 0xCu); }

// 0x08C54CFC: the stream state gets bit 1 added to its current state.
static void set_bad_450(Runtime &rt, AllegrexContext &ctx, u32 stream) {
    const u32 ios = ios_of_450(rt, stream);
    call(rt, ctx, 0x08C54CFCu, {ios, word(rt, ios + 0x14u) | 1u});
}

// Builds the code table of `facet`: its virtual +0x1C converts the identity table written at `identity` into facet+0x1D.
// The flag at +0x1C becomes 1, or 2 when the converted table differs from the identity one.
static void build_code_table_450(Runtime &rt, AllegrexContext &ctx, u32 facet, u32 identity, u32 end_out) {
    for (u32 code = 0u; code != 0x100u; ++code) put8(rt, identity + code, code);
    const u32 table = facet + 0x1Du;
    call_virtual(rt, ctx, facet, 0x1Cu, {facet, identity, end_out, table});
    put8(rt, facet + 0x1Cu, 1u);
    if (call(rt, ctx, guest::memcmp, {identity, table, 0x100u}) != 0u) put8(rt, facet + 0x1Cu, 2u);
}

} // namespace

} // namespace st_08C5F1C8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C5F1C8;

// Writes a padded number: a0 = stream state, fill_byte = fill char, a2 = destination, a3 = digits, t0 = total width, t1 = digit
// count, t2 = adjust flag. With flags 0x20 the fill goes after the digits, else before; with 0x10 a sign or "0x" stays first.
GT_FUNCTION(0x08C5F3E4u, write_padded_number, Word, (Game &game, Ptr<Object_08B659B4> state, u32 fill_byte, Ptr<u8> destination, Ptr<u8> source, u32 width, u32 length, u32 internal_word)) {
    const u32 fill = static_cast<u32>(static_cast<s8>(fill_byte));
    const u32 internal = internal_word & 0xFFu;
    const u32 padding = width - length;
    GT_FRAME(0x130u);
    const u32 adjust = state->flags & 0xB0u;
    if (adjust == 0x20u) {
        gt_libc_memcpy(game, pointer_cast<Object_0880D054_2>(destination), source, length);
        return gt_libc_memset(game, address_of(destination[length]), fill, padding);
    }
    u32 prefix = 0u;  // characters of the source already written in front of the fill
    if (adjust == 0x10u && internal != 0u) {
        const Ptr<Object_08C5F3E4_facet> facet = get_entry_for_locale_id(game, address_of(state->locale));
        // The narrow character `code` in the facet's encoding, building the table first.
        const auto convert = [&](u32 code) -> s32 {
            build_code_table_450(game.rt, game.ctx, facet, frame.at(0u), frame.at(0x100u));
            return static_cast<s8>(call_virtual(game, facet, 0x18u, {facet, code}).v0);
        };
        bool sign = false;
        const s32 minus = facet->f1C != 0u ? s32(facet->minus_character) : convert(0x2Du);
        if (minus == s8(*source)) {
            sign = true;
        } else {
            const s32 plus = facet->f1C != 0u ? s32(facet->plus_character) : convert(0x2Bu);
            if (plus == s8(*source)) sign = true;
        }
        bool hexadecimal = false;
        const s32 zero = facet->f1C != 0u ? s32(facet->f4D) : convert(0x30u);
        if (zero == s8(*source) && signed_of(length) >= 2) {
            const s32 lower = s8(facet->f1C) != 0 ? s32(facet->lower_character) : convert(0x78u);
            if (lower == s8(source[1u])) {
                hexadecimal = true;
            } else {
                const s32 upper = s8(facet->f1C) != 0 ? s32(facet->upper_character) : convert(0x58u);
                hexadecimal = upper == s8(source[1u]);
            }
        }
        if (hexadecimal) {
            *destination = *source;
            destination[1u] = source[1u];
            destination += 2u;
            prefix = 2u;
        } else if (sign) {
            *destination = *source;
            ++destination;
            prefix = 1u;
        }
    }
    gt_libc_memset(game, destination, fill, padding);
    return gt_libc_memcpy(game, destination + padding, address_of(source[prefix]), length - prefix);
}

// Calls 0x08C6E08C with `object` and copies of the pairs at `first` and `second`.
GT_FUNCTION(0x08C6EDBCu, NumGet_do_get_unsigned_long_long, Word, (Game &game, Ptr<Object_08C59B3C> object, Ptr<Object_08C6EDBC_1> first, Ptr<Object_08C6EDBC_2> second, Ptr<Object_08C6E08C_3> host, u32 first_extra, u32 second_extra)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08C6E08C_2, second_copy, 8u);
    GT_LOCAL(Object_08C6E08C_1, first_copy, 0x10u);
    const u32 second_low = second->low_word;
    const u32 first_high = first->high_word;
    const u32 first_low = first->low_word;
    const u32 second_high = second->high_word;
    first_copy.first_high = first_high;
    first_copy.first_low = first_low;
    second_copy.second_high = second_high;
    second_copy.second_low = second_low;
    return static_cast<u32>(extract_unsigned_long_long(game, object, &first_copy, &second_copy, host, first_extra, second_extra));
}

// Forwards to 0x08B79618(data, 1, item_count, the word at owner+0x20).
GT_FUNCTION(0x08C6F4CCu, StdioSyncFilebuf_xsputn, Word, (Game &game, Ptr<Object_08C6F458> owner, u32 data, u32 item_count)) {
    const Ptr<Object_08B6197C_1> stream = owner->stream;
    return write_stream_blocks(game, data, 1u, item_count, stream);
}

// Calls 0x08B79698 on the word at a0+0x20 and keeps the result at a0+0x24.
GT_FUNCTION(0x08C6F530u, StdioSyncFilebuf_uflow, Word, (Game &game, Ptr<Object_08C6F458> object)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    object->current_char = (result = get_stream_char(game, object->stream));
    return result;
}

// a0 = result, a1 = object, a2 = 8-word input: the object's virtual +0x10 turns a copy of the input into an 8-word block,
// which is copied to the result. Returns the result.
GT_FUNCTION(0x08C6F564u, StdioSyncFilebuf_seekpos, Word, (Game &game, Ptr<Object_08C6F458> record, u32 object, Ptr<u32> input, u32 extra)) {
    GT_FRAME(0x50u);
    u32 block[8];
    for (u32 i = 0u; i < 8u; ++i) block[i] = input[i];
    for (u32 i = 0u; i < 8u; ++i) put(game, frame.at(i * 4u), block[i]);
    const u32 output = frame.at(0x20u);
    call_virtual(game, object, 0x10u, {output, object, block[0], block[1], 0u, extra, block[4], block[5]});
    for (u32 i = 0u; i < 8u; ++i) block[i] = word(game, output + i * 4u);
    for (u32 i = 0u; i < 8u; ++i) record->method_table[i] = block[i];
    return record;
}

// Flushes the stream at a0: when its buffer's virtual +0x18 returns -1 the stream is marked bad. Returns the stream.
GT_FUNCTION(0x08C70238u, flush_stream, Word, (Game &game, u32 stream)) {
    GT_FRAME(0x10u);
    const u32 buffer = word(game, ios_of_450(game, stream) + 0x78u);
    if (buffer != 0u) {
        return catching(game, [&]() -> u32 {
            if (call_virtual(game, buffer, 0x18u, {buffer}).v0 == 0xFFFFFFFFu) set_bad_450(game.rt, game.ctx, stream);
            return stream;
        }, [&](u32 exception) -> u32 {
            mark_stream(game, stream, exception);
            return stream;
        });
    }
    return stream;
}

// Constructor: a0 = object with a member at +4, a1 = argument of the member's set-up (0x08C54A7C).
GT_FUNCTION(0x08C708E8u, func_08C708E8, Word, (Game &game, Ptr<Object_08C6FF80> object, u32 value)) {
    const Ptr<Object_08B6534C> member = address_of(object->subobject);
    GT_FRAME(0x10u);
    IosBase_construct(game, member);
    object->subobject.method_table = methods_08CDBDA8;
    member->f74 = 0u;
    object->method_table = methods_08CDBD94;
    member->f70 = 0u;
    member->f75 = 0u;
    member->child = 0u;
    member->f7C = 0u;
    member->f80 = 0u;
    member->f84 = 0u;
    return Ios_init(game, pointer_cast<Object_08B658FC>(member), value);
}

// Gets a 64-bit value from 0x08B70F28(a0) and hands it to 0x08C717C8(a0, value).
GT_FUNCTION(0x08C71A4Cu, forward_float_as_double, Word, (Game &game, u32 object, float f0)) {
    u64 value;
    {
        GT_FRAME(0x10u);
        value = float_to_double(game, f0);
    }
    return write_double_to_stream(game, object, 0u, static_cast<u32>(value), static_cast<u32>(value >> 32));
}

} // namespace gt::game
