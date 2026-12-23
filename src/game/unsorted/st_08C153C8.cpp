// Structured rewrites of functions from 08C153C8 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Two bound member calls in a row (getter at +0x14/+0x18, then a method at +0x1C/+0x20 on what it returned).
static void bound_pair_201(Runtime &rt, AllegrexContext &ctx) {
    const u32 binding = argument(ctx, 0);
    const u32 base = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 adjustment = word(rt, binding + 0x18u);
    const u32 offset = word(rt, binding + 0x14u);
    const u32 object = base + static_cast<u32>(signed_of(adjustment) >> 1);
    const u32 getter = member_target_201(rt, object, adjustment, offset);
    give(ctx, (adjustment & 1u) != 0u ? word(rt, object) + offset : 0u);
    const u32 result = call(rt, ctx, getter, {object, base, offset, getter});
    const u32 next_adjustment = word(rt, binding + 0x20u);
    const u32 receiver = result + static_cast<u32>(signed_of(next_adjustment) >> 1);
    const u32 method = member_target_201(rt, receiver, next_adjustment, word(rt, binding + 0x1Cu));
    call_pointer(rt, ctx, method, {receiver, result});
}

// Erases the nodes [first, last) of a tree keyed by shared strings (a0 = tree, a1 = first, a2 = last); the whole
// range is dropped at once with `clear_function`.
static void erase_range_201(Runtime &rt, AllegrexContext &ctx, u32 clear_function) {
    const u32 tree = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 last = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const u32 header = tree + 4u;
    const u32 leftmost = word(rt, tree + 0xCu);
    if (leftmost == first && last == header) {
        give(ctx, leftmost);
        call(rt, ctx, clear_function, {tree, word(rt, tree + 8u)});
        put(rt, tree + 0x10u, header);
        put(rt, tree + 0x14u, 0u);
        put(rt, tree + 0xCu, header);
        put(rt, tree + 8u, 0u);
        return;
    }
    give(ctx, 0x08D70000u);  // upper half of the empty string's address
    if (last == first) return;
    u32 current = first;
    do {
        const u32 next = call(rt, ctx, 0x08B5F100u, {current});
        const u32 node = call(rt, ctx, 0x08B5F444u, {current, header});
        call(rt, ctx, guest::holder_destroy, {node + 0x14u});
        current = next;
        const u32 text = word(rt, node + 0x10u);
        const u32 rep = text - 0xCu;
        give(ctx, text);
        if (rep != 0x08D74FD0u) {
            const s32 references = signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
            if (references <= 0) call(rt, ctx, 0x08B8542Cu, {rep, frame.at(0u)});
        }
        call(rt, ctx, 0x08A5BC54u, {node, 0x18u, 4u});
        const u32 count = word(rt, tree + 0x14u) - 1u;
        put(rt, tree + 0x14u, count);
        give(ctx, count);
    } while (last != current);
}

} // namespace

// Calls the bound getter of a0 on a1, then the bound method of a0 on the getter's result.
void func_08C153C8(Runtime &rt, AllegrexContext &ctx) {
    bound_pair_201(rt, ctx);
}

// Bound getter of a1 applied to a2, then the bound method of a1 on that result, writing into a0; returns a0.
void func_08C159E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const u32 binding = argument(ctx, 1);
    const u32 base = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 adjustment = word(rt, binding + 0x18u);
    const u32 object = base + static_cast<u32>(signed_of(adjustment) >> 1);
    const u32 offset = word(rt, binding + 0x14u);
    const u32 getter = member_target_201(rt, object, adjustment, offset);
    const u32 result = call_pointer(rt, ctx, getter, {object, offset, base, argument(ctx, 3)});
    const u32 next_adjustment = word(rt, binding + 0x20u);
    const u32 receiver = result + static_cast<u32>(signed_of(next_adjustment) >> 1);
    const u32 method = member_target_201(rt, receiver, next_adjustment, word(rt, binding + 0x1Cu));
    call_pointer(rt, ctx, method, {output, receiver});
    give(ctx, output);
}

