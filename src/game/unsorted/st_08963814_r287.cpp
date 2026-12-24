// Structured rewrites of functions from 08963814 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08963814_r287 {

using namespace gt::game::structured;

// Scales object's rectangle by (f12, f13) and writes it back, then scales and rounds the four integers 0x08966B20 reports
// and hands them to 0x089668D8.
void func_0896ABF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const float scale_x = float_argument(ctx, 0);
    const float scale_y = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    call(rt, ctx, 0x0896A178u, {object, 0u});
    call(rt, ctx, 0x0896A35Cu, {object, frame.at(0u), frame.at(4u), frame.at(8u), frame.at(0xCu)});
    const float x = psp_mul(float_at(rt, frame.at(0u)), scale_x);
    const float y = psp_mul(float_at(rt, frame.at(4u)), scale_y);
    const float width = psp_mul(scale_x, float_at(rt, frame.at(8u)));
    const float height = psp_mul(scale_y, float_at(rt, frame.at(0xCu)));
    put_float(rt, frame.at(0x2Cu), x);
    put_float(rt, frame.at(0x28u), y);
    put_float(rt, frame.at(0x24u), width);
    put_float(rt, frame.at(0x20u), height);
    put_float(rt, frame.at(0u), x);
    put_float(rt, frame.at(4u), y);
    put_float(rt, frame.at(8u), width);
    put_float(rt, frame.at(0xCu), height);
    call(rt, ctx, 0x0896A9C4u, {object, frame.at(0x2Cu), frame.at(0x28u), frame.at(0x24u), frame.at(0x20u)});
    call(rt, ctx, 0x0896A4E0u, {object});
    call(rt, ctx, 0x08966B20u, {object, frame.at(0x10u), frame.at(0x14u), frame.at(0x18u), frame.at(0x1Cu)});
    const float first = static_cast<float>(s32_at(rt, frame.at(0x10u)));
    const float second = static_cast<float>(s32_at(rt, frame.at(0x14u)));
    const float third = static_cast<float>(s32_at(rt, frame.at(0x18u)));
    const float fourth = static_cast<float>(s32_at(rt, frame.at(0x1Cu)));
    const u32 first_scaled = static_cast<u32>(gt::trunc_word(psp_mul(scale_x, first) + 0.5f));
    const u32 second_scaled = static_cast<u32>(gt::trunc_word(psp_mul(scale_x, second) + 0.5f));
    const u32 third_scaled = static_cast<u32>(gt::trunc_word(psp_mul(scale_y, third) + 0.5f));
    const u32 fourth_scaled = static_cast<u32>(gt::trunc_word(psp_mul(scale_y, fourth) + 0.5f));
    put(rt, frame.at(0x14u), second_scaled);
    put(rt, frame.at(0x1Cu), fourth_scaled);
    put(rt, frame.at(0x10u), first_scaled);
    put(rt, frame.at(0x18u), third_scaled);
    call(rt, ctx, 0x089668D8u, {object, first_scaled, second_scaled, third_scaled, fourth_scaled});
}

} // namespace st_08963814_r287
} // namespace gt::game

GT_DECOMP(0x0896ABF4u, gt::game::st_08963814_r287::func_0896ABF4, gt::ReturnKind::Word);
