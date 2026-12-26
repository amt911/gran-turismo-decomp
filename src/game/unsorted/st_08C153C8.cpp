// Structured rewrites of functions from 08C153C8 on, in address order (each was a register-style body before; same address, same behaviour).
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
    Frame frame(game, 0x10u);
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
    Frame frame(game, 0x40u);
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
        const u32 next = func_08B5F100(game, current);
        const u32 node = func_08B5F444(game, current, header);
        gt_core_holder_destroy(game, node + 0x14u);
        current = next;
        const u32 text = word(game, node + 0x10u);
        const u32 rep = text - 0xCu;
        if (rep != 0x08D74FD0u) {
            const s32 references = signed_of(func_08B60804(game, text - 4u, 0xFFFFFFFFu));
            if (references <= 0) func_08B8542C(game, rep);
        }
        func_08A5BC54(game, node);
        const u32 count = word(game, tree + 0x14u) - 1u;
        put(game, tree + 0x14u, count);
    } while (last != current);
}

// Calls the bound getter of a0 on a1, then the bound method of a0 on the getter's result.
GT_FUNCTION(0x08C153C8u, func_08C153C8, Word, (Game &game, u32 binding, u32 base)) {
    return bound_pair_201(game, binding, base);
}

// Bound getter of a1 applied to a2, then the bound method of a1 on that result, writing into a0; returns a0.
GT_FUNCTION(0x08C159E4u, func_08C159E4, Word, (Game &game, u32 output, u32 binding, u32 base)) {
    Frame frame(game, 0x10u);
    const u32 adjustment = word(game, binding + 0x18u);
    const u32 object = base + static_cast<u32>(signed_of(adjustment) >> 1);
    const u32 offset = word(game, binding + 0x14u);
    const u32 getter = member_target_201(game, object, adjustment, offset);
    const u32 result = call_pointer(game, getter, {object, offset, base}).v0;
    const u32 next_adjustment = word(game, binding + 0x20u);
    const u32 receiver = result + static_cast<u32>(signed_of(next_adjustment) >> 1);
    const u32 method = member_target_201(game, receiver, next_adjustment, word(game, binding + 0x1Cu));
    call_pointer(game, method, {output, receiver});
    return output;
}

// Builds a 0x24-byte object from the name source a1/a2/a3 and the pairs at a2 and t0, and hands it to a0 through a holder.
GT_FUNCTION(0x08C15B68u, func_08C15B68, Word, (Game &game, u32 owner, u32 source, u32 range, u32 extra, u32 pair)) {
    Frame frame(game, 0x40u);
    const u32 name = frame.at(8u);
    const u32 holder = frame.at(4u);
    const u32 first = word(game, range);
    const u32 second = word(game, range + 4u);
    const u32 field_1C = word(game, pair);
    const u32 field_20 = word(game, pair + 4u);
    func_08A69B3C(game, name, source);
    const u32 object = func_08A5BC20(game, 0x24u, 4u);
    func_08A98220(game, object, name);
    put(game, object, 0x08CD0398u);
    put(game, object + 0x18u, second);
    put(game, object + 0x14u, first);
    put(game, object + 0x20u, field_20);
    put(game, object + 0x1Cu, field_1C);
    func_08A69D68(game, name);
    put(game, frame.at(0u), object);
    func_08A5D414(game, holder, frame.at(0u));
    func_08A7C5C8(game, owner, holder);
    return gt_core_holder_destroy(game, holder);
}

// Copies the 0x2C-byte records in [a0, a1) to a2 onward (a null output cursor copies nothing); returns the output end.
GT_FUNCTION(0x08C15FE4u, func_08C15FE4, Word, (Game &game, u32 source, u32 end, u32 output)) {
    for (; source != end; source += 0x2Cu, output += 0x2Cu) {
        if (output == 0u) continue;
        const u32 key_low = word(game, source);
        const u32 key_high = word(game, source + 4u);
        put(game, output, key_low);
        put(game, output + 4u, key_high);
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
        put(game, output + 0x28u, word(game, source + 0x28u));
    }
    return output;
}

// Makes a string of a0 copies of the character a1 (a0 = 0 gives the shared empty one); returns its characters.
GT_FUNCTION(0x08C19348u, func_08C19348, Word, (Game &game, u32 length, u32 a1)) {
    const u32 fill = static_cast<u32>(static_cast<s32>(static_cast<s8>(a1)));
    Frame frame(game, 0x20u);
    u32 characters = 0x08D74FD0u + 0xCu;
    if (length != 0u) {
        const u32 rep = func_08B8543C(game, length, 0u);
        characters = rep + 0xCu;
        if (length != 1u) {
            gt_libc_memset(game, characters, fill, length);
        } else {
            put8(game, rep + 0xCu, fill);
        }
        const u32 terminator = u8_at(game, 0x08CB7430u);
        put(game, rep, length);
        put(game, rep + 8u, 0u);
        put8(game, length + characters, terminator);
    }
    return characters;
}

