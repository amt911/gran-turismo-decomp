// Functions that share the helpers of this file.
#include "gt/globals/08C9F.hpp"
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CA5.hpp"
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CB1.hpp"
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// Shared box (25 instructions): this[0] = a1; box = operator_new(16); box[1] = 1, box[0] = vtable, box[2] = 1, box[3] = a1; this[1] = box; then the
// tail call ignore_variadic_arguments(this + 4, a1, a1, 1). v0 = box when the tail call starts.
// Branches: none, the function is straight-line.
void shared_box(Game &game, u32 self, u32 value, u32 vtable) {
    u32 box;
    {
        GT_FRAME(0x10u);
        put(game, self, value);
        box = static_cast<u32>(operator_new(game, 16u));
        put(game, box + 4u, 1u);
        put(game, box, vtable);
        put(game, box + 8u, 1u);
        put(game, box + 0xCu, value);
        put(game, self + 4u, box);
    }
    ignore_variadic_arguments(game, self + 4u, value, value, 1u);
}

// Member-function-pointer call, then a member-function-pointer tail call (37 instructions). this[0x14] / this[0x18] is the first pointer to member function
// {function, adjust} (adjust bit 0: virtual, so `function` is a vtable offset; adjust >> 1 is added to the object), this[0x1C] / this[0x20] the second.
// target_holder = the address of the object pointer. The first call is callee(object + adjust >> 1, adjust, object, function, callee) and returns a pointer p; the tail call
// is target(p + adjust2 >> 1, p) with t9 = target. The registers slot_address / slot_offset are left as the original leaves them for the tail callee.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the virtual forms (bit 0 of the first adjust: the `bnez` lands on
// `lw slot_address, 0(a0)` and the callee is *(*receiver + function); bit 0 of the second: the `beqz` is not taken, slot_offset = this[0x1C] is loaded before the vtable word and the
// target is *(*a0 + slot_offset), then the `j` into the shared epilogue); the routes only take the plain pointers.
u32 ptmf_tail(Game &game, u32 self, u32 target_holder) {
    u32 target;
    u32 receiver_next;
    u32 result;
    u32 slot_address;
    u32 slot_offset;
    {
        GT_FRAME(0x10u);
        const u32 adjust = word(game, self + 0x18u);
        const u32 function = word(game, self + 0x14u);
        const u32 object = word(game, target_holder);
        const u32 receiver = object + static_cast<u32>((static_cast<s32>(adjust) >> 1));
        u32 callee = function;
        if ((adjust & 1u) != 0u) callee = word(game, word(game, receiver) + function);
        result = call_address(game, callee, {receiver, adjust, object, function, callee}).v0;
        const u32 second = word(game, self + 0x20u);
        const u32 shift = static_cast<u32>((static_cast<s32>(second) >> 1));
        receiver_next = result + shift;
        if ((second & 1u) != 0u) {
            slot_offset = word(game, self + 0x1Cu);
            slot_address = word(game, receiver_next) + slot_offset;
            target = word(game, slot_address);
        } else {
            target = word(game, self + 0x1Cu);
            slot_address = 0u;
            slot_offset = shift;
        }
    }
    low_word_before(game, slot_address);
    return call_address(game, target, {receiver_next, result}).v0;
}

// The same with an extra argument (38 instructions): a1 = the object itself (not the address of a pointer), a2 = an extra value handed to the tail call as its
// second argument; the pointers are this[0x14] / [0x18] and this[0x24] / [0x28]. The first call is callee(object + adjust >> 1, object, function), the tail
// call target(p + adjust2 >> 1, extra).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the virtual forms of both pointers, as in ptmf_tail.
u32 ptmf_tail_arg_u32(Game &game, u32 self, u32 object, u32 extra) {
    u32 target;
    u32 receiver_next;
    u32 slot_address;
    u32 slot_offset;
    {
        GT_FRAME(0x10u);
        const u32 adjust = word(game, self + 0x18u);
        const u32 receiver = object + static_cast<u32>((static_cast<s32>(adjust) >> 1));
        const u32 function = word(game, self + 0x14u);
        u32 callee = function;
        if ((adjust & 1u) != 0u) callee = word(game, word(game, receiver) + function);
        const u32 result = call_address(game, callee, {receiver, object, function}).v0;
        const u32 second = word(game, self + 0x28u);
        const u32 shift = static_cast<u32>((static_cast<s32>(second) >> 1));
        receiver_next = result + shift;
        if ((second & 1u) != 0u) {
            slot_offset = word(game, self + 0x24u);
            slot_address = word(game, receiver_next) + slot_offset;
            target = word(game, slot_address);
        } else {
            target = word(game, self + 0x24u);
            slot_address = 0u;
            slot_offset = shift;
        }
    }
    low_word_before(game, slot_address);
    return call_address(game, target, {receiver_next, extra}).v0;
}

