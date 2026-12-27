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
GT_FUNCTION(0x0880AA94u, func_0880AA94, Void, (Game &game, Ptr<Object_0880AA94> object)) {
    object->f8 = 0u;
    for (u32 i = 0u; i < 4u; ++i) object->fC[i] = 0u;
}

// Calls the hook at self + 0x34 (if set) with (second, third, *(self + 0x38)); v0 is self either way.
GT_FUNCTION(0x088A1538u, func_088A1538, Word, (Game &game, Ptr<Object_08891080_2> self, u32 second, u32 third)) {
    const u32 hook = self->f34;
    if (hook == 0u) return self;
    low_word_before(game, self);
    return call_address(game, hook, {second, third, self->f38}).v0;
}

// Clears three words at +0x7C and three words at +0x8C.
GT_FUNCTION(0x089593B8u, func_089593B8, Void, (Game &game, Ptr<Object_089593B8> object)) {
    for (u32 i = 0u; i < 3u; ++i) {
        object->f7C[i] = 0u;
        object->f8C[i] = 0u;
    }
}

// The color packers (the VFPU holds a vector of four floats): clamp to 0..1 (vsat0), scale by 255, convert (toward zero or to the
// nearest) with 23 fractional bits, pack the four bytes (vi2uc) and move the word to v0.
// 0x0896422C: the vector comes from the four floats at a0.
GT_FUNCTION(0x0896422Cu, func_0896422C, Word, (Game &game, u32 color)) {
    ::gt::vfpu::load_quad(game.rt, game.ctx, 0x00u, color);
    ::gt::vfpu::unary(game.ctx, 4u, 0x00u, 0x00u, 4u);
    ::gt::vfpu::move_to(game.ctx, 0x437F0000u, 0x01u);
    ::gt::vfpu::scale(game.ctx, 0x00u, 0x00u, 0x01u, 4u);
    ::gt::vfpu::float_to_int(game.ctx, 17u, 0x00u, 0x00u, 23u, 4u);
    ::gt::vfpu::pack_ints(game.ctx, 0u, 0x00u, 0x00u, 4u);
    return vfpu::read_scalar_bits(game.ctx, 0x00u);
}

// Copies the four floats at object+0x1C8..0x1D4 to the four pointer arguments that follow the object.
GT_FUNCTION(0x089772F4u, func_089772F4, Void, (Game &game, Ptr<Object_089772F4> object, Ptr<Object_089772F4_1> first, Ptr<Object_089772F4_2> second, Ptr<Object_089772F4_3> third, Ptr<Object_089772F4_4> fourth)) {
    first->f0 = object->f1C8;
    second->f0 = object->f1CC;
    third->f0 = object->f1D0;
    fourth->f0 = object->f1D4;
}

// Picks one of two vectors (and its factor) by the flag at +0xC8 and applies it.
GT_FUNCTION(0x089C1A88u, func_089C1A88, Word, (Game &game, Ptr<Object_089C172C> self)) {
    if (self->fC8 == 0u) {
        return func_089C1A1C(game, self, address_of(self->f80), 1.0f);
    }
    return func_089C1A1C(game, self, address_of(self->f90), self->fA0);
}

// Picks one of two vectors (and its factor) by the flag at +0xC8 and applies it.
GT_FUNCTION(0x089C1AB0u, func_089C1AB0, Word, (Game &game, Ptr<Object_089C172C> self)) {
    if (self->fC8 == 0u) {
        return func_089C1A1C(game, self, address_of(self->f90), self->fA0);
    }
    return func_089C1A1C(game, self, address_of(self->f80), 1.0f);
}

// Calls the virtual slot +0x44 of the object at *(a0), with (that object, a0); answers 0 when a0 or *(a0) is null.
GT_FUNCTION(0x08ABCA48u, func_08ABCA48, Word, (Game &game, Ptr<Object_08ABCA48> holder)) {
    if (holder == 0u) return 0u;
    const Ptr<Object_08ABCA48_object> object = holder->f0;
    if (object == 0u) return 0u;
    const Ptr<Object_08ABCA48_table> table = object->f0;
    low_word_before(game, table);
    return call_address(game, table->f44, {object, holder}).v0;
}

// Advances the linear congruential word at a0 by one step and returns 15 bits from bit 12 on.
GT_FUNCTION(0x08AD9E08u, func_08AD9E08, Word, (Game &game, Ptr<Object_08AD9E08> state)) {
    const s64 product = static_cast<s64>(signed_of(state->f0)) * 0x19660Du;
    const u32 next = static_cast<u32>(product) + 1u;
    state->f0 = next;
    return (next >> 12) & 0x7FFFu;
}

// Gets the singleton record from 0x08B200F0 and tail-calls its vtable slot 8 with the record as a0.
GT_FUNCTION(0x08B20168u, func_08B20168, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_08B20168_record> record = func_08B200F0(game);
    const Ptr<Object_08B20168_table> table = record->f0;
    const u32 target = table->f8;
    frame.close();
    low_word_before(game, record);
    high_word_before(game, table);
    return call_address(game, target, {record}).v0;
}

// func_08BAE364(to, from): to = -from (three floats).
GT_FUNCTION(0x08BAE364u, func_08BAE364, Void, (Game &game, Ptr<float> to, Ptr<float> from)) {
    for (u32 i = 0u; i < 3u; ++i) to[i] = -from[i];
}

// func_08BBBE68(to, from): copies four floats.
GT_FUNCTION(0x08BBBE68u, func_08BBBE68, Void, (Game &game, Ptr<u32> to, Ptr<u32> from)) {
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 bits = from[i];
        to[i] = bits;
    }
}

} // namespace gt::game
