// Structured rewrites of functions from 08C36494 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Builds the 0x24-byte object with the given vtable from two word pairs (arguments 2 and 3), wraps it in a holder and hands
// that to 0x08A7C5C8 for the owner (argument 0). Argument 1 goes to the temporary's constructor 0x08A69B3C.
static void make_paired_205(Game &game, u32 owner, u32 a1, u32 pair, u32 other, u32 vtable) {
    Frame frame(game, 0x40u);
    const u32 pointer_slot = frame.at(0u), holder = frame.at(4u), temporary = frame.at(8u);
    const u32 first = word(game, pair), second = word(game, pair + 4u);
    const u32 other_first = word(game, other), other_second = word(game, other + 4u);
    func_08A69B3C(game, temporary, a1);
    const u32 object = func_08A5BC20(game, 0x24u, 4u);
    func_08A80214(game, object, temporary);
    put(game, object, vtable);
    put(game, object + 0x18u, second);
    put(game, object + 0x14u, first);
    put(game, object + 0x20u, other_second);
    put(game, object + 0x1Cu, other_first);
    func_08A69D68(game, temporary);
    put(game, pointer_slot, object);
    func_08A5D414(game, holder, pointer_slot);
    func_08A7C5C8(game, owner, holder);
    gt_core_holder_destroy(game, holder);
}

// Builds a 0x2C-byte object (vtable 0x08CD5690) from a text and three word pairs, wraps it in a holder and hands that to
// 0x08A7C5C8 for the owner. Arguments: owner, text, then pointers to the three pairs.
GT_FUNCTION(0x08C36CE8u, func_08C36CE8, Void, (Game &game, u32 owner, u32 text, u32 pair, u32 second_pair, u32 third_pair)) {
    Frame frame(game, 0x50u);
    const u32 pointer_slot = frame.at(0u), holder = frame.at(4u), temporary = frame.at(8u), owner_slot = frame.at(0x10u);
    put(game, owner_slot, owner);
    const u32 first = word(game, pair), second = word(game, pair + 4u);
    const u32 third = word(game, second_pair);
    const u32 fifth = word(game, third_pair);
    const u32 fourth = word(game, second_pair + 4u);
    const u32 sixth = word(game, third_pair + 4u);
    func_08A69B3C(game, temporary, text);
    const u32 object = func_08A5BC20(game, 0x2Cu, 4u);
    func_08A98220(game, object, temporary);
    put(game, object, 0x08CD5690u);
    put(game, object + 0x18u, second);
    put(game, object + 0x14u, first);
    put(game, object + 0x20u, fourth);
    put(game, object + 0x1Cu, third);
    put(game, object + 0x28u, sixth);
    put(game, object + 0x24u, fifth);
    func_08A69D68(game, temporary);
    put(game, pointer_slot, object);
    func_08A5D414(game, holder, pointer_slot);
    func_08A7C5C8(game, word(game, owner_slot), holder);
    gt_core_holder_destroy(game, holder);
}

// Two bound member calls in a row: argument 1 describes them (+0x14/+0x18 and +0x1C/+0x20: function or vtable offset,
// this-adjustment * 2 | virtual), argument 2 is the first one's object. The second runs on the first's result with
// argument 0 as its output, which is also returned.
GT_FUNCTION(0x08C37540u, func_08C37540, Word, (Game &game, u32 output, u32 binding, u32 base)) {
    Frame frame(game, 0x10u);
    const s32 first_adjust = s32_at(game, binding + 0x18u);
    const u32 first_self = base + static_cast<u32>(first_adjust >> 1);
    const u32 first_field = word(game, binding + 0x14u);
    u32 first_function = first_field;
    if ((first_adjust & 1) != 0) first_function = word(game, word(game, first_self) + first_field);
    const u32 middle = call_pointer(game, first_function, {first_self, first_field, base}).v0;
    const s32 second_adjust = s32_at(game, binding + 0x20u);
    const u32 second_self = middle + static_cast<u32>(second_adjust >> 1);
    u32 second_function;
    if ((second_adjust & 1) != 0) {
        const u32 slot = word(game, binding + 0x1Cu);
        second_function = word(game, word(game, second_self) + slot);
    } else {
        second_function = word(game, binding + 0x1Cu);
    }
    call_pointer(game, second_function, {output, second_self});
    return output;
}

