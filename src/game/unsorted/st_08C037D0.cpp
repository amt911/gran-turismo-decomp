// Structured rewrites of functions from 08C037D0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C037D0 {

using namespace gt::game::structured;

namespace {

// The function a member pointer (`adjust`, `function`) names on `object`: virtual when the low bit of adjust is set.
static u32 member_function_r312(Runtime &rt, u32 object, u32 adjust, u32 function) {
    if ((adjust & 1u) == 0u) return function;
    const u32 target = object + static_cast<u32>(signed_of(adjust) >> 1);
    return word(rt, word(rt, target) + function);
}

} // namespace

// Calls two member pointers of self (+0x14/+0x18 on holder[0], then +0x1C/+0x20 on its answer, into a temporary), builds a string
// from that temporary and assigns it to `out`. a0 = self, a1 = out, a2 = holder.
void func_08C037D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 output = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 adjust = word(rt, self + 0x18u);
    const u32 object = word(rt, holder);
    const u32 function = word(rt, self + 0x14u);
    const u32 receiver = object + static_cast<u32>(signed_of(adjust) >> 1);
    const u32 answer = call_pointer(rt, ctx, member_function_r312(rt, object, adjust, function), {receiver, function, object});
    const u32 second_adjust = word(rt, self + 0x20u);
    const u32 second_function = word(rt, self + 0x1Cu);
    const u32 second_receiver = answer + static_cast<u32>(signed_of(second_adjust) >> 1);
    call_pointer(rt, ctx, member_function_r312(rt, answer, second_adjust, second_function), {frame.at(4u), second_receiver, answer});
    call(rt, ctx, 0x08BE9EECu, {frame.at(8u), frame.at(4u)});
    const u32 text = word(rt, frame.at(8u));
    if (output != frame.at(8u)) call(rt, ctx, guest::holder_reset, {output, text});
    call(rt, ctx, guest::holder_destroy, {frame.at(8u)});
    const u32 characters = word(rt, frame.at(4u));
    const u32 header = characters - 0xCu;
    if (header == 0x08D74FD0u) {
        give(ctx, 0x08D74FD0u);  // the shared empty string is not released
        return;
    }
    if (signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
}

// Erases the 0x60-byte element at a1 from the vector a0: the later ones move down, the last is destroyed. Gives back a1.
void func_08C111CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    u32 end = word(rt, vector + 4u);
    u32 source = position + 0x60u;
    const bool is_last = source == end;
    put(rt, frame.at(0u), position);
    if (!is_last) {
        // The exact division by 0x60 as compiled (shift, then the inverse of 3): a rest gives another count.
        const s32 count = signed_of(static_cast<u32>(signed_of(end - source) >> 5) * 0xAAAAAAABu);
        if (count > 0) {
            u32 destination = position;
            for (s32 index = 0; index != count; ++index) {
                const u32 field_4 = word(rt, source + 4u);
                const u32 field_8 = word(rt, source + 8u);
                const float x = float_at(rt, source + 0xCu);
                const float y = float_at(rt, source + 0x10u);
                const float z = float_at(rt, source + 0x14u);
                const float w = float_at(rt, source + 0x18u);
                const float extra = float_at(rt, source + 0x1Cu);
                put(rt, destination + 4u, field_4);
                put(rt, destination + 8u, field_8);
                put_float(rt, destination + 0xCu, x);
                put_float(rt, destination + 0x10u, y);
                put_float(rt, destination + 0x14u, z);
                put_float(rt, destination + 0x18u, w);
                put_float(rt, destination + 0x1Cu, extra);
                for (u32 offset = 0x20u; offset <= 0x40u; offset += 0x20u) {
                    const u32 to = destination + offset;
                    const u32 from = source + offset;
                    if (to != from) {
                        call(rt, ctx, 0x089641C4u, {to, from});
                        put(rt, to + 0x10u, word(rt, from + 0x10u));
                    }
                }
                source += 0x60u;
                destination += 0x60u;
            }
            end = word(rt, vector + 4u);
        }
    }
    const u32 last = end - 0x60u;
    put(rt, vector + 4u, last);
    call_virtual(rt, ctx, last, 0u, {last});
    give(ctx, word(rt, frame.at(0u)));
}

// vector<char>::insert(vector, position, pointer to the byte): vector is {begin, end, capacity end}. With room the tail
// moves up by one in place; without it the buffer is doubled, copied around the new byte and the old one freed.
void func_08C24AEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    u32 end = word(rt, vector + 4u);
    if (end != word(rt, vector + 8u)) {
        u32 old_end = 0u;
        if (end != 0u) {
            put8(rt, end, u8_at(rt, end - 1u));
            end = word(rt, vector + 4u);
            old_end = end;
        }
        put(rt, vector + 4u, end + 1u);
        const u32 count = old_end - 1u - position;
        const u32 byte = u8_at(rt, source);
        call(rt, ctx, guest::memmove, {old_end - count, position, count});
        put8(rt, position, byte);
        return;
    }
    u32 size = end - word(rt, vector);
    if (size == 0xFFFFFFFFu) {
        call(rt, ctx, 0x08B5ADDCu, {0x08CB09FCu});
        size = argument(ctx, 0);  // the original goes on with whatever the callee left in that register
    }
    u32 bytes = 1u;
    if (size != 0u) {
        bytes = size << 1;
        if (bytes < size) bytes = 0xFFFFFFFFu;
    }
    const u32 buffer = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    const u32 gap = call(rt, ctx, 0x08C24A38u, {word(rt, vector), position, buffer, frame.at(2u)});
    if (gap != 0u) put8(rt, gap, u8_at(rt, source));
    const u32 new_end = call(rt, ctx, 0x08C24A38u, {position, word(rt, vector + 4u), gap + 1u, frame.at(1u)});
    call(rt, ctx, 0x08C24A18u, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
    const u32 old_buffer = word(rt, vector);
    const u32 old_capacity_end = word(rt, vector + 8u);
    if (old_buffer != 0u) call(rt, ctx, 0x08A5BC54u, {old_buffer, old_capacity_end - old_buffer, 4u});
    give(ctx, buffer + bytes);
    put(rt, vector + 8u, buffer + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, buffer);
}

