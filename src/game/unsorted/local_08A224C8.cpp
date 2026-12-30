// Functions that share the helpers of this file.
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CC0.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CC4.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// Holder apply (58 instructions): mSoundContext_holder_from(&h) fills the holder h with the engine object o; null-checked with gt_core_null_object_check(message 0x08CAAA84), then h is released. items = a3 holds
// `count` (a2) object pointers; when count > 0 the first one (null-checked, message 0x08CAAA48) answers a virtual call (vtable slot 0x54, a float), and
// apply(o + 0x14, that float) is the result (the function leaves through the epilogue with v0 as apply returns it). Otherwise apply_empty(o + 0x14) gives
// the float, adhoc_new_float_object(&r, float) fills a second holder r, which is assigned to the caller's holder a0 (gt_core_holder_reset, unless a0 is the frame's own
// slot) and released. v0 = the last callee's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a null object from mSoundContext_holder_from (the bnez falls into the report call, whose delay slot loads a0 = the message; the code goes on with a null object:
// apply targets 0x14), a null first item (the same with message 0x08CAAA48, then the vtable is read through the null pointer), and the whole count <= 0 path
// (the blez lands on the `jal apply_empty`, a0 = object + 0x14 set in its own delay slot): the float it returns goes to adhoc_new_float_object(&r, f12), r is assigned
// to a0 with gt_core_holder_reset(a0, r) unless a0 is the frame slot itself (the `beq` lands on the release, a0 = &r from its delay slot), and r is released; v0 is
// the release's. The routes only compare count > 0.
u32 holder_apply(Game &game, u32 out, u32 source, u32 count, u32 items, u32 apply, u32 apply_empty) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    (void)mSoundContext_holder_from(game, &local_4, source);
    const u32 object = local_4;
    if (object == 0u) (void)gt_core_null_object_check(game);
    (void)gt_core_holder_destroy(game, &local_4);
    const u32 target = object + 0x14u;
    if (static_cast<s32>(count) > 0) {
        const u32 first = word(game, items);
        if (first == 0u) (void)gt_core_null_object_check(game);
        const u32 function = word(game, word(game, first) + 0x54u);
        const float value = call_pointer(game, function, {first}).f0;
        const u32 result = call_address(game, apply, {target}, {value}).v0;
        low_word_before(game, result); return result;
    }
    const float value = call_address(game, apply_empty, {target}).f0;
    (void)adhoc_new_float_object(game, address_of(local_0), value);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    const u32 tail = gt_core_holder_destroy(game, &local_0);
    return tail;
}

// Guarded static object with a size (40 instructions): `static T x(source, 0); x.size = N;` inside a function. If the guard byte is 0 and
// cxa_guard_acquire(guard) lets this caller build it, object != 0: constructor(object, source, 0), object[4] (+0x10) = size, object[0] = vtable (stored before
// the next call runs), registrar() (the accessor of another function-local static; it reads no argument); then the tail call cxa_guard_release(guard).
// v0 is hi(guard) when the guard byte is already set, 0 when the acquire fails, else whatever the release leaves.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the object being already built (the guard byte set: the `lb` + `bnez` lands on the epilogue with v0 = hi(guard)), cxa_guard_acquire answering 0 (the
// beqz lands on the epilogue with v0 = 0; its delay slot only sets s0) and the null object (the beqz at the call lands on `move a0, guard` and the same tail
// call, skipping the construction; its delay slot only sets a2 = 0; the objects are constants above the load base, so it cannot happen).
void guarded_static_sized(Game &game, u32 guard, u32 object, u32 source, u32 constructor, u32 size, u32 vtable, u32 registrar) {
    {
        GT_FRAME(0x10u);
        if (s8_at(game, guard) != 0) {
            return;
        }
        if (static_cast<u32>(cxa_guard_acquire(game, guard)) == 0u) {
            return;
        }
        if (object != 0u) {
            (void)call_address(game, constructor, {object, source, 0u});
            put(game, object + 0x10u, size);
            put(game, object, vtable);
            (void)call_address(game, registrar, {});
        }
    }
    cxa_guard_release(game, guard);
}

