// Structured rewrites of functions from 08BDA87C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_08BDA87C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BDA87C;

// Heap sift: in the heap of a2 pairs at a0, walks the hole at index a1 down along the larger child (by string), then pushes
// the pair at a3 up from there with 0x08BDA784. t0 is a comparator byte.
GT_FUNCTION(0x08BDA87Cu, func_08BDA87C, Void, (Game &game, u32 base, u32 top, u32 size, u32 pair, u32 a4)) {
    Frame frame(game, 0x50u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x20u}});
    u32 child = top * 2u + 2u;
    u32 hole = top;
    const u32 value = word(game, pair + 4u);
    const u32 key = word(game, pair);
    put8(game, frame.at(0x10u), a4);
    put(game, frame.at(4u), value);
    put(game, frame.at(0u), key);
    // The node last read, passed on as the comparator argument; with no child at all it is what the caller had there
    // (read back from the slot where the frame saved it).
    u32 node = word(game, frame.at(0x20u));
    while (signed_of(child) < signed_of(size)) {
        node = base + child * 8u;
        u32 child_key = word(game, node);
        const u32 left_key = word(game, node - 8u);
        u32 pick = child;
        const s32 order = signed_of(gt_libc_strcmp(game, child_key, left_key));
        const u32 target = base + hole * 8u;
        if (order < 0) {
            pick = child - 1u;
            node = base + pick * 8u;
            child_key = word(game, node);
        }
        const u32 child_value = word(game, node + 4u);
        child = pick * 2u + 2u;
        put(game, target + 4u, child_value);
        hole = pick;
        put(game, target, child_key);
    }
    if (size == child) {
        // A last node with a left child only.
        const u32 end = base + size * 8u;
        const u32 last_value = word(game, end - 4u);
        const u32 last_key = word(game, end - 8u);
        const u32 target = base + hole * 8u;
        put(game, target + 4u, last_value);
        hole = size - 1u;
        put(game, target, last_key);
    }
    func_08BDA784(game, base, hole, top, frame.at(0u), node);
}

// Erase of 0x60-byte records in the vector a0 (end at +4): assigns [a2, end) onto a1, finishes with 0x08BE59D4 and
// pulls the end back by the erased bytes. Returns a1.
GT_FUNCTION(0x08BE6244u, func_08BE6244, Void, (Game &game, u32 self, u32 destination, u32 source)) {
    Frame frame(game, 0x50u);
    put(game, frame.at(0x18u), self);
    const u32 end = word(game, self + 4u);
    put(game, frame.at(0x10u), source);
    put(game, frame.at(0x14u), self + 4u);
    // (end - source) / 0x60: an exact division by 3 of the count of 0x20-byte units
    const s32 count = signed_of(static_cast<u32>(signed_of(end - source) >> 5) * 0xAAAAAAABu);
    u32 to = destination;
    if (count > 0) {
        u32 from = source;
        for (s32 i = 0; i != count; ++i) {
            copy_record_head_r190(game, to, from);
            assign_member_r190(game.rt, game.ctx, to + 0x20u, from + 0x20u);
            assign_member_r190(game.rt, game.ctx, to + 0x40u, from + 0x40u);
            from += 0x60u;
            to += 0x60u;
        }
    }
    func_08BE59D4(game, to, word(game, word(game, frame.at(0x14u))), frame.at(0u));
    const u32 old_end = word(game, word(game, frame.at(0x18u)) + 4u);
    const u32 erased = (word(game, frame.at(0x10u)) - destination) & ~0x1Fu;
    put(game, word(game, frame.at(0x18u)) + 4u, old_end - erased);
}

// Adds an entry with the text a3 to the list of a0 before node a2. It is marked when flag a1 is set, a2 is the list end,
// or the text sorts before the node's text. Returns the new 0x18-byte node.
GT_FUNCTION(0x08BE9C90u, func_08BE9C90, Word, (Game &game, u32 owner, u32 flag, u32 node, u32 text_holder)) {
    Frame frame(game, 0x30u);
    const u32 list_end = owner + 4u;
    u32 mark = 1u;
    if (flag == 0u && node != list_end) {
        const u32 text = word(game, text_holder);
        const u32 node_text = word(game, node + 0x10u);
        const u32 length = word(game, text - 0xCu);
        put(game, frame.at(0u), length);
        const u32 node_length = word(game, node_text - 0xCu);
        put(game, frame.at(4u), node_length);
        const u32 shorter = node_length < length ? node_length : length;
        s32 order = signed_of(length - node_length);
        const u32 compared = gt_libc_memcmp(game, text, node_text, shorter);
        if (compared != 0u) order = signed_of(compared);
        if (order >= 0) mark = 0u;
    }
    const u32 made = func_08A5BC20(game, 0x18u, 4u);
    const u32 part = made + 0x10u;
    if (part != 0u) {
        func_08B88F44(game, part, text_holder);
        put(game, part + 4u, word(game, text_holder + 4u));
    }
    func_08B5F2B8(game, mark, made, node, list_end);
    put(game, owner + 0x14u, word(game, owner + 0x14u) + 1u);
    return made;
}

