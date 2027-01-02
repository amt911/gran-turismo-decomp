// Functions that share the helpers of this file.
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CD3.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/shared.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/08C3.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 ptmf_function(Game &game, u32 object, u32 pointer, u32 adjust) {
    return (adjust & 1u) != 0u ? word(game, word(game, object) + pointer) : pointer;
}

u32 release_string(Game &game, u32 frame0, u32 chars, u32 empty, u32 drop, u32 skipped_v0) {
    const u32 rep = chars - 0xCu;
    if (rep == empty) return skipped_v0;
    const u32 steps = exchange_and_add(game, chars - 4u, 0xFFFFFFFFu);
    if (static_cast<s32>(steps) > 0) return steps;
    return call_address(game, drop, {rep, frame0}).v0;
}

// Pointer-to-member chain with a returned holder (54 instructions): this = a0, a1 = the destination holder, a2 = the address of a pointer to an object o. The first
// pointer {this[0x14], this[0x18]} is called on o as in "pointer-to-member chain, then a fill" and returns p; the second {this[0x1C], this[0x20]} is called on p
// with a0 = &h0 (the frame slot the callee fills: a hidden return slot), a1 = p + adjust >> 1; then fill(&h1, &h0) (the frame's second slot), h1 is assigned to a1
// (gt_core_holder_reset) unless a1 is h1 itself, and h1, h0 are released. v0 = the last release's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): both virtual forms (adjust bit 0: the `bnez` / `beqz` land on the
// vtable loads; the second also sets a1 = p + adjust >> 1 in its non-virtual arm after `lw v0, 0x1C(s0)`) and the destination being h1 itself (the `beq` lands on
// the release of h1; its delay slot only sets a0).
u32 ptmf_chain_returned(Game &game, u32 self, u32 out, u32 slot, u32 fill) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 adjust = word(game, self + 0x18u);
    const u32 object = word(game, slot);
    const u32 pointer = word(game, self + 0x14u);
    const u32 receiver = object + static_cast<u32>(static_cast<s32>(adjust) >> 1);
    const u32 first = call_address(game, ((adjust & 1u) != 0u ? word(game, word(game, receiver) + pointer) : pointer), {receiver, pointer, object, adjust}).v0;
    const u32 adjust2 = word(game, self + 0x20u);
    const u32 receiver2 = first + static_cast<u32>(static_cast<s32>(adjust2) >> 1);
    const u32 function = ptmf_function(game, receiver2, word(game, self + 0x1Cu), adjust2);
    (void)call_address(game, function, {address_of(local_0), receiver2});  // a2/a3 as the first callee left them
    (void)call_address(game, fill, {address_of(local_4), address_of(local_0)});
    if (out != address_of(local_4)) (void)gt_core_holder_reset(game, out, local_4);
    (void)gt_core_holder_destroy(game, &local_4);
    return gt_core_holder_destroy(game, &local_0);
}

// Scaled sum of two vectors (52 instructions, plain FPU floats): a0 = this, destination = out. this[first] points to an object whose three floats at +off are the vector
// A; this[second] points to the object whose three floats at +off are B; this[scale_a] and this[scale_b] are the floats they are scaled by (scale_vector3(&v, s)
// scales a vector in place). A and B are copied to the frame (+0xC, +0), scaled, and summed into the frame's third vector (+0x18) with add_vector3(&c, &c, &b)
// (the copy of A first, then c = c + b); store_three_words(&out_slot, &c) is the result, a0 = the frame slot (+0x30) that holds destination. v0 = the word the slot holds (what that call leaves in v0).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): none (straight line).
u32 scaled_vector_sum(Game &game, u32 self, u32 destination, u32 first, u32 offset, u32 second, u32 scale_a, u32 scale_b) {
    GT_FRAME(0x60u);
    GT_LOCAL(Object_08BADADC_1, local_18, 0x18u);
    const u32 a_object = word(game, self + first);
    put(game, frame.at(0x30u), destination);
    const u32 a = a_object + offset;
    const u32 a_x = word(game, a);
    const u32 b_object = word(game, self + second);
    const float a_scale = float_at(game, self + scale_a);
    put(game, frame.at(0xCu), a_x);
    const u32 b = b_object + offset;
    const u32 a_y = word(game, a + 4u);
    const float b_scale = float_at(game, self + scale_b);
    put(game, frame.at(0x10u), a_y);
    const u32 a_z = word(game, a + 8u);
    put(game, frame.at(0x14u), a_z);
    (void)scale_vector3(game, frame.at(0xCu), a_scale);
    const u32 b_x = word(game, b);
    put(game, frame.at(0u), b_x);
    put(game, frame.at(4u), word(game, b + 4u));
    put(game, frame.at(8u), word(game, b + 8u));
    (void)scale_vector3(game, frame.at(0u), b_scale);
    local_18.f0 = word(game, frame.at(0xCu));
    local_18.f4 = word(game, frame.at(0x10u));
    local_18.f8 = word(game, frame.at(0x14u));
    (void)add_vector3(game, pointer_cast<float>(&local_18), pointer_cast<float>(&local_18), frame.at(0u));
    return store_three_words(game, frame.at(0x30u), &local_18);
}