// Counted assign (35 instructions): a0 = the holder to copy from (its word 0 is the shared counter block, or null), a1 = the destination (null: nothing
// happens, v0 untouched), a2 = the value stored in dest[0]. The block's counter (+8) is incremented (ll / sc, one thread: a plain load and store),
// v0 = 1; then dest[1]'s old block, if any, has its counter decremented, v0 = 1, and when it was 1 the block's virtual slot +0xC runs on it
// (a0 = block, a1 = 1, v0 = its result); dest[1] = the new block.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a null destination (the beqz lands on the epilogue, v0 untouched; its delay slot only saves s0), a null source block (the beqz skips the increment, v0
// untouched; s1 = dest + 4 comes from its delay slot), and everything after the load of the old block: the routes only compare cases whose old block is null
// (the beqz lands on the final store). For a non-null old block: the counter is decremented by the ll / sc loop (it retries while the `sc` fails: never with one
// thread); a block whose counter was not 1 leaves with v0 = 1 and the store done in the delay slot of the likely branch (taken: the delay slot runs); a block
// whose counter was 1 (the bnel falls through and its delay slot is nullified) runs the virtual call vtable[3] with a0 = the block, a1 = 1 (the counter's old
// value, left by the `ll`), then the same store, v0 = the call's.
void counted_assign(Game &game, u32 source, u32 dest, u32 value) {
    if (dest == 0u) return;
    GT_FRAME(0x10u);
    put(game, dest, value);
    const u32 incoming = word(game, source);
    if (incoming != 0u) {
        put(game, incoming + 8u, word(game, incoming + 8u) + 1u);
    }
    const u32 slot = dest + 4u;
    const u32 old = word(game, slot);
    if (old != 0u) {
        const u32 before = word(game, old + 8u);
        put(game, old + 8u, before - 1u);
        if (before == 1u) {
            const u32 function = word(game, word(game, old) + 0xCu);
            call_pointer(game, function, {old, before, value});
        }
    }
    put(game, slot, incoming);
}

// Tree lower bound (40 instructions): a0 = the tree (header at +4, root at +8), a1 = the address of the key's character pointer (the string's length is
// the word before its characters). Each node holds its key pointer at +0x10, left child +8, right child +0xC. With order = gt_libc_memcmp(node key, key,
// min(lengths)) (the length difference when it is 0): order < 0 goes right, else the node is the candidate and the walk goes left. v0 = the candidate
// (the header when no node qualifies or the tree is empty).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): none the gate missed (every branch outcome was taken: the empty tree, both directions, ties on the length).
u32 tree_lower_bound(Game &game, u32 tree, u32 key_slot) {
    GT_FRAME(0x30u);
    u32 node = word(game, tree + 8u);
    u32 best = tree + 4u;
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
            u32 next;
            if (static_cast<s32>(order) < 0) {
                next = word(game, node + 0xCu);
            } else {
                next = word(game, node + 8u);
                best = node;
            }
            node = next;
        } while (node != 0u);
    }
    return best;
}

// For each element, call a member function pointer (45 instructions): a0 = first, a1 = last (element size `stride`), a2 = the address of {function, adjust}
// (adjust bit 0: virtual, so `function` is a vtable offset; adjust >> 1 is added to the element). Calls it on every element (a0 = element + adjust >> 1);
// v0 / v1 = the pointer's two words.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): an empty range (the `beq` lands on the epilogue with v0 = function, v1 = adjust, the latter loaded in its delay slot) and the virtual form (bit 0 of
// the adjust: the call goes through *(*object + function)). The routes only take plain pointers on non-empty ranges.
u64 for_each_ptmf(Game &game, u32 first, u32 last, u32 pointer, u32 stride) {
    GT_FRAME(0x40u);
    const u32 function = word(game, pointer);
    const u32 adjust = word(game, pointer + 4u);
    if (first != last) {
        const u32 shift = static_cast<u32>(static_cast<s32>(adjust) >> 1);
        u32 element = first;
        do {
            const u32 object = element + shift;
            u32 callee = function;
            if ((adjust & 1u) != 0u) callee = word(game, word(game, object) + function);
            element += stride;
            (void)call_address(game, callee, {object});
        } while (last != element);
    }
    return pair(function, adjust);
}

