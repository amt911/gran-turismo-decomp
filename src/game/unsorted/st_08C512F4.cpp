// Structured rewrites of functions from 08C512F4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDB.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/game/stream_failure.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Destroys a node list linked at +8: for each node its child list at +0xC (recursively), then the pointer it owns at +0x14, then the node.
// Arguments: the list's owner (only handed down the recursion) and the first node.
GT_FUNCTION(0x08C512F4u, destroy_owned_node_list, Void, (Game &game, u32 owner, Ptr<Object_08C512F4_1> node)) {
    GT_FRAME(0x10u);
    while (node != 0u) {
        destroy_owned_node_list(game, owner, node->child);
        const u32 owned = node->owned;
        const Ptr<Object_08C512F4_1> next = node->next;
        if (owned != 0u) operator_delete_array(game, owned);
        gt_libc_free(game, node);
        node = next;
    }
}

// Replaces the object's word at +0x78 with the second argument, runs 0x08C54CFC(object, 0) and returns the old word.
GT_FUNCTION(0x08C54D44u, set_stream_buffer, Word, (Game &game, Ptr<Object_08C54D44> object, u32 value)) {
    GT_FRAME(0x10u);
    const u32 previous = object->f78;
    object->f78 = value;
    Ios_clear(game, pointer_cast<Object_08C54CFC>(object), 0u);
    return previous;
}

// Constructs a stream object (argument 0) with its buffer part at +0xC: vtable words, the two virtual bases described by the
// table at 0x08CDB0E0, cleared fields; then 0x08C54A7C attaches argument 1 to the part.
GT_FUNCTION(0x08C55284u, construct_stream_object_from_source, Word, (Game &game, Ptr<Object_08C550E4> object, u32 source)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08B6534C> part = address_of(object->part);
    IosBase_construct(game, part);
    const Ptr<Object_08C55284_table> table = pointer_cast<Object_08C55284_table>(&g_stream_object_layout);
    const u32 first_base_vtable = table->first_base_vtable;
    const u32 second_base_vtable = table->second_base_vtable;
    part->f74 = 0u;
    const u32 first_offset = word(game, first_base_vtable - 0xCu);
    object->f4 = 0u;
    const u32 second_offset = word(game, second_base_vtable - 0xCu);
    const u32 first_value = table->f8;
    const u32 second_value = table->f10;
    put(game, object + first_offset, first_value);
    put(game, object + 8u + second_offset, second_value);
    object->main_method_table = methods_08CDB10C;
    object->part.method_table = methods_08CDB134;
    object->member_method_table = methods_08CDB120;
    part->f70 = 0u;
    part->f75 = 0u;
    part->child = 0u;
    part->f7C = 0u;
    part->f80 = 0u;
    part->f84 = 0u;
    return Ios_init(game, pointer_cast<Object_08B658FC>(part), source);
}

// Constructs a stream object (argument 0) with its buffer part at +8: vtable words and cleared fields, then 0x08C54A7C attaches
// argument 1 to the part.
GT_FUNCTION(0x08C55C74u, construct_subobject_stream_from_source, Word, (Game &game, Ptr<Object_08C55664> object, u32 source)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08C55D38> part = address_of(object->sub);
    IosBase_construct(game, pointer_cast<Object_08B6534C>(part));
    object->sub.method_table = methods_08CDB188;
    part->f74 = 0u;
    object->method_table = methods_08CDB174;
    object->f4 = 0u;
    part->f70 = 0u;
    part->f75 = 0u;
    part->f78 = 0u;
    part->f7C = 0u;
    part->f80 = 0u;
    part->f84 = 0u;
    return Ios_init(game, pointer_cast<Object_08B658FC>(part), source);
}

