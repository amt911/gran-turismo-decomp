// Structured rewrites of functions from 08C31FB4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C31FB4 {

using namespace gt::game::structured;

namespace {

// Resolves a { entry, adjust } member function pointer on `object` (already adjusted): an odd adjust means `entry` is a
// vtable offset. The virtual case leaves the slot address in v0, as the original does.
static u32 member_function_669(Runtime &rt, AllegrexContext &ctx, u32 object, u32 adjust, u32 entry) {
    if ((adjust & 1u) == 0u) return entry;
    const u32 slot = word(rt, object) + entry;
    give(ctx, slot);
    return word(rt, slot);
}
// Compares two reference-counted strings (length at data - 0xC): negative when left sorts before right.
static s32 compare_strings_669(Runtime &rt, AllegrexContext &ctx, u32 left, u32 right, u32 left_length, u32 right_length) {
    const u32 shorter = right_length < left_length ? right_length : left_length;
    const s32 difference = signed_of(call(rt, ctx, guest::memcmp, {left, right, shorter}));
    return difference != 0 ? difference : signed_of(left_length - right_length);
}

} // namespace

// Reads two values from the source holder (virtual +0xD8, +0xDC), hands the first to 0x08C31A00(target, value) and
// tail-calls virtual +0x10C of the target's member at +4 with (second, first). a1 = target, a2 = source holder.
void func_08C31FB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    u32 destination, method, first, second;
    {
        GuestFrame frame(ctx, 0x20u);
        u32 object = word(rt, source);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB30B8u});
        first = call_virtual(rt, ctx, object, 0xD8u, {object});
        call(rt, ctx, 0x08C31A00u, {target, first});
        object = word(rt, source);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB30B8u});
        second = call_virtual(rt, ctx, object, 0xDCu, {object, 0u});
        destination = word(rt, target + 4u);
        if (destination == 0u) call(rt, ctx, guest::null_object_check, {0x08CB30B0u});
        method = word(rt, word(rt, destination) + 0x10Cu);
    }
    give(ctx, method);
    tail_call(ctx, method, {destination, second, first});
}

// Unique insert into a tree keyed by (word at key+4, string at key+0). a0 = tree, a1 = key record.
// Returns the node found or created, and in v1 the stack word holding the "inserted" flag byte.
void func_08C34ABC(Runtime &rt, AllegrexContext &ctx) {
    const u32 tree = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    u32 node = word(rt, tree + 8u);
    u32 parent = tree + 4u;
    u32 order = 0u;
    bool less = true;
    if (node != 0u) {
        order = word(rt, key + 4u);
        while (true) {
            const u32 node_order = word(rt, node + 0x14u);
            if (order < node_order) {
                less = true;
            } else if (node_order < order) {
                less = false;
            } else {
                const u32 key_string = word(rt, key);
                const u32 key_length = word(rt, key_string - 0xCu);
                const u32 node_length = word(rt, word(rt, node + 0x10u) - 0xCu);
                less = compare_strings_669(rt, ctx, key_string, word(rt, node + 0x10u), key_length, node_length) < 0;
            }
            const u32 child = word(rt, node + (less ? 8u : 0xCu));
            if (child == 0u) break;
            node = child;
        }
        parent = node;
    }
    // A key that went left may equal the predecessor, unless the parent is the leftmost node.
    bool insert = less && parent == word(rt, tree + 0xCu);
    if (!insert) {
        if (less) node = call(rt, ctx, 0x08B5F174u, {parent});
        const u32 node_order = word(rt, node + 0x14u);
        const u32 key_order = word(rt, key + 4u);
        if (node_order < key_order) {
            insert = true;
        } else if (!(key_order < node_order)) {
            const u32 node_string_first = word(rt, node + 0x10u);
            const u32 key_string = word(rt, key);
            const u32 node_length = word(rt, node_string_first - 0xCu);
            const u32 key_length = word(rt, key_string - 0xCu);
            insert = compare_strings_669(rt, ctx, word(rt, node + 0x10u), key_string, node_length, key_length) < 0;
        }
    }
    if (insert) {
        node = call(rt, ctx, 0x08C34990u, {tree, 0u, parent, key});
        put8(rt, frame.at(0xCu), 1u);
    } else {
        put8(rt, frame.at(0xCu), 0u);
    }
    give_pair(ctx, node, word(rt, frame.at(0xCu)));
}

