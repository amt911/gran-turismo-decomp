// Functions that share the helpers of this file.
#include "gt/types/0880.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/0895.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08B2.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"


namespace gt::game {

using namespace structured;

namespace {

namespace vfpu {
inline u32 read_scalar_bits(auto &context, u32 index) { return context.vfpu_scalar_bits(index); }
} // namespace vfpu

} // namespace

// Clears the byte at +8 and the four words starting at +0xC.
GT_FUNCTION(0x0880AA94u, clear_flag_and_slots, Void, (Game &game, Ptr<Object_0880AA94> object)) {
    object->f8 = 0u;
    for (u32 i = 0u; i < 4u; ++i) object->slots[i] = 0u;
}

// Calls the hook at self + 0x34 (if set) with (second, third, *(self + 0x38)); v0 is self either way.
GT_FUNCTION(0x088A1538u, Class_08CC2800_invoke_hook_if_set, Word, (Game &game, Ptr<Object_08891080_2> self, u32 second, u32 third)) {
    const u32 hook = self->hook;
    if (hook == 0u) return self;
    low_word_before(game, self);
    return call_address(game, hook, {second, third, self->hook_context}).v0;
}

// Clears three words at +0x7C and three words at +0x8C.
GT_FUNCTION(0x089593B8u, clear_two_word_triples, Void, (Game &game, Ptr<Object_089593B8> object)) {
    for (u32 i = 0u; i < 3u; ++i) {
        object->f7C[i] = 0u;
        object->f8C[i] = 0u;
    }
}

// The color packers (the VFPU holds a vector of four floats): clamp to 0..1 (vsat0), scale by 255, convert (toward zero or to the
// nearest) with 23 fractional bits, pack the four bytes (vi2uc) and move the word to v0.
// 0x0896422C: the vector comes from the four floats at a0.
GT_FUNCTION(0x0896422Cu, pack_color, Word, (Game &game, u32 color)) {
    ::gt::vfpu::load_quad(game.rt, game.ctx, 0x00u, color);
    ::gt::vfpu::unary(game.ctx, 4u, 0x00u, 0x00u, 4u);
    ::gt::vfpu::move_to(game.ctx, 0x437F0000u, 0x01u);
    ::gt::vfpu::scale(game.ctx, 0x00u, 0x00u, 0x01u, 4u);
    ::gt::vfpu::float_to_int(game.ctx, 17u, 0x00u, 0x00u, 23u, 4u);
    ::gt::vfpu::pack_ints(game.ctx, 0u, 0x00u, 0x00u, 4u);
    return vfpu::read_scalar_bits(game.ctx, 0x00u);
}

// Copies the four floats at object+0x1C8..0x1D4 to the four pointer arguments that follow the object.
GT_FUNCTION(0x089772F4u, get_projection_area, Void, (Game &game, Ptr<Object_089772F4> object, Ptr<Object_089772F4_1> first, Ptr<Object_089772F4_2> second, Ptr<Object_089772F4_3> third, Ptr<Object_089772F4_4> fourth)) {
    first->f0 = object->f1C8;
    second->f0 = object->f1CC;
    third->f0 = object->f1D0;
    fourth->f0 = object->f1D4;
}

// Picks one of two vectors (and its factor) by the flag at +0xC8 and applies it.
GT_FUNCTION(0x089C1A88u, mMoveActor_apply_opposite_state_box, Word, (Game &game, Ptr<mMoveActor> self)) {
    if (self->use_offset == 0u) {
        return set_box_and_reset_state(game, self, address_of(self->base_box), 1.0f);
    }
    return set_box_and_reset_state(game, self, address_of(self->scaled_box), self->factor);
}

// Picks one of two vectors (and its factor) by the flag at +0xC8 and applies it.
GT_FUNCTION(0x089C1AB0u, mMoveActor_apply_state_box, Word, (Game &game, Ptr<mMoveActor> self)) {
    if (self->use_offset == 0u) {
        return set_box_and_reset_state(game, self, address_of(self->scaled_box), self->factor);
    }
    return set_box_and_reset_state(game, self, address_of(self->base_box), 1.0f);
}

// Calls the virtual slot +0x44 of the object at *(a0), with (that object, a0); answers 0 when a0 or *(a0) is null.
GT_FUNCTION(0x08ABCA48u, get_group_count, Word, (Game &game, Ptr<Object_08ABCA48> holder)) {
    if (holder == 0u) return 0u;
    const Ptr<Object_08ABCA48_object> object = holder->f0;
    if (object == 0u) return 0u;
    const Ptr<Object_08ABCA48_table> table = object->method_table;
    low_word_before(game, table);
    return call_address(game, table->method, {object, holder}).v0;
}

// Advances the linear congruential word at a0 by one step and returns 15 bits from bit 12 on.
GT_FUNCTION(0x08AD9E08u, generate_random_number, Word, (Game &game, Ptr<Object_08AD9E08> state)) {
    const s64 product = static_cast<s64>(signed_of(state->f0)) * 0x19660Du;
    const u32 next = static_cast<u32>(product) + 1u;
    state->f0 = next;
    return (next >> 12) & 0x7FFFu;
}

// Gets the singleton record from 0x08B200F0 and tail-calls its vtable slot 8 with the record as a0.
GT_FUNCTION(0x08B20168u, call_instance_first_method_2, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B20168_record> record = get_instance_with_methods_08_2(game);
    const Ptr<Object_08B20168_table> table = record->table;
    const u32 target = table->f8;
    frame.close();
    low_word_before(game, record);
    high_word_before(game, table);
    return call_address(game, target, {record}).v0;
}

// negate_vector3(to, from): to = -from (three floats).
GT_FUNCTION(0x08BAE364u, negate_vector3, Void, (Game &game, Ptr<float> to, Ptr<float> from)) {
    for (u32 i = 0u; i < 3u; ++i) to[i] = -from[i];
}

// copy_four_floats_2(to, from): copies four floats.
GT_FUNCTION(0x08BBBE68u, copy_four_floats_2, Void, (Game &game, Ptr<u32> to, Ptr<u32> from)) {
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 bits = from[i];
        to[i] = bits;
    }
}

} // namespace gt::game
