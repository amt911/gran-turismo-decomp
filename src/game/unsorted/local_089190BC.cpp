// Functions that share the helpers of this file.
#include "gt/functions/088D.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"


namespace gt::game {

using namespace structured;

// Looks up (first, second), turns the pair found into a float through `object`, stores it at `out` and passes it on with object->0x1F8.
GT_FUNCTION(0x089190BCu, func_089190BC, Word, (Game &game, u32 object, u32 first, u32 second, u32 out)) {
    Frame frame(game, 0x10u);
    const u32 found = func_088DF13C(game, first, second);
    const float value = func_08918FB0(game, object, word(game, found + 0x18u), float_at(game, found));
    put_float(game, out, value);
    const u32 member = word(game, object + 0x1F8u);
    frame.close();
    return func_08918C84(game, object, member, value);
}

// Suspension terms of `object` from the setup bytes +0x20..+0x22, stored at +0x78, +0x7C and +0x80; v0 is the byte +0x21.
GT_FUNCTION(0x0893A9CCu, func_0893A9CC, Word, (Game &game, u32 object, u32 setup)) {
    const float hundredth = float_of(0x3C23D70Au);
    const float fifty = float_of(0x42480001u);
    put_float(game, object + 0x78u, psp_mul(static_cast<float>(u8_at(game, setup + 0x20u)), hundredth));
    const u32 second = u8_at(game, setup + 0x21u);
    const float b = psp_mul(static_cast<float>(second), float_of(0x3E8E38E4u));
    put_float(game, object + 0x7Cu, b / fifty);
    const float rest = float_of(0x41DE38E4u) - b;
    put_float(game, object + 0x80u, psp_mul(psp_mul(static_cast<float>(u8_at(game, setup + 0x22u)), hundredth), fifty) / rest);
    return second;
}

// Reshapes `input` by the curve of the object (flag byte +0xDB, limit +0xDC, ratio +0xE0) and the scale `range`; never raises it.
GT_FUNCTION(0x0894BFF4u, func_0894BFF4, Float, (Game &game, u32 object, float input, float range)) {
    if (u8_at(game, object + 0xDBu) == 0u) return input;
    const float scaled = psp_mul(input, range);
    const float ratio = float_at(game, object + 0xE0u);
    const float limit = float_at(game, object + 0xDCu);
    const float knee = psp_mul(limit, 1.0f - ratio);
    if (scaled <= knee) return input;
    float shaped = psp_mul(limit, psp_mul(ratio, -0.5f) + 1.0f);
    if (scaled < limit) {
        const float distance = limit - scaled;
        const float divisor = psp_mul(limit, psp_mul(ratio, -2.0f));
        shaped = shaped + psp_mul(distance, distance) / divisor;
    }
    const float result = shaped / range;
    return result < input ? result : input;
}

// Stores the vector C000 in record `index` (40 bytes, from +0x190) at +0xC, its transform by the matrix at object->0xFE0 at +0x18,
// and flags whether its fourth lane is not zero.
GT_FUNCTION(0x08B57860u, func_08B57860, Void, (Game &game, u32 object, u32 index)) {
    const u32 slot = object + index * 40u + 0x190u;
    const u32 entry = slot + 0xCu;
    // The fourth lane is read through the first word, which the first lane overwrites at once.
    vfpu::store_scalar(game.rt, game.ctx, 0x60u, entry);
    const bool is_zero = float_at(game, entry) == 0.0f;
    vfpu::store_scalar(game.rt, game.ctx, 0x00u, entry);
    vfpu::store_scalar(game.rt, game.ctx, 0x20u, slot + 0x10u);
    vfpu::store_scalar(game.rt, game.ctx, 0x40u, slot + 0x14u);
    const u32 matrix = word(game, object + 0xFE0u);
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, 4u + column, matrix + 0x10u * column);
    vfpu::transform(game.ctx, 0x01u, 0x24u, 0x00u, 4u, 4u);
    vfpu::store_scalar(game.rt, game.ctx, 0x01u, slot + 0x18u);
    vfpu::store_scalar(game.rt, game.ctx, 0x21u, slot + 0x1Cu);
    vfpu::store_scalar(game.rt, game.ctx, 0x41u, slot + 0x20u);
    put8(game, entry + 0x26u, 1u);
    put8(game, entry + 0x24u, is_zero ? 0u : 1u);
    put8(game, entry + 0x27u, 1u);
    put(game, object + 0x6Cu, word(game, object + 0x6Cu) | 0x400u);
}

} // namespace gt::game
