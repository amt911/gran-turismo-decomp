// Structured rewrites of functions from 08969B98 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08969B98 {

using namespace gt::game::structured;

// Writes the layout's screen box (+0x70..+0x7C, interpreted by the mode from 0x08965BD4) into the non-null outputs
// (x, y, w, h): mode 3 copies it; 2 adds the parent's (0x08965BE0) position; 1 scales by the parent's size and adds its
// position; any other mode writes nothing. v0: 1 for mode 3 and others, else what the parent calls leave.
void func_08969B98(Runtime &rt, AllegrexContext &ctx) {
    const u32 layout = argument(ctx, 0);
    const u32 x = argument(ctx, 1);
    const u32 y = argument(ctx, 2);
    const u32 w = argument(ctx, 3);
    const u32 h = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    const Saved saved(rt, ctx, frame, {{20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}, {31u, 0x24u}});
    const u32 mode = call(rt, ctx, 0x08965BD4u, {layout});
    if (mode == 2u) {
        put(rt, frame.at(8u), 0u);
        put(rt, frame.at(12u), 0u);
        const u32 parent = call(rt, ctx, 0x08965BE0u, {layout});
        if (parent != 0u) call(rt, ctx, 0x08969B98u, {parent, frame.at(8u), frame.at(12u), 0u, 0u});
        if (x != 0u) put_float(rt, x, float_at(rt, layout + 0x70u) + float_at(rt, frame.at(8u)));
        if (y != 0u) put_float(rt, y, float_at(rt, layout + 0x74u) + float_at(rt, frame.at(12u)));
    } else if (mode == 3u) {
        if (x != 0u) put_float(rt, x, float_at(rt, layout + 0x70u));
        if (y != 0u) put_float(rt, y, float_at(rt, layout + 0x74u));
        give(ctx, 1u);
    } else if (mode == 1u) {
        const u32 parent = call(rt, ctx, 0x08965BE0u, {layout});
        if (parent == 0u) return;
        call(rt, ctx, 0x08969B98u, {parent, frame.at(0u), frame.at(4u), frame.at(12u), frame.at(8u)});
        const float px = float_at(rt, frame.at(0u));
        const float py = float_at(rt, frame.at(4u));
        const float pw = float_at(rt, frame.at(12u));
        const float ph = float_at(rt, frame.at(8u));
        if (x != 0u) put_float(rt, x, psp_mul(float_at(rt, layout + 0x70u), pw) + px);
        if (y != 0u) put_float(rt, y, psp_mul(float_at(rt, layout + 0x74u), ph) + py);
        if (w != 0u) put_float(rt, w, psp_mul(float_at(rt, layout + 0x78u), pw));
        if (h != 0u) put_float(rt, h, psp_mul(float_at(rt, layout + 0x7Cu), ph));
        return;
    } else {
        give(ctx, 1u);
        return;
    }
    if (w != 0u) put_float(rt, w, float_at(rt, layout + 0x78u));
    if (h != 0u) put_float(rt, h, float_at(rt, layout + 0x7Cu));
}

