// Structured rewrites of functions from 08C0D968 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C0D968 {

using namespace gt::game::structured;

namespace {

// Builds at `output` a copy of each 12-byte {begin, end, capacity} buffer in [first, last): a 16-byte aligned block of the
// size rounded down to 32, filled by 0x08C0D7F8. Gives back the output end.
static void copy_buffers_154(Runtime &rt, AllegrexContext &ctx) {
    u32 source = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    u32 output = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    while (source != last) {
        const u32 bytes = (word(rt, source + 4u) - word(rt, source)) & ~0x1Fu;
        put(rt, output + 4u, 0u);
        put(rt, output, 0u);
        put(rt, output + 8u, 0u);
        const u32 block = call(rt, ctx, guest::memalign, {0x10u, bytes});
        const u32 limit = block + bytes;
        put(rt, output, block);
        put(rt, output + 4u, block);
        const u32 begin = word(rt, source);
        const u32 end = word(rt, source + 4u);
        put(rt, output + 8u, limit);
        const u32 constructed = call(rt, ctx, 0x08C0D7F8u, {begin, end, block, frame.at(0u)});
        put(rt, output + 4u, constructed);
        source += 0xCu;
        output += 0xCu;
    }
    give(ctx, output);
}

// Makes a 0x2C-byte object with the given vtable from a text and three pairs of words, and hands it to `self` through a
// temporary shared pointer.
static void make_bound_holder_154(Runtime &rt, AllegrexContext &ctx, u32 vtable) {
    const u32 self = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    const u32 first_pair = argument(ctx, 2);
    const u32 second_pair = argument(ctx, 3);
    const u32 third_pair = argument(ctx, 4);
    GuestFrame frame(ctx, 0x50u);
    const u32 slot = frame.at(4u);
    const u32 name = frame.at(8u);
    put(rt, frame.at(0x10u), self);
    const u32 first_low = word(rt, first_pair);
    const u32 first_high = word(rt, first_pair + 4u);
    const u32 second_low = word(rt, second_pair);
    const u32 third_low = word(rt, third_pair);
    const u32 second_high = word(rt, second_pair + 4u);
    const u32 third_high = word(rt, third_pair + 4u);
    call(rt, ctx, 0x08A69B3Cu, {name, text});
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x2Cu, 4u});
    call(rt, ctx, 0x08A98220u, {object, name});
    put(rt, object, vtable);
    put(rt, object + 0x18u, first_high);
    put(rt, object + 0x14u, first_low);
    put(rt, object + 0x20u, second_high);
    put(rt, object + 0x1Cu, second_low);
    put(rt, object + 0x28u, third_high);
    put(rt, object + 0x24u, third_low);
    give(ctx, first_high);
    call(rt, ctx, 0x08A69D68u, {name, first_low, 0x08B80000u});
    put(rt, frame.at(0u), object);
    call(rt, ctx, 0x08A5D414u, {slot, frame.at(0u)});
    call(rt, ctx, 0x08A7C5C8u, {word(rt, frame.at(0x10u)), slot});
    call(rt, ctx, guest::holder_destroy, {slot});
}

} // namespace

// Copy-constructs the 0x20-byte records of [first, last) (a0, a1) into the storage at a2; gives back the destination end.
void func_08C0D968(Runtime &rt, AllegrexContext &ctx) {
    u32 source = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    u32 destination = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    while (source != last) {
        if (destination != 0u) {
            call(rt, ctx, 0x0896418Cu, {destination, source});
            put(rt, destination + 0x10u, word(rt, source + 0x10u));
        }
        source += 0x20u;
        destination += 0x20u;
    }
    give(ctx, destination);
}

// Assigns the record at a2 to every 0x20-byte record of [first, last) (a0, a1).
void func_08C0DB4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    for (u32 record = first; record != last; record += 0x20u) {
        if (value != record) {
            call(rt, ctx, 0x089641C4u, {record, value});
            put(rt, record + 0x10u, word(rt, value + 0x10u));
        }
    }
}

// Inserts the text of holder a3 into the list of owner a0 next to node a2; the side is "before" when a1 is set, a2 is the
// list's link, or the text compares lower than the node's. Gives back the new node.
void func_08C0DDF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 flag = argument(ctx, 1);
    const u32 position = argument(ctx, 2);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 link = owner + 4u;
    u32 before = 1u;
    if (flag == 0u && position != link) {
        const u32 text = word(rt, holder);
        const u32 other = word(rt, position + 0x10u);
        const u32 length = word(rt, text - 0xCu);
        const u32 other_length = word(rt, other - 0xCu);
        const u32 shorter = other_length < length ? other_length : length;
        u32 order = length - other_length;
        const u32 compared = call(rt, ctx, guest::memcmp, {text, other, shorter});
        if (compared != 0u) order = compared;
        if (signed_of(order) >= 0) before = 0u;
    }
    const u32 node = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    const u32 part = node + 0x10u;
    if (part != 0u) {
        call(rt, ctx, 0x08B88F44u, {part, holder});
        put(rt, part + 4u, word(rt, holder + 4u));
    }
    call(rt, ctx, 0x08B5F2B8u, {before, node, position, link});
    put(rt, owner + 0x14u, word(rt, owner + 0x14u) + 1u);
    give(ctx, node);
}

// Copy-constructs the 12-byte buffers of [a0, a1) at a2; gives back the output end.
void func_08C0E054(Runtime &rt, AllegrexContext &ctx) {
    copy_buffers_154(rt, ctx);
}

