// Structured rewrites of functions from 08866A90 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// The destructor body that 0x088697E8 and 0x08869A10 share: it tears down the members of `self` in order and drops the
// weak reference held at +0x2C.
static u32 destroy_members_715(Game &game, u32 self) {
    GT_FRAME(0x20u);
    const u32 member = self + 0x1B0u;
    const u32 part = self + 0x74u;
    reset_children_and_flush_queues(game, member);
    func_0887B1EC(game, part);
    Class_08CBF680_destroy(game, member);

    const u32 buffer = word(game, self + 0x1A4u);
    const u32 size = word(game, self + 0x1A8u);
    put(game, self + 0x1A0u, methods_08CD70F8);
    func_08B8E4D0(game, buffer, size);
    const u32 storage = word(game, self + 0x1A4u);
    if (storage != 0u) {
        gt_libc_free(game, storage);
    }
    put(game, self + 0x1A0u, methods_08CD7118);
    release_all_references(game, self + 0x90u);

    const u32 holder = self + 0x80u;
    const u32 object = word(game, holder + 4u);
    if (object != 0u) {
        call_virtual(game, object, 0u, {object, word(game, self + 0x80u)});
        put(game, holder + 4u, 0u);
        put(game, self + 0x80u, 0u);
    }

    Class_08CBFDA8_destroy(game, part);
    func_08B28BE0(game);
    erase_tree_releasing_shared_holders(game, self + 0x30u, word(game, self + 0x38u));

    const u32 block = word(game, self + 0x2Cu);
    if (block != 0u && count_down(game, block + 8u)) call_virtual(game, block, 0xCu, {block});
    return LightMutex_delete_mutex(game, self);
}

// Forwards to 0x088669F8 with fixed arguments 0 and 0xFFFF.
GT_FUNCTION(0x08866A90u, func_08866A90, Word, (Game &game)) {
    return init_or_release_static_state(game, 0u, 0xFFFFu);
}

// Wraps the difference value - origin by one period when it lies more than half a period from zero.
GT_FUNCTION(0x088676B0u, wrap_difference_by_period, Float, (Game &, float value, float origin, float period)) {
    const float half = period * 0.5f;
    float difference = value - origin;
    if (half < difference) {
        difference = difference - period;
    } else if (difference < -half) {
        difference = difference + period;
    }
    return difference;
}

// Destructor body of the object in a0: releases its members and its weak reference.
GT_FUNCTION(0x088697E8u, destroy_members_and_weak_reference, Void, (Game &game, Ptr<Object_088697E8> self)) {
    destroy_members_715(game, self);
}

// Destructor body of the object in a0, the same code as 0x088697E8.
GT_FUNCTION(0x08869A10u, destroy_duplicate, Word, (Game &game, Ptr<Object_088697E8> self)) {
    return destroy_members_715(game, self);
}

// Whether 0x0886B010 returns nonzero for the member at +0x4238 of the object held at a0+4.
GT_FUNCTION(0x08869E84u, is_member_check_true_at, Word, (Game &game, Ptr<Object_08869D04> self, u32 index)) {
    GT_FRAME(0x10u);
    const u32 result = func_0886B010(game, address_of(self->f4->entry_table), index);
    return result != 0u ? 1u : 0u;
}

// Forwards to 0x0886B47C on the member at +0x4238 of the object held at holder+4, with `value` cut to a byte.
GT_FUNCTION(0x08869F34u, func_08869F34, Word, (Game &game, Ptr<Object_08869F34> holder, u32 index, u32 value)) {
    const u32 member = holder->f4 + 0x4238u;
    return set_flag_bit(game, member, index, value & 0xFFu);
}

// Forwards to 0x0886B4FC on the member at +0x4238 of the object held at holder+4, with `second` cut to a halfword.
GT_FUNCTION(0x08869F64u, func_08869F64, Void, (Game &game, Ptr<Object_08869D04> holder, u32 first, u32 second)) {
    const Ptr<Object_0886AF24> member = address_of(holder->f4->entry_table);
    func_0886B4FC(game, member, first, second & 0xFFFFu);
}

// Constructs the object in a0: vtable, the handle for id 0x4244 at +4, and at +8 the static object at 0x08D752D8,
// which is set up once behind the guard byte at 0x08D752D0.
GT_FUNCTION(0x0886A704u, func_0886A704, Word, (Game &game, Ptr<Object_08869C6C> self)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    self->method_table = methods_08CBF680;
    const Ptr<Object_0886A5C8> handle = static_cast<u32>(operator_new(game, 0x4244u));
    Class_08CBF6C0_construct_2(game, handle);
    self->f4 = handle;

    const Ptr<s8> guard = &g_08D752D0;
    const Ptr<u32> shared_object = &g_08D752D8;
    if (*guard != 0) {
        result = 0x08D70000u;
    } else if ((result = static_cast<u32>(cxa_guard_acquire(game, guard))) != 0u) {
        *shared_object = methods_08CBF690;
        result = static_cast<u32>(cxa_guard_release(game, pointer_cast<Object_08B64494>(guard)));
    }
    self->f8 = shared_object;
    return result;
}

// Entry `index` (a1) of the eight words at +0x24 of the object in a0, or 0 when the index is out of range.
GT_FUNCTION(0x0886A9C0u, get_child_checked, Word, (Game &game, Ptr<Object_0886A9C0> object, u32 index)) {
    u32 entry = 0u;
    if (index < 8u) entry = object->children[index];
    return entry;
}

// Unless the table at a0+4 is flagged at +0x68, stores block_data and a3 in entry index of its arrays at +0x50 and +0x58;
// a null a3 is replaced by the address table+0x60.
GT_FUNCTION(0x0886AFC8u, set_entry_data_unless_locked, Void, (Game &game, Ptr<Object_0886AF24> self, u32 index, u32 block_data, u32 second)) {
    const u32 offset = index * 4u;
    Ptr<Object_0886AF24_inner> table = self->inner;
    if (table->is_locked != 0u) {
        return;
    }
    put(game, table + offset + 0x50u, block_data);
    table = self->inner;
    if (second == 0u) second = table + 0x60u;
    put(game, table + offset + 0x58u, second);
}

// Forwards to 0x08B7C830 on the member at +0x20C of the object held at self+4, with 0xFE as third argument.
GT_FUNCTION(0x0886B30Cu, func_0886B30C, Void, (Game &game, Ptr<Object_0886AF24> self, Ptr<u8> src)) {
    const Ptr<u8> member = address_of(self->inner->f20C);
    libc_strncpy(game, member, src, 0xFEu);
}

// Forwards to 0x08B7C830 on the member at +0x30C of the object held at self+4, with 0x1E as third argument.
GT_FUNCTION(0x0886B328u, func_0886B328, Word, (Game &game, Ptr<Object_0886B328> self, Ptr<u8> src)) {
    const Ptr<u8> member = address_of(self->f4->f30C);
    return static_cast<u32>(libc_strncpy(game, member, src, 0x1Eu));
}

} // namespace gt::game