// Builds a 0x24-byte object from the name source a1/a2/a3 and the pairs at a2 and t0, and hands it to a0 through a holder.
void func_08C15B68(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 range = argument(ctx, 2);
    const u32 extra = argument(ctx, 3);
    const u32 pair = argument(ctx, 4);
    GuestFrame frame(ctx, 0x40u);
    const u32 name = frame.at(8u);
    const u32 holder = frame.at(4u);
    const u32 first = word(rt, range);
    const u32 second = word(rt, range + 4u);
    const u32 field_1C = word(rt, pair);
    const u32 field_20 = word(rt, pair + 4u);
    call(rt, ctx, 0x08A69B3Cu, {name, source, range, extra});
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x24u, 4u});
    call(rt, ctx, 0x08A98220u, {object, name});
    put(rt, object, 0x08CD0398u);
    put(rt, object + 0x18u, second);
    put(rt, object + 0x14u, first);
    put(rt, object + 0x20u, field_20);
    put(rt, object + 0x1Cu, field_1C);
    give(ctx, second);
    call(rt, ctx, 0x08A69D68u, {name, first, 0x08B80000u});
    put(rt, frame.at(0u), object);
    call(rt, ctx, 0x08A5D414u, {holder, frame.at(0u)});
    call(rt, ctx, 0x08A7C5C8u, {owner, holder});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Copies the 0x2C-byte records in [a0, a1) to a2 onward (a null output cursor copies nothing); returns the output end.
void func_08C15FE4(Runtime &rt, AllegrexContext &ctx) {
    u32 source = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    u32 output = argument(ctx, 2);
    for (; source != end; source += 0x2Cu, output += 0x2Cu) {
        if (output == 0u) continue;
        const u32 key_low = word(rt, source);
        const u32 key_high = word(rt, source + 4u);
        put(rt, output, key_low);
        put(rt, output + 4u, key_high);
        for (u32 block = 8u; block <= 0x18u; block += 0x10u) {
            const u32 x = word(rt, source + block);
            const u32 y = word(rt, source + block + 4u);
            const u32 z = word(rt, source + block + 8u);
            const u32 w = word(rt, source + block + 0xCu);
            put(rt, output + block + 0xCu, w);
            put(rt, output + block + 4u, y);
            put(rt, output + block + 8u, z);
            put(rt, output + block, x);
        }
        put(rt, output + 0x28u, word(rt, source + 0x28u));
    }
    give(ctx, output);
}

// Makes a string of a0 copies of the character a1 (a0 = 0 gives the shared empty one); returns its characters.
void func_08C19348(Runtime &rt, AllegrexContext &ctx) {
    const u32 length = argument(ctx, 0);
    const u32 fill = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 1))));
    GuestFrame frame(ctx, 0x20u);
    u32 characters = 0x08D74FD0u + 0xCu;
    if (length != 0u) {
        const u32 rep = call(rt, ctx, 0x08B8543Cu, {length, 0u});
        characters = rep + 0xCu;
        if (length != 1u) {
            give(ctx, 1u);
            call(rt, ctx, guest::memset, {characters, fill, length});
        } else {
            put8(rt, rep + 0xCu, fill);
        }
        const u32 terminator = u8_at(rt, 0x08CB7430u);
        put(rt, rep, length);
        put(rt, rep + 8u, 0u);
        put8(rt, length + characters, terminator);
    }
    give(ctx, characters);
}

