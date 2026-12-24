// Structured rewrites of functions from 08C501E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C501E0 {

using namespace gt::game::structured;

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
    const u32 linear = count < limit ? count : count - span;
    const u32 size = linear - 1u;
    put(rt, frame.at(0x10u), object);
    put(rt, frame.at(0x14u), source);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(0xCu), 0u);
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
    give(ctx, table + bytes);
    call(rt, ctx, 0x08C4FD44u, {table, size, frame.at(2u), frame.at(1u)});
    put(rt, frame.at(8u), bytes + word(rt, frame.at(4u)));
    if (size != 0u) {
        // One entry per round, from the last entry down: 0x08B1EF70(source, rounds) gives the multiplier, the entry gets
        // the low halfword of multiplier * rounds as a float (rounded toward zero).
        u32 entry_offset = size * 2u - 2u;
        u32 rounds = linear;
        for (u32 index = 1u; index != size + 1u; ++index, entry_offset -= 2u) {
            const u32 entry = entry_offset + word(rt, frame.at(4u));
            const float multiplier = call_float(rt, ctx, 0x08B1EF70u, {word(rt, frame.at(0x14u))});
            const float product = psp_mul(multiplier, static_cast<float>(rounds));
            --rounds;
            put16(rt, entry, static_cast<u32>(gt::trunc_word(product)));
        }
    }
    if (linear < 2u) {
        give(ctx, 1u);
    } else {
        give(ctx, 0u);
        u32 offset = 0u;
        for (u32 index = 1u; index != linear; ++index, offset += 2u) {
            const u32 value = u16_at(rt, word(rt, frame.at(4u)) + offset);
            const u32 position = index < limit ? index : index + span;
            const u32 target = value < limit ? value : value + span;
            give(ctx, value + span);
            call(rt, ctx, visitor, {word(rt, frame.at(0x10u)), position, target});
        }
    }
    call(rt, ctx, 0x08C4FC40u, {word(rt, frame.at(4u)), word(rt, frame.at(8u)), frame.at(0u)});
    if (word(rt, frame.at(4u)) != 0u) call(rt, ctx, guest::free, {word(rt, frame.at(4u))});
}

// The signed byte setting a1 of the object a0, cached in the table at a0+0x7C (+0x11D); when it is 0 the table's virtual
// +0x20 is asked with the default a2 and an answer other than the default is cached.
void func_08C54DE4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 selector = static_cast<u32>(static_cast<s8>(argument(ctx, 1)));
    const u32 fallback = static_cast<u32>(static_cast<s8>(argument(ctx, 2)));
    const u32 table = word(rt, argument(ctx, 0) + 0x7Cu);
    if (table == 0u) {
        give(ctx, selector);
        call(rt, ctx, 0x08B5A9FCu, {table, argument(ctx, 1), fallback});
        // Should the raise come back, the code runs on into the next function.
        call(rt, ctx, 0x08C54E74u, {argument(ctx, 0), argument(ctx, 1)});
        return;
    }
    const u32 slot = table + (selector & 0xFFu);
    const s32 stored = s8_at(rt, slot + 0x11Du);
    if (stored != 0) {
        give(ctx, static_cast<u32>(stored));
        return;
    }
    const u32 answer = call_virtual(rt, ctx, table, 0x20u, {table, selector, fallback});
    if (answer != fallback) put8(rt, slot + 0x11Du, answer);
    give(ctx, static_cast<u32>(static_cast<s8>(answer)));
}