// For each element, call a member function pointer (45 instructions): a0 = first, a1 = last (element size `stride`), a2 = the address of {function, adjust}
// (adjust bit 0: virtual, so `function` is a vtable offset; adjust >> 1 is added to the element). Calls it on every element (a0 = element + adjust >> 1);
// v0 / v1 = the pointer's two words.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): an empty range (the `beq` lands on the epilogue with v0 = function, v1 = adjust, the latter loaded in its delay slot) and the virtual form (bit 0 of
// the adjust: the call goes through *(*object + function)). The routes only take plain pointers on non-empty ranges.
void for_each_ptmf_void(Game &game, u32 first, u32 last, u32 pointer, u32 stride) {
    GT_FRAME(0x40u);
    const u32 function = word(game, pointer);
    const u32 adjust = word(game, pointer + 4u);
    if (first != last) {
        const u32 shift = static_cast<u32>(static_cast<s32>(adjust) >> 1);
        u32 element = first;
        do {
            const u32 object = element + shift;
            u32 callee = function;
            if ((adjust & 1u) != 0u) callee = word(game, word(game, object) + function);
            element += stride;
            (void)call_address(game, callee, {object});
        } while (last != element);
    }
}

// Construct each element (32 instructions): prepare(this, vec, count) runs first; then, when vec[0] is non-null, element(vec[0] + i * 8, this) for i = 0 ..
// count - 1 (vec[0] is read again before each call but the first). v0 = 0 when vec[0] is null, vec[0] when count is 0, else the last call's result.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): count = 0 with a non-null vec[0] (the `bnez` falls through; its delay slot only sets s0, v0 stays vec[0]); a null vec[0] and the loop both occur.
void construct_range(Game &game, u32 self, u32 vec, u32 count, u32 prepare, u32 element) {
    GT_FRAME(0x20u);
    (void)call_address(game, prepare, {self, vec, count});
    u32 begin = word(game, vec);
    if (begin == 0u) {
        return;
    }
    if (count == 0u) return;
    u32 index = 0u;
    do {
        const u32 address = begin + (index << 3);
        ++index;
        call_address(game, element, {address, self});
        if (count != index) begin = word(game, vec);
    } while (count != index);
}

} // namespace

// func_XXXXXXXX (holder apply): see holder_apply.
GT_FUNCTION(0x08A224C8u, mSoundContext_reference_distance, Word, (Game &game, u32 out, u32 source, u32 count, Ptr<Object_08A224C8_3> items)) {
    return holder_apply(game, out, source, count, items, 0x08AB8784u, 0x08AB8790u);
}

GT_FUNCTION(0x08A225B0u, mSoundContext_interior_pan_distance, Word, (Game &game, u32 out, u32 source, u32 count, Ptr<Object_08A224C8_3> items)) {
    return holder_apply(game, out, source, count, items, 0x08AB879Cu, 0x08AB87A8u);
}

GT_FUNCTION(0x08A22698u, mSoundContext_master_reverb_level, Word, (Game &game, u32 out, u32 source, u32 count, Ptr<Object_08A224C8_3> items)) {
    return holder_apply(game, out, source, count, items, 0x08AB8738u, 0x08AB8744u);
}

GT_FUNCTION(0x08A22780u, mSoundContext_sound_driver_volume_scale, Word, (Game &game, u32 out, u32 source, u32 count, Ptr<Object_08A224C8_3> items)) {
    return holder_apply(game, out, source, count, items, 0x08AB87D0u, 0x08AB87D8u);
}