// Inserts the shared value at a2 before position a1 in the vector a0 (begin, end, capacity) of 4-byte holders.
void func_08C1ABE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    u32 end = word(rt, vector + 4u);
    const u32 capacity = word(rt, vector + 8u);
    if (end != capacity) {
        give(ctx, capacity);
        if (end != 0u) {
            call(rt, ctx, 0x08A40C24u, {end, end - 4u});
            end = word(rt, vector + 4u);
        }
        const u32 copy = frame.at(4u);
        put(rt, vector + 4u, end + 4u);
        call(rt, ctx, 0x08A40C24u, {copy, value});
        const u32 top = word(rt, vector + 4u);
        const u32 last = top - 8u;
        const s32 moves = signed_of(last - position) >> 2;
        give(ctx, last - position);
        if (moves > 0) {
            u32 target = top - 8u;
            for (s32 moved = 0; moved != moves; ++moved, target -= 4u) {
                call(rt, ctx, guest::holder_reset, {target, word(rt, target - 4u)});
            }
        }
        if (position != copy) call(rt, ctx, guest::holder_reset, {position, word(rt, copy)});
        call(rt, ctx, guest::holder_destroy, {copy});
        return;
    }
    u32 count = static_cast<u32>(signed_of(end - word(rt, vector)) >> 2);
    if (count == 0x3FFFFFFFu) {
        give(ctx, count);
        count = call(rt, ctx, 0x08B5ADDCu, {0x08CACBB0u});
    }
    u32 bytes = 4u;
    if (count != 0u) {
        const u32 doubled = count << 1;
        bytes = doubled < count ? 0xFFFFFFFCu : doubled * 4u;
    }
    const u32 storage = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    const u32 slot = call(rt, ctx, 0x08C1AB7Cu, {word(rt, vector), position, storage, frame.at(2u)});
    if (slot != 0u) call(rt, ctx, 0x08A40C24u, {slot, value});
    const u32 new_end = call(rt, ctx, 0x08C1AB7Cu, {position, word(rt, vector + 4u), slot + 4u, frame.at(1u)});
    call(rt, ctx, 0x08C1AB38u, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
    const u32 old_begin = word(rt, vector);
    const s32 old_capacity = signed_of(word(rt, vector + 8u) - old_begin) >> 2;
    if (old_begin != 0u) call(rt, ctx, 0x08A5BC54u, {old_begin, static_cast<u32>(old_capacity) * 4u, 4u});
    put(rt, vector + 8u, storage + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, storage);
    give(ctx, storage + bytes);
}

// Reads up to a2 bytes into a1 from the 0x100-byte ring a0 (read cursor +8, bytes held +0xC, data +0x10); returns the count.
void func_08C1B56C(Runtime &rt, AllegrexContext &ctx) {
    const u32 ring = argument(ctx, 0);
    u32 output = argument(ctx, 1);
    const u32 wanted = argument(ctx, 2);
    const u32 held = word(rt, ring + 0xCu);
    const u32 count = wanted < held ? wanted : held;
    if (count != 0u) {
        const u32 cursor = word(rt, ring + 8u);
        u32 next = count + cursor;
        u32 source = ring + cursor + 0x10u;
        u32 remaining = count;
        if (next > 0x100u) {
            const u32 before_wrap = 0x100u - cursor;
            for (u32 i = 0u; i != before_wrap; ++i) put8(rt, output++, u8_at(rt, source++));
            next -= 0x100u;
            source = ring + 0x10u;
            remaining = next;
        }
        for (u32 i = 0u; i != remaining; ++i) put8(rt, output++, u8_at(rt, source++));
        const u32 left = word(rt, ring + 0xCu);
        put(rt, ring + 8u, next);
        put(rt, ring + 0xCu, left - count);
    }
    give(ctx, count);
}

// Inserts into the string-keyed tree of a0 a node for the name at a3 next to node a2 (the side flag is set by a1 or the name order);
// returns the new 0x18-byte node.
void func_08C1C0A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 force = argument(ctx, 1);
    const u32 neighbour = argument(ctx, 2);
    const u32 key = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 header = owner + 4u;
    u32 left = 1u;
    if (force == 0u && neighbour != header) {
        const u32 text = word(rt, key);
        const u32 other_text = word(rt, neighbour + 0x10u);
        const u32 length = word(rt, text - 0xCu);
        const u32 other_length = word(rt, other_text - 0xCu);
        const u32 shorter = other_length < length ? other_length : length;
        u32 order = length - other_length;
        const u32 compared = call(rt, ctx, guest::memcmp, {text, other_text, shorter});
        if (compared != 0u) order = compared;
        if (signed_of(order) >= 0) left = 0u;
    }
    const u32 node = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    const u32 entry = node + 0x10u;
    give(ctx, entry);
    if (entry != 0u) {
        call(rt, ctx, 0x08B88F44u, {entry, key});
        call(rt, ctx, 0x08A40C24u, {node + 0x14u, key + 4u});
    }
    call(rt, ctx, 0x08B5F2B8u, {left, node, neighbour, header});
    put(rt, owner + 0x14u, word(rt, owner + 0x14u) + 1u);
    give(ctx, node);
}

// Erases the nodes [a1, a2) of the tree a0; the full range is cleared with 0x08B87AB0.
void func_08C1C304(Runtime &rt, AllegrexContext &ctx) {
    erase_range_201(rt, ctx, 0x08B87AB0u);
}

