// Functions that share the helpers of this file.
#include "gt/globals/08CB6.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08A3.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"

namespace gt::game {

using namespace structured;

namespace {

u64 give_record_product_860(Game &game) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B3433C, local_0, 0u);
    u64 product = ~u64{0};
    if (signed_of(get_memory_stick_capacity(game, &local_0)) >= 0) {
        product = static_cast<u64>(local_0.f8) * local_0.fC * local_0.f4;
    }
    return product;
}

inline constexpr u32 lui_of(u32 address) { return (address + 0x8000u) & 0xFFFF0000u; }

} // namespace

// With a positive flag (a2) stores the number the source object (*a3) reports through virtual +0x54 in the float at +0x1C
// of the current object; otherwise makes a new float object from that field and puts it in the holder a0.
GT_FUNCTION(0x08A394CCu, mProgress_offset, Void, (Game &game, u32 out, u32 holder_source, u32 flag, Ptr<Object_08A394CC_3> source)) {
    const s32 set = signed_of(flag);
    GT_FRAME(0x20u);
    if (set > 0) {
        GT_LOCAL(u32, holder, 8u);
        mProgress_holder_from_2(game, &holder, holder_source);
        const Ptr<Object_08A394CC_object> object = holder;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08A394CC_node> node = source->node;
        if (node == 0u) gt_core_null_object_check(game);
        const u32 getter = node->f0->f54;
        object->f1C = call_pointer(game, getter, {node}).f0;
        gt_core_holder_destroy(game, &holder);
    } else {
        GT_LOCAL(u32, holder, 0u);
        GT_LOCAL(u32, result, 4u);
        mProgress_holder_from_2(game, &holder, holder_source);
        const Ptr<Object_08A394CC_object_v2> object = holder;
        if (object == 0u) gt_core_null_object_check(game);
        adhoc_new_float_object(game, address_of(result), object->f1C);
        const u32 formatted = result;
        if (out != address_of(result)) gt_core_holder_reset(game, out, formatted);
        gt_core_holder_destroy(game, &result);
        gt_core_holder_destroy(game, &holder);
    }
}

// Returns the 64-bit product of three words of the record filled by 0x08B3433C, or -1 when it fails.
GT_FUNCTION(0x08B343D0u, get_storage_byte_count, DoubleWord, (Game &game)) {
    return give_record_product_860(game);
}

// Returns the 64-bit product of three words of the record filled by 0x08B3433C, or -1 when it fails.
GT_FUNCTION(0x08B34430u, get_storage_byte_count_2, DoubleWord, (Game &game)) {
    return give_record_product_860(game);
}