// (a0 = object, a1 = source stream; v0 = object): the object's words +0 and +4 become -1 and +8..+0x1C zero; unless bit 0 or 2
// is set at +0x14 of the source's sub-object, its stream at +0x78 (virtual +0x10) gives eight words for the object and sp.
void func_08C557CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    Saved saved(rt, ctx, frame, {{17u, 0x44u}, {16u, 0x40u}, {31u, 0x48u}});
    const u32 source_table = word(rt, source);
    for (u32 offset = 8u; offset <= 0x1Cu; offset += 4u) put(rt, object + offset, 0u);
    const u32 sub_offset = word(rt, source_table - 0xCu);
    put(rt, object + 4u, 0xFFFFFFFFu);
    const u32 sub = source + sub_offset;
    put(rt, object, 0xFFFFFFFFu);
    if ((word(rt, sub + 0x14u) & 5u) != 0u) {
        give(ctx, object);
        return;
    }
    const u32 stream = word(rt, sub + 0x78u);
    call_pointer(rt, ctx, word(rt, word(rt, stream) + 0x10u), {frame.at(0x20u), stream, 0u, 0u, 1u, 8u});
    u32 block[8];
    for (u32 index = 0u; index < 8u; ++index) block[index] = word(rt, frame.at(0x20u + 4u * index));
    for (u32 index = 0u; index < 8u; ++index) put(rt, object + 4u * index, block[index]);
    for (u32 index = 0u; index < 8u; ++index) put(rt, frame.at(4u * index), block[index]);
    give(ctx, object);
}

// (a0 = object, a1 = destination, a2 = limit): inside a sentry (0x08C55FDC), the object's source gives a count (end - begin, or
// virtual +0x1C when empty) and virtual +0x20 copies min(limit, count); -1 sets state bit 1. Returns the object's word +4.
void func_08C5693C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 limit = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    Saved saved(rt, ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {31u, 0x28u}});
    put(rt, frame.at(0x10u), limit);
    put(rt, object + 4u, 0u);
    call(rt, ctx, 0x08C55FDCu, {frame.at(0u), object, 1u});
    if (u8_at(rt, frame.at(0u)) != 0u) {
        const u32 base = object + word(rt, word(rt, object) - 0xCu);
        const u32 source = word(rt, base + 0x78u);
        const u32 end = word(rt, source + 0xCu);
        u32 available = end - word(rt, source + 8u);
        if (available == 0u) {
            available = call_pointer(rt, ctx, word(rt, word(rt, source) + 0x1Cu), {source, 0u, 0u});
        }
        put(rt, frame.at(4u), available);
        if (signed_of(available) > 0) {
            const u32 table = word(rt, object);
            const s32 wanted = s32_at(rt, frame.at(0x10u));
            const u32 now = object + word(rt, table - 0xCu);
            const u32 stream = word(rt, now + 0x78u);
            const u32 smaller = wanted < signed_of(available) ? frame.at(0x10u) : frame.at(4u);
            const u32 amount = word(rt, smaller);
            const u32 copied = call_pointer(rt, ctx, word(rt, word(rt, stream) + 0x20u),
                                            {stream, destination, amount, smaller});
            put(rt, object + 4u, copied);
        } else if (available == 0xFFFFFFFFu) {
            const u32 block = object + word(rt, word(rt, object) - 0xCu);
            call(rt, ctx, 0x08C54CFCu, {block, word(rt, block + 0x14u) | 2u, available});
        }
    }
    give(ctx, word(rt, object + 4u));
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
    u32 errors = 0u;
    if (parser == 0u) {
        // No parser: 0x08B5A9FC raises; what follows is the catch handler, which sets the badbit.
        give(ctx, base_offset);
        call(rt, ctx, 0x08B5A9FCu, {0u});
        call(rt, ctx, 0x08B62198u);
        const u32 ios = stream + word(rt, word(rt, stream) - 0xCu);
        const u32 bad = word(rt, ios + 0x14u) | 1u;
        const bool rethrow = (word(rt, ios + 0x10u) & 1u) != 0u;
        put(rt, ios + 0x14u, bad);
        if (rethrow) {
            call(rt, ctx, 0x08B6250Cu);
            const u32 exception = argument(ctx, 0);
            call(rt, ctx, 0x08B62260u);
            call(rt, ctx, 0x08B75710u, {exception});
            // Should the rethrow come back, the code runs on into the next function.
            call(rt, ctx, 0x08C585C4u, {argument(ctx, 0), argument(ctx, 1)});
            return;
        }
        call(rt, ctx, 0x08B62260u);
        errors = word(rt, frame.at(4u));
    } else {
        const u32 buffer = word(rt, base + 0x78u);
        const u32 parser_table = word(rt, parser);
        put(rt, frame.at(0x1Cu), buffer);
        put(rt, frame.at(0x18u), 0xFFFFFFFFu);
        put(rt, frame.at(0x20u), 0xFFFFFFFFu);
        put(rt, frame.at(0x14u), 0u);
        const u32 method = word(rt, parser_table + 0xCu);
        const GuestResult parsed = call_full(rt, ctx, method,
                                             {parser, frame.at(0x1Cu), frame.at(0x14u), base, frame.at(4u), frame.at(8u)});
        errors = word(rt, frame.at(4u));
        put(rt, frame.at(0xCu), parsed.v0);
        put(rt, frame.at(0x10u), parsed.v1);
        put(rt, frame.at(0x30u), parsed.v0);
        put(rt, frame.at(0x34u), parsed.v1);
        bool failed = (errors & 4u) != 0u;
        if (!failed) {
            const s32 value = s32_at(rt, frame.at(8u));
            failed = value < -0x8000 || value > 0x7FFF;
            if (!failed) put16(rt, destination, static_cast<u32>(value));
        }
        if (failed) {
            errors |= 4u;
            put(rt, frame.at(4u), errors);
        }
    }
    if (errors != 0u) {
        const u32 state_base = stream + word(rt, word(rt, stream) - 0xCu);
        call(rt, ctx, 0x08C54CFCu, {state_base, word(rt, state_base + 0x14u) | errors, errors});
    }
    give(ctx, stream);
}