// Fits a camera to points: a0 = output (projection from +0x20, view at +0x60, window rectangle at +4), a1 = camera object,
// a2 = point count, a3 = 12-byte points, t0 = their transform. Four passes move the eye until the points fill the window.
void func_08AF3300(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 camera = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 points = argument(ctx, 3);
    const u32 transform = argument(ctx, 4);
    GuestFrame frame(ctx, 0x240u);
    const u32 stack = frame.at(0x0u);
    const u32 scales = frame.at(0x10u);      // one per axis
    const u32 offsets = frame.at(0x18u);     // one per axis
    const u32 eye = frame.at(0x5Cu);
    const u32 up = frame.at(0x68u);
    const u32 direction = frame.at(0x74u);
    const u32 target = frame.at(0x80u);
    const u32 point = frame.at(0x8Cu);
    const u32 projected = frame.at(0x98u);
    const u32 camera_matrix = frame.at(0xF0u);
    const u32 view = frame.at(0x130u);
    const u32 view_transform = frame.at(0x170u);
    const u32 extents = frame.at(0x1B0u);    // minimum x, y, then maximum x, y
    const u32 lower_points = frame.at(0x1C0u);
    const u32 upper_points = frame.at(0x1D8u);

    put(rt, frame.at(0x1F0u), points);
    put(rt, frame.at(0x1F4u), transform);
    call_virtual(rt, ctx, camera, 0xCu, {camera_matrix, camera});
    call(rt, ctx, 0x08B507B8u, {camera_matrix});
    call_virtual(rt, ctx, camera, 8u, {frame.at(0xB0u), camera});
    call(rt, ctx, 0x08B4E734u, {self + 0x20u, frame.at(0xB0u)});

    const float inverse_height = 1.0f / float_at(rt, self + 0x34u);
    const float inverse_width = 1.0f / float_at(rt, self + 0x20u);
    for (u32 offset = 0u; offset < 12u; offset += 4u) put(rt, eye + offset, word(rt, frame.at(0x120u) + offset));
    put_float(rt, scales + 4u, inverse_height);
    put_float(rt, scales, inverse_width);
    put(rt, frame.at(0x14u), bits_of(inverse_height));
    put(rt, frame.at(0x10u), bits_of(inverse_width));
    for (u32 offset = 0u; offset < 12u; offset += 4u) {
        put(rt, up + offset, word(rt, frame.at(0x100u) + offset));
        put(rt, direction + offset, word(rt, frame.at(0x110u) + offset));
    }

    for (u32 pass = 0u; pass < 4u; ++pass) {
        for (u32 offset = 0u; offset < 12u; offset += 4u) put(rt, target + offset, word(rt, eye + offset));
        call(rt, ctx, 0x08B4AA68u, {target, target, direction});
        const float up_z = float_at(rt, up + 8u);
        const float eye_x = float_at(rt, eye), eye_y = float_at(rt, eye + 4u), eye_z = float_at(rt, eye + 8u);
        const float target_x = float_at(rt, target), target_y = float_at(rt, target + 4u), target_z = float_at(rt, target + 8u);
        const float up_x = float_at(rt, up), up_y = float_at(rt, up + 4u);
        put_float(rt, stack, up_z);
        call(rt, ctx, 0x08B509ECu, {view}, {eye_x, eye_y, eye_z, target_x, target_y, target_z, up_x, up_y});
        call(rt, ctx, 0x08B4E9CCu, {view_transform, view, transform});

        put(rt, extents + 4u, 0x7F7FFFFFu);
        put(rt, extents + 0xCu, 0xFF7FFFFFu);
        put(rt, extents, 0x7F7FFFFFu);
        put(rt, extents + 8u, 0xFF7FFFFFu);
        for (s32 index = 0; index < count; ++index) {
            const u32 source = points + static_cast<u32>(index) * 12u;
            for (u32 offset = 0u; offset < 12u; offset += 4u) put(rt, point + offset, word(rt, source + offset));
            call(rt, ctx, 0x08B4ACE0u, {projected, view_transform, point});
            for (u32 axis = 0u; axis < 2u; ++axis) {
                const float depth = -float_at(rt, projected + 8u);
                const float ratio = float_at(rt, projected + axis * 4u) / depth;
                const u32 minimum = extents + axis * 4u;
                if (ratio < float_at(rt, minimum)) {
                    put_float(rt, minimum, ratio);
                    for (u32 offset = 0u; offset < 12u; offset += 4u) {
                        put(rt, extents + 0x10u + axis * 12u + offset, word(rt, projected + offset));
                    }
                }
                if (float_at(rt, minimum + 8u) < ratio) {
                    put_float(rt, minimum + 8u, ratio);
                    for (u32 offset = 0u; offset < 12u; offset += 4u) {
                        put(rt, extents + 0x28u + axis * 12u + offset, word(rt, projected + offset));
                    }
                }
            }
        }

        // The window is (self + 4, self + 8) to (self + 0xC, self + 0x10).
        const float low_y = float_at(rt, self + 8u);
        const float high_y = float_at(rt, self + 0x10u);
        const float low_x = float_at(rt, self + 4u);
        const float high_x = float_at(rt, self + 0xCu);
        const float extent_x = float_at(rt, extents + 8u) - float_at(rt, extents);
        const float size_x = psp_mul(high_x - low_x, inverse_width);
        const float size_y = psp_mul(inverse_height, high_y - low_y);
        const float extent_y = float_at(rt, extents + 0xCu) - float_at(rt, extents + 4u);
        const u32 axis = (extent_x / size_x <= extent_y / size_y) ? 1u : 0u;

        // The tighter axis fixes the distance of the eye and its own offset.
        const float scale = float_at(rt, scales + axis * 4u);
        const float high = psp_mul(scale, float_at(rt, self + 0xCu + axis * 4u));
        const float low = psp_mul(float_at(rt, self + 4u + axis * 4u), scale);
        const u32 lower_point = lower_points + axis * 12u;
        const u32 upper_point = upper_points + axis * 12u;
        const float lower_depth = -float_at(rt, lower_point + 8u);
        const float upper_depth = -float_at(rt, upper_point + 8u);
        const float product = psp_mul(low, high);
        const float lower_side = float_at(rt, lower_point + axis * 4u);
        const float upper_side = float_at(rt, upper_point + axis * 4u);
        const float offset = (psp_mul(lower_depth, product) - psp_mul(upper_depth, product) - psp_mul(high, lower_side) +
                              psp_mul(low, upper_side)) /
                             (high - low);
        const float distance = (upper_side + (psp_mul(low, lower_depth) - psp_mul(high, upper_depth) - lower_side)) /
                               (high - low);

        // The other axis only needs its offset at that distance.
        const u32 other = axis ^ 1u;
        const float other_scale = float_at(rt, scales + other * 4u);
        const float other_high = psp_mul(other_scale, float_at(rt, self + 0xCu + other * 4u));
        const float other_low = psp_mul(float_at(rt, self + 4u + other * 4u), other_scale);
        const u32 other_lower = lower_points + other * 12u;
        const u32 other_upper = upper_points + other * 12u;
        put_float(rt, offsets + axis * 4u, offset);
        const float from_lower = distance - float_at(rt, other_lower + 8u);
        const float from_upper = distance - float_at(rt, other_upper + 8u);
        const float other_lower_side = float_at(rt, other_lower + other * 4u);
        const float other_upper_side = float_at(rt, other_upper + other * 4u);
        const float other_offset =
            (psp_mul(from_upper, psp_mul(other_low, from_lower)) + psp_mul(from_upper, psp_mul(other_high, from_lower)) -
             psp_mul(other_lower_side, from_upper) - psp_mul(from_lower, other_upper_side)) /
            (from_lower + from_upper);
        put_float(rt, offsets + other * 4u, other_offset);
        give(ctx, other_upper);  // left in v0: the vector calls below and after the loop do not set it

        // eye += direction * distance - view x axis * offset x - view y axis * offset y.
        for (u32 offset_index = 0u; offset_index < 12u; offset_index += 4u) {
            put(rt, frame.at(0x38u) + offset_index, word(rt, direction + offset_index));
        }
        call(rt, ctx, 0x08B4A5E8u, {frame.at(0x38u)}, {distance});
        const float offset_x = float_at(rt, offsets);
        for (u32 row = 0u; row < 3u; ++row) put(rt, frame.at(0x2Cu) + row * 4u, word(rt, view + row * 0x10u));
        call(rt, ctx, 0x08B4A5E8u, {frame.at(0x2Cu)}, {offset_x});
        for (u32 offset_index = 0u; offset_index < 12u; offset_index += 4u) {
            put(rt, frame.at(0x44u) + offset_index, word(rt, frame.at(0x38u) + offset_index));
        }
        call(rt, ctx, 0x08B4AA68u, {frame.at(0x44u), frame.at(0x44u), frame.at(0x2Cu)});
        const float offset_y = float_at(rt, offsets + 4u);
        for (u32 row = 0u; row < 3u; ++row) put(rt, frame.at(0x20u) + row * 4u, word(rt, view + 4u + row * 0x10u));
        call(rt, ctx, 0x08B4A5E8u, {frame.at(0x20u)}, {offset_y});
        for (u32 offset_index = 0u; offset_index < 12u; offset_index += 4u) {
            put(rt, frame.at(0x50u) + offset_index, word(rt, frame.at(0x44u) + offset_index));
        }
        call(rt, ctx, 0x08B4AA68u, {frame.at(0x50u), frame.at(0x50u), frame.at(0x20u)});
        call(rt, ctx, 0x08B4AA34u, {eye, eye, frame.at(0x50u)});
    }

    for (u32 offset = 0u; offset < 12u; offset += 4u) put(rt, projected + offset, word(rt, eye + offset));
    call(rt, ctx, 0x08B4AA68u, {projected, projected, direction});
    const float up_z = float_at(rt, up + 8u);
    const float eye_x = float_at(rt, eye), eye_y = float_at(rt, eye + 4u), eye_z = float_at(rt, eye + 8u);
    const float target_x = float_at(rt, projected), target_y = float_at(rt, projected + 4u), target_z = float_at(rt, projected + 8u);
    const float up_x = float_at(rt, up), up_y = float_at(rt, up + 4u);
    put_float(rt, stack, up_z);
    call(rt, ctx, 0x08B509ECu, {self + 0x60u}, {eye_x, eye_y, eye_z, target_x, target_y, target_z, up_x, up_y});
}

} // namespace st_08969B98
} // namespace gt::game

GT_DECOMP(0x08969B98u, gt::game::st_08969B98::func_08969B98, gt::ReturnKind::Word);
GT_DECOMP(0x08AF3300u, gt::game::st_08969B98::func_08AF3300, gt::ReturnKind::Word);
