// Functions from 08AC0000 on, in address order.
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CD6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/files.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// start_once(this): under the lock +0x4, the first time (+0x5C unset) it is set, +0x5D cleared and this's
// virtual +0x4 runs.
GT_FUNCTION(0x08AC0030u, start_once, Void, (Game &game, Ptr<Object_08A1AA24> self)) {
    {
        GT_FRAME(0x10u);
        (void)RecursiveLock_acquire(game, address_of(self->lock));
        if (u8_at(game, self + 92u) == 0u) {
            put8(game, self + 92u, 1u);
            put8(game, self + 93u, 0u);
            (void)call_slot(game, self, 4u, {self});
        }
    }
    RecursiveLock_release(game, address_of(self->lock));
}

// set_flag_under_lock(this): under the lock +0x4, the flag +0x5D set when +0x5C is.
GT_FUNCTION(0x08AC0090u, set_flag_under_lock, Void, (Game &game, Ptr<Object_08A1AA24> self)) {
    {
        GT_FRAME(0x10u);
        (void)RecursiveLock_acquire(game, address_of(self->lock));
    }
    if (u8_at(game, self + 92u) != 0u) put8(game, self + 93u, 1u);
    RecursiveLock_release(game, address_of(self->lock));
}

// wait_if_flag_set(this): RecursiveLock_acquire(this + 4), wait_releasing_lock(this + 4) when the byte +0x5C is set, then
// RecursiveLock_release(this + 4) (tail call).
GT_FUNCTION(0x08AC00D8u, wait_if_flag_set, Void, (Game &game, Ptr<Object_08A1AA24> self)) {
    {
        GT_FRAME(0x10u);
        (void)RecursiveLock_acquire(game, address_of(self->lock));
        if (u8_at(game, self + 92u) != 0u) (void)wait_releasing_lock(game, address_of(self->lock));
    }
    RecursiveLock_release(game, address_of(self->lock));
}

// Class_08CD6440_construct / Class_08CD6430_construct(this): Class_08CD64A8_construct(this) (resp. Class_08CD6440_construct), then the vtable 0x08CD6440 / 0x08CD6430.
GT_FUNCTION(0x08AC01C8u, Class_08CD6440_construct, Void, (Game &game, Ptr<u32> self)) {
    {
        GT_FRAME(0x10u);
        (void)Class_08CD64A8_construct(game, self);
    }
    *self = methods_08CD6440;
}

// 0x08AC01F8: base 0x08C3C624, vtable 0x08CD6440.
GT_FUNCTION(0x08AC01F8u, Class_08CD6440_construct_2, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x10u);
    Class_08CD64A8_construct(game, self);
    *self = methods_08CD6440;
    return methods_08CD6440;
}

GT_FUNCTION(0x08AC0228u, func_08AC0228, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD64A8;
    return destroy_class_base_with_light_mutex(game, pointer_cast<Object_08B1F844>(self));
}

GT_FUNCTION(0x08AC0238u, func_08AC0238, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD64A8;
    return destroy_class_base_with_light_mutex(game, pointer_cast<Object_08B1F844>(self));
}

// call_helper_then_virtual_4 with other constants:
GT_FUNCTION(0x08AC0248u, func_08AC0248, Void, (Game &game, u32, Ptr<Object_08AC0248_1> object)) {
    {
        GT_FRAME(0x10u);
        (void)func_08B0EA58(game, object);
    }
    if (object == 0u) return;
    call_slot(game, object, 4u, {object});
}

// Class_08CC3000_construct_2 with other constants:
GT_FUNCTION(0x08AC02F8u, Class_08CC3000_construct, Word, (Game &game, Ptr<Object_08AC02F8> self)) {
    constexpr u32 kVtable3000 = methods_08CC3000;
    self->f0 = kVtable3000;
    for (const u32 offset : {0x1Cu, 0x4u, 0x8u}) put(game, self + offset, 0u);
    for (const u32 offset : {0xCu, 0xDu, 0xEu}) put8(game, self + offset, 0u);
    for (const u32 offset : {0x10u, 0x14u, 0x18u}) put(game, self + offset, 0u);
    return kVtable3000;
}

// Clears bytes +0xC and +0xD, sets +0x8 to create_record_with_pair(key, &{first, second}), then calls the virtual +0x8(this, 1).
GT_FUNCTION(0x08AC032Cu, create_record_and_notify, Void, (Game &game, Ptr<Object_08AC032C> self, u32 key, Ptr<Object_0890153C> first, u32 second)) {
    self->fC = 0u;
    self->fD = 0u;
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B15F40_1, pair, 0u);
    pair.f0 = first;
    pair.f4 = second;
    self->request = pointer_cast<Object_08AC0248_1>(Ptr<Object_08B159BC>(create_record_with_pair(game, key, &pair)));
    call_pointer(game, self->method_table->f8, {self, 1u});
}

// 0x08AC0388 (a0 = an object): two virtual calls (slots 0x0C and 0x10), 0x08B15B10(object->+8, object + 0x10, -1), then a
// tail call through the vtable slot 0x08 of object->+8.
GT_FUNCTION(0x08AC0388u, func_08AC0388, Void, (Game &game, Ptr<Object_08AC032C> self, u32 a1)) {
    Ptr<Object_08B159BC> member = 0u;
    u32 target = 0u;
    {
        GT_FRAME(0x10u);
        call_virtual(game, self, 0x0Cu, {self, a1});
        call_virtual(game, self, 0x10u, {self});
        func_08B15B10(game, pointer_cast<Object_08B159BC>(self->request), self + 0x10u, 0xFFFFFFFFu);
        member = pointer_cast<Object_08B159BC>(self->request);
        target = member->method_table->f8;
    }
    call_address(game, target, {member});
}

// The request's handler (+0x8's +0x54) takes (first, second) with +0x30 cleared, +0xD is set and this's virtual +0xC(argument) runs;
// then, unless +0xC is set, the request's virtual +0x8.
GT_FUNCTION(0x08AC0448u, start_request_2, Word, (Game &game, Ptr<Object_08AC032C> self, u32 first, u32 second, u32 argument)) {
    const Ptr<Object_08C3C65C> handler = word(game, self->request + 84u);
    handler->pair_low = first;
    handler->pair_high = second;
    handler->f30 = 0u;
    const Ptr<Object_08AC0448_vtable> vtable = self->method_table;
    self->fD = 1u;
    {
        GT_FRAME(0x10u);
        (void)call_address(game, vtable->method, {self, argument, vtable});
    }
    low_word_before(game, self->fC);
    const u32 done = self->fC;
    if (done != 0u) return done;
    const Ptr<Object_08AC0248_1> request = self->request;
    return call_slot(game, request, 0x8u, {request}).v0;
}

// clear_child_four_words(this): clears the four words at +0x6C..+0x78 of the object at +0x8 when it is set.
GT_FUNCTION(0x08AC05F4u, clear_child_four_words, Word, (Game &game, Ptr<Object_088AFBA4> self)) {
    const Ptr<Object_08AC0248_1> object = self->child;
    if (object == 0u) return object;
    for (const u32 offset : {0x6Cu, 0x78u, 0x74u, 0x70u}) put(game, object + offset, 0u);
    return object;
}

// clear_child_and_word(this): clear_child_four_words(this), then clears +0x8.
GT_FUNCTION(0x08AC0618u, clear_child_and_word, Void, (Game &game, Ptr<Object_088AFBA4> self)) {
    {
        GT_FRAME(0x10u);
        clear_child_four_words(game, self);
    }
    self->child = 0u;
}

// Constructors: Class_08CC3000_construct_2 (vtable 0x08CC3000, cleared fields), func_08925FE4(this, x) (x at +0x4,
// vtable 0x08CC6110), mScrollRange_destroy_2 (vtables at +0x38 and +0x0, then mScrollable_destroy_2).
GT_FUNCTION(0x08AC0640u, Class_08CC3000_construct_2, Void, (Game &game, Ptr<Object_08AC0640> self)) {
    constexpr u32 kVtable3000 = methods_08CC3000;
    self->method_table = kVtable3000;
    for (const u32 offset : {0x1Cu, 0x4u, 0x8u}) put(game, self + offset, 0u);
    for (const u32 offset : {0xCu, 0xDu, 0xEu}) put8(game, self + offset, 0u);
    for (const u32 offset : {0x10u, 0x14u, 0x18u}) put(game, self + offset, 0u);
}