// Heap sift-down over 12-byte elements { value, string holder, flag byte }, then 0x08C35F34 sifts a copy of *a3 up.
// a0 = heap array, a1 = hole index, a2 = element count, a3 = the element being placed.
void func_08C36114(Runtime &rt, AllegrexContext &ctx) {
    const u32 heap = argument(ctx, 0);
    const u32 start = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 input = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    u32 hole = start;
    u32 child = start * 2u + 2u;
    while (signed_of(child) < signed_of(count)) {
        const u32 right = heap + child * 12u;
        const u32 left_index = child - 1u;
        const u32 left = heap + left_index * 12u;
        u32 right_string = word(rt, right + 4u);
        if (right_string == 0u) call(rt, ctx, guest::null_object_check, {0x08CB39CCu});
        u32 left_string = word(rt, left + 4u);
        s32 right_length = s32_at(rt, right_string + 0x14u);
        if (left_string == 0u) call(rt, ctx, guest::null_object_check, {0x08CB39CCu});
        u32 chosen_index = left_index;
        u32 chosen = left;
        u32 value;
        if (right_length < s32_at(rt, left_string + 0x14u)) {
            value = word(rt, left);
        } else {
            right_string = word(rt, right + 4u);
            if (right_string == 0u) call(rt, ctx, guest::null_object_check, {0x08CB39CCu});
            left_string = word(rt, left + 4u);
            right_length = s32_at(rt, right_string + 0x14u);
            if (left_string == 0u) call(rt, ctx, guest::null_object_check, {0x08CB39CCu});
            if (s32_at(rt, left_string + 0x14u) < right_length) {
                value = word(rt, right);
                chosen_index = child;
                chosen = right;
            } else {
                const u32 right_value = word(rt, right);
                const u32 left_value = word(rt, left);
                if (signed_of(call(rt, ctx, guest::strcmp, {right_value, left_value})) < 0) {
                    value = left_value;
                } else {
                    value = right_value;
                    chosen_index = child;
                    chosen = right;
                }
            }
        }
        const u32 target = heap + hole * 12u;
        put(rt, target, value);
        if (target + 4u != chosen + 4u) call(rt, ctx, guest::holder_reset, {target + 4u, word(rt, chosen + 4u)});
        put8(rt, target + 8u, u8_at(rt, chosen + 8u));
        hole = chosen_index;
        child = chosen_index * 2u + 2u;
    }
    if (count == child) {
        const u32 last_index = child - 1u;
        const u32 last = heap + last_index * 12u;
        const u32 target = heap + hole * 12u;
        put(rt, target, word(rt, last));
        if (target + 4u != last + 4u) call(rt, ctx, guest::holder_reset, {target + 4u, word(rt, last + 4u)});
        put8(rt, target + 8u, u8_at(rt, last + 8u));
        hole = last_index;
    }
    const u32 copy = frame.at(0u);
    const u32 copy_string = frame.at(4u);
    put(rt, copy, word(rt, input));
    call(rt, ctx, 0x08AAE214u, {copy_string, input + 4u});
    put8(rt, frame.at(8u), u8_at(rt, input + 8u));
    call(rt, ctx, 0x08C35F34u, {heap, hole, start, copy, copy_string});
    call(rt, ctx, guest::holder_destroy, {copy_string});
}

