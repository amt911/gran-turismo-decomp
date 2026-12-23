// Structured rewrites of functions from 08C5F1C8 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Formats one field (a1 = {sink, byte}, a2 = locale holder, t0 = value, t1 / t2 = format letter and modifier) into a scratch
// buffer and writes it to the sink. Returns the sink in v0 and, in v1, the word holding the failed flag.
void func_08C5F1C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    const u32 value = argument(ctx, 4);
    const u32 letter = static_cast<u32>(static_cast<s8>(argument(ctx, 5)));
    const u32 modifier = static_cast<u32>(static_cast<s8>(argument(ctx, 6)));
    GuestFrame frame(ctx, 0x160u);
    const u32 format = frame.at(0u);
    const u32 sink = word(rt, output);
    const u32 failed_before = u8_at(rt, output + 4u);
    const u32 facet = call(rt, ctx, 0x08B64C80u, {holder + 0x6Cu});
    const u32 index = call(rt, ctx, 0x08B5C2B0u, {0x08D77478u});
    const u32 container = word(rt, holder + 0x6Cu);
    const u32 count = word(rt, container + 8u);
    const u32 items = word(rt, container + 4u);
    const u32 element = index < count ? word(rt, items + index * 4u) : 0u;
    if (element == 0u) {
        call(rt, ctx, 0x08B5A9FCu, {index});  // throws: no such element
        return;
    }
    GuestFrame scratch(ctx, 0x90u);
    const u32 buffer = scratch.at(0u);
    if (s8_at(rt, facet + 0x1Cu) != 0) {
        put8(rt, format, u8_at(rt, facet + 0x42u));
    } else {
        build_code_table_450(rt, ctx, facet, frame.at(0xCu), frame.at(0x10Cu));
        put8(rt, format, call_virtual(rt, ctx, facet, 0x18u, {facet, 0x25u}));
    }
    if (modifier != 0u) {
        put8(rt, format + 3u, 0u);
        put8(rt, format + 1u, modifier);
        put8(rt, format + 2u, letter);
    } else {
        put8(rt, format + 2u, 0u);
        put8(rt, format + 1u, letter);
    }
    call(rt, ctx, 0x08B61010u, {element, buffer, 0x80u, format, value});
    const u32 length = call(rt, ctx, guest::strlen, {buffer});
    u32 failed = failed_before;
    if (failed_before == 0u) {
        const u32 written = call_virtual(rt, ctx, sink, 0x30u, {sink, buffer, length});
        if (length != written) failed = 1u;
    }
    put8(rt, frame.at(8u), failed);
    give_pair(ctx, sink, word(rt, frame.at(8u)));
}

// Writes a padded number: a0 = stream state, a1 = fill char, a2 = destination, a3 = digits, t0 = total width, t1 = digit
// count, t2 = adjust flag. With flags 0x20 the fill goes after the digits, else before; with 0x10 a sign or "0x" stays first.
void func_08C5F3E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 state = argument(ctx, 0);
    const u32 fill = static_cast<u32>(static_cast<s8>(argument(ctx, 1)));
    u32 destination = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    const u32 width = argument(ctx, 4);
    const u32 length = argument(ctx, 5);
    const u32 internal = argument(ctx, 6) & 0xFFu;
    const u32 padding = width - length;
    GuestFrame frame(ctx, 0x130u);
    const u32 adjust = word(rt, state + 0xCu) & 0xB0u;
    if (adjust == 0x20u) {
        call(rt, ctx, guest::memcpy, {destination, source, length});
        call(rt, ctx, guest::memset, {destination + length, fill, padding});
        return;
    }
    u32 prefix = 0u;  // characters of the source already written in front of the fill
    if (adjust == 0x10u && internal != 0u) {
        const u32 facet = call(rt, ctx, 0x08B64C80u, {state + 0x6Cu});
        // The narrow character `code` in the facet's encoding, building the table first.
        const auto convert = [&](u32 code) -> s32 {
            build_code_table_450(rt, ctx, facet, frame.at(0u), frame.at(0x100u));
            return static_cast<s8>(call_virtual(rt, ctx, facet, 0x18u, {facet, code}));
        };
        bool sign = false;
        const s32 minus = u8_at(rt, facet + 0x1Cu) != 0u ? s8_at(rt, facet + 0x4Au) : convert(0x2Du);
        if (minus == s8_at(rt, source)) {
            sign = true;
        } else {
            const s32 plus = u8_at(rt, facet + 0x1Cu) != 0u ? s8_at(rt, facet + 0x48u) : convert(0x2Bu);
            if (plus == s8_at(rt, source)) sign = true;
        }
        bool hexadecimal = false;
        const s32 zero = u8_at(rt, facet + 0x1Cu) != 0u ? s8_at(rt, facet + 0x4Du) : convert(0x30u);
        if (zero == s8_at(rt, source) && signed_of(length) >= 2) {
            const s32 lower = s8_at(rt, facet + 0x1Cu) != 0 ? s8_at(rt, facet + 0x95u) : convert(0x78u);
            if (lower == s8_at(rt, source + 1u)) {
                hexadecimal = true;
            } else {
                const s32 upper = s8_at(rt, facet + 0x1Cu) != 0 ? s8_at(rt, facet + 0x75u) : convert(0x58u);
                hexadecimal = upper == s8_at(rt, source + 1u);
            }
        }
        if (hexadecimal) {
            put8(rt, destination, u8_at(rt, source));
            put8(rt, destination + 1u, u8_at(rt, source + 1u));
            destination += 2u;
            prefix = 2u;
        } else if (sign) {
            put8(rt, destination, u8_at(rt, source));
            destination += 1u;
            prefix = 1u;
        }
    }
    call(rt, ctx, guest::memset, {destination, fill, padding});
    call(rt, ctx, guest::memcpy, {destination + padding, source + prefix, length - prefix});
}

