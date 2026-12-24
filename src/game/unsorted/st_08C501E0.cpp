// Structured rewrites of functions from 08C501E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C501E0 {

using namespace gt::game::structured;

namespace {

// Calls the method at `slot` of the object's vtable (a0) with a copy of the record (word + tag byte) at a1; a2, the
// signed byte a3, a4, a5 and a6 are passed on. v0 is the method's result; v1 is the byte the method left in v1.
static void call_record_method_r194(Runtime &rt, AllegrexContext &ctx, u32 slot) {
    const u32 object = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 mode = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 3))));
    GuestFrame frame(ctx, 0x30u);
    const u32 table = word(rt, object);
    const u32 tag = u8_at(rt, record + 4u);
    const u32 value = word(rt, record);
    const u32 method = word(rt, table + slot);
    put8(rt, frame.at(0xCu), tag);
    put(rt, frame.at(8u), value);
    give_pair(ctx, method, tag);  // what a method that leaves v0 / v1 alone gives back
    const GuestResult result = call_full(rt, ctx, method,
                                         {object, frame.at(8u), argument(ctx, 2), mode, argument(ctx, 4),
                                          argument(ctx, 5), argument(ctx, 6)});
    put(rt, frame.at(0x14u), result.v1);
    const u32 low_byte = u8_at(rt, frame.at(0x14u));
    put8(rt, frame.at(4u), low_byte);
    give_pair(ctx, result.v0, word(rt, frame.at(4u)));
}

// The current character of a stream buffer read at `position`: that byte while it is before the end, else virtual +0x24.
static u32 peek_stream_r194(Runtime &rt, AllegrexContext &ctx, u32 stream, u32 position) {
    if (position < word(rt, stream + 0xCu)) return u8_at(rt, position);
    return call_virtual(rt, ctx, stream, 0x24u, {stream});
}

} // namespace

// The table walk of 0x08C50034 over a ring: (object, count, source, visitor, bounds {limit, span}); index and table value at
// or past `limit` are moved up by `span` before visitor(object, position, target).
void func_08C501E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 visitor = argument(ctx, 3);
    const u32 bounds = argument(ctx, 4);
    GuestFrame frame(ctx, 0x50u);
    const u32 limit = word(rt, bounds);
    const u32 span = word(rt, bounds + 4u);
    const u32 linear_count = count < limit ? count : count - span;
    const u32 size = linear_count - 1u;
    put(rt, frame.at(0x10u), object);
    put(rt, frame.at(0x14u), source);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(8u), 0u);
    u32 bytes = 0u;
    u32 table = 0u;
    if (size != 0u) {
        bytes = size * 2u;
        table = call(rt, ctx, guest::malloc, {bytes});
    }
    put(rt, frame.at(0xCu), table + bytes);
    put(rt, frame.at(4u), table);
    put(rt, frame.at(8u), table);
    put16(rt, frame.at(2u), 0u);
    call(rt, ctx, 0x08C4FD44u, {table, size, frame.at(2u), frame.at(1u)});
    table = word(rt, frame.at(4u));
    put(rt, frame.at(8u), bytes + table);
    if (size != 0u) {
        // One entry per round, from the last entry down: 0x08B1EF70(source, rounds) gives the multiplier, the entry gets
        // the low halfword of multiplier * rounds as a float (rounded toward zero).
        u32 entry_offset = size * 2u - 2u;
        u32 rounds = size;
        for (u32 index = 1u; index != size + 1u; ++index, entry_offset -= 2u) {
            const u32 entry = entry_offset + table;
            const float multiplier = call_float(rt, ctx, 0x08B1EF70u, {source, rounds});
            const float product = psp_mul(multiplier, static_cast<float>(static_cast<s32>(rounds)));
            --rounds;
            put16(rt, entry, static_cast<u32>(gt::trunc_word(product)));
        }
    }
    const u32 linear = linear_count;
    if (linear < 2u) {
        give(ctx, 1u);
        call(rt, ctx, 0x08C4FC40u, {word(rt, frame.at(4u)), word(rt, frame.at(8u)), frame.at(0u)});
        if (word(rt, frame.at(4u)) != 0u) call(rt, ctx, guest::free, {word(rt, frame.at(4u))});
        return;
    }
    give(ctx, 0u);
    u32 entry = word(rt, frame.at(4u));
    for (u32 index = 1u; index != linear; ++index, entry += 2u) {
        const u32 value = u16_at(rt, entry);
        const u32 wrapped_index = index < limit ? index : index + span;
        const u32 wrapped_value = value < limit ? value : value + span;
        call(rt, ctx, visitor, {object, wrapped_index, wrapped_value});
    }
    call(rt, ctx, 0x08C4FC40u, {word(rt, frame.at(4u)), word(rt, frame.at(8u)), frame.at(0u)});
    if (word(rt, frame.at(4u)) != 0u) call(rt, ctx, guest::free, {word(rt, frame.at(4u))});
}