// Takes one byte back into the stream's buffer (argument 0 is the stream object; the buffer is at +0x78 of its virtual base).
// Sets state bit 1 when there is no buffer or the step back fails, and returns the object.
GT_FUNCTION(0x08C566ECu, unget_character, Word, (Game &game, Ptr<Object_08C566EC> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u8, local_0, 0u);
    object->f4 = 0u;
    forward_locale_digit_step(game, &local_0, pointer_cast<Object_08C55FDC_1>(object), 1u);
    return catching(game, [&]() -> u32 {
        if (local_0 != 0u) {
            const u32 base_offset = word(game, object->method_table - 0xCu);
            const Ptr<Object_08C566EC_buffer> buffer = word(game, object + base_offset + 0x78u);
            bool failed = true;
            if (buffer != 0u) {
                const u32 start = buffer->start;
                const u32 position = buffer->position;
                u32 value;
                if (start < position) {
                    buffer->position = position - 1u;
                    value = u8_at(game, position - 1u);
                } else {
                    value = call_virtual(game, buffer, 0x2Cu, {buffer, 0xFFFFFFFFu}).v0;
                }
                failed = value == 0xFFFFFFFFu;
            }
            if (failed) {
                const Ptr<Object_08C566EC_state> state = object + word(game, object->method_table - 0xCu);
                Ios_clear(game, pointer_cast<Object_08C54CFC>(state), state->flags | 1u);
            }
        }
        return object;
    }, [&](u32 exception) -> u32 {
        mark_stream(game, object, exception);
        return object;
    });
}

// Peeks the next byte of the stream object (argument 0) without consuming it. Returns it, or -1; an end of the buffer
// (+0x78 of the virtual base) sets state bit 2.
GT_FUNCTION(0x08C56B9Cu, peek_character_2, Word, (Game &game, Ptr<Object_08C56B9C> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u8, local_0, 0u);
    u32 result = 0xFFFFFFFFu;
    object->f4 = 0u;
    forward_locale_digit_step(game, &local_0, pointer_cast<Object_08C55FDC_1>(object), 1u);
    return catching(game, [&]() -> u32 {
        if (local_0 != 0u) {
            const u32 base_offset = word(game, object->method_table - 0xCu);
            const Ptr<Object_08C56B9C_buffer> buffer = word(game, object + base_offset + 0x78u);
            const Ptr<u8> position = buffer->position;
            if (position < buffer->fC) {
                result = *position;
            } else {
                result = call_virtual(game, buffer, 0x24u, {buffer}).v0;
            }
            if (result == 0xFFFFFFFFu) {
                const Ptr<Object_08C56B9C_state> state = object + word(game, object->method_table - 0xCu);
                Ios_clear(game, pointer_cast<Object_08C54CFC>(state), state->flags | 2u);
            }
        }
        return result;
    }, [&](u32 exception) -> u32 {
        mark_stream(game, object, exception);
        return 0xFFFFFFFFu;
    });
}

// Reads and consumes the next byte of the stream object (argument 0). Returns it, or -1; marks +4 when a byte was read and
// otherwise reports state bits (2 = end of buffer, 4 = nothing read) through 0x08C54CFC.
GT_FUNCTION(0x08C57470u, read_stream_byte_and_set_flags, Word, (Game &game, Ptr<Object_08C57470> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u8, local_0, 0u);
    u32 result = 0xFFFFFFFFu;
    object->f4 = 0u;
    forward_locale_digit_step(game, &local_0, pointer_cast<Object_08C55FDC_1>(object), 1u);
    u32 flags = 0u;
    result = catching(game, [&]() -> u32 {
        if (local_0 != 0u) {
            const u32 base_offset = word(game, object->method_table - 0xCu);
            const Ptr<Object_08C57470_buffer> buffer = word(game, object + base_offset + 0x78u);
            const Ptr<Object_08C57470_position> position = buffer->f8;
            if (position < buffer->end) {
                result = position->f0;
                buffer->f8 = position + 1u;
            } else {
                result = call_virtual(game, buffer, 0x28u, {buffer}).v0;
            }
            if (result == 0xFFFFFFFFu) {
                flags = 2u;
            } else {
                object->f4 = 1u;
            }
        }
        return result;
    }, [&](u32 exception) -> u32 {
        mark_stream(game, object, exception);
        flags = 0u;
        return 0xFFFFFFFFu;
    });
    if (object->f4 == 0u) flags |= 4u;
    if (flags != 0u) {
        const Ptr<Object_08C57470_state> state = object + word(game, object->method_table - 0xCu);
        Ios_clear(game, pointer_cast<Object_08C54CFC>(state), state->flags | flags);
    }
    return result;
}