// Passes a copy of the pair a2 points to, after two zero words.
GT_FUNCTION(0x08AC08A0u, forward_with_pair_in_upper_half, Word, (Game &game, u32 a0, u32 record, Ptr<Object_08AC08A0_2> pair_value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08AC0880_2, local_0, 0u);
    const u32 second = pair_value->f4;
    const u32 first = pair_value->f0;
    local_0.upper_second = second;
    local_0.upper_first = first;
    local_0.lower_first = 0u;
    local_0.lower_second = 0u;
    return forward_with_global_object(game, a0, record, &local_0);
}

// Returns the callee's v0; the 6-word block at sp holds zeros and a copy of the 8 bytes at object.
GT_FUNCTION(0x08AC08FCu, forward_pair_in_lower_half, Word, (Game &game, u32 self, Ptr<Object_08AC08FC_1> object)) {
    const u32 w0 = object->f0;
    const u32 w1 = object->f4;
    GT_FRAME(0x30u);
    const u32 block = frame.at(0u);
    put(game, block, 0u);
    put(game, block + 4u, 0u);
    put(game, block + 8u, w0);
    put(game, block + 0xCu, w1);
    put(game, block + 0x10u, 0u);
    put(game, block + 0x14u, 0u);
    return forward_with_global_object(game, self, block, block + 8u);
}

// As 08AC08FC, with the copy of object's 8 bytes at block +0x10.
GT_FUNCTION(0x08AC093Cu, forward_pair_in_upper_half, Word, (Game &game, u32 self, Ptr<Object_08AC093C_1> object)) {
    const u32 w0 = object->f0;
    const u32 w1 = object->f4;
    GT_FRAME(0x30u);
    const u32 block = frame.at(0u);
    put(game, block, 0u);
    put(game, block + 4u, 0u);
    put(game, block + 8u, 0u);
    put(game, block + 0xCu, 0u);
    put(game, block + 0x10u, w0);
    put(game, block + 0x14u, w1);
    return forward_with_global_object(game, self, block, block + 8u);
}

// 0x08AC097C: a zeroed four-word block is the third argument; a0 is unused down the chain, record is the record.
GT_FUNCTION(0x08AC097Cu, forward_with_zeroed_block_2, Word, (Game &game, u32 a0, u32 record)) {
    GT_FRAME(0x20u);
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(game, frame.at(offset), 0u);
    return forward_with_global_object(game, a0, record, frame.at(0u));
}

// 0x08AC09A8: copies the pair at a2 into the stack block and calls forward_with_global_object(a0, record, sp, a3).
GT_FUNCTION(0x08AC09A8u, forward_with_pair_in_lower_half, Word, (Game &game, u32 a0, u32 record, Ptr<Object_08AC09A8_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08AC0880_2, local_0, 0u);
    local_0.lower_second = source->f4;
    local_0.lower_first = source->f0;
    local_0.upper_first = 0u;
    local_0.upper_second = 0u;
    return forward_with_global_object(game, a0, record, &local_0);
}

// 0x08AC09DC: two stack out-words (sp+0.., sp+8..) are zeroed and passed as a1 / a2; v0 is the callee's.
GT_FUNCTION(0x08AC09DCu, forward_with_zeroed_arguments, Word, (Game &game, u32 a0)) {
    GT_FRAME(0x30u);
    const u32 sp = frame.at(0u);
    for (u32 offset = 0; offset <= 0x14u; offset += 4u) put(game, sp + offset, 0u);
    return forward_with_global_object(game, a0, sp, sp + 8u);
}

// 0x08AC0A14 with the low byte of `flag_word` and, as its third argument, two zeroed words on the stack; its result is returned.
GT_FUNCTION(0x08AC0A7Cu, submit_zeroed_global_request, Word, (Game &game, u32 first, Ptr<Object_08AC04B4_4> second, Ptr<Object_08AC0880_2> fourth, u32 flag_word)) {
    GT_FRAME(0x20u);
    const u32 zeroed = frame.at(0u);
    const u32 flag = flag_word & 0xFFu;
    put(game, zeroed, 0u);
    put(game, zeroed + 4u, 0u);
    return submit_global_request(game, first, second, zeroed, fourth, flag);
}

// create_thread_record_with_empty_callback with other constants:
GT_FUNCTION(0x08AC0B20u, call_with_zeroed_first_pair, Word, (Game &game, u32 a, Ptr<Object_08AC0880_2> b, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x20u);
    put(game, frame.at(0x0u), 0u);
    put(game, frame.at(0x4u), 0u);
    return func_08AC0AAC(game, a, frame.at(0x0u), b, flag);
}

// 0x08AC0B50: tail call 0x08B0E6B0(0x08CFFB80) — the `lui`/`addiu` pair relocated to that address.
GT_FUNCTION(0x08AC0B50u, func_08AC0B50, Void, (Game &game)) {
    invoke_all_children(game, &g_global_request_object);
}

// 0x08AC0B5C: lui a0, 0x2; j 0x08B0E234; addiu a0, a0, 0x3680 -> a0 = 0x08CFFB80 (the relocated global), nothing
// else changes.
GT_FUNCTION(0x08AC0B5Cu, func_08AC0B5C, Void, (Game &game)) {
    wait_if_state_not_three(game, pointer_cast<Object_08B0E234>(&g_global_request_object));
}

GT_FUNCTION(0x08AC0B68u, run_two_steps, Void, (Game &game)) {
    {
      GT_FRAME(0x10u);
      {
          func_08AC0B50(game);
      }
  }
    func_08AC0B5C(game);
}

// 0x08AC0A14 with a zeroed block on the stack as its fourth argument and the low byte of `flag_word` as its last one.
GT_FUNCTION(0x08AC0B84u, submit_request_with_zero_block_2, Word, (Game &game, u32 first, Ptr<Object_08AC04B4_4> second, u32 third, u32 flag_word)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08AC0880_2, block, 0u);
    const u32 flag = flag_word & 0xFFu;
    block.lower_first = 0u;
    block.lower_second = 0u;
    block.upper_first = 0u;
    block.upper_second = 0u;
    return submit_global_request(game, first, second, third, &block, flag);
}

// 0x08AC0AAC with the low byte of `flag_word` and a block on the stack that holds {0, 0, pair->f0, pair->f4}.
GT_FUNCTION(0x08AC0C38u, call_with_pair_in_high_half, Void, (Game &game, u32 owner, u32 second, Ptr<Object_08AC0C38_2> pair, u32 flag_word)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08AC0880_2, block, 0u);
    const u32 flag = flag_word & 0xFFu;
    const u32 pair_second = pair->f4;
    const u32 pair_first = pair->f0;
    block.upper_second = pair_second;
    block.upper_first = pair_first;
    block.lower_first = 0u;
    block.lower_second = 0u;
    func_08AC0AAC(game, owner, second, &block, flag);
}

// 0x08AC0AAC with the low byte of `flag_word` and a block on the stack that holds {source->f0, source->f4, 0, 0}.
GT_FUNCTION(0x08AC0D00u, call_with_pair_in_low_half, Word, (Game &game, u32 first, u32 second, Ptr<Object_08AC0D00_2> source, u32 flag_word)) {
    GT_FRAME(0x20u);
    const u32 flag = flag_word & 0xFFu;
    const u32 source_first = source->f0;
    const u32 source_second = source->f4;
    GT_LOCAL(Object_08AC0880_2, block, 0u);
    block.lower_first = source_first;
    block.lower_second = source_second;
    block.upper_first = 0u;
    block.upper_second = 0u;
    return func_08AC0AAC(game, first, second, &block, flag);
}

// byte_word is masked to a byte and passed as the fourth argument; the block at sp is zeroed.
GT_FUNCTION(0x08AC0D80u, call_with_zeroed_blocks, Word, (Game &game, u32 self, u32 byte_word)) {
    const u32 byte = byte_word & 0xFFu;
    GT_FRAME(0x30u);
    const u32 block = frame.at(0u);
    put(game, block, 0u);
    put(game, block + 4u, 0u);
    put(game, block + 8u, 0u);
    put(game, block + 0xCu, 0u);
    put(game, block + 0x10u, 0u);
    put(game, block + 0x14u, 0u);
    return func_08AC0AAC(game, self, block, block + 8u, byte);
}

// 0x08AC0AAC with a zeroed block on the stack and the low byte of `flag_word`.
GT_FUNCTION(0x08AC0DC0u, call_with_zeroed_block, Word, (Game &game, u32 first, u32 second, u32 flag_word)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08AC0880_2, block, 0u);
    const u32 flag = flag_word & 0xFFu;
    block.lower_first = 0u;
    block.lower_second = 0u;
    block.upper_first = 0u;
    block.upper_second = 0u;
    return func_08AC0AAC(game, first, second, &block, flag);
}

