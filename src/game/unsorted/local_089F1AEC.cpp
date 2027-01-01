// Functions that share the helpers of this file.
#include "gt/globals/08C8C.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

float own_call_float(Game &game, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_address(game, target, arguments, std::initializer_list<float>{});
    return result.f0;
}

} // namespace

// Fills four 4-float corner values (sp+0..0x3F) by bilinear interpolation of four source corners over the rectangle
// `rect` divided by the widget's size, when the widget's kind is 4; then draws through the target's vtable +0x10C.
GT_FUNCTION(0x089F1AECu, draw_image_quad_with_gradient, Void, (Game &game, Ptr<Object_089E1C90> widget, Ptr<Object_08809BB0_1> target, Ptr<Object_089F1AEC_2> image, Ptr<Object_089F1AEC_3> rect)) {
    GT_FRAME(0x160u);
    const u32 sp = frame.at(0u);

    {
        const u32 top = bits(rect->top);
        const u32 left = bits(rect->left);
        const u32 width = bits(rect->f8);
        const u32 height = bits(rect->fC);
        put(game, sp + 0x4Cu, top);
        put(game, sp + 0x50u, left);
        put(game, sp + 0x58u, width);
        put(game, sp + 0x5Cu, height);
        put(game, sp + 0x40u, left);
        put(game, sp + 0x44u, top);
        put(game, sp + 0x48u, width);
        put(game, sp + 0x54u, height);
    }

    bool usable = false;
    if (image != 0u) {
        const u32 query = image->query_source->f28;
        usable = call_pointer(game, query, {image}).v0 != 0u;
    }
    u32 coordinates = 0u;
    if (usable) {
        coordinates = sp + 0x60u;
        target->drawn = 1u;
        target->delegate = pointer_cast<Object_089E02C4_2>(image);
        const u32 image_height = image->image_height;
        const u32 image_width = image->image_width;
        put(game, sp + 0x60u, 0u);
        put(game, sp + 0x78u, image_width);
        put(game, sp + 0x7Cu, image_height);
        put(game, sp + 0x64u, 0u);
        put(game, sp + 0x68u, image_width);
        put(game, sp + 0x6Cu, 0u);
        put(game, sp + 0x70u, 0u);
        put(game, sp + 0x74u, image_height);
    } else {
        clear_state_fields(game, target);
    }

    const Ptr<Vector4> colors = sp + 0x80u;
    for (Ptr<Vector4> quad = colors; quad != sp + 0xC0u; ++quad) {
        quad->w = 1.0f;
        quad->z = 1.0f;
        quad->y = 1.0f;
        quad->x = 1.0f;
    }

    Ptr<Vector4> used_colors = 0u;
    if (func_08A06EC8(game, pointer_cast<Object_08A06EC8>(widget)) == 4u) {
        const float size_x = own_call_float(game, 0x089A8B68u, {target});
        const float size_y = own_call_float(game, 0x089A8B80u, {target});
        float u0 = rect->left;
        float v0 = rect->top;
        float v1 = rect->fC;
        u0 = u0 / size_x;
        float u1 = rect->f8;
        v0 = v0 / size_y;
        v1 = v1 / size_y;
        const Ptr<Vector4> c0 = func_08A06E94(game, pointer_cast<Object_08A06E94>(widget), 0u);
        u1 = u1 / size_x;
        const Ptr<Vector4> c1 = func_08A06E94(game, pointer_cast<Object_08A06E94>(widget), 1u);
        const Ptr<Vector4> c3 = func_08A06E94(game, pointer_cast<Object_08A06E94>(widget), 3u);
        const Ptr<Vector4> c2 = func_08A06E94(game, pointer_cast<Object_08A06E94>(widget), 2u);

        const float c0_a = c0->w;
        put_float(game, sp + 0xF0u, c0_a);
        const float c3_a = c3->w;
        const float c1_a = c1->w;
        const float one = 1.0f;
        const float iu0 = one - u0;
        put_float(game, sp + 0xE4u, c3_a);
        const float u0_c1a = hot::psp_mul(u0, c1_a);
        const float c3_g = c3->y;
        const float c2_a = c2->w;
        const float c3_r = c3->x;
        const float c0_r = c0->x;
        const float c0_g = c0->y;
        const float c0_b = c0->z;
        const float c1_r = c1->x;
        const float c1_g = c1->y;
        const float c1_b = c1->z;
        put_float(game, sp + 0xECu, c3_g);
        float low_a = hot::psp_mul(iu0, c3_a);
        float low_r = hot::psp_mul(iu0, c3_r);
        const float c3_b = c3->z;
        const float c0_a_again = float_at(game, sp + 0xF0u);
        float high_r = hot::psp_mul(iu0, c0_r);
        put_float(game, sp + 0xE8u, c3_b);
        float high_a = hot::psp_mul(iu0, c0_a_again);
        float high_g = hot::psp_mul(iu0, c0_g);
        const float c2_g = c2->y;
        const float c3_g_again = float_at(game, sp + 0xECu);
        const float c2_r = c2->x;
        const float c2_b = c2->z;
        float low_g = hot::psp_mul(iu0, c3_g_again);
        const float u0_c2g = hot::psp_mul(u0, c2_g);
        const float u0_c2r = hot::psp_mul(u0, c2_r);
        float high_b = hot::psp_mul(iu0, c0_b);
        const float u0_c1r = hot::psp_mul(u0, c1_r);
        put_float(game, sp + 0x100u, u0_c2g);
        low_r = low_r + u0_c2r;
        const float u0_c2a = hot::psp_mul(u0, c2_a);
        const float c3_b_again = float_at(game, sp + 0xE8u);
        const float u0_c2g_again = float_at(game, sp + 0x100u);
        high_r = high_r + u0_c1r;
        float low_b = hot::psp_mul(iu0, c3_b_again);
        const float iu1 = one - u1;
        low_g = low_g + u0_c2g_again;
        const float c3_a_again = float_at(game, sp + 0xE4u);
        const float u0_c1g = hot::psp_mul(u0, c1_g);
        const float u0_c1b = hot::psp_mul(u0, c1_b);
        const float mid_a_left = hot::psp_mul(c3_a_again, iu1);
        const float u0_c2b = hot::psp_mul(u0, c2_b);
        low_a = low_a + u0_c2a;
        put_float(game, sp + 0xE0u, high_r);
        float mid_r = hot::psp_mul(c3_r, iu1);
        const float u1_c1a = hot::psp_mul(u1, c1_a);
        put_float(game, sp + 0xF4u, mid_a_left);
        low_b = low_b + u0_c2b;
        const float iv0 = one - v0;
        const float c0_a_third = float_at(game, sp + 0xF0u);
        const float c3_g_third = float_at(game, sp + 0xECu);
        put_float(game, sp + 0xDCu, low_a);
        float mid_a = hot::psp_mul(c0_a_third, iu1);
        high_g = high_g + u0_c1g;
        put_float(game, sp + 0xD4u, low_r);
        float mid_g = hot::psp_mul(c3_g_third, iu1);
        high_b = high_b + u0_c1b;
        const float c3_b_third = float_at(game, sp + 0xE8u);
        const float high_r_again = float_at(game, sp + 0xE0u);
        high_a = high_a + u0_c1a;
        put_float(game, sp + 0xD8u, low_g);
        mid_a = mid_a + u1_c1a;
        const float u1_c2r = hot::psp_mul(u1, c2_r);
        float mid_b = hot::psp_mul(c3_b_third, iu1);
        float top_r = hot::psp_mul(high_r_again, iv0);
        const float low_g_again = float_at(game, sp + 0xD8u);
        const float low_a_again = float_at(game, sp + 0xDCu);
        float side_r = hot::psp_mul(c0_r, iu1);
        float side_g = hot::psp_mul(c0_g, iu1);
        float side_b = hot::psp_mul(c0_b, iu1);
        const float low_r_again = float_at(game, sp + 0xD4u);
        const float v0_low_g = hot::psp_mul(v0, low_g_again);
        const float v0_low_b = hot::psp_mul(v0, low_b);
        const float v0_low_a = hot::psp_mul(v0, low_a_again);
        const float u1_c1g = hot::psp_mul(u1, c1_g);
        const float u1_c1b = hot::psp_mul(u1, c1_b);
        const float u1_c1r = hot::psp_mul(u1, c1_r);
        const float u1_c2g = hot::psp_mul(u1, c2_g);
        float top_g = hot::psp_mul(high_g, iv0);
        float top_b = hot::psp_mul(high_b, iv0);
        const float u1_c2a = hot::psp_mul(u1, c2_a);
        const float u1_c2b = hot::psp_mul(u1, c2_b);
        const float v0_low_r = hot::psp_mul(v0, low_r_again);
        float top_a = hot::psp_mul(high_a, iv0);
        put_float(game, sp + 0xD0u, mid_a);
        mid_r = mid_r + u1_c2r;
        mid_g = mid_g + u1_c2g;
        const float mid_a_left_again = float_at(game, sp + 0xF4u);
        mid_b = mid_b + u1_c2b;
        top_r = top_r + v0_low_r;
        const float mid_alpha = mid_a_left_again + u1_c2a;
        top_g = top_g + v0_low_g;
        top_b = top_b + v0_low_b;
        top_a = top_a + v0_low_a;
        side_g = side_g + u1_c1g;
        side_b = side_b + u1_c1b;
        side_r = side_r + u1_c1r;
        put_float(game, sp + 0xC0u, mid_r);
        const float iv1 = one - v1;
        const float v1_low_b = hot::psp_mul(v1, low_b);
        put_float(game, sp + 0xC4u, mid_g);
        float bottom_g = hot::psp_mul(high_g, iv1);
        put_float(game, sp + 0xC8u, mid_b);
        float bottom_b = hot::psp_mul(high_b, iv1);
        float bottom_a = hot::psp_mul(high_a, iv1);
        put_float(game, sp + 0xCCu, mid_alpha);
        bottom_b = bottom_b + v1_low_b;
        put_float(game, sp + 0x30u, top_r);
        put_float(game, sp + 0x34u, top_g);
        put_float(game, sp + 0x38u, top_b);
        put_float(game, sp + 0x3Cu, top_a);
        Vector4_assign(game, colors, sp + 0x30u);

        float second_r = hot::psp_mul(side_r, iv0);
        const float a_d0 = float_at(game, sp + 0xD0u);
        const float a_cc = float_at(game, sp + 0xCCu);
        const float a_c0 = float_at(game, sp + 0xC0u);
        float second_a = hot::psp_mul(a_d0, iv0);
        const float v0_cc = hot::psp_mul(v0, a_cc);
        const float a_c4 = float_at(game, sp + 0xC4u);
        const float a_c8 = float_at(game, sp + 0xC8u);
        const float v0_c0 = hot::psp_mul(v0, a_c0);
        const float v0_c4 = hot::psp_mul(v0, a_c4);
        float second_g = hot::psp_mul(side_g, iv0);
        const float v0_c8 = hot::psp_mul(v0, a_c8);
        float second_b = hot::psp_mul(side_b, iv0);
        second_a = second_a + v0_cc;
        second_r = second_r + v0_c0;
        second_g = second_g + v0_c4;
        second_b = second_b + v0_c8;
        put_float(game, sp + 0x20u, second_r);
        side_r = hot::psp_mul(side_r, iv1);
        side_g = hot::psp_mul(side_g, iv1);
        put_float(game, sp + 0x24u, second_g);
        side_b = hot::psp_mul(side_b, iv1);
        put_float(game, sp + 0x2Cu, second_a);
        put_float(game, sp + 0x28u, second_b);
        Vector4_assign(game, sp + 0x90u, sp + 0x20u);

        const float b_e0 = float_at(game, sp + 0xE0u);
        const float b_d4 = float_at(game, sp + 0xD4u);
        const float b_d8 = float_at(game, sp + 0xD8u);
        const float b_dc = float_at(game, sp + 0xDCu);
        const float third_left = hot::psp_mul(b_e0, iv1);
        const float v1_d8 = hot::psp_mul(v1, b_d8);
        const float v1_dc = hot::psp_mul(v1, b_dc);
        const float v1_d4 = hot::psp_mul(v1, b_d4);
        bottom_g = bottom_g + v1_d8;
        bottom_a = bottom_a + v1_dc;
        const float third_r = third_left + v1_d4;
        put_float(game, sp + 0x18u, bottom_b);
        put_float(game, sp + 0x10u, third_r);
        put_float(game, sp + 0x14u, bottom_g);
        put_float(game, sp + 0x1Cu, bottom_a);
        Vector4_assign(game, sp + 0xA0u, sp + 0x10u);

        const float d_cc = float_at(game, sp + 0xCCu);
        const float d_d0 = float_at(game, sp + 0xD0u);
        const float d_c0 = float_at(game, sp + 0xC0u);
        const float v1_cc = hot::psp_mul(v1, d_cc);
        const float d_c4 = float_at(game, sp + 0xC4u);
        const float d_c8 = float_at(game, sp + 0xC8u);
        const float fourth_left = hot::psp_mul(d_d0, iv1);
        const float v1_c0 = hot::psp_mul(v1, d_c0);
        const float v1_c4 = hot::psp_mul(v1, d_c4);
        const float v1_c8 = hot::psp_mul(v1, d_c8);
        const float fourth_a = fourth_left + v1_cc;
        side_r = side_r + v1_c0;
        side_g = side_g + v1_c4;
        side_b = side_b + v1_c8;
        put_float(game, sp, side_r);
        put_float(game, sp + 4u, side_g);
        put_float(game, sp + 8u, side_b);
        put_float(game, sp + 0xCu, fourth_a);
        Vector4_assign(game, sp + 0xB0u, sp);
        used_colors = colors;
    }

    const Ptr<Object_08988F44_answer> vtable = target->method_table;
    const u32 shared = g_quad_texture;
    const u32 draw = vtable->draw_method;
    call_pointer(game, draw, {target, shared, 4u, sp + 0x40u, coordinates, used_colors});
}

} // namespace gt::game
