// Structured rewrites of functions from 08C512F4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C512F4 {

using namespace gt::game::structured;

// Destroys a node list linked at +8: for each node its child list at +0xC (recursively), then the pointer it owns at +0x14, then the node.
// Arguments: the list's owner (only handed down the recursion) and the first node.
void func_08C512F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    u32 node = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    while (node != 0u) {
        call(rt, ctx, 0x08C512F4u, {owner, word(rt, node + 0xCu)});
        const u32 owned = word(rt, node + 0x14u);
        const u32 next = word(rt, node + 8u);
        give(ctx, owned);
        if (owned != 0u) call(rt, ctx, 0x08B61FC0u, {owned});
        call(rt, ctx, guest::free, {node});
        node = next;
    }
}

// Replaces the object's word at +0x78 with the second argument, runs 0x08C54CFC(object, 0) and returns the old word.
void func_08C54D44(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 previous = word(rt, object + 0x78u);
    put(rt, object + 0x78u, value);
    call(rt, ctx, 0x08C54CFCu, {object, 0u});
    give(ctx, previous);
}

// Constructs a stream object (argument 0) with its buffer part at +0xC: vtable words, the two virtual bases described by the
// table at 0x08CDB0E0, cleared fields; then 0x08C54A7C attaches argument 1 to the part.
void func_08C55284(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 part = object + 0xCu;
    call(rt, ctx, 0x08B65660u, {part, source});
    const u32 table = 0x08CDB0E0u;
    const u32 first_base_vtable = word(rt, table + 4u);
    const u32 second_base_vtable = word(rt, table + 0xCu);
    put8(rt, part + 0x74u, 0u);
    const u32 first_offset = word(rt, first_base_vtable - 0xCu);
    put(rt, object + 4u, 0u);
    const u32 second_offset = word(rt, second_base_vtable - 0xCu);
    const u32 first_value = word(rt, table + 8u);
    const u32 second_value = word(rt, table + 0x10u);
    put(rt, object + first_offset, first_value);
    put(rt, object + 8u + second_offset, second_value);
    put(rt, object, 0x08CDB10Cu);
    put(rt, object + 0xCu, 0x08CDB134u);
    put(rt, object + 8u, 0x08CDB120u);
    put(rt, part + 0x70u, 0u);
    put8(rt, part + 0x75u, 0u);
    put(rt, part + 0x78u, 0u);
    put(rt, part + 0x7Cu, 0u);
    put(rt, part + 0x80u, 0u);
    put(rt, part + 0x84u, 0u);
    give(ctx, 0x08CDB120u);
    call(rt, ctx, 0x08C54A7Cu, {part, source, second_value});
}

// Constructs a stream object (argument 0) with its buffer part at +8: vtable words and cleared fields, then 0x08C54A7C attaches
// argument 1 to the part.
void func_08C55C74(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 part = object + 8u;
    call(rt, ctx, 0x08B65660u, {part, source});
    put(rt, object + 8u, 0x08CDB188u);
    put8(rt, part + 0x74u, 0u);
    put(rt, object, 0x08CDB174u);
    put(rt, object + 4u, 0u);
    put(rt, part + 0x70u, 0u);
    put8(rt, part + 0x75u, 0u);
    put(rt, part + 0x78u, 0u);
    put(rt, part + 0x7Cu, 0u);
    put(rt, part + 0x80u, 0u);
    put(rt, part + 0x84u, 0u);
    give(ctx, 0x08CDB174u);
    call(rt, ctx, 0x08C54A7Cu, {part, source});
}

// Takes one byte back into the stream's buffer (argument 0 is the stream object; the buffer is at +0x78 of its virtual base).
// Sets state bit 1 when there is no buffer or the step back fails, and returns the object.
void func_08C566EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, object + 4u, 0u);
    call(rt, ctx, 0x08C55FDCu, {frame.at(0u), object, 1u});
    if (u8_at(rt, frame.at(0u)) != 0u) {
        const u32 base_offset = word(rt, word(rt, object) - 0xCu);
        const u32 buffer = word(rt, object + base_offset + 0x78u);
        bool failed = true;
        if (buffer != 0u) {
            const u32 start = word(rt, buffer + 4u);
            const u32 position = word(rt, buffer + 8u);
            u32 value;
            if (start < position) {
                put(rt, buffer + 8u, position - 1u);
                value = u8_at(rt, position - 1u);
            } else {
                value = call_virtual(rt, ctx, buffer, 0x2Cu, {buffer, 0xFFFFFFFFu});
            }
            failed = value == 0xFFFFFFFFu;
        }
        if (failed) {
            const u32 state = object + word(rt, word(rt, object) - 0xCu);
            call(rt, ctx, 0x08C54CFCu, {state, word(rt, state + 0x14u) | 1u});
        }
    }
    give(ctx, object);
}

