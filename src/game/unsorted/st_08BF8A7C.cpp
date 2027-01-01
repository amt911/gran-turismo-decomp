// Structured rewrites of functions from 08BF8A7C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0896.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BF8A7C {

using namespace gt::game::structured;

namespace {

// Copies one 8-byte element (both words are read before either is written).
static void copy_pair_440(Game &game, u32 from, u32 to) {
    const u32 low = word(game, from);
    const u32 high = word(game, from + 4u);
    put(game, to, low);
    put(game, to + 4u, high);
}

} // namespace

} // namespace st_08BF8A7C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BF8A7C;

// Asks object (argument 1) through virtual slot 0x114 for a node; 0 if there is none or 0x089BD608 answers the node itself,
// 1 if 0x089BD4DC answers 0 for it, else whether that answer equals the field at +0x1C of argument 0.
GT_FUNCTION(0x08BF8A7Cu, func_08BF8A7C, Word, (Game &game, Ptr<Object_08BF8A7C> self, u32 object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08968668> node = call_virtual(game, object, 0x114u, {object}).v0;
    u32 answer = 0u;
    if (node != 0u && resolve_translation_lookup_target(game, node) != node) {
        if (resolve_cached_live_target(game, pointer_cast<Object_089BD4DC>(node)) == 0u) {
            answer = 1u;
        } else {
            const u32 other = resolve_cached_live_target(game, pointer_cast<Object_089BD4DC>(node));
            answer = other == self->f1C ? 1u : 0u;
        }
    }
    return answer;
}

// Empties the circular list around the sentinel (argument 0): each node has the holder at +8 destroyed and its 0xC bytes freed.
GT_FUNCTION(0x08BF8B64u, clear_circular_holder_list, Void, (Game &game, Ptr<Object_08BF8B64> sentinel)) {
    GT_FRAME(0x10u);
    Ptr<Object_08BF8B64> node = sentinel->next;
    while (node != sentinel) {
        const Ptr<Object_08BF8B64> next = node->next;
        gt_core_holder_destroy(game, address_of(node->holder));
        free_memory(game, node);
        node = next;
    }
}

// Destroys the tree (argument 0) from node (argument 1): recurses into the child at +0xC, frees the 0x18-byte node and goes on
// with the one at +8.
GT_FUNCTION(0x08BF913Cu, destroy_list_holder_tree_nodes, Void, (Game &game, Ptr<Object_08BF913C> tree, Ptr<Object_08BF913C_1> node)) {
    GT_FRAME(0x10u);
    while (node != 0u) {
        destroy_list_holder_tree_nodes(game, tree, node->child);
        const Ptr<Object_08BF913C_1> next = node->next;
        free_memory(game, node);
        node = next;
    }
}

// Builds the container at argument 0 from the 8-byte items in [argument 1, argument 2): stores the count, gets room for them
// from 0x08BF9270 and, if its second result is positive, copies the items with 0x08BF930C.
GT_FUNCTION(0x08BF933Cu, construct_pair_container, Void, (Game &game, Ptr<Object_08BF933C> self, Ptr<Object_08BF8FC0_1> begin, Ptr<Object_08BF8FC0_1> pairs_end)) {
    const u32 count = static_cast<u32>(signed_of(pairs_end - begin) >> 3);
    u32 low;
    u32 high;
    {
        GT_FRAME(0x30u);
        self->count = count;
        self->f4 = 0u;
        self->f8 = 0u;
        const u64 result = allocate_temporary_buffer(game, count);
        low = static_cast<u32>(result);
        high = static_cast<u32>(result >> 32);
        self->f4 = high;
        self->f8 = low;
        if (signed_of(high) <= 0) return;
    }
    copy_n_pairs(game, low, high, begin);
}

// Inserts a 0x18-byte node holding the pair at argument 3 into the tree at argument 0 + 4, next to argument 2; it goes left
// when argument 1 is set, argument 2 is the header or the key is below that node's. Returns the node.
GT_FUNCTION(0x08BF981Cu, insert_tree_node_by_key, Word, (Game &game, Ptr<Object_08BF981C> self, u32 force_left, Ptr<Object_08BF981C_2> position, Ptr<u32> source)) {
    const u32 header = self + 4u;
    GT_FRAME(0x20u);
    u32 left = 1u;
    if (force_left == 0u && position != header) left = *source < position->key ? 1u : 0u;
    const Ptr<Object_08B5F2B8_1> node = allocate_memory(game, 0x18u, 4u);
    if (node + 0x10u != 0u) copy_pair_440(game, source, node + 0x10u);
    tree_insert_and_rebalance(game, left, node, pointer_cast<Object_08B5F2B8_1>(position), header);
    const u32 size = self->f14 + 1u;
    self->f14 = size;
    return node;
}

// Rotates the 8-byte elements [first, middle) and [middle, last) (lengths len1, len2), parking the half that fits in buffer
// (size elements), else in place with 0x08BF95F0. Returns the new position of the old first element.
GT_FUNCTION(0x08BFA134u, rotate_with_buffer, Word, (Game &game, Ptr<Object_08BF8FC0_1> first, Ptr<Object_08BF8FC0_1> middle, u32 last, s32 len1, s32 len2, Ptr<Object_08BF93C8_4> buffer, s32 size)) {
    GT_FRAME(0x10u);
    if (len2 < len1 && size >= len2) {
        Ptr<Object_08BF93C8_4> parked_end = buffer;
        const s32 second_count = signed_of(last - middle) >> 3;
        for (s32 i = 0; i < second_count; ++i, ++parked_end) copy_pair_440(game, middle + i * 8u, parked_end);
        u32 end = last;
        const s32 first_count = signed_of(middle - first) >> 3;
        for (s32 i = 0; i < first_count; ++i) {
            end -= 8u;
            copy_pair_440(game, middle - (i + 1) * 8u, end);
        }
        u32 out = first;
        const s32 parked = signed_of(parked_end - buffer) >> 3;
        for (s32 i = 0; i < parked; ++i, out += 8u) copy_pair_440(game, buffer + i * 8u, out);
        return out;
    } else if (size >= len1) {
        Ptr<Object_08BF93C8_4> parked_end = buffer;
        const s32 first_count = signed_of(middle - first) >> 3;
        for (s32 i = 0; i < first_count; ++i, ++parked_end) copy_pair_440(game, first + i * 8u, parked_end);
        const s32 second_count = signed_of(last - middle) >> 3;
        for (s32 i = 0; i < second_count; ++i) copy_pair_440(game, middle + i * 8u, first + i * 8u);
        u32 start = last;
        const s32 parked = signed_of(parked_end - buffer) >> 3;
        for (s32 i = 0; i < parked; ++i) {
            --parked_end;
            start -= 8u;
            copy_pair_440(game, parked_end, start);
        }
        return start;
    } else {
        rotate_pair_range(game, pointer_cast<Object_08BF95B0>(first), pointer_cast<Object_08BF95B0_1>(middle), last);
        return first + ((last - middle) & ~7u);
    }
}

// Calls the member function described at +0x14 / +0x18 of argument 0 (odd: virtual) on argument 1, then the one at +0x1C / +0x20
// on what the first returned.
GT_FUNCTION(0x08BFDF44u, Class_08CCEE80_call_chained_members, Word, (Game &game, Ptr<Object_08BFDF44> self, u32 base)) {
    GT_FRAME(0x10u);
    const u32 adjust = self->f18;
    const u32 method = self->method;
    const Ptr<Object_08BFDF44_object> object = base + static_cast<u32>(signed_of(adjust) >> 1);
    u32 target = method;
    u32 leftover = 0u;
    if ((adjust & 1u) != 0u) {
        const Ptr<Object_08BFDF44_slot> slot = object->method_table + method;
        target = slot->target;
        leftover = slot.address;
    }
    low_word_before(game, leftover);
    const u32 value = call_address(game, target, {object, base, method, target}).v0;
    const u32 next_adjust = self->next_adjustment;
    const Ptr<Object_08BFDF44_next_object> next_object = value + static_cast<u32>(signed_of(next_adjust) >> 1);
    u32 next_target;
    if ((next_adjust & 1u) != 0u) {
        const u32 next_method = self->f1C;
        next_target = word(game, next_object->method_table + next_method);
    } else {
        next_target = self->f1C;
    }
    return call_pointer(game, next_target, {next_object, value}).v0;
}

// Converts argument 4 (0x08AA2A30), passes the word at argument 2 through the two member functions of argument 0 (+0x14 and
// +0x1C), the second also given the converted value, and stores the text made from the result in the holder at argument 1.
GT_FUNCTION(0x08BFE018u, Class_08CCEEC8_get_indexed_bool, Word, (Game &game, Ptr<Object_08BFE018> self, u32 destination, Ptr<Object_08BFE018_2> source, u32, u32 input)) {
    GT_FRAME(0x30u);
    const u32 converted = get_held_integer(game, input);
    const u32 adjust = self->adjustment;
    const u32 base = source->f0;
    const u32 method = self->method;
    const Ptr<Object_08BFE018_object> object = base + static_cast<u32>(signed_of(adjust) >> 1);
    u32 target = method;
    if ((adjust & 1u) != 0u) {
        const Ptr<Object_08BFE018_slot> slot = object->method_table + method;
        target = slot->target;
    }
    const u32 value = call_address(game, target, {object, adjust, method, target}).v0;
    const u32 next_adjust = self->next_adjustment;
    const Ptr<Object_08BFE018_next_object> next_object = value + static_cast<u32>(signed_of(next_adjust) >> 1);
    u32 next_target;
    if ((next_adjust & 1u) != 0u) {
        const u32 next_method = self->next_method;
        next_target = word(game, next_object->method_table + next_method);
    } else {
        next_target = self->next_method;
    }
    const u32 picked = call_pointer(game, next_target, {next_object, converted}).v0;
    GT_LOCAL(u32, text, 0u);
    assign_bool_value(game, address_of(text), picked);
    if (destination != address_of(text)) gt_core_holder_reset(game, destination, text);
    return gt_core_holder_destroy(game, &text);
}

// Destroys the tree (argument 0) from node (argument 1): recurses into the child at +0xC, releases the members at +0x14 and
// +0x10, frees the 0x18-byte node and goes on with the one at +8.
GT_FUNCTION(0x08BFEDA4u, destroy_tree_nodes, Void, (Game &game, Ptr<Object_08BFEDA4> tree, Ptr<Object_08BFEDA4_1> node)) {
    GT_FRAME(0x20u);
    while (node != 0u) {
        destroy_tree_nodes(game, tree, node->child);
        const Ptr<Object_08BFEDA4_1> next = node->next;
        gt_core_holder_destroy(game, node + 0x14u);
        Symbol_release(game, address_of(node->symbol));
        free_memory(game, node);
        node = next;
    }
}

// As 0x08BF981C, but only the key word of argument 3 is copied; the rest (argument 3 + 4) is built at node + 0x14 by
// 0x08B88F44. Returns the node.
GT_FUNCTION(0x08C013ACu, insert_word_keyed_string_node, Word, (Game &game, Ptr<Object_08C013AC> self, u32 force_left, Ptr<Object_08C013AC_2> position, Ptr<Object_08C013AC_3> source)) {
    const u32 header = self + 4u;
    GT_FRAME(0x20u);
    u32 left = 1u;
    if (force_left == 0u && position != header) left = source->key < position->f10 ? 1u : 0u;
    const Ptr<Object_08C013AC_result> node = allocate_memory(game, 0x18u, 4u);
    if (node + 0x10u != 0u) {
        node->f10 = source->key;
        String_copy(game, node + 0x14u, address_of(source->string));
    }
    tree_insert_and_rebalance(game, left, pointer_cast<Object_08B5F2B8_1>(node), pointer_cast<Object_08B5F2B8_1>(position), header);
    const u32 size = self->size + 1u;
    self->size = size;
    return node;
}

} // namespace gt::game
