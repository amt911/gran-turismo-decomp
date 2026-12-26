// Functions that share the helpers of this file.
#include "gt/functions/088F.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

// a + b where a NaN in `a` wins over one in `b`, as in the original's add.s.
static float add_in_order(float a, float b) { return std::isnan(a) ? float_of(bits_of(a) | 0x00400000u) : a + b; }

} // namespace

// Fills the 0x3C-byte record `out` from the car object `source` (`id` is stored at +2), unless the holder's byte +2 is
// set. The weight at +0x2C comes from two curves of the gear's group.
GT_FUNCTION(0x088F587Cu, func_088F587C, Void, (Game &game, u32 out, u32 source, u32 id)) {
    Frame frame(game, 0x40u);
    const u32 holder = word(game, source + 8u);
    if (u8_at(game, holder + 2u) != 0u) return;
    const u32 reduced = func_08949A08(game, word(game, source + 0xCu));
    const u32 state = func_08955300(game, source, id);
    const u32 pose = func_0893C780(game, source, id);
    float weight = 0.0f;
    if (u8_at(game, state + 0x10Cu) != 0u) {
        const u32 gear = u8_at(game, state + 0xE9u);
        u32 group = 0u;
        if (gear < 0x17u) {
            const u32 gear_bit = 1u << gear;
            if ((gear_bit & 0x703Cu) != 0u) {
                group = 1u;
            } else if ((gear_bit & 0x00700040u) != 0u) {
                group = 2u;
            }
        }
        float scale = float_at(game, state + 0x104u);
        if (reduced != 0u) scale = scale * 0.8f;
        const u32 offset = group * 132u;
        constexpr u32 curves = 0x08CE9C88u;
        const float across = func_089467AC(game, curves + offset + 0x20u, scale);
        const float along = func_089467AC(game, curves + offset + 0x6Cu, float_at(game, state + 0x100u));
        const u32 settings = curves + offset;
        weight = func_08B49D7C(game, add_in_order(across * across, along * along));
        const float over = float_at(game, state + 0x4Cu) - float_at(game, settings + 0x7Cu);
        if (0.0f < over) weight = add_in_order(psp_mul(over, float_at(game, settings + 0x80u)), weight);
        if (u8_at(game, state + 0xE9u) == 8u) {
            weight = 0.0f;
        } else {
            if (!(weight == 0.0f)) weight = add_in_order(float_at(game, settings + 0x78u), weight);
            if (1.0f < weight) weight = 1.0f;
        }
    }
    const u32 tag = func_089552F4(game, source);
    put16(game, out, tag);
    put16(game, out + 2u, id);
    put(game, out + 4u, u8_at(game, state + 0xE9u));
    const u32 pose_value = word(game, pose + 0x10u);
    put_float(game, out + 0x2Cu, weight);
    put(game, out + 0x18u, pose_value);
    put_float(game, out + 0x14u, add_in_order(float_at(game, holder + 0x704u), float_at(game, state + 0x10u)));
    put_float(game, out + 8u, add_in_order(float_at(game, holder + 0x10u), float_at(game, state)));
    put(game, out + 0xCu, word(game, state + 0xBCu));
    put(game, out + 0x10u, bits_of(add_in_order(float_at(game, state + 4u), float_at(game, holder + 0x14u))) ^ 0x80000000u);
    for (u32 i = 0u; i < 4u; ++i) put(game, out + 0x1Cu + i * 4u, word(game, pose + 0x18u + i * 4u));
    const float shift = psp_mul(float_at(game, out + 0x20u), -0.05f);
    put_float(game, out + 0x28u, add_in_order(shift, float_at(game, out + 0x28u)));
    put(game, out + 0x30u, word(game, state + 0x3Cu));
    put(game, out + 0x34u, word(game, state + 0x30u));
    put(game, out + 0x38u, word(game, state + 0x34u));
}

} // namespace gt::game
