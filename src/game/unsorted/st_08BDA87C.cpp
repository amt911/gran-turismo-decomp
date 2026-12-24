// Structured rewrites of functions from 08BDA87C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BDA87C {

using namespace gt::game::structured;

namespace {

// Copies the words at +4 / +8 and the five floats from +0xC of a record: all are read before any is written.
static void copy_record_head_r190(Runtime &rt, u32 to, u32 from) {
    const u32 field_4 = word(rt, from + 4u);
    const u32 field_8 = word(rt, from + 8u);
    float values[5];
    for (u32 i = 0u; i < 5u; ++i) values[i] = float_at(rt, from + 0xCu + i * 4u);
    put(rt, to + 4u, field_4);
    put(rt, to + 8u, field_8);
    for (u32 i = 0u; i < 5u; ++i) put_float(rt, to + 0xCu + i * 4u, values[i]);
}

// Assigns one sub-object through 0x089641C4 (skipped on self-assignment), then copies its word at +0x10.
static void assign_member_r190(Runtime &rt, AllegrexContext &ctx, u32 to, u32 from) {
    if (to == from) return;
    call(rt, ctx, 0x089641C4u, {to, from});
    put(rt, to + 0x10u, word(rt, from + 0x10u));
}

} // namespace

// Heap sift: in the heap of a2 pairs at a0, walks the hole at index a1 down along the larger child (by string), then pushes
// the pair at a3 up from there with 0x08BDA784. t0 is a comparator byte.
void func_08BDA87C(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = argument(ctx, 0);
    const u32 top = argument(ctx, 1);
    const u32 size = argument(ctx, 2);
    const u32 pair = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    const Saved saved(rt, ctx, frame, {{16u, 0x20u}});
    u32 child = top * 2u + 2u;
    u32 hole = top;
    const u32 value = word(rt, pair + 4u);
    const u32 key = word(rt, pair);
    put8(rt, frame.at(0x10u), argument(ctx, 4));
    put(rt, frame.at(4u), value);
    put(rt, frame.at(0u), key);
    // The node last read, passed on as the comparator argument; with no child at all it is what the caller had there
    // (read back from the slot where the frame saved it).
    u32 node = word(rt, frame.at(0x20u));
    while (signed_of(child) < signed_of(size)) {
        node = base + child * 8u;
        u32 child_key = word(rt, node);
        const u32 left_key = word(rt, node - 8u);
        u32 pick = child;
        const s32 order = signed_of(call(rt, ctx, guest::strcmp, {child_key, left_key}));
        const u32 target = base + hole * 8u;
        if (order < 0) {
            pick = child - 1u;
            node = base + pick * 8u;
            child_key = word(rt, node);
        }
        const u32 child_value = word(rt, node + 4u);
        child = pick * 2u + 2u;
        put(rt, target + 4u, child_value);
        hole = pick;
        put(rt, target, child_key);
    }
    if (size == child) {
        // A last node with a left child only.
        const u32 end = base + size * 8u;
        const u32 last_value = word(rt, end - 4u);
        const u32 last_key = word(rt, end - 8u);
        const u32 target = base + hole * 8u;
        put(rt, target + 4u, last_value);
        hole = size - 1u;
        put(rt, target, last_key);
    }
    call(rt, ctx, 0x08BDA784u, {base, hole, top, frame.at(0u), node});
}

// Erase of 0x60-byte records in the vector a0 (end at +4): assigns [a2, end) onto a1, finishes with 0x08BE59D4 and
// pulls the end back by the erased bytes. Returns a1.
void func_08BE6244(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    put(rt, frame.at(0x18u), self);
    const u32 end = word(rt, self + 4u);
    put(rt, frame.at(0x10u), source);
    put(rt, frame.at(0x14u), self + 4u);
    // (end - source) / 0x60: an exact division by 3 of the count of 0x20-byte units
    const s32 count = signed_of(static_cast<u32>(signed_of(end - source) >> 5) * 0xAAAAAAABu);
    u32 to = destination;
    if (count > 0) {
        u32 from = source;
        for (s32 i = 0; i != count; ++i) {
            copy_record_head_r190(rt, to, from);
            assign_member_r190(rt, ctx, to + 0x20u, from + 0x20u);
            assign_member_r190(rt, ctx, to + 0x40u, from + 0x40u);
            from += 0x60u;
            to += 0x60u;
        }
    }
    call(rt, ctx, 0x08BE59D4u, {to, word(rt, word(rt, frame.at(0x14u))), frame.at(0u)});
    const u32 old_end = word(rt, word(rt, frame.at(0x18u)) + 4u);
    const u32 erased = (word(rt, frame.at(0x10u)) - destination) & ~0x1Fu;
    put(rt, word(rt, frame.at(0x18u)) + 4u, old_end - erased);
    give(ctx, destination);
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
        put(rt, frame.at(0u), length);
        const u32 node_length = word(rt, node_text - 0xCu);
        put(rt, frame.at(4u), node_length);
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

// One merge-sort pass: merges pairs of runs of a3 8-byte entries from [a0, a1) into a2 with 0x08BF9ECC, the last pair being shorter.
void func_08BF9FAC(Runtime &rt, AllegrexContext &ctx) {
    u32 position = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    u32 out = argument(ctx, 2);
    const u32 step = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(0x10u), step);
    const s32 pair = signed_of(step << 1);
    s32 count = signed_of(last - position) >> 3;
    while (count >= pair) {
        const u32 middle = position + word(rt, frame.at(0x10u)) * 8u;
        const u32 next = position + step * 16u;
        out = call(rt, ctx, 0x08BF9ECCu, {position, middle, middle, next, out, next});
        position = next;
        count = signed_of(last - position) >> 3;
    }
    const s32 last_step = s32_at(rt, frame.at(0x10u));
    put(rt, frame.at(0u), static_cast<u32>(count));
    const s32 run = last_step < count ? last_step : count;
    const u32 middle = position + static_cast<u32>(run) * 8u;
    put(rt, frame.at(0x10u), static_cast<u32>(run));
    call(rt, ctx, 0x08BF9ECCu, {position, middle, middle, last, out, position});
}

