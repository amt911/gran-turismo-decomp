// Structured rewrites of functions from 08C153C8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CAC.hpp"
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C153C8 {

using namespace gt::game::structured;

namespace {

// The address a bound member pointer designates: with bit 0 of `adjustment` set, `offset` is a slot of the object's table.
static u32 member_target_201(Runtime &rt, u32 object, u32 adjustment, u32 offset) {
    return (adjustment & 1u) != 0u ? word(rt, word(rt, object) + offset) : offset;
}

} // namespace

} // namespace st_08C153C8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C153C8;

// Two bound member calls in a row (getter at +0x14/+0x18, then a method at +0x1C/+0x20 on what it returned).
static u32 bound_pair_201(Game &game, u32 binding, u32 base) {
    GT_FRAME(0x10u);
    const u32 adjustment = word(game, binding + 0x18u);
    const u32 offset = word(game, binding + 0x14u);
    const u32 object = base + static_cast<u32>(signed_of(adjustment) >> 1);
    const u32 getter = member_target_201(game, object, adjustment, offset);
    low_word_before(game, (adjustment & 1u) != 0u ? word(game, object) + offset : 0u);
    const u32 result = call_address(game, getter, {object, base, offset, getter}).v0;
    const u32 next_adjustment = word(game, binding + 0x20u);
    const u32 receiver = result + static_cast<u32>(signed_of(next_adjustment) >> 1);
    const u32 method = member_target_201(game, receiver, next_adjustment, word(game, binding + 0x1Cu));
    return call_pointer(game, method, {receiver, result}).v0;
}

// Erases the nodes [first, last) of a tree keyed by shared strings (a0 = tree, a1 = first, a2 = last); the whole
// range is dropped at once with `clear_function`.
static void erase_range_201(Game &game, u32 tree, u32 first, u32 last, u32 clear_function) {
    GT_FRAME(0x40u);
    const u32 header = tree + 4u;
    const u32 leftmost = word(game, tree + 0xCu);
    if (leftmost == first && last == header) {
        low_word_before(game, leftmost);
        call_address(game, clear_function, {tree, word(game, tree + 8u)});
        put(game, tree + 0x10u, header);
        put(game, tree + 0x14u, 0u);
        put(game, tree + 0xCu, header);
        put(game, tree + 8u, 0u);
        return;
    }
      // upper half of the empty string's address
    if (last == first) return;
    u32 current = first;
    do {
        const u32 next = tree_increment(game, current);
        const u32 node = unlink_tree_node_and_rebalance(game, current, header);
        gt_core_holder_destroy(game, node + 0x14u);
        current = next;
        const u32 text = word(game, node + 0x10u);
        const u32 rep = text - 0xCu;
        if (rep != &g_empty_string_sentinel) {
            const s32 references = signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
            if (references <= 0) String_free_block(game, rep);
        }
        free_memory(game, node);
        const u32 count = word(game, tree + 0x14u) - 1u;
        put(game, tree + 0x14u, count);
    } while (last != current);
}

// Calls the bound getter of a0 on a1, then the bound method of a0 on the getter's result.
GT_FUNCTION(0x08C153C8u, Class_08CD0350_call_getter_then_method, Word, (Game &game, Ptr<Object_08C153C8> binding, u32 base)) {
    return bound_pair_201(game, binding, base);
}

// Bound getter of a1 applied to a2, then the bound method of a1 on that result, writing into a0; returns a0.
GT_FUNCTION(0x08C159E4u, Class_08CD02C0_call_getter_then_method_into, Word, (Game &game, u32 output, Ptr<Object_08C159E4_1> binding, u32 base)) {
    GT_FRAME(0x10u);
    const u32 adjustment = binding->adjustment;
    const u32 object = base + static_cast<u32>(signed_of(adjustment) >> 1);
    const u32 offset = binding->f14;
    const u32 getter = member_target_201(game, object, adjustment, offset);
    const u32 result = call_pointer(game, getter, {object, offset, base}).v0;
    const u32 next_adjustment = binding->next_adjustment;
    const u32 receiver = result + static_cast<u32>(signed_of(next_adjustment) >> 1);
    const u32 method = member_target_201(game, receiver, next_adjustment, binding->method_index);
    call_pointer(game, method, {output, receiver});
    return output;
}

