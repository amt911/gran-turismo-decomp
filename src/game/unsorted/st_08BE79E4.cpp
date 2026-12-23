// Structured rewrites of functions from 08BE79E4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BE79E4 {

using namespace gt::game::structured;

namespace {

// Copies one 0x60-byte record: the words +4..+0x1C, the vtable at +0 and the two sub-records at +0x20 and +0x40 (each
// through 0x0896418C, followed by its word at +0x10). Leaves the last word copied in v0.
static void copy_record_149(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 source) {
    u32 fields[7];
    for (u32 i = 0u; i < 7u; ++i) fields[i] = word(rt, source + 4u + i * 4u);
    for (u32 i = 0u; i < 7u; ++i) put(rt, destination + 4u + i * 4u, fields[i]);
    put(rt, destination, 0x08CCFF88u);
    call(rt, ctx, 0x0896418Cu, {destination + 0x20u, source + 0x20u});
    put(rt, destination + 0x30u, word(rt, source + 0x30u));
    call(rt, ctx, 0x0896418Cu, {destination + 0x40u, source + 0x40u});
    const u32 last = word(rt, source + 0x50u);
    put(rt, destination + 0x50u, last);
    give(ctx, last);
}

// Calls the two pointers to member functions held by `self` ({adjust, member} at +0x14 and at +0x1C), the second on what
// the first returned, starting from the object `base`.
static void call_member_chain_149(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 base = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 member = word(rt, self + 0x18u);
    const u32 adjust = word(rt, self + 0x14u);
    const u32 object = base + static_cast<u32>(signed_of(member) >> 1);
    u32 target = adjust;
    u32 slot_address = 0u;
    if ((member & 1u) != 0u) {
        slot_address = word(rt, object) + adjust;
        target = word(rt, slot_address);
    }
    give(ctx, slot_address);
    const u32 result = call(rt, ctx, target, {object, base, adjust, target});
    const u32 next_member = word(rt, self + 0x20u);
    const u32 next_object = result + static_cast<u32>(signed_of(next_member) >> 1);
    u32 next_target;
    if ((next_member & 1u) != 0u) {
        const u32 next_adjust = word(rt, self + 0x1Cu);
        next_target = word(rt, word(rt, next_object) + next_adjust);
    } else {
        next_target = word(rt, self + 0x1Cu);
    }
    call_pointer(rt, ctx, next_target, {next_object, result});
}

// Builds a 0x2C-byte object with the given vtable from a text, a {function, value} pair and two more pairs of words, and
// hands a shared pointer to it to `self`.
static void add_bound_item_149(Runtime &rt, AllegrexContext &ctx, u32 vtable) {
    const u32 self = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    const u32 pair = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 fourth = argument(ctx, 4);
    GuestFrame frame(ctx, 0x50u);
    const u32 name = frame.at(8u);
    const u32 holder = frame.at(4u);
    put(rt, frame.at(0x10u), self);
    const u32 function = word(rt, pair);
    const u32 adjust = word(rt, pair + 4u);
    const u32 third_first = word(rt, third);
    const u32 fourth_first = word(rt, fourth);
    const u32 third_second = word(rt, third + 4u);
    const u32 fourth_second = word(rt, fourth + 4u);
    call(rt, ctx, 0x08A69B3Cu, {name, text});
    const u32 item = call(rt, ctx, 0x08A5BC20u, {0x2Cu, 4u});
    call(rt, ctx, 0x08A98220u, {item, name});
    put(rt, item, vtable);
    put(rt, item + 0x18u, adjust);
    put(rt, item + 0x14u, function);
    put(rt, item + 0x20u, third_second);
    put(rt, item + 0x1Cu, third_first);
    put(rt, item + 0x28u, fourth_second);
    put(rt, item + 0x24u, fourth_first);
    call(rt, ctx, 0x08A69D68u, {name, function});
    put(rt, frame.at(0u), item);
    call(rt, ctx, 0x08A5D414u, {holder, frame.at(0u)});
    call(rt, ctx, 0x08A7C5C8u, {word(rt, frame.at(0x10u)), holder});
    call(rt, ctx, guest::holder_destroy, {holder});
}

} // namespace

// Copies the 0x60-byte records [a0, a1) to a2, skipping a null destination. Returns the destination end.
void func_08BE79E4(Runtime &rt, AllegrexContext &ctx) {
    u32 source = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    u32 destination = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    for (; source != end; source += 0x60u, destination += 0x60u) {
        if (destination != 0u) copy_record_149(rt, ctx, destination, source);
    }
    give(ctx, destination);
}

// Fills a1 records of 0x60 bytes from a0 with copies of the record at a2, skipping a null destination.
void func_08BE7AE0(Runtime &rt, AllegrexContext &ctx) {
    u32 destination = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    if (count == 0u) return;
    give(ctx, 0x08CD0000u);  // stays if no record is copied: the high half of the vtable address
    for (u32 index = 0u; index != count; ++index, destination += 0x60u) {
        if (destination != 0u) copy_record_149(rt, ctx, destination, source);
    }
}

