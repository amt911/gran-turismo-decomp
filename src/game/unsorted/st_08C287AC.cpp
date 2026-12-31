// Structured rewrites of functions from 08C287AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB1.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C287AC {

using namespace gt::game::structured;

namespace {

// The ordering test of a string tree: copies the strings at `left` and `right` into two temporaries (stack +4, +8), has the
// comparator's facet (+0x2C) build a result object at stack +0 from both, and returns what that object's +0x30 answers.
static u32 string_less_157(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 comparator, u32 left, u32 right) {
    const u32 result = frame.at(0u);
    const u32 first = frame.at(4u);
    const u32 second = frame.at(8u);
    for (u32 string = result; string != frame.at(0xCu); string += 4u) call(rt, ctx, 0x08A76AA0u, {string});
    if (first != left) call(rt, ctx, guest::holder_reset, {first, word(rt, left)});
    if (second != right) call(rt, ctx, guest::holder_reset, {second, word(rt, right)});
    const u32 facet = word(rt, comparator + 0x2Cu);
    if (facet == 0u) call(rt, ctx, guest::null_object_check, {text_08CB15A0});
    call_virtual(rt, ctx, facet, 0xCCu, {facet, result, 2u, first});
    const u32 object = word(rt, result);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {text_08CB15A0});
    const u32 answer = call_virtual(rt, ctx, object, 0x30u, {object});
    for (u32 string = second; string != result; string -= 4u) call(rt, ctx, guest::holder_destroy, {string});
    call(rt, ctx, guest::holder_destroy, {result});
    return answer;
}

