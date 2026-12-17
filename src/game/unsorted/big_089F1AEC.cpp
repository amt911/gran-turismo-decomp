// Fuzz-found draft, fixed against the asm and verified by synthetic cases (hand-built layout, config/synth_corpus/089F1AEC.txt).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"
#include <cstdint>
#include <initializer_list>
#include <bit>

namespace gt::game {
namespace big_089F1AEC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;


u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, std::initializer_list<float>{});
    ctx.gpr[2] = result.v0;
    ctx.fpr[0] = result.f0;
    return result.f0;
}


// Fills four 4-float corner values (sp+0..0x3F) by bilinear interpolation of four source corners over the rectangle
// `rect` divided by the widget's size, when the widget's kind is 4; then draws through the target's vtable +0x10C.
void func_089F1AEC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x160u);
    const u32 widget = ctx.gpr[4];
    const u32 target = ctx.gpr[5];
    const u32 image = ctx.gpr[6];
    const u32 rect = ctx.gpr[7];
    const u32 sp = frame.at(0u);

    {
        const u32 top = word(rt, rect + 4u);
        const u32 left = word(rt, rect);
        const u32 width = word(rt, rect + 8u);
        const u32 height = word(rt, rect + 0xCu);
        put(rt, sp + 0x4Cu, top);
        put(rt, sp + 0x50u, left);
        put(rt, sp + 0x58u, width);
        put(rt, sp + 0x5Cu, height);
        put(rt, sp + 0x40u, left);
        put(rt, sp + 0x44u, top);
        put(rt, sp + 0x48u, width);
        put(rt, sp + 0x54u, height);
    }

    bool usable = false;
    if (image != 0u) {
        const u32 query = word(rt, word(rt, image) + 0x28u);
        usable = call_indirect(rt, ctx, query, {image}) != 0u;
    }
    u32 coordinates = 0u;
    if (usable) {
        coordinates = sp + 0x60u;
        rt.memory().store8(target + 0x118u, 1u);
        put(rt, target + 0x11Cu, image);
        const u32 image_height = word(rt, image + 0x1Cu);
        const u32 image_width = word(rt, image + 0x18u);
        put(rt, sp + 0x60u, 0u);
        put(rt, sp + 0x78u, image_width);
        put(rt, sp + 0x7Cu, image_height);
        put(rt, sp + 0x64u, 0u);
        put(rt, sp + 0x68u, image_width);
        put(rt, sp + 0x6Cu, 0u);
        put(rt, sp + 0x70u, 0u);
        put(rt, sp + 0x74u, image_height);
    } else {
        call(rt, ctx, 0x089A8C24u, {target});
    }

    const u32 colors = sp + 0x80u;
    for (u32 quad = colors; quad != sp + 0xC0u; quad += 0x10u) {
        put_float(rt, quad + 0xCu, 1.0f);
        put_float(rt, quad + 0x8u, 1.0f);
        put_float(rt, quad + 0x4u, 1.0f);
        put_float(rt, quad, 1.0f);
    }

    u32 used_colors = 0u;
    if (call(rt, ctx, 0x08A06EC8u, {widget}) == 4u) {
        const float size_x = call_float(rt, ctx, 0x089A8B68u, {target});
        const float size_y = call_float(rt, ctx, 0x089A8B80u, {target});
        float u0 = float_at(rt, rect);
        float v0 = float_at(rt, rect + 4u);
        float v1 = float_at(rt, rect + 0xCu);
        u0 = u0 / size_x;
        float u1 = float_at(rt, rect + 8u);
        v0 = v0 / size_y;
        v1 = v1 / size_y;
        const u32 c0 = call(rt, ctx, 0x08A06E94u, {widget, 0u});
        u1 = u1 / size_x;
        const u32 c1 = call(rt, ctx, 0x08A06E94u, {widget, 1u});
        const u32 c3 = call(rt, ctx, 0x08A06E94u, {widget, 3u});
        const u32 c2 = call(rt, ctx, 0x08A06E94u, {widget, 2u});

        const float c0_a = float_at(rt, c0 + 0xCu);
        put_float(rt, sp + 0xF0u, c0_a);
        const float c3_a = float_at(rt, c3 + 0xCu);
        const float c1_a = float_at(rt, c1 + 0xCu);
        const float one = 1.0f;
        const float iu0 = one - u0;
        put_float(rt, sp + 0xE4u, c3_a);
        const float u0_c1a = psp_mul(u0, c1_a);
        const float c3_g = float_at(rt, c3 + 4u);
        const float c2_a = float_at(rt, c2 + 0xCu);
        const float c3_r = float_at(rt, c3);
        const float c0_r = float_at(rt, c0);
        const float c0_g = float_at(rt, c0 + 4u);
        const float c0_b = float_at(rt, c0 + 8u);
        const float c1_r = float_at(rt, c1);
        const float c1_g = float_at(rt, c1 + 4u);
        const float c1_b = float_at(rt, c1 + 8u);
        put_float(rt, sp + 0xECu, c3_g);
        float low_a = psp_mul(iu0, c3_a);
        float low_r = psp_mul(iu0, c3_r);
        const float c3_b = float_at(rt, c3 + 8u);
        const float c0_a_again = float_at(rt, sp + 0xF0u);
        float high_r = psp_mul(iu0, c0_r);
        put_float(rt, sp + 0xE8u, c3_b);
        float high_a = psp_mul(iu0, c0_a_again);
        float high_g = psp_mul(iu0, c0_g);
        const float c2_g = float_at(rt, c2 + 4u);
        const float c3_g_again = float_at(rt, sp + 0xECu);
        const float c2_r = float_at(rt, c2);
        const float c2_b = float_at(rt, c2 + 8u);
        float low_g = psp_mul(iu0, c3_g_again);
        const float u0_c2g = psp_mul(u0, c2_g);
        const float u0_c2r = psp_mul(u0, c2_r);
        float high_b = psp_mul(iu0, c0_b);
        const float u0_c1r = psp_mul(u0, c1_r);
        put_float(rt, sp + 0x100u, u0_c2g);
        low_r = low_r + u0_c2r;
        const float u0_c2a = psp_mul(u0, c2_a);
        const float c3_b_again = float_at(rt, sp + 0xE8u);
        const float u0_c2g_again = float_at(rt, sp + 0x100u);
        high_r = high_r + u0_c1r;
        float low_b = psp_mul(iu0, c3_b_again);
        const float iu1 = one - u1;
        low_g = low_g + u0_c2g_again;
        const float c3_a_again = float_at(rt, sp + 0xE4u);
        const float u0_c1g = psp_mul(u0, c1_g);
        const float u0_c1b = psp_mul(u0, c1_b);
        const float mid_a_left = psp_mul(c3_a_again, iu1);
        const float u0_c2b = psp_mul(u0, c2_b);
        low_a = low_a + u0_c2a;
        put_float(rt, sp + 0xE0u, high_r);
        float mid_r = psp_mul(c3_r, iu1);
        const float u1_c1a = psp_mul(u1, c1_a);
        put_float(rt, sp + 0xF4u, mid_a_left);
        low_b = low_b + u0_c2b;
        const float iv0 = one - v0;
        const float c0_a_third = float_at(rt, sp + 0xF0u);
        const float c3_g_third = float_at(rt, sp + 0xECu);
        put_float(rt, sp + 0xDCu, low_a);
        float mid_a = psp_mul(c0_a_third, iu1);
        high_g = high_g + u0_c1g;
        put_float(rt, sp + 0xD4u, low_r);
        float mid_g = psp_mul(c3_g_third, iu1);
        high_b = high_b + u0_c1b;
        const float c3_b_third = float_at(rt, sp + 0xE8u);
        const float high_r_again = float_at(rt, sp + 0xE0u);
        high_a = high_a + u0_c1a;
        put_float(rt, sp + 0xD8u, low_g);
        mid_a = mid_a + u1_c1a;
        const float u1_c2r = psp_mul(u1, c2_r);
        float mid_b = psp_mul(c3_b_third, iu1);
        float top_r = psp_mul(high_r_again, iv0);
        const float low_g_again = float_at(rt, sp + 0xD8u);
        const float low_a_again = float_at(rt, sp + 0xDCu);
        float side_r = psp_mul(c0_r, iu1);
        float side_g = psp_mul(c0_g, iu1);
        float side_b = psp_mul(c0_b, iu1);
        const float low_r_again = float_at(rt, sp + 0xD4u);
        const float v0_low_g = psp_mul(v0, low_g_again);
        const float v0_low_b = psp_mul(v0, low_b);
        const float v0_low_a = psp_mul(v0, low_a_again);
        const float u1_c1g = psp_mul(u1, c1_g);
        const float u1_c1b = psp_mul(u1, c1_b);
        const float u1_c1r = psp_mul(u1, c1_r);
        const float u1_c2g = psp_mul(u1, c2_g);
        float top_g = psp_mul(high_g, iv0);
        float top_b = psp_mul(high_b, iv0);
        const float u1_c2a = psp_mul(u1, c2_a);
        const float u1_c2b = psp_mul(u1, c2_b);
        const float v0_low_r = psp_mul(v0, low_r_again);
        float top_a = psp_mul(high_a, iv0);
        put_float(rt, sp + 0xD0u, mid_a);
        mid_r = mid_r + u1_c2r;
        mid_g = mid_g + u1_c2g;
        const float mid_a_left_again = float_at(rt, sp + 0xF4u);
        mid_b = mid_b + u1_c2b;
        top_r = top_r + v0_low_r;
        const float mid_alpha = mid_a_left_again + u1_c2a;
        top_g = top_g + v0_low_g;
        top_b = top_b + v0_low_b;
        top_a = top_a + v0_low_a;
        side_g = side_g + u1_c1g;
        side_b = side_b + u1_c1b;
        side_r = side_r + u1_c1r;
        put_float(rt, sp + 0xC0u, mid_r);
        const float iv1 = one - v1;
        const float v1_low_b = psp_mul(v1, low_b);
        put_float(rt, sp + 0xC4u, mid_g);
        float bottom_g = psp_mul(high_g, iv1);
        put_float(rt, sp + 0xC8u, mid_b);
        float bottom_b = psp_mul(high_b, iv1);
        float bottom_a = psp_mul(high_a, iv1);
        put_float(rt, sp + 0xCCu, mid_alpha);
        bottom_b = bottom_b + v1_low_b;
        put_float(rt, sp + 0x30u, top_r);
        put_float(rt, sp + 0x34u, top_g);
        put_float(rt, sp + 0x38u, top_b);
        put_float(rt, sp + 0x3Cu, top_a);
        call(rt, ctx, 0x089641C4u, {colors, sp + 0x30u});

        float second_r = psp_mul(side_r, iv0);
        const float a_d0 = float_at(rt, sp + 0xD0u);
        const float a_cc = float_at(rt, sp + 0xCCu);
        const float a_c0 = float_at(rt, sp + 0xC0u);
        float second_a = psp_mul(a_d0, iv0);
        const float v0_cc = psp_mul(v0, a_cc);
        const float a_c4 = float_at(rt, sp + 0xC4u);
        const float a_c8 = float_at(rt, sp + 0xC8u);
        const float v0_c0 = psp_mul(v0, a_c0);
        const float v0_c4 = psp_mul(v0, a_c4);
        float second_g = psp_mul(side_g, iv0);
        const float v0_c8 = psp_mul(v0, a_c8);
        float second_b = psp_mul(side_b, iv0);
        second_a = second_a + v0_cc;
        second_r = second_r + v0_c0;
        second_g = second_g + v0_c4;
        second_b = second_b + v0_c8;
        put_float(rt, sp + 0x20u, second_r);
        side_r = psp_mul(side_r, iv1);
        side_g = psp_mul(side_g, iv1);
        put_float(rt, sp + 0x24u, second_g);
        side_b = psp_mul(side_b, iv1);
        put_float(rt, sp + 0x2Cu, second_a);
        put_float(rt, sp + 0x28u, second_b);
        call(rt, ctx, 0x089641C4u, {sp + 0x90u, sp + 0x20u});

        const float b_e0 = float_at(rt, sp + 0xE0u);
        const float b_d4 = float_at(rt, sp + 0xD4u);
        const float b_d8 = float_at(rt, sp + 0xD8u);
        const float b_dc = float_at(rt, sp + 0xDCu);
        const float third_left = psp_mul(b_e0, iv1);
        const float v1_d8 = psp_mul(v1, b_d8);
        const float v1_dc = psp_mul(v1, b_dc);
        const float v1_d4 = psp_mul(v1, b_d4);
        bottom_g = bottom_g + v1_d8;
        bottom_a = bottom_a + v1_dc;
        const float third_r = third_left + v1_d4;
        put_float(rt, sp + 0x18u, bottom_b);
        put_float(rt, sp + 0x10u, third_r);
        put_float(rt, sp + 0x14u, bottom_g);
        put_float(rt, sp + 0x1Cu, bottom_a);
        call(rt, ctx, 0x089641C4u, {sp + 0xA0u, sp + 0x10u});

        const float d_cc = float_at(rt, sp + 0xCCu);
        const float d_d0 = float_at(rt, sp + 0xD0u);
        const float d_c0 = float_at(rt, sp + 0xC0u);
        const float v1_cc = psp_mul(v1, d_cc);
        const float d_c4 = float_at(rt, sp + 0xC4u);
        const float d_c8 = float_at(rt, sp + 0xC8u);
        const float fourth_left = psp_mul(d_d0, iv1);
        const float v1_c0 = psp_mul(v1, d_c0);
        const float v1_c4 = psp_mul(v1, d_c4);
        const float v1_c8 = psp_mul(v1, d_c8);
        const float fourth_a = fourth_left + v1_cc;
        side_r = side_r + v1_c0;
        side_g = side_g + v1_c4;
        side_b = side_b + v1_c8;
        put_float(rt, sp, side_r);
        put_float(rt, sp + 4u, side_g);
        put_float(rt, sp + 8u, side_b);
        put_float(rt, sp + 0xCu, fourth_a);
        call(rt, ctx, 0x089641C4u, {sp + 0xB0u, sp});
        used_colors = colors;
    }

    const u32 vtable = word(rt, target);
    const u32 shared = word(rt, 0x08C8CC14u);
    const u32 draw = word(rt, vtable + 0x10Cu);
    call_indirect(rt, ctx, draw, {target, shared, 4u, sp + 0x40u, coordinates, used_colors});
}

} // namespace
} // namespace big_089F1AEC
} // namespace gt::game

#define BIG16(address, name, kind) GT_DECOMP(address, gt::game::big_089F1AEC::name, gt::ReturnKind::kind)
BIG16(0x089F1AECu, func_089F1AEC, Word);
