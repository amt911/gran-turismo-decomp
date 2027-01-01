// Structured rewrites of functions from 08C037D0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D74.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C037D0 {

using namespace gt::game::structured;

namespace {

// The function a member pointer (`adjust`, `function`) names on `object`: virtual when the low bit of adjust is set.
static u32 member_function_r312(Game &game, u32 object, u32 adjust, u32 function) {
    if ((adjust & 1u) == 0u) return function;
    const u32 target = object + static_cast<u32>(signed_of(adjust) >> 1);
    return word(game, word(game, target) + function);
}

} // namespace

} // namespace st_08C037D0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C037D0;

// Calls two member pointers of self (+0x14/+0x18 on holder[0], then +0x1C/+0x20 on its answer, into a temporary), builds a string
// from that temporary and assigns it to `out`. a0 = self, a1 = out, a2 = holder.
GT_FUNCTION(0x08C037D0u, Class_08CCF3F8_get_bound_string, Void, (Game &game, Ptr<Object_08C037D0> self, u32 output, Ptr<Object_08C037D0_2> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const u32 adjust = self->adjust;
    const u32 object = holder->f0;
    const u32 function = self->function;
    const u32 receiver = object + static_cast<u32>(signed_of(adjust) >> 1);
    const u32 answer = call_pointer(game, member_function_r312(game, object, adjust, function), {receiver, function, object}).v0;
    const u32 second_adjust = self->second_adjust;
    const u32 second_function = self->second_function;
    const u32 second_receiver = answer + static_cast<u32>(signed_of(second_adjust) >> 1);
    call_pointer(game, member_function_r312(game, answer, second_adjust, second_function), {address_of(local_4), second_receiver, answer});
    assign_string_value(game, address_of(local_8), &local_4);
    const u32 text = local_8;
    if (output != address_of(local_8)) gt_core_holder_reset(game, output, text);
    gt_core_holder_destroy(game, &local_8);
    const u32 characters = local_4;
    const u32 header = characters - 0xCu;
    if (header == &g_empty_string_sentinel) {
          // the shared empty string is not released
        return;
    }
    if (signed_of(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu)) <= 0) {
        String_free_block(game, header);
    }
}

// Erases the 0x60-byte element at a1 from the vector a0: the later ones move down, the last is destroyed. Gives back a1.
GT_FUNCTION(0x08C111CCu, erase_vector_element, Word, (Game &game, Ptr<Object_08BE6244> vector, Ptr<Object_08C111CC_1> position)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    Ptr<Object_08C10EE8_2> end = pointer_cast<Object_08C10EE8_2>(vector->end);
    Ptr<Object_08C111CC_source> source = position + 0x60u;
    const bool is_last = source == end;
    local_0 = position;
    if (!is_last) {
        // The exact division by 0x60 as compiled (shift, then the inverse of 3): a rest gives another count.
        const s32 count = signed_of(static_cast<u32>(signed_of(end - source) >> 5) * 0xAAAAAAABu);
        if (count > 0) {
            u32 destination = position;
            for (s32 index = 0; index != count; ++index) {
                const u32 field_4 = source->f4;
                const u32 field_8 = source->f8;
                const float x = source->x;
                const float y = source->y;
                const float z = source->f14;
                const float w = source->w;
                const float extra = source->extra;
                put(game, destination + 4u, field_4);
                put(game, destination + 8u, field_8);
                put_float(game, destination + 0xCu, x);
                put_float(game, destination + 0x10u, y);
                put_float(game, destination + 0x14u, z);
                put_float(game, destination + 0x18u, w);
                put_float(game, destination + 0x1Cu, extra);
                for (u32 offset = 0x20u; offset <= 0x40u; offset += 0x20u) {
                    const Ptr<Object_08C111CC_to> to = destination + offset;
                    const Ptr<Object_08C111CC_from> from = source + offset;
                    if (to != from) {
                        Vector4_assign(game, to, from);
                        to->f10 = from->f10;
                    }
                }
                ++source;
                destination += 0x60u;
            }
            end = pointer_cast<Object_08C10EE8_2>(vector->end);
        }
    }
    const Ptr<Object_08C10EE8_2> last = end - 0x60u;
    vector->end = pointer_cast<Object_08BE7730_1>(last);
    call_virtual(game, last, 0u, {last});
    return local_0;
}