// byte_word is masked to a byte and passed as the fifth argument (t0); a1 passes through unchanged.
GT_FUNCTION(0x08AC0DF4u, submit_request_with_zero_blocks, Word, (Game &game, u32 self, Ptr<Object_08AC04B4_4> arg, u32 byte_word)) {
    const u32 byte = byte_word & 0xFFu;
    GT_FRAME(0x30u);
    const u32 block = frame.at(0u);
    put(game, block, 0u);
    put(game, block + 4u, 0u);
    put(game, block + 8u, 0u);
    put(game, block + 0xCu, 0u);
    put(game, block + 0x10u, 0u);
    put(game, block + 0x14u, 0u);
    return submit_global_request(game, self, arg, block, block + 8u, byte);
}

// 0x08AC0E34: base 0x08B0E85C, vtable 0x08CD6500.
GT_FUNCTION(0x08AC0E34u, Class_08CD6500_construct, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x10u);
    Class_08CD7C68_construct(game, pointer_cast<Object_08B0E85C>(self));
    *self = methods_08CD6500;
    return methods_08CD6500;
}

GT_FUNCTION(0x08AC0E64u, Class_08CD6500_construct_2, Void, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x10u);
    Class_08CD7C68_construct(game, pointer_cast<Object_08B0E85C>(self));
    *self = methods_08CD6500;
}

GT_FUNCTION(0x08AC0E94u, func_08AC0E94, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6500;
    destroy_08cd6500_base(game, pointer_cast<Object_08B0E85C>(self));
}

GT_FUNCTION(0x08AC0EA4u, Class_08CD6500_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6500;
    destroy_08cd6500_base(game, pointer_cast<Object_08B0E85C>(self));
}

GT_FUNCTION(0x08AC0EB4u, Class_08CD6500_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6500;
    {
        GT_FRAME(0x10u);
        destroy_08cd6500_base(game, pointer_cast<Object_08B0E85C>(self));
    }
    operator_delete(game, self);
}

// call_object_virtual with other constants:
GT_FUNCTION(0x08AC0EE8u, call_virtual_if_set, Void, (Game &game, u32, Ptr<Object_08AC0EE8_1> object)) {
    if (object == 0u) return;
    const u32 handler = object->method_table->f4;
    call_address(game, handler, {object});
}

// Allocates and constructs a 0x110-byte object with its callback.
GT_FUNCTION(0x08AC1078u, create_object_with_callback, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AC1078_result> object = static_cast<u32>(operator_new(game, 0x110u));
    Class_08CD6500_construct_2(game, address_of(object->base_object));
    object->f30 = 0x08AC0EE8u;
    object->f68 = 1u;
    object->f34 = 0u;
    return object;
}

// 0x08AC1028 with a zeroed block of 16 bytes on the stack (its second half, then its start) and the low byte of `flag_word`.
GT_FUNCTION(0x08AC10C4u, submit_request_with_zero_pairs, Word, (Game &game, Ptr<Object_08AC0248_1> object, u32 second, Ptr<Object_08AC04B4_4> third, u32 flag_word)) {
    GT_FRAME(0x20u);
    const u32 flag = flag_word & 0xFFu;
    const u32 block = frame.at(0u);
    for (u32 offset = 0; offset < 0x10u; offset += 4u) put(game, block + offset, 0u);
    return submit_request_with_trailing_pair(game, object, second, third, block + 8u, block, flag);
}

// 0x08AC1060 with a zeroed block of 16 bytes on the stack and the low byte of `flag_word`.
GT_FUNCTION(0x08AC1130u, forward_with_zeroed_block, Word, (Game &game, Ptr<Object_08AC0248_1> object, u32 first, u32 second, u32 flag_word)) {
    GT_FRAME(0x20u);
    const u32 flag = flag_word & 0xFFu;
    GT_LOCAL(Object_08AC0880_2, block, 0u);
    block.lower_first = 0u;
    block.lower_second = 0u;
    block.upper_first = 0u;
    block.upper_second = 0u;
    return func_08AC1060(game, object, first, second, &block, flag);
}

// 0x08AC11E4 with a zeroed block of 16 bytes on the stack (its second half, then its start) and the low byte of `flag_word`.
GT_FUNCTION(0x08AC132Cu, forward_zeroed_block_with_flag, Word, (Game &game, Ptr<Object_08AC0248_1> object, u32 second, u32 flag_word)) {
    GT_FRAME(0x20u);
    const u32 flag = flag_word & 0xFFu;
    const u32 block = frame.at(0u);
    for (u32 offset = 0; offset < 0x10u; offset += 4u) put(game, block + offset, 0u);
    return forward_with_pair_in_high_half(game, object, second, block + 8u, block, flag);
}

GT_FUNCTION(0x08AC142Cu, func_08AC142C, Word, (Game &game, Ptr<Object_0887D38C> self)) {
    return self->entry_count;
}

// Passes element `a1` (44 bytes each) of the array at +0x38 on.
GT_FUNCTION(0x08AC1434u, Class_08CD6530_forward_entry_by_index, Word, (Game &game, Ptr<Object_0887D38C> self, u32 index)) {
    const u32 offset = index * 44u;
    return func_08AC242C(game, self->entry_table + offset);
}

// Class_08CD6530_forward_entry_by_index with other constants:
GT_FUNCTION(0x08AC1454u, Class_08CD6530_forward_entry_by_index_alt, Word, (Game &game, Ptr<Object_0887D38C> self, u32 index)) {
    const u32 offset = index * 44u;
    return func_08AC2434(game, self->entry_table + offset);
}

// True when 08AC2230 is false for every 44-byte element.
GT_FUNCTION(0x08AC1474u, Class_08CD6530_is_every_entry_check_false, Word, (Game &game, Ptr<Object_0887D38C> self)) {
    GT_FRAME(0x10u);
    u32 count = self->entry_count;
    u32 done = 0u;
    u32 offset = 0u;
    if (count != 0u) {
        do {
            const Ptr<Object_08AC2230> element = self->entry_table + offset;
            ++done;
            offset += 0x2Cu;
            if (func_08AC2230(game, element) != 0u) {
                return 0u;
            }
            count = self->entry_count;
        } while (done < count);
    }
    return 1u;
}

// func_089099A0 with other constants:
GT_FUNCTION(0x08AC15F8u, func_08AC15F8, Word, (Game &game, Ptr<Object_0887D38C> self)) {
    const Ptr<Object_08AC1E18_1> p = self->record_table;
    return p != 0u ? u32(p->entry_count) : 0u;
}

// When enabled and the index is in range, goes on to 0x08AC22F4 with that entry's address.
GT_FUNCTION(0x08AC1610u, Class_08CD6530_select_entry_by_index, Word, (Game &game, Ptr<Object_0887D38C> self, u32 index)) {
    const u32 enabled = self->is_enabled & 0x1u;
    if (enabled == 0u) return enabled;
    const Ptr<Object_08AC1E18_1> table = self->record_table;
    const bool inside = index < u32(table->entry_count);
    const u32 result = inside ? 1u : 0u;
    if (!inside) return result;
    const u32 offset = index << 2;
    const Ptr<u32> slot = offset + self->slot_index;
    const Ptr<Object_08AC2204> object = self->entry_table;
    return set_value_and_dispatch_entries(game, object, table + *slot);
}

// 16.16 fixed point at +0x40 as a float.
GT_FUNCTION(0x08AC1770u, func_08AC1770, Float, (Game &game, Ptr<Object_0887D38C> self)) {
    const s32 fixed = static_cast<s32>(self->accumulator);
    const float fixed_value = static_cast<float>(fixed);
    return hot::psp_mul(fixed_value, std::bit_cast<float>(0x37800000u));
}

// Whether field +8 of the 44-byte entry a1 of the array at +0x38 is zero.
GT_FUNCTION(0x08AC1A8Cu, Class_08CD6530_is_entry_field_zero, Word, (Game &game, Ptr<Object_0887D38C> self, u32 index)) {
    const u32 entry = (((index << 4u) - (index << 2u) - index) << 2u) + self->entry_table;
    return word(game, entry + 0x8u) == 0u ? 1u : 0u;
}