// For each node of a list, call a member function (59 instructions): a0 = out, a1 = the address of the begin node pointer, a2 = the address of the end node pointer, a3 = a functor
// {s6 = a3[0], s7 = a3[4], s5 = a3[8], function = a3[0xC], adjust = a3[0x10]}. Each node (word 1 of a node is the next pointer) gets the pointer-to-member call
// (a0 = node + adjust >> 1, a1 = s6, a2 = s7, a3 = s5; adjust bit 0: the function is a vtable offset); the loop ends when the next pointer equals the end. The functor is
// then copied to out (+0, +4, +8, +0xC, +0x10 from the saved adjust) and v0 = out.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the virtual form (adjust bit 0: the `beqz` falls into the vtable loads
// *(*(node + adjust >> 1) + function)) and an empty list (the first `beq` lands on the copy). A null node would read the word at address 0 (`movz v0, zero, s0`): never.
u32 for_each_node(Game &game, u32 out, u32 begin_slot, u32 end_slot, u32 functor) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 adjust = word(game, functor + 0x10u);
    const u32 begin = word(game, begin_slot);
    const u32 end = word(game, end_slot);
    local_0 = adjust;
    const u32 third = word(game, functor + 8u);
    const u32 second = word(game, functor + 4u);
    const u32 first = word(game, functor);
    const u32 function = word(game, functor + 0xCu);
    if (begin != end) {
        u32 node = begin;
        do {
            const u32 object = node + static_cast<u32>(static_cast<s32>(adjust) >> 1);
            (void)call_address(game, ((adjust & 1u) != 0u ? word(game, word(game, object) + function) : function), {object, first, second, third});
            node = word(game, node != 0u ? node + 4u : 0u);
        } while (node != end);
    }
    put(game, out + 8u, third);
    put(game, out + 4u, second);
    put(game, out, first);
    put(game, out + 0xCu, function);
    put(game, out + 0x10u, local_0);
    return out;
}

// For each node of a list, call a member function (59 instructions): a0 = out, a1 = the address of the begin node pointer, a2 = the address of the end node pointer, a3 = a functor
// {s6 = a3[0], s7 = a3[4], s5 = a3[8], function = a3[0xC], adjust = a3[0x10]}. Each node (word 1 of a node is the next pointer) gets the pointer-to-member call
// (a0 = node + adjust >> 1, a1 = s6, a2 = s7, a3 = s5; adjust bit 0: the function is a vtable offset); the loop ends when the next pointer equals the end. The functor is
// then copied to out (+0, +4, +8, +0xC, +0x10 from the saved adjust) and v0 = out.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the virtual form (adjust bit 0: the `beqz` falls into the vtable loads
// *(*(node + adjust >> 1) + function)) and an empty list (the first `beq` lands on the copy). A null node would read the word at address 0 (`movz v0, zero, s0`): never.
void for_each_node_void(Game &game, u32 out, u32 begin_slot, u32 end_slot, u32 functor) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 adjust = word(game, functor + 0x10u);
    const u32 begin = word(game, begin_slot);
    const u32 end = word(game, end_slot);
    local_0 = adjust;
    const u32 third = word(game, functor + 8u);
    const u32 second = word(game, functor + 4u);
    const u32 first = word(game, functor);
    const u32 function = word(game, functor + 0xCu);
    if (begin != end) {
        u32 node = begin;
        do {
            const u32 object = node + static_cast<u32>(static_cast<s32>(adjust) >> 1);
            (void)call_address(game, ((adjust & 1u) != 0u ? word(game, word(game, object) + function) : function), {object, first, second, third});
            node = word(game, node != 0u ? node + 4u : 0u);
        } while (node != end);
    }
    put(game, out + 8u, third);
    put(game, out + 4u, second);
    put(game, out, first);
    put(game, out + 0xCu, function);
    put(game, out + 0x10u, local_0);
}

// For each element at a 0x400 stride, call a member function (50 instructions): a0 = out, a1 = begin, a2 = end, a3 = a functor {function = a3[0], adjust = a3[4], argument = a3[8]}.
// Each element e from begin up to end (stride 0x400) gets the pointer-to-member call (a0 = e + adjust >> 1, a1 = argument; adjust bit 0: the function is a vtable offset). The
// functor is then copied to out (+0, +4, +8) and v0 = out.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the virtual form (the `beqz` falls into the vtable loads) and an empty
// range (the `beq` lands on the copy; its delay slot only loads fp).
void for_each_stride(Game &game, u32 out, u32 begin, u32 end, u32 functor) {
    GT_FRAME(0x30u);
    const u32 argument = word(game, functor + 8u);
    const u32 function = word(game, functor);
    const u32 adjust = word(game, functor + 4u);
    if (begin != end) {
        u32 element = begin;
        do {
            const u32 object = element + static_cast<u32>(static_cast<s32>(adjust) >> 1);
            element += 0x400u;
            (void)call_address(game, ((adjust & 1u) != 0u ? word(game, word(game, object) + function) : function), {object, argument});
        } while (end != element);
    }
    put(game, out, function);
    put(game, out + 4u, adjust);
    put(game, out + 8u, argument);
}

