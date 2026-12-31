// Functions from 0887C000 on, in address order.
#include "gt/globals/08C89.hpp"
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC0.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x0887C018u, func_0887C018, Word, (Game &game, Ptr<Object_0887BFCC> self)) {
    return clear_slots(game, self);
}

GT_FUNCTION(0x0887C020u, func_0887C020, Void, (Game &game, Ptr<Object_0887BFCC> self)) {
    clear_slots(game, self);
}

GT_FUNCTION(0x0887C028u, func_0887C028, Void, (Game &)) {
}

GT_FUNCTION(0x0887C030u, func_0887C030, Void, (Game &)) {
}

// func_088A8FD0 with other constants:
GT_FUNCTION(0x0887C038u, func_0887C038, Float, (Game &game, Ptr<float> values, u32 index)) {
    const Ptr<float> element = address_of(values[index]);
    return *element;
}

// func_0892B428 with other constants:
GT_FUNCTION(0x0887C048u, func_0887C048, Word, (Game &game, Ptr<Object_0887C048> self, u32 bit_index)) {
    const u32 mask = 1u << (bit_index & 31u);
    return (self->flags & mask) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x0887C060u, func_0887C060, Word, (Game &game, Ptr<Object_0887C060> self, u32 bit_index)) {
    const u32 mask = 1u << (bit_index & 31u);
    return (self->flags & mask) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x0887C078u, func_0887C078, Word, (Game &game, Ptr<Object_0887C078> self, u32 bit_index)) {
    const u32 mask = 1u << (bit_index & 31u);
    return (self->flags & mask) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x0887C090u, func_0887C090, Word, (Game &game, Ptr<Object_0887C090> self, u32 bit_index)) {
    const u32 mask = 1u << (bit_index & 31u);
    return (self->flags & mask) != 0u ? 1u : 0u;
}

// Advances the ring of 12-byte slots while fewer than 24 are used.
GT_FUNCTION(0x0887C2BCu, push_value_2, Word, (Game &game, Ptr<Object_0887C2BC> self, Ptr<u32> value)) {
    const s32 used = s16(self->value_count);
    u32 result = 0u;
    if (used < 0x18) {
        const u32 slot = self + static_cast<u32>(used) * 12u;
        put(game, slot + 0xCu, *value);
        result = self->value_count + 1u;
        self->value_count = static_cast<u16>(result);
    }
    return result;
}

GT_FUNCTION(0x0887C4B4u, func_0887C4B4, Void, (Game &)) {
}

GT_FUNCTION(0x0887C4BCu, func_0887C4BC, Void, (Game &)) {
}

GT_FUNCTION(0x0887C5A4u, func_0887C5A4, Word, (Game &game, Ptr<Object_0887C5A4> self)) {
    return flush_queued_entries(game, self->queue);
}

// Virtual slot +0xC of the object held by the member at +4.
GT_FUNCTION(0x0887C5ACu, Class_08CBFE88_call_held_object_virtual, Word, (Game &game, Ptr<Object_0887C4B4> self)) {
    const Ptr<Object_0887C2BC> holder = self->f4;
    const Ptr<Object_08854CAC> object = holder->owner;
    const Ptr<Object_0887C5AC_vtable> vtable = object->method_table;
    const u32 target = vtable->virtual_method;
    low_word_before(game, target);
    return call_pointer(game, target, {object}).v0;
}

GT_FUNCTION(0x0887C5D4u, func_0887C5D4, Word, (Game &game, Ptr<Object_0887C4B4> self, Ptr<u32> value)) {
    return push_value_2(game, self->f4, value);
}

GT_FUNCTION(0x0887C894u, func_0887C894, Word, (Game &game, Ptr<Object_0887C894> self, u32 mode)) {
    return func_0890E75C(game, self, mode);
}

GT_FUNCTION(0x0887C89Cu, allocate_zeroed_block, Word, (Game &game, u32 size)) {
    GT_FRAME(0x10u);
    const Ptr<u8> block = allocate_aligned_with_retry(game, 0x10u, size);
    gt_libc_memset(game, block, 0u, size);
    return block;
}

GT_FUNCTION(0x0887C8E8u, func_0887C8E8, Void, (Game &game, Ptr<Object_0887C8E8> self)) {
    gt_libc_free(game, self->block);
}

GT_FUNCTION(0x0887C900u, func_0887C900, Word, (Game &game, Ptr<Object_0887C900> self)) {
    return self->base + 1004u;
}

GT_FUNCTION(0x0887C90Cu, func_0887C90C, Void, (Game &)) {
}

GT_FUNCTION(0x0887C914u, func_0887C914, Void, (Game &)) {
}

GT_FUNCTION(0x0887C91Cu, func_0887C91C, Void, (Game &)) {
}

GT_FUNCTION(0x0887C924u, func_0887C924, Word, (Game &game, Ptr<Object_0887C924> self)) {
    return self->base + static_cast<std::uint32_t>(60);
}

GT_FUNCTION(0x0887C930u, func_0887C930, Void, (Game &)) {
}

GT_FUNCTION(0x0887C938u, func_0887C938, Void, (Game &)) {
}

GT_FUNCTION(0x0887C940u, func_0887C940, Void, (Game &)) {
}

GT_FUNCTION(0x0887C948u, func_0887C948, Void, (Game &)) {
}

GT_FUNCTION(0x0887C950u, func_0887C950, Void, (Game &)) {
}

GT_FUNCTION(0x0887C958u, func_0887C958, Void, (Game &)) {
}

GT_FUNCTION(0x0887C960u, func_0887C960, Void, (Game &)) {
}

GT_FUNCTION(0x0887C968u, func_0887C968, Void, (Game &)) {
}

GT_FUNCTION(0x0887C970u, func_0887C970, Void, (Game &)) {
}

GT_FUNCTION(0x0887C978u, func_0887C978, Void, (Game &)) {
}

GT_FUNCTION(0x0887C980u, func_0887C980, Void, (Game &)) {
}

GT_FUNCTION(0x0887C988u, func_0887C988, Void, (Game &)) {
}