// Erase a string-keyed subtree (42 instructions, recursive through its own address): a0 = the owner, a1 = a node (null: nothing, v0 untouched). For each
// node, from the first: erase(owner, node[3]); the string pointer (node + string_offset) and the left child node[2] are read; unless the string is the
// shared empty one (0x08D74FD0 + 0xC), exchange_and_add(string - 4, -1) drops its count and, when the answer is not positive, String_free_block(string - 0xC, &frame)
// frees it; then the node is freed with free_memory(node, 0x18, 4) and the walk goes on with the left child. v0 = the last free's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the shared empty string (the `beq` lands on the free of the node
// with a0 = node set there; its delay slot only sets a0 = string - 4). The compared cases take both outcomes of the count test.
void erase_str(Game &game, u32 owner, u32 node, u32 self_address, u32 string_offset) {
    if (node == 0u) return;
    GT_FRAME(0x30u);
    do {
        (void)call_address(game, self_address, {owner, word(game, node + 0xCu)});
        const u32 string = word(game, node + string_offset);
        const u32 left = word(game, node + 8u);
        const u32 rep = string - 0xCu;
        if (rep != &g_empty_string_sentinel) {
            const u32 count = exchange_and_add(game, string - 4u, 0xFFFFFFFFu);
            if (static_cast<s32>(count) <= 0) (void)String_free_block(game, rep);
        }
        free_memory(game, node);
        node = left;
    } while (node != 0u);
}

// Release destructor (43 instructions): s = this[5]; this[0] = vtable (stored right after that load); if s != 0 its counter at +4 is decremented (ll / sc,
// one thread: a plain load and store) and, when it was 1, s's virtual slot +8 runs on s; then the counter at +8 is decremented the same way and, when it was
// 1, the virtual slot +0xC runs. this[0] = 0x08CBF488 (the base's vtable) and the tail call operator_delete(this), with v0 = that vtable.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a null s (the `beqz` lands on the final store: its delay slot is the
// first store of this[0]), and everything behind a first counter of 1: the compared cases all see a counter that is not 1 (the `bne` lands on the final store, its
// delay slot only loads the high half of the vtable address). For a counter of 1 the virtual slot +8 runs with a0 = s (the delay slot of the `jalr`), then the second
// counter is decremented the same way and, when it was 1, slot +0xC runs on s; the stores of both counters are the ll / sc loops read above, one thread.
void release_dtor(Game &game, u32 self, u32 vtable) {
    {
        GT_FRAME(0x10u);
        const u32 shared = word(game, self + 0x14u);
        put(game, self, vtable);
        if (shared != 0u) {
            const u32 before = word(game, shared + 4u);
            put(game, shared + 4u, before - 1u);
            if (before == 1u) {
                (void)call_address(game, word(game, word(game, shared) + 8u), {shared});
                const u32 weak = word(game, shared + 8u);
                put(game, shared + 8u, weak - 1u);
                if (weak == 1u) (void)call_address(game, word(game, word(game, shared) + 0xCu), {shared});
            }
        }
        put(game, self, methods_08CBF488);
    }
    operator_delete(game, self);
}