// Heap sift of holders: in `array` of `length`, moves the hole at index `start` down to a leaf, taking the child the
// comparator object (fifth argument, virtual +8) picks, then 0x08C2EA68 pushes a copy of `value` up from there.
GT_FUNCTION(0x08C2EB94u, adjust_holder_heap, Void, (Game &game, Ptr<u32> array, u32 start, u32 length, u32 value, Ptr<Object_08A997D0_1> comparator)) {
    GT_FRAME(0x50u);
    put(game, frame.at(0x10u), value);
    u32 hole = start;
    u32 right = start * 2u + 2u;
    while (signed_of(right) < signed_of(length)) {
        const u32 left = right - 1u;
        Ptr<u32> child_slot = array + left * 4u;
        const Ptr<u32> right_slot = array + right * 4u;
        u32 child = right;
        if (call_virtual(game, comparator, 8u, {comparator, right_slot, child_slot}).v0 != 0u) {
            child = left;
        } else {
            child_slot = right_slot;
        }
        const Ptr<u32> hole_slot = array + hole * 4u;
        hole = child;
        if (hole_slot != child_slot) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(hole_slot), *child_slot);
        right = child * 2u + 2u;
    }
    if (length == right) {
        const u32 left = right - 1u;
        const Ptr<u32> left_slot = array + left * 4u;
        const Ptr<u32> hole_slot = array + hole * 4u;
        if (hole_slot != left_slot) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(hole_slot), *left_slot);
        hole = left;
    }
    Holder_copy_3(game, frame.at(0u), word(game, frame.at(0x10u)));
    sift_up_holder_heap(game, array, hole, start, frame.at(0u), comparator);
    gt_core_holder_destroy(game, frame.at(0u));
}

// Unique insert into a tree keyed by (word at key+4, string at key+0). a0 = tree, a1 = key record.
// Returns the node found or created, and in v1 the stack word holding the "inserted" flag byte.
GT_FUNCTION(0x08C34ABCu, insert_unique_by_key_and_text, DoubleWord, (Game &game, Ptr<Object_08C345A8> tree, Ptr<Object_08C34990_3> key)) {
    GT_FRAME(0x40u);
    Ptr<Object_08B5F174> node = pointer_cast<Object_08B5F174>(tree->header.parent.root);
    Ptr<Object_08B5F174> parent = address_of(tree->header);
    bool less = true;
    if (node != 0u) {
        const u32 order = key->key;
        while (true) {
            const Ptr<Object_08A5D460> node_order = node->entry.key;
            if (order < node_order) {
                less = true;
            } else if (node_order < order) {
                less = false;
            } else {
                const Ptr<Object_08838DA8_1> key_string = key->text;
                const u32 key_length = word(game, key_string - 0xCu);
                put(game, frame.at(4u), key_length);
                const u32 node_length = word(game, node->entry.f0 - 0xCu);
                put(game, frame.at(0u), node_length);
                const u32 shorter = word(game, frame.at(node_length < key_length ? 0u : 4u));
                s32 difference = signed_of(gt_libc_memcmp(game, key_string, node->entry.f0, shorter));
                if (difference == 0) difference = signed_of(key_length - node_length);
                less = difference < 0;
            }
            const Ptr<Object_08B5F174> child = word(game, node + (less ? 8u : 0xCu));
            if (child == 0u) break;
            node = child;
        }
        parent = node;
    }
    // A key that went left may equal the predecessor, unless the parent is the leftmost node.
    bool insert = less && parent == tree->header.leftmost.leftmost;
    if (!insert) {
        if (less) node = get_previous_tree_node(game, parent);
        const Ptr<Object_08A5D460> node_order = node->entry.key;
        const u32 key_order = key->key;
        if (node_order < key_order) {
            insert = true;
        } else if (!(key_order < node_order)) {
            const Ptr<Object_08838DA8_1> node_string = node->entry.f0;
            const Ptr<Object_08838DA8_1> key_string = key->text;
            const u32 node_length = word(game, node_string - 0xCu);
            put(game, frame.at(0u), node_length);
            const u32 key_length = word(game, key_string - 0xCu);
            put(game, frame.at(4u), key_length);
            const u32 shorter = word(game, frame.at(key_length < node_length ? 4u : 0u));
            s32 difference = signed_of(gt_libc_memcmp(game, node->entry.f0, key_string, shorter));
            if (difference == 0) difference = signed_of(node_length - key_length);
            insert = difference < 0;
        }
    }
    if (insert) {
        node = insert_node_by_key_and_text(game, tree, 0u, parent, key);
        put8(game, frame.at(0xCu), 1u);
    } else {
        put8(game, frame.at(0xCu), 0u);
    }
    return pair(node, word(game, frame.at(0xCu)));
}

// Compares the word at +8 of the object at a0 with a value of record a1: 0x08B1AC1C(record + 0x14) when the words at
// record + 0x14 and record + 4 differ, else 0. Returns 1 when equal, else 0.
GT_FUNCTION(0x08C4F420u, Class_08CD9388_matches_code_point, Word, (Game &game, Ptr<Object_08C4F420> object, Ptr<Object_08C4F420_1> record)) {
    GT_FRAME(0x10u);
    const u32 at_14 = record->f14.cursor;
    const u32 at_4 = record->f4;
    u32 value = 0u;
    if (at_14 != at_4) value = read_utf8_code_point(game, address_of(record->f14));
    return value == object->f8 ? 1u : 0u;
}

} // namespace gt::game