// In-place merge of the sorted runs [a0, a1) (a3 entries) and [a1, a2) (t0 entries) of 8-byte entries {element, order}, by the
// element's key at +0x134 and then by order: cut the longer run in half, rotate, merge the left part and loop on the right.
void func_08BFA724(Runtime &rt, AllegrexContext &ctx) {
    u32 first = argument(ctx, 0);
    u32 middle = argument(ctx, 1);
    u32 last = argument(ctx, 2);
    u32 length1 = argument(ctx, 3);
    u32 length2 = argument(ctx, 4);
    GuestFrame frame(ctx, 0x40u);
    for (;;) {
        put(rt, frame.at(0u), last);
        if (length1 == 0u || length2 == 0u) return;
        if (length1 + length2 == 2u) {
            const u32 second_element = word(rt, middle);
            const u32 first_element = word(rt, first);
            const s32 second_key = s32_at(rt, second_element + 0x134u);
            const s32 first_key = s32_at(rt, first_element + 0x134u);
            if (!(second_key < first_key)) {
                if (first_key < second_key) {
                    give(ctx, 1u);
                    return;
                }
                if (!(s32_at(rt, middle + 4u) < s32_at(rt, first + 4u))) {
                    give(ctx, 0u);
                    return;
                }
            }
            const u32 second_order = word(rt, middle + 4u);
            const u32 first_order = word(rt, first + 4u);
            put(rt, first + 4u, second_order);
            put(rt, first, second_element);
            put(rt, middle, first_element);
            put(rt, middle + 4u, first_order);
            give(ctx, 1u);
            return;
        }
        u32 cut1, cut2;
        s32 left1, left2, moved;
        if (signed_of(length2) < signed_of(length1)) {
            left1 = signed_of(length1) / 2;
            cut1 = first + static_cast<u32>(left1) * 8u;
            cut2 = call(rt, ctx, 0x08BFA370u, {middle, word(rt, frame.at(0u)), cut1});
            left2 = signed_of(cut2 - middle) >> 3;
            moved = left2;
            give(ctx, cut2 - middle);
        } else {
            left2 = signed_of(length2) / 2;
            cut2 = middle + static_cast<u32>(left2) * 8u;
            cut1 = call(rt, ctx, 0x08BFA300u, {first, middle, cut2});
            left1 = signed_of(cut1 - first) >> 3;
            moved = signed_of(cut2 - middle) >> 3;
            give(ctx, cut1 - first);
        }
        const u32 new_middle = cut1 + static_cast<u32>(moved) * 8u;
        call(rt, ctx, 0x08BF95F0u, {cut1, middle, cut2, middle});
        call(rt, ctx, 0x08BFA724u,
             {first, cut1, new_middle, static_cast<u32>(left1), static_cast<u32>(left2), new_middle});
        last = word(rt, frame.at(0u));
        first = new_middle;
        middle = cut2;
        length1 -= static_cast<u32>(left1);
        length2 -= static_cast<u32>(left2);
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
        put(rt, frame.at(0u), length);
        const u32 other_length = word(rt, other - 0xCu);
        put(rt, frame.at(4u), other_length);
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

} // namespace st_08BDA87C
} // namespace gt::game

GT_DECOMP(0x08BDA87Cu, gt::game::st_08BDA87C::func_08BDA87C, gt::ReturnKind::Word);
GT_DECOMP(0x08BE6244u, gt::game::st_08BDA87C::func_08BE6244, gt::ReturnKind::Word);
GT_DECOMP(0x08BE9C90u, gt::game::st_08BDA87C::func_08BE9C90, gt::ReturnKind::Word);
GT_DECOMP(0x08BF9FACu, gt::game::st_08BDA87C::func_08BF9FAC, gt::ReturnKind::Word);
GT_DECOMP(0x08BFA724u, gt::game::st_08BDA87C::func_08BFA724, gt::ReturnKind::Word);
GT_DECOMP(0x08C0DDF8u, gt::game::st_08BDA87C::func_08C0DDF8, gt::ReturnKind::Word);