// Writes a 32-bit value (argument 1) as four bytes through the object's virtual +0x108(buffer, 4); the word at object+0x1C
// selects the reversed (high byte first) order.
GT_FUNCTION(0x08C37B5Cu, func_08C37B5C, Word, (Game &game, u32 object, s32 value)) {
    const u32 reversed = word(game, object + 0x1Cu);
    Frame frame(game, 0x20u);
    const u32 buffer = frame.at(0u);
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 byte_index = reversed != 0u ? 3u - i : i;
        put8(game, buffer + i, static_cast<u32>(value >> (byte_index * 8u)));
    }
    return call_virtual(game, object, 0x108u, {object, buffer, 4u, reversed, 4u, 3u}).v0;
}

// Like 0x08C37540 with a temporary as the output: 0x08A76ABC builds it from argument 4, two bound member calls of the
// binding (argument 0) run on the object *argument 2 and fill it, then it is destroyed.
GT_FUNCTION(0x08C37F8Cu, func_08C37F8C, Word, (Game &game, u32 binding, u32, u32 base_pointer, u32, u32 a4)) {
    Frame frame(game, 0x20u);
    const u32 temporary = frame.at(0u);
    func_08A76ABC(game, temporary, a4);
    const u32 first_adjust = word(game, binding + 0x18u);
    const u32 base = word(game, base_pointer);
    const u32 first_field = word(game, binding + 0x14u);
    const u32 first_self = base + static_cast<u32>(signed_of(first_adjust) >> 1);
    u32 first_function = first_field;
    // v0 at the first call is not the target: the slot of a virtual member function, else what 0x08A76ABC left.
    if ((first_adjust & 1u) != 0u) {
        const u32 slot = word(game, first_self) + first_field;
        first_function = word(game, slot);
        low_word_before(game, slot);
    }
    const u32 middle = call_address(game, first_function, {first_self, first_adjust, first_field, first_function}).v0;
    const s32 second_adjust = s32_at(game, binding + 0x20u);
    const u32 second_self = middle + static_cast<u32>(second_adjust >> 1);
    u32 second_function;
    if ((second_adjust & 1) != 0) {
        const u32 slot = word(game, binding + 0x1Cu);
        second_function = word(game, word(game, second_self) + slot);
    } else {
        second_function = word(game, binding + 0x1Cu);
    }
    call_pointer(game, second_function, {second_self, temporary});
    return gt_core_holder_destroy(game, temporary);
}

// Builds the paired object with vtable 0x08CD5968 (see make_paired_205): owner, text, two word pairs.
GT_FUNCTION(0x08C39000u, func_08C39000, Void, (Game &game, u32 owner, u32 a1, u32 pair, u32 other)) {
    make_paired_205(game, owner, a1, pair, other, 0x08CD5968u);
}

// Builds the paired object with vtable 0x08CD5C80 (see make_paired_205): owner, text, two word pairs.
GT_FUNCTION(0x08C3B134u, func_08C3B134, Void, (Game &game, u32 owner, u32 a1, u32 pair, u32 other)) {
    make_paired_205(game, owner, a1, pair, other, 0x08CD5C80u);
}

// Destroys the holders (4 bytes each) in [first, last).
GT_FUNCTION(0x08C3BACCu, func_08C3BACC, Void, (Game &game, u32 first, u32 last, u32)) {
    Frame frame(game, 0x10u);
    for (u32 cursor = first; cursor != last; cursor += 4u) {
        gt_core_holder_destroy(game, cursor);
    }
}

