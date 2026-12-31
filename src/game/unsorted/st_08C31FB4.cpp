// Structured rewrites of functions from 08C31FB4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08CD5.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C31FB4 {

using namespace gt::game::structured;

namespace {

// Resolves a { entry, adjust } member function pointer on `object` (already adjusted): an odd adjust means `entry` is a
// vtable offset. The virtual case leaves the slot address in v0, as the original does.
static u32 member_function_669(Runtime &rt, AllegrexContext &ctx, u32 object, u32 adjust, u32 entry) {
    if ((adjust & 1u) == 0u) return entry;
    const u32 slot = word(rt, object) + entry;
    give(ctx, slot);
    return word(rt, slot);
}

} // namespace

} // namespace st_08C31FB4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C31FB4;

// Reads two values from the source holder (virtual +0xD8, +0xDC), hands the first to 0x08C31A00(target, value) and
// tail-calls virtual +0x10C of the target's member at +4 with (second, first). a1 = target, a2 = source holder.
GT_FUNCTION(0x08C31FB4u, Class_08CD5528_copy_two_values_from_source, Word, (Game &game, Ptr<Object_08C31FB4>, Ptr<Object_08AA8F38> target, Ptr<Object_08C31FB4_2> source)) {
    u32 destination;
    u32 method;
    u32 first;
    u32 second;
    {
        GT_FRAME(0x20u);
        u32 object = source->f0;
        if (object == 0u) gt_core_null_object_check(game);
        first = call_virtual(game, object, 0xD8u, {object}).v0;
        forward_and_return_self(game, target, first);
        object = source->f0;
        if (object == 0u) gt_core_null_object_check(game);
        second = call_virtual(game, object, 0xDCu, {object, 0u}).v0;
        destination = target->stream;
        if (destination == 0u) gt_core_null_object_check(game);
        method = Ptr<Object_08A71B00>(destination)->f0->f10C;
    }
    return call_pointer(game, method, {destination, second, first}).v0;
}