// compute_sine_cosine(f12 = angle, s_out, c_out): sine and cosine of the angle by a polynomial (coefficients at 0x08CB69B0) on
// the VFPU, the angle first reduced against pi/2, pi, 1/pi and 2pi (vcst). One VFPU instruction a line, prefixes
// (vpfxt) included, as the asm runs them; S000 is stored to s_out and S001 to c_out.
GT_FUNCTION(0x08B498ACu, compute_sine_cosine, Word, (Game &game, u32 sin_out, Ptr<float> cos_out, float angle)) {
    gt::vfpu::constant(game.ctx, 0x01u, 1u, 8u);
    gt::vfpu::load_half(game.ctx, 0x40u, 0x3800u);
    gt::vfpu::constant(game.ctx, 0x21u, 1u, 9u);
    gt::vfpu::move_to(game.ctx, bits_of(angle), 0x20u);
    gt::vfpu::constant(game.ctx, 0x41u, 1u, 6u);
    gt::vfpu::constant(game.ctx, 0x61u, 1u, 15u);
    gt::vfpu::binary(game.ctx, gt::vfpu::Binary::Sub, 0x00u, 0x20u, 0x01u, 1u);
    gt::vfpu::binary(game.ctx, gt::vfpu::Binary::Mul, 0x41u, 0x41u, 0x40u, 1u);
    gt::vfpu::load_quad(game.rt, game.ctx, 0x02u, lui_of(data_sine_cosine_constants) + 0x69B0u);
    gt::vfpu::unary(game.ctx, 1u, 0x00u, 0x00u, 2u);
    gt::vfpu::scale(game.ctx, 0x40u, 0x00u, 0x41u, 2u);
    gt::vfpu::float_to_int(game.ctx, 17u, 0x40u, 0x40u, 0u, 2u);
    gt::vfpu::int_to_float(game.ctx, 0x40u, 0x40u, 0u, 2u);
    gt::vfpu::scale(game.ctx, 0x40u, 0x40u, 0x61u, 2u);
    gt::vfpu::prefix(game.ctx, 1u, 0xE5u);
    gt::vfpu::binary(game.ctx, gt::vfpu::Binary::Sub, 0x00u, 0x00u, 0x01u, 2u);
    gt::vfpu::binary(game.ctx, gt::vfpu::Binary::Sub, 0x00u, 0x00u, 0x40u, 2u);
    gt::vfpu::unary(game.ctx, 1u, 0x00u, 0x00u, 2u);
    gt::vfpu::prefix(game.ctx, 1u, 0xE0u);
    gt::vfpu::binary(game.ctx, gt::vfpu::Binary::Sub, 0x00u, 0x00u, 0x01u, 2u);
    gt::vfpu::binary(game.ctx, gt::vfpu::Binary::Mul, 0x01u, 0x00u, 0x00u, 2u);
    gt::vfpu::scale(game.ctx, 0x40u, 0x01u, 0x62u, 2u);
    gt::vfpu::binary(game.ctx, gt::vfpu::Binary::Mul, 0x41u, 0x01u, 0x00u, 2u);
    gt::vfpu::prefix(game.ctx, 1u, 0xE0u);
    gt::vfpu::binary(game.ctx, gt::vfpu::Binary::Add, 0x40u, 0x40u, 0x42u, 2u);
    gt::vfpu::binary(game.ctx, gt::vfpu::Binary::Mul, 0x40u, 0x40u, 0x01u, 2u);
    gt::vfpu::prefix(game.ctx, 1u, 0xE5u);
    gt::vfpu::binary(game.ctx, gt::vfpu::Binary::Add, 0x40u, 0x40u, 0x02u, 2u);
    gt::vfpu::binary(game.ctx, gt::vfpu::Binary::Mul, 0x40u, 0x40u, 0x01u, 2u);
    gt::vfpu::prefix(game.ctx, 1u, 0xE0u);
    gt::vfpu::binary(game.ctx, gt::vfpu::Binary::Add, 0x40u, 0x40u, 0x02u, 2u);
    gt::vfpu::binary(game.ctx, gt::vfpu::Binary::Mul, 0x40u, 0x40u, 0x41u, 2u);
    gt::vfpu::binary(game.ctx, gt::vfpu::Binary::Add, 0x00u, 0x40u, 0x00u, 2u);
    gt::vfpu::store_scalar(game.rt, game.ctx, 0x00u, sin_out);
    gt::vfpu::store_scalar(game.rt, game.ctx, 0x20u, cos_out);
    return lui_of(data_sine_cosine_constants);
}

// `floorf` by bit masks: below 1 in magnitude it answers +0, -0 or -1 depending on the sign and the magnitude,
// an integral value comes back unchanged, a fraction is cleared (magnitude increased by one unit when the
// value is negative), and a NaN or infinity is doubled and returned.
GT_FUNCTION(0x08B663B4u, floor_float_2, Float, (Game &game, float x)) {
    const u32 bits = bits_of(x);
    const u32 magnitude = bits << 1u >> 1u;
    const s32 exponent = static_cast<s32>(magnitude >> 23) - 0x7F;
    const float guard_constant = g_floor_guard_constant;
    if (exponent >= 0x17) {
        if (0x7F7FFFFFu < magnitude) return x + x;
        return x;
    }
    u32 result = bits;
    if (exponent < 0) {
        if (0.0f < x + guard_constant) {
            if (static_cast<s32>(bits) < 0) result = magnitude == 0u ? bits : 0xBF800000u;
            else result = 0u;
        }
    } else {
        const u32 mask = 0x007FFFFFu >> exponent;
        if ((bits & mask) != 0u && 0.0f < x + guard_constant) {
            u32 rounded = bits;
            if (static_cast<s32>(bits) < 0) rounded += 0x00800000u >> exponent;
            result = rounded & ~mask;
        }
    }
    return float_of(result);
}

} // namespace gt::game