// One merge-sort pass: merges pairs of runs of a3 8-byte entries from [a0, a1) into a2 with 0x08BF9ECC, the last pair being shorter.
GT_FUNCTION(0x08BF9FACu, func_08BF9FAC, Void, (Game &game, u32 position, u32 last, u32 out, u32 step)) {
    Frame frame(game, 0x40u);
    put(game, frame.at(0x10u), step);
    const s32 pair = signed_of(step << 1);
    s32 count = signed_of(last - position) >> 3;
    while (count >= pair) {
        const u32 middle = position + word(game, frame.at(0x10u)) * 8u;
        const u32 next = position + step * 16u;
        out = func_08BF9ECC(game, position, middle, middle, next, out);
        position = next;
        count = signed_of(last - position) >> 3;
    }
    const s32 last_step = s32_at(game, frame.at(0x10u));
    put(game, frame.at(0u), static_cast<u32>(count));
    const s32 run = last_step < count ? last_step : count;
    const u32 middle = position + static_cast<u32>(run) * 8u;
    put(game, frame.at(0x10u), static_cast<u32>(run));
    func_08BF9ECC(game, position, middle, middle, last, out);
}

// In-place merge of the sorted runs [a0, a1) (a3 entries) and [a1, a2) (t0 entries) of 8-byte entries {element, order}, by the
// element's key at +0x134 and then by order: cut the longer run in half, rotate, merge the left part and loop on the right.
GT_FUNCTION(0x08BFA724u, func_08BFA724, Void, (Game &game, u32 first, u32 middle, u32 last, u32 length1, u32 length2)) {
    Frame frame(game, 0x40u);
    for (;;) {
        put(game, frame.at(0u), last);
        if (length1 == 0u || length2 == 0u) return;
        if (length1 + length2 == 2u) {
            const u32 second_element = word(game, middle);
            const u32 first_element = word(game, first);
            const s32 second_key = s32_at(game, second_element + 0x134u);
            const s32 first_key = s32_at(game, first_element + 0x134u);
            if (!(second_key < first_key)) {
                if (first_key < second_key) {
                    return;
                }
                if (!(s32_at(game, middle + 4u) < s32_at(game, first + 4u))) {
                    return;
                }
            }
            const u32 second_order = word(game, middle + 4u);
            const u32 first_order = word(game, first + 4u);
            put(game, first + 4u, second_order);
            put(game, first, second_element);
            put(game, middle, first_element);
            put(game, middle + 4u, first_order);
            return;
        }
        u32 cut1, cut2;
        s32 left1, left2, moved;
        if (signed_of(length2) < signed_of(length1)) {
            left1 = signed_of(length1) / 2;
            cut1 = first + static_cast<u32>(left1) * 8u;
            cut2 = func_08BFA370(game, middle, word(game, frame.at(0u)), cut1);
            left2 = signed_of(cut2 - middle) >> 3;
            moved = left2;
        } else {
            left2 = signed_of(length2) / 2;
            cut2 = middle + static_cast<u32>(left2) * 8u;
            cut1 = func_08BFA300(game, first, middle, cut2);
            left1 = signed_of(cut1 - first) >> 3;
            moved = signed_of(cut2 - middle) >> 3;
        }
        const u32 new_middle = cut1 + static_cast<u32>(moved) * 8u;
        func_08BF95F0(game, cut1, middle, cut2);
        func_08BFA724(game, first, cut1, new_middle, static_cast<u32>(left1), static_cast<u32>(left2));
        last = word(game, frame.at(0u));
        first = new_middle;
        middle = cut2;
        length1 -= static_cast<u32>(left1);
        length2 -= static_cast<u32>(left2);
    }
}

// Inserts the text of holder a3 into the list of owner a0 next to node a2; the side is "before" when a1 is set, a2 is the
// list's link, or the text compares lower than the node's. Gives back the new node.
GT_FUNCTION(0x08C0DDF8u, func_08C0DDF8, Word, (Game &game, u32 owner, u32 flag, u32 position, u32 holder)) {
    Frame frame(game, 0x30u);
    const u32 link = owner + 4u;
    u32 before = 1u;
    if (flag == 0u && position != link) {
        const u32 text = word(game, holder);
        const u32 other = word(game, position + 0x10u);
        const u32 length = word(game, text - 0xCu);
        put(game, frame.at(0u), length);
        const u32 other_length = word(game, other - 0xCu);
        put(game, frame.at(4u), other_length);
        const u32 shorter = other_length < length ? other_length : length;
        u32 order = length - other_length;
        const u32 compared = gt_libc_memcmp(game, text, other, shorter);
        if (compared != 0u) order = compared;
        if (signed_of(order) >= 0) before = 0u;
    }
    const u32 node = func_08A5BC20(game, 0x18u, 4u);
    const u32 part = node + 0x10u;
    if (part != 0u) {
        func_08B88F44(game, part, holder);
        put(game, part + 4u, word(game, holder + 4u));
    }
    func_08B5F2B8(game, before, node, position, link);
    put(game, owner + 0x14u, word(game, owner + 0x14u) + 1u);
    return node;
}

} // namespace gt::game
