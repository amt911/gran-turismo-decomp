// Structured rewrites of functions from 08C5F1C8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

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

// Writes a padded number: a0 = stream state, a1 = fill char, a2 = destination, a3 = digits, t0 = total width, t1 = digit
// count, t2 = adjust flag. With flags 0x20 the fill goes after the digits, else before; with 0x10 a sign or "0x" stays first.
GT_FUNCTION(0x08C5F3E4u, func_08C5F3E4, Word, (Game &game, u32 state, u32 a1, u32 destination, u32 source, u32 width, u32 length, u32 a6)) {
    const u32 fill = static_cast<u32>(static_cast<s8>(a1));
    const u32 internal = a6 & 0xFFu;
    const u32 padding = width - length;
    Frame frame(game, 0x130u);
    const u32 adjust = word(game, state + 0xCu) & 0xB0u;
    if (adjust == 0x20u) {
        gt_libc_memcpy(game, destination, source, length);
        return gt_libc_memset(game, destination + length, fill, padding);
    }
    u32 prefix = 0u;  // characters of the source already written in front of the fill
    if (adjust == 0x10u && internal != 0u) {
        const u32 facet = func_08B64C80(game, state + 0x6Cu);
        // The narrow character `code` in the facet's encoding, building the table first.
        const auto convert = [&](u32 code) -> s32 {
            build_code_table_450(game.rt, game.ctx, facet, frame.at(0u), frame.at(0x100u));
            return static_cast<s8>(call_virtual(game, facet, 0x18u, {facet, code}).v0);
        };
        bool sign = false;
        const s32 minus = u8_at(game, facet + 0x1Cu) != 0u ? s8_at(game, facet + 0x4Au) : convert(0x2Du);
        if (minus == s8_at(game, source)) {
            sign = true;
        } else {
            const s32 plus = u8_at(game, facet + 0x1Cu) != 0u ? s8_at(game, facet + 0x48u) : convert(0x2Bu);
            if (plus == s8_at(game, source)) sign = true;
        }
        bool hexadecimal = false;
        const s32 zero = u8_at(game, facet + 0x1Cu) != 0u ? s8_at(game, facet + 0x4Du) : convert(0x30u);
        if (zero == s8_at(game, source) && signed_of(length) >= 2) {
            const s32 lower = s8_at(game, facet + 0x1Cu) != 0 ? s8_at(game, facet + 0x95u) : convert(0x78u);
            if (lower == s8_at(game, source + 1u)) {
                hexadecimal = true;
            } else {
                const s32 upper = s8_at(game, facet + 0x1Cu) != 0 ? s8_at(game, facet + 0x75u) : convert(0x58u);
                hexadecimal = upper == s8_at(game, source + 1u);
            }
        }
        if (hexadecimal) {
            put8(game, destination, u8_at(game, source));
            put8(game, destination + 1u, u8_at(game, source + 1u));
            destination += 2u;
            prefix = 2u;
        } else if (sign) {
            put8(game, destination, u8_at(game, source));
            destination += 1u;
            prefix = 1u;
        }
    }
    gt_libc_memset(game, destination, fill, padding);
    return gt_libc_memcpy(game, destination + padding, source + prefix, length - prefix);
}

// Calls 0x08C6E08C(a0, copy of the pair at a1, copy of the pair at a2).
GT_FUNCTION(0x08C6EDBCu, func_08C6EDBC, Word, (Game &game, u32 object, u32 first, u32 second, u32 a3, u32 a4, u32 a5)) {
    Frame frame(game, 0x40u);
    const u32 second_low = word(game, second);
    const u32 first_high = word(game, first + 4u);
    const u32 first_low = word(game, first);
    const u32 second_high = word(game, second + 4u);
    put(game, frame.at(0x14u), first_high);
    put(game, frame.at(0x10u), first_low);
    put(game, frame.at(0xCu), second_high);
    put(game, frame.at(8u), second_low);
    return static_cast<u32>(func_08C6E08C(game, object, frame.at(0x10u), frame.at(8u), a3, a4, a5));
}

// Forwards to 0x08B79618(a1, 1, a2, the word at a0+0x20).
GT_FUNCTION(0x08C6F4CCu, func_08C6F4CC, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 field_20 = word(game, a0 + 0x20u);
    return func_08B79618(game, a1, 1u, a2, field_20);
}

// Calls 0x08B79698 on the word at a0+0x20 and keeps the result at a0+0x24.
GT_FUNCTION(0x08C6F530u, func_08C6F530, Word, (Game &game, u32 object)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    put(game, object + 0x24u, (result = func_08B79698(game, word(game, object + 0x20u))));
    return result;
}

// a0 = result, a1 = object, a2 = 8-word input: the object's virtual +0x10 turns a copy of the input into an 8-word block,
// which is copied to the result. Returns the result.
GT_FUNCTION(0x08C6F564u, func_08C6F564, Word, (Game &game, u32 record, u32 object, u32 input, u32 extra)) {
    Frame frame(game, 0x50u);
    u32 block[8];
    for (u32 i = 0u; i < 8u; ++i) block[i] = word(game, input + i * 4u);
    for (u32 i = 0u; i < 8u; ++i) put(game, frame.at(i * 4u), block[i]);
    const u32 output = frame.at(0x20u);
    call_virtual(game, object, 0x10u, {output, object, block[0], block[1], 0u, extra, block[4], block[5]});
    for (u32 i = 0u; i < 8u; ++i) block[i] = word(game, output + i * 4u);
    for (u32 i = 0u; i < 8u; ++i) put(game, record + i * 4u, block[i]);
    return record;
}

// Flushes the stream at a0: when its buffer's virtual +0x18 returns -1 the stream is marked bad. Returns the stream.
GT_FUNCTION(0x08C70238u, func_08C70238, Word, (Game &game, u32 stream)) {
    Frame frame(game, 0x10u);
    const u32 buffer = word(game, ios_of_450(game, stream) + 0x78u);
    if (buffer != 0u) {
        if (call_virtual(game, buffer, 0x18u, {buffer}).v0 == 0xFFFFFFFFu) set_bad_450(game.rt, game.ctx, stream);
    }
    return stream;
}

// Constructor: a0 = object with a member at +4, a1 = argument of the member's set-up (0x08C54A7C).
GT_FUNCTION(0x08C708E8u, func_08C708E8, Word, (Game &game, u32 object, u32 value)) {
    const u32 member = object + 4u;
    Frame frame(game, 0x10u);
    func_08B65660(game, member);
    put(game, object + 4u, 0x08CDBDA8u);
    put8(game, member + 0x74u, 0u);
    put(game, object, 0x08CDBD94u);
    put(game, member + 0x70u, 0u);
    put8(game, member + 0x75u, 0u);
    put(game, member + 0x78u, 0u);
    put(game, member + 0x7Cu, 0u);
    put(game, member + 0x80u, 0u);
    put(game, member + 0x84u, 0u);
    return func_08C54A7C(game, member, value);
}

// Gets a 64-bit value from 0x08B70F28(a0) and hands it to 0x08C717C8(a0, value).
GT_FUNCTION(0x08C71A4Cu, func_08C71A4C, Word, (Game &game, u32 object, float f0)) {
    u64 value;
    {
        Frame frame(game, 0x10u);
        value = func_08B70F28(game, f0);
    }
    return func_08C717C8(game, object, 0u, static_cast<u32>(value), static_cast<u32>(value >> 32));
}

} // namespace gt::game