// Vector reserve (63 instructions) of a vector of words: a0 = the vector {begin, end, end_of_storage}, a1 = n. A count above 0x3FFFFFFF calls
// throw_length_error(message) (the length error, which does not return). When the capacity (in words) is below n: a new block of n words (allocate_memory(n * 4, 4)),
// copy(begin, end, block, &frame) moves the elements, destroy(this[0], this[1], &frame + 1) runs on the old range, the old block is freed with
// free_memory(old, capacity * 4, 4) when it exists, and the vector becomes {block, block + count * 4, block + n * 4}. v0 = the new end, or 0 when the
// capacity was enough.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the length error (a0 = the message in the delay slot of the jal;
// the callee does not return), and the whole growth: every compared case already has the capacity (the `beqz` lands on the epilogue with v0 = the sltu result 0).
// The growth body was read word by word: the block, the copy (a3 = sp), the destroy (a2 = sp + 1) and the free (skipped by a `beqz` on a null old block, whose delay
// slot only computes the capacity in words) follow the original's order, and the three stores are end of storage, end, begin.
u32 vector_reserve(Game &game, u32 self, u32 n, u32 message, u32 copy, u32 destroy) {
    u32 result = 0u;
    GT_FRAME(0x30u);
    if (n > 0x3FFFFFFFu) {
        (void)(result = static_cast<u32>(throw_length_error(game, message)));
        return result;
    }
    const u32 storage_end = word(game, self + 8u);
    const u32 begin = word(game, self);
    const u32 capacity = static_cast<u32>(static_cast<s32>(storage_end - begin) >> 2);
    if (!(capacity < n)) {
        return 0u;
    }
    const u32 end = word(game, self + 4u);
    const u32 bytes = n << 2;
    const u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
    const u32 block = allocate_memory(game, bytes, 4u);
    (void)call_address(game, copy, {begin, end, block, frame.at(0u)});
    (void)call_address(game, destroy, {word(game, self), word(game, self + 4u), frame.at(1u)});
    const u32 old = word(game, self);
    if (old != 0u) (void)free_memory(game, old);
    const u32 new_end = block + (count << 2);
    put(game, self + 8u, block + bytes);
    put(game, self + 4u, new_end);
    put(game, self, block);
    return new_end;
}

// Vector reserve (63 instructions) of a vector of words: a0 = the vector {begin, end, end_of_storage}, a1 = n. A count above 0x3FFFFFFF calls
// throw_length_error(message) (the length error, which does not return). When the capacity (in words) is below n: a new block of n words (allocate_memory(n * 4, 4)),
// copy(begin, end, block, &frame) moves the elements, destroy(this[0], this[1], &frame + 1) runs on the old range, the old block is freed with
// free_memory(old, capacity * 4, 4) when it exists, and the vector becomes {block, block + count * 4, block + n * 4}. v0 = the new end, or 0 when the
// capacity was enough.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the length error (a0 = the message in the delay slot of the jal;
// the callee does not return), and the whole growth: every compared case already has the capacity (the `beqz` lands on the epilogue with v0 = the sltu result 0).
// The growth body was read word by word: the block, the copy (a3 = sp), the destroy (a2 = sp + 1) and the free (skipped by a `beqz` on a null old block, whose delay
// slot only computes the capacity in words) follow the original's order, and the three stores are end of storage, end, begin.
void vector_reserve_void(Game &game, u32 self, u32 n, u32 message, u32 copy, u32 destroy) {
    GT_FRAME(0x30u);
    if (n > 0x3FFFFFFFu) {
        (void)throw_length_error(game, message);
        return;
    }
    const u32 storage_end = word(game, self + 8u);
    const u32 begin = word(game, self);
    const u32 capacity = static_cast<u32>(static_cast<s32>(storage_end - begin) >> 2);
    if (!(capacity < n)) {
        return;
    }
    const u32 end = word(game, self + 4u);
    const u32 bytes = n << 2;
    const u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
    const u32 block = allocate_memory(game, bytes, 4u);
    (void)call_address(game, copy, {begin, end, block, frame.at(0u)});
    (void)call_address(game, destroy, {word(game, self), word(game, self + 4u), frame.at(1u)});
    const u32 old = word(game, self);
    if (old != 0u) (void)free_memory(game, old);
    const u32 new_end = block + (count << 2);
    put(game, self + 8u, block + bytes);
    put(game, self + 4u, new_end);
    put(game, self, block);
}