// Copies the 0x60-byte records [a0, a1) to a2, skipping a null destination. Returns the destination end.
void func_08BE7CD8(Runtime &rt, AllegrexContext &ctx) {
    u32 source = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    u32 destination = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    for (; source != end; source += 0x60u, destination += 0x60u) {
        if (destination != 0u) copy_record_149(rt, ctx, destination, source);
    }
    give(ctx, destination);
}

// Runs the two member function pointers of a0 in a chain, starting on the object a1; returns the second one's result.
void func_08BE8FA0(Runtime &rt, AllegrexContext &ctx) {
    call_member_chain_149(rt, ctx);
}

// Copies to a0 the four-word vector returned by virtual 0xFC of the object pointed to by a1. Returns a0.
void func_08BE9114(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2878u});
    const u32 vector = call_virtual(rt, ctx, object, 0xFCu, {object});
    const u32 w = word(rt, vector + 0xCu);
    const u32 x = word(rt, vector);
    const u32 y = word(rt, vector + 4u);
    const u32 z = word(rt, vector + 8u);
    put(rt, out, x);
    put(rt, out + 4u, y);
    put(rt, out + 8u, z);
    put(rt, out + 0xCu, w);
    give(ctx, out);
}

// Wraps the four-word vector a1 in a new object, puts that in a second new object and hands it to a0. Returns a0.
void func_08BE9708(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 vector = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 value_holder = frame.at(4u);
    const u32 node_holder = frame.at(0xCu);
    const u32 w = word(rt, vector + 0xCu);
    const u32 x = word(rt, vector);
    const u32 y = word(rt, vector + 4u);
    const u32 z = word(rt, vector + 8u);

    const u32 value = call(rt, ctx, 0x08A5BC20u, {0x20u, 4u});
    call(rt, ctx, 0x08A5B828u, {value});
    put(rt, value, 0x08CCDDB0u);
    put(rt, value + 0x1Cu, w);
    put(rt, value + 0x14u, y);
    put(rt, value + 0x18u, z);
    put(rt, value + 0x10u, x);
    put(rt, frame.at(0u), value);
    call(rt, ctx, guest::holder_copy_2, {value_holder, frame.at(0u)});

    const u32 node = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    call(rt, ctx, 0x08A76ACCu, {node});
    put(rt, node, 0x08CB6ED0u);
    call(rt, ctx, 0x08A9B764u, {node + 0x14u, value_holder});
    put(rt, node + 0xCu, 0u);
    put(rt, frame.at(8u), node);
    call(rt, ctx, 0x08A76AB4u, {node_holder, frame.at(8u)});
    call(rt, ctx, guest::holder_destroy, {value_holder});
    call(rt, ctx, 0x08A76ABCu, {out, node_holder});
    call(rt, ctx, guest::holder_destroy, {node_holder});
    give(ctx, out);
}

// Adds an entry with the text a3 to the list of a0 before node a2. It is marked when flag a1 is set, a2 is the list end,
// or the text sorts before the node's text. Returns the new 0x18-byte node.
void func_08BE9C90(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 flag = argument(ctx, 1);
    const u32 node = argument(ctx, 2);
    const u32 text_holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 list_end = owner + 4u;
    u32 mark = 1u;
    if (flag == 0u && node != list_end) {
        const u32 text = word(rt, text_holder);
        const u32 node_text = word(rt, node + 0x10u);
        const u32 length = word(rt, text - 0xCu);
        const u32 node_length = word(rt, node_text - 0xCu);
        const u32 shorter = node_length < length ? node_length : length;
        s32 order = signed_of(length - node_length);
        const u32 compared = call(rt, ctx, guest::memcmp, {text, node_text, shorter});
        if (compared != 0u) order = signed_of(compared);
        if (order >= 0) mark = 0u;
    }
    const u32 made = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    const u32 part = made + 0x10u;
    if (part != 0u) {
        call(rt, ctx, 0x08B88F44u, {part, text_holder});
        put(rt, part + 4u, word(rt, text_holder + 4u));
    }
    call(rt, ctx, 0x08B5F2B8u, {mark, made, node, list_end});
    put(rt, owner + 0x14u, word(rt, owner + 0x14u) + 1u);
    give(ctx, made);
}

// Adds to a0 an item (vtable 0x08CCDC00) named by the text a1, holding the pairs at a2, a3 and t0.
void func_08BEA244(Runtime &rt, AllegrexContext &ctx) {
    add_bound_item_149(rt, ctx, 0x08CCDC00u);
}

// Adds to a0 an item (vtable 0x08CCDA98) named by the text a1, holding the pairs at a2, a3 and t0.
void func_08BEA53C(Runtime &rt, AllegrexContext &ctx) {
    add_bound_item_149(rt, ctx, 0x08CCDA98u);
}

