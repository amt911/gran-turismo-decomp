// Structured rewrites of functions from 08AD11E4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD6.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Three-vector geometry helper (a0 = vector, a1 = second vector, a3 = third vector): copies the vector to the frame, normalises
// it through 0x08B4AA68 and 0x08B4A720 (f20 = sqrt of its length), dots it with a1 and a3 (0x08B4A9A0, f21 = the first dot);
// returns (343.3 * f20 - min(343.3 * f20, f21)) / (343.3 * f20 - a3 dot), or 0x7F7FFFFF when that denominator is below zero.
GT_FUNCTION(0x08AD11E4u, compute_geometry_interpolation_ratio, Float, (Game &game, Ptr<Vector3> vector, Ptr<Vector3> second, Ptr<float> a2, Ptr<Vector3> third)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Vector3, buffer, 0u);
    buffer.y = vector->y;
    buffer.z = vector->z;
    buffer.x = vector->x;
    subtract_vector3(game, &buffer.x, &buffer.x, a2);
    const float length = std::sqrt(get_squared_length_vector3(game, &buffer));
    const float dot_second = dot_vector3(game, &buffer, second);
    const float dot_third = dot_vector3(game, &buffer, third);
    const float reach = psp_mul(length, float_of(0x43ABA666u));
    const float denominator = reach - dot_third;
    float inner = dot_second;
    if (reach < dot_second) inner = reach;
    const float numerator = reach - inner;
    float out = float_of(0x7F7FFFFFu);
    if (0.0f <= denominator) out = numerator / denominator;
    return out;
}

// Initialises the object (a0): resets its members, sets the float defaults and flags, allocates the 0x80 x 0x18 table at +0x29C
// (vtable 0x08D77268, registered once through 0x08B6441C), builds the members at +0x2A4 and +0x40B0 and the float at +0x240.
GT_FUNCTION(0x08AD31E0u, initialize_members, Void, (Game &game, Ptr<Object_08AD1528> self)) {
    constexpr u32 kTable = &g_voice_pool_object;
    constexpr u32 kFlag = &g_voice_pool_object_is_ready;
    GT_FRAME(0x20u);
    const Ptr<Object_08AD31E0_member> member = address_of(self->member);
    reset_matrices(game, self);
    reset_08ad1528_record_fields(game, address_of(self->f1D0));
    self->f260 = 50.0f;
    self->f268 = 1.0f;
    self->f250 = 1.0f;
    self->f254 = 1.0f;
    self->f258 = 1.0f;
    self->f25C = 1.0f;
    self->f264 = 1.0f;
    self->f27A = 1u;
    self->f26C = 0u;
    self->f270 = 0u;
    self->f272 = 0u;
    self->f274 = 0u;
    self->f276 = 0u;
    self->f278 = 0u;
    self->f279 = 0u;
    reset_to_default_values_2(game, address_of(self->f27C));
    const Ptr<Object_08AD6AB8> allocation = static_cast<u32>(operator_new(game, 0xA0u));
    initialize_voice_pool(game, allocation, 0x80u, 0x18u);
    member->allocation = allocation;
    if (s8_at(game, kFlag) == 0) {
        if (static_cast<u32>(cxa_guard_acquire(game, kFlag)) != 0u) {
            put(game, kTable, methods_08CD6CF0);
            cxa_guard_release(game, kFlag);
        }
    }
    member->table = kTable;
    func_08C3DECC(game, address_of(self->f2A4));
    LightMutex_create(game, address_of(self->mutex));
    self->f1D0.f70 = std::bit_cast<u32>(1.0f);
}

// Forwards (a0, a1) to 0x08AD3A8C(context, a0, a1, context) with the global context at 0x08D404CC; returns 0 when it is null.
GT_FUNCTION(0x08AD3CB0u, get_record_from_global_table, Word, (Game &game, u32 first, u32 second)) {
    const Ptr<Object_08AD393C> context = g_global_record_table;
    if (context == 0u) {
        return 0u;
    }
    return get_record_from_table(game, context, first, second);
}

// Calls the virtual function at slot 0x64 of the object (a0), then tail-calls the one at slot 0x1C with the same object.
GT_FUNCTION(0x08AD430Cu, call_virtuals_64_and_1c, Word, (Game &game, u32 object)) {
    {
        GT_FRAME(0x10u);
        call_virtual(game, object, 0x64u, {object});
    }
    return call_slot(game, object, 0x1Cu, {object}).v0;
}

// Calls the virtual function at slot 0x24 of the object (a0), then tail-calls the one at slot 0x6C with the same object.
GT_FUNCTION(0x08AD4388u, call_virtuals_24_and_6c, Word, (Game &game, u32 object)) {
    {
        GT_FRAME(0x10u);
        call_virtual(game, object, 0x24u, {object});
    }
    return call_slot(game, object, 0x6Cu, {object}).v0;
}

// Builds the table at the object (a0): this[0] = 1.0f, the halfwords +4 = count (a1) and +6 = half (a2), 0x08AD6854(this + 8, 0x38,
// count), clears +0x34..+0x3C; for a count above 0x1FFFFFFF calls 0x08B5A9C8; allocates count * 8 bytes at +0x34 / +0x38 /
// +0x3C, runs 0x08C3E1CC(block, count, frame + 8, frame) and 0x08B2AE10 on the six blocks from +0x40 to +0x90.
GT_FUNCTION(0x08AD6AB8u, initialize_voice_pool, Void, (Game &game, Ptr<Object_08AD6AB8> self, u32 count, u32 half)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08C3E19C_2, local_8, 8u);
    self->half = half;
    self->f0 = 1.0f;
    self->count = count;
    create_element_pool_2(game, address_of(self->element_pool), 0x38u, count);
    self->f34 = 0u;
    self->f38 = 0u;
    self->f3C = 0u;
    if (0x1FFFFFFFu < count) throw_bad_alloc(game);
    const u32 bytes = count * 8u;
    const u32 block = static_cast<u32>(operator_new(game, bytes));
    self->f3C = block + bytes;
    self->f34 = block;
    self->f38 = block;
    local_8.high = 0u;
    local_8.low = 0u;
    func_08C3E1CC(game, block, count, &local_8);
    const u32 begin = self->f34;
    self->f38 = bytes + begin;
    construct_bitset_for_pool(game, address_of(self->f40), count);
    for (u32 offset = 0x50u; offset <= 0x90u; offset += 0x10u) construct_bitset_for_pool(game, self + offset, count);
}

// Calls 0x08AD7E28(a0, a1, a2, flag & 0xFF), then tail-calls 0x08AD7EB0 with the same four arguments.
GT_FUNCTION(0x08AD800Cu, update_entry_level_and_crossfade, Void, (Game &game, Ptr<Object_08AD7E28> first, u32 second, u32 third, u32 flag)) {
    {
        GT_FRAME(0x20u);
        compute_level_scaled_entry_value(game, first, second, third);
    }
    compute_crossfade_amplitude(game, first, second, third);
}

} // namespace gt::game