GT_FUNCTION(0x0887C990u, func_0887C990, Void, (Game &)) {
}

GT_FUNCTION(0x0887C998u, func_0887C998, Void, (Game &)) {
}

GT_FUNCTION(0x0887C9A0u, func_0887C9A0, Void, (Game &)) {
}

GT_FUNCTION(0x0887C9A8u, func_0887C9A8, Void, (Game &)) {
}

GT_FUNCTION(0x0887C9B0u, func_0887C9B0, Void, (Game &)) {
}

GT_FUNCTION(0x0887C9B8u, func_0887C9B8, Void, (Game &)) {
}

GT_FUNCTION(0x0887C9C0u, func_0887C9C0, Void, (Game &)) {
}

GT_FUNCTION(0x0887C9C8u, func_0887C9C8, Void, (Game &)) {
}

// func_0887C9D0 / func_0887C9E0() -> 1.0f.
GT_FUNCTION(0x0887C9D0u, func_0887C9D0, Float, (Game &)) {
    return 1.0f;
}

GT_FUNCTION(0x0887C9E0u, func_0887C9E0, Float, (Game &)) {
    return 1.0f;
}

GT_FUNCTION(0x0887C9F0u, func_0887C9F0, Void, (Game &)) {
}

GT_FUNCTION(0x0887C9F8u, func_0887C9F8, Void, (Game &)) {
}

// Class_08CBFF08_forward_with_flag_state(this, a1): s = func_08AF293C(a1) & 0x180; func_08AF2924(a1); then the tail call func_0887C8F0(this + 4, a1, s != 0, 0). v0 / v1 / f0 are
// func_08AF2924's.
// Branches: none, the function is straight-line.
GT_FUNCTION(0x0887CA00u, Class_08CBFF08_forward_with_flag_state, Word, (Game &game, Ptr<Object_0887CA00> self, u32 other)) {
    u32 flags;
    {
        GT_FRAME(0x10u);
        flags = func_08AF293C(game, other) & 0x180u;
        func_08AF2924(game, other);
    }
    return func_0887C8F0(game, address_of(self->block), other, flags != 0u ? 1u : 0u, 0u);
}

GT_FUNCTION(0x0887CA5Cu, func_0887CA5C, Void, (Game &)) {
}

GT_FUNCTION(0x0887CA64u, func_0887CA64, Void, (Game &)) {
}

GT_FUNCTION(0x0887CA6Cu, func_0887CA6C, Word, (Game &game, Ptr<Object_0887CA6C> self)) {
    const Ptr<Object_0887CA6C_inner> inner = self->inner;
    return inner->f3F8;
}

// func_XXXXXXXX (wrap_a): see wrap_a.
GT_FUNCTION(0x0887CA78u, copy_three_words_to_member, Void, (Game &game, Ptr<Object_0887CA78> self, u32 value)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), value);
    copy_pointed_three_words(game, address_of(self->f4->f3C), frame.at(0u));
}

GT_FUNCTION(0x0887CAA0u, set_second_four_floats, Void, (Game &game, Ptr<Object_0887CAA0> self, u32 value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B9B708_1, local_0, 0u);
    local_0.f0 = value;
    copy_pointed_four_floats(game, self->base + 92u, &local_0);
}

GT_FUNCTION(0x0887CAC8u, set_third_four_words, Void, (Game &game, Ptr<Object_0887CAC8> self, u32 value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B9B73C_1, local_0, 0u);
    local_0.f0 = value;
    copy_pointed_four_words(game, self->base + 108u, &local_0);
}

GT_FUNCTION(0x0887CAF0u, set_first_four_words, Void, (Game &game, Ptr<Object_0887CAF0> self, u32 value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B9B770_1, local_0, 0u);
    local_0.f0 = value;
    copy_pointed_four_words_2(game, self->base + 76u, &local_0);
}

// Copy the three floats at source into the block at self+4 (offsets 0x3EC, 0x3F0, 0x3F4; f0 gets the third).
GT_FUNCTION(0x0887CB18u, set_block_vector_2, Void, (Game &game, Ptr<Object_0887CB18> self, Ptr<Vector3> source)) {
    const Ptr<Object_0887CB18_block> block = self->block;
    const float x = source->x;
    const float y = source->y;
    const float z = source->z;
    const Ptr<Object_0887CB18_base> base = address_of(block->base);
    base->x = bits_of(x);
    base->z = bits_of(z);
    base->y = bits_of(y);
}

GT_FUNCTION(0x0887CB3Cu, func_0887CB3C, Void, (Game &game, Ptr<Object_0887CB3C> self, u32 registered)) {
    const Ptr<Object_0887CB3C_answer> answer = self->answer;
    answer->registered = static_cast<u8>(registered);
}

GT_FUNCTION(0x0887CB48u, func_0887CB48, Void, (Game &game, Ptr<Object_0887CB48> self)) {
    gt_libc_free(game, self->allocation);
}

// Static constructor: gives six singletons their vtables and fresh locks.
GT_FUNCTION(0x0887CB50u, construct_static_singletons, Word, (Game &game, u32 construct, u32 priority)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    if (construct != 1u) {
        return 1u;
    }
    if (priority != 0xFFFFu) return 0xFFFFu;
    u32 object = func_08B9BFC0(game);
    u32 lock = func_08B9BF48(game);
    Ptr<Object_0887CB50_object>(object)->f8 = lock;
    Ptr<Object_0887CB50_object>(object)->f4 = text_08CA00C0;
    object = func_08B9ADA8(game);
    lock = func_08B9BFC0(game);
    Ptr<Object_08B9ADA8_result>(object)->f8 = lock;
    Ptr<Object_08B9ADA8_result>(object)->f4 = text_08CA00CC;
    object = func_08B9BFC0(game);
    lock = func_08B9BF48(game);
    Ptr<Object_0887CB50_object_v2>(object)->f8 = lock;
    Ptr<Object_0887CB50_object_v2>(object)->f4 = text_08CA00C0;
    object = func_08B9BED0(game);
    lock = func_08B9BFC0(game);
    Ptr<Object_0887CB50_object_v3>(object)->f8 = lock;
    Ptr<Object_0887CB50_object_v3>(object)->f4 = text_08CA00E0;
    object = func_08B9BE58(game);
    lock = func_08B9BF48(game);
    Ptr<Object_0887CB50_object_v4>(object)->f8 = lock;
    Ptr<Object_0887CB50_object_v4>(object)->f4 = text_08CA00FC;
    object = func_08B9BDE0(game);
    lock = (result = func_08B9BE58(game));
    Ptr<Object_0887CB50_object_v5>(object)->f8 = lock;
    Ptr<Object_0887CB50_object_v5>(object)->f4 = text_08CA00CC;
    return result;
}

