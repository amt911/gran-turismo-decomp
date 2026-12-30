// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// String assignment (52 instructions; basic_string::operator=(const basic_string &) of the 1-byte-character string with its reference-counted
// representation at data - 0xC: {length, capacity, refcount}): this = a0 (one word, the data pointer), source_string = the source (the address of its data pointer).
// The same representation: nothing happens (v0 = this). Otherwise the source's share is taken: when its refcount (rep + 8, signed) is not negative the data
// is shared (the count is raised with func_08B6085C(data - 4, 1) unless it is the empty representation `empty`), else `clone`(rep, &frame, 0) makes a copy;
// the old representation of this loses a reference (exchange_and_add(data - 4, -1)) unless it is the empty one and is freed with `release`(rep, &frame) when
// the count answers not-positive; this[0] = the new data. v0 = this.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the source being the shared empty representation (the `beql` is taken: its likely delay
// slot sets s3 = the source data and the code goes straight to the release of the old one, with v1 still the old data pointer).
u32 string_assign(Game &game, u32 self, u32 source_string, u32 empty, u32 clone, u32 release) {
    GT_FRAME(0x30u);
    u32 current = word(game, self);
    const u32 source = word(game, source_string);
    const u32 source_rep = source - 0xCu;
    if (current - 0xCu == source_rep) {
        low_word_before(game, self); return self;
    }
    u32 next;
    if (static_cast<s32>(word(game, source_rep + 8u)) < 0) {
        next = call_address(game, clone, {source_rep, frame.at(0u), 0u}).v0;
        current = word(game, self);
    } else {
        next = source;
        if (source_rep != empty) {
            func_08B6085C(game, source - 4u, 1u);
            current = word(game, self);
        }
    }
    const u32 old_rep = current - 0xCu;
    if (old_rep != empty) {
        const u32 count = exchange_and_add(game, current - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) (void)call_address(game, release, {old_rep, frame.at(0u)});
    }
    put(game, self, next);
    return self;
}

// Vector erase of reference-counted pointers (50 instructions; vector<holder>::erase(first, last)): a0 = the vector {begin, end, ...}, a1 = the destination
// (first), a2 = the first element kept. The elements from a2 to the end are assigned one by one to the destination and up (gt_core_holder_reset(dst, *src), skipped when
// the two addresses are the same), then `destroy`(dst_end, end, &frame) destroys what is left, and end -= (a2 - a1) & ~3. v0 = the destination.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a positive count (the `blez` falls into the loop; the `beq` skips the assignment when
// source and destination are the same, its delay slot sets a0; the `bne` repeats until the counter reaches the count). The compared cases have nothing to move.
void vector_erase_pointers(Game &game, u32 self, u32 destination, u32 from, u32 destroy) {
    GT_FRAME(0x40u);
    const s32 count = static_cast<s32>(word(game, self + 4u) - from) >> 2;
    u32 source = from;
    u32 target = destination;
    for (s32 i = 0; i < count; ++i) {
        if (source != target) (void)gt_core_holder_reset(game, target, word(game, source));
        source += 4u;
        target += 4u;
    }
    call_address(game, destroy, {target, word(game, self + 4u), frame.at(0u)});
    const u32 end = word(game, self + 4u) - ((from - destination) & ~3u);
    put(game, self + 4u, end);
}

// Erase a string-keyed subtree with a holder (44 instructions, recursive through its own address; batch 78's "erase_str" plus a holder in each node): a0 = the owner,
// a1 = a node (null: nothing, v0 untouched). For each node, from the first: erase(owner, node[3]); the holder at node + holder_offset is released
// (gt_core_holder_destroy), the left child node[2] is read before that call; unless the string at node[4] is the shared empty one (0x08D74FD0 + 0xC),
// exchange_and_add(string - 4, -1) drops its count and, when the answer is not positive, String_free_block(string - 0xC, &frame) frees it; then the node is freed with
// free_memory(node, node_size, 4) and the walk goes on with the left child. v0 = the last free's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the shared empty string (the `beq` lands on the free of the node, a0 = string - 4 from
// its delay slot) and a count above zero after the decrement (the `bgtz` lands on the free of the node).
void erase_release(Game &game, u32 owner, u32 node, u32 self_address, u32 holder_offset, u32 node_size) {
    if (node == 0u) return;
    GT_FRAME(0x30u);
    do {
        call_address(game, self_address, {owner, word(game, node + 0xCu)});
        const u32 left = word(game, node + 8u);
        gt_core_holder_destroy(game, node + holder_offset);
        const u32 string = word(game, node + 0x10u);
        const u32 rep = string - 0xCu;
        if (rep != &g_empty_string_sentinel) {
            const u32 count = exchange_and_add(game, string - 4u, 0xFFFFFFFFu);
            if (static_cast<s32>(count) <= 0) (void)String_free_block(game, rep);
        }
        free_memory(game, node);
        node = left;
    } while (node != 0u);
}

} // namespace

// func_XXXXXXXX (string_assign): see string_assign (empty representation, clone, release).
GT_FUNCTION(0x08B855E0u, String_assign, Word, (Game &game, Ptr<u32> self, Ptr<u32> source)) {
    return string_assign(game, self, source, &g_empty_string_sentinel, 0x08B854DCu, 0x08B8542Cu);
}

// func_XXXXXXXX (vector_erase_pointers): see vector_erase_pointers (destroy).
GT_FUNCTION(0x08B85798u, erase_holder_range, Void, (Game &game, Ptr<Object_089E8408_current> self, u32 destination, Ptr<u32> from)) {
    vector_erase_pointers(game, self, destination, from, 0x08B85754u);
}

GT_FUNCTION(0x08B957D8u, assign_shared_string, Word, (Game &game, Ptr<Object_088B0AA0> self, Ptr<Object_088B0AA0> source)) {
    return string_assign(game, self, source, data_shared_empty_cell, 0x08B94288u, 0x08B93554u);
}

GT_FUNCTION(0x08C012FCu, erase_subtree_2, Void, (Game &game, Ptr<Object_0896BF44> owner, Ptr<Object_08B5F174> node)) {
    erase_release(game, owner, node, 0x08C012FCu, 24u, 28u);
}

GT_FUNCTION(0x08C028F0u, erase_box_vector_elements, Void, (Game &game, Ptr<Object_089E8408_current> self, u32 destination, Ptr<u32> from)) {
    vector_erase_pointers(game, self, destination, from, 0x08C026B8u);
}

} // namespace gt::game