// Vector reserve through malloc (61 instructions) of a vector whose elements are 1 << shift bytes (words, or pairs of words): the same protocol as
// vector_reserve, but the block comes from gt_libc_malloc(n << shift) (no alignment argument) and the old one is freed with gt_libc_free(old) when it is not null;
// the length limit is 0x3FFFFFFF >> (shift - 2). copy(begin, end, block, &frame) and destroy(this[0], this[1], &frame + 1) are the member's. v0 = the new end,
// or 0 when the capacity was enough.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the length error (the callee does not return) and the whole growth
// (every compared case already has the capacity: the `beqz` lands on the epilogue with v0 = 0). The growth body was read word by word as in vector_reserve; a null old
// block skips the free (the `beqz`, its delay slot only computes the new end's offset). n = 0 cannot reach the allocation: the capacity is never below it.
void reserve_malloc_void(Game &game, u32 self, u32 n, u32 message, u32 copy, u32 destroy, unsigned shift) {
    GT_FRAME(0x30u);
    if (n > (0x3FFFFFFFu >> (shift - 2u))) {
        (void)throw_length_error(game, message);
        return;
    }
    const u32 storage_end = word(game, self + 8u);
    const u32 begin = word(game, self);
    const u32 capacity = static_cast<u32>(static_cast<s32>(storage_end - begin) >> shift);
    if (!(capacity < n)) {
        return;
    }
    const u32 end = word(game, self + 4u);
    const u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> shift);
    u32 block = 0u;
    u32 bytes = 0u;
    if (n != 0u) {
        bytes = n << shift;
        block = static_cast<u32>(gt_libc_malloc(game, bytes));
    }
    (void)call_address(game, copy, {begin, end, block, frame.at(0u)});
    (void)call_address(game, destroy, {word(game, self), word(game, self + 4u), frame.at(1u)});
    const u32 old = word(game, self);
    if (old != 0u) (void)gt_libc_free(game, old);
    const u32 new_end = block + (count << shift);
    put(game, self + 8u, block + bytes);
    put(game, self + 4u, new_end);
    put(game, self, block);
}

// Tree find (66 instructions): a0 = the tree (header at +4, root at +8), a1 = the address of the key's character pointer (the string's length is the word
// before its characters). Each node holds its key pointer at +0x10, left child +8, right child +0xC. The walk of tree_lower_bound (batch 77) finds the
// candidate; then, when it is not the header, the key is compared with the candidate's the other way round (gt_libc_memcmp(key, candidate key, min(lengths)),
// the length difference when it is 0) and the candidate is the answer when the order is not negative, else the header. v0 = the node or the header.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): an empty tree (the `beqz` on the root lands on the comparison of the
// candidate with the header, equal: v0 = the header). Both directions of the walk, a candidate and the final comparison occur in the compared cases.
u32 tree_find(Game &game, u32 tree, u32 key_slot) {
    GT_FRAME(0x30u);
    const u32 header = tree + 4u;
    u32 candidate = header;
    u32 node = word(game, tree + 8u);
    if (node != 0u) {
        const u32 key = word(game, key_slot);
        do {
            const u32 node_key = word(game, node + 0x10u);
            const u32 node_length = word(game, node_key - 12u);
            const u32 key_length = word(game, key - 12u);
            const u32 shorter = key_length < node_length ? key_length : node_length;
            u32 order = node_length - key_length;
            const u32 compared = gt_libc_memcmp(game, node_key, key, shorter);
            if (compared != 0u) order = compared;
            if (static_cast<s32>(order) < 0) {
                node = word(game, node + 0xCu);
            } else {
                const u32 left = word(game, node + 8u);
                candidate = node;
                node = left;
            }
        } while (node != 0u);
    }
    u32 result = header;
    if (candidate != header) {
        const u32 key = word(game, key_slot);
        const u32 key_length = word(game, key - 12u);
        const u32 candidate_key = word(game, candidate + 0x10u);
        const u32 candidate_length = word(game, candidate_key - 12u);
        const u32 shorter = candidate_length < key_length ? candidate_length : key_length;
        u32 order = key_length - candidate_length;
        const u32 compared = gt_libc_memcmp(game, key, candidate_key, shorter);
        if (compared != 0u) order = compared;
        if (static_cast<s32>(order) >= 0) result = candidate;
    }
    return result;
}

} // namespace