// Calls the member function at this+0x14 on *a2, then the one at this+0x1C on its result to get a string, converts it
// with 0x08BE9EEC and stores the holder in a1. a0 = this.
void func_08C37320(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 output = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 adjust = word(rt, self + 0x18u);
    const u32 base = word(rt, holder);
    const u32 entry = word(rt, self + 0x14u);
    const u32 object = base + static_cast<u32>(signed_of(adjust) >> 1);
    const u32 getter = member_function_669(rt, ctx, object, adjust, entry);
    give(ctx, getter);
    const u32 answer = call(rt, ctx, getter, {object, entry, base});
    const u32 next_adjust = word(rt, self + 0x20u);
    const u32 next_object = answer + static_cast<u32>(signed_of(next_adjust) >> 1);
    const u32 next = member_function_669(rt, ctx, next_object, next_adjust, word(rt, self + 0x1Cu));
    give(ctx, (next_adjust & 1u) != 0u ? next_object : 0u);
    call(rt, ctx, next, {frame.at(4u), next_object, answer});
    call(rt, ctx, 0x08BE9EECu, {frame.at(8u), frame.at(4u)});
    if (output != frame.at(8u)) call(rt, ctx, guest::holder_reset, {output, word(rt, frame.at(8u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(8u)});
    const u32 text = word(rt, frame.at(4u));
    const u32 block = text - 0xCu;
    if (block == 0x08D74FD0u) {
        give(ctx, 0x08D74FD0u);
        return;
    }
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {block, frame.at(0u)});
}

// Gets a pair from 0x08AA2854(t0), calls the member function at this+0x14 on *a2 and tail-calls the one at this+0x1C
// on its result with (result, pair). a0 = this.
void func_08C38048(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 2);
    const u32 key = argument(ctx, 4);
    u64 pair;
    u32 result, next_object, next;
    {
        GuestFrame frame(ctx, 0x20u);
        pair = call_wide(rt, ctx, 0x08AA2854u, {key});
        const u32 adjust = word(rt, self + 0x18u);
        const u32 base = word(rt, holder);
        const u32 entry = word(rt, self + 0x14u);
        const u32 object = base + static_cast<u32>(signed_of(adjust) >> 1);
        const u32 getter = member_function_669(rt, ctx, object, adjust, entry);
        result = call(rt, ctx, getter, {object, adjust, entry, getter});
        const u32 next_adjust = word(rt, self + 0x20u);
        give(ctx, next_adjust & 1u);
        next_object = result + static_cast<u32>(signed_of(next_adjust) >> 1);
        next = member_function_669(rt, ctx, next_object, next_adjust, word(rt, self + 0x1Cu));
    }
    tail_call(ctx, next, {next_object, result, static_cast<u32>(pair), static_cast<u32>(pair >> 32)});
}

// Gets a float from 0x08AA2898(t0), calls the member function at this+0x14 on *a2 and ends in the one at this+0x1C on
// its result with (result) and the float. a0 = this.
void func_08C38110(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 2);
    const u32 key = argument(ctx, 4);
    float value;
    u32 result, next_object, next;
    {
        GuestFrame frame(ctx, 0x20u);
        value = call_float(rt, ctx, 0x08AA2898u, {key});
        const u32 adjust = word(rt, self + 0x18u);
        const u32 base = word(rt, holder);
        const u32 entry = word(rt, self + 0x14u);
        const u32 object = base + static_cast<u32>(signed_of(adjust) >> 1);
        const u32 getter = member_function_669(rt, ctx, object, adjust, entry);
        result = call(rt, ctx, getter, {object, adjust, entry, getter});
        const u32 next_adjust = word(rt, self + 0x20u);
        give(ctx, next_adjust & 1u);
        next_object = result + static_cast<u32>(signed_of(next_adjust) >> 1);
        next = member_function_669(rt, ctx, next_object, next_adjust, word(rt, self + 0x1Cu));
    }
    call(rt, ctx, next, {next_object, result}, {value});
}

// Gets a pair from 0x08AA28DC(t0), calls the member function at this+0x14 on *a2 and tail-calls the one at this+0x1C
// on its result with (result, pair). a0 = this.
void func_08C381C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 2);
    const u32 key = argument(ctx, 4);
    u64 pair;
    u32 result, next_object, next;
    {
        GuestFrame frame(ctx, 0x20u);
        pair = call_wide(rt, ctx, 0x08AA28DCu, {key});
        const u32 adjust = word(rt, self + 0x18u);
        const u32 base = word(rt, holder);
        const u32 entry = word(rt, self + 0x14u);
        const u32 object = base + static_cast<u32>(signed_of(adjust) >> 1);
        const u32 getter = member_function_669(rt, ctx, object, adjust, entry);
        result = call(rt, ctx, getter, {object, adjust, entry, getter});
        const u32 next_adjust = word(rt, self + 0x20u);
        give(ctx, next_adjust & 1u);
        next_object = result + static_cast<u32>(signed_of(next_adjust) >> 1);
        next = member_function_669(rt, ctx, next_object, next_adjust, word(rt, self + 0x1Cu));
    }
    tail_call(ctx, next, {next_object, result, static_cast<u32>(pair), static_cast<u32>(pair >> 32)});
}