// Shared callback (67 instructions): a0 = this. this[0xB] is a shared block (or null) whose counter (block[1]) is incremented while the callback runs; the pointer to
// member function {this[0xC], this[0xD]} is called on this[0xA] (a0 = this[0xA] + adjust >> 1, a1 = the adjust word, a2 = this[0xA]); when the byte at this[0xE] is 0 then
// clear_child_four_words(this) runs and then this[2] = 0 (a non-zero byte skips both: the `bnez` lands on the null-block test); the block's counter is decremented and, when it was 1, block->vtable[2](block) runs and the block's second counter (block[2]) is
// decremented; when that was 1 too, the code ends with a tail call to block->vtable[3](block) (v0 = 1 then). v0 = the last value the code leaves otherwise (the byte or the
// clear_child_four_words result, or 1 once the block's counter was touched).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the virtual form of the call (bit 0 of the adjust word: the `beqz` falls into the
// vtable loads and the `j` reaches `sra a0, a1, 1`), a null block (the first `beqz` lands on `lw a1, 0x34(s0)`, the second on the epilogue) and a second counter that is not 1
// (the `bne` lands on the epilogue with v0 = 1; its delay slot restores ra). The routes do take: a block counter that is not 1 and the last-reference path with the tail call.
u32 shared_callback(Game &game, u32 self) {
    u32 returned = 0u;
    const u32 block = word(game, self + 0x2Cu);
    {
        GT_FRAME(0x10u);
        if (block != 0u) put(game, block + 4u, word(game, block + 4u) + 1u);
        const u32 adjust = word(game, self + 0x34u);
        const u32 base = word(game, self + 0x28u);
        const u32 function = ptmf_function(game, base + static_cast<u32>(static_cast<s32>(adjust) >> 1), word(game, self + 0x30u), adjust);
        (void)call_address(game, function, {base + static_cast<u32>(static_cast<s32>(adjust) >> 1), adjust, base});
        u32 result = u8_at(game, self + 0xEu);
        if (result == 0u) {
            result = clear_child_four_words(game, self);
            put(game, self + 8u, 0u);
        }
        returned = result;
        if (block == 0u) return returned;
        const u32 before = word(game, block + 4u);
        put(game, block + 4u, before - 1u);
        if (before != 1u) return 1u;
        (void)call_address(game, word(game, word(game, block) + 8u), {block});
        const u32 before_weak = word(game, block + 8u);
        put(game, block + 8u, before_weak - 1u);
        low_word_before(game, 1u);
        if (before_weak != 1u) return 1u;
    }
    const u32 target = word(game, word(game, block) + 0xCu);
    return call_address(game, target, {block}).v0;
}

} // namespace

// func_XXXXXXXX (object parameter): see object_parameter.
GT_FUNCTION(0x08877418u, set_item_up_vector, Void, (Game &game, Ptr<Object_088756F0> self, u32 text)) {
    constexpr u32 kStringEmpty = data_shared_empty_cell;
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08AF43EC_1, local_4, 4u);
    GT_LOCAL(Object_08AB85F0, local_10, 0x10u);
    (void)Tokenizer_start(game, &local_10, text);
    (void)parse_float_list(game, self, &local_4.up_x, pointer_cast<Object_088755E4_2>(&local_10), 3u);
    if (static_cast<s32>(local_10.count) >= 3) {
        const Ptr<Object_08877418_object> object = find_named_child_two(game, self, text_08CA0074);
        if (object != 0u) (void)set_up_vector(game, address_of(object->up_vector), &local_4);
    }
    (void)(release_string(game, frame.at(0u), local_10.f0, kStringEmpty, 0x08B93554u, kStringEmpty));
}

GT_FUNCTION(0x088774D8u, apply_float_triple_to_named_child, Void, (Game &game, Ptr<Object_088756F0> self, u32 text)) {
    constexpr u32 kStringEmpty = data_shared_empty_cell;
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(Object_08AB85F0, local_10, 0x10u);
    (void)Tokenizer_start(game, &local_10, text);
    (void)parse_float_list(game, self, &local_4, pointer_cast<Object_088755E4_2>(&local_10), 3u);
    if (static_cast<s32>(local_10.count) >= 3) {
        const Ptr<Object_088774D8_object> object = find_named_child_two(game, self, text_08CA0074);
        if (object != 0u) (void)set_forward_vector(game, address_of(object->forward_vector), pointer_cast<Object_08AF43D0_1>(&local_4));
    }
    (void)(release_string(game, frame.at(0u), local_10.f0, kStringEmpty, 0x08B93554u, kStringEmpty));
}

GT_FUNCTION(0x08877598u, set_item_position, Void, (Game &game, Ptr<Object_088756F0> self, u32 text)) {
    constexpr u32 kStringEmpty = data_shared_empty_cell;
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08AF43B4_1, local_4, 4u);
    GT_LOCAL(Object_08AB85F0, local_10, 0x10u);
    (void)Tokenizer_start(game, &local_10, text);
    (void)parse_float_list(game, self, &local_4.position[0], pointer_cast<Object_088755E4_2>(&local_10), 3u);
    if (static_cast<s32>(local_10.count) >= 3) {
        const Ptr<Object_08877598_object> object = find_named_child_two(game, self, text_08CA0074);
        if (object != 0u) (void)set_position_3(game, address_of(object->position), &local_4);
    }
    (void)(release_string(game, frame.at(0u), local_10.f0, kStringEmpty, 0x08B93554u, kStringEmpty));
}

// func_XXXXXXXX (vector parameter): see vector_parameter.
GT_FUNCTION(0x08877D64u, set_target_first_vector, Void, (Game &game, Ptr<Object_08877D64> self, u32 text)) {
    constexpr u32 kStringEmpty = data_shared_empty_cell;
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08AB85F0, local_4, 4u);
    (void)Tokenizer_start(game, &local_4, text);
    (void)parse_float_list(game, self, frame.at(0x14u), pointer_cast<Object_088755E4_2>(&local_4), 4u);
    const s32 count = static_cast<s32>(local_4.count);
    if (count >= 3) {
        if (count == 3) put(game, frame.at(0x20u), 0x3F800000u);
        const Ptr<Object_08877D64_object> object = func_0886AFA8(game, self->target_id);
        (void)set_first_four_words(game, address_of(object->first_vector), frame.at(0x14u));
    }
    (void)(release_string(game, frame.at(0u), local_4.f0, kStringEmpty, 0x08B93554u, kStringEmpty));
}