// Calls 0x08C6E08C(a0, copy of the pair at a1, copy of the pair at a2).
void func_08C6EDBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const u32 second_low = word(rt, second);
    const u32 first_high = word(rt, first + 4u);
    const u32 first_low = word(rt, first);
    const u32 second_high = word(rt, second + 4u);
    put(rt, frame.at(0x14u), first_high);
    put(rt, frame.at(0x10u), first_low);
    put(rt, frame.at(0xCu), second_high);
    put(rt, frame.at(8u), second_low);
    give(ctx, first_high);
    call(rt, ctx, 0x08C6E08Cu, {object, frame.at(0x10u), frame.at(8u)});
}

// Forwards to 0x08B79618(a1, 1, a2, the word at a0+0x20).
void func_08C6F4CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 field_20 = word(rt, argument(ctx, 0) + 0x20u);
    tail_call(ctx, 0x08B79618u, {argument(ctx, 1), 1u, argument(ctx, 2), field_20});
}

// Calls 0x08B79698 on the word at a0+0x20 and keeps the result at a0+0x24.
void func_08C6F530(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, object + 0x24u, call(rt, ctx, 0x08B79698u, {word(rt, object + 0x20u)}));
}

// a0 = result, a1 = object, a2 = 8-word input: the object's virtual +0x10 turns a copy of the input into an 8-word block,
// which is copied to the result. Returns the result.
void func_08C6F564(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 input = argument(ctx, 2);
    const u32 extra = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    u32 block[8];
    for (u32 i = 0u; i < 8u; ++i) block[i] = word(rt, input + i * 4u);
    for (u32 i = 0u; i < 8u; ++i) put(rt, frame.at(i * 4u), block[i]);
    const u32 output = frame.at(0x20u);
    call_virtual(rt, ctx, object, 0x10u, {output, object, block[0], block[1], 0u, extra, block[4], block[5]});
    for (u32 i = 0u; i < 8u; ++i) block[i] = word(rt, output + i * 4u);
    for (u32 i = 0u; i < 8u; ++i) put(rt, record + i * 4u, block[i]);
    give(ctx, record);
}

// Flushes the stream at a0: when its buffer's virtual +0x18 returns -1 the stream is marked bad. Returns the stream.
void func_08C70238(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 buffer = word(rt, ios_of_450(rt, stream) + 0x78u);
    if (buffer != 0u) {
        if (call_virtual(rt, ctx, buffer, 0x18u, {buffer}) == 0xFFFFFFFFu) set_bad_450(rt, ctx, stream);
    }
    give(ctx, stream);
}

// Constructor: a0 = object with a member at +4, a1 = argument of the member's set-up (0x08C54A7C).
void func_08C708E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 member = object + 4u;
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B65660u, {member});
    put(rt, object + 4u, 0x08CDBDA8u);
    put8(rt, member + 0x74u, 0u);
    put(rt, object, 0x08CDBD94u);
    put(rt, member + 0x70u, 0u);
    put8(rt, member + 0x75u, 0u);
    put(rt, member + 0x78u, 0u);
    put(rt, member + 0x7Cu, 0u);
    put(rt, member + 0x80u, 0u);
    put(rt, member + 0x84u, 0u);
    give(ctx, 0x08CDBD94u);
    call(rt, ctx, 0x08C54A7Cu, {member, value});
}

// Gets a 64-bit value from 0x08B70F28(a0) and hands it to 0x08C717C8(a0, value).
void func_08C71A4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u64 value;
    {
        GuestFrame frame(ctx, 0x10u);
        value = call_wide(rt, ctx, 0x08B70F28u, {object});
    }
    tail_call(ctx, 0x08C717C8u, {object, 0u, static_cast<u32>(value), static_cast<u32>(value >> 32)});
}

} // namespace st_08C5F1C8
} // namespace gt::game

GT_DECOMP(0x08C5F1C8u, gt::game::st_08C5F1C8::func_08C5F1C8, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C5F3E4u, gt::game::st_08C5F1C8::func_08C5F3E4, gt::ReturnKind::Word);
GT_DECOMP(0x08C6EDBCu, gt::game::st_08C5F1C8::func_08C6EDBC, gt::ReturnKind::Word);
GT_DECOMP(0x08C6F4CCu, gt::game::st_08C5F1C8::func_08C6F4CC, gt::ReturnKind::Word);
GT_DECOMP(0x08C6F530u, gt::game::st_08C5F1C8::func_08C6F530, gt::ReturnKind::Word);
GT_DECOMP(0x08C6F564u, gt::game::st_08C5F1C8::func_08C6F564, gt::ReturnKind::Word);
GT_DECOMP(0x08C70238u, gt::game::st_08C5F1C8::func_08C70238, gt::ReturnKind::Word);
GT_DECOMP(0x08C708E8u, gt::game::st_08C5F1C8::func_08C708E8, gt::ReturnKind::Word);
GT_DECOMP(0x08C71A4Cu, gt::game::st_08C5F1C8::func_08C71A4C, gt::ReturnKind::Word);