// Calls virtual +0x1C of the object (a0) on a copy of the record at a1; a2, the signed byte a3, a4 and a5 go on, with the
// object's table and the record's first word after them.
void func_08C59D38(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 mode = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 3))));
    GuestFrame frame(ctx, 0x30u);
    const u32 table = word(rt, object);
    const u32 tag = u8_at(rt, record + 4u);
    const u32 value = word(rt, record);
    const u32 method = word(rt, table + 0x1Cu);
    put8(rt, frame.at(0xCu), tag);
    put(rt, frame.at(8u), value);
    give_pair(ctx, method, tag);  // what a method that leaves v0 / v1 alone gives back
    const GuestResult result = call_full(rt, ctx, method,
                                         {object, frame.at(8u), argument(ctx, 2), mode, argument(ctx, 4),
                                          argument(ctx, 5), table, value});
    put(rt, frame.at(0x14u), result.v1);
    const u32 low_byte = u8_at(rt, frame.at(0x14u));
    put8(rt, frame.at(4u), low_byte);
    give_pair(ctx, result.v0, word(rt, frame.at(4u)));
}

} // namespace st_08C501E0
} // namespace gt::game

GT_DECOMP(0x08C501E0u, gt::game::st_08C501E0::func_08C501E0, gt::ReturnKind::Word);
GT_DECOMP(0x08C54DE4u, gt::game::st_08C501E0::func_08C54DE4, gt::ReturnKind::Word);
GT_DECOMP(0x08C557CCu, gt::game::st_08C501E0::func_08C557CC, gt::ReturnKind::Word);
GT_DECOMP(0x08C5693Cu, gt::game::st_08C501E0::func_08C5693C, gt::ReturnKind::Word);
GT_DECOMP(0x08C58450u, gt::game::st_08C501E0::func_08C58450, gt::ReturnKind::Word);
GT_DECOMP(0x08C59D38u, gt::game::st_08C501E0::func_08C59D38, gt::ReturnKind::DoubleWord);