// 0x08AC1AB4 (a0 = the object, a1 = a key; v0 = 1 when an entry matched, else 0): with bit 0 of +0x3E set the base object at +0x38 goes to
// 0x08AC22EC(base, 0) and the answer is 0. Otherwise the count at +0x3C (halfword) bounds a search over the 0x2C-byte entries at the base: the
// first entry's key is at base + 8, entry i's at base + 0x2C * i + 8; a match calls 0x08AC22EC(entry, 0) and answers 1.
GT_FUNCTION(0x08AC1AB4u, Class_08CD6530_dispatch_entry_by_key, Word, (Game &game, Ptr<Object_0887D38C> object, u32 key)) {
    GT_FRAME(0x10u);
    if ((object->is_enabled & 0x1u) != 0u) {
        func_08AC22EC(game, object->entry_table, 0u);
        return 0u;
    }
    const u32 count = object->entry_count;
    if (count == 0u) {
        return 0u;
    }
    const Ptr<Object_08AC2204> base = object->entry_table;
    if (base->entries[0u] == key) {
        func_08AC22EC(game, base, 0u);
        return 0x1u;
    }
    for (u32 index = 0x1u; index < count; ++index) {
        const Ptr<Object_08AC2204> entry = base + 0x2Cu * index;
        if (entry->entries[0u] == key) {
            func_08AC22EC(game, entry, 0u);
            return 0x1u;
        }
    }
    return 0u;
}

GT_FUNCTION(0x08AC1B48u, Class_08CD6530_rebuild_deduplicated_target_entries, Void, (Game &game, Ptr<Object_0887D38C> object, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x40u);
    const u32 begin_at = frame.at(4u);  // the local vector: begin, end, capacity
    const u32 end_at = frame.at(8u);
    const u32 capacity_at = frame.at(0xCu);
    GT_LOCAL(Object_08C3C898_2, triple, 0x10u);  // {word, word, record address}

    // `ins v0, flag_word, 16, 1`: bit 16 of the word at +0x3C takes the flag's low bit
    const u32 flags = (word(game, object + 0x3Cu) & ~0x10000u) | ((flag & 1u) << 16);
    put(game, object + 0x3Cu, flags);
    if (((flags >> 16) & 1u) != 0u) {
        const Ptr<Object_08AC22F4_1> record = object->record_table + *object->slot_index;
        read_target_records(game, object, begin_at, pointer_cast<Object_08AC1934_2>(record));
        object->entry_table = address_of(object->f4);
        func_08AC2204(game, address_of(object->f4), object->record_table);
        func_08AC220C(game, object->entry_table, word(game, begin_at));
        func_08AC2214(game, object->entry_table, word(game, end_at));
        set_value_and_dispatch_entries(game, object->entry_table, record);
        object->entry_count = 1u;
        return;
    }

    put(game, begin_at, 0u);
    put(game, end_at, 0u);
    put(game, capacity_at, 0u);
    for (u32 index = 0u;; ++index) {
        const Ptr<Object_08AC1E18_1> blob = object->record_table;
        if (index >= blob->entry_count) break;
        const u32 record = blob + object->slot_index[index];
        read_target_records(game, object, pointer_cast<Object_08AC1934_1>(&triple), record);
        const Ptr<Object_08C3C7F0> end = word(game, end_at);
        bool duplicate = false;
        for (u32 at = word(game, begin_at); at != end; at += 0xCu) {
            if (libc_strcasecmp(game, word(game, at), triple.first_string) != 0u) continue;
            if (libc_strcasecmp(game, word(game, at + 4u), triple.second_string) == 0u) {
                duplicate = true;
                break;
            }
        }
        if (duplicate) continue;
        triple.record = record;
        if (end != word(game, capacity_at)) {
            if (end != 0u) {
                end->records[0u].f4 = triple.second_string;
                end->records[0u].f0 = triple.first_string;
                end->records[0u].f8 = triple.record;
            }
            put(game, end_at, word(game, end_at) + 0xCu);
        } else {
            insert_record_at_2(game, begin_at, end, &triple);
        }
    }

    // the number of triples: (end - begin) / 12 through the inverse multiplier, kept in 16 bits
    const u32 span = static_cast<u32>(static_cast<s32>(word(game, end_at) - word(game, begin_at)) >> 2);
    const u32 count = (span * 0xAAAAAAABu) & 0xFFFFu;
    object->entry_count = count;
      // v0 when no entry exists: the multiplier
    if (count != 0u) {
        const Ptr<Object_08AC1B48_storage> storage = static_cast<u32>(operator_new_array(game, count * 0x2Cu + 4u));
        storage->count = count;
        const Ptr<Object_08AC2204> entries = address_of(storage->entries);
        for (u32 at = 0u; at < count; ++at) reset_to_empty(game, entries + 0x2Cu * at);
        object->entry_table = entries;
        u32 entry_offset = 0u;
        u32 triple_offset = 0u;
        u32 done = 0u;
        const u32 stored = object->entry_count;
        if (stored != 0u) {
            do {
                ++done;
                func_08AC2204(game, object->entry_table + entry_offset, object->record_table);
                func_08AC220C(game, object->entry_table + entry_offset, word(game, word(game, begin_at) + triple_offset));
                func_08AC2214(game, object->entry_table + entry_offset, word(game, word(game, begin_at) + triple_offset + 4u));
                set_value_and_dispatch_entries(game, object->entry_table + entry_offset, word(game, word(game, begin_at) + triple_offset + 8u));
                triple_offset += 0xCu;
                entry_offset += 0x2Cu;
            } while (done < u32(object->entry_count));
        }
          // the loop's last sltu
    }
    func_08C3C840(game, word(game, begin_at), word(game, end_at));
    // 0x08C3C840 never writes v0: the value set above stays when there is no storage to free
    if (word(game, begin_at) != 0u) gt_libc_free(game, word(game, begin_at));
}

// 0x08AC1E18 (a0 = this, a1 = source): constructor. Source word +0 must be 0x45565346 and its halfword +8 0xFFFE; then
// this+0x34 = source + the word at source+0xC, else this+0x34 / +0x30 = 0. v0 follows the path (magic, 0xFFFE, or the address).
GT_FUNCTION(0x08AC1E18u, Class_08CD6530_construct, Word, (Game &game, Ptr<Object_0887D38C> self, Ptr<Object_08AC1E18_1> source)) {
    GT_FRAME(0x10u);
    self->method_table = pointer_cast<Object_08C3C850_vtable>(methods_08CD6530);
    reset_to_empty(game, address_of(self->f4));
    self->entry_count = 0u;
    u32 flags = word(game, self + 0x3Cu);
    self->record_table = source;
    flags &= ~(1u << 16);
    put(game, self + 0x3Cu, flags);
    self->entry_table = 0u;
    self->accumulator = 0u;
    if (source->magic != 0x45565346u) {
        self->slot_index = 0u;
        self->record_table = 0u;
        return 0x45565346u;
    }
    u32 result = 0xFFFEu;
    if (source->f8 == 0xFFFEu) {
        const u32 offset = source->entries_offset;
        result = source + offset;
        self->slot_index = source + offset;
    } else {
        self->slot_index = 0u;
        self->record_table = 0u;
    }
    return result;
}

// 0x08AC20A4: sets self's word to 0x08CD6530. When the list at self + 0x38 is non-empty and self's flag (halfword +0x3E, bit 0) is clear,
// it walks the elements from the last one (array + 44 * count, the count at array - 4) down to the first: each element's object
// (the word at the element) gets its first function called with the element's address. Then 0x08B61FC0(last - 4) releases the
// array and the list word is cleared. With the flag set only the list word is cleared. Last: halfword self + 0x3C = 0,
// 0x08AC2680(self + 4), and self's word = 0x08CD6578.
GT_FUNCTION(0x08AC20A4u, Class_08CD6530_destroy, Word, (Game &game, Ptr<Object_0887D38C> object)) {
    GT_FRAME(0x10u);
    object->method_table = pointer_cast<Object_08C3C850_vtable>(methods_08CD6530);
    const Ptr<Object_08AC2204> begin = object->entry_table;
    if (begin != 0u) {
        if ((object->is_enabled & 1u) != 0u) {
            object->entry_table = 0u;
        } else {
            // 44-byte elements, destroyed from the last to the first until the object's end pointer (+0x38) reaches the element.
            const Ptr<Object_08AC2204> end = begin + word(game, begin - 4u) * 44u;
            Ptr<Object_08AC2204> released = end;
            if (begin != end) {
                u32 element = end - 44u;
                do {
                    released = element;
                    call_address(game, word(game, Ptr<Object_08AC2204>(element)->f0), {element});
                    if (object->entry_table == element) break;
                    element -= 44u;
                } while (true);
            }
            operator_delete_array(game, released - 4u);
            object->entry_table = 0u;
        }
    }
    object->entry_count = 0u;
    func_08AC2680(game, address_of(object->f4.f0));
    object->method_table = pointer_cast<Object_08C3C850_vtable>(methods_08CD6578);
    return methods_08CD6578;
}