// Peeks the next byte of the stream object (argument 0) without consuming it. Returns it, or -1; an end of the buffer
// (+0x78 of the virtual base) sets state bit 2.
void func_08C56B9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    u32 result = 0xFFFFFFFFu;
    put(rt, object + 4u, 0u);
    call(rt, ctx, 0x08C55FDCu, {frame.at(0u), object, 1u});
    if (u8_at(rt, frame.at(0u)) != 0u) {
        const u32 base_offset = word(rt, word(rt, object) - 0xCu);
        const u32 buffer = word(rt, object + base_offset + 0x78u);
        const u32 position = word(rt, buffer + 8u);
        if (position < word(rt, buffer + 0xCu)) {
            result = u8_at(rt, position);
        } else {
            result = call_virtual(rt, ctx, buffer, 0x24u, {buffer});
        }
        if (result == 0xFFFFFFFFu) {
            const u32 state = object + word(rt, word(rt, object) - 0xCu);
            call(rt, ctx, 0x08C54CFCu, {state, word(rt, state + 0x14u) | 2u});
        }
    }
    give(ctx, result);
}

// Reads and consumes the next byte of the stream object (argument 0). Returns it, or -1; marks +4 when a byte was read and
// otherwise reports state bits (2 = end of buffer, 4 = nothing read) through 0x08C54CFC.
void func_08C57470(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    u32 result = 0xFFFFFFFFu;
    put(rt, object + 4u, 0u);
    call(rt, ctx, 0x08C55FDCu, {frame.at(0u), object, 1u});
    u32 flags = 0u;
    if (u8_at(rt, frame.at(0u)) != 0u) {
        const u32 base_offset = word(rt, word(rt, object) - 0xCu);
        const u32 buffer = word(rt, object + base_offset + 0x78u);
        const u32 position = word(rt, buffer + 8u);
        if (position < word(rt, buffer + 0xCu)) {
            result = u8_at(rt, position);
            put(rt, buffer + 8u, position + 1u);
        } else {
            result = call_virtual(rt, ctx, buffer, 0x28u, {buffer});
        }
        if (result == 0xFFFFFFFFu) {
            flags = 2u;
        } else {
            put(rt, object + 4u, 1u);
        }
    }
    if (word(rt, object + 4u) == 0u) flags |= 4u;
    if (flags != 0u) {
        const u32 state = object + word(rt, word(rt, object) - 0xCu);
        call(rt, ctx, 0x08C54CFCu, {state, word(rt, state + 0x14u) | flags});
    }
    give(ctx, result);
}

// Copies the range [argument 1, argument 2) to argument 3 and returns the end of the source range.
void func_08C5889C(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 1);
    const u32 last = argument(ctx, 2);
    const u32 destination = argument(ctx, 3);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, guest::memcpy, {destination, first, last - first});
    give(ctx, last);
}

// Copies the range [argument 1, argument 2) to argument 4 and returns the end of the source range.
void func_08C588D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 1);
    const u32 last = argument(ctx, 2);
    const u32 destination = argument(ctx, 4);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, guest::memcpy, {destination, first, last - first});
    give(ctx, last);
}

// Copies the digits [argument 4, argument 5) to argument 0, inserting the separator byte (argument 1) between groups; argument 2
// points at the group sizes and argument 3 counts the sizes left to step through. Returns the end of the output.
void func_08C5942C(Runtime &rt, AllegrexContext &ctx) {
    u32 output = argument(ctx, 0);
    const s32 separator = static_cast<s8>(argument(ctx, 1));
    const u32 group = argument(ctx, 2);
    const u32 groups_left = argument(ctx, 3);
    u32 source = argument(ctx, 4);
    const u32 end = argument(ctx, 5);
    GuestFrame frame(ctx, 0x10u);
    const s32 size = s8_at(rt, group);
    if (size < signed_of(end - source) && size > 0) {
        const u32 step = groups_left != 1u ? 1u : 0u;
        const u32 head_end = call(rt, ctx, 0x08C5942Cu,
                                  {output, static_cast<u32>(separator), group + step, groups_left - step, source,
                                   end - static_cast<u32>(size)});
        output = head_end + 1u;
        const s32 tail_size = s8_at(rt, group);
        put8(rt, head_end, static_cast<u32>(separator));
        source = end - static_cast<u32>(tail_size);
    }
    do {
        put8(rt, output, u8_at(rt, source));
        ++source;
        ++output;
    } while (source != end);
    give(ctx, output);
}