// 0x0887CC50 (a0 = a holder whose +4 is an object): two temporaries; the first is compared/merged with the second and
// the first word of the second is returned.
GT_FUNCTION(0x0887CC50u, get_word_via_temporary_handle, Word, (Game &game, Ptr<Object_0887CC50> holder, u32, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08B18A58, first, 0u);
    const u32 second = frame.at(0xCu);
    construct_handle(game, pointer_cast<Object_08B9BD70>(&first), holder->f4);
    copy_handle_and_notify(game, second, &first);
    release_active_handle(game, &first);
    const u32 result = word(game, second);
    release_active_handle(game, second);
    return result;
}

// 0x0887CFC0 (self = holder): 0x0887CDA4 fills a 0x3FC-byte stack record and it is copied to the pointer at holder+8, sixteen
// bytes per pass plus the final three words. v0 = the third of those (the record's word at +0x3F8).
GT_FUNCTION(0x0887CFC0u, copy_default_record, Word, (Game &game, Ptr<Object_0887CFC0> self)) {
    GT_FRAME(0x410u);
    Ptr<Object_0887CFC0_out> out = self->output;
    construct_allocated_block(game, frame.at(0u));
    u32 in = frame.at(0u);
    const u32 end = frame.at(0x3F0u);
    do {
        const u32 w0 = word(game, in);
        const u32 w1 = word(game, in + 4u);
        const u32 w2 = word(game, in + 8u);
        const u32 w3 = word(game, in + 0xCu);
        in += 0x10u;
        out->f0 = w0;
        out->f4 = w1;
        out->f8 = w2;
        out->fC = w3;
        ++out;
    } while (in != end);
    const u32 tail2 = word(game, in + 8u);
    const u32 tail0 = word(game, in);
    const u32 tail1 = word(game, in + 4u);
    out->f8 = tail2;
    out->f0 = tail0;
    out->f4 = tail1;
    return tail2;
}