GT_FUNCTION(0x08877E28u, set_target_third_vector, Void, (Game &game, Ptr<Object_08877E28> self, u32 text)) {
    constexpr u32 kStringEmpty = data_shared_empty_cell;
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08AB85F0, local_4, 4u);
    (void)Tokenizer_start(game, &local_4, text);
    (void)parse_float_list(game, self, frame.at(0x14u), pointer_cast<Object_088755E4_2>(&local_4), 4u);
    const s32 count = static_cast<s32>(local_4.count);
    if (count >= 3) {
        if (count == 3) put(game, frame.at(0x20u), 0x3F800000u);
        const Ptr<Object_08877E28_object> object = func_0886AFA8(game, self->target_id);
        (void)set_third_four_words(game, address_of(object->third_vector), frame.at(0x14u));
    }
    (void)(release_string(game, frame.at(0u), local_4.f0, kStringEmpty, 0x08B93554u, kStringEmpty));
}

GT_FUNCTION(0x08877EECu, set_target_second_vector, Void, (Game &game, Ptr<Object_08877EEC> self, u32 text)) {
    constexpr u32 kStringEmpty = data_shared_empty_cell;
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08AB85F0, local_4, 4u);
    (void)Tokenizer_start(game, &local_4, text);
    (void)parse_float_list(game, self, frame.at(0x14u), pointer_cast<Object_088755E4_2>(&local_4), 4u);
    const s32 count = static_cast<s32>(local_4.count);
    if (count >= 3) {
        if (count == 3) put(game, frame.at(0x20u), 0x3F800000u);
        const Ptr<Object_08877EEC_object> object = func_0886AFA8(game, self->target_id);
        (void)set_second_four_floats(game, address_of(object->second_vector), frame.at(0x14u));
    }
    (void)(release_string(game, frame.at(0u), local_4.f0, kStringEmpty, 0x08B93554u, kStringEmpty));
}

// func_XXXXXXXX (scaled vector sum): see scaled_vector_sum.
GT_FUNCTION(0x088A076Cu, Class_08CC2590_compute_scaled_vector_sum, Word, (Game &game, Ptr<Object_0889FC80> self, u32 destination)) {
    return scaled_vector_sum(game, self, destination, 0x00000008u, 16u, 0x0000000Cu, 0x00000010u, 0x00000014u);
}

GT_FUNCTION(0x088CE644u, Class_08CC3630_blend_vector_fields, Word, (Game &game, Ptr<Object_088CE56C> self, u32 destination)) {
    return scaled_vector_sum(game, self, destination, 0x00000004u, 20u, 0x00000008u, 0x0000000Cu, 0x00000010u);
}