// Builds a 0x24-byte object from the name source a1/a2/a3 and the pairs at a2 and t0, and hands it to a0 through a holder.
GT_FUNCTION(0x08C15B68u, register_24_byte_property, Word, (Game &game, Ptr<Object_08808D54> owner, u32 source, Ptr<Object_08C15B68_2> range, u32 extra, Ptr<Object_08C15B68_4> pair)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A69B3C, name, 8u);
    GT_LOCAL(Object_08A7C5C8_1, holder, 4u);
    const u32 first = range->f0;
    const u32 second = range->f4;
    const u32 field_1C = pair->f0;
    const u32 field_20 = pair->f4;
    Symbol_from_text(game, &name, source);
    const Ptr<Object_08C1486C> object = allocate_memory(game, 0x24u, 4u);
    Class_08CD4730_construct(game, address_of(object->method_table), address_of(name));
    object->method_table = methods_08CD0398;
    object->flags = second;
    object->f14 = first;
    object->second_flags = field_20;
    object->offset = field_1C;
    Symbol_release(game, &name.symbol);
    local_0 = object;
    func_08A5D414(game, &holder.value_holder, address_of(local_0));
    call_method_with_resolved_value(game, owner, &holder);
    return gt_core_holder_destroy(game, &holder.value_holder);
}

// Copies the 0x2C-byte records in [a0, a1) to a2 onward (a null output cursor copies nothing); returns the output end.
GT_FUNCTION(0x08C15FE4u, copy_44_byte_record_range, Word, (Game &game, Ptr<Object_08C15FE4> source, Ptr<Object_08A15800_1> end, Ptr<Object_08C15FE4_2> output)) {
    for (; source != end; ++source, ++output) {
        if (output == 0u) continue;
        const u32 key_low = source->key_low;
        const u32 key_high = source->key_high;
        output->f0 = key_low;
        output->key_high = key_high;
        for (u32 block = 8u; block <= 0x18u; block += 0x10u) {
            const u32 x = word(game, source + block);
            const u32 y = word(game, source + block + 4u);
            const u32 z = word(game, source + block + 8u);
            const u32 w = word(game, source + block + 0xCu);
            put(game, output + block + 0xCu, w);
            put(game, output + block + 4u, y);
            put(game, output + block + 8u, z);
            put(game, output + block, x);
        }
        output->f28 = source->f28;
    }
    return output;
}

// Makes a string of a0 copies of the character fill_character (a0 = 0 gives the shared empty one); returns its characters.
GT_FUNCTION(0x08C19348u, make_filled_string, Word, (Game &game, u32 length, u32 fill_character)) {
    const u32 fill = static_cast<u32>(static_cast<s32>(static_cast<s8>(fill_character)));
    GT_FRAME(0x20u);
    Ptr<u8> characters = pointer_cast<u8>(&g_empty_string_table);
    if (length != 0u) {
        const Ptr<Object_08C19348_rep> rep = func_08B8543C(game, length, 0u);
        characters = address_of(rep->characters);
        if (length != 1u) {
            gt_libc_memset(game, characters, fill, length);
        } else {
            rep->characters = fill;
        }
        const u32 terminator = g_narrow_string_terminator;
        rep->length = length;
        rep->f8 = 0u;
        characters[length] = terminator;
    }
    return characters;
}

// Inserts the shared value at a2 before position a1 in the vector a0 (begin, end, capacity) of 4-byte holders.
GT_FUNCTION(0x08C1ABE0u, insert_holder_into_vector, Word, (Game &game, Ptr<Object_08C1ABE0> vector, u32 position, Ptr<u32> value)) {
    GT_FRAME(0x30u);
    u32 end = vector->end;
    const u32 capacity = vector->capacity;
    if (end != capacity) {
        if (end != 0u) {
            func_08A40C24(game, end, end - 4u);
            end = vector->end;
        }
        GT_LOCAL(u32, copy, 4u);
        vector->end = end + 4u;
        func_08A40C24(game, address_of(copy), value);
        const u32 top = vector->end;
        const u32 last = top - 8u;
        const s32 moves = signed_of(last - position) >> 2;
        if (moves > 0) {
            u32 target = top - 8u;
            for (s32 moved = 0; moved != moves; ++moved, target -= 4u) {
                gt_core_holder_reset(game, target, word(game, target - 4u));
            }
        }
        if (position != address_of(copy)) gt_core_holder_reset(game, position, copy);
        return gt_core_holder_destroy(game, &copy);
    }
    u32 count = static_cast<u32>(signed_of(end - vector->begin) >> 2);
    if (count == 0x3FFFFFFFu) {
        count = static_cast<u32>(throw_length_error(game, text_08CACBB0));
    }
    u32 bytes = 4u;
    if (count != 0u) {
        const u32 doubled = count << 1;
        bytes = doubled < count ? 0xFFFFFFFCu : doubled * 4u;
    }
    const Ptr<u32> storage = allocate_memory(game, bytes, 4u);
    const Ptr<Object_08C1ABE0_slot> slot = copy_4_byte_holder_range(game, vector->begin, position, storage);
    if (slot != 0u) func_08A40C24(game, slot, value);
    const u32 new_end = copy_4_byte_holder_range(game, position, vector->end, address_of(slot->holder));
    destroy_4_byte_holder_range(game, vector->begin, vector->end, frame.at(0u));
    const Ptr<u32> old_begin = vector->begin;
    if (old_begin != 0u) free_memory(game, old_begin);
    vector->capacity = storage + bytes;
    vector->end = new_end;
    vector->begin = storage;
    return storage + bytes;
}