// Calls the member function at this+0x14 on *a2, then the one at this+0x1C on its result to get a string, converts it
// with 0x08BE9EEC and stores the holder in a1. a0 = this.
GT_FUNCTION(0x08C37320u, Class_08CD5648_call_string_getter_chain, Void, (Game &game, Ptr<Object_08C37320> self, u32 output, Ptr<Object_08C37320_2> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const u32 adjust = self->adjust;
    const u32 base = holder->base;
    const u32 entry = self->entry;
    const u32 object = base + static_cast<u32>(signed_of(adjust) >> 1);
    const u32 getter = member_function_669(game.rt, game.ctx, object, adjust, entry);
    const u32 answer = call_pointer(game, getter, {object, entry, base}).v0;
    const u32 next_adjust = self->next_adjust;
    const u32 next_object = answer + static_cast<u32>(signed_of(next_adjust) >> 1);
    const u32 next = member_function_669(game.rt, game.ctx, next_object, next_adjust, self->f1C);
    low_word_before(game, (next_adjust & 1u) != 0u ? next_object : 0u);
    call_address(game, next, {address_of(local_4), next_object, answer});
    assign_string_value(game, address_of(local_8), &local_4);
    if (output != address_of(local_8)) gt_core_holder_reset(game, output, local_8);
    gt_core_holder_destroy(game, &local_8);
    const u32 text = local_4;
    const u32 block = text - 0xCu;
    if (block == &g_empty_string_sentinel) {
        return;
    }
    if (signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, block);
}

// Gets a pair from 0x08AA2854(t0), calls the member function at this+0x14 on *a2 and tail-calls the one at this+0x1C
// on its result with (result, pair). a0 = this.
GT_FUNCTION(0x08C38048u, Class_08CD5A88_call_chained_setter_with_pair, Word, (Game &game, Ptr<Object_08C38048> self, u32, Ptr<Object_08C38048_2> holder, u32, Ptr<Object_08AA2854> key)) {
    u64 pair;
    u32 result;
    u32 next_object;
    u32 next;
    {
        GT_FRAME(0x20u);
        pair = read_held_double_pair(game, key);
        const u32 adjust = self->adjust;
        const u32 base = holder->f0;
        const u32 entry = self->entry;
        const u32 object = base + static_cast<u32>(signed_of(adjust) >> 1);
        const u32 getter = member_function_669(game.rt, game.ctx, object, adjust, entry);
        result = call_address(game, getter, {object, adjust, entry, getter}).v0;
        const u32 next_adjust = self->f20;
        next_object = result + static_cast<u32>(signed_of(next_adjust) >> 1);
        next = member_function_669(game.rt, game.ctx, next_object, next_adjust, self->member_function);
    }
    return call_address(game, next, {next_object, result, static_cast<u32>(pair), static_cast<u32>(pair >> 32)}).v0;
}

// Gets a float from 0x08AA2898(t0), calls the member function at this+0x14 on *a2 and ends in the one at this+0x1C on
// its result with (result) and the float. a0 = this.
GT_FUNCTION(0x08C38110u, Class_08CD5A40_call_chained_setter_with_float, Word, (Game &game, Ptr<Object_08C37DC4> self, u32, Ptr<Object_08C38110_2> holder, u32, u32 key)) {
    float value;
    u32 result;
    u32 next_object;
    u32 next;
    {
        GT_FRAME(0x20u);
        value = get_held_float(game, key);
        const u32 adjust = self->adjust;
        const u32 base = holder->base;
        const u32 entry = self->entry;
        const u32 object = base + static_cast<u32>(signed_of(adjust) >> 1);
        const u32 getter = member_function_669(game.rt, game.ctx, object, adjust, entry);
        result = call_address(game, getter, {object, adjust, entry, getter}).v0;
        const u32 next_adjust = self->next_adjust;
        next_object = result + static_cast<u32>(signed_of(next_adjust) >> 1);
        next = member_function_669(game.rt, game.ctx, next_object, next_adjust, self->second_low);
    }
    return call_address(game, next, {next_object, result}, {value}).v0;
}

// Gets a pair from 0x08AA28DC(t0), calls the member function at this+0x14 on *a2 and tail-calls the one at this+0x1C
// on its result with (result, pair). a0 = this.
GT_FUNCTION(0x08C381C8u, Class_08CD59F8_call_chained_setter_with_long, Word, (Game &game, Ptr<Object_08C381C8> self, u32, Ptr<Object_08C381C8_2> holder, u32, Ptr<Object_08AA28DC> key)) {
    u64 pair;
    u32 result;
    u32 next_object;
    u32 next;
    {
        GT_FRAME(0x20u);
        pair = get_held_long(game, key);
        const u32 adjust = self->adjust;
        const u32 base = holder->base;
        const u32 entry = self->entry;
        const u32 object = base + static_cast<u32>(signed_of(adjust) >> 1);
        const u32 getter = member_function_669(game.rt, game.ctx, object, adjust, entry);
        result = call_address(game, getter, {object, adjust, entry, getter}).v0;
        const u32 next_adjust = self->next_adjust;
        next_object = result + static_cast<u32>(signed_of(next_adjust) >> 1);
        next = member_function_669(game.rt, game.ctx, next_object, next_adjust, self->member_function);
        // v0 at the tail call: the slot of a virtual member function, else the tested bit (0).
        if ((next_adjust & 1u) == 0u) low_word_before(game, 0u);
    }
    return call_address(game, next, {next_object, result, static_cast<u32>(pair), static_cast<u32>(pair >> 32)}).v0;
}

// Gets a pair from 0x08AA29EC(t0), calls the member function at this+0x14 on *a2 and tail-calls the one at this+0x1C
// on its result with (result, pair). a0 = this.
GT_FUNCTION(0x08C384B8u, Class_08CD58D8_call_chained_setter_with_pair, Word, (Game &game, Ptr<Object_08C384B8> self, u32, Ptr<Object_08C384B8_2> holder, u32, Ptr<Object_08AA29EC> key)) {
    u64 pair;
    u32 result;
    u32 next_object;
    u32 next;
    {
        GT_FRAME(0x20u);
        pair = func_08AA29EC(game, key);
        const u32 adjust = self->adjust;
        const u32 base = holder->base;
        const u32 entry = self->entry;
        const u32 object = base + static_cast<u32>(signed_of(adjust) >> 1);
        const u32 getter = member_function_669(game.rt, game.ctx, object, adjust, entry);
        result = call_address(game, getter, {object, adjust, entry, getter}).v0;
        const u32 next_adjust = self->f20;
        next_object = result + static_cast<u32>(signed_of(next_adjust) >> 1);
        next = member_function_669(game.rt, game.ctx, next_object, next_adjust, self->f1C);
        // v0 at the tail call: the slot of a virtual member function, else the tested bit (0).
        if ((next_adjust & 1u) == 0u) low_word_before(game, 0u);
    }
    return call_address(game, next, {next_object, result, static_cast<u32>(pair), static_cast<u32>(pair >> 32)}).v0;
}

// Destructor: sets vtable 0x08CD5E30, destroys the holder at +0xC and the base, then tail-calls 0x08A5BC54(this, 0x14, 4).
GT_FUNCTION(0x08C3BDB0u, Class_08CD5E30_destroy_and_free, Void, (Game &game, Ptr<Object_08AB7190> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD5E30;
        gt_core_holder_destroy(game, address_of(self->fC));
        func_08A5BB5C(game, address_of(self->method_table));
    }
    free_memory(game, self);
}

// Constructor: base 0x08B1E334(this, key, a2 & 0xFF), vtable 0x08CD1DB8, field_14 = 0, then tail-calls 0x08B1E1C0(this).
GT_FUNCTION(0x08C3C1F4u, Class_08CD1DB8_construct_2, Void, (Game &game, Ptr<Object_08C1A28C> self, u32 key, u32 a2)) {
    {
        GT_FRAME(0x10u);
        Class_08CD9370_construct_4(game, pointer_cast<Object_08B1E11C>(self), key, a2 & 0xFFu);
        self->method_table = methods_08CD1DB8;
        self->f14 = 0u;
    }
    apply_item_if_enabled(game, self);
}

// Tail-calls virtual +8 of the object at this+0x14; returns 0 when there is none. self = this.
GT_FUNCTION(0x08C3CEDCu, call_child_third_method, Word, (Game &game, Ptr<Object_08C3CEDC> self)) {
    const Ptr<Object_08C3CEDC_child> child = self->f14;
    if (child == 0u) {
        return 0u;
    }
    const Ptr<Object_08C3CEDC_table> table = child->f0;
    low_word_before(game, table);
    return call_address(game, table->third_method, {child}).v0;
}

// Erases [first, end_of_range) from the buffer: moves the tail down and shrinks the length at +4 by the span in
// whole words. a0 = object, a1 = first, a2 = end of the erased range. Returns first.
GT_FUNCTION(0x08C3D0C8u, erase_range_3, Void, (Game &game, Ptr<Object_08C3D0C8> object, Ptr<u8> first, Ptr<u8> second)) {
    GT_FRAME(0x10u);
    gt_libc_memmove(game, first, second, object->end - second);
    const u32 span = (second - first) & ~3u;
    object->end = object->end - span;
}

} // namespace gt::game
