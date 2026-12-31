// Functions that share the helpers of this file.
#include "gt/globals/08CB6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"


namespace gt::game {

using namespace structured;

namespace {

inline constexpr u32 lui_of(u32 address) { return (address + 0x8000u) & 0xFFFF0000u; }

// vscl where the scalar is the destination operand of the multiply, as the original compiles it (both NaNs give the scalar).
inline void scale_with_scalar(Game &game, u32 destination, u32 source, u32 scalar, u32 length) {
    auto &context = (game).ctx;
    float from[4]{}, scalar_value[4]{};
    context.read_vfpu_vector_with_source_prefix(from, source, length, 0u);
    scalar_value[0] = float_of(context.vfpu_scalar_bits(scalar & 0x7Fu));
    const u32 original_prefix = context.vfpu_ctrl[1];
    context.vfpu_ctrl[1] = original_prefix & ~0xFFu;
    context.apply_vfpu_source_prefix(scalar_value, length, 1u);
    context.vfpu_ctrl[1] = original_prefix;
    float result[4]{};
    for (u32 lane = 0u; lane < length; ++lane) {
        const u32 source_bits = bits_of(from[lane]);
        const u32 scalar_bits = bits_of(scalar_value[lane]);
        const bool source_nan = (source_bits & 0x7F800000u) == 0x7F800000u && (source_bits & 0x007FFFFFu) != 0u;
        const bool scalar_nan = (scalar_bits & 0x7F800000u) == 0x7F800000u && (scalar_bits & 0x007FFFFFu) != 0u;
        if (source_nan && scalar_nan)
            result[lane] = float_of((lane == 0u ? scalar_bits : source_bits) | 0x00400000u);
        else
            result[lane] = from[lane] * scalar_value[lane];
    }
    context.write_vfpu_vector_with_destination_prefix(result, destination, length);
}

// Binary vector operation where the source is the destination operand of the host instruction (both NaNs give the source).
inline void binary_from_source(Game &game, vfpu::Binary operation, u32 destination, u32 source, u32 target, u32 length) {
    auto &context = (game).ctx;
    float from[4]{}, against[4]{}, result[4]{};
    context.read_vfpu_vector_with_source_prefix(from, source, length, 0u);
    context.read_vfpu_vector_with_source_prefix(against, target, length, 1u);
    for (u32 lane = 0u; lane < length; ++lane) {
        const u32 source_bits = bits_of(from[lane]);
        const u32 target_bits = bits_of(against[lane]);
        const bool source_nan = (source_bits & 0x7F800000u) == 0x7F800000u && (source_bits & 0x007FFFFFu) != 0u;
        const bool target_nan = (target_bits & 0x7F800000u) == 0x7F800000u && (target_bits & 0x007FFFFFu) != 0u;
        if (source_nan && target_nan) {
            result[lane] = float_of(source_bits | 0x00400000u);
        } else {
            switch (operation) {
            case vfpu::Binary::Add: result[lane] = from[lane] + against[lane]; break;
            case vfpu::Binary::Sub: result[lane] = from[lane] - against[lane]; break;
            case vfpu::Binary::Mul: result[lane] = from[lane] * against[lane]; break;
            default: result[lane] = from[lane] / against[lane]; break;
            }
        }
    }
    context.write_vfpu_vector_with_destination_prefix(result, destination, length);
}

// build_rotation_y helper: starts the rotation about the second axis from `angle` (f12), optionally loading the
// input matrix `matrix`; the trig coefficients are at `coefficients`. Leaves v0 as lui_of(coefficients).
void rotation_start(Game &game, u32 matrix, float angle, u32 coefficients, bool load_matrix = true) {
    low_word_before(game, bits_of(angle));
    vfpu::constant(game.ctx, 0x00u, 1u, 8u);
    vfpu::load_half(game.ctx, 0x44u, 0x3800u);
    vfpu::constant(game.ctx, 0x20u, 1u, 9u);
    vfpu::move_to(game.ctx, bits_of(angle), 0x24u);
    vfpu::constant(game.ctx, 0x40u, 1u, 6u);
    vfpu::constant(game.ctx, 0x60u, 1u, 15u);
    binary_from_source(game, vfpu::Binary::Sub, 0x04u, 0x24u, 0x00u, 1u);
    binary_from_source(game, vfpu::Binary::Mul, 0x40u, 0x40u, 0x44u, 1u);
    low_word_before(game, lui_of(coefficients));
    if (load_matrix)
        for (u32 column = 0u; column < 4u; ++column)
            vfpu::load_quad(game.rt, game.ctx, 8u + column, matrix + 0x10u * column);
    vfpu::load_quad(game.rt, game.ctx, 0x01u, coefficients);
    vfpu::unary(game.ctx, 1u, 0x04u, 0x04u, 2u);
    vfpu::scale(game.ctx, 0x44u, 0x04u, 0x40u, 2u);
    vfpu::float_to_int(game.ctx, 17u, 0x44u, 0x44u, 0u, 2u);
    vfpu::int_to_float(game.ctx, 0x44u, 0x44u, 0u, 2u);
    vfpu::scale(game.ctx, 0x44u, 0x44u, 0x60u, 2u);
    vfpu::prefix(game.ctx, 1u, 0xE5u);
    binary_from_source(game, vfpu::Binary::Sub, 0x04u, 0x04u, 0x00u, 2u);
    binary_from_source(game, vfpu::Binary::Sub, 0x04u, 0x04u, 0x44u, 2u);
    vfpu::unary(game.ctx, 1u, 0x04u, 0x04u, 2u);
    vfpu::prefix(game.ctx, 1u, 0xE0u);
    binary_from_source(game, vfpu::Binary::Sub, 0x04u, 0x04u, 0x00u, 2u);
    binary_from_source(game, vfpu::Binary::Mul, 0x00u, 0x04u, 0x04u, 2u);
    scale_with_scalar(game, 0x44u, 0x00u, 0x61u, 2u);
    binary_from_source(game, vfpu::Binary::Mul, 0x40u, 0x00u, 0x04u, 2u);
    vfpu::prefix(game.ctx, 1u, 0xE0u);
    binary_from_source(game, vfpu::Binary::Add, 0x44u, 0x44u, 0x41u, 2u);
    binary_from_source(game, vfpu::Binary::Mul, 0x44u, 0x44u, 0x00u, 2u);
    vfpu::prefix(game.ctx, 1u, 0xE5u);
    binary_from_source(game, vfpu::Binary::Add, 0x44u, 0x44u, 0x01u, 2u);
    binary_from_source(game, vfpu::Binary::Mul, 0x44u, 0x44u, 0x00u, 2u);
    vfpu::prefix(game.ctx, 1u, 0xE0u);
    binary_from_source(game, vfpu::Binary::Add, 0x44u, 0x44u, 0x01u, 2u);
    binary_from_source(game, vfpu::Binary::Mul, 0x44u, 0x44u, 0x40u, 2u);
}

} // namespace

// 0x08B3177C (self): while the field at +0xC is not negative, either restarts (state 8) when the stored 64-bit
// time is stale / more than 10 s away, or goes on with the update at 0x08B31600.
GT_FUNCTION(0x08B3177Cu, update_matching_session, Void, (Game &game, Ptr<Object_08B2F44C> self)) {
    GT_FRAME(0x10u);
    const u32 state = self->matching_id;
    if (static_cast<s32>(state) < 0) return;
    const u32 pending = self->pending;
    const u32 lock = self + 0x8FCu;
    if (pending != 0u) {
        self->pending = 0u;
        frame.close();
        func_08B3027C(game, self);
        return;
    }
    gt_libc_page_heap_heap_lock(game, lock);
    bool expired = false;
    if (self->is_enabled == 0u && signed_of(self->member_slots[14u].f88) < 0) {
        const u64 time = func_08B2E05C(game);
        const u32 low = static_cast<u32>(time);
        const s32 high = static_cast<s32>(time >> 32);
        const s32 limit_high = static_cast<s32>(self->member_slots[14u].f94);
        if (limit_high < high) {
            expired = true;
        } else if (limit_high == high) {
            expired = self->member_slots[14u].f90 < low;
        }
    }
    bool restart = expired;
    gt_libc_page_heap_heap_unlock(game, lock);
    if (!expired) {
        const u32 timed = self->is_timed;
        if (timed != 0u) {
            const u64 now = func_08B2E05C(game);
            const u32 now_low = static_cast<u32>(now);
            const u32 now_high = static_cast<u32>(now >> 32);
            const u32 start_low = self->start_low;
            const u32 start_high = self->start_high;
            u32 low = now_low - start_low;
            const u32 borrow = now_low < low ? 1u : 0u;
            u32 high = now_high - start_high - borrow;
            const u32 sign = static_cast<u32>(static_cast<s32>(high) >> 31);
            low ^= sign;
            high ^= sign;
            const u32 magnitude_low = low - sign;
            const u32 carry = low < magnitude_low ? 1u : 0u;
            const s32 magnitude_high = static_cast<s32>(high - sign - carry);
            if (magnitude_high > 0) {
                restart = true;
            } else if (magnitude_high == 0) {
                const u32 over = 0x00989680u < magnitude_low ? 1u : 0u;
                restart = over != 0u;
            }
        }
    }
    if (restart) {
        notify_event(game, self, 8u);
        frame.close();
        func_08B3027C(game, self);
        return;
    }
    frame.close();
    send_pending_slots(game, self);
}

// build_rotation_y(m, f12 = angle): m = the rotation by the angle about the second axis, built directly (the start of
// rotate_about_y without its input matrix; coefficients at 0x08CB69F0), stored C030, C000, C010, C020.
GT_FUNCTION(0x08B4F174u, build_rotation_y, Word, (Game &game, Ptr<Object_0886CBE8_1> matrix, float angle)) {
    rotation_start(game, matrix, angle, data_rotation_y_start_constants, false);
    binary_from_source(game, vfpu::Binary::Add, 0x04u, 0x44u, 0x04u, 2u);
    vfpu::prefix(game.ctx, 0u, 0x4A001u);
    vfpu::unary(game.ctx, 0u, 0x00u, 0x04u, 4u);
    vfpu::unit(game.ctx, 0x01u, 4u);
    vfpu::prefix(game.ctx, 0u, 0x0A010u);
    vfpu::unary(game.ctx, 0u, 0x02u, 0x04u, 4u);
    vfpu::unit(game.ctx, 0x03u, 4u);
    vfpu::store_quad(game.rt, game.ctx, 3u, matrix + 0x30u);
    vfpu::store_quad(game.rt, game.ctx, 0u, matrix);
    vfpu::store_quad(game.rt, game.ctx, 1u, matrix + 0x10u);
    vfpu::store_quad(game.rt, game.ctx, 2u, matrix + 0x20u);
    return lui_of(data_rotation_y_start_constants);
}

} // namespace gt::game