// Batch 141 (2026-10-25): the rest of this family, which no route reaches — verified by synthetic cases.
GT_FUNCTION(0x08B8CA4Cu, Class_08CBE9C8_get_chained_bool_value, Word, (Game &game, Ptr<Object_08B8CA4C> self, u32 out, Ptr<Object_08B8CA4C_2> slot)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 adjust = self->first_adjust;
    const u32 object = slot->f0;
    const u32 pointer = self->f14;
    const Ptr<Object_08B8CA4C_receiver> receiver = object + static_cast<u32>(static_cast<s32>(adjust) >> 1);
    const u32 first = call_pointer(game, ((adjust & 1u) != 0u ? word(game, receiver->f0 + pointer) : pointer), {receiver, pointer, object, adjust}).v0;
    const u32 adjust2 = self->second_adjust;
    const u32 receiver2 = first + static_cast<u32>(static_cast<s32>(adjust2) >> 1);
    const u32 second = call_pointer(game, ptmf_function(game, receiver2, self->f1C, adjust2), {receiver2, first}).v0;  // a2/a3: what the first callee left (the asm doesn't set them)
    (void)assign_bool_value(game, address_of(local_0), second);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// func_XXXXXXXX (for each node): see for_each_node.
GT_FUNCTION(0x08BAA850u, for_each_node_2, Word, (Game &game, Ptr<Object_08BAA850> out, Ptr<Object_08BAA850_1> begin_slot, Ptr<Object_08BAA850_2> end_slot, Ptr<Object_08BAA850_3> functor)) {
    return for_each_node(game, out, begin_slot, end_slot, functor);
}

GT_FUNCTION(0x08BAA93Cu, for_each_node_3, Void, (Game &game, Ptr<Object_08BAA93C> out, Ptr<Object_08BAA93C_1> begin_slot, Ptr<Object_08BAA93C_2> end_slot, Ptr<Object_08BAA93C_3> functor)) {
    for_each_node_void(game, out, begin_slot, end_slot, functor);
}

// func_XXXXXXXX (for each stride): see for_each_stride.
GT_FUNCTION(0x08BB0F28u, for_each_stride_2, Void, (Game &game, Ptr<Object_08BB0F28> out, Ptr<Object_088B4740> begin, Ptr<Object_088B4740> end, Ptr<Object_08BB0F28_3> functor)) {
    for_each_stride(game, out, begin, end, functor);
}

GT_FUNCTION(0x08BB0FF0u, for_each_stride_3, Void, (Game &game, Ptr<Object_08BB0F28> out, Ptr<Object_088B4740> begin, Ptr<Object_088B4740> end, Ptr<Object_08BB0F28_3> functor)) {
    for_each_stride(game, out, begin, end, functor);
}

GT_FUNCTION(0x08BB10B8u, for_each_stride_4, Void, (Game &game, Ptr<Object_08BB0F28> out, Ptr<Object_088B4740> begin, Ptr<Object_088B4740> end, Ptr<Object_08BB0F28_3> functor)) {
    for_each_stride(game, out, begin, end, functor);
}

// func_XXXXXXXX (shared callback): see shared_callback.
GT_FUNCTION(0x08BCFDECu, run_shared_callback, Word, (Game &game, Ptr<Object_088AFBA4> self)) {
    return shared_callback(game, self);
}

// run_shared_callback with other constants:
GT_FUNCTION(0x08BD3718u, run_shared_callback_2, Word, (Game &game, Ptr<Object_088AFBA4> self)) {
    return shared_callback(game, self);
}

GT_FUNCTION(0x08BE08B4u, invoke_shared_callback, Word, (Game &game, Ptr<Object_088AFBA4> self)) {
    return shared_callback(game, self);
}

GT_FUNCTION(0x08BF22DCu, Class_08CCE450_get_bound_integer, Word, (Game &game, Ptr<Object_08BF22DC> self, u32 out, Ptr<Object_08BF22DC_2> slot)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 adjust = self->adjust;
    const u32 object = slot->f0;
    const u32 pointer = self->f14;
    const Ptr<Object_08BF22DC_receiver> receiver = object + static_cast<u32>(static_cast<s32>(adjust) >> 1);
    const u32 first = call_pointer(game, ((adjust & 1u) != 0u ? word(game, receiver->f0 + pointer) : pointer), {receiver, pointer, object, adjust}).v0;
    const u32 adjust2 = self->f20;
    const u32 receiver2 = first + static_cast<u32>(static_cast<s32>(adjust2) >> 1);
    const u32 second = call_pointer(game, ptmf_function(game, receiver2, self->f1C, adjust2), {receiver2, first}).v0;  // a2/a3: what the first callee left (the asm doesn't set them)
    (void)assign_integer_value(game, address_of(local_0), second);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08BF29ACu, Class_08CCE330_get_bound_bool, Word, (Game &game, Ptr<Object_08BF29AC> self, u32 out, Ptr<Object_08BF29AC_2> slot)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 adjust = self->adjust;
    const u32 object = slot->f0;
    const u32 pointer = self->f14;
    const Ptr<Object_08BF29AC_receiver> receiver = object + static_cast<u32>(static_cast<s32>(adjust) >> 1);
    const u32 first = call_pointer(game, ((adjust & 1u) != 0u ? word(game, receiver->method_table + pointer) : pointer), {receiver, pointer, object, adjust}).v0;
    const u32 adjust2 = self->f20;
    const u32 receiver2 = first + static_cast<u32>(static_cast<s32>(adjust2) >> 1);
    const u32 second = call_pointer(game, ptmf_function(game, receiver2, self->f1C, adjust2), {receiver2, first}).v0;  // a2/a3: what the first callee left (the asm doesn't set them)
    (void)assign_bool_value(game, address_of(local_0), second);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08BF3C94u, Class_08CCE4F8_get_bound_uint, Word, (Game &game, Ptr<Object_08BF3AF8> self, u32 out, Ptr<Object_08BF3C94_2> slot)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 adjust = self->adjust;
    const u32 object = slot->f0;
    const u32 pointer = self->f14;
    const Ptr<Object_08BF3C94_receiver> receiver = object + static_cast<u32>(static_cast<s32>(adjust) >> 1);
    const u32 first = call_pointer(game, ((adjust & 1u) != 0u ? word(game, receiver->method_table + pointer) : pointer), {receiver, pointer, object, adjust}).v0;
    const u32 adjust2 = self->second_adjust;
    const u32 receiver2 = first + static_cast<u32>(static_cast<s32>(adjust2) >> 1);
    const u32 second = call_pointer(game, ptmf_function(game, receiver2, self->f1C, adjust2), {receiver2, first}).v0;  // a2/a3: what the first callee left (the asm doesn't set them)
    (void)assign_uint_value(game, address_of(local_0), second);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08BF4578u, Class_08CCE698_get_bound_bool, Word, (Game &game, Ptr<Object_08BF4578> self, u32 out, Ptr<Object_08BF4578_2> slot)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 adjust = self->adjust;
    const u32 object = slot->f0;
    const u32 pointer = self->f14;
    const Ptr<Object_08BF4578_receiver> receiver = object + static_cast<u32>(static_cast<s32>(adjust) >> 1);
    const u32 first = call_pointer(game, ((adjust & 1u) != 0u ? word(game, receiver->method_table + pointer) : pointer), {receiver, pointer, object, adjust}).v0;
    const u32 adjust2 = self->second_adjust;
    const u32 receiver2 = first + static_cast<u32>(static_cast<s32>(adjust2) >> 1);
    const u32 second = call_pointer(game, ptmf_function(game, receiver2, self->f1C, adjust2), {receiver2, first}).v0;  // a2/a3: what the first callee left (the asm doesn't set them)
    (void)assign_bool_value(game, address_of(local_0), second);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// func_XXXXXXXX (ptmf chain holder): see ptmf_chain_holder.
GT_FUNCTION(0x08BF8574u, Class_08CCE958_call_member_chain_with_holder, Word, (Game &game, Ptr<Object_08BF8574> self, Ptr<Object_08BF8574_1> slot, u32 argument)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 adjust = self->adjust;
    const u32 object = slot->f0;
    const u32 pointer = self->f14;
    const Ptr<Object_08BF8574_receiver> receiver = object + static_cast<u32>(static_cast<s32>(adjust) >> 1);
    const u32 first = call_pointer(game, ((adjust & 1u) != 0u ? word(game, receiver->method_table + pointer) : pointer), {receiver, object, pointer, adjust}).v0;
    const u32 adjust2 = self->f28;
    const u32 receiver2 = first + static_cast<u32>(static_cast<s32>(adjust2) >> 1);
    const u32 function = ptmf_function(game, receiver2, self->function, adjust2);
    (void)copy_holder_2(game, address_of(local_0), argument);
    (void)call_address(game, function, {receiver2, address_of(local_0)});
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08BFAE80u, Class_08CCEAE0_get_bound_uint, Word, (Game &game, Ptr<Object_08BFAE80> self, u32 out, Ptr<Object_08BFAE80_2> slot)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 adjust = self->adjust;
    const u32 object = slot->f0;
    const u32 pointer = self->f14;
    const Ptr<Object_08BFAE80_receiver> receiver = object + static_cast<u32>(static_cast<s32>(adjust) >> 1);
    const u32 first = call_pointer(game, ((adjust & 1u) != 0u ? word(game, receiver->method_table + pointer) : pointer), {receiver, pointer, object, adjust}).v0;
    const u32 adjust2 = self->second_adjust;
    const u32 receiver2 = first + static_cast<u32>(static_cast<s32>(adjust2) >> 1);
    const u32 second = call_pointer(game, ptmf_function(game, receiver2, self->f1C, adjust2), {receiver2, first}).v0;  // a2/a3: what the first callee left (the asm doesn't set them)
    (void)assign_uint_value(game, address_of(local_0), second);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08BFBE18u, Class_08CCEC90_get_bound_bool, Word, (Game &game, Ptr<Object_08BFBE18> self, u32 out, Ptr<Object_08BFBE18_2> slot)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 adjust = self->adjust;
    const u32 object = slot->f0;
    const u32 pointer = self->f14;
    const Ptr<Object_08BFBE18_receiver> receiver = object + static_cast<u32>(static_cast<s32>(adjust) >> 1);
    const u32 first = call_pointer(game, ((adjust & 1u) != 0u ? word(game, receiver->method_table + pointer) : pointer), {receiver, pointer, object, adjust}).v0;
    const u32 adjust2 = self->second_adjust;
    const u32 receiver2 = first + static_cast<u32>(static_cast<s32>(adjust2) >> 1);
    const u32 second = call_pointer(game, ptmf_function(game, receiver2, self->f1C, adjust2), {receiver2, first}).v0;  // a2/a3: what the first callee left (the asm doesn't set them)
    (void)assign_bool_value(game, address_of(local_0), second);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08BFD9C0u, Class_08CCEE38_get_bound_bool, Word, (Game &game, Ptr<Object_08BFD9C0> self, u32 out, Ptr<Object_08BFD9C0_2> slot)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 adjust = self->adjust;
    const u32 object = slot->f0;
    const u32 pointer = self->f14;
    const Ptr<Object_08BFD9C0_receiver> receiver = object + static_cast<u32>(static_cast<s32>(adjust) >> 1);
    const u32 first = call_pointer(game, ((adjust & 1u) != 0u ? word(game, receiver->method_table + pointer) : pointer), {receiver, pointer, object, adjust}).v0;
    const u32 adjust2 = self->second_adjust;
    const u32 receiver2 = first + static_cast<u32>(static_cast<s32>(adjust2) >> 1);
    const u32 second = call_pointer(game, ptmf_function(game, receiver2, self->f1C, adjust2), {receiver2, first}).v0;  // a2/a3: what the first callee left (the asm doesn't set them)
    (void)assign_bool_value(game, address_of(local_0), second);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08BFE104u, Class_08CCEE80_get_bound_bool, Word, (Game &game, Ptr<Object_08BFE104> self, u32 out, Ptr<Object_08BFE104_2> slot)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 adjust = self->adjustment;
    const u32 object = slot->f0;
    const u32 pointer = self->method_pointer;
    const Ptr<Object_08BFE104_receiver> receiver = object + static_cast<u32>(static_cast<s32>(adjust) >> 1);
    const u32 first = call_pointer(game, ((adjust & 1u) != 0u ? word(game, receiver->method_table + pointer) : pointer), {receiver, pointer, object, adjust}).v0;
    const u32 adjust2 = self->f20;
    const u32 receiver2 = first + static_cast<u32>(static_cast<s32>(adjust2) >> 1);
    const u32 second = call_pointer(game, ptmf_function(game, receiver2, self->f1C, adjust2), {receiver2, first}).v0;  // a2/a3: what the first callee left (the asm doesn't set them)
    (void)assign_bool_value(game, address_of(local_0), second);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08BFF174u, Class_08CCEFB0_get_bound_bool, Word, (Game &game, Ptr<Object_08BFF174> self, u32 out, Ptr<Object_08BFF174_2> slot)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 adjust = self->f18;
    const u32 object = slot->f0;
    const u32 pointer = self->method_pointer;
    const Ptr<Object_08BFF174_receiver> receiver = object + static_cast<u32>(static_cast<s32>(adjust) >> 1);
    const u32 first = call_pointer(game, ((adjust & 1u) != 0u ? word(game, receiver->method_table + pointer) : pointer), {receiver, pointer, object, adjust}).v0;
    const u32 adjust2 = self->f20;
    const u32 receiver2 = first + static_cast<u32>(static_cast<s32>(adjust2) >> 1);
    const u32 second = call_pointer(game, ptmf_function(game, receiver2, self->f1C, adjust2), {receiver2, first}).v0;  // a2/a3: what the first callee left (the asm doesn't set them)
    (void)assign_bool_value(game, address_of(local_0), second);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08C154ECu, Class_08CD0308_call_chained_member_pointers, Word, (Game &game, Ptr<Object_08C154EC> self, u32 out, u32 slot)) {
    return ptmf_chain_returned(game, self, out, slot, 0x08BF7C60u);
}

GT_FUNCTION(0x08C155C4u, Class_08CD0308_call_setter_on_fetched_object, Word, (Game &game, Ptr<Object_08C155C4> self, Ptr<Object_08C155C4_1> slot, u32 argument)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 adjust = self->adjust;
    const u32 object = slot->f0;
    const u32 pointer = self->f14;
    const Ptr<Object_08C155C4_receiver> receiver = object + static_cast<u32>(static_cast<s32>(adjust) >> 1);
    const u32 first = call_pointer(game, ((adjust & 1u) != 0u ? word(game, receiver->f0 + pointer) : pointer), {receiver, object, pointer, adjust}).v0;
    const u32 adjust2 = self->adjust2;
    const u32 receiver2 = first + static_cast<u32>(static_cast<s32>(adjust2) >> 1);
    const u32 function = ptmf_function(game, receiver2, self->f24, adjust2);
    (void)copy_holder_2(game, address_of(local_0), argument);
    (void)call_address(game, function, {receiver2, address_of(local_0)});
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08C1D7F8u, Class_08CD1F68_call_bool_getter_chain, Word, (Game &game, Ptr<Object_08C1D7F8> self, u32 out, Ptr<Object_08C1D7F8_2> slot)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 adjust = self->adjust;
    const u32 object = slot->f0;
    const u32 pointer = self->f14;
    const Ptr<Object_08C1D7F8_receiver> receiver = object + static_cast<u32>(static_cast<s32>(adjust) >> 1);
    const u32 first = call_pointer(game, ((adjust & 1u) != 0u ? word(game, receiver->method_table + pointer) : pointer), {receiver, pointer, object, adjust}).v0;
    const u32 adjust2 = self->second_adjust;
    const u32 receiver2 = first + static_cast<u32>(static_cast<s32>(adjust2) >> 1);
    const u32 second = call_pointer(game, ptmf_function(game, receiver2, self->f1C, adjust2), {receiver2, first}).v0;  // a2/a3: what the first callee left (the asm doesn't set them)
    (void)assign_bool_value(game, address_of(local_0), second);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08C1E150u, Class_08CD2120_call_uint_getter_chain, Word, (Game &game, Ptr<Object_08C1E150> self, u32 out, Ptr<Object_08C1E150_2> slot)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 adjust = self->adjust;
    const u32 object = slot->f0;
    const u32 pointer = self->f14;
    const Ptr<Object_08C1E150_receiver> receiver = object + static_cast<u32>(static_cast<s32>(adjust) >> 1);
    const u32 first = call_pointer(game, ((adjust & 1u) != 0u ? word(game, receiver->method_table + pointer) : pointer), {receiver, pointer, object, adjust}).v0;
    const u32 adjust2 = self->f20;
    const u32 receiver2 = first + static_cast<u32>(static_cast<s32>(adjust2) >> 1);
    const u32 second = call_pointer(game, ptmf_function(game, receiver2, self->f1C, adjust2), {receiver2, first}).v0;  // a2/a3: what the first callee left (the asm doesn't set them)
    (void)assign_uint_value(game, address_of(local_0), second);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// hVoid_destroy_and_free(this) (33 instructions): this[0] = vtable 0x08CD3150, the string characters pointer at this[0x14] is released (release_string; empty representation
// 0x08D74FD0, drop String_free_block), SlotObject_destroy(this) destroys the base and free_memory(this, 0x1C, 4) frees the block (the call's result is v0). The load of
// this[0x14] comes before the store of the vtable.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the string being the empty representation (the `beq` lands on
// `jal SlotObject_destroy`, a0 = this from the delay slot of the first release call it skips) and a counter step that stays above zero (the `bgtz` lands on the same call).
GT_FUNCTION(0x08C22D58u, hVoid_destroy_and_free, Void, (Game &game, Ptr<hVoid> self)) {
    GT_FRAME(0x20u);
    const u32 chars = self->file_name;
    self->method_table = methods_of_hVoid;
    (void)release_string(game, frame.at(0u), chars, &g_empty_string_sentinel, 0x08B8542Cu, 0u);
    (void)SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    free_memory(game, self);
}

// func_XXXXXXXX (ptmf chain returned): see ptmf_chain_returned.
GT_FUNCTION(0x08C26644u, Class_08CD3FF0_return_member_chain_result, Word, (Game &game, Ptr<Object_08C154EC> self, u32 out, u32 slot)) {
    return ptmf_chain_returned(game, self, out, slot, 0x08BF7C60u);
}

GT_FUNCTION(0x08C2671Cu, Class_08CD3FA8_call_bool_getter_chain, Word, (Game &game, Ptr<Object_08C2671C> self, u32 out, Ptr<Object_08C2671C_2> slot)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 adjust = self->adjust;
    const u32 object = slot->f0;
    const u32 pointer = self->f14;
    const Ptr<Object_08C2671C_receiver> receiver = object + static_cast<u32>(static_cast<s32>(adjust) >> 1);
    const u32 first = call_pointer(game, ((adjust & 1u) != 0u ? word(game, receiver->base + pointer) : pointer), {receiver, pointer, object, adjust}).v0;
    const u32 adjust2 = self->adjust2;
    const u32 receiver2 = first + static_cast<u32>(static_cast<s32>(adjust2) >> 1);
    const u32 second = call_pointer(game, ptmf_function(game, receiver2, self->f1C, adjust2), {receiver2, first}).v0;  // a2/a3: what the first callee left (the asm doesn't set them)
    (void)assign_bool_value(game, address_of(local_0), second);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08C2E300u, Class_08CD47B8_call_member_and_assign_result, Word, (Game &game, Ptr<Object_08C154EC> self, u32 out, u32 slot)) {
    return ptmf_chain_returned(game, self, out, slot, 0x08C2C9C0u);
}

GT_FUNCTION(0x08C3A410u, Class_08CD5CC8_call_uint_getter_chain, Word, (Game &game, Ptr<Object_08C3A410> self, u32 out, Ptr<Object_08C3A410_2> slot)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 adjust = self->adjust;
    const u32 object = slot->f0;
    const u32 pointer = self->f14;
    const Ptr<Object_08C3A410_receiver> receiver = object + static_cast<u32>(static_cast<s32>(adjust) >> 1);
    const u32 first = call_pointer(game, ((adjust & 1u) != 0u ? word(game, receiver->method_table + pointer) : pointer), {receiver, pointer, object, adjust}).v0;
    const u32 adjust2 = self->adjust2;
    const u32 receiver2 = first + static_cast<u32>(static_cast<s32>(adjust2) >> 1);
    const u32 second = call_pointer(game, ptmf_function(game, receiver2, self->member_function, adjust2), {receiver2, first}).v0;  // a2/a3: what the first callee left (the asm doesn't set them)
    (void)assign_uint_value(game, address_of(local_0), second);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08C3A4DCu, Class_08CD5C80_get_chained_ushort_value, Word, (Game &game, Ptr<Object_08C3A4DC> self, u32 out, Ptr<Object_08C3A4DC_2> slot)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 adjust = self->adjust;
    const u32 object = slot->f0;
    const u32 pointer = self->f14;
    const Ptr<Object_08C3A4DC_receiver> receiver = object + static_cast<u32>(static_cast<s32>(adjust) >> 1);
    const u32 first = call_pointer(game, ((adjust & 1u) != 0u ? word(game, receiver->f0 + pointer) : pointer), {receiver, pointer, object, adjust}).v0;
    const u32 adjust2 = self->second_adjust;
    const u32 receiver2 = first + static_cast<u32>(static_cast<s32>(adjust2) >> 1);
    const u32 second = call_pointer(game, ptmf_function(game, receiver2, self->f1C, adjust2), {receiver2, first}).v0;  // a2/a3: what the first callee left (the asm doesn't set them)
    (void)make_unsigned_short_value_2(game, address_of(local_0), second);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08C3A744u, Class_08CD5BA8_call_integer_getter_chain, Word, (Game &game, Ptr<Object_08C3A744> self, u32 out, Ptr<Object_08C3A744_2> slot)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 adjust = self->f18;
    const u32 object = slot->f0;
    const u32 pointer = self->f14;
    const Ptr<Object_08C3A744_receiver> receiver = object + static_cast<u32>(static_cast<s32>(adjust) >> 1);
    const u32 first = call_pointer(game, ((adjust & 1u) != 0u ? word(game, receiver->method_table + pointer) : pointer), {receiver, pointer, object, adjust}).v0;
    const u32 adjust2 = self->second_adjust;
    const u32 receiver2 = first + static_cast<u32>(static_cast<s32>(adjust2) >> 1);
    const u32 second = call_pointer(game, ptmf_function(game, receiver2, self->f1C, adjust2), {receiver2, first}).v0;  // a2/a3: what the first callee left (the asm doesn't set them)
    (void)assign_integer_value(game, address_of(local_0), second);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08C3A810u, Class_08CD5B60_get_chained_short_value, Word, (Game &game, Ptr<Object_08C3A810> self, u32 out, Ptr<Object_08C3A810_2> slot)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 adjust = self->adjust;
    const u32 object = slot->f0;
    const u32 pointer = self->f14;
    const Ptr<Object_08C3A810_receiver> receiver = object + static_cast<u32>(static_cast<s32>(adjust) >> 1);
    const u32 first = call_pointer(game, ((adjust & 1u) != 0u ? word(game, receiver->method_table + pointer) : pointer), {receiver, pointer, object, adjust}).v0;
    const u32 adjust2 = self->second_adjust;
    const u32 receiver2 = first + static_cast<u32>(static_cast<s32>(adjust2) >> 1);
    const u32 second = call_pointer(game, ptmf_function(game, receiver2, self->f1C, adjust2), {receiver2, first}).v0;  // a2/a3: what the first callee left (the asm doesn't set them)
    (void)make_short_value_2(game, address_of(local_0), second);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace gt::game