// Copy-constructs the 12-byte buffers of [a0, a1) at a2; gives back the output end.
void func_08C0E0F8(Runtime &rt, AllegrexContext &ctx) {
    copy_buffers_154(rt, ctx);
}

// Copy-constructs the 12-byte buffers of [a0, a1) at a2; gives back the output end.
void func_08C0E258(Runtime &rt, AllegrexContext &ctx) {
    copy_buffers_154(rt, ctx);
}

// Holder constructor (vtable 0x08CCFDD8): a0 = self, a1 = text, a2 / a3 / t0 = pointers to pairs of words.
void func_08C0F31C(Runtime &rt, AllegrexContext &ctx) {
    make_bound_holder_154(rt, ctx, 0x08CCFDD8u);
}

// Calls the member pointer of self at +0x14 on *a2, then the one at +0x1C on its result, and stores the holder made from
// that answer into a1.
void func_08C0F718(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    const u32 base_pointer = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 adjustment = word(rt, self + 0x18u);
    const u32 base = word(rt, base_pointer);
    const u32 member = word(rt, self + 0x14u);
    const u32 object = base + static_cast<u32>(signed_of(adjustment) >> 1);
    u32 function = member;
    if ((adjustment & 1u) != 0u) function = word(rt, word(rt, object) + member);
    const u32 found = call_pointer(rt, ctx, function, {object, member, base, adjustment});
    const u32 next_adjustment = word(rt, self + 0x20u);
    const u32 next_object = found + static_cast<u32>(signed_of(next_adjustment) >> 1);
    u32 next_function = word(rt, self + 0x1Cu);
    if ((next_adjustment & 1u) != 0u) next_function = word(rt, word(rt, next_object) + next_function);
    const u32 answer = frame.at(0x10u);
    call_pointer(rt, ctx, next_function, {answer, next_object});
    call(rt, ctx, 0x08BE9708u, {frame.at(0u), answer});
    if (target != frame.at(0u)) call(rt, ctx, guest::holder_reset, {target, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Holder constructor (vtable 0x08CCFE20): a0 = self, a1 = text, a2 / a3 / t0 = pointers to pairs of words.
void func_08C0F928(Runtime &rt, AllegrexContext &ctx) {
    make_bound_holder_154(rt, ctx, 0x08CCFE20u);
}

// Calls the member pointer of self at +0x14 on *a2, then the one at +0x1C on its result with the value from 0x08AA2A30(t0);
// builds a holder from that answer and stores it into a1.
void func_08C10A58(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    const u32 base_pointer = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    const u32 prepared = call(rt, ctx, 0x08AA2A30u,
                              {argument(ctx, 4), target, base_pointer, argument(ctx, 3), argument(ctx, 4)});
    const u32 adjustment = word(rt, self + 0x18u);
    const u32 base = word(rt, base_pointer);
    const u32 member = word(rt, self + 0x14u);
    const u32 object = base + static_cast<u32>(signed_of(adjustment) >> 1);
    u32 function = member;
    if ((adjustment & 1u) != 0u) {
        const u32 entry = word(rt, object) + member;
        give(ctx, entry);
        function = word(rt, entry);
    }
    const u32 found = call(rt, ctx, function, {object, adjustment, member, function});
    const u32 next_adjustment = word(rt, self + 0x20u);
    const u32 next_object = found + static_cast<u32>(signed_of(next_adjustment) >> 1);
    u32 next_function = word(rt, self + 0x1Cu);
    if ((next_adjustment & 1u) != 0u) next_function = word(rt, word(rt, next_object) + next_function);
    const u32 answer = call_pointer(rt, ctx, next_function, {next_object, prepared});
    const u32 record = frame.at(0x10u);
    call(rt, ctx, 0x0896418Cu, {record, answer});
    put(rt, frame.at(0x20u), word(rt, answer + 0x10u));
    call(rt, ctx, 0x08BEFE64u, {frame.at(0u), record});
    if (target != frame.at(0u)) call(rt, ctx, guest::holder_reset, {target, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

} // namespace st_08C0D968
} // namespace gt::game

GT_DECOMP(0x08C0D968u, gt::game::st_08C0D968::func_08C0D968, gt::ReturnKind::Word);
GT_DECOMP(0x08C0DB4Cu, gt::game::st_08C0D968::func_08C0DB4C, gt::ReturnKind::Word);
GT_DECOMP(0x08C0DDF8u, gt::game::st_08C0D968::func_08C0DDF8, gt::ReturnKind::Word);
GT_DECOMP(0x08C0E054u, gt::game::st_08C0D968::func_08C0E054, gt::ReturnKind::Word);
GT_DECOMP(0x08C0E0F8u, gt::game::st_08C0D968::func_08C0E0F8, gt::ReturnKind::Word);
GT_DECOMP(0x08C0E258u, gt::game::st_08C0D968::func_08C0E258, gt::ReturnKind::Word);
GT_DECOMP(0x08C0F31Cu, gt::game::st_08C0D968::func_08C0F31C, gt::ReturnKind::Word);
GT_DECOMP(0x08C0F718u, gt::game::st_08C0D968::func_08C0F718, gt::ReturnKind::Word);
GT_DECOMP(0x08C0F928u, gt::game::st_08C0D968::func_08C0F928, gt::ReturnKind::Word);
GT_DECOMP(0x08C10A58u, gt::game::st_08C0D968::func_08C10A58, gt::ReturnKind::Word);