// Heap sift of holders: in `array` of `length`, moves the hole at index `start` down to a leaf, taking the child the
// comparator object (fifth argument, virtual +8) picks, then 0x08C2EA68 pushes a copy of `value` up from there.
void func_08C2EB94(Runtime &rt, AllegrexContext &ctx) {
    const u32 array = argument(ctx, 0);
    const u32 start = argument(ctx, 1);
    const u32 length = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    const u32 comparator = argument(ctx, 4);
    GuestFrame frame(ctx, 0x50u);
    put(rt, frame.at(0x10u), value);
    u32 hole = start;
    u32 right = start * 2u + 2u;
    while (signed_of(right) < signed_of(length)) {
        const u32 left = right - 1u;
        u32 child_slot = array + left * 4u;
        const u32 right_slot = array + right * 4u;
        u32 child = right;
        if (call_virtual(rt, ctx, comparator, 8u, {comparator, right_slot, child_slot}) != 0u) {
            child = left;
        } else {
            child_slot = right_slot;
        }
        const u32 hole_slot = array + hole * 4u;
        hole = child;
        if (hole_slot != child_slot) call(rt, ctx, guest::holder_reset, {hole_slot, word(rt, child_slot)});
        right = child * 2u + 2u;
    }
    if (length == right) {
        const u32 left = right - 1u;
        const u32 left_slot = array + left * 4u;
        const u32 hole_slot = array + hole * 4u;
        if (hole_slot != left_slot) call(rt, ctx, guest::holder_reset, {hole_slot, word(rt, left_slot)});
        hole = left;
    }
    call(rt, ctx, 0x08A76ABCu, {frame.at(0u), word(rt, frame.at(0x10u))});
    call(rt, ctx, 0x08C2EA68u, {array, hole, start, frame.at(0u), comparator});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Unique insert into a tree keyed by (word at key+4, string at key+0). a0 = tree, a1 = key record.
// Returns the node found or created, and in v1 the stack word holding the "inserted" flag byte.
void func_08C34ABC(Runtime &rt, AllegrexContext &ctx) {
    const u32 tree = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    u32 node = word(rt, tree + 8u);
    u32 parent = tree + 4u;
    bool less = true;
    if (node != 0u) {
        const u32 order = word(rt, key + 4u);
        while (true) {
            const u32 node_order = word(rt, node + 0x14u);
            if (order < node_order) {
                less = true;
            } else if (node_order < order) {
                less = false;
            } else {
                const u32 key_string = word(rt, key);
                const u32 key_length = word(rt, key_string - 0xCu);
                put(rt, frame.at(4u), key_length);
                const u32 node_length = word(rt, word(rt, node + 0x10u) - 0xCu);
                put(rt, frame.at(0u), node_length);
                const u32 shorter = word(rt, frame.at(node_length < key_length ? 0u : 4u));
                s32 difference = signed_of(call(rt, ctx, guest::memcmp, {key_string, word(rt, node + 0x10u), shorter}));
                if (difference == 0) difference = signed_of(key_length - node_length);
                less = difference < 0;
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
            const u32 node_string = word(rt, node + 0x10u);
            const u32 key_string = word(rt, key);
            const u32 node_length = word(rt, node_string - 0xCu);
            put(rt, frame.at(0u), node_length);
            const u32 key_length = word(rt, key_string - 0xCu);
            put(rt, frame.at(4u), key_length);
            const u32 shorter = word(rt, frame.at(key_length < node_length ? 4u : 0u));
            s32 difference = signed_of(call(rt, ctx, guest::memcmp, {word(rt, node + 0x10u), key_string, shorter}));
            if (difference == 0) difference = signed_of(node_length - key_length);
            insert = difference < 0;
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

// Compares the word at +8 of the object at a0 with a value of record a1: 0x08B1AC1C(record + 0x14) when the words at
// record + 0x14 and record + 4 differ, else 0. Returns 1 when equal, else 0.
void func_08C4F420(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 at_14 = word(rt, record + 0x14u);
    const u32 at_4 = word(rt, record + 4u);
    u32 value = 0u;
    if (at_14 != at_4) value = call(rt, ctx, 0x08B1AC1Cu, {record + 0x14u, 0u});
    give(ctx, value == word(rt, object + 8u) ? 1u : 0u);
}

} // namespace st_08C037D0
} // namespace gt::game

GT_DECOMP(0x08C037D0u, gt::game::st_08C037D0::func_08C037D0, gt::ReturnKind::Word);
GT_DECOMP(0x08C111CCu, gt::game::st_08C037D0::func_08C111CC, gt::ReturnKind::Word);
GT_DECOMP(0x08C24AECu, gt::game::st_08C037D0::func_08C24AEC, gt::ReturnKind::Word);
GT_DECOMP(0x08C2EB94u, gt::game::st_08C037D0::func_08C2EB94, gt::ReturnKind::Word);
GT_DECOMP(0x08C34ABCu, gt::game::st_08C037D0::func_08C34ABC, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C4F420u, gt::game::st_08C037D0::func_08C4F420, gt::ReturnKind::Word);
