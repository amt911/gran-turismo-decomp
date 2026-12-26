// Structured rewrites of functions from 08C287AC on, in address order (each was a register-style body before; same address, same behaviour).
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
    const u32 result = frame.at(0u), first = frame.at(4u), second = frame.at(8u);
    for (u32 string = result; string != frame.at(0xCu); string += 4u) call(rt, ctx, 0x08A76AA0u, {string});
    if (first != left) call(rt, ctx, guest::holder_reset, {first, word(rt, left)});
    if (second != right) call(rt, ctx, guest::holder_reset, {second, word(rt, right)});
    const u32 facet = word(rt, comparator + 0x2Cu);
    if (facet == 0u) call(rt, ctx, guest::null_object_check, {0x08CB15A0u});
    call_virtual(rt, ctx, facet, 0xCCu, {facet, result, 2u, first});
    const u32 object = word(rt, result);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB15A0u});
    const u32 answer = call_virtual(rt, ctx, object, 0x30u, {object});
    for (u32 string = second; string != result; string -= 4u) call(rt, ctx, guest::holder_destroy, {string});
    call(rt, ctx, guest::holder_destroy, {result});
    return answer;
}

// Drops one use of the reference-counted string whose characters start at `text`; the shared empty string is left alone.
static void release_text_157(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_08C287AC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C287AC;

// Inserts the word at `value` before `position` in a vector of words {begin, end, capacity}, growing it when it is full.
static void insert_word_157(Game &game, u32 a0, u32 a1, u32 a2, u32 message, u32 copy_range, u32 destroy_range) {
    const u32 vector = a0, position = a1, value = a2;
    Frame frame(game, 0x30u);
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
    if (count == 0x3FFFFFFFu) count = static_cast<u32>(func_08B5ADDC(game, message));
    u32 capacity_bytes = 4u;
    if (count != 0u) capacity_bytes = count * 2u < count ? 0xFFFFFFFCu : count * 8u;
    const u32 block = func_08A5BC20(game, capacity_bytes, 4u);
    const u32 slot = call_address(game, copy_range, {word(game, vector), position, block, frame.at(2u)}).v0;
    if (slot != 0u) put(game, slot, word(game, value));
    const u32 new_end = call_address(game, copy_range, {position, word(game, vector + 4u), slot + 4u, frame.at(1u)}).v0;
    call_address(game, destroy_range, {word(game, vector), word(game, vector + 4u), frame.at(0u)});
    const u32 old_begin = word(game, vector);
    if (old_begin != 0u) func_08A5BC54(game, old_begin);
    put(game, vector + 8u, block + capacity_bytes);
    put(game, vector + 4u, new_end);
    put(game, vector, block);
}

// Lower bound in a string-keyed tree (this, key): returns the first node whose key is not less than `key`, or the end
// node (this + 4). Nodes hold left at +8, right at +0xC and the key at +0x10; this[0] is the comparator.
GT_FUNCTION(0x08C287ACu, func_08C287AC, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 tree = a0, key = a1;
    Frame frame(game, 0x50u);
    const u32 candidate = frame.at(0x10u);
    u32 node = word(game, tree + 8u);
    put(game, candidate, tree + 4u);
    while (node != 0u) {
        const u32 comparator = word(game, tree);
        if (string_less_157(game.rt, game.ctx, frame, comparator, node + 0x10u, key) != 0u) {
            node = word(game, node + 0xCu);
        } else {
            const u32 next = word(game, node + 8u);
            put(game, candidate, node);
            node = next;
        }
    }
    return word(game, candidate);
}

// Creates a tree node for the pair of strings at `value` and links it under `parent` (map, force_left, parent, value);
// without force_left the side comes from comparing the new key with the parent's. Returns the node.
GT_FUNCTION(0x08C28918u, func_08C28918, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 map = a0, force_left = a1, parent = a2, value = a3;
    Frame frame(game, 0x40u);
    const u32 header = map + 4u;
    u32 left = 1u;
    if (force_left == 0u && parent != header) {
        const u32 comparator = word(game, map);
        left = string_less_157(game.rt, game.ctx, frame, comparator, value, parent + 0x10u) != 0u ? 1u : 0u;
    }
    const u32 node = func_08A5BC20(game, 0x18u, 4u);
    if (node + 0x10u != 0u) {
        func_08A76ABC(game, node + 0x10u, value);
        func_08A76ABC(game, node + 0x14u, value + 4u);
    }
    func_08B5F2B8(game, left, node, parent, header);
    put(game, map + 0x14u, word(game, map + 0x14u) + 1u);
    return node;
}

// Vector-of-words insert (vector, position, value pointer), with the helpers 0x08C2AA90 (copy) and 0x08C2AA80 (destroy).
GT_FUNCTION(0x08C2ABE4u, func_08C2ABE4, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    insert_word_157(game, a0, a1, a2, 0x08CB1CA0u, 0x08C2AA90u, 0x08C2AA80u);
}

// Destroys each 4-byte smart pointer in [first, last).
GT_FUNCTION(0x08C2AD44u, func_08C2AD44, Void, (Game &game, u32 a0, u32 a1, u32)) {
    const u32 first = a0, last = a1;
    Frame frame(game, 0x10u);
    for (u32 holder = first; holder != last; holder += 4u) gt_core_holder_destroy(game, holder);
}

// Destroys the smart pointer at +4 of each 12-byte element in [first, last).
GT_FUNCTION(0x08C2ADCCu, func_08C2ADCC, Void, (Game &game, u32 a0, u32 a1, u32)) {
    const u32 first = a0, last = a1;
    Frame frame(game, 0x10u);
    for (u32 element = first; element != last; element += 0xCu) gt_core_holder_destroy(game, element + 4u);
}

// Destroys each 12-byte element in [first, last): the smart pointer at +8, then the member at +0.
GT_FUNCTION(0x08C2B500u, func_08C2B500, Void, (Game &game, u32 a0, u32 a1, u32)) {
    const u32 first = a0, last = a1;
    Frame frame(game, 0x10u);
    for (u32 element = first; element != last; element += 0xCu) {
        gt_core_holder_destroy(game, element + 8u);
        func_08A69D68(game, element);
    }
}

// Vector-of-words insert (vector, position, value pointer), with the helpers 0x08C2BF70 (copy) and 0x08C2BF60 (destroy).
GT_FUNCTION(0x08C2C09Cu, func_08C2C09C, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    insert_word_157(game, a0, a1, a2, 0x08CB1E6Cu, 0x08C2BF70u, 0x08C2BF60u);
}

// Copy-constructs the 12-byte records of [first, last) into `destination` and returns the end of the copies.
GT_FUNCTION(0x08C2C36Cu, func_08C2C36C, Void, (Game &game, u32 a0, u32 a1, u32 destination)) {
    const u32 first = a0, last = a1;
    Frame frame(game, 0x20u);
    for (u32 source = first; source != last; source += 0xCu) {
        if (destination != 0u) {
            func_08A6972C(game, destination, source);
            put(game, destination + 4u, word(game, source + 4u));
            func_08A76ABC(game, destination + 8u, source + 8u);
        }
        destination += 0xCu;
    }
}

// Makes a 0x24-byte object (vtable 0x08CD44A8) from the name a1 and the two word pairs at a2 and a3, wraps it in a
// smart pointer and hands that to 0x08A7C5C8 on `this`.
GT_FUNCTION(0x08C2D27Cu, func_08C2D27C, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 self = a0, source = a1, first_pair = a2, second_pair = a3;
    Frame frame(game, 0x40u);
    const u32 object_slot = frame.at(0u), holder = frame.at(4u), name = frame.at(8u);
    const u32 first = word(game, first_pair);
    const u32 second = word(game, first_pair + 4u);
    const u32 third = word(game, second_pair);
    const u32 fourth = word(game, second_pair + 4u);
    func_08A69B3C(game, name, source);
    const u32 object = func_08A5BC20(game, 0x24u, 4u);
    func_08A80214(game, object, name);
    put(game, object, 0x08CD44A8u);
    put(game, object + 0x18u, second);
    put(game, object + 0x14u, first);
    put(game, object + 0x20u, fourth);
    put(game, object + 0x1Cu, third);
    func_08A69D68(game, name);
    put(game, object_slot, object);
    func_08A5D414(game, holder, object_slot);
    func_08A7C5C8(game, self, holder);
    gt_core_holder_destroy(game, holder);
}

// Swaps the smart pointers of [first, last) with those starting at `other`; returns the end of the second range.
GT_FUNCTION(0x08C2E14Cu, func_08C2E14C, Void, (Game &game, u32 a0, u32 a1, u32 other)) {
    const u32 first = a0, last = a1;
    Frame frame(game, 0x30u);
    const u32 saved = frame.at(0u);
    for (u32 holder = first; holder != last;) {
        func_08A76ABC(game, saved, holder);
        if (holder != other) gt_core_holder_reset(game, holder, word(game, other));
        holder += 4u;
        if (other != saved) gt_core_holder_reset(game, other, word(game, saved));
        other += 4u;
        gt_core_holder_destroy(game, saved);
    }
}

} // namespace gt::game
