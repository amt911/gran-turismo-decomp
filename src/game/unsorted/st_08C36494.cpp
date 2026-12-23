// Structured rewrites of functions from 08C36494 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C36494 {

using namespace gt::game::structured;

namespace {

// Builds the 0x24-byte object with the given vtable from two word pairs (arguments 2 and 3), wraps it in a holder and hands
// that to 0x08A7C5C8 for the owner (argument 0). Argument 1 goes to the temporary's constructor 0x08A69B3C.
static void make_paired_205(Runtime &rt, AllegrexContext &ctx, u32 vtable) {
    const u32 owner = argument(ctx, 0);
    const u32 pair = argument(ctx, 2);
    const u32 other = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    const u32 pointer_slot = frame.at(0u), holder = frame.at(4u), temporary = frame.at(8u);
    const u32 first = word(rt, pair), second = word(rt, pair + 4u);
    const u32 other_first = word(rt, other), other_second = word(rt, other + 4u);
    call(rt, ctx, 0x08A69B3Cu, {temporary, argument(ctx, 1), pair, other});
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x24u, 4u});
    call(rt, ctx, 0x08A80214u, {object, temporary});
    put(rt, object, vtable);
    put(rt, object + 0x18u, second);
    put(rt, object + 0x14u, first);
    put(rt, object + 0x20u, other_second);
    put(rt, object + 0x1Cu, other_first);
    give(ctx, second);
    call(rt, ctx, 0x08A69D68u, {temporary, first, 0x08B80000u});
    put(rt, pointer_slot, object);
    call(rt, ctx, 0x08A5D414u, {holder, pointer_slot});
    call(rt, ctx, 0x08A7C5C8u, {owner, holder});
    call(rt, ctx, guest::holder_destroy, {holder});
}

} // namespace

// Builds a 0x2C-byte object (vtable 0x08CD5690) from a text and three word pairs, wraps it in a holder and hands that to
// 0x08A7C5C8 for the owner. Arguments: owner, text, then pointers to the three pairs.
void func_08C36CE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    const u32 pair = argument(ctx, 2);
    const u32 second_pair = argument(ctx, 3);
    const u32 third_pair = argument(ctx, 4);
    GuestFrame frame(ctx, 0x50u);
    const u32 pointer_slot = frame.at(0u), holder = frame.at(4u), temporary = frame.at(8u), owner_slot = frame.at(0x10u);
    put(rt, owner_slot, owner);
    const u32 first = word(rt, pair), second = word(rt, pair + 4u);
    const u32 third = word(rt, second_pair);
    const u32 fifth = word(rt, third_pair);
    const u32 fourth = word(rt, second_pair + 4u);
    const u32 sixth = word(rt, third_pair + 4u);
    call(rt, ctx, 0x08A69B3Cu, {temporary, text, pair, second_pair, third_pair});
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x2Cu, 4u});
    call(rt, ctx, 0x08A98220u, {object, temporary});
    put(rt, object, 0x08CD5690u);
    put(rt, object + 0x18u, second);
    put(rt, object + 0x14u, first);
    put(rt, object + 0x20u, fourth);
    put(rt, object + 0x1Cu, third);
    put(rt, object + 0x28u, sixth);
    put(rt, object + 0x24u, fifth);
    give(ctx, second);
    call(rt, ctx, 0x08A69D68u, {temporary, first, 0x08B80000u});
    put(rt, pointer_slot, object);
    call(rt, ctx, 0x08A5D414u, {holder, pointer_slot});
    call(rt, ctx, 0x08A7C5C8u, {word(rt, owner_slot), holder});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Two bound member calls in a row: argument 1 describes them (+0x14/+0x18 and +0x1C/+0x20: function or vtable offset,
// this-adjustment * 2 | virtual), argument 2 is the first one's object. The second runs on the first's result with
// argument 0 as its output, which is also returned.
void func_08C37540(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const u32 binding = argument(ctx, 1);
    const u32 base = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const s32 first_adjust = s32_at(rt, binding + 0x18u);
    const u32 first_self = base + static_cast<u32>(first_adjust >> 1);
    const u32 first_field = word(rt, binding + 0x14u);
    u32 first_function = first_field;
    if ((first_adjust & 1) != 0) first_function = word(rt, word(rt, first_self) + first_field);
    const u32 middle = call_pointer(rt, ctx, first_function, {first_self, first_field, base});
    const s32 second_adjust = s32_at(rt, binding + 0x20u);
    const u32 second_self = middle + static_cast<u32>(second_adjust >> 1);
    u32 second_function;
    if ((second_adjust & 1) != 0) {
        const u32 slot = word(rt, binding + 0x1Cu);
        second_function = word(rt, word(rt, second_self) + slot);
    } else {
        second_function = word(rt, binding + 0x1Cu);
    }
    call_pointer(rt, ctx, second_function, {output, second_self});
    give(ctx, output);
}

// Writes a 32-bit value (argument 1) as four bytes through the object's virtual +0x108(buffer, 4); the word at object+0x1C
// selects the reversed (high byte first) order.
void func_08C37B5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const s32 value = signed_of(argument(ctx, 1));
    const u32 reversed = word(rt, object + 0x1Cu);
    GuestFrame frame(ctx, 0x20u);
    const u32 buffer = frame.at(0u);
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 byte_index = reversed != 0u ? 3u - i : i;
        put8(rt, buffer + i, static_cast<u32>(value >> (byte_index * 8u)));
    }
    call_virtual(rt, ctx, object, 0x108u, {object, buffer, 4u, reversed, 4u, 3u});
}

