// Structured rewrites of functions from 08C287AC on, in address order (each was a register-style body before; same address, same behaviour).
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

// Inserts the word at `value` before `position` in a vector of words {begin, end, capacity}, growing it when it is full.
static void insert_word_157(Runtime &rt, AllegrexContext &ctx, u32 message, u32 copy_range, u32 destroy_range) {
    const u32 vector = argument(ctx, 0), position = argument(ctx, 1), value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    u32 end = word(rt, vector + 4u);
    if (end != word(rt, vector + 8u)) {
        if (end != 0u) {
            put(rt, end, word(rt, end - 4u));
            end = word(rt, vector + 4u);
        }
        const u32 last = end - 4u;
        put(rt, vector + 4u, end + 4u);
        const u32 bytes = (last - position) & ~3u;
        const u32 inserted = word(rt, value);
        call(rt, ctx, guest::memmove, {end - bytes, position, bytes});
        put(rt, position, inserted);
        return;
    }
    u32 count = static_cast<u32>(signed_of(end - word(rt, vector)) >> 2);
    if (count == 0x3FFFFFFFu) count = call(rt, ctx, 0x08B5ADDCu, {message});
    u32 capacity_bytes = 4u;
    if (count != 0u) capacity_bytes = count * 2u < count ? 0xFFFFFFFCu : count * 8u;
    const u32 block = call(rt, ctx, 0x08A5BC20u, {capacity_bytes, 4u});
    const u32 slot = call(rt, ctx, copy_range, {word(rt, vector), position, block, frame.at(2u)});
    if (slot != 0u) put(rt, slot, word(rt, value));
    const u32 new_end = call(rt, ctx, copy_range, {position, word(rt, vector + 4u), slot + 4u, frame.at(1u)});
    call(rt, ctx, destroy_range, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
    const u32 old_begin = word(rt, vector);
    const s32 old_count = signed_of(word(rt, vector + 8u) - old_begin) >> 2;
    if (old_begin != 0u) call(rt, ctx, 0x08A5BC54u, {old_begin, static_cast<u32>(old_count) * 4u, 4u});
    put(rt, vector + 8u, block + capacity_bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, block);
    give(ctx, block + capacity_bytes);
}

} // namespace

// Lower bound in a string-keyed tree (this, key): returns the first node whose key is not less than `key`, or the end
// node (this + 4). Nodes hold left at +8, right at +0xC and the key at +0x10; this[0] is the comparator.
void func_08C287AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 tree = argument(ctx, 0), key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    const u32 candidate = frame.at(0x10u);
    u32 node = word(rt, tree + 8u);
    put(rt, candidate, tree + 4u);
    while (node != 0u) {
        const u32 comparator = word(rt, tree);
        if (string_less_157(rt, ctx, frame, comparator, node + 0x10u, key) != 0u) {
            node = word(rt, node + 0xCu);
        } else {
            const u32 next = word(rt, node + 8u);
            put(rt, candidate, node);
            node = next;
        }
    }
    give(ctx, word(rt, candidate));
}

// Creates a tree node for the pair of strings at `value` and links it under `parent` (map, force_left, parent, value);
// without force_left the side comes from comparing the new key with the parent's. Returns the node.
void func_08C28918(Runtime &rt, AllegrexContext &ctx) {
    const u32 map = argument(ctx, 0), force_left = argument(ctx, 1), parent = argument(ctx, 2), value = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    const u32 header = map + 4u;
    u32 left = 1u;
    if (force_left == 0u && parent != header) {
        const u32 comparator = word(rt, map);
        left = string_less_157(rt, ctx, frame, comparator, value, parent + 0x10u) != 0u ? 1u : 0u;
    }
    const u32 node = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    if (node + 0x10u != 0u) {
        call(rt, ctx, 0x08A76ABCu, {node + 0x10u, value});
        call(rt, ctx, 0x08A76ABCu, {node + 0x14u, value + 4u});
    }
    call(rt, ctx, 0x08B5F2B8u, {left, node, parent, header});
    put(rt, map + 0x14u, word(rt, map + 0x14u) + 1u);
    give(ctx, node);
}