GT_FUNCTION(0x08AC21F4u, func_08AC21F4, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6628;
    operator_delete(game, self);
}

GT_FUNCTION(0x08AC2204u, func_08AC2204, Void, (Game &game, Ptr<Object_08AC2204> self, Ptr<Object_08AC1E18_1> value)) {
    self->f4 = value;
}

GT_FUNCTION(0x08AC220Cu, func_08AC220C, Void, (Game &game, Ptr<Object_08AC2204> self, u32 value)) {
    self->f18 = value;
}

GT_FUNCTION(0x08AC2214u, func_08AC2214, Void, (Game &game, Ptr<Object_08AC2204> self, u32 value)) {
    self->f1C = value;
}

GT_FUNCTION(0x08AC221Cu, func_08AC221C, Word, (Game &game, Ptr<Object_08AC2204> self, u32 a1)) {
    self->f28 = (a1 - 1u);
    self->f10 = 0u;
    self->f24 = a1;
    return a1 - 1u;
}

GT_FUNCTION(0x08AC2230u, func_08AC2230, Word, (Game &game, Ptr<Object_08AC2230> self)) {
    return (self->flags >> 1) & 1u;
}

// 0x08AC223C (a0 = an object): when the flags word at +0x20 is clear, a child at +8 and a list at +0xC are set, sets bit 0 of the flags and
// walks the list: its base at +0 and count at +2 (halfwords) give the first entry at list + base. Per entry, 0x08AC26A4 runs on the entry
// (temporary at frame + 0), the child's vtable slot +0x18 on the child, and 0x08AC26B4 on the temporary; the next entry is the byte at +6 further on.
GT_FUNCTION(0x08AC223Cu, dispatch_list_entries_once, Word, (Game &game, Ptr<Object_08AC2204> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08AC26A4, local_0, 0u);
    const u32 flags = object->flags;
    Ptr<Object_08AC14E8_1> result = flags & 1u;
    if ((flags & 1u) == 0u) {
        const Ptr<Object_08AC14E8_1> child = object->entries[0u];
        result = child;
        if (child != 0u) {
            const Ptr<Object_08AC22F4_1> list = object->entries[1u];
            result = flags | 1u;
            if (list != 0u) {
                object->flags = flags | 1u;
                const Ptr<Object_08AC14E8_1> base = static_cast<u32>(list->f0);
                const u32 count = static_cast<u32>(list->count);
                result = base;
                if (static_cast<s32>(count) > 0) {
                    u32 entry = list + base;
                    u32 index = 0u;
                    Ptr<Object_08AC22F4_1> current = list;
                    bool more = true;
                    do {
                        func_08AC26A4(game, &local_0, entry);
                        const Ptr<Object_08AC14E8_1> target = object->entries[0u];
                        const u32 method = target->method_table->f18;
                        index += 1u;
                        call_pointer(game, method, {target, address_of(local_0)});
                        func_08AC26B4(game);
                        const u32 stride = static_cast<u32>(u8_at(game, entry + 6u));
                        current = object->entries[1u];
                        const u32 limit = static_cast<u32>(current->count);
                        more = static_cast<s32>(index) < static_cast<s32>(limit);
                        entry += stride;
                    } while (more);
                    return 0u;
                }
            }
        }
    }
    return result;
}

GT_FUNCTION(0x08AC242Cu, func_08AC242C, Word, (Game &game, Ptr<Object_08AC242C> self)) {
    return self->f18;
}

GT_FUNCTION(0x08AC2434u, func_08AC2434, Word, (Game &game, Ptr<Object_08AC2434> self)) {
    return self->f1C;
}

// 16.16 fixed-point distance from index (integer) to the field at +0x24.
GT_FUNCTION(0x08AC243Cu, Class_08CD65F0_get_offset_from_index, Float, (Game &game, Ptr<Object_08AC243C> self, u32 index)) {
    const u32 difference = self->base_offset - (index << 16u);
    return hot::psp_mul(static_cast<float>(static_cast<s32>(difference)), std::bit_cast<float>(0x37800000u));
}

// Seeks: recomputes the position at +0x24 from the new 16.16 index.
GT_FUNCTION(0x08AC24A4u, Class_08CD65F0_seek_to_index, Word, (Game &game, Ptr<Object_08AC24A4> self, u32 target_index)) {
    const u32 index = target_index << 16;
    GT_FRAME(0x10u);
    const u32 stream = self->stream;
    const u32 position = self->position;
    const u32 current = func_08AC26BC(game, stream);
    const u32 offset = (current + 1u) << 16;
    self->f28 = index - 1u;
    self->position = position - offset + index;
    self->f10 = 0u;
    return offset;
}

// Continues with the member at +0x14 only for a negative third argument.
GT_FUNCTION(0x08AC2508u, func_08AC2508, Void, (Game &game, Ptr<Object_08AC2508> self, u32, u32 mode)) {
    if (static_cast<s32>(mode) >= 0) return;
    func_08AC26BC(game, self->f14);
}

// Clears bit 1 of the flags at +0x20 and goes on in 08AC221C.
GT_FUNCTION(0x08AC2540u, func_08AC2540, Word, (Game &game, Ptr<Object_08AC2204> self)) {
    const u32 flags = self->flags & ~0x2u;
    self->flags = flags;
    return func_08AC221C(game, self, 0u);
}

GT_FUNCTION(0x08AC2554u, Class_08CD65F0_handle_message, Word, (Game &game, Ptr<Object_08AC2554> self, u32 message)) {
    // Dispatches the message a1 by its four-letter kind; 1 when handled.
    GT_FRAME(0x20u);
    const u32 kind = func_08AC2690(game, message);
    u32 handled = 0u;
    if (kind == 0x45584954u) {
        call_pointer(game, self->f0->f24, {self, kind});
        handled = 1u;
    } else if (kind == 0x4A4D5046u) {
        GT_LOCAL(Object_08AC28B8, local, 0u);
        lookup_variable_stride_entry(game, address_of(local), message, 0u);
        const u32 argument_value = func_08AC28B8(game, &local);
        func_08AC26DC(game);
        call_pointer(game, self->f0->f18, {self, argument_value});
        handled = 1u;
    }
    return handled;
}

// reset_to_empty with other constants:
GT_FUNCTION(0x08AC2608u, reset_to_empty_alt, Word, (Game &game, Ptr<Object_08AC2608> self)) {
    const u32 result = self->f20 & ~3u;
    const u32 value = methods_08CD65F0;
    self->f20 = result;
    self->f0 = value;
    for (u32 offset = 8u; offset < 0x20u; offset += 4u) put(game, self + offset, 0u);
    return result;
}

GT_FUNCTION(0x08AC263Cu, reset_to_empty, Void, (Game &game, Ptr<Object_08AC2204> self)) {
    const u32 answer = self->flags & ~3u;
    const u32 value = methods_08CD65F0;
    self->flags = answer;
    self->f0 = value;
    for (u32 offset = 8u; offset < 0x20u; offset += 4u) put(game, self + offset, 0u);
}

GT_FUNCTION(0x08AC2670u, func_08AC2670, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6628;
    return methods_08CD6628;
}

GT_FUNCTION(0x08AC2680u, func_08AC2680, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6628;
    return methods_08CD6628;
}

GT_FUNCTION(0x08AC2690u, func_08AC2690, Word, (Game &game, Ptr<Object_08AC2690> self)) {
    return self->f0->f0;
}

GT_FUNCTION(0x08AC269Cu, func_08AC269C, Void, (Game &game, Ptr<Object_08AC269C> self, u32 value)) {
    self->f0 = value;
}

GT_FUNCTION(0x08AC26A4u, func_08AC26A4, Void, (Game &game, Ptr<Object_08AC26A4> self, u32 value)) {
    self->f0 = value;
}

GT_FUNCTION(0x08AC26ACu, func_08AC26AC, Void, (Game &)) {
}

GT_FUNCTION(0x08AC26B4u, func_08AC26B4, Void, (Game &)) {
}

GT_FUNCTION(0x08AC26BCu, func_08AC26BC, Word, (Game &game, Ptr<Object_08AC26BC> self)) {
    const Ptr<Object_08AC26BC_kept_v1> inner = self->inner_object;
    return inner->f4;
}