// Copies the range [argument 1, argument 2) to argument 3 and returns the end of the source range.
GT_FUNCTION(0x08C5889Cu, Ctype_do_widen_range, Word, (Game &game, u32, Ptr<u8> first, u32 last, Ptr<Object_0880D054_2> destination)) {
    GT_FRAME(0x10u);
    gt_libc_memcpy(game, destination, first, last - first);
    return last;
}

// Copies the range [argument 1, argument 2) to argument 4 and returns the end of the source range.
GT_FUNCTION(0x08C588D4u, Ctype_do_narrow_range, Word, (Game &game, u32, Ptr<u8> first, u32 last, u32, Ptr<Object_0880D054_2> destination)) {
    GT_FRAME(0x10u);
    gt_libc_memcpy(game, destination, first, last - first);
    return last;
}

// Copies the digits [argument 4, argument 5) to argument 0, inserting the separator byte (argument 1) between groups; argument 2
// points at the group sizes and argument 3 counts the sizes left to step through. Returns the end of the output.
GT_FUNCTION(0x08C5942Cu, insert_digit_separators, Word, (Game &game, u32 output, u32 value, Ptr<s8> group, u32 groups_left, u32 source, u32 end)) {
    const s32 separator = static_cast<s8>(value);
    GT_FRAME(0x10u);
    const s32 size = *group;
    if (size < signed_of(end - source) && size > 0) {
        const u32 step = groups_left != 1u ? 1u : 0u;
        const Ptr<Object_08C5942C_head_end> head_end = insert_digit_separators(game, output, static_cast<u32>(separator), address_of(group[step]), groups_left - step, source, end - static_cast<u32>(size));
        output = head_end + 1u;
        const s32 tail_size = *group;
        head_end->separator = static_cast<u32>(separator);
        source = end - static_cast<u32>(tail_size);
    }
    do {
        *Ptr<u8>{output} = *Ptr<u8>{source};
        ++source;
        ++output;
    } while (source != end);
    return output;
}

// Destructor: releases the pointer at +0x10 unless it is what 0x08B5C274 returns, calls virtual +4 of the object at +8,
// destroys the member at +0xC and ends in the base teardown 0x08B64654.
GT_FUNCTION(0x08C5A1C4u, Timepunct_destroy_and_free, Void, (Game &game, Ptr<Object_08B610C0> object)) {
    {
        GT_FRAME(0x10u);
        object->method_table = methods_08CDB7F0;
        const Ptr<Object_0880D054_2> previous = object->f10;
        if (previous != func_08B5C274(game)) {
            const Ptr<Object_0880D054_2> owned = object->f10;
            if (owned != 0u) operator_delete_array(game, owned);
        }
        const Ptr<Object_08C5A260> member = object->string_table;
        if (member != 0u) call_virtual(game, member, 4u, {member});
        func_08B61BC8(game, address_of(object->fC));
        func_08B5C280(game, address_of(object->method_table));
    }
    operator_delete(game, object);
}

// Writes a number's text to argument 5: the integer digits [argument 6, argument 4) grouped by 0x08C5942C (grouping = argument 1,
// count = argument 2, separator = argument 3), then the rest from argument 4. argument 7 points at the length, updated to the
// length written; argument 4 = 0 means there is no rest.
GT_FUNCTION(0x08C5B9A4u, write_grouped_number, Word,
            (Game &game, u32, u32 grouping, u32 grouping_count, u32 value, Ptr<u8> rest, u32 output, u32 digits, Ptr<Object_08C5B9A4_7> length)) {
    const s32 separator = static_cast<s8>(value);
    GT_FRAME(0x20u);
    u32 integer_length = rest - digits;
    if (rest == 0u) integer_length = length->f0;
    const Ptr<Object_0880D054_2> grouped_end = insert_digit_separators(game, output, static_cast<u32>(separator), grouping, grouping_count, digits, integer_length + digits);
    Ptr<Object_0880D054_2> result = grouped_end;
    u32 written = grouped_end - output;
    if (rest != 0u) {
        result = gt_libc_memcpy(game, grouped_end, rest, length->f0 - integer_length);
        written += length->f0 - integer_length;
    }
    length->f0 = written;
    return result;
}

} // namespace gt::game