// Vector-of-words insert (vector, position, value pointer), with the helpers 0x08C2AA90 (copy) and 0x08C2AA80 (destroy).
void func_08C2ABE4(Runtime &rt, AllegrexContext &ctx) {
    insert_word_157(rt, ctx, 0x08CB1CA0u, 0x08C2AA90u, 0x08C2AA80u);
}

// Destroys each 4-byte smart pointer in [first, last).
void func_08C2AD44(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0), last = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    for (u32 holder = first; holder != last; holder += 4u) call(rt, ctx, guest::holder_destroy, {holder});
}

// Destroys the smart pointer at +4 of each 12-byte element in [first, last).
void func_08C2ADCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0), last = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    for (u32 element = first; element != last; element += 0xCu) call(rt, ctx, guest::holder_destroy, {element + 4u});
}

// Destroys each 12-byte element in [first, last): the smart pointer at +8, then the member at +0.
void func_08C2B500(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0), last = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    for (u32 element = first; element != last; element += 0xCu) {
        call(rt, ctx, guest::holder_destroy, {element + 8u});
        call(rt, ctx, 0x08A69D68u, {element});
    }
}

// Vector-of-words insert (vector, position, value pointer), with the helpers 0x08C2BF70 (copy) and 0x08C2BF60 (destroy).
void func_08C2C09C(Runtime &rt, AllegrexContext &ctx) {
    insert_word_157(rt, ctx, 0x08CB1E6Cu, 0x08C2BF70u, 0x08C2BF60u);
}

// Copy-constructs the 12-byte records of [first, last) into `destination` and returns the end of the copies.
void func_08C2C36C(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0), last = argument(ctx, 1);
    u32 destination = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    for (u32 source = first; source != last; source += 0xCu) {
        if (destination != 0u) {
            call(rt, ctx, 0x08A6972Cu, {destination, source});
            put(rt, destination + 4u, word(rt, source + 4u));
            call(rt, ctx, 0x08A76ABCu, {destination + 8u, source + 8u});
        }
        destination += 0xCu;
    }
    give(ctx, destination);
}

// Calls two member function pointers of `binding` (+0x14/+0x18 on the object at *a2, +0x1C/+0x20 on its result) with a
// temporary string built from t0, a2, a3, and stores the smart pointer made from the second answer in `output`.
void func_08C2CC88(Runtime &rt, AllegrexContext &ctx) {
    const u32 binding = argument(ctx, 0), output = argument(ctx, 1), object_ref = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 made = frame.at(4u), converted = frame.at(8u), text = frame.at(0xCu);
    call(rt, ctx, 0x08AA27A4u, {text, argument(ctx, 4), object_ref, argument(ctx, 3)});

    // A member function pointer: bit 0 of the second word says virtual, the rest is the offset added to `this`.
    const u32 first_step = word(rt, binding + 0x18u);
    const u32 base = word(rt, object_ref);
    const u32 first_member = word(rt, binding + 0x14u);
    const u32 first_self = base + static_cast<u32>(signed_of(first_step) >> 1);
    u32 first_target = first_member;
    if ((first_step & 1u) != 0u) first_target = word(rt, word(rt, first_self) + first_member);
    const u32 object = call_pointer(rt, ctx, first_target, {first_self, first_member});

    const u32 second_step = word(rt, binding + 0x20u);
    const u32 second_offset = static_cast<u32>(signed_of(second_step) >> 1);
    u32 second_target;
    if ((second_step & 1u) != 0u) {
        const u32 table = word(rt, object + second_offset);
        second_target = word(rt, table + word(rt, binding + 0x1Cu));
    } else {
        second_target = word(rt, binding + 0x1Cu);
    }
    call_pointer(rt, ctx, second_target, {made, object + second_offset, text});

    call(rt, ctx, 0x08C2C9C0u, {converted, made});
    const u32 pointer = word(rt, converted);
    if (output != converted) call(rt, ctx, guest::holder_reset, {output, pointer});
    call(rt, ctx, guest::holder_destroy, {converted});
    call(rt, ctx, guest::holder_destroy, {made});
    const u32 characters = word(rt, text);
    give(ctx, 0x08D74FD0u);  // the empty string it is compared with
    release_text_157(rt, ctx, characters, frame.at(0u));
}