GT_FUNCTION(0x0887D034u, allocate_and_construct_block, Word, (Game &game, Ptr<Object_0887C8E8> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0887C894> block = allocate_zeroed_block(game, 0x3FCu);
    Ptr<Object_0887C894> result = block;
    self->block = block;
    if (block != 0u) result = construct_allocated_block(game, block);
    self->f4 = block;
    return result;
}

GT_FUNCTION(0x0887D080u, func_0887D080, Void, (Game &game, Ptr<Object_0887CA00> self)) {
    self->method_table = methods_08CBFF08;
    allocate_and_construct_block(game, address_of(self->block));
}

// func_0887D080 with other constants:
GT_FUNCTION(0x0887D094u, func_0887D094, Word, (Game &game, Ptr<Object_0887CA00> self)) {
    self->method_table = methods_08CBFF08;
    return allocate_and_construct_block(game, address_of(self->block));
}

// allocate_and_construct_block with other constants:
GT_FUNCTION(0x0887D0A8u, allocate_and_construct_block_2, Word, (Game &game, Ptr<Object_0887D0A8> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0887C894> block = allocate_zeroed_block(game, 0x3FCu);
    Ptr<Object_0887C894> result = block;
    self->f0 = block;
    if (block != 0u) result = construct_allocated_block(game, block);
    self->f4 = block;
    return result;
}

// 0x0887D0F4: constructor — a long chain of one-argument initialisers for each member, the floats written between them;
// v0 is 1.
GT_FUNCTION(0x0887D0F4u, func_0887D0F4, Word, (Game &game, Ptr<Object_0887D0F4> self)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08BA3718> at_3c = address_of(self->f3C);
    const Ptr<Object_0887D0F4_at_3dc> at_3dc = address_of(self->f3DC);
    func_08BA0210(game);
    func_08BA0140(game);
    func_08BA1C34(game);
    func_08BA2360(game);
    self->f4 = 1.0f;
    func_08BA22D4(game);
    self->f8 = 0.9f;
    func_08BA21E4(game);
    self->fC = 1000.0f;
    func_08BA20F4(game);
    self->f10 = 1.0f;
    func_08BA2004(game);
    self->f14 = 0u;
    func_08BA1F14(game);
    self->f18 = 200.0f;
    func_08BA1E24(game);
    self->f1C = 0u;
    func_08BA1BA8(game);
    func_08BA1704(game);
    func_08BA1678(game);
    self->f30 = 100.0f;
    func_08BA1588(game);
    self->f34 = 1000.0f;
    func_08BA1498(game);
    self->f38 = 0u;
    func_08BA1AB8(game);
    construct_records_and_static_entry(game, at_3c);
    func_08B9FE44(game);
    func_08BA1964(game);
    func_08B9FC30(game);
    self->f3F4 = 0.0f;
    self->f3F0 = 0.0f;
    self->f3EC = 0.0f;
    func_08B9FB40(game);
    init_static_object_once_3(game);
    self->f3EC = 0.0f;
    self->f3F0 = 0.0f;
    self->f3F4 = 0.0f;
    self->f3F8 = 1u;
    func_08B9FA50(game);
    const Ptr<Object_0887D0F4_block> block = address_of(self->f5C);
    const Ptr<Object_0887D0F4_other> other = address_of(self->f4C);
    const Ptr<Object_0887D0F4_quad> quad = address_of(self->f6C);
    self->f0 = 1u;
    at_3c->f4 = 1.0f;
    self->f5C.f0 = 0.7f;
    block->f8 = 0.7f;
    block->f4 = 0.7f;
    block->fC = 1.0f;
    self->f6C.f0 = 1.0f;
    quad->fC = 1.0f;
    quad->f4 = 1.0f;
    quad->f8 = 1.0f;
    self->f4C.f0 = 0u;
    other->fC = 1.0f;
    other->f4 = 0u;
    other->f8 = 0u;
    self->f3DC.f0 = 0.3f;
    at_3dc->f8 = 0.3f;
    at_3dc->fC = 1.0f;
    at_3dc->f4 = 0.3f;
    self->f4 = 1.0f;
    self->fC = 400.0f;
    self->f3EC = 0.2f;
    self->f3F4 = 0.2f;
    self->f3F0 = 0.2f;
    return 1u;
}

GT_FUNCTION(0x0887D38Cu, func_0887D38C, Word, (Game &game, Ptr<Object_0887D38C> self)) {
    return self->f50 != 0u ? 1u : 0u;
}

GT_FUNCTION(0x0887D398u, query_child, Word, (Game &game, Ptr<Object_0887D398> self)) {
    const Ptr<Object_0886B1A0_result> object = self->f50;
    if (object == 0u) return object;
    low_word_before(game, object->f0);
    const Ptr<Object_0887D398_answer> answer = object->f0;
    const u32 method_address = answer->method_address;
    low_word_before(game, answer);
    return call_address(game, method_address, {object}).v0;
}

GT_FUNCTION(0x0887D4E4u, func_0887D4E4, Void, (Game &game, Ptr<Object_0887D38C> self)) {
    release_shared_blocks(game, self);
}

// 0x0887D6FC (a0 = object): first counts a1 = 0..func_0886B2E0(a0[0x60]) - 1 and runs pass_member_to_object(
// get_node_value_at_index_2(a0[0x60], i), a0[0x50]) for each (the index is the second argument of the first call; the
// count is re-read on every pass). Then it walks the container a0[0x50] by index (its virtual slot 0xC is
// the count): an element whose virtual slot 0x18 answers 0 is skipped, otherwise the element is matched by
// libc_strcasecmp against the seven words copied from D_08C8984C (+0x18 down to +0) using the element's
// virtual slots 0x10 and 0x14. The index of the match decides what is built from operator_new(0x7C or
// 0x78) and the element's a0[0x60], and the result is released with apply_member_parts(cell, 1); a match on 1 or
// 3 also runs get_child(cell, 3), find_object_in_tree, reset_state_fields and writes 0x90 at +0xC of the answer.
// No match falls through. v0 is the last call's result (the container's slot-0xC count on exit).
GT_FUNCTION(0x0887D6FCu, create_objects_from_entries, Void, (Game &game, Ptr<Object_0887D38C> self)) {
    GT_FRAME(0x50u);
    for (u32 i = 0u; signed_of(i) < signed_of(func_0886B2E0(game, pointer_cast<Object_0886B2E0>(self->f60))); ++i) {
        const u32 node = get_node_value_at_index_2(game, pointer_cast<Object_0886BC5C>(self->f60), i);
        pass_member_to_object(game, node, self->f50);
    }
    // The seven words of D_08C8984C (each +0 is a match key tested from +0x18 down to +0).
    for (u32 i = 0u; i < 7u; ++i) put(game, frame.at(4u * i), word(game, data_object_entries + 4u * i));
    for (u32 index = 0u;;) {
        const Ptr<Object_0886A9E0_1> container = self->f50;
        if (signed_of(index) >= signed_of(call_pointer(game, container->table->fC, {container}).v0)) {
              // the loop test's `slt v0, s5, v0` left false
            break;
        }
        const Ptr<Object_0886A9E0_1> tested = self->f50;  // the delay slot of the loop branch loads it again after the count call
        if (call_pointer(game, tested->table->f18, {tested, index}).v0 == 0u) {
            ++index;
            continue;
        }
        const Ptr<Object_0886A9E0_1> element = self->f50;
        const Ptr<u8> first = call_pointer(game, element->table->f10, {element, index}).v0;
        const Ptr<Object_0886A9E0_1> second_owner = self->f50;
        const Ptr<u8> second = call_pointer(game, second_owner->table->f14, {second_owner, index}).v0;
        s32 matched = 6;
        u32 offset = 0x18u;
        bool found = false;
        for (;;) {
            const Ptr<u8> key = word(game, frame.at(offset));
            offset -= 4u;
            if (static_cast<u32>(libc_strcasecmp(game, key, first)) == 0u) {
                found = true;
                break;
            }
            --matched;
            if (matched == -1) break;
        }
        if (!found) {
            ++index;
            continue;
        }
        if (matched == 5 || matched == 6) {
            const Ptr<Object_0886AF24> size = self->f60;  // read before the cell is made, as the original does
            const Ptr<Object_0887E240> cell = static_cast<u32>(operator_new(game, 0x78u));
            if (matched == 5) {
                Class_08CC1058_construct_2(game, cell, second, size);
            } else {
                Class_08CC1020_construct_2(game, pointer_cast<Object_0887E218>(cell), second, size);
            }
            apply_member_parts(game, pointer_cast<Object_0886ADEC>(cell), 1u);
            ++index;
            continue;
        }
        if (matched == 1 || matched == 3) {
            const Ptr<Object_0886AF24> size = self->f60;
            const Ptr<Object_0887F704> cell = static_cast<u32>(operator_new(game, 0x7Cu));
            if (matched == 1) {
                construct_pair_holder_2(game, cell, second, size);
            } else {
                construct_argument_child(game, pointer_cast<Object_08875418_1>(cell), second, size);
            }
            const u32 queue = get_child(game, pointer_cast<Object_0886A9A0>(cell), 3u);
            const Ptr<Object_0886AAA4_1> entry = find_object_in_tree(game, queue);
            if (entry != 0u) {
                reset_state_fields(game, entry);
                entry->target = 0x90u;
            }
            apply_member_parts(game, pointer_cast<Object_0886ADEC>(cell), 1u);
            ++index;
            continue;
        }
        ++index;
    }
}

// 0x0887DD3C (a0 = this, a1 stored at +0x60): +0x50 / +0x54 cleared, 0x08B62344(0x28) builds an object with vtable
// 0x08CC0F88, the static 0x08D752A4 at +0xC / +0x10, zero words at +0x14..+0x20 and the bytes +0x24/+0x25 cleared (the
// word at +0x24 then has bit 16 cleared by `ins`). A second 0x08B62344(0x10) object (vtable 0x08CC0FC8, 1 at +4 and +8,
// the first object at +0xC) goes into +0x5C and 0x08B8E380(this + 0x5C, first, first) links it; +0x58 = the first.
GT_FUNCTION(0x0887DD3Cu, func_0887DD3C, Void, (Game &game, Ptr<Object_0887DD3C> self, u32 argument_value)) {
    GT_FRAME(0x20u);
    self->f50 = 0u;
    self->f54 = 0u;
    const Ptr<Object_08BA3B84> first = static_cast<u32>(operator_new(game, 0x28u));
    first->method_table = pointer_cast<Object_08BA3BA4_vtable>(methods_08CC0F88);
    first->f4 = 0u;
    first->f8 = 0u;
    for (u32 index = 0u; index < 2u; ++index) first->table_entries[index] = table_shared_text;
    for (u32 index = 0u; index < 2u; ++index) {
        first->slots[index].f0 = 0u;
        first->slots[index].f4 = 0u;
    }
    put8(game, first + 0x24u, 0u);
    put8(game, first + 0x25u, 0u);
    first->flags &= ~0x10000u;
    self->f58 = first;
    const Ptr<Object_08BA3C2C> second = static_cast<u32>(operator_new(game, 0x10u));
    second->method_table = methods_08CC0FC8;
    second->f4 = 1u;
    second->f8 = 1u;
    second->child = first;
    self->f5C = second;
    ignore_variadic_arguments(game, self + 0x5Cu, first, first);
    self->f60 = argument_value;
}

// func_0887E1E0 with other constants:
GT_FUNCTION(0x0887E1B0u, func_0887E1B0, Word, (Game &game, Ptr<Object_0887E1B0> self)) {
    self->f0.method_table = pointer_cast<Object_0886AAA4_table>(methods_08CBF908);
    self->f0.source = 0u;
    self->f0.f4 = 0u;
    return methods_08CBF908;
}

// func_0887E1C8(this, p): this[1] = p; this[2] = p[7] when p is set.
GT_FUNCTION(0x0887E1C8u, func_0887E1C8, Void, (Game &game, Ptr<Object_0886AAA4_1> self, Ptr<Object_0886A9C0> object)) {
    self->f4 = object;
    if (object != 0u) {
        const Ptr<Object_0886AF24> answer = object->answer;
        self->source = answer;
    }
}

GT_FUNCTION(0x0887E1E0u, func_0887E1E0, Void, (Game &game, Ptr<Object_0887E1B0> self)) {
    self->f0.method_table = pointer_cast<Object_0886AAA4_table>(methods_08CBF908);
    self->f0.source = 0u;
    self->f0.f4 = 0u;
}

GT_FUNCTION(0x0887E1F8u, func_0887E1F8, Void, (Game &)) {
}

GT_FUNCTION(0x0887E200u, func_0887E200, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0887E208u, func_0887E208, Void, (Game &)) {
}

GT_FUNCTION(0x0887E210u, func_0887E210, Void, (Game &)) {
}

GT_FUNCTION(0x0887E218u, func_0887E218, Void, (Game &)) {
}

GT_FUNCTION(0x0887E220u, func_0887E220, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0887E228u, func_0887E228, Void, (Game &)) {
}

GT_FUNCTION(0x0887E230u, func_0887E230, Void, (Game &)) {
}

GT_FUNCTION(0x0887E238u, func_0887E238, Void, (Game &)) {
}

GT_FUNCTION(0x0887E240u, func_0887E240, Void, (Game &)) {
}

GT_FUNCTION(0x0887E248u, func_0887E248, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0887E250u, func_0887E250, Void, (Game &)) {
}

GT_FUNCTION(0x0887E258u, func_0887E258, Void, (Game &)) {
}

GT_FUNCTION(0x0887E260u, func_0887E260, Void, (Game &)) {
}

GT_FUNCTION(0x0887E268u, func_0887E268, Void, (Game &)) {
}

GT_FUNCTION(0x0887E270u, func_0887E270, Void, (Game &)) {
}

GT_FUNCTION(0x0887E278u, func_0887E278, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0887E280u, func_0887E280, Void, (Game &)) {
}

GT_FUNCTION(0x0887E288u, func_0887E288, Void, (Game &)) {
}

GT_FUNCTION(0x0887E4F0u, Class_08CC1020_construct_2, Void, (Game &game, Ptr<Object_0887E218> self, Ptr<u8> name, Ptr<Object_0886AF24> a2)) {
    GT_FRAME(0x10u);
    {
        Class_08CBF710_construct_2(game, pointer_cast<Object_08854CAC>(self), name, a2);
        self->method_table = methods_08CC1020;
    }
    self->handle = 0u;
    self->f70 = 0u;
}

GT_FUNCTION(0x0887E750u, Class_08CC1058_construct_2, Void, (Game &game, Ptr<Object_0887E240> self, Ptr<u8> name, Ptr<Object_0886AF24> a2)) {
    GT_FRAME(0x10u);
    {
        Class_08CBF710_construct_2(game, pointer_cast<Object_08854CAC>(self), name, a2);
        self->method_table = methods_08CC1058;
    }
    self->allocator.method_table = 0u;
    self->allocator.f0 = 0u;
}

GT_FUNCTION(0x0887E880u, Class_08CC1090_construct_2, Void, (Game &game, Ptr<Object_0887E268> self, Ptr<u8> name, Ptr<Object_0886AF24> context)) {
    GT_FRAME(0x10u);
    {
        Class_08CBF710_construct_2(game, pointer_cast<Object_08854CAC>(self), name, context);
        self->method_table = methods_08CC1090;
    }
    self->handle = 0u;
    self->f70 = 0u;
}

GT_FUNCTION(0x0887E8F8u, func_0887E8F8, Void, (Game &)) {
}

GT_FUNCTION(0x0887E900u, func_0887E900, Void, (Game &)) {
}

GT_FUNCTION(0x0887ED14u, func_0887ED14, Word, (Game &)) {
    return 0u;
}

// Class_08CC1130_apply_float_to_object_and_child(o, x): func_0887C5A4(o + 100), clear_count_and_set_float(inner) with x, then func_0886F86C(inner + 20) with x (tail call), inner = the word +116.
GT_FUNCTION(0x0887EDF4u, Class_08CC1130_apply_float_to_object_and_child, Void, (Game &game, Ptr<Object_08875418_1> o, float x)) {
    {
        GT_FRAME(0x20u);
        (void)func_0887C5A4(game, address_of(o->f64));
        clear_count_and_set_float(game, o->member_holder.f0, x);  // v0 holds this call's result at the tail call
    }
    func_0886F86C(game);
}

// attach_child_or_remove(self, first, second) -> the same as set_child_five_pair with the object at +0x74 and offset 0x14.
GT_FUNCTION(0x0887EE68u, attach_child_or_remove, Void, (Game &game, Ptr<Object_08875418_1> self, u32 first, u32 second)) {
    GT_FRAME(0x10u);
    if (get_child(game, pointer_cast<Object_0886A9A0>(self), 5u) == 0u) {
        attach_child_by_kind(game, pointer_cast<Object_0886A9C0>(self), self->member_holder.f0 + 0x14u);
    }
    if (func_0886F874(game) == 0u) {
        remove_child(game, pointer_cast<Object_0886AA0C>(self), 5u);
    }
}

// 0x0887EEF0 (a0 = object, a1 = key, a2 = text): the key goes to the two handlers behind the object's +0x74 first;
// when neither takes it, the four-character tag of the text picks the parse and store helper. v0 is the last call's
// answer, or the tag the chain compared last when nothing handled it.
GT_FUNCTION(0x0887EEF0u, Class_08CC1130_apply_tagged_setting, Void, (Game &game, Ptr<Object_08875418_1> self, u32 key, u32 text)) {
    GT_FRAME(0x90u);
    GT_LOCAL(u8, local_0, 0u);
    GT_LOCAL(Object_08AC2A8C_1, local_18, 0x18u);
    const u32 parsed = get_child(game, pointer_cast<Object_0886A9A0>(self), 5u);
    if (apply_setting_line(game, self->member_holder.f0 + 0x28u, key, text) != 0u) return;
    if (read_tagged_chunk(game, self->member_holder.f0 + 0x3Cu, key, text) != 0u) return;
    const u32 tag = func_08AC2690(game, text);
    if (tag == 0x43525354u) { // "CRST"
        GT_LOCAL(Object_08AC28E8, temporary, 0x10u);
        lookup_variable_stride_entry(game, address_of(temporary), text, 0u);
        const float value = func_08AC28E8(game, &temporary);
        func_08AC26DC(game);
        func_08881D04(game, self->member_holder.f0, value);
        return;
    }
    if (tag > 0x43525354u) {
        if (tag == 0x4357484Cu) { // "CWHL"
            const u32 temporary = frame.at(0xCu);
            lookup_variable_stride_entry(game, temporary, text, 0u);
            read_kind_four_or_default(game, temporary, &local_18, 0u);
            const u32 second = frame.at(8);
            func_08AC26DC(game);
            lookup_variable_stride_entry(game, second, text, 1u);
            store_value_with_fallback(game, second, &local_0, 0u);
            func_08AC26DC(game);
            const Ptr<u8> list = local_18.f0;
            if (list == 0u) return;
            const u32 flag = local_0;
            set_entry_flag_by_key(game, self->member_holder.f0, list, flag);
            return;
        }
        if (tag == 0x494E544Du) { // "INMT"
            GT_LOCAL(Object_08AC2894, temporary, 0x14u);
            lookup_variable_stride_entry(game, address_of(temporary), text, 0u);
            const u32 value = has_nonzero_target_word(game, &temporary);
            func_08AC26DC(game);
            func_08881D28(game, self->member_holder.f0, value);
            return;
        }
        return;
    }
    if (tag == 0x414E494Du) { // "ANIM"
        GT_LOCAL(u32, temporary, 0x1Cu);
        if (parsed == 0u) {
            return;
        }
        const u32 flags = temporary;
        temporary = (flags & ~0xE0u) | 0x20u;
          // the callees write no v0 on this path
        func_0886F854(game);
        func_0886F894(game);
        return;
    }
    if (tag != 0x434F5341u) { // not "COSA"
        return;
    }
    GT_LOCAL(Object_08AC28E8, temporary, 4u);
    lookup_variable_stride_entry(game, address_of(temporary), text, 0u);
    const float value = func_08AC28E8(game, &temporary);
    func_08AC26DC(game);
    func_08881A5C(game, self->member_holder.f0, value);
}

// Class_08CC1130_is_enabled_with_owner_object(this) -> whether the byte +0x20 is set and query_owner_object(the word +0x74) answers nonzero.
// Branches the routes do not take (checked against the asm by hand): byte +0x20 clear (0), the call answering 0 (0).
GT_FUNCTION(0x0887F144u, Class_08CC1130_is_enabled_with_owner_object, Word, (Game &game, Ptr<Object_08875418_1> self)) {
    u32 answer = 0u;
    if (self->is_enabled != 0u) {
        GT_FRAME(0x10u);
        answer = query_owner_object(game, self->member_holder.f0) != 0u ? 1u : 0u;
    }
    return answer;
}

GT_FUNCTION(0x0887F17Cu, func_0887F17C, Void, (Game &)) {
}

// a0 = object, a1 = a string: parses a four-character signature (0x"RESF" through 0x08AC2690). With the first tag it
// reads one word (0x08AC2730 at sp+0x10), destroys the temporary, asks 0x08B7B8C4 for the next tag and either
// 0x0887EC04's path with the object's +0x74 or 0x0887EE40 with a 3-token read; with the second it reads a word into
// sp+0xC and 0x0887EE68 through 0x0886C798. The temporary at sp+0x14 is destroyed on the way out.
GT_FUNCTION(0x0887F184u, Class_08CC1130_handle_resf_command, Void, (Game &game, Ptr<Object_08875418_1> self, u32 text)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08AC28B8, local_4, 4u);
    GT_LOCAL(Object_08AC2900, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(Object_08AC2900, local_10, 0x10u);
    GT_LOCAL(Object_08AC2900, local_14, 0x14u);
    GT_LOCAL(Object_0886C798, local_18, 0x18u);
    func_08AC26D4(game, pointer_cast<Object_08AC26D4>(&local_14), 0u);
    if (func_08AC2690(game, text) == 0x52455346u) {
        lookup_variable_stride_entry(game, address_of(local_10), text, 0u);
        const Ptr<u8> signature = func_08AC2900(game, &local_10);
        func_08AC26DC(game);
        lookup_variable_stride_entry(game, address_of(local_C), text, 2u);
        local_14.f0 = local_C;
        func_08AC26DC(game);
        if (static_cast<u32>(libc_strcasecmp(game, signature, text_08CA03A8)) == 0u) {
            const Ptr<Object_0887E1B0> holder = self->member_holder.f0;
            lookup_variable_stride_entry(game, address_of(local_8), text, 3u);
            const Ptr<u8> value = func_08AC2900(game, &local_8);
            parse_flag_tokens(game, holder, value);
            func_08AC26DC(game);
            const u32 value2 = func_08AC2900(game, &local_14);
            const Ptr<Object_0887E1B0> next_holder = self->member_holder.f0;
            const u32 high_byte = next_holder->high_flag_byte;
            const u32 low_byte = next_holder->low_flag_byte;
            start_item_if_targeted(game, self, value2, low_byte, high_byte);
        } else if (static_cast<u32>(libc_strcasecmp(game, signature, text_08CA03AC)) == 0u) {
            const Ptr<Object_0886AF24> field = self->f1C;
            const u32 tag = func_08AC2900(game, &local_14);
            build_source_text_string(game, &local_18, field, tag);
            const u32 holder2 = local_18.text;
            lookup_variable_stride_entry(game, address_of(local_4), text, 1u);
            const u32 key = func_08AC28B8(game, &local_4);
            attach_child_or_remove(game, self, holder2, key);
            func_08AC26DC(game);
            const u32 value = local_18.text;
            const u32 object = value - 0xCu;
            if (object != data_shared_empty_cell &&
                static_cast<s32>(exchange_and_add(game, value - 0x4u, 0xFFFFFFFFu)) <= 0) {
                free_memory_3(game, object);
            }
        } else {
            libc_strcasecmp(game, signature, text_08CA03B0);
        }
    }
    func_08AC26DC(game);
}

// ---------------------------------------------------------------------------------------------------------------
// 0x0887F3B4 (a0 = the object): destructor-shaped. Store 0x08CC1130 at +0 and 0x08CC116C at +0x70, run
// 0x0886AA0C(a0, 5), (a0, 2), (a0, 4) and (a0, 3), then when +0x78 is not null call its first virtual with
// a1 = word(a0 + 0x74) and clear +0x78 / +0x74; store 0x08CC1180 at +0x70 and tail-jump to 0x0886A858(a0).
// v0 = the tail call's. Branches: the null +0x78 (the virtual call and both clears are skipped).
GT_FUNCTION(0x0887F3B4u, remove_four_children_and_inner, Word, (Game &game, Ptr<Object_08875418_1> self)) {
    GT_FRAME(0x10u);
    self->method_table = pointer_cast<Object_08BA5388>(methods_08CC1130);
    self->secondary_method_table = methods_08CC116C;
    remove_child(game, pointer_cast<Object_0886AA0C>(self), 5u);
    remove_child(game, pointer_cast<Object_0886AA0C>(self), 2u);
    remove_child(game, pointer_cast<Object_0886AA0C>(self), 4u);
    remove_child(game, pointer_cast<Object_0886AA0C>(self), 3u);
    const Ptr<Object_08BA46C4> inner = pointer_cast<Object_08BA46C4>(self->member_holder.inner);
    if (inner != 0u) {
        const u32 callee = inner->method_table->f0;
        const Ptr<Object_0887E1B0> argument_value = self->member_holder.f0;
        call_pointer(game, callee, {inner, argument_value});
        self->member_holder.inner = 0u;
        self->member_holder.f0 = 0u;
    }
    self->secondary_method_table = methods_08CC1180;
    frame.close();
    return func_0886A858(game, pointer_cast<Object_08854CAC>(self));
}

// 0x0887F458 (a0 = object): store the two vtables, run 0x0886AA0C with modes 5, 2, 4 and 3, release the member at
// +0x74 through its first virtual, store the final vtable and tail-call 0x0886A858.
GT_FUNCTION(0x0887F458u, Class_08CC1130_destroy, Word, (Game &game, Ptr<Object_08875418_1> self)) {
    GT_FRAME(0x10u);
    self->method_table = pointer_cast<Object_08BA5388>(methods_08CC1130);
    self->secondary_method_table = methods_08CC116C;
    remove_child(game, pointer_cast<Object_0886AA0C>(self), 5u);
    remove_child(game, pointer_cast<Object_0886AA0C>(self), 2u);
    remove_child(game, pointer_cast<Object_0886AA0C>(self), 4u);
    remove_child(game, pointer_cast<Object_0886AA0C>(self), 3u);
    const Ptr<Object_0887F458_member> member = address_of(self->member_holder);
    const Ptr<Object_0887F458_inner> inner = member->inner;
    if (inner != 0u) {
        call_pointer(game, *inner->method_table, {inner, self->member_holder.f0});
        member->inner = 0u;
        self->member_holder.f0 = 0u;
    }
    self->secondary_method_table = methods_08CC1180;
    frame.close();
    return func_0886A858(game, pointer_cast<Object_08854CAC>(self));
}

// --- the 184-byte group ------------------------------------------------------------------------------------
// 0x0887F704 (a0 = an object): a destructor. Vtable 0x08CC11C8 at +0 and 0x08CC1204 at +0x70 (in the delay slot of
// the first call); remove_child releases the members 5, 2, 4, 6 and 3 in that order; the member pointer at +0x78
// goes through its virtual 0 with the word at +0x74 and both words are cleared; vtable 0x08CC1180 at +0x70,
// func_0886A858(a0), and the work ends in a tail call of operator_delete(a0).
GT_FUNCTION(0x0887F704u, Class_08CC11C8_destroy_and_free, Void, (Game &game, Ptr<Object_0887F704> self)) {
    const Ptr<Object_0887F704_member_cell> member_cell = address_of(self->member_cell);  // the original keeps this in $s1 and reads the member at +4 of it
    {
        GT_FRAME(0x10u);
        self->method_table = pointer_cast<Object_08BA47E0>(methods_08CC11C8);
        self->secondary_method_table = methods_08CC1204;
        remove_child(game, pointer_cast<Object_0886AA0C>(self), 5u);
        remove_child(game, pointer_cast<Object_0886AA0C>(self), 2u);
        remove_child(game, pointer_cast<Object_0886AA0C>(self), 4u);
        remove_child(game, pointer_cast<Object_0886AA0C>(self), 6u);
        remove_child(game, pointer_cast<Object_0886AA0C>(self), 3u);
        const Ptr<Object_0887F704_member> member = member_cell->member;
        if (member != 0u) {
            call_pointer(game, *member->method_table, {member, member_cell->f0});
            member_cell->member = 0u;
            member_cell->f0 = 0u;
        }
        self->secondary_method_table = methods_08CC1180;
        func_0886A858(game, pointer_cast<Object_08854CAC>(self));
    }
    operator_delete(game, self);
}

// func_08869E60 with other constants:
GT_FUNCTION(0x0887F7BCu, func_0887F7BC, Word, (Game &game, Ptr<Object_0887F704> self)) {
    return func_08886E7C(game, self->member_cell.f0 + 0x4u);
}

// 0x0887F7C8: 0x08886DE0(word(self + 0x74) + 4).
GT_FUNCTION(0x0887F7C8u, set_member_source_from_text, Void, (Game &game, Ptr<Object_0887F704> self, u32 value)) {
    const Ptr<Object_0887F7C8_member> member = pointer_cast<Object_0887F7C8_member>(self->member_cell.f0);
    GT_FRAME(0x10u);
    set_own_source_from_text(game, address_of(member->source), value);
}

GT_FUNCTION(0x0887F870u, call_global_helper, Void, (Game &game, u32)) {
    GT_FRAME(0x10u);
    func_0886F834(game);
}

GT_FUNCTION(0x0887F890u, func_0887F890, Void, (Game &game, Ptr<Object_0887F704> self)) {
    func_08885260(game, self->member_cell.f0 + 0x4u);
}

// Picks the two strings for the current selection and writes them to the given text object; returns 1.
GT_FUNCTION(0x0887F89Cu, Class_08CC11C8_write_selection_text, Word, (Game &game, Ptr<Object_0887F704> self, Ptr<u32> text, u32 language)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0887F704_member_cell> holder = address_of(self->member_cell);
    const Ptr<Object_08885268_result> item = func_08885268(game, self->member_cell.f0 + 4u);
    u32 suffix = 0u;
    if (item != 0u && language != 0u) {
        const s32 found = static_cast<s32>(call_pointer(game, item->method_table->f30, {item, language}).v0);
        if (found >= 0) {
            func_08885310(game, self->member_cell.f0 + 4u);
            func_08885280(game);
            suffix = call_pointer(game, item->method_table->f34, {item, static_cast<u32>(found)}).v0;
        }
    }
    const Ptr<Object_0887F89C_names> names = func_0886F8D4(game);
    if (suffix == 0u && names != 0u && language != 0u) {
        const s32 row = static_cast<s32>(call_pointer(game, names->method_table->f54, {names, language}).v0);
        if (row >= 0) suffix = call_pointer(game, names->method_table->f94, {names, static_cast<u32>(row)}).v0;
    }
    const Ptr<u32> title = func_088703AC(game, address_of(holder->f0->f3C));
    copy_sixteen_words(game, text, title);
    if (suffix != 0u) func_08B4E9D4(game, text, suffix);
    return 1u;
}

// 0x0887FB30 (180 B): stores two vtables, five calls (a1 = 5, 2, 4, 6, 3), a virtual release of the member at +0x78, the final
// vtable, and a tail call with a0 = this.
GT_FUNCTION(0x0887FB30u, remove_five_children_and_member, Word, (Game &game, Ptr<Object_0887F704> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = pointer_cast<Object_08BA47E0>(methods_08CC11C8);
        self->secondary_method_table = methods_08CC1204;
        remove_child(game, pointer_cast<Object_0886AA0C>(self), 5u);
        remove_child(game, pointer_cast<Object_0886AA0C>(self), 2u);
        remove_child(game, pointer_cast<Object_0886AA0C>(self), 4u);
        remove_child(game, pointer_cast<Object_0886AA0C>(self), 6u);
        remove_child(game, pointer_cast<Object_0886AA0C>(self), 3u);
        const Ptr<Object_08BA4900> obj = pointer_cast<Object_08BA4900>(self->member_cell.member);
        if (obj != 0u) {
            call_pointer(game, *obj->method_table, {obj, self->member_cell.f0});
            self->member_cell.member = 0u;
            self->member_cell.f0 = 0u;
        }
        self->secondary_method_table = methods_08CC1180;
    }
    return func_0886A858(game, pointer_cast<Object_08854CAC>(self));
}

} // namespace gt::game