// Like 0x08C37540 with a temporary as the output: 0x08A76ABC builds it from argument 4, two bound member calls of the
// binding (argument 0) run on the object *argument 2 and fill it, then it is destroyed.
void func_08C37F8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 binding = argument(ctx, 0);
    const u32 base_pointer = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 temporary = frame.at(0u);
    call(rt, ctx, 0x08A76ABCu, {temporary, argument(ctx, 4)});
    const u32 first_adjust = word(rt, binding + 0x18u);
    const u32 base = word(rt, base_pointer);
    const u32 first_field = word(rt, binding + 0x14u);
    const u32 first_self = base + static_cast<u32>(signed_of(first_adjust) >> 1);
    u32 first_function = first_field;
    if ((first_adjust & 1u) != 0u) first_function = word(rt, word(rt, first_self) + first_field);
    const u32 middle = call_pointer(rt, ctx, first_function, {first_self, first_adjust, first_field, first_function});
    const s32 second_adjust = s32_at(rt, binding + 0x20u);
    const u32 second_self = middle + static_cast<u32>(second_adjust >> 1);
    u32 second_function;
    if ((second_adjust & 1) != 0) {
        const u32 slot = word(rt, binding + 0x1Cu);
        second_function = word(rt, word(rt, second_self) + slot);
    } else {
        second_function = word(rt, binding + 0x1Cu);
    }
    call_pointer(rt, ctx, second_function, {second_self, temporary});
    call(rt, ctx, guest::holder_destroy, {temporary});
}

// Builds the paired object with vtable 0x08CD5968 (see make_paired_205): owner, text, two word pairs.
void func_08C39000(Runtime &rt, AllegrexContext &ctx) {
    make_paired_205(rt, ctx, 0x08CD5968u);
}

// Builds the paired object with vtable 0x08CD5C80 (see make_paired_205): owner, text, two word pairs.
void func_08C3B134(Runtime &rt, AllegrexContext &ctx) {
    make_paired_205(rt, ctx, 0x08CD5C80u);
}

// Destroys the holders (4 bytes each) in [first, last).
void func_08C3BACC(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    for (u32 cursor = first; cursor != last; cursor += 4u) {
        call(rt, ctx, guest::holder_destroy, {cursor});
    }
}

// Inserts a copy of *value (argument 2) at position (argument 1) in the vector of holders (argument 0: begin, end,
// capacity end), shifting in place when there is room and reallocating to twice the size otherwise.
void func_08C3BBB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    u32 end = word(rt, vector + 4u);
    if (end != word(rt, vector + 8u)) {
        if (end != 0u) {
            call(rt, ctx, 0x08AB6F6Cu, {end, end - 4u});
            end = word(rt, vector + 4u);
        }
        put(rt, vector + 4u, end + 4u);
        const u32 copy = frame.at(4u);
        call(rt, ctx, 0x08AB6F6Cu, {copy, value});
        const u32 new_end = word(rt, vector + 4u);
        u32 source = new_end - 8u;
        const s32 count = signed_of(source - position) >> 2;
        u32 target = new_end - 8u;
        for (s32 i = 0; i < count; ++i) {
            source -= 4u;
            if (target != source) call(rt, ctx, guest::holder_reset, {target, word(rt, source)});
            target -= 4u;
        }
        const u32 copied = word(rt, copy);
        if (position != copy) call(rt, ctx, guest::holder_reset, {position, copied});
        call(rt, ctx, guest::holder_destroy, {copy});
        return;
    }
    u32 size = static_cast<u32>(signed_of(end - word(rt, vector)) >> 2);
    if (size == 0x3FFFFFFFu) {
        give(ctx, size);
        size = call(rt, ctx, 0x08B5ADDCu, {0x08CB425Cu});
    }
    u32 bytes = 4u;
    if (size != 0u) {
        const u32 doubled = size * 2u;
        bytes = doubled < size ? 0xFFFFFFFCu : doubled * 4u;
    }
    const u32 storage = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    const u32 middle = call(rt, ctx, 0x08C3BB54u, {word(rt, vector), position, storage, frame.at(2u)});
    if (middle != 0u) call(rt, ctx, 0x08AB6F6Cu, {middle, value});
    const u32 moved_end = call(rt, ctx, 0x08C3BB54u, {position, word(rt, vector + 4u), middle + 4u, frame.at(1u)});
    call(rt, ctx, 0x08C3BB10u, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
    const u32 old_begin = word(rt, vector);
    const s32 old_capacity = signed_of(word(rt, vector + 8u) - old_begin) >> 2;
    if (old_begin != 0u) call(rt, ctx, 0x08A5BC54u, {old_begin, static_cast<u32>(old_capacity) * 4u, 4u});
    const u32 capacity_end = storage + bytes;
    put(rt, vector + 8u, capacity_end);
    put(rt, vector + 4u, moved_end);
    put(rt, vector, storage);
    give(ctx, capacity_end);
}

