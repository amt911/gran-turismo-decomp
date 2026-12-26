// Structured rewrites of functions from 08C512F4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Destroys a node list linked at +8: for each node its child list at +0xC (recursively), then the pointer it owns at +0x14, then the node.
// Arguments: the list's owner (only handed down the recursion) and the first node.
GT_FUNCTION(0x08C512F4u, func_08C512F4, Void, (Game &game, u32 owner, u32 node)) {
    Frame frame(game, 0x10u);
    while (node != 0u) {
        func_08C512F4(game, owner, word(game, node + 0xCu));
        const u32 owned = word(game, node + 0x14u);
        const u32 next = word(game, node + 8u);
        if (owned != 0u) func_08B61FC0(game, owned);
        gt_libc_free(game, node);
        node = next;
    }
}

// Replaces the object's word at +0x78 with the second argument, runs 0x08C54CFC(object, 0) and returns the old word.
GT_FUNCTION(0x08C54D44u, func_08C54D44, Word, (Game &game, u32 object, u32 value)) {
    Frame frame(game, 0x10u);
    const u32 previous = word(game, object + 0x78u);
    put(game, object + 0x78u, value);
    func_08C54CFC(game, object, 0u);
    return previous;
}

// Constructs a stream object (argument 0) with its buffer part at +0xC: vtable words, the two virtual bases described by the
// table at 0x08CDB0E0, cleared fields; then 0x08C54A7C attaches argument 1 to the part.
GT_FUNCTION(0x08C55284u, func_08C55284, Word, (Game &game, u32 object, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 part = object + 0xCu;
    func_08B65660(game, part);
    const u32 table = 0x08CDB0E0u;
    const u32 first_base_vtable = word(game, table + 4u);
    const u32 second_base_vtable = word(game, table + 0xCu);
    put8(game, part + 0x74u, 0u);
    const u32 first_offset = word(game, first_base_vtable - 0xCu);
    put(game, object + 4u, 0u);
    const u32 second_offset = word(game, second_base_vtable - 0xCu);
    const u32 first_value = word(game, table + 8u);
    const u32 second_value = word(game, table + 0x10u);
    put(game, object + first_offset, first_value);
    put(game, object + 8u + second_offset, second_value);
    put(game, object, 0x08CDB10Cu);
    put(game, object + 0xCu, 0x08CDB134u);
    put(game, object + 8u, 0x08CDB120u);
    put(game, part + 0x70u, 0u);
    put8(game, part + 0x75u, 0u);
    put(game, part + 0x78u, 0u);
    put(game, part + 0x7Cu, 0u);
    put(game, part + 0x80u, 0u);
    put(game, part + 0x84u, 0u);
    return func_08C54A7C(game, part, source);
}

// Constructs a stream object (argument 0) with its buffer part at +8: vtable words and cleared fields, then 0x08C54A7C attaches
// argument 1 to the part.
GT_FUNCTION(0x08C55C74u, func_08C55C74, Word, (Game &game, u32 object, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 part = object + 8u;
    func_08B65660(game, part);
    put(game, object + 8u, 0x08CDB188u);
    put8(game, part + 0x74u, 0u);
    put(game, object, 0x08CDB174u);
    put(game, object + 4u, 0u);
    put(game, part + 0x70u, 0u);
    put8(game, part + 0x75u, 0u);
    put(game, part + 0x78u, 0u);
    put(game, part + 0x7Cu, 0u);
    put(game, part + 0x80u, 0u);
    put(game, part + 0x84u, 0u);
    return func_08C54A7C(game, part, source);
}

// Takes one byte back into the stream's buffer (argument 0 is the stream object; the buffer is at +0x78 of its virtual base).
// Sets state bit 1 when there is no buffer or the step back fails, and returns the object.
GT_FUNCTION(0x08C566ECu, func_08C566EC, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    put(game, object + 4u, 0u);
    func_08C55FDC(game, frame.at(0u), object, 1u);
    if (u8_at(game, frame.at(0u)) != 0u) {
        const u32 base_offset = word(game, word(game, object) - 0xCu);
        const u32 buffer = word(game, object + base_offset + 0x78u);
        bool failed = true;
        if (buffer != 0u) {
            const u32 start = word(game, buffer + 4u);
            const u32 position = word(game, buffer + 8u);
            u32 value;
            if (start < position) {
                put(game, buffer + 8u, position - 1u);
                value = u8_at(game, position - 1u);
            } else {
                value = call_virtual(game, buffer, 0x2Cu, {buffer, 0xFFFFFFFFu}).v0;
            }
            failed = value == 0xFFFFFFFFu;
        }
        if (failed) {
            const u32 state = object + word(game, word(game, object) - 0xCu);
            func_08C54CFC(game, state, word(game, state + 0x14u) | 1u);
        }
    }
    return object;
}

// Peeks the next byte of the stream object (argument 0) without consuming it. Returns it, or -1; an end of the buffer
// (+0x78 of the virtual base) sets state bit 2.
GT_FUNCTION(0x08C56B9Cu, func_08C56B9C, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    u32 result = 0xFFFFFFFFu;
    put(game, object + 4u, 0u);
    func_08C55FDC(game, frame.at(0u), object, 1u);
    if (u8_at(game, frame.at(0u)) != 0u) {
        const u32 base_offset = word(game, word(game, object) - 0xCu);
        const u32 buffer = word(game, object + base_offset + 0x78u);
        const u32 position = word(game, buffer + 8u);
        if (position < word(game, buffer + 0xCu)) {
            result = u8_at(game, position);
        } else {
            result = call_virtual(game, buffer, 0x24u, {buffer}).v0;
        }
        if (result == 0xFFFFFFFFu) {
            const u32 state = object + word(game, word(game, object) - 0xCu);
            func_08C54CFC(game, state, word(game, state + 0x14u) | 2u);
        }
    }
    return result;
}

// Reads and consumes the next byte of the stream object (argument 0). Returns it, or -1; marks +4 when a byte was read and
// otherwise reports state bits (2 = end of buffer, 4 = nothing read) through 0x08C54CFC.
GT_FUNCTION(0x08C57470u, func_08C57470, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    u32 result = 0xFFFFFFFFu;
    put(game, object + 4u, 0u);
    func_08C55FDC(game, frame.at(0u), object, 1u);
    u32 flags = 0u;
    if (u8_at(game, frame.at(0u)) != 0u) {
        const u32 base_offset = word(game, word(game, object) - 0xCu);
        const u32 buffer = word(game, object + base_offset + 0x78u);
        const u32 position = word(game, buffer + 8u);
        if (position < word(game, buffer + 0xCu)) {
            result = u8_at(game, position);
            put(game, buffer + 8u, position + 1u);
        } else {
            result = call_virtual(game, buffer, 0x28u, {buffer}).v0;
        }
        if (result == 0xFFFFFFFFu) {
            flags = 2u;
        } else {
            put(game, object + 4u, 1u);
        }
    }
    if (word(game, object + 4u) == 0u) flags |= 4u;
    if (flags != 0u) {
        const u32 state = object + word(game, word(game, object) - 0xCu);
        func_08C54CFC(game, state, word(game, state + 0x14u) | flags);
    }
    return result;
}

// Copies the range [argument 1, argument 2) to argument 3 and returns the end of the source range.
GT_FUNCTION(0x08C5889Cu, func_08C5889C, Word, (Game &game, u32, u32 first, u32 last, u32 destination)) {
    Frame frame(game, 0x10u);
    gt_libc_memcpy(game, destination, first, last - first);
    return last;
}

// Copies the range [argument 1, argument 2) to argument 4 and returns the end of the source range.
GT_FUNCTION(0x08C588D4u, func_08C588D4, Word, (Game &game, u32, u32 first, u32 last, u32, u32 destination)) {
    Frame frame(game, 0x10u);
    gt_libc_memcpy(game, destination, first, last - first);
    return last;
}

// Copies the digits [argument 4, argument 5) to argument 0, inserting the separator byte (argument 1) between groups; argument 2
// points at the group sizes and argument 3 counts the sizes left to step through. Returns the end of the output.
GT_FUNCTION(0x08C5942Cu, func_08C5942C, Word, (Game &game, u32 output, u32 a1, u32 group, u32 groups_left, u32 source, u32 end)) {
    const s32 separator = static_cast<s8>(a1);
    Frame frame(game, 0x10u);
    const s32 size = s8_at(game, group);
    if (size < signed_of(end - source) && size > 0) {
        const u32 step = groups_left != 1u ? 1u : 0u;
        const u32 head_end = func_08C5942C(game, output, static_cast<u32>(separator), group + step, groups_left - step, source, end - static_cast<u32>(size));
        output = head_end + 1u;
        const s32 tail_size = s8_at(game, group);
        put8(game, head_end, static_cast<u32>(separator));
        source = end - static_cast<u32>(tail_size);
    }
    do {
        put8(game, output, u8_at(game, source));
        ++source;
        ++output;
    } while (source != end);
    return output;
}

// Destructor: releases the pointer at +0x10 unless it is what 0x08B5C274 returns, calls virtual +4 of the object at +8,
// destroys the member at +0xC and ends in the base teardown 0x08B64654.
GT_FUNCTION(0x08C5A1C4u, func_08C5A1C4, Void, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        put(game, object, 0x08CDB7F0u);
        const u32 previous = word(game, object + 0x10u);
        if (previous != func_08B5C274(game)) {
            const u32 owned = word(game, object + 0x10u);
            if (owned != 0u) func_08B61FC0(game, owned);
        }
        const u32 member = word(game, object + 8u);
        if (member != 0u) call_virtual(game, member, 4u, {member});
        func_08B61BC8(game, object + 0xCu);
        func_08B5C280(game, object);
    }
    func_08B64654(game, object);
}

// Writes a number's text to argument 5: the integer digits [argument 6, argument 4) grouped by 0x08C5942C (grouping = argument 1,
// count = argument 2, separator = argument 3), then the rest from argument 4. argument 7 points at the length, updated to the
// length written; argument 4 = 0 means there is no rest.
GT_FUNCTION(0x08C5B9A4u, func_08C5B9A4, Word,
            (Game &game, u32, u32 grouping, u32 grouping_count, u32 a3, u32 rest, u32 output, u32 digits, u32 length)) {
    u32 result = 0u;
    const s32 separator = static_cast<s8>(a3);
    Frame frame(game, 0x20u);
    u32 integer_length = rest - digits;
    if (rest == 0u) integer_length = word(game, length);
    const u32 grouped_end = func_08C5942C(game, output, static_cast<u32>(separator), grouping, grouping_count, digits, integer_length + digits); result = grouped_end;
    u32 written = grouped_end - output;
    if (rest != 0u) {
        result = gt_libc_memcpy(game, grouped_end, rest, word(game, length) - integer_length);
        written += word(game, length) - integer_length;
    }
    put(game, length, written);
    return result;
}

} // namespace gt::game