// func_XXXXXXXX (vector reserve through malloc, words): see reserve_malloc.
GT_FUNCTION(0x08B8EA8Cu, reserve_word_capacity, Void, (Game &game, Ptr<Object_08B8EA8C> self, u32 n)) {
    reserve_malloc_void(game, self, n, text_08C9F59C, 0x08B8E87Cu, 0x08B8E4D0u, 2u);
}

// func_XXXXXXXX (vector reserve through malloc, pairs of words): see reserve_malloc.
GT_FUNCTION(0x08BA81B4u, reserve_vector_capacity, Void, (Game &game, Ptr<Object_08B8EA8C> self, u32 n)) {
    reserve_malloc_void(game, self, n, text_08CA0708, 0x08BA8164u, 0x08B8E5D8u, 3u);
}

GT_FUNCTION(0x08BA9878u, reserve_vector_capacity_2, Void, (Game &game, Ptr<Object_08B8EA8C> self, u32 n)) {
    reserve_malloc_void(game, self, n, text_08CA0730, 0x08BA9338u, 0x08B8E594u, 3u);
}

// func_XXXXXXXX (release_dtor): see release_dtor.
GT_FUNCTION(0x08BB0408u, Class_08CC2FA8_destroy_and_free, Void, (Game &game, Ptr<Object_08BAED0C> self)) {
    release_dtor(game, self, methods_08CC2FA8);
}

GT_FUNCTION(0x08BB055Cu, Class_08CC2F90_destroy_and_free, Void, (Game &game, Ptr<Object_08BAEEBC> self)) {
    release_dtor(game, self, methods_08CC2F90);
}

GT_FUNCTION(0x08BC71E0u, Class_08CC52B8_destroy_and_free, Void, (Game &game, Ptr<Object_08BC1FE8> self)) {
    release_dtor(game, self, methods_08CC52B8);
}

// func_XXXXXXXX (shared_box): see shared_box.
GT_FUNCTION(0x08BDB33Cu, make_shared_box, Void, (Game &game, u32 self, Ptr<Object_08AF23C0> value)) {
    shared_box(game, self, value, methods_08CC5798);
}

GT_FUNCTION(0x08BDB3C0u, make_shared_box_2, Void, (Game &game, u32 self, Ptr<Object_08AF23FC> value)) {
    shared_box(game, self, value, methods_08CC5780);
}

GT_FUNCTION(0x08BDB484u, make_shared_box_3, Void, (Game &game, u32 self, Ptr<Object_08AF2238> value)) {
    shared_box(game, self, value, methods_08CC5738);
}

// Class_08CCDB70_call_member_with_argument with other constants:
GT_FUNCTION(0x08BEB724u, Class_08CCDC00_call_member_with_argument, Word, (Game &game, u32 self, u32 object, u32 extra)) {
    return ptmf_tail_arg_u32(game, self, object, extra);
}

// Batch 141 (2026-10-25): the rest of this family, which no route reaches — verified by synthetic cases.
GT_FUNCTION(0x08BEBA90u, Class_08CCDB70_call_member_with_argument, Word, (Game &game, u32 self, u32 object, u32 extra)) {
    return ptmf_tail_arg_u32(game, self, object, extra);
}

// func_XXXXXXXX (ptmf_tail_arg): see ptmf_tail_arg.
GT_FUNCTION(0x08BEBD58u, Class_08CCDB28_call_member_with_argument, Word, (Game &game, u32 self, u32 object, u32 extra)) {
    return ptmf_tail_arg_u32(game, self, object, extra);
}

GT_FUNCTION(0x08BEC040u, Class_08CCDA98_call_member_with_argument, Word, (Game &game, u32 self, u32 object, u32 extra)) {
    return ptmf_tail_arg_u32(game, self, object, extra);
}

