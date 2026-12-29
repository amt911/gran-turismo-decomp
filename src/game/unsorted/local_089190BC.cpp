// Functions that share the helpers of this file.
#include "gt/render/state.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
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
GT_FUNCTION(0x089190BCu, func_089190BC, Word, (Game &game, Ptr<Object_08918B40> object, Ptr<Object_08865F04_2> first, u32 second, Ptr<float> out)) {
    GT_FRAME(0x10u);
    const Ptr<Object_089190BC_found> found = func_088DF13C(game, first, second);
    const float value = func_08918FB0(game, object, found->f18, found->f0);
    *out = value;
    const Ptr<Object_08907AA0> member = object->f1F8;
    frame.close();
    return func_08918C84(game, object, member, value);
}

// Suspension terms of `object` from the setup bytes +0x20..+0x22, stored at +0x78, +0x7C and +0x80; v0 is the byte +0x21.
GT_FUNCTION(0x0893A9CCu, func_0893A9CC, Word, (Game &game, Ptr<Object_0893A854> object, Ptr<Object_0893A854_1> setup)) {
    const float hundredth = float_of(0x3C23D70Au);
    const float fifty = float_of(0x42480001u);
    object->f78 = psp_mul(static_cast<float>(setup->f20), hundredth);
    const u32 second = setup->f21;
    const float b = psp_mul(static_cast<float>(second), float_of(0x3E8E38E4u));
    object->f7C = b / fifty;
    const float rest = float_of(0x41DE38E4u) - b;
    object->f80 = psp_mul(psp_mul(static_cast<float>(setup->f22), hundredth), fifty) / rest;
    return second;
}

// Reshapes `input` by the curve of the object (flag byte +0xDB, limit +0xDC, ratio +0xE0) and the scale `range`; never raises it.
GT_FUNCTION(0x0894BFF4u, func_0894BFF4, Float, (Game &game, Ptr<Object_0894BFA0> object, float input, float range)) {
    if (object->fDB == 0u) return input;
    const float scaled = psp_mul(input, range);
    const float ratio = object->fE0;
    const float limit = object->fDC;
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
GT_FUNCTION(0x08B57860u, func_08B57860, Void, (Game &game, Ptr<render::State> object, u32 index)) {
    const Ptr<render::Light> light = address_of(object->lights[index]);
    // The fourth number is read through the first word, which the first number overwrites at once.
    vfpu::store_scalar(game.rt, game.ctx, 0x60u, address_of(light->given.x));
    const bool is_zero = light->given.x == 0.0f;
    vfpu::store_scalar(game.rt, game.ctx, 0x00u, address_of(light->given.x));
    vfpu::store_scalar(game.rt, game.ctx, 0x20u, address_of(light->given.y));
    vfpu::store_scalar(game.rt, game.ctx, 0x40u, address_of(light->given.z));
    const u32 matrix = object->matrices.world;
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, 4u + column, matrix + 0x10u * column);
    vfpu::transform(game.ctx, 0x01u, 0x24u, 0x00u, 4u, 4u);
    vfpu::store_scalar(game.rt, game.ctx, 0x01u, address_of(light->place.x));
    vfpu::store_scalar(game.rt, game.ctx, 0x21u, address_of(light->place.y));
    vfpu::store_scalar(game.rt, game.ctx, 0x41u, address_of(light->place.z));
    light->on = 1u;
    light->near = is_zero ? 0u : 1u;
    light->changed = 1u;
    object->pending |= render::Pending::Lights;
}

} // namespace gt::game