// Destructor of the object at argument 0: destroys and frees the vector at +0x14, then the base part (vtable 0x08CD5E30,
// holder at +0xC, 0x08A5BB5C).
void func_08C3BF2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 vector = object + 0x14u;
    put(rt, object, 0x08CD5E80u);
    call(rt, ctx, 0x08C351DCu, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
    const u32 begin = word(rt, vector);
    const s32 capacity = signed_of(word(rt, vector + 8u) - begin) >> 2;
    if (begin != 0u) call(rt, ctx, 0x08A5BC54u, {begin, static_cast<u32>(capacity) * 4u, 4u});
    put(rt, object, 0x08CD5E30u);
    give(ctx, 0x08CD5E30u);
    call(rt, ctx, guest::holder_destroy, {object + 0xCu});
    call(rt, ctx, 0x08A5BB5Cu, {object});
}

// Heap sort of the 8-byte pairs in [first, last): the top goes to the end and 0x08C3E380 sifts the pair it displaced into
// the smaller heap.
void func_08C3E450(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    u32 last = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    s32 bytes = signed_of(last - first);
    while (bytes >= 16) {
        last -= 8u;
        const u32 top_low = word(rt, first), top_high = word(rt, first + 4u);
        const u32 low = word(rt, last), high = word(rt, last + 4u);
        put(rt, last, top_low);
        bytes -= 8;
        put(rt, last + 4u, top_high);
        call(rt, ctx, 0x08C3E380u, {first, 0u, static_cast<u32>(bytes >> 3), 0u, low, high, last});
    }
    give(ctx, 1u);  // the failed `size < 16` test
}

// Sift-down of a heap of (word, float key) pairs: base, hole index, length, pointer to the pair to place. The larger child
// moves up into the hole until the bottom, then 0x08C3E628 pushes the pair up from there.
void func_08C3E6F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = argument(ctx, 0);
    const u32 top = argument(ctx, 1);
    const s32 length = signed_of(argument(ctx, 2));
    const u32 pair = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 value = frame.at(0u);
    const float key = float_at(rt, pair + 4u);
    const u32 payload = word(rt, pair);
    u32 child = top * 2u + 2u;
    put_float(rt, value + 4u, key);
    put(rt, value, payload);
    u32 hole = top;
    u32 last_address = top * 2u;  // what v0 holds when 0x08C3E628 starts
    while (signed_of(child) < length) {
        const u32 left = child - 1u;
        const float left_key = float_at(rt, base + left * 8u + 4u);
        const float right_key = float_at(rt, base + child * 8u + 4u);
        const u32 larger = right_key < left_key ? left : child;
        const u32 high = word(rt, base + larger * 8u + 4u), low = word(rt, base + larger * 8u);
        last_address = base + hole * 8u;
        put(rt, last_address + 4u, high);
        put(rt, last_address, low);
        hole = larger;
        child = larger * 2u + 2u;
    }
    if (length == signed_of(child)) {
        const u32 only = child - 1u;
        last_address = base + only * 8u;
        const u32 high = word(rt, last_address + 4u), low = word(rt, last_address);
        put(rt, base + hole * 8u + 4u, high);
        put(rt, base + hole * 8u, low);
        hole = only;
    }
    give(ctx, last_address);
    call(rt, ctx, 0x08C3E628u, {base, hole, top, value});
}

} // namespace st_08C36494
} // namespace gt::game

GT_DECOMP(0x08C36CE8u, gt::game::st_08C36494::func_08C36CE8, gt::ReturnKind::Word);
GT_DECOMP(0x08C37540u, gt::game::st_08C36494::func_08C37540, gt::ReturnKind::Word);
GT_DECOMP(0x08C37B5Cu, gt::game::st_08C36494::func_08C37B5C, gt::ReturnKind::Word);
GT_DECOMP(0x08C37F8Cu, gt::game::st_08C36494::func_08C37F8C, gt::ReturnKind::Word);
GT_DECOMP(0x08C39000u, gt::game::st_08C36494::func_08C39000, gt::ReturnKind::Word);
GT_DECOMP(0x08C3B134u, gt::game::st_08C36494::func_08C3B134, gt::ReturnKind::Word);
GT_DECOMP(0x08C3BACCu, gt::game::st_08C36494::func_08C3BACC, gt::ReturnKind::Word);
GT_DECOMP(0x08C3BBB8u, gt::game::st_08C36494::func_08C3BBB8, gt::ReturnKind::Word);
GT_DECOMP(0x08C3BF2Cu, gt::game::st_08C36494::func_08C3BF2C, gt::ReturnKind::Word);
GT_DECOMP(0x08C3E450u, gt::game::st_08C36494::func_08C3E450, gt::ReturnKind::Word);
GT_DECOMP(0x08C3E6F0u, gt::game::st_08C36494::func_08C3E6F0, gt::ReturnKind::Word);