GT_FUNCTION(0x08BEFD54u, Class_08CCE1C8_call_member_with_argument, Word, (Game &game, u32 self, u32 object, u32 extra)) {
    return ptmf_tail_arg_u32(game, self, object, extra);
}

GT_FUNCTION(0x08BF24ECu, Class_08CCE450_call_member_with_argument, Word, (Game &game, u32 self, u32 object, u32 extra)) {
    return ptmf_tail_arg_u32(game, self, object, extra);
}

// Class_08CCED20_call_member_pointer with other constants:
GT_FUNCTION(0x08BF282Cu, Class_08CCE3C0_call_member_function, Word, (Game &game, Ptr<Object_08BF282C> self, u32, u32 target_holder)) {
    return ptmf_tail(game, self, target_holder);
}

GT_FUNCTION(0x08BF3B14u, Class_08CCE4F8_call_member_with_argument, Word, (Game &game, Ptr<Object_08BF3AF8> self, u32 object, u32 extra)) {
    return ptmf_tail_arg_u32(game, self, object, extra);
}

GT_FUNCTION(0x08BF5B70u, Class_08CCE7F0_call_member_with_argument, Word, (Game &game, u32 self, u32 object, u32 extra)) {
    return ptmf_tail_arg_u32(game, self, object, extra);
}

GT_FUNCTION(0x08BF7B00u, Class_08CCE8C8_call_member_with_argument, Word, (Game &game, u32 self, u32 object, u32 extra)) {
    return ptmf_tail_arg_u32(game, self, object, extra);
}

// func_XXXXXXXX (vector_reserve): see vector_reserve.
GT_FUNCTION(0x08BFA998u, reserve_root_window_widget_list, Void, (Game &game, Ptr<Object_08BFA998> self, u32 n)) {
    vector_reserve_void(game, self, n, text_08CA5130, 0x08BF91ACu, 0x08BF919Cu);
}

GT_FUNCTION(0x08BFB8DCu, reserve_pointer_vector, Void, (Game &game, Ptr<Object_08BFA998> self, u32 n)) {
    vector_reserve_void(game, self, n, text_08CA5130, 0x08BF8DBCu, 0x08BF8B48u);
}

// func_XXXXXXXX (ptmf_tail): see ptmf_tail.
GT_FUNCTION(0x08BFBCB8u, Class_08CCED20_call_member_pointer, Word, (Game &game, Ptr<Object_08BF282C> self, u32, u32 target_holder)) {
    return ptmf_tail(game, self, target_holder);
}

GT_FUNCTION(0x08BFC460u, Class_08CCEC00_call_member_with_argument, Word, (Game &game, u32 self, u32 object, u32 extra)) {
    return ptmf_tail_arg_u32(game, self, object, extra);
}

GT_FUNCTION(0x08BFD460u, Class_08CCEDF0_call_member_with_argument, Word, (Game &game, u32 self, u32 object, u32 extra)) {
    return ptmf_tail_arg_u32(game, self, object, extra);
}

GT_FUNCTION(0x08BFE724u, Class_08CCEF20_call_member_with_argument, Word, (Game &game, u32 self, u32 object, u32 extra)) {
    return ptmf_tail_arg_u32(game, self, object, extra);
}

// func_XXXXXXXX (tree_find): see tree_find.
GT_FUNCTION(0x08C00B08u, find_container_tree_node, Word, (Game &game, u32 tree, u32 key_slot)) {
    return tree_find(game, tree, key_slot);
}

// func_XXXXXXXX (erase_str): see erase_str.
GT_FUNCTION(0x08C00FECu, erase_string_subtree, Void, (Game &game, Ptr<Object_0896BF44> owner, u32 node)) {
    erase_str(game, owner, node, 0x08C00FECu, 0x00000014u);
}

GT_FUNCTION(0x08C03A90u, Class_08CCF3F8_call_member_with_argument, Word, (Game &game, u32 self, u32 object, u32 extra)) {
    return ptmf_tail_arg_u32(game, self, object, extra);
}

