// Functions that share the helpers of this file.
#include "gt/functions/0887.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

static void copy_vector_r46(Game &game, u32 to, u32 from) {
    const float z = float_at(game, from + 8u);
    const float y = float_at(game, from + 4u);
    const float x = float_at(game, from);
    put_float(game, to, x);
    put_float(game, to + 8u, z);
    put_float(game, to + 4u, y);
}

} // namespace

// Copies the float at source+4 and the vectors at source+0x14, +0x20, +0x2C into `object` (+0x6C, +0x48, +0x54, +0x60), calls
// virtual slot 0x18 of `source` and stores its float result at object+0x70.
GT_FUNCTION(0x08872548u, func_08872548, Word, (Game &game, u32 object, u32 source)) {
    Frame frame(game, 0x10u);
    copy_vector_r46(game, object + 0x48u, source + 0x14u);
    copy_vector_r46(game, object + 0x54u, source + 0x20u);
    copy_vector_r46(game, object + 0x60u, source + 0x2Cu);
    const float scalar = float_at(game, source + 4u);
    put_float(game, object + 0x6Cu, scalar);
    // A callee that leaves f0 alone hands this value back.
    float_before(game, scalar);
    const u32 table = word(game, source);
    low_word_before(game, table);
    const u32 method = word(game, table + 0x18u);
    high_word_before(game, method);
    low_word_before(game, table);
    const GuestResult result = call_address(game, method, {source});
    put_float(game, object + 0x70u, result.f0);
    return result.v0;
}

// Resets the object: its parts at +8, +0x30 and +0x460, the state fields around +0x2598 and the 0x400 bytes at +0x5C.
GT_FUNCTION(0x08AC6704u, func_08AC6704, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    func_08B28DCC(game, object + 0x8u);
    func_08B28D34(game, object + 0x30u);
    func_08AC646C(game, object + 0x460u);
    put8(game, object + 0x25B1u, 0u);
    put8(game, object + 0x25B2u, 0u);
    put_float(game, object + 0x25A4u, 1.0f);
    put8(game, object + 0x25B3u, 0u);
    put_float(game, object + 0x259Cu, 1.0f);
    put(game, object + 0x2598u, 0u);
    put(game, object + 0x25A0u, 0u);
    put(game, object + 0x25A8u, 0u);
    put(game, object + 0x25ACu, 0u);
    put8(game, object + 0x25B0u, 0u);
    put8(game, object + 0x25B4u, 0u);
    put(game, object + 0x25B8u, 0u);
    put(game, object + 0x25BCu, 0u);
    float_before(game, 1.0f);
    func_08C3CC64(game, object + 0x25C0u, object + 0x6A00u, 2u);
    put(game, object + 0x25E0u, 0xFFFFFFFFu);
    put8(game, object + 0x25DCu, 0u);
    put(game, object + 0x25E4u, 0u);
    const u64 cleared = gt_libc_memset(game, object + 0x5Cu, 0u, 0x400u);
    put(game, object + 0x4u, 0u);
    put(game, object, 0u);
    return static_cast<u32>(cleared);
}

// From the largest of the two sums at +0x10 and +0x20 of the accumulator makes two flags (+0x98, +0x99), and from the sum of squares
// and the count at +0x30 two RMS values (+0x90, +0x94); clears all three.
GT_FUNCTION(0x08AD47E4u, func_08AD47E4, DoubleWord, (Game &game, u32 accumulator)) {
    const float limit = float_of(0x3F7FFC00u);
    vfpu::load_quad(game.rt, game.ctx, 0x00u, accumulator + 0x10u);
    vfpu::vector_init(game.ctx, 0x01u, 4u, false);
    vfpu::min_max(game.ctx, 0x00u, 0x00u, 0x40u, 2u, true);
    vfpu::store_scalar(game.rt, game.ctx, 0x00u, accumulator + 0x88u);
    const bool first_over = limit < float_at(game, accumulator + 0x88u);
    vfpu::store_scalar(game.rt, game.ctx, 0x20u, accumulator + 0x8Cu);
    const u32 first_flag = first_over ? 1u : 0u;
    const bool second_over = limit < float_at(game, accumulator + 0x8Cu);
    put8(game, accumulator + 0x98u, first_flag);
    const u32 second_flag = second_over ? 1u : 0u;
    const s32 count = s32_at(game, accumulator + 0x30u);
    vfpu::load_quad(game.rt, game.ctx, 0x00u, accumulator + 0x20u);
    put8(game, accumulator + 0x99u, second_flag);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 0x00u, 0x00u, 0x40u, 2u);
    vfpu::store_quad(game.rt, game.ctx, 0x01u, accumulator + 0x10u);
    const float inverse = 1.0f / static_cast<float>(count);
    vfpu::store_quad(game.rt, game.ctx, 0x01u, accumulator + 0x20u);
    // The two sums pass through the result slots, which the values below overwrite.
    vfpu::store_scalar(game.rt, game.ctx, 0x20u, accumulator + 0x94u);
    const float second_sum = float_at(game, accumulator + 0x94u);
    put(game, accumulator + 0x30u, 0u);
    vfpu::store_scalar(game.rt, game.ctx, 0x00u, accumulator + 0x90u);
    const u32 first_sum = word(game, accumulator + 0x90u);
    const float second = std::sqrt(psp_mul(inverse, second_sum));
    const float first = std::sqrt(psp_mul(inverse, float_of(first_sum)));
    put_float(game, accumulator + 0x94u, second);
    put_float(game, accumulator + 0x90u, first);
    return pair(first_sum, second_flag);
}

// Sorts the 8-byte elements in [first, last): a short range goes to func_08BDB8A0; otherwise that sorts the first sixteen and
// func_08BDB52C inserts every later one. Its second argument is what the previous call left in a1.
GT_FUNCTION(0x08BDB970u, func_08BDB970, Void, (Game &game, u32 first, u32 last)) {
    if (static_cast<s32>(last - first) < 0x88) {
        func_08BDB8A0(game, first, last);
        return;
    }
    Frame frame(game, 0x10u);
    u32 cursor = first + 0x80u;
    u32 leftover = call_address(game, 0x08BDB8A0u, {first, cursor}).a1;
    while (last != cursor) {
        const u32 element = cursor;
        const u32 low = word(game, element);
        const u32 high = word(game, element + 4u);
        cursor += 8u;
        leftover = call_address(game, 0x08BDB52Cu, {element, leftover, low, high}).a1;
    }
}

} // namespace gt::game