// Gets a pair from 0x08AA29EC(t0), calls the member function at this+0x14 on *a2 and tail-calls the one at this+0x1C
// on its result with (result, pair). a0 = this.
void func_08C384B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 2);
    const u32 key = argument(ctx, 4);
    u64 pair;
    u32 result, next_object, next;
    {
        GuestFrame frame(ctx, 0x20u);
        pair = call_wide(rt, ctx, 0x08AA29ECu, {key});
        const u32 adjust = word(rt, self + 0x18u);
        const u32 base = word(rt, holder);
        const u32 entry = word(rt, self + 0x14u);
        const u32 object = base + static_cast<u32>(signed_of(adjust) >> 1);
        const u32 getter = member_function_669(rt, ctx, object, adjust, entry);
        result = call(rt, ctx, getter, {object, adjust, entry, getter});
        const u32 next_adjust = word(rt, self + 0x20u);
        give(ctx, next_adjust & 1u);
        next_object = result + static_cast<u32>(signed_of(next_adjust) >> 1);
        next = member_function_669(rt, ctx, next_object, next_adjust, word(rt, self + 0x1Cu));
    }
    tail_call(ctx, next, {next_object, result, static_cast<u32>(pair), static_cast<u32>(pair >> 32)});
}

// Destructor: sets vtable 0x08CD5E30, destroys the holder at +0xC and the base, then tail-calls 0x08A5BC54(this, 0x14, 4).
void func_08C3BDB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        give(ctx, 0x08CD5E30u);
        put(rt, self, 0x08CD5E30u);
        call(rt, ctx, guest::holder_destroy, {self + 0xCu});
        call(rt, ctx, 0x08A5BB5Cu, {self});
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x14u, 4u});
}

// Constructor: base 0x08B1E334(this, a1, a2 & 0xFF), vtable 0x08CD1DB8, field_14 = 0, then tail-calls 0x08B1E1C0(this).
void func_08C3C1F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B1E334u, {self, argument(ctx, 1), argument(ctx, 2) & 0xFFu});
        put(rt, self, 0x08CD1DB8u);
        put(rt, self + 0x14u, 0u);
    }
    give(ctx, 0x08CD1DB8u);
    tail_call(ctx, 0x08B1E1C0u, {self});
}

// Tail-calls virtual +8 of the object at this+0x14; returns 0 when there is none. a0 = this.
void func_08C3CEDC(Runtime &rt, AllegrexContext &ctx) {
    const u32 child = word(rt, argument(ctx, 0) + 0x14u);
    if (child == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 table = word(rt, child);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 8u), {child});
}

// Erases [first, end_of_range) from the buffer: moves the tail down and shrinks the length at +4 by the span in
// whole words. a0 = object, a1 = first, a2 = end of the erased range. Returns first.
void func_08C3D0C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, guest::memmove, {first, second, word(rt, object + 4u) - second});
    const u32 span = (second - first) & ~3u;
    put(rt, object + 4u, word(rt, object + 4u) - span);
    give(ctx, first);
}

} // namespace st_08C31FB4
} // namespace gt::game

GT_DECOMP(0x08C31FB4u, gt::game::st_08C31FB4::func_08C31FB4, gt::ReturnKind::Word);
GT_DECOMP(0x08C34ABCu, gt::game::st_08C31FB4::func_08C34ABC, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C36114u, gt::game::st_08C31FB4::func_08C36114, gt::ReturnKind::Word);
GT_DECOMP(0x08C37320u, gt::game::st_08C31FB4::func_08C37320, gt::ReturnKind::Word);
GT_DECOMP(0x08C38048u, gt::game::st_08C31FB4::func_08C38048, gt::ReturnKind::Word);
GT_DECOMP(0x08C38110u, gt::game::st_08C31FB4::func_08C38110, gt::ReturnKind::Word);
GT_DECOMP(0x08C381C8u, gt::game::st_08C31FB4::func_08C381C8, gt::ReturnKind::Word);
GT_DECOMP(0x08C384B8u, gt::game::st_08C31FB4::func_08C384B8, gt::ReturnKind::Word);
GT_DECOMP(0x08C3BDB0u, gt::game::st_08C31FB4::func_08C3BDB0, gt::ReturnKind::Word);
GT_DECOMP(0x08C3C1F4u, gt::game::st_08C31FB4::func_08C3C1F4, gt::ReturnKind::Word);
GT_DECOMP(0x08C3CEDCu, gt::game::st_08C31FB4::func_08C3CEDC, gt::ReturnKind::Word);
GT_DECOMP(0x08C3D0C8u, gt::game::st_08C31FB4::func_08C3D0C8, gt::ReturnKind::Word);
