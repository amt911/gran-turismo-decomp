// Functions that share the helpers of this file.
#include "gt/types/088C.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Float operations kept in the operand order of the original so NaN payloads travel the same way.
[[gnu::noinline]] float ordered_add(float left, float right) { return left + right; }
[[gnu::noinline]] float ordered_sub(float left, float right) { return left - right; }
[[gnu::noinline]] float ordered_mul(float left, float right) { return structured::psp_mul(left, right); }

} // namespace

// Stores value at +0x600 of the object returned by func_088CB360(index) for index 0..3; a0 is unused and returns the last object.
GT_FUNCTION(0x088CB474u, func_088CB474, Word, (Game &game, u32, u32 value)) {
    Frame frame(game, 0x10u);
    Ptr<Object_088CB474_result> object = 0u;
    for (u32 index = 0u; index != 4u; ++index) {
        object = func_088CB360(game, index);
        object->f600 = value;
    }
    return object;
}

// Sums weights[i] * (first[i]^2 + second[i]^2) over the byte count at object+0x149D, and returns (bias - sum) * scale + sum.
GT_FUNCTION(0x089424ECu, func_089424EC, Float, (Game &game, Ptr<CarRecord> object, u32 first, u32 second, u32 weights, float scale, float bias)) {
    const u32 count = object->f149D;
    float total = 0.0f;
    if (count != 0u) {
        u32 index = 0u;
        u32 offset = 0u;
        do {
            const float first_value = float_at(game, first + offset);
            const float second_value = float_at(game, second + offset);
            const float first_sq = ordered_mul(first_value, first_value);
            const float second_sq = ordered_mul(second_value, second_value);
            const float weight = float_at(game, weights + offset);
            ++index;
            offset += 4u;
            const float pair_sum = ordered_add(first_sq, second_sq);
            const float term = ordered_mul(pair_sum, weight);
            total = ordered_add(term, total);
        } while (count != index);
    }
    const float difference = ordered_sub(bias, total);
    const float scaled = ordered_mul(difference, scale);
    return ordered_add(total, scaled);
}

// Rotates the 2x2 matrix at a0 (rows of two floats at +0 and +0xC) by the angle in degrees; returns nothing.
GT_FUNCTION(0x089C3DF0u, func_089C3DF0, Void, (Game &game, Ptr<Object_089C3CF0> matrix, float degrees)) {
    const float radians = psp_mul(degrees, float_of(0x3C8EFA35u));
    Frame frame(game, 0x10u);
    put_float(game, frame.at(0u), radians);
    gt::vfpu::load_scalar(game.rt, game.ctx, 0x04u, frame.at(0u));
    gt::vfpu::constant(game.ctx, 0x24u, 1u, 5u);
    gt::vfpu::binary(game.ctx, gt::vfpu::Binary::Mul, 0x04u, 0x04u, 0x24u, 1u);
    gt::vfpu::rotation(game.ctx, 0x00u, 0x04u, 2u, 4u);
    gt::vfpu::rotation(game.ctx, 0x01u, 0x04u, 2u, 17u);
    gt::vfpu::matrix_move(game.ctx, 0x28u, 0x20u, 2u);
    gt::vfpu::load_scalar(game.rt, game.ctx, 0x04u, matrix);
    gt::vfpu::load_scalar(game.rt, game.ctx, 0x24u, matrix + 4u);
    gt::vfpu::load_scalar(game.rt, game.ctx, 0x05u, matrix + 0xCu);
    gt::vfpu::load_scalar(game.rt, game.ctx, 0x25u, matrix + 0x10u);
    gt::vfpu::matrix_multiply(game.ctx, 0x28u, 0x04u, 0x20u, 2u);
    gt::vfpu::store_scalar(game.rt, game.ctx, 0x08u, matrix);
    gt::vfpu::store_scalar(game.rt, game.ctx, 0x28u, matrix + 4u);
    gt::vfpu::store_scalar(game.rt, game.ctx, 0x09u, matrix + 0xCu);
    gt::vfpu::store_scalar(game.rt, game.ctx, 0x29u, matrix + 0x10u);
}

// Spills a2..a7 to sp+0x418, formats with gt_libc_vsprintf(sp, format, sp+0x418), then calls func_08ADF94C(sp, argument_one, 0.0f).
GT_FUNCTION(0x08ADFA18u, func_08ADFA18, Void, (Game &game, u32 format, u32 argument_one,
            u32 extra_two, u32 extra_three, u32 extra_four, u32 extra_five, u32 extra_six, u32 extra_seven)) {
    Frame frame(game, 0x430u);
    put(game, frame.at(0x418u), extra_two);
    put(game, frame.at(0x41Cu), extra_three);
    put(game, frame.at(0x420u), extra_four);
    put(game, frame.at(0x424u), extra_five);
    put(game, frame.at(0x428u), extra_six);
    put(game, frame.at(0x42Cu), extra_seven);
    gt_libc_vsprintf(game, frame.at(0u), format, frame.at(0x418u));
    func_08ADF94C(game, frame.at(0u), argument_one, 0.0f);
}

// Copies 0x70-byte blocks from the base at a2 to the destination at a0, advancing both by 0x70, until the destination reaches a1.
GT_FUNCTION(0x08C4B078u, func_08C4B078, Void, (Game &game, Ptr<Object_08C4B078> destination, u32 source, Ptr<Object_08C4B078_2> block)) {
    if (source == destination) return;
    Ptr<Object_08C4B078> outer = destination;
    for (;;) {
        u32 from = block;
        u32 to = outer;
        const u32 end = block + 0x70u;
        do {
            const u32 first = word(game, from);
            const u32 second = word(game, from + 4u);
            const u32 third = word(game, from + 8u);
            const u32 fourth = word(game, from + 0xCu);
            put(game, to, first);
            put(game, to + 4u, second);
            put(game, to + 8u, third);
            put(game, to + 0xCu, fourth);
            from += 0x10u;
            to += 0x10u;
        } while (from != end);
        const Ptr<Object_08C4B078> next = outer + 0x70u;
        if (next == source) return;
        outer = next;
    }
}

} // namespace gt::game
