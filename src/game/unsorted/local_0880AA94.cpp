// Functions that share the helpers of this file.
#include "gt/types/car_physics.hpp"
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
GT_FUNCTION(0x0880AA94u, func_0880AA94, Void, (Game &game, u32 object)) {
    put8(game, object + 8u, 0u);
    for (u32 i = 0u; i < 4u; ++i) put(game, object + 0xCu + 4u * i, 0u);
}

// Calls the hook at self + 0x34 (if set) with (second, third, *(self + 0x38)); v0 is self either way.
GT_FUNCTION(0x088A1538u, func_088A1538, Word, (Game &game, u32 self, u32 second, u32 third)) {
    const u32 hook = word(game, self + 0x34u);
    if (hook == 0u) return self;
    low_word_before(game, self);
    return call_address(game, hook, {second, third, word(game, self + 0x38u)}).v0;
}

// Clears three words at +0x7C and three words at +0x8C.
GT_FUNCTION(0x089593B8u, func_089593B8, Void, (Game &game, Ptr<Object_089593B8> object)) {
    for (u32 i = 0u; i < 3u; ++i) {
        object->f7C[i] = 0.0f;
        object->f8C[i] = 0.0f;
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
GT_FUNCTION(0x089772F4u, func_089772F4, Void, (Game &game, u32 object, u32 first, u32 second, u32 third, u32 fourth)) {
    put(game, first, word(game, object + 0x1C8u));
    put(game, second, word(game, object + 0x1CCu));
    put(game, third, word(game, object + 0x1D0u));
    put(game, fourth, word(game, object + 0x1D4u));
}

// Picks one of two vectors (and its factor) by the flag at +0xC8 and applies it.
GT_FUNCTION(0x089C1A88u, func_089C1A88, Word, (Game &game, u32 self)) {
    if (u8_at(game, self + 0xC8u) == 0u) {
        return func_089C1A1C(game, self, self + 0x80u, 1.0f);
    }
    return func_089C1A1C(game, self, self + 0x90u, float_at(game, self + 0xA0u));
}

// Picks one of two vectors (and its factor) by the flag at +0xC8 and applies it.
GT_FUNCTION(0x089C1AB0u, func_089C1AB0, Word, (Game &game, u32 self)) {
    if (u8_at(game, self + 0xC8u) == 0u) {
        return func_089C1A1C(game, self, self + 0x90u, float_at(game, self + 0xA0u));
    }
    return func_089C1A1C(game, self, self + 0x80u, 1.0f);
}

// Calls the virtual slot +0x44 of the object at *(a0), with (that object, a0); answers 0 when a0 or *(a0) is null.
GT_FUNCTION(0x08ABCA48u, func_08ABCA48, Word, (Game &game, u32 holder)) {
    if (holder == 0u) return 0u;
    const u32 object = word(game, holder);
    if (object == 0u) return 0u;
    const u32 table = word(game, object);
    low_word_before(game, table);
    return call_address(game, word(game, table + 0x44u), {object, holder}).v0;
}

// Advances the linear congruential word at a0 by one step and returns 15 bits from bit 12 on.
GT_FUNCTION(0x08AD9E08u, func_08AD9E08, Word, (Game &game, u32 state)) {
    const s64 product = static_cast<s64>(s32_at(game, state)) * 0x19660Du;
    const u32 next = static_cast<u32>(product) + 1u;
    put(game, state, next);
    return (next >> 12) & 0x7FFFu;
}

// Gets the singleton record from 0x08B200F0 and tail-calls its vtable slot 8 with the record as a0.
GT_FUNCTION(0x08B20168u, func_08B20168, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 record = func_08B200F0(game);
    const u32 table = word(game, record);
    const u32 target = word(game, table + 8u);
    frame.close();
    low_word_before(game, record);
    high_word_before(game, table);
    return call_address(game, target, {record}).v0;
}

// func_08BAE364(to, from): to = -from (three floats).
GT_FUNCTION(0x08BAE364u, func_08BAE364, Void, (Game &game, u32 to, u32 from)) {
    for (u32 i = 0u; i < 3u; ++i) put_float(game, to + 4u * i, -float_at(game, from + 4u * i));
}

// func_08BBBE68(to, from): copies four floats.
GT_FUNCTION(0x08BBBE68u, func_08BBBE68, Void, (Game &game, u32 to, u32 from)) {
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 bits = word(game, from + 4u * i);
        put(game, to + 4u * i, bits);
    }
}

} // namespace gt::game