// Drops one use of the reference-counted string whose characters start at `text`; the shared empty string is left alone.
static void release_text_157(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_08C287AC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C287AC;

// Inserts the word at `value` before `position` in a vector of words {begin, end, capacity}, growing it when it is full.
static void insert_word_157(Game &game, u32 word_vector, u32 insert_position, u32 value_source, u32 message, u32 copy_range, u32 destroy_range) {
    const u32 vector = word_vector;
    const u32 position = insert_position;
    const u32 value = value_source;
    GT_FRAME(0x30u);
    u32 end = word(game, vector + 4u);
    if (end != word(game, vector + 8u)) {
        if (end != 0u) {
            put(game, end, word(game, end - 4u));
            end = word(game, vector + 4u);
        }
        const u32 last = end - 4u;
        put(game, vector + 4u, end + 4u);
        const u32 bytes = (last - position) & ~3u;
        const u32 inserted = word(game, value);
        gt_libc_memmove(game, end - bytes, position, bytes);
        put(game, position, inserted);
        return;
    }
    u32 count = static_cast<u32>(signed_of(end - word(game, vector)) >> 2);
    if (count == 0x3FFFFFFFu) count = static_cast<u32>(throw_length_error(game, message));
    u32 capacity_bytes = 4u;
    if (count != 0u) capacity_bytes = count * 2u < count ? 0xFFFFFFFCu : count * 8u;
    const u32 block = allocate_memory(game, capacity_bytes, 4u);
    const u32 slot = call_address(game, copy_range, {word(game, vector), position, block, frame.at(2u)}).v0;
    if (slot != 0u) put(game, slot, word(game, value));
    const u32 new_end = call_address(game, copy_range, {position, word(game, vector + 4u), slot + 4u, frame.at(1u)}).v0;
    call_address(game, destroy_range, {word(game, vector), word(game, vector + 4u), frame.at(0u)});
    const u32 old_begin = word(game, vector);
    if (old_begin != 0u) free_memory(game, old_begin);
    put(game, vector + 8u, block + capacity_bytes);
    put(game, vector + 4u, new_end);
    put(game, vector, block);
}

// Lower bound in a string-keyed tree (this, key): returns the first node whose key is not less than `key`, or the end
// node (this + 4). Nodes hold left at +8, right at +0xC and the key at +0x10; this[0] is the comparator.
GT_FUNCTION(0x08C287ACu, find_string_tree_lower_bound, Word, (Game &game, Ptr<Object_08C28648> value, Ptr<Object_08C287AC_1> search_key)) {
    const Ptr<Object_08C28648> tree = value;
    const Ptr<Object_08C287AC_1> key = search_key;
    Frame frame(game, 0x50u);
    const u32 candidate = frame.at(0x10u);
    Ptr<Object_08C28648_1> node = tree->header.f4;
    put(game, candidate, tree + 4u);
    while (node != 0u) {
        const Ptr<Object_08A80F84> comparator = tree->comparator;
        if (string_less_157(game.rt, game.ctx, frame, comparator, node + 0x10u, key) != 0u) {
            node = node->next;
        } else {
            const Ptr<Object_08C28648_1> next = node->left;
            put(game, candidate, node);
            node = next;
        }
    }
    return word(game, candidate);
}

// Creates a tree node for the pair of strings at `value` and links it under `parent` (map, force_left, parent, value);
// without force_left the side comes from comparing the new key with the parent's. Returns the node.
GT_FUNCTION(0x08C28918u, insert_string_pair_node, Word, (Game &game, Ptr<Object_08C28918> tree, u32 insert_left, Ptr<Object_08B5F2B8_1> parent_node, Ptr<Object_08C28918_3> string_pair)) {
    const Ptr<Object_08C28918> map = tree;
    const u32 force_left = insert_left;
    const Ptr<Object_08B5F2B8_1> parent = parent_node;
    const Ptr<Object_08C28918_3> value = string_pair;
    Frame frame(game, 0x40u);
    const Ptr<Object_08B5F174> header = address_of(map->tree_header);
    u32 left = 1u;
    if (force_left == 0u && parent != header) {
        const Ptr<Object_08C28918_comparator> comparator = map->comparator;
        left = string_less_157(game.rt, game.ctx, frame, comparator, value, parent + 0x10u) != 0u ? 1u : 0u;
    }
    const Ptr<Object_08B5F2B8_1> node = allocate_memory(game, 0x18u, 4u);
    if (node + 0x10u != 0u) {
        Holder_copy_3(game, node + 0x10u, pointer_cast<u32>(value));
        Holder_copy_3(game, node + 0x14u, address_of(value->holder));
    }
    tree_insert_and_rebalance(game, left, node, parent, header);
    map->tree_header.entry.f0 += 1u;
    return node;
}

// Vector-of-words insert (vector, position, value pointer), with the helpers 0x08C2AA90 (copy) and 0x08C2AA80 (destroy).
GT_FUNCTION(0x08C2ABE4u, insert_into_word_vector, Void, (Game &game, Ptr<Object_08C2ABE4> vector, u32 position, u32 value)) {
    insert_word_157(game, vector, position, value, text_08CB1CA0, 0x08C2AA90u, 0x08C2AA80u);
}

// Destroys each 4-byte smart pointer in [first, last).
GT_FUNCTION(0x08C2AD44u, destroy_holders_2, Void, (Game &game, Ptr<u32> value, u32 head_end, u32)) {
    const Ptr<u32> first = value;
    const u32 last = head_end;
    GT_FRAME(0x10u);
    for (u32 holder = first; holder != last; holder += 4u) gt_core_holder_destroy(game, holder);
}

// Destroys the smart pointer at +4 of each 12-byte element in [first, last).
GT_FUNCTION(0x08C2ADCCu, destroy_element_holders, Void, (Game &game, Ptr<Object_08C2ADCC> value, u32 end, u32)) {
    const Ptr<Object_08C2ADCC> first = value;
    const u32 last = end;
    GT_FRAME(0x10u);
    for (u32 element = first; element != last; element += 0xCu) gt_core_holder_destroy(game, element + 4u);
}

// Destroys each 12-byte element in [first, last): the smart pointer at +8, then the member at +0.
GT_FUNCTION(0x08C2B500u, destroy_elements_3, Void, (Game &game, Ptr<u32> value, u32 end, u32)) {
    const Ptr<u32> first = value;
    const u32 last = end;
    GT_FRAME(0x10u);
    for (u32 element = first; element != last; element += 0xCu) {
        gt_core_holder_destroy(game, element + 8u);
        Symbol_release(game, element);
    }
}

// Vector-of-words insert (vector, position, value pointer), with the helpers 0x08C2BF70 (copy) and 0x08C2BF60 (destroy).
GT_FUNCTION(0x08C2C09Cu, insert_word_with_word_copy_helpers, Void, (Game &game, Ptr<Object_08C2ABE4> vector, Ptr<Object_08C2C09C_1> position, u32 value)) {
    insert_word_157(game, vector, position, value, text_08CB1E6C, 0x08C2BF70u, 0x08C2BF60u);
}

// Copy-constructs the 12-byte records of [first, last) into `destination` and returns the end of the copies.
GT_FUNCTION(0x08C2C36Cu, copy_construct_value_word_holder_records, Void, (Game &game, Ptr<u32> position, Ptr<u32> end, u32 destination)) {
    const Ptr<u32> first = position;
    const Ptr<u32> last = end;
    GT_FRAME(0x20u);
    for (u32 source = first; source != last; source += 0xCu) {
        if (destination != 0u) {
            Symbol_copy(game, destination, source);
            put(game, destination + 4u, word(game, source + 4u));
            Holder_copy_3(game, destination + 8u, source + 8u);
        }
        destination += 0xCu;
    }
}

// Makes a 0x24-byte object (vtable 0x08CD44A8) from the name `text` and the two word pairs, wraps it in a
// smart pointer and hands that to 0x08A7C5C8 on `self`.
GT_FUNCTION(0x08C2D27Cu, construct_byte_data_property_object, Void, (Game &game, Ptr<Object_08808D54> self, u32 text, Ptr<Object_08C2D27C_2> first_pair, Ptr<Object_08C2D27C_3> second_pair)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, object_slot, 0u);
    GT_LOCAL(Object_08A7C5C8_1, holder, 4u);
    GT_LOCAL(Object_08A69B3C, name, 8u);
    const u32 first_pair_0 = first_pair->f0;
    const u32 first_pair_4 = first_pair->f4;
    const u32 second_pair_0 = second_pair->f0;
    const u32 second_pair_4 = second_pair->f4;
    Symbol_from_text(game, &name, text);
    const Ptr<Object_08C2C8EC> object = allocate_memory(game, 0x24u, 4u);
    Class_08CD4120_construct(game, address_of(object->method_table), address_of(name));
    object->method_table = methods_08CD44A8;
    object->first_step = first_pair_4;
    object->first_adjust = first_pair_0;
    object->second_step = second_pair_4;
    object->second_adjust = second_pair_0;
    Symbol_release(game, &name.symbol);
    object_slot = object;
    func_08A5D414(game, &holder.value_holder, address_of(object_slot));
    call_method_with_resolved_value(game, self, &holder);
    gt_core_holder_destroy(game, &holder.value_holder);
}

// Swaps the smart pointers of [first, last) with those starting at `other`; returns the end of the second range.
GT_FUNCTION(0x08C2E14Cu, swap_holder_ranges, Void, (Game &game, Ptr<u32> value, Ptr<u32> end, Ptr<u32> other)) {
    const Ptr<u32> first = value;
    const Ptr<u32> last = end;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, saved, 0u);
    for (u32 holder = first; holder != last;) {
        Holder_copy_3(game, address_of(saved), holder);
        if (holder != other) gt_core_holder_reset(game, holder, *other);
        holder += 4u;
        if (other != address_of(saved)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(other), saved);
        ++other;
        gt_core_holder_destroy(game, &saved);
    }
}

} // namespace gt::game
