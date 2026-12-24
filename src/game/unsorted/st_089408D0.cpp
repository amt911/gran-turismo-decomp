// Structured rewrites of functions from 089408D0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089408D0 {

using namespace gt::game::structured;

// Fills the section output (a0) from the packed record (a1), the percentage byte (a2), the mode (a3) and the config object
// (arg4); f12 is a scale. Writes the height, two vector pairs and the scalar parameters, and returns byte +2 of the record.
void func_089419D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 percentage = argument(ctx, 2) & 0xFFu;
    const s32 mode = signed_of(argument(ctx, 3));
    const u32 config = argument(ctx, 4);
    const float scale_in = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x70u);
    const float factor = psp_mul(static_cast<float>(static_cast<s32>(percentage)), 0.01f);
    const s32 first_angle = s16_at(rt, record + 0x12u);
    if ((mode == 1 || mode == 3) && first_angle > 0) {
        call_full(rt, ctx, 0x0895EDD8u, {frame.at(0x28u), frame.at(0x2Cu)},
                  {scale_in, factor, static_cast<float>(first_angle) / 100.0f});
        put_float(rt, output + 0x14u, float_at(rt, frame.at(0x2Cu)));
    } else {
        const float other = static_cast<float>(s16_at(rt, record + 0x10u));
        put_float(rt, output + 0x14u, psp_mul(factor, psp_mul(factor, other * 980.0f)));
    }
    const float scale = call_float(rt, ctx, 0x089416B8u, {percentage});
    const bool spline = mode == 1 || mode == 2;
    bool vectors_from_floats = false;
    if (spline) {
        const s32 high = s16_at(rt, record + 0x14u);
        if (high > 0) {
            const s32 second_angle = s16_at(rt, record + 0x16u);
            if (second_angle > 0) {
                call_full(rt, ctx, 0x0895EE04u,
                          {frame.at(0x10u), frame.at(0x14u), frame.at(0x18u), frame.at(0x1Cu), frame.at(0x20u),
                           frame.at(0x24u)},
                          {scale_in, float_at(rt, output + 0x14u), factor, static_cast<float>(high) / 100.0f,
                           static_cast<float>(second_angle) / 100.0f});
                put_float(rt, frame.at(0x0u), float_at(rt, frame.at(0x20u)));
                put_float(rt, frame.at(0x4u), float_at(rt, frame.at(0x24u)));
                put_float(rt, frame.at(0x8u), float_at(rt, frame.at(0x10u)));
                put_float(rt, frame.at(0xCu), float_at(rt, frame.at(0x18u)));
                vectors_from_floats = true;
            }
        }
    }
    if (!vectors_from_floats) {
        call(rt, ctx, 0x089416D4u,
             {frame.at(0x0u), frame.at(0x8u), frame.at(0x4u), frame.at(0xCu), u8_at(rt, record + 4u),
              u8_at(rt, record + 5u), u8_at(rt, record + 6u), u8_at(rt, record + 7u)});
    }
    call_full(rt, ctx, 0x08941750u, {frame.at(0x0u), frame.at(0x8u), frame.at(0x4u), frame.at(0xCu)}, {factor, scale});
    if (u8_at(rt, 0x08CDE655u) != 0u) {
        put_float(rt, output + 0x18u, float_at(rt, frame.at(0x0u)));
        put_float(rt, output + 0x1Cu, float_at(rt, frame.at(0x8u)));
        put_float(rt, output + 0x20u, float_at(rt, frame.at(0x4u)));
        put_float(rt, output + 0x24u, float_at(rt, frame.at(0xCu)));
    } else {
        call_full(rt, ctx, 0x08941784u, {output + 0x18u, output + 0x1Cu, output + 0x20u, config, 0x08CA2288u},
                  {float_at(rt, frame.at(0x0u)), float_at(rt, frame.at(0x8u)), float_at(rt, frame.at(0x4u)),
                   float_at(rt, frame.at(0xCu))});
    }
    if (vectors_from_floats) {
        put_float(rt, frame.at(0x0u), float_at(rt, frame.at(0x20u)));
        put_float(rt, frame.at(0x4u), float_at(rt, frame.at(0x24u)));
        put_float(rt, frame.at(0x8u), float_at(rt, frame.at(0x14u)));
        put_float(rt, frame.at(0xCu), float_at(rt, frame.at(0x1Cu)));
    } else {
        call(rt, ctx, 0x089416D4u,
             {frame.at(0x0u), frame.at(0x8u), frame.at(0x4u), frame.at(0xCu), u8_at(rt, record + 8u),
              u8_at(rt, record + 9u), u8_at(rt, record + 0xAu), u8_at(rt, record + 0xBu)});
    }
    call_full(rt, ctx, 0x08941750u, {frame.at(0x0u), frame.at(0x8u), frame.at(0x4u), frame.at(0xCu)}, {factor, scale});
    if (u8_at(rt, 0x08CDE655u) != 0u) {
        put_float(rt, output + 0x28u, float_at(rt, frame.at(0x0u)));
        put_float(rt, output + 0x2Cu, float_at(rt, frame.at(0x8u)));
        put_float(rt, output + 0x30u, float_at(rt, frame.at(0x4u)));
        put_float(rt, output + 0x34u, float_at(rt, frame.at(0xCu)));
    } else {
        call_full(rt, ctx, 0x08941784u, {output + 0x28u, output + 0x2Cu, output + 0x30u, config, 0x08CA2290u},
                  {float_at(rt, frame.at(0x0u)), float_at(rt, frame.at(0x8u)), float_at(rt, frame.at(0x4u)),
                   float_at(rt, frame.at(0xCu))});
    }
    put(rt, output + 0x38u, 0u);
    put(rt, output + 0x50u, 0u);
    put8(rt, output + 0x5Cu, 0u);
    put_float(rt, output + 0x38u, psp_mul(psp_mul(static_cast<float>(u8_at(rt, record + 1u)), 10.0f), 9.8f));
    const u32 second_byte = u8_at(rt, record + 2u);
    put_float(rt, output + 0x3Cu, psp_mul(psp_mul(static_cast<float>(second_byte), 10000.0f), 9.8f));
    put_float(rt, output + 0x48u, psp_mul(psp_mul(static_cast<float>(u8_at(rt, record + 0xDu)), 10.0f), 9.8f));
    give(ctx, second_byte);
}

} // namespace st_089408D0
} // namespace gt::game

GT_DECOMP(0x089419D8u, gt::game::st_089408D0::func_089419D8, gt::ReturnKind::Word);