GT_FUNCTION(0x08A22868u, mSoundContext_voice_agc_exp, Word, (Game &game, u32 out, u32 source, u32 count, Ptr<Object_08A224C8_3> items)) {
    return holder_apply(game, out, source, count, items, 0x08AB87E0u, 0x08AB87ECu);
}

GT_FUNCTION(0x08A22950u, mSoundContext_voice_agc_gain, Word, (Game &game, u32 out, u32 source, u32 count, Ptr<Object_08A224C8_3> items)) {
    return holder_apply(game, out, source, count, items, 0x08AB87F8u, 0x08AB8804u);
}

GT_FUNCTION(0x08A22A38u, mSoundContext_voice_agc_comp_rate, Word, (Game &game, u32 out, u32 source, u32 count, Ptr<Object_08A224C8_3> items)) {
    return holder_apply(game, out, source, count, items, 0x08AB8810u, 0x08AB881Cu);
}

GT_FUNCTION(0x08A22B20u, mSoundContext_voice_agc_exp_rate, Word, (Game &game, u32 out, u32 source, u32 count, Ptr<Object_08A224C8_3> items)) {
    return holder_apply(game, out, source, count, items, 0x08AB8828u, 0x08AB8834u);
}

GT_FUNCTION(0x08A22C08u, mSoundContext_voice_agc_limit, Word, (Game &game, u32 out, u32 source, u32 count, Ptr<Object_08A224C8_3> items)) {
    return holder_apply(game, out, source, count, items, 0x08AB8840u, 0x08AB884Cu);
}

// func_XXXXXXXX (guarded static object with a size): see guarded_static_sized.
GT_FUNCTION(0x08B9FC30u, func_08B9FC30, Void, (Game &game)) {
    guarded_static_sized(game, data_08D75678, data_08D75BBC, data_08CA0198, 0x08B9FBECu, 3u, methods_08CC0CE0, 0x08B9D41Cu);
}

GT_FUNCTION(0x08B9FE44u, func_08B9FE44, Void, (Game &game)) {
    guarded_static_sized(game, data_static_sized_record_1, data_08D75BD0, text_08CA019C, 0x08B9FE00u, 4u, methods_08CC0BD0, 0x08B9D648u);
}

GT_FUNCTION(0x08BA1704u, func_08BA1704, Void, (Game &game)) {
    guarded_static_sized(game, data_08D75648, data_08D75C34, text_08CA01CC, 0x08B9FFD0u, 4u, methods_08CC05A0, 0x08B9DAB8u);
}

// func_XXXXXXXX (for each element, call a member function pointer): see for_each_ptmf.
GT_FUNCTION(0x08BB8784u, call_record_member_function, DoubleWord, (Game &game, Ptr<Object_088F1268> first, u32 last, u32 pointer)) {
    return for_each_ptmf(game, first, last, pointer, 84u);
}

GT_FUNCTION(0x08BB8838u, call_pair_member_function, DoubleWord, (Game &game, Ptr<Object_088F0EF4> first, u32 last, u32 pointer)) {
    return for_each_ptmf(game, first, last, pointer, 8u);
}

GT_FUNCTION(0x08BB8D60u, call_element_member_void, Void, (Game &game, u32 first, u32 last, Ptr<Object_08BB8D60_2> pointer)) {
    for_each_ptmf_void(game, first, last, pointer, 8u);
}

GT_FUNCTION(0x08BBA094u, init_default_color_values, Void, (Game &game)) {
    guarded_static_sized(game, data_default_color_values_is_ready, data_default_color_values_storage, text_08CA0BB8, 0x08BB976Cu, 4u, methods_08CC3D30, 0x08BB97B0u);
}

GT_FUNCTION(0x08BC5B70u, init_static_sized_once, Void, (Game &game)) {
    guarded_static_sized(game, data_static_sized_once_is_ready, data_static_sized_once_storage, text_08CA0E48, 0x08BC5A9Cu, 4u, methods_08CC4918, 0x08BC5AE0u);
}