GT_FUNCTION(0x08AC26C8u, func_08AC26C8, Word, (Game &game, Ptr<Object_08AC26C8> self)) {
    const Ptr<Object_08AC26C8_kept_v1> inner = self->inner_object;
    return inner->f7;
}

GT_FUNCTION(0x08AC26D4u, func_08AC26D4, Void, (Game &game, Ptr<Object_08AC26D4> self, u32 value)) {
    self->f0 = value;
}

GT_FUNCTION(0x08AC26DCu, func_08AC26DC, Void, (Game &)) {
}

// Walks the arguments: cursor = word(object) + 8, then a2 times cursor += byte at cursor+2; call 0x08AC26D4 (this, cursor); v0 = this.
GT_FUNCTION(0x08AC26E4u, get_entry_at_index, Word, (Game &game, u32 self, Ptr<Object_08AC26E4_1> object, s32 count)) {
    GT_FRAME(0x10u);
    u32 cursor = object->f0 + 0x8u;
    for (s32 i = 0; i < count; ++i) cursor += u8_at(game, cursor + 0x2u);
    func_08AC26D4(game, self, cursor);
    return self;
}

GT_FUNCTION(0x08AC27D8u, has_entry_with_key, Word, (Game &game, Ptr<Object_08AC27D8> p, u32 type)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AC27D8_obj> obj = p->f0;
    const s32 count = static_cast<s32>(func_08AC26C8(game, pointer_cast<Object_08AC26C8>(p)));
    if (count <= 0) {
        return 0u;
    }
    if (obj->type == type) {
        return 1u;
    }
    Ptr<u8> cursor = address_of(obj->type);
    s32 n = 0;
    for (;;) {
        const u32 step = cursor[2u];
        ++n;
        cursor += step;
        if (n == count) {
            return 0u;
        }
        if (*cursor == type) {
            return 1u;
        }
    }
}

GT_FUNCTION(0x08AC2854u, func_08AC2854, Void, (Game &game, Ptr<Object_08AC2854> self, u32 value)) {
    self->f0 = value;
}

GT_FUNCTION(0x08AC285Cu, func_08AC285C, Void, (Game &)) {
}

GT_FUNCTION(0x08AC2864u, func_08AC2864, Word, (Game &game, Ptr<Object_08AC2864> self)) {
    const Ptr<u8> object = self->f0;
    return object == 0u ? 0xFFFFFFFFu : u32(*object);
}

GT_FUNCTION(0x08AC287Cu, func_08AC287C, Word, (Game &game, Ptr<Object_08AC287C> owner)) {
    const Ptr<Object_08AC287C_object> object = owner->f0;
    return object == 0u ? 0xFFFFFFFFu : u32(object->f1);
}

GT_FUNCTION(0x08AC28B8u, func_08AC28B8, Word, (Game &game, Ptr<Object_08AC28B8> self)) {
    const Ptr<Object_08AC28B8_object> object = self->f0;
    return object == 0u ? 0u : static_cast<u32>(static_cast<s32>(static_cast<s16>(object->f4)));
}

GT_FUNCTION(0x08AC28D0u, func_08AC28D0, Word, (Game &game, Ptr<Object_08AC28D0> self)) {
    const Ptr<Object_08AC28D0_object> object = self->f0;
    return object == 0u ? 0u : u32(object->f4);
}

GT_FUNCTION(0x08AC2900u, func_08AC2900, Word, (Game &game, Ptr<Object_08AC2900> self)) {
    const u32 object = self->f0;
    return object != 0u ? object + 4u : 0u;
}

GT_FUNCTION(0x08AC2A8Cu, read_kind_four_or_default, Void, (Game &game, u32 self, Ptr<Object_08AC2A8C_1> out, u32 value)) {
    GT_FRAME(0x10u);
    out->f0 = value;
    if (func_08AC287C(game, self) == 4u) {
        out->f0 = func_08AC2900(game, self);
    }
}

// func_08AC2B20 with other constants:
GT_FUNCTION(0x08AC2AE4u, func_08AC2AE4, Void, (Game &game, u32, u32 value, u32 companion_value)) {
    g_08CFFCA0 = value;
    g_global_object_companion = companion_value;
}

GT_FUNCTION(0x08AC2AF8u, func_08AC2AF8, Void, (Game &game, u32, u32 value, u32 companion_value)) {
    g_08CFFCA0 = value;
    g_global_object_companion = companion_value;
}

GT_FUNCTION(0x08AC2B0Cu, func_08AC2B0C, Void, (Game &game, u32, u32 value, u32 companion_value)) {
    g_08CFFCA0 = value;
    g_global_object_companion = companion_value;
}

// func_08AC2B20(_, a, b): the globals 0x08CFFCA0 = a, 0x08CFFCA4 = b.
GT_FUNCTION(0x08AC2B20u, func_08AC2B20, Void, (Game &game, u32, u32 value, u32 data_08CDC5AC)) {
    g_08CFFCA0 = value;
    g_global_object_companion = data_08CDC5AC;
}

// func_088C97C4 with other constants:
GT_FUNCTION(0x08AC2B34u, func_08AC2B34, Void, (Game &game, u32, u32 value)) {
    g_08CFFCA0 = value;
}

GT_FUNCTION(0x08AC2B40u, func_08AC2B40, Void, (Game &game, u32, u32 value)) {
    g_08CFFCA0 = value;
}

GT_FUNCTION(0x08AC2B4Cu, func_08AC2B4C, Void, (Game &game, u32, u32 value)) {
    g_08CFFCA0 = value;
}

GT_FUNCTION(0x08AC2B58u, func_08AC2B58, Void, (Game &game, u32, u32 value)) {
    g_08CFFCA0 = value;
}

// Puts `first` and `second` in the object and keeps the object in a global.
GT_FUNCTION(0x08AC2B64u, func_08AC2B64, Void, (Game &game, Ptr<Object_08AC2B64> object, u32 first, u32 second)) {
    object->f0 = first;
    object->f4 = second;
    g_08CFFCA8 = object;
}

GT_FUNCTION(0x08AC2B78u, func_08AC2B78, Void, (Game &game, u32, u32 value)) {
    g_global_object_companion = value;
}

GT_FUNCTION(0x08AC2B84u, func_08AC2B84, Void, (Game &game, u32, u32 value)) {
    g_global_object_companion = value;
}

// Byte +0x5C of the global object, 0 without one.
GT_FUNCTION(0x08AC2B90u, get_global_object_byte, Word, (Game &game)) {
    const Ptr<Object_08AC2B90_object> object = g_08CFFCA0;
    u32 value = 0u;
    if (object != 0u) value = object->f5C;
    return value;
}

// call_global_virtual_query() -> the virtual +0x60 of the global object 0x08CFFCA0 points to (tail call), 0 without one.
GT_FUNCTION(0x08AC2C50u, call_global_virtual_query, Word, (Game &game)) {
    const u32 object = g_08CFFCA0;
    low_word_before(game, object);
    if (object == 0u) return object;
    return call_slot(game, object, 96u, {object}).v0;
}

// Puts `first` and `second` in the object and keeps the object in a global.
GT_FUNCTION(0x08AC2C78u, func_08AC2C78, Void, (Game &game, Ptr<Object_08AC2C78> object, u32 first, u32 second)) {
    object->f0 = first;
    object->f4 = second;
    g_08CFFCA8 = object;
}

// 0x08AC1060 with 0 as its last argument.
GT_FUNCTION(0x08AC2C8Cu, func_08AC2C8C, Word, (Game &game, Ptr<Object_08AC0248_1> object, u32 first, u32 second, Ptr<Object_08AC0880_2> third)) {
    return func_08AC1060(game, object, first, second, third, 0u);
}

GT_FUNCTION(0x08AC2D00u, func_08AC2D00, Word, (Game &game, u32 holder)) {
    return close_directory_handle(game, holder);
}

GT_FUNCTION(0x08AC2D08u, func_08AC2D08, Void, (Game &game, u32 holder)) {
    close_directory_handle(game, holder);
}