// Erases the nodes [a1, a2) of the tree a0; the full range is cleared with 0x08B87B60.
void func_08C1C4B8(Runtime &rt, AllegrexContext &ctx) {
    erase_range_201(rt, ctx, 0x08B87B60u);
}

// Calls the bound getter of a0 on a1, then the bound method of a0 on the getter's result.
void func_08C1D980(Runtime &rt, AllegrexContext &ctx) {
    bound_pair_201(rt, ctx);
}

// Takes one step of a0: stores at +4 what the source object at +8 gives for index +0x10 (when the byte at +0xC is set,
// as the second element of a new pair whose first is the index); increments and returns the index.
void func_08C1E634(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 result = self + 4u;
    if (u8_at(rt, self + 0xCu) != 0u) {
        const u32 pair = frame.at(0xCu);
        call(rt, ctx, 0x08A98C1Cu, {pair, 2u});
        const u32 first_slot = word(rt, word(rt, pair) + 0x14u);
        const u32 number = frame.at(8u);
        call(rt, ctx, guest::new_integer_object, {number, word(rt, self + 0x10u)});
        if (first_slot != number) call(rt, ctx, guest::holder_reset, {first_slot, word(rt, number)});
        call(rt, ctx, guest::holder_destroy, {number});
        const u32 elements = word(rt, pair);
        const u32 object = word(rt, self + 8u);
        const u32 second_slot = word(rt, elements + 0x14u) + 4u;
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAFB14u});
        const u32 table = word(rt, object);
        const u32 index = word(rt, self + 0x10u);
        const u32 value = frame.at(4u);
        const u32 method = word(rt, table + 0x84u);
        give(ctx, table);
        call(rt, ctx, method, {value, object, index});
        if (second_slot != value) call(rt, ctx, guest::holder_reset, {second_slot, word(rt, value)});
        call(rt, ctx, guest::holder_destroy, {value});
        if (result != pair) call(rt, ctx, guest::holder_reset, {result, word(rt, pair)});
        call(rt, ctx, guest::holder_destroy, {pair});
    } else {
        const u32 object = word(rt, self + 8u);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAFB14u});
        const u32 value = frame.at(0u);
        call_virtual(rt, ctx, object, 0x84u, {value, object, word(rt, self + 0x10u)});
        if (result != value) call(rt, ctx, guest::holder_reset, {result, word(rt, value)});
        call(rt, ctx, guest::holder_destroy, {value});
    }
    const u32 next = word(rt, self + 0x10u) + 1u;
    put(rt, self + 0x10u, next);
    give(ctx, next);
}

} // namespace st_08C153C8
} // namespace gt::game

GT_DECOMP(0x08C153C8u, gt::game::st_08C153C8::func_08C153C8, gt::ReturnKind::Word);
GT_DECOMP(0x08C159E4u, gt::game::st_08C153C8::func_08C159E4, gt::ReturnKind::Word);
GT_DECOMP(0x08C15B68u, gt::game::st_08C153C8::func_08C15B68, gt::ReturnKind::Word);
GT_DECOMP(0x08C15FE4u, gt::game::st_08C153C8::func_08C15FE4, gt::ReturnKind::Word);
GT_DECOMP(0x08C19348u, gt::game::st_08C153C8::func_08C19348, gt::ReturnKind::Word);
GT_DECOMP(0x08C1ABE0u, gt::game::st_08C153C8::func_08C1ABE0, gt::ReturnKind::Word);
GT_DECOMP(0x08C1B56Cu, gt::game::st_08C153C8::func_08C1B56C, gt::ReturnKind::Word);
GT_DECOMP(0x08C1C0A4u, gt::game::st_08C153C8::func_08C1C0A4, gt::ReturnKind::Word);
GT_DECOMP(0x08C1C304u, gt::game::st_08C153C8::func_08C1C304, gt::ReturnKind::Word);
GT_DECOMP(0x08C1C4B8u, gt::game::st_08C153C8::func_08C1C4B8, gt::ReturnKind::Word);
GT_DECOMP(0x08C1D980u, gt::game::st_08C153C8::func_08C1D980, gt::ReturnKind::Word);
GT_DECOMP(0x08C1E634u, gt::game::st_08C153C8::func_08C1E634, gt::ReturnKind::Word);