GT_FUNCTION(0x08C0407Cu, Class_08CCF320_call_member_on_target, Word, (Game &game, Ptr<Object_08BF282C> self, u32, u32 target_holder)) {
    return ptmf_tail(game, self, target_holder);
}

GT_FUNCTION(0x08C04320u, Class_08CCF2D8_call_member_with_argument, Word, (Game &game, u32 self, u32 object, u32 extra)) {
    return ptmf_tail_arg_u32(game, self, object, extra);
}

GT_FUNCTION(0x08C04648u, Class_08CCF460_call_member_with_argument, Word, (Game &game, u32 self, u32 object, u32 extra)) {
    return ptmf_tail_arg_u32(game, self, object, extra);
}

GT_FUNCTION(0x08C057C0u, Class_08CCF580_call_member_with_argument, Word, (Game &game, u32 self, u32 object, u32 extra)) {
    return ptmf_tail_arg_u32(game, self, object, extra);
}

GT_FUNCTION(0x08C0606Cu, Class_08CCF4A8_call_member_chain_with_argument, Word, (Game &game, Ptr<Object_08C04620> self, u32 object, u32 extra)) {
    return ptmf_tail_arg_u32(game, self, object, extra);
}

// Class_08CCED20_call_member_pointer with other constants:
GT_FUNCTION(0x08C08078u, Class_08CCF790_call_member_pointer, Word, (Game &game, Ptr<Object_08BF282C> self, u32, u32 target_holder)) {
    return ptmf_tail(game, self, target_holder);
}

GT_FUNCTION(0x08C08BD4u, Class_08CCF820_call_member_chain_with_argument, Word, (Game &game, u32 self, u32 object, u32 extra)) {
    return ptmf_tail_arg_u32(game, self, object, extra);
}

GT_FUNCTION(0x08C08ED4u, Class_08CCF7D8_call_member_chain_with_argument, Word, (Game &game, u32 self, u32 object, u32 extra)) {
    return ptmf_tail_arg_u32(game, self, object, extra);
}

GT_FUNCTION(0x08C097CCu, Class_08CCF910_call_member_pointer_with_argument, Word, (Game &game, u32 self, u32 object, u32 extra)) {
    return ptmf_tail_arg_u32(game, self, object, extra);
}

GT_FUNCTION(0x08C0A058u, Class_08CCF9E8_call_member_pointer_on_holder, Word, (Game &game, Ptr<Object_08BF282C> self, u32, u32 target_holder)) {
    return ptmf_tail(game, self, target_holder);
}

GT_FUNCTION(0x08C0DD50u, erase_string_key, Void, (Game &game, Ptr<Object_0896BF44> owner, u32 node)) {
    erase_str(game, owner, node, 0x08C0DD50u, 0x00000010u);
}

GT_FUNCTION(0x08C0EF94u, Class_08CCFDD8_call_member_with_argument, Word, (Game &game, u32 self, u32 object, u32 extra)) {
    return ptmf_tail_arg_u32(game, self, object, extra);
}

GT_FUNCTION(0x08C0F638u, Class_08CCFE20_call_member_with_argument, Word, (Game &game, u32 self, u32 object, u32 extra)) {
    return ptmf_tail_arg_u32(game, self, object, extra);
}

GT_FUNCTION(0x08C120E8u, Class_08CD0080_call_member_pointer_with_arg, Word, (Game &game, u32 self, u32 object, u32 extra)) {
    return ptmf_tail_arg_u32(game, self, object, extra);
}

GT_FUNCTION(0x08C132E8u, Class_08CD0158_call_member_pointer_with_arg, Word, (Game &game, u32 self, u32 object, u32 extra)) {
    return ptmf_tail_arg_u32(game, self, object, extra);
}

GT_FUNCTION(0x08C148D0u, Class_08CD0278_call_member_pointer, Word, (Game &game, Ptr<Object_08BF282C> self, u32, u32 target_holder)) {
    return ptmf_tail(game, self, target_holder);
}