// 0x08AC2D10 (a0 = a block): when the word at +0 is negative 0x08AC2CDC(object) runs first; platform::dopen(object + 0xC) is
// stored at +0 and at +8 (always), and a negative answer also gets +4 = -1, byte +0xC = 0 and returns 0, else 1.
GT_FUNCTION(0x08AC2D10u, open_directory, Word, (Game &game, Ptr<Object_08AC2D10> self)) {
    GT_FRAME(0x10u);
    if (static_cast<s32>(self->stream) >= 0) close_directory_handle(game, pointer_cast<Object_08AC2CDC>(self));
    const s32 result = platform::dopen(game, self + 0x0Cu);
    self->stream = result;
    self->cursor = 0u;
    u32 flag = 1u;
    if (result < 0) {
        self->entry_count = 0xFFFFFFFFu;
        flag = 0u;
        self->fC = 0u;
    }
    return flag;
}

// The word at +4 of the object. When it is negative, 0x08AC2D6C(self) decides: non-zero gives the word at +4 again, zero gives -1.
GT_FUNCTION(0x08AC2DECu, get_directory_entry_count, Word, (Game &game, Ptr<Object_08AC2D10> self)) {
    GT_FRAME(0x10u);
    u32 value = self->entry_count;
    if (static_cast<s32>(value) < 0) {
        const u32 answer = count_directory_entries(game, self);
        value = 0xFFFFFFFFu;
        if (answer != 0u) value = self->entry_count;
    }
    return value;
}

// 0x08AC2E2C: base constructor, the sub-object at +0x18C reset, two flag bytes cleared and two 0x80-byte buffers at
// +0x1B6 / +0x236 zeroed (the second one in the tail call).
GT_FUNCTION(0x08AC2E2Cu, construct_base_with_mutex_buffers, Word, (Game &game, Ptr<Object_08AC2CB8> self)) {
    GT_FRAME(0x10u);
    reset_header_and_clear_body_alt(game, self);
    LightMutex_create(game, address_of(self->light_mutex));
    put8(game, self + 0x1B4u, 0u);
    put8(game, self + 0x1B5u, 0u);
    gt_libc_memset(game, self + 0x1B6u, 0u, 0x80u);
    frame.close();
    return gt_libc_memset(game, self + 0x236u, 0u, 0x80u);
}

// initialize_embedded_mutex_buffers(this): reset_header_and_clear_body_alt(this), LightMutex_create(this + 0x18C), bytes +0x1B4 / +0x1B5 = 0, and 128 bytes
// cleared at +0x1B6 and at +0x236 (gt_libc_memset).
GT_FUNCTION(0x08AC2E7Cu, initialize_embedded_mutex_buffers, Void, (Game &game, Ptr<Object_08AC2CB8> self)) {
    {
        GT_FRAME(0x10u);
        (void)reset_header_and_clear_body_alt(game, self);
        (void)LightMutex_create(game, address_of(self->light_mutex));
        put8(game, self + 436u, 0u);
        put8(game, self + 437u, 0u);
        (void)gt_libc_memset(game, self + 438u, 0u, 128u);
    }
    gt_libc_memset(game, self + 566u, 0u, 128u);
}

// func_08AC2EDC with other constants:
GT_FUNCTION(0x08AC2ECCu, func_08AC2ECC, Void, (Game &game, Ptr<Object_08AC2ECC> self)) {
    self->f8 = 0u;
    self->f0 = 0u;
    self->f4 = 0u;
}

GT_FUNCTION(0x08AC2EDCu, func_08AC2EDC, Void, (Game &game, Ptr<Object_08AC2EDC> self)) {
    self->f8 = 0u;
    self->f0 = 0u;
    self->f4 = 0u;
}

GT_FUNCTION(0x08AC2F4Cu, func_08AC2F4C, Word, (Game &game, Ptr<Object_08AC2EEC> self)) {
    return stop_and_release_handle(game, self);
}

GT_FUNCTION(0x08AC2F54u, func_08AC2F54, Word, (Game &game, Ptr<Object_08AC2EEC> self)) {
    return stop_and_release_handle(game, self);
}

// 0x08AC2FE0: the byte the virtual at +0x40 of word(a0) leaves in the frame: it is called with word(a0+4), sp, 0 and 0
// (v0 is 0 when word(a0+4) is zero).
GT_FUNCTION(0x08AC2FE0u, get_handle_status_byte, Word, (Game &game, Ptr<Object_08AC2FE0> self)) {
    GT_FRAME(0x20u);
    const u32 argument_value = self->f4;
    const u32 result = frame.at(0u);
    u32 value = 0u;
    if (argument_value != 0u) {
        const Ptr<Object_08AC2FE0_object> object = self->f0;
        put8(game, result, 0u);
        call_pointer(game, object->method_table->f40, {object, argument_value, result, 0u, 0u});
        value = u8_at(game, result);
    }
    return value;
}

GT_FUNCTION(0x08AC30A4u, func_08AC30A4, Word, (Game &game, u32 self)) {
    return initialize_record_3(game, self);
}

GT_FUNCTION(0x08AC30ACu, func_08AC30AC, Word, (Game &game, u32 self)) {
    return initialize_record_3(game, self);
}