// Reads a signed 16-bit value from the stream in argument 0 into the halfword at argument 1, through the virtual at +0xC of
// the base's member at +0x84. Errors and out of range values go to the base's state bits. Returns the stream.
void func_08C58450(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    call(rt, ctx, 0x08C55FDCu, {frame.at(0u), stream, 0u});
    if (u8_at(rt, frame.at(0u)) == 0u) {
        give(ctx, stream);
        return;
    }
    const u32 stream_table = word(rt, stream);
    put(rt, frame.at(4u), 0u);
    const u32 base_offset = word(rt, stream_table - 0xCu);
    const u32 base = stream + base_offset;
    const u32 parser = word(rt, base + 0x84u);
    if (parser == 0u) {
        give(ctx, base_offset);
        call(rt, ctx, 0x08B5A9FCu, {0u});  // does not come back
        return;
    }
    const u32 buffer = word(rt, base + 0x78u);
    const u32 parser_table = word(rt, parser);
    put(rt, frame.at(0x1Cu), buffer);
    put(rt, frame.at(0x18u), 0xFFFFFFFFu);
    put(rt, frame.at(0x20u), 0xFFFFFFFFu);
    put(rt, frame.at(0x14u), 0u);
    const u32 method = word(rt, parser_table + 0xCu);
    const GuestResult parsed = call_full(rt, ctx, method,
                                         {parser, frame.at(0x1Cu), frame.at(0x14u), base, frame.at(4u), frame.at(8u)});
    put(rt, frame.at(0xCu), parsed.v0);
    put(rt, frame.at(0x10u), parsed.v1);
    put(rt, frame.at(0x30u), parsed.v0);
    put(rt, frame.at(0x34u), parsed.v1);
    u32 errors = word(rt, frame.at(4u));
    if ((errors & 4u) == 0u) {
        const s32 value = s32_at(rt, frame.at(8u));
        if (value < -0x8000 || value > 0x7FFF) {
            errors |= 4u;
        } else {
            put16(rt, destination, static_cast<u32>(value));
            if (errors == 0u) {
                give(ctx, stream);
                return;
            }
        }
    } else {
        errors |= 4u;
    }
    put(rt, frame.at(4u), errors);
    if (errors != 0u) {
        const u32 state_base = stream + word(rt, word(rt, stream) - 0xCu);
        call(rt, ctx, 0x08C54CFCu, {state_base, word(rt, state_base + 0x14u) | errors, errors});
    }
    give(ctx, stream);
}

// Calls virtual +0x1C of the object (a0) on a copy of the record at a1; a2, the signed byte a3, a4, a5 and a6 go on.
void func_08C59D38(Runtime &rt, AllegrexContext &ctx) {
    call_record_method_r194(rt, ctx, 0x1Cu);
}

// Calls virtual +0x20 of the object (a0) on a copy of the record at a1; a2, the signed byte a3, a4, a5 and a6 go on.
void func_08C59D8C(Runtime &rt, AllegrexContext &ctx) {
    call_record_method_r194(rt, ctx, 0x20u);
}

// Calls virtual +0x24 of the object (a0) on a copy of the record at a1; a2, the signed byte a3, a4, a5 and a6 go on.
void func_08C59DE0(Runtime &rt, AllegrexContext &ctx) {
    call_record_method_r194(rt, ctx, 0x24u);
}