// Inserts a copy of *value (argument 2) at position (argument 1) in the vector of holders (argument 0: begin, end,
// capacity end), shifting in place when there is room and reallocating to twice the size otherwise.
GT_FUNCTION(0x08C3BBB8u, func_08C3BBB8, Void, (Game &game, u32 vector, u32 position, u32 value)) {
    Frame frame(game, 0x30u);
    u32 end = word(game, vector + 4u);
    if (end != word(game, vector + 8u)) {
        if (end != 0u) {
            func_08AB6F6C(game, end, end - 4u);
            end = word(game, vector + 4u);
        }
        put(game, vector + 4u, end + 4u);
        const u32 copy = frame.at(4u);
        func_08AB6F6C(game, copy, value);
        const u32 new_end = word(game, vector + 4u);
        u32 source = new_end - 8u;
        const s32 count = signed_of(source - position) >> 2;
        u32 target = new_end - 8u;
        for (s32 i = 0; i < count; ++i) {
            source -= 4u;
            if (target != source) gt_core_holder_reset(game, target, word(game, source));
            target -= 4u;
        }
        const u32 copied = word(game, copy);
        if (position != copy) gt_core_holder_reset(game, position, copied);
        gt_core_holder_destroy(game, copy);
        return;
    }
    u32 size = static_cast<u32>(signed_of(end - word(game, vector)) >> 2);
    if (size == 0x3FFFFFFFu) {
        size = static_cast<u32>(func_08B5ADDC(game, 0x08CB425Cu));
    }
    u32 bytes = 4u;
    if (size != 0u) {
        const u32 doubled = size * 2u;
        bytes = doubled < size ? 0xFFFFFFFCu : doubled * 4u;
    }
    const u32 storage = func_08A5BC20(game, bytes, 4u);
    const u32 middle = func_08C3BB54(game, word(game, vector), position, storage);
    if (middle != 0u) func_08AB6F6C(game, middle, value);
    const u32 moved_end = func_08C3BB54(game, position, word(game, vector + 4u), middle + 4u);
    func_08C3BB10(game, word(game, vector), word(game, vector + 4u), frame.at(0u));
    const u32 old_begin = word(game, vector);
    if (old_begin != 0u) func_08A5BC54(game, old_begin);
    const u32 capacity_end = storage + bytes;
    put(game, vector + 8u, capacity_end);
    put(game, vector + 4u, moved_end);
    put(game, vector, storage);
}

// Destructor of the object at argument 0: destroys and frees the vector at +0x14, then the base part (vtable 0x08CD5E30,
// holder at +0xC, 0x08A5BB5C).
GT_FUNCTION(0x08C3BF2Cu, func_08C3BF2C, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    const u32 vector = object + 0x14u;
    put(game, object, 0x08CD5E80u);
    func_08C351DC(game, word(game, vector), word(game, vector + 4u), frame.at(0u));
    const u32 begin = word(game, vector);
    if (begin != 0u) func_08A5BC54(game, begin);
    put(game, object, 0x08CD5E30u);
    gt_core_holder_destroy(game, object + 0xCu);
    return func_08A5BB5C(game, object);
}

// Sift-down of a heap of (word, float key) pairs: base, hole index, length, pointer to the pair to place. The larger child
// moves up into the hole until the bottom, then 0x08C3E628 pushes the pair up from there.
GT_FUNCTION(0x08C3E6F0u, func_08C3E6F0, Void, (Game &game, u32 base, u32 top, s32 length, u32 pair)) {
    Frame frame(game, 0x20u);
    const u32 value = frame.at(0u);
    const float key = float_at(game, pair + 4u);
    const u32 payload = word(game, pair);
    u32 child = top * 2u + 2u;
    put_float(game, value + 4u, key);
    put(game, value, payload);
    u32 hole = top;
    u32 last_address = top * 2u;  // what v0 holds when 0x08C3E628 starts
    while (signed_of(child) < length) {
        const u32 left = child - 1u;
        const float left_key = float_at(game, base + left * 8u + 4u);
        const float right_key = float_at(game, base + child * 8u + 4u);
        const u32 larger = right_key < left_key ? left : child;
        const u32 high = word(game, base + larger * 8u + 4u), low = word(game, base + larger * 8u);
        last_address = base + hole * 8u;
        put(game, last_address + 4u, high);
        put(game, last_address, low);
        hole = larger;
        child = larger * 2u + 2u;
    }
    if (length == signed_of(child)) {
        const u32 only = child - 1u;
        last_address = base + only * 8u;
        const u32 high = word(game, last_address + 4u), low = word(game, last_address);
        put(game, base + hole * 8u + 4u, high);
        put(game, base + hole * 8u, low);
        hole = only;
    }
    func_08C3E628(game, base, hole, top, value);
}

} // namespace gt::game