GT_FUNCTION(0x08BC624Cu, init_static_sized_once_2, Void, (Game &game)) {
    guarded_static_sized(game, data_sized_once_2_is_ready, data_sized_once_2_storage, text_08CA0E8C, 0x08BC6178u, 4u, methods_08CC4400, 0x08BC61BCu);
}

GT_FUNCTION(0x08BD368Cu, assign_counted_reference_2, Void, (Game &game, u32 source, u32 dest, u32 value)) {
    counted_assign(game, source, dest, value);
}

GT_FUNCTION(0x08BD6600u, assign_counted_task_pointer, Void, (Game &game, u32 source, u32 dest, Ptr<Object_08BD0B30> value)) {
    counted_assign(game, source, dest, value);
}

GT_FUNCTION(0x08BE0828u, assign_counted_node_pointer, Void, (Game &game, u32 source, u32 dest, Ptr<Object_08BE0828_2> value)) {
    counted_assign(game, source, dest, value);
}

// func_XXXXXXXX (tree lower bound): see tree_lower_bound.
GT_FUNCTION(0x08BF6164u, find_weak_ref_tree_lower_bound, Word, (Game &game, Ptr<Object_0896BF44> tree, Ptr<u32> key_slot)) {
    return tree_lower_bound(game, tree, key_slot);
}

GT_FUNCTION(0x08BF6308u, find_holder_map_lower_bound, Word, (Game &game, Ptr<Object_0896BF44> tree, Ptr<u32> key_slot)) {
    return tree_lower_bound(game, tree, key_slot);
}

GT_FUNCTION(0x08C00D14u, find_lower_bound, Word, (Game &game, Ptr<Object_0896BF44> tree, u32 key_slot)) {
    return tree_lower_bound(game, tree, key_slot);
}

GT_FUNCTION(0x08C2FB58u, set_value_by_key_lower_bound, Word, (Game &game, Ptr<Object_0896BF44> tree, Ptr<u32> key_slot)) {
    return tree_lower_bound(game, tree, key_slot);
}

GT_FUNCTION(0x08C31D6Cu, write_name_index_lower_bound, Word, (Game &game, Ptr<Object_0896BF44> tree, Ptr<u32> key_slot)) {
    return tree_lower_bound(game, tree, key_slot);
}

GT_FUNCTION(0x08C31F14u, get_lower_bound, Word, (Game &game, Ptr<Object_0896BF44> tree, Ptr<u32> key_slot)) {
    return tree_lower_bound(game, tree, key_slot);
}

GT_FUNCTION(0x08C3FF20u, call_method_on_entry_rows, DoubleWord, (Game &game, u32 first, u32 last, u32 pointer)) {
    return for_each_ptmf(game, first, last, pointer, 32u);
}

GT_FUNCTION(0x08C3FFD4u, call_method_on_record_entries, DoubleWord, (Game &game, Ptr<Object_08AF7148_1> first, u32 last, u32 pointer)) {
    return for_each_ptmf(game, first, last, pointer, 12u);
}

// func_XXXXXXXX (construct each element): see construct_range.
GT_FUNCTION(0x08C406A4u, rebase_array_and_elements, Void, (Game &game, Ptr<Object_08AF7460_1> self, u32 vec, u32 count)) {
    construct_range(game, self, vec, count, 0x08C405D4u, 0x08AF76E8u);
}

GT_FUNCTION(0x08C4081Cu, rebase_array_and_elements_2, Void, (Game &game, u32 self, u32 vec, u32 count)) {
    construct_range(game, self, vec, count, 0x08C40294u, 0x08AF770Cu);
}

GT_FUNCTION(0x08C41B64u, construct_element_range, Void, (Game &game, u32 self, u32 vec, u32 count)) {
    construct_range(game, self, vec, count, 0x08C40F3Cu, 0x08AF98B0u);
}

GT_FUNCTION(0x08C41C80u, construct_element_range_2, Void, (Game &game, u32 self, u32 vec, u32 count)) {
    construct_range(game, self, vec, count, 0x08C4123Cu, 0x08AF98D0u);
}

} // namespace gt::game