// Writes a number's text to argument 5: the integer digits [argument 6, argument 4) grouped by 0x08C5942C (grouping = argument 1,
// count = argument 2, separator = argument 3), then the rest from argument 4. argument 7 points at the length, updated to the
// length written; argument 4 = 0 means there is no rest.
void func_08C5B9A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 grouping = argument(ctx, 1);
    const u32 grouping_count = argument(ctx, 2);
    const s32 separator = static_cast<s8>(argument(ctx, 3));
    const u32 rest = argument(ctx, 4);
    const u32 output = argument(ctx, 5);
    const u32 digits = argument(ctx, 6);
    const u32 length = argument(ctx, 7);
    GuestFrame frame(ctx, 0x20u);
    u32 integer_length = rest - digits;
    if (rest == 0u) integer_length = word(rt, length);
    const u32 grouped_end = call(rt, ctx, 0x08C5942Cu,
                                 {output, static_cast<u32>(separator), grouping, grouping_count, digits, integer_length + digits});
    u32 written = grouped_end - output;
    if (rest != 0u) {
        call(rt, ctx, guest::memcpy, {grouped_end, rest, word(rt, length) - integer_length});
        written += word(rt, length) - integer_length;
    }
    put(rt, length, written);
}

// Destructor: releases the pointer at +0x10 unless it is what 0x08B5C274 returns, calls virtual +4 of the object at +8,
// destroys the member at +0xC and ends in the base teardown 0x08B64654.
void func_08C5A1C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object, 0x08CDB7F0u);
        const u32 previous = word(rt, object + 0x10u);
        give(ctx, 0x08CDB7F0u);
        if (previous != call(rt, ctx, 0x08B5C274u, {object})) {
            const u32 owned = word(rt, object + 0x10u);
            if (owned != 0u) call(rt, ctx, 0x08B61FC0u, {owned});
        }
        const u32 member = word(rt, object + 8u);
        if (member != 0u) call_virtual(rt, ctx, member, 4u, {member});
        call(rt, ctx, 0x08B61BC8u, {object + 0xCu});
        call(rt, ctx, 0x08B5C280u, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

} // namespace st_08C512F4
} // namespace gt::game

GT_DECOMP(0x08C512F4u, gt::game::st_08C512F4::func_08C512F4, gt::ReturnKind::Word);
GT_DECOMP(0x08C54D44u, gt::game::st_08C512F4::func_08C54D44, gt::ReturnKind::Word);
GT_DECOMP(0x08C55284u, gt::game::st_08C512F4::func_08C55284, gt::ReturnKind::Word);
GT_DECOMP(0x08C55C74u, gt::game::st_08C512F4::func_08C55C74, gt::ReturnKind::Word);
GT_DECOMP(0x08C566ECu, gt::game::st_08C512F4::func_08C566EC, gt::ReturnKind::Word);
GT_DECOMP(0x08C56B9Cu, gt::game::st_08C512F4::func_08C56B9C, gt::ReturnKind::Word);
GT_DECOMP(0x08C57470u, gt::game::st_08C512F4::func_08C57470, gt::ReturnKind::Word);
GT_DECOMP(0x08C5889Cu, gt::game::st_08C512F4::func_08C5889C, gt::ReturnKind::Word);
GT_DECOMP(0x08C588D4u, gt::game::st_08C512F4::func_08C588D4, gt::ReturnKind::Word);
GT_DECOMP(0x08C5942Cu, gt::game::st_08C512F4::func_08C5942C, gt::ReturnKind::Word);
GT_DECOMP(0x08C5B9A4u, gt::game::st_08C512F4::func_08C5B9A4, gt::ReturnKind::Word);
GT_DECOMP(0x08C5A1C4u, gt::game::st_08C512F4::func_08C5A1C4, gt::ReturnKind::Word);