// Makes a 0x24-byte object (vtable 0x08CD44A8) from the name a1 and the two word pairs at a2 and a3, wraps it in a
// smart pointer and hands that to 0x08A7C5C8 on `this`.
void func_08C2D27C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), source = argument(ctx, 1), first_pair = argument(ctx, 2), second_pair = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    const u32 object_slot = frame.at(0u), holder = frame.at(4u), name = frame.at(8u);
    const u32 first = word(rt, first_pair);
    const u32 second = word(rt, first_pair + 4u);
    const u32 third = word(rt, second_pair);
    const u32 fourth = word(rt, second_pair + 4u);
    call(rt, ctx, 0x08A69B3Cu, {name, source, first_pair, second_pair});
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x24u, 4u});
    call(rt, ctx, 0x08A80214u, {object, name});
    put(rt, object, 0x08CD44A8u);
    put(rt, object + 0x18u, second);
    put(rt, object + 0x14u, first);
    put(rt, object + 0x20u, fourth);
    put(rt, object + 0x1Cu, third);
    give(ctx, second);
    call(rt, ctx, 0x08A69D68u, {name, first, 0x08B80000u});
    put(rt, object_slot, object);
    call(rt, ctx, 0x08A5D414u, {holder, object_slot});
    call(rt, ctx, 0x08A7C5C8u, {self, holder});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Swaps the smart pointers of [first, last) with those starting at `other`; returns the end of the second range.
void func_08C2E14C(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0), last = argument(ctx, 1);
    u32 other = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 saved = frame.at(0u);
    for (u32 holder = first; holder != last;) {
        call(rt, ctx, 0x08A76ABCu, {saved, holder});
        if (holder != other) call(rt, ctx, guest::holder_reset, {holder, word(rt, other)});
        holder += 4u;
        if (other != saved) call(rt, ctx, guest::holder_reset, {other, word(rt, saved)});
        other += 4u;
        call(rt, ctx, guest::holder_destroy, {saved});
    }
    give(ctx, other);
}

} // namespace st_08C287AC
} // namespace gt::game

GT_DECOMP(0x08C287ACu, gt::game::st_08C287AC::func_08C287AC, gt::ReturnKind::Word);
GT_DECOMP(0x08C28918u, gt::game::st_08C287AC::func_08C28918, gt::ReturnKind::Word);
GT_DECOMP(0x08C2ABE4u, gt::game::st_08C287AC::func_08C2ABE4, gt::ReturnKind::Word);
GT_DECOMP(0x08C2AD44u, gt::game::st_08C287AC::func_08C2AD44, gt::ReturnKind::Word);
GT_DECOMP(0x08C2ADCCu, gt::game::st_08C287AC::func_08C2ADCC, gt::ReturnKind::Word);
GT_DECOMP(0x08C2B500u, gt::game::st_08C287AC::func_08C2B500, gt::ReturnKind::Word);
GT_DECOMP(0x08C2C09Cu, gt::game::st_08C287AC::func_08C2C09C, gt::ReturnKind::Word);
GT_DECOMP(0x08C2C36Cu, gt::game::st_08C287AC::func_08C2C36C, gt::ReturnKind::Word);
GT_DECOMP(0x08C2CC88u, gt::game::st_08C287AC::func_08C2CC88, gt::ReturnKind::Word);
GT_DECOMP(0x08C2D27Cu, gt::game::st_08C287AC::func_08C2D27C, gt::ReturnKind::Word);
GT_DECOMP(0x08C2E14Cu, gt::game::st_08C287AC::func_08C2E14C, gt::ReturnKind::Word);