// 0x08AC30B4 (a0 = the queue object): a queue of 64 u16 values at +0xD2C with its head at +0xCA0 and its length at
// +0xCA4, fed from the session value at +0xC9C. The length first drops to half the session value when that is smaller
// (the asm stores it back unconditionally), then 0x08B1EFBC(self + 0x14, 0.0f, (float)session) — the random state's
// fraction times the session value — is drawn and truncated, and redrawn until the ring's `length` entries starting at
// (head - length) & 0x3F do not already hold it. The value is appended at the head, length and head advance, and
// v0 = the value (v1 = the new length, as the asm leaves it).
GT_FUNCTION(0x08AC30B4u, draw_unrepeated_random_value, Word, (Game &game, Ptr<Object_08AC30B4> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08B1EDE8> state = address_of(self->random_state);
    const s32 session = static_cast<s32>(self->session_id);
    const u32 half = static_cast<u32>(session >> 1);
    u32 count = self->count;
    if (static_cast<s32>(half) < static_cast<s32>(count)) count = half;
    self->count = count;
    const u32 start = (self->start_index - count) & 0x3Fu;
    s32 value;
    for (;;) {
        const float drawn = get_random_float_in_range_2(game, state, 0.0f, static_cast<float>(session));
        value = gt::trunc_word(std::trunc(drawn));
        bool held = false;
        if (static_cast<s32>(count) > 0) {
            for (u32 offset = 0u; offset != count; ++offset) {
                const u32 entry = self->entries[(start + offset) & 0x3Fu];
                if (entry == static_cast<u32>(value)) {
                    held = true;
                    break;
                }
            }
        }
        if (!held) break;
    }
    const u32 head = self->start_index;
    self->count = count + 1u;
    self->entries[head & 0x3Fu] = static_cast<u16>(value);
    self->start_index = (head + 1u) & 0x3Fu;
    return static_cast<u32>(value);
}

// Releases the object at +0 when the flag byte at +4 says there is one (marking +5, clearing +4 and +0); answers 1.
GT_FUNCTION(0x08AC322Cu, release_flagged_member_object, Word, (Game &game, Ptr<Object_08AC322C> self)) {
    {
        GT_FRAME(0x10u);
        if (self->is_flagged != 0u) {
            const u32 object = self->f0;
             // the byte stored at +5
            self->is_released = 1u;
            self->is_flagged = 0u;
            destroy_and_delete_global_thread(game, object);
            self->f0 = 0u;
        }
        return 1u;
    }
}

GT_FUNCTION(0x08AC3270u, func_08AC3270, Word, (Game &game, Ptr<Object_08AC3270> self, u32 value)) {
    self->f8 = value;
    return 1u;
}

GT_FUNCTION(0x08AC3280u, func_08AC3280, Void, (Game &game, Ptr<Object_08AC3280> self, float value)) {
    self->fC = bits_of(value);
}

GT_FUNCTION(0x08AC328Cu, func_08AC328C, Void, (Game &game, Ptr<Object_08AC328C> self, float value)) {
    self->f10 = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08AC3294u, func_08AC3294, Void, (Game &game, Ptr<Object_08AC3294> self, u32 value)) {
    self->fCA8 = value;
}

GT_FUNCTION(0x08AC329Cu, func_08AC329C, Word, (Game &)) {
    return 280u;
}

GT_FUNCTION(0x08AC32A4u, func_08AC32A4, Word, (Game &game)) {
    return g_singleton_holder->f0;
}

GT_FUNCTION(0x08AC32B0u, func_08AC32B0, Void, (Game &game, Ptr<Object_08AC32B0> self, u32 a1)) {
    func_08AC3294(game, self->f0, a1 & 255u);
}

GT_FUNCTION(0x08AC32BCu, func_08AC32BC, Word, (Game &)) {
    return 0u;
}

// 0x08AC3308: 0x08AC31B4(word(a0)).
GT_FUNCTION(0x08AC3308u, ensure_member_thread_started, Word, (Game &game, Ptr<Object_08AC3308> self)) {
    GT_FRAME(0x10u);
    return ensure_thread_started(game, self->thread);
}

GT_FUNCTION(0x08AC3324u, release_member_object, Word, (Game &game, Ptr<Object_08AC3324> self)) {
    const Ptr<Object_08AC322C> object = self->f0;
    GT_FRAME(0x10u);
    return release_flagged_member_object(game, object);
}

// 0x08C76328 (a0 = base, a1 = from, a2 = to, a3 = object): a3 = *a3, t0 = word(a3 - 0xC),
// a2 = a2 - a1 and a1 = a1 - *a0 (the subtraction sits in the `j`'s delay slot), then 0x08C75FF8.
// 0x08869CCC (a0 = holder, a1 = value): store a1 at +0 of the object the word at a0+4 points to, then
// 0x0886C12C(object + 0x4238, 0, the stored word); v0 = that object.
// 0x08869CE8: the same with the store and the value at +4 of that object and a1 = 1.
// 0x088A258C (a0 = table holder, a1 = index, a2 = value): a0 = word(a0+4) + index * 124 (the
// `sll 7` minus `sll 2`), a1 = value, then 0x088A2544.
// 0x08AC3340: the object held by the global 0x08CFFCB0; zero answers v0 = 0 and returns, otherwise
// the global is cleared in the `j`'s delay slot and the object goes to 0x08AC3324.
GT_FUNCTION(0x08AC3340u, release_global_member_object, Void, (Game &game)) {
    const Ptr<Object_08AC3340_global> global = &g_singleton_holder;
    const u32 object = global->f0;
    if (object == 0u) return;
    global->f0 = 0u;
    release_member_object(game, object);
}

GT_FUNCTION(0x08AC3360u, get_flag_from_held_object, Word, (Game &game, Ptr<Object_08AC3360> found, u32 value)) {
    const Ptr<Object_08AC3270> object = found->f0;
    GT_FRAME(0x10u);
    return func_08AC3270(game, object, value);
}

GT_FUNCTION(0x08AC337Cu, func_08AC337C, Void, (Game &game, Ptr<Object_08AC337C> self, float value)) {
    func_08AC3280(game, self->f0, value);
}

// Calls on *this: copy_held_block_if_fits -> copy_block_if_fits, get_flag_from_held_object -> func_08AC3270, invoke_object_callback ->
// invoke_stored_callback.
GT_FUNCTION(0x08AC3554u, copy_held_block_if_fits, Word, (Game &game, Ptr<Object_08AC3554> owner, Ptr<Object_08AC3490_1> destination, u32 third)) {
    const Ptr<Object_08AC3490> base = owner->base;
    GT_FRAME(0x10u);
    return copy_block_if_fits(game, base, destination, third);
}

// ---- One-offs --------------------------------------------------------------------------------------------------------
// 0x08AC36E0 (a0 = object, a1 = a name): when the object's handle word is not negative it is torn down (0x08AC2CDC);
// with a non-empty name the object's +0xC area is filled (0x08B0EB48, 0x180 bytes) and the open result stored: +4 = -1,
// +8 = 0, +0 = handle, byte +0xC cleared when the handle is negative. v0 = 1 when opened, 0 otherwise.
GT_FUNCTION(0x08AC36E0u, open_directory_2, Word, (Game &game, Ptr<Object_08AC2D10> self, Ptr<s8> name)) {
    GT_FRAME(0x10u);
    if (static_cast<s32>(self->stream) >= 0) close_directory_handle(game, pointer_cast<Object_08AC2CDC>(self));
    u32 opened = 0u;
    if (name != 0u && *name != 0 &&
        call_on_resolved_object(game, name, self + 0xCu, 0x180u) != 0u) {
        const s32 handle = platform::dopen(game, self + 0xCu);
        self->entry_count = 0xFFFFFFFFu;
        self->stream = handle;
        self->cursor = 0u;
        if (handle >= 0) {
            opened = 1u;
        } else {
            self->fC = 0u;
        }
    }
    return opened;
}

// ---- 0x08AC3BA8 (a0 = state object): the state-machine step. 0x08AC2EDC(sp) builds the 0x180-byte block at sp; every
// round 0x08B2DE00() reports whether to wait (0x08B2E2B8(1000000) and round again), and a nonzero byte at a0+5 ends the
// step through 0x08AC2F54(sp). Otherwise the command word at a0+8 is cleared to -1 and dispatched (0..5:
// 0 = 0x08AC2EEC(sp) + state 0; 1 = keep state 1, else state = sp+0xC, call 0x08AC391C(a0) unless state was 2, then the
// shared block; 2 = 0x08AC2F5C(sp) + state 2; 3 = 0x08AC2EEC(sp), 0x08AC391C(a0), state = sp+0xC, shared block;
// 4 = nothing; 5 = 0x08AC2F90(sp; f12 = float(a0+0x10)), state 3). The shared block: 0x08AC3A98(a0, state, 0x180) is 0
// -> state 1, else 0x08AC338C(sp, state, 0; f12 = 0, f13 = float(a0+0xC)) and state 1. Then 0x08AC2FE0(sp): when 0,
// state 1 does 0x08AC2EEC(sp), 0x08AC391C(a0) and either 0x08B2E2B8(1000000) or the shared 0x08AC3A98 / 0x08AC338C
// pair, and state 3 does 0x08AC2EEC(sp) + state 0; when not 0 and float(a0+0xC) changed, 0x08AC2FB8(sp; f12 = the new
// value). Every round ends with 0x08B2E2B8(50000).
GT_FUNCTION(0x08AC3BA8u, run_playback_command_loop, Word, (Game &game, Ptr<Object_08AC30B4> self)) {
    GT_FRAME(0x1B0u);
    const u32 local = frame.at(0u);
    func_08AC2EDC(game, local);
    float speed = self->speed;
    u32 state = 0u;
    for (;;) {
        if (self->f5 != 0u) {
            return func_08AC2F54(game, local);
        }
        if (func_08B2DE00(game) != 0u) {
            sleep_microseconds(game, 0xF4240u);
            continue;
        }
        const u32 command = self->command;
        bool rebuild = false;
        if (signed_of(command) >= 0) {
            self->command = 0xFFFFFFFFu;
            if (command < 6u) {
                switch (command) {
                case 0u:
                    stop_and_release_handle(game, local);
                    state = 0u;
                    break;
                case 1u: {
                    if (state == 1u) break;
                    const bool advance = state == 2u;
                    state = local + 0xCu;
                    if (!advance && self->fCA8 != 0u) pick_next_entry_index(game, self);
                    rebuild = true;
                    break;
                }
                case 2u:
                    mark_holder_and_call_object(game, local);
                    state = 2u;
                    break;
                case 3u:
                    stop_and_release_handle(game, local);
                    pick_next_entry_index(game, self);
                    state = local + 0xCu;
                    rebuild = true;
                    break;
                case 5u:
                    set_handle_float(game, local, self->f10);
                    state = 3u;
                    break;
                default:
                    break;
                }
            }
        }
        if (rebuild) {
            if (get_suffixed_entry_path(game, self, state, 0x180u) == 0u) {
                state = 1u;
            } else {
                dispatch_command_to_accepting_object(game, local, state, 0u, 0.0f, speed);
                state = 1u;
            }
        }
        if (get_handle_status_byte(game, local) == 0u) {
            if (state == 1u) {
                stop_and_release_handle(game, local);
                if (pick_next_entry_index(game, self) == 0u) {
                    sleep_microseconds(game, 0xF4240u);
                } else if (get_suffixed_entry_path(game, self, local + 0xCu, 0x180u) != 0u) {
                    dispatch_command_to_accepting_object(game, local, local + 0xCu, 0u, 0.0f, speed);
                }
            } else if (state == 3u) {
                stop_and_release_handle(game, local);
                state = 0u;
            }
        } else {
            const float now = self->speed;
            if (speed != now) {
                speed = self->speed;
                set_handle_speed(game, local, speed);
            }
        }
        sleep_microseconds(game, 0xC350u);
    }
}

GT_FUNCTION(0x08AC3DD4u, func_08AC3DD4, Word, (Game &game, Ptr<Object_08AC30B4> self)) {
    return run_playback_command_loop(game, self);
}

} // namespace gt::game
