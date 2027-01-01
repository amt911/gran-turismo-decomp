// Structured rewrites of functions from 08BDA87C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08BD.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/shared.hpp"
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
GT_FUNCTION(0x08BDA87Cu, adjust_heap_by_string, Void, (Game &game, Ptr<Object_08BDA784> base, u32 top, u32 size, Ptr<Object_08BDA87C_3> pair, u32 comparator)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_20, 0x20u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x20u}});
    u32 child = top * 2u + 2u;
    u32 hole = top;
    const u32 value = pair->f4;
    const u32 key = pair->key;
    put8(game, frame.at(0x10u), comparator);
    put(game, frame.at(4u), value);
    put(game, frame.at(0u), key);
    // The node last read, passed on as the comparator argument; with no child at all it is what the caller had there
    // (read back from the slot where the frame saved it).
    Ptr<Object_08BDA784> node = local_20;
    while (signed_of(child) < signed_of(size)) {
        node = base + child * 8u;
        Ptr<u8> child_key = node->key;
        const Ptr<u8> left_key = word(game, node - 8u);
        u32 pick = child;
        const s32 order = signed_of(gt_libc_strcmp(game, child_key, left_key));
        const Ptr<Object_08BDA784> target = base + hole * 8u;
        if (order < 0) {
            pick = child - 1u;
            node = base + pick * 8u;
            child_key = node->key;
        }
        const u32 child_value = node->f4;
        child = pick * 2u + 2u;
        target->f4 = child_value;
        hole = pick;
        target->key = child_key;
    }
    if (size == child) {
        // A last node with a left child only.
        const Ptr<Object_08BDA784> end = base + size * 8u;
        const u32 last_value = word(game, end - 4u);
        const Ptr<u8> last_key = word(game, end - 8u);
        const Ptr<Object_08BDA784> target = base + hole * 8u;
        target->f4 = last_value;
        hole = size - 1u;
        target->key = last_key;
    }
    push_heap_by_string(game, base, hole, top, frame.at(0u), node);
}

// Erase of 0x60-byte records in the vector a0 (end at +4): assigns [a2, end) onto a1, finishes with 0x08BE59D4 and
// pulls the end back by the erased bytes. Returns a1.
GT_FUNCTION(0x08BE6244u, erase_entry_range, Void, (Game &game, Ptr<Object_08BE6244> self, Ptr<Object_08BE59D4> destination, u32 source)) {
    GT_FRAME(0x50u);
    put(game, frame.at(0x18u), self);
    const Ptr<Object_08BE7730_1> end = self->end;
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
    destroy_96_byte_elements(game, to, word(game, word(game, frame.at(0x14u))), frame.at(0u));
    const u32 old_end = word(game, word(game, frame.at(0x18u)) + 4u);
    const u32 erased = (word(game, frame.at(0x10u)) - destination) & ~0x1Fu;
    put(game, word(game, frame.at(0x18u)) + 4u, old_end - erased);
}