// Inserts the shared value at a2 before position a1 in the vector a0 (begin, end, capacity) of 4-byte holders.
GT_FUNCTION(0x08C1ABE0u, func_08C1ABE0, Word, (Game &game, u32 vector, u32 position, u32 value)) {
    Frame frame(game, 0x30u);
    u32 end = word(game, vector + 4u);
    const u32 capacity = word(game, vector + 8u);
    if (end != capacity) {
        if (end != 0u) {
            func_08A40C24(game, end, end - 4u);
            end = word(game, vector + 4u);
        }
        const u32 copy = frame.at(4u);
        put(game, vector + 4u, end + 4u);
        func_08A40C24(game, copy, value);
        const u32 top = word(game, vector + 4u);
        const u32 last = top - 8u;
        const s32 moves = signed_of(last - position) >> 2;
        if (moves > 0) {
            u32 target = top - 8u;
            for (s32 moved = 0; moved != moves; ++moved, target -= 4u) {
                gt_core_holder_reset(game, target, word(game, target - 4u));
            }
        }
        if (position != copy) gt_core_holder_reset(game, position, word(game, copy));
        return gt_core_holder_destroy(game, copy);
    }
    u32 count = static_cast<u32>(signed_of(end - word(game, vector)) >> 2);
    if (count == 0x3FFFFFFFu) {
        count = static_cast<u32>(func_08B5ADDC(game, 0x08CACBB0u));
    }
    u32 bytes = 4u;
    if (count != 0u) {
        const u32 doubled = count << 1;
        bytes = doubled < count ? 0xFFFFFFFCu : doubled * 4u;
    }
    const u32 storage = func_08A5BC20(game, bytes, 4u);
    const u32 slot = func_08C1AB7C(game, word(game, vector), position, storage);
    if (slot != 0u) func_08A40C24(game, slot, value);
    const u32 new_end = func_08C1AB7C(game, position, word(game, vector + 4u), slot + 4u);
    func_08C1AB38(game, word(game, vector), word(game, vector + 4u), frame.at(0u));
    const u32 old_begin = word(game, vector);
    if (old_begin != 0u) func_08A5BC54(game, old_begin);
    put(game, vector + 8u, storage + bytes);
    put(game, vector + 4u, new_end);
    put(game, vector, storage);
    return storage + bytes;
}

// Reads up to a2 bytes into a1 from the 0x100-byte ring a0 (read cursor +8, bytes held +0xC, data +0x10); returns the count.
GT_FUNCTION(0x08C1B56Cu, func_08C1B56C, Word, (Game &game, u32 ring, u32 output, u32 wanted)) {
    const u32 held = word(game, ring + 0xCu);
    const u32 count = wanted < held ? wanted : held;
    if (count != 0u) {
        const u32 cursor = word(game, ring + 8u);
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
        const u32 left = word(game, ring + 0xCu);
        put(game, ring + 8u, next);
        put(game, ring + 0xCu, left - count);
    }
    return count;
}

// Erases the nodes [a1, a2) of the tree a0; the full range is cleared with 0x08B87AB0.
GT_FUNCTION(0x08C1C304u, func_08C1C304, Void, (Game &game, u32 tree, u32 first, u32 last)) {
    erase_range_201(game, tree, first, last, 0x08B87AB0u);
}

// Erases the nodes [a1, a2) of the tree a0; the full range is cleared with 0x08B87B60.
GT_FUNCTION(0x08C1C4B8u, func_08C1C4B8, Void, (Game &game, u32 tree, u32 first, u32 last)) {
    erase_range_201(game, tree, first, last, 0x08B87B60u);
}

// Calls the bound getter of a0 on a1, then the bound method of a0 on the getter's result.
GT_FUNCTION(0x08C1D980u, func_08C1D980, Word, (Game &game, u32 binding, u32 base)) {
    return bound_pair_201(game, binding, base);
}

// Takes one step of a0: stores at +4 what the source object at +8 gives for index +0x10 (when the byte at +0xC is set,
// as the second element of a new pair whose first is the index); increments and returns the index.
GT_FUNCTION(0x08C1E634u, func_08C1E634, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const u32 result = self + 4u;
    if (u8_at(game, self + 0xCu) != 0u) {
        const u32 pair = frame.at(0xCu);
        func_08A98C1C(game, pair, 2u);
        const u32 first_slot = word(game, word(game, pair) + 0x14u);
        const u32 number = frame.at(8u);
        adhoc_new_integer_object(game, number, word(game, self + 0x10u));
        if (first_slot != number) gt_core_holder_reset(game, first_slot, word(game, number));
        gt_core_holder_destroy(game, number);
        const u32 elements = word(game, pair);
        const u32 object = word(game, self + 8u);
        const u32 second_slot = word(game, elements + 0x14u) + 4u;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 table = word(game, object);
        const u32 index = word(game, self + 0x10u);
        const u32 value = frame.at(4u);
        const u32 method = word(game, table + 0x84u);
        call_address(game, method, {value, object, index});
        if (second_slot != value) gt_core_holder_reset(game, second_slot, word(game, value));
        gt_core_holder_destroy(game, value);
        if (result != pair) gt_core_holder_reset(game, result, word(game, pair));
        gt_core_holder_destroy(game, pair);
    } else {
        const u32 object = word(game, self + 8u);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 value = frame.at(0u);
        call_virtual(game, object, 0x84u, {value, object, word(game, self + 0x10u)});
        if (result != value) gt_core_holder_reset(game, result, word(game, value));
        gt_core_holder_destroy(game, value);
    }
    const u32 next = word(game, self + 0x10u) + 1u;
    put(game, self + 0x10u, next);
    return next;
}

} // namespace gt::game