// Formats a value into the string a1: two scales come from the source t0, the first member pointer of a0 is run on the
// object pointed to by a2, the second on its answer with the scales, and that result is turned into text.
void func_08BEAE1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 output = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    const u32 source = argument(ctx, 4);
    GuestFrame frame(ctx, 0x40u);
    const float first_scale = call_float(rt, ctx, 0x08AA2898u, {source});
    const float second_scale = call_float(rt, ctx, 0x08AA2898u, {source + 4u});
    const u32 member = word(rt, self + 0x18u);
    const u32 base = word(rt, holder);
    const u32 adjust = word(rt, self + 0x14u);
    const u32 object = base + static_cast<u32>(signed_of(member) >> 1);
    u32 target = adjust;
    if ((member & 1u) != 0u) {
        const u32 slot_address = word(rt, object) + adjust;
        target = word(rt, slot_address);
        give(ctx, slot_address);
    }
    const u32 answer = call(rt, ctx, target, {object, member, adjust, target});
    const u32 next_member = word(rt, self + 0x20u);
    const u32 next_object = answer + static_cast<u32>(signed_of(next_member) >> 1);
    u32 next_target;
    if ((next_member & 1u) != 0u) {
        const u32 next_adjust = word(rt, self + 0x1Cu);
        next_target = word(rt, word(rt, next_object) + next_adjust);
    } else {
        next_target = word(rt, self + 0x1Cu);
    }
    const u32 result = call_pointer(rt, ctx, next_target, {next_object, answer}, {first_scale, second_scale});
    const u32 text = frame.at(0u);
    call(rt, ctx, 0x08B8C564u, {text, result});
    if (output != text) call(rt, ctx, guest::holder_reset, {output, word(rt, text)});
    call(rt, ctx, guest::holder_destroy, {text});
}

// Runs the two member function pointers of a0 in a chain, starting on the object a1; returns the second one's result.
void func_08BEB3F0(Runtime &rt, AllegrexContext &ctx) {
    call_member_chain_149(rt, ctx);
}

// Runs the two member function pointers of a1 ({adjust, member} at +0x14 and +0x1C) in a chain from the object a2; the
// second one writes into a0, which is returned.
void func_08BEBCB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 pointers = argument(ctx, 1);
    const u32 base = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 member = word(rt, pointers + 0x18u);
    const u32 object = base + static_cast<u32>(signed_of(member) >> 1);
    const u32 adjust = word(rt, pointers + 0x14u);
    u32 target = adjust;
    if ((member & 1u) != 0u) target = word(rt, word(rt, object) + adjust);
    const u32 answer = call_pointer(rt, ctx, target, {object, adjust, base});
    const u32 next_member = word(rt, pointers + 0x20u);
    const u32 next_object = answer + static_cast<u32>(signed_of(next_member) >> 1);
    u32 next_target;
    if ((next_member & 1u) != 0u) {
        const u32 next_adjust = word(rt, pointers + 0x1Cu);
        next_target = word(rt, word(rt, next_object) + next_adjust);
    } else {
        next_target = word(rt, pointers + 0x1Cu);
    }
    call_pointer(rt, ctx, next_target, {out, next_object});
    give(ctx, out);
}

} // namespace st_08BE79E4
} // namespace gt::game

GT_DECOMP(0x08BE79E4u, gt::game::st_08BE79E4::func_08BE79E4, gt::ReturnKind::Word);
GT_DECOMP(0x08BE7AE0u, gt::game::st_08BE79E4::func_08BE7AE0, gt::ReturnKind::Word);
GT_DECOMP(0x08BE7CD8u, gt::game::st_08BE79E4::func_08BE7CD8, gt::ReturnKind::Word);
GT_DECOMP(0x08BE8FA0u, gt::game::st_08BE79E4::func_08BE8FA0, gt::ReturnKind::Word);
GT_DECOMP(0x08BE9114u, gt::game::st_08BE79E4::func_08BE9114, gt::ReturnKind::Word);
GT_DECOMP(0x08BE9708u, gt::game::st_08BE79E4::func_08BE9708, gt::ReturnKind::Word);
GT_DECOMP(0x08BE9C90u, gt::game::st_08BE79E4::func_08BE9C90, gt::ReturnKind::Word);
GT_DECOMP(0x08BEA244u, gt::game::st_08BE79E4::func_08BEA244, gt::ReturnKind::Word);
GT_DECOMP(0x08BEA53Cu, gt::game::st_08BE79E4::func_08BEA53C, gt::ReturnKind::Word);
GT_DECOMP(0x08BEAE1Cu, gt::game::st_08BE79E4::func_08BEAE1C, gt::ReturnKind::Word);
GT_DECOMP(0x08BEB3F0u, gt::game::st_08BE79E4::func_08BEB3F0, gt::ReturnKind::Word);
GT_DECOMP(0x08BEBCB8u, gt::game::st_08BE79E4::func_08BEBCB8, gt::ReturnKind::Word);