GT_FUNCTION(0x08C1572Cu, Class_08CD0308_call_member_pointer_with_word, Word, (Game &game, u32 self, u32 object, u32 extra)) {
    return ptmf_tail_arg_u32(game, self, object, extra);
}

GT_FUNCTION(0x08C15A84u, Class_08CD02C0_call_member_pointer_with_word, Word, (Game &game, u32 self, u32 object, u32 extra)) {
    return ptmf_tail_arg_u32(game, self, object, extra);
}

GT_FUNCTION(0x08C1BD3Cu, find_mdom_node_item_by_text, Word, (Game &game, Ptr<Object_0896BF44> tree, u32 key_slot)) {
    return tree_find(game, tree, key_slot);
}

GT_FUNCTION(0x08C22DDCu, reserve_thread_scope_vector, Word, (Game &game, Ptr<Object_08C22DDC> self, u32 n)) {
    return vector_reserve(game, self, n, text_08CB02C0, 0x08C1FBD4u, 0x08C1FBC4u);
}

GT_FUNCTION(0x08C29B8Cu, Class_08CD4228_call_member_pointer, Word, (Game &game, u32 self, u32 object, u32 extra)) {
    return ptmf_tail_arg_u32(game, self, object, extra);
}

GT_FUNCTION(0x08C2BFA0u, reserve_code_instruction_vector, Void, (Game &game, Ptr<Object_08BFA998> self, u32 n)) {
    vector_reserve_void(game, self, n, text_08CB1E10, 0x08C2BF34u, 0x08C2BF24u);
}

GT_FUNCTION(0x08C2C928u, Class_08CD4418_call_member_with_argument, Word, (Game &game, u32 self, u32 object, u32 extra)) {
    return ptmf_tail_arg_u32(game, self, object, extra);
}

GT_FUNCTION(0x08C2FA50u, find_tree_entry, Word, (Game &game, u32 tree, Ptr<u32> key_slot)) {
    return tree_find(game, tree, key_slot);
}

GT_FUNCTION(0x08C31E0Cu, find_entry_in_string_tree, Word, (Game &game, Ptr<Object_0896BF44> tree, u32 key_slot)) {
    return tree_find(game, tree, key_slot);
}

GT_FUNCTION(0x08C3295Cu, destroy_string_tree_via_erase_str, Void, (Game &game, Ptr<Object_0896BF44> owner, u32 node)) {
    erase_str(game, owner, node, 0x08C3295Cu, 0x00000010u);
}

GT_FUNCTION(0x08C32A04u, erase_subtree_3, Void, (Game &game, Ptr<Object_0896BF44> owner, u32 node)) {
    erase_str(game, owner, node, 0x08C32A04u, 0x00000010u);
}

GT_FUNCTION(0x08C36BD4u, Class_08CD5648_call_member_with_arg, Word, (Game &game, u32 self, u32 object, u32 extra)) {
    return ptmf_tail_arg_u32(game, self, object, extra);
}

GT_FUNCTION(0x08C37288u, Class_08CD5690_invoke_member_with_arg, Word, (Game &game, Ptr<Object_08C36BAC> self, u32 object, u32 extra)) {
    return ptmf_tail_arg_u32(game, self, object, extra);
}

GT_FUNCTION(0x08C4A2C4u, reserve_words, Void, (Game &game, Ptr<Object_08B8EA8C> self, u32 n)) {
    reserve_malloc_void(game, self, n, text_08CB4AEC, 0x08C499FCu, 0x08C499ECu, 2u);
}

GT_FUNCTION(0x08C4A3B8u, reserve_word_capacity_2, Void, (Game &game, Ptr<Object_08B8EA8C> self, u32 n)) {
    reserve_malloc_void(game, self, n, text_08CB4AEC, 0x08C49904u, 0x08BBB838u, 2u);
}

GT_FUNCTION(0x08C4A8F8u, reserve_eight_byte_records, Void, (Game &game, Ptr<Object_08B8EA8C> self, u32 n)) {
    reserve_malloc_void(game, self, n, text_08CB4AEC, 0x08C49EC8u, 0x08C49EB8u, 3u);
}

} // namespace gt::game