// Parses from the stream range [*a1, *a2) with the facet of the locale in a3 (flags at t0, value at t1); returns the new
// position pair and sets flag 2 when "left is at its end" equals "right is at its end".
void func_08C61010(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 left_range = argument(ctx, 1);
    const u32 right_range = argument(ctx, 2);
    const u32 format = argument(ctx, 3);
    const u32 flags = argument(ctx, 4);
    const u32 extra_argument = argument(ctx, 5);
    GuestFrame frame(ctx, 0x70u);
    const Saved callers(rt, ctx, frame,
                        {{16u, 0x40u}, {17u, 0x44u}, {18u, 0x48u}, {19u, 0x4Cu}, {20u, 0x50u}, {21u, 0x54u},
                         {22u, 0x58u}, {23u, 0x5Cu}, {30u, 0x60u}, {31u, 0x64u}});
    put(rt, frame.at(0x30u), flags);
    const u32 left_stream = word(rt, left_range);
    const u32 right_stream = word(rt, right_range);
    const u32 left_position = word(rt, left_range + 4u);
    const u32 right_position = word(rt, right_range + 4u);
    const u32 id = call(rt, ctx, 0x08B5C2B0u, {0x08D77478u});
    const u32 facets = word(rt, format + 0x6Cu);
    const u32 count = word(rt, facets + 8u);
    const u32 entries = word(rt, facets + 4u);
    const u32 entry = id < count ? word(rt, entries + id * 4u) : 0u;

    // The values the "facet missing" path goes on with, should 0x08B5A9FC return.
    u32 stream = format;
    u32 current = self;
    u32 left_char = extra_argument;
    u32 right_char = right_position;
    if (entry == 0u) {
        give_pair(ctx, 0u, entries);
        call(rt, ctx, 0x08B5A9FCu, {id});
        right_char = peek_stream_r194(rt, ctx, right_stream, given_high(ctx));
    } else {
        const u32 facet = word(rt, entry + 8u);
        const u32 method = word(rt, facet + 0x10u);
        put(rt, frame.at(0x14u), left_position);
        put(rt, frame.at(0x10u), left_stream);
        put(rt, frame.at(0xCu), right_position);
        put(rt, frame.at(8u), right_stream);
        const GuestResult parsed = call_full(rt, ctx, 0x08C5FBACu,
                                             {self, frame.at(0x10u), frame.at(8u), format, word(rt, frame.at(0x30u)),
                                              extra_argument, method});
        stream = parsed.v0;
        current = parsed.v1;
        put(rt, frame.at(0x20u), parsed.v0);
        put(rt, frame.at(0x24u), parsed.v1);
        put(rt, frame.at(0x10u), parsed.v0);
        put(rt, frame.at(0x14u), parsed.v1);
        left_char = 0xFFFFFFFFu;
        if (stream != 0u) {
            left_char = current;
            if (current == 0xFFFFFFFFu) {
                left_char = peek_stream_r194(rt, ctx, stream, word(rt, stream + 8u));
                current = left_char;
                if (left_char == 0xFFFFFFFFu) {
                    current = 0xFFFFFFFFu;
                    stream = 0u;
                }
            }
        }
        if (right_stream == 0u) {
            right_char = 0xFFFFFFFFu;
        } else if (right_position == 0xFFFFFFFFu) {
            right_char = peek_stream_r194(rt, ctx, right_stream, word(rt, right_stream + 8u));
        }
    }

    if ((left_char == 0xFFFFFFFFu) == (right_char == 0xFFFFFFFFu)) put(rt, flags, word(rt, flags) | 2u);
    give_pair(ctx, stream, current);
}

} // namespace st_08C501E0
} // namespace gt::game

GT_DECOMP(0x08C501E0u, gt::game::st_08C501E0::func_08C501E0, gt::ReturnKind::Word);
GT_DECOMP(0x08C58450u, gt::game::st_08C501E0::func_08C58450, gt::ReturnKind::Word);
GT_DECOMP(0x08C59D38u, gt::game::st_08C501E0::func_08C59D38, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C59D8Cu, gt::game::st_08C501E0::func_08C59D8C, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C59DE0u, gt::game::st_08C501E0::func_08C59DE0, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C61010u, gt::game::st_08C501E0::func_08C61010, gt::ReturnKind::DoubleWord);