// Adds an entry with the text a3 to the list of a0 before node a2. It is marked when flag a1 is set, a2 is the list end,
// or the text sorts before the node's text. Returns the new 0x18-byte node.
GT_FUNCTION(0x08BE9C90u, insert_string_tree_node, Word, (Game &game, Ptr<Object_08BE9C90> owner, u32 flag, Ptr<Object_08BE9C90_2> node, Ptr<Object_08BE9C90_3> text_holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 list_end = owner + 4u;
    u32 mark = 1u;
    if (flag == 0u && node != list_end) {
        const Ptr<Object_08838DA8_1> text = text_holder->text;
        const Ptr<Object_08838DA8_1> node_text = node->node_text;
        const u32 length = word(game, text - 0xCu);
        local_0 = length;
        const u32 node_length = word(game, node_text - 0xCu);
        local_4 = node_length;
        const u32 shorter = node_length < length ? node_length : length;
        s32 order = signed_of(length - node_length);
        const u32 compared = gt_libc_memcmp(game, text, node_text, shorter);
        if (compared != 0u) order = signed_of(compared);
        if (order >= 0) mark = 0u;
    }
    const Ptr<Object_08BE9C90_result> made = allocate_memory(game, 0x18u, 4u);
    const Ptr<Object_08BE9C90_part> part = address_of(made->f10);
    if (part != 0u) {
        String_copy(game, pointer_cast<Object_08B88F44>(part), address_of(text_holder->text));
        part->f4 = text_holder->f4;
    }
    tree_insert_and_rebalance(game, mark, pointer_cast<Object_08B5F2B8_1>(made), pointer_cast<Object_08B5F2B8_1>(node), list_end);
    owner->node_count += 1u;
    return made;
}

// One merge-sort pass: merges pairs of runs of a3 8-byte entries from [a0, a1) into a2 with 0x08BF9ECC, the last pair being shorter.
GT_FUNCTION(0x08BF9FACu, run_merge_sort_pass, Void, (Game &game, Ptr<Object_08BF93C8_4> position, Ptr<Object_08BF9C34_1> last, Ptr<Object_08BF9ECC_4> out, u32 step)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    put(game, frame.at(0x10u), step);
    const s32 pair = signed_of(step << 1);
    s32 count = signed_of(last - position) >> 3;
    while (count >= pair) {
        const Ptr<Object_08BF9C34_1> middle = address_of(position->elements[word(game, frame.at(0x10u))]);
        const Ptr<Object_08BF93C8_4> next = position + step * 16u;
        out = func_08BF9ECC(game, position, middle, pointer_cast<Object_08BF9ECC_2>(middle), next, out);
        position = next;
        count = signed_of(last - position) >> 3;
    }
    const s32 last_step = s32_at(game, frame.at(0x10u));
    local_0 = static_cast<u32>(count);
    const s32 run = last_step < count ? last_step : count;
    const Ptr<Object_08BF9C34_1> middle = address_of(position->elements[run]);
    put(game, frame.at(0x10u), static_cast<u32>(run));
    func_08BF9ECC(game, position, middle, pointer_cast<Object_08BF9ECC_2>(middle), last, out);
}

// In-place merge of the sorted runs [a0, a1) (a3 entries) and [a1, a2) (t0 entries) of 8-byte entries {element, order}, by the
// element's key at +0x134 and then by order: cut the longer run in half, rotate, merge the left part and loop on the right.
GT_FUNCTION(0x08BFA724u, merge_without_buffer, Void, (Game &game, Ptr<Object_08BF8FC0_1> first, Ptr<Object_08BF8FC0_1> middle, Ptr<Object_08BF8FC0_1> last, u32 length1, u32 length2)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    for (;;) {
        local_0 = last;
        if (length1 == 0u || length2 == 0u) return;
        if (length1 + length2 == 2u) {
            const Ptr<Object_08BF930C_first> second_element = middle->f0;
            const Ptr<Object_08BF930C_first> first_element = first->f0;
            const s32 second_key = signed_of(second_element->f134);
            const s32 first_key = signed_of(first_element->f134);
            if (!(second_key < first_key)) {
                if (first_key < second_key) {
                    return;
                }
                if (!(signed_of(middle->f4) < signed_of(first->f4))) {
                    return;
                }
            }
            const u32 second_order = middle->f4;
            const u32 first_order = first->f4;
            first->f4 = second_order;
            first->f0 = second_element;
            middle->f0 = first_element;
            middle->f4 = first_order;
            return;
        }
        u32 cut1;
        u32 cut2;
        s32 left1, left2, moved;
        if (signed_of(length2) < signed_of(length1)) {
            left1 = signed_of(length1) / 2;
            cut1 = first + static_cast<u32>(left1) * 8u;
            cut2 = lower_bound_object_key_order(game, pointer_cast<Object_08BFA370>(middle), local_0, cut1);
            left2 = signed_of(cut2 - middle) >> 3;
            moved = left2;
        } else {
            left2 = signed_of(length2) / 2;
            cut2 = middle + static_cast<u32>(left2) * 8u;
            cut1 = find_upper_bound_2(game, pointer_cast<Object_08BFA300>(first), middle, cut2);
            left1 = signed_of(cut1 - first) >> 3;
            moved = signed_of(cut2 - middle) >> 3;
        }
        const Ptr<Object_08BF8FC0_1> new_middle = cut1 + static_cast<u32>(moved) * 8u;
        rotate_pair_range(game, pointer_cast<Object_08BF95B0>(Ptr<Object_08BF8FC0_1>(cut1)), pointer_cast<Object_08BF95B0_1>(middle), cut2);
        merge_without_buffer(game, first, cut1, new_middle, static_cast<u32>(left1), static_cast<u32>(left2));
        last = local_0;
        first = new_middle;
        middle = cut2;
        length1 -= static_cast<u32>(left1);
        length2 -= static_cast<u32>(left2);
    }
}

// Inserts the text of holder a3 into the list of owner a0 next to node a2; the side is "before" when a1 is set, a2 is the
// list's link, or the text compares lower than the node's. Gives back the new node.
GT_FUNCTION(0x08C0DDF8u, insert_text_node_ordered, Word, (Game &game, Ptr<Object_08C0DDF8> owner, u32 flag, Ptr<Object_08C0DDF8_2> position, Ptr<Object_08C0DDF8_3> holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 link = owner + 4u;
    u32 before = 1u;
    if (flag == 0u && position != link) {
        const Ptr<Object_08838DA8_1> text = holder->text;
        const Ptr<Object_08838DA8_1> other = position->f10;
        const u32 length = word(game, text - 0xCu);
        local_0 = length;
        const u32 other_length = word(game, other - 0xCu);
        local_4 = other_length;
        const u32 shorter = other_length < length ? other_length : length;
        u32 order = length - other_length;
        const u32 compared = gt_libc_memcmp(game, text, other, shorter);
        if (compared != 0u) order = compared;
        if (signed_of(order) >= 0) before = 0u;
    }
    const Ptr<Object_08C0DDF8_result> node = allocate_memory(game, 0x18u, 4u);
    const Ptr<Object_08C0DDF8_part> part = address_of(node->part);
    if (part != 0u) {
        String_copy(game, pointer_cast<Object_08B88F44>(part), address_of(holder->text));
        part->f4 = holder->f4;
    }
    tree_insert_and_rebalance(game, before, pointer_cast<Object_08B5F2B8_1>(node), pointer_cast<Object_08B5F2B8_1>(position), link);
    owner->text_node_count += 1u;
    return node;
}

} // namespace gt::game