// Reads up to a2 bytes into a1 from the 0x100-byte ring a0 (read cursor +8, bytes held +0xC, data +0x10); returns the count.
GT_FUNCTION(0x08C1B56Cu, read_from_ring_buffer, Word, (Game &game, Ptr<Object_08C1B56C> ring, u32 output, u32 wanted)) {
    const u32 held = ring->held;
    const u32 count = wanted < held ? wanted : held;
    if (count != 0u) {
        const u32 cursor = ring->cursor;
        u32 next = count + cursor;
        u32 source = ring + cursor + 0x10u;
        u32 remaining = count;
        if (next > 0x100u) {
            const u32 before_wrap = 0x100u - cursor;
            for (u32 i = 0u; i != before_wrap; ++i) put8(game, output++, u8_at(game, source++));
            next -= 0x100u;
            source = ring + 0x10u;
            remaining = next;
        }
        for (u32 i = 0u; i != remaining; ++i) put8(game, output++, u8_at(game, source++));
        const u32 left = ring->held;
        ring->cursor = next;
        ring->held = left - count;
    }
    return count;
}

// Erases the nodes [a1, a2) of the tree a0; the full range is cleared with 0x08B87AB0.
GT_FUNCTION(0x08C1C304u, erase_node_range, Void, (Game &game, Ptr<Object_0896BF44> tree, Ptr<Object_08B5F174> first, Ptr<Object_08B5F174> last)) {
    erase_range_201(game, tree, first, last, 0x08B87AB0u);
}

// Erases the nodes [a1, a2) of the tree a0; the full range is cleared with 0x08B87B60.
GT_FUNCTION(0x08C1C4B8u, erase_node_range_2, Void, (Game &game, Ptr<Object_0896BF44> tree, Ptr<Object_08B5F174> first, Ptr<Object_08B5F174> last)) {
    erase_range_201(game, tree, first, last, 0x08B87B60u);
}

// Calls the bound getter of a0 on a1, then the bound method of a0 on the getter's result.
GT_FUNCTION(0x08C1D980u, Class_08CD1F68_call_getter_then_method, Word, (Game &game, Ptr<Object_08C153C8> binding, u32 base)) {
    return bound_pair_201(game, binding, base);
}

// Takes one step of a0: stores at +4 what the source object at +8 gives for index +0x10 (when the byte at +0xC is set,
// as the second element of a new pair whose first is the index); increments and returns the index.
GT_FUNCTION(0x08C1E634u, Class_08CD22B8_fetch_next_element, Word, (Game &game, Ptr<Object_08C1E594> self)) {
    GT_FRAME(0x30u);
    const Ptr<u32> result = address_of(self->element);
    if (u8_at(game, self + 0xCu) != 0u) {
        GT_LOCAL(u32, pair, 0xCu);
        ArrayObject_make(game, &pair, 2u);
        const u32 first_slot = word(game, pair + 0x14u);
        GT_LOCAL(u32, number, 8u);
        adhoc_new_integer_object(game, address_of(number), word(game, self + 0x10u));
        if (first_slot != address_of(number)) gt_core_holder_reset(game, first_slot, number);
        gt_core_holder_destroy(game, &number);
        const Ptr<Object_08C1E634_elements> elements = pair;
        const Ptr<Object_08C1E594_object> object = self->f8;
        const u32 second_slot = elements->f14 + 4u;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08C1E594_table> table = object->table;
        const u32 index = word(game, self + 0x10u);
        GT_LOCAL(u32, value, 4u);
        const u32 method = table->fetch_next_method;
        call_address(game, method, {address_of(value), object, index});
        if (second_slot != address_of(value)) gt_core_holder_reset(game, second_slot, value);
        gt_core_holder_destroy(game, &value);
        if (result != address_of(pair)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(result), pair);
        gt_core_holder_destroy(game, &pair);
    } else {
        const Ptr<Object_08C1E594_object> object = self->f8;
        if (object == 0u) gt_core_null_object_check(game);
        GT_LOCAL(u32, value, 0u);
        call_virtual(game, object, 0x84u, {address_of(value), object, word(game, self + 0x10u)});
        if (result != address_of(value)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(result), value);
        gt_core_holder_destroy(game, &value);
    }
    const u32 next = word(game, self + 0x10u) + 1u;
    put(game, self + 0x10u, next);
    return next;
}

} // namespace gt::game
