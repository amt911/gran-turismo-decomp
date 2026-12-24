// Structured rewrites of functions from 08AF2AEC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AF2AEC {

using namespace gt::game::structured;

namespace {

// The FPU square root: a negative argument gives the PSP's default NaN, not the host's.
static float square_root_620(float value) { return value < 0.0f ? float_of(0x7FC00000u) : std::sqrt(value); }

// Copies a vector of three floats (bit for bit).
static void copy_vector_620(Runtime &rt, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 12u; offset += 4u) put(rt, to + offset, word(rt, from + offset));
}

// Copies a column of a 4x4 matrix (three floats, 0x10 apart) into a vector.
static void copy_column_620(Runtime &rt, u32 to, u32 column) {
    for (u32 row = 0u; row < 3u; ++row) put(rt, to + row * 4u, word(rt, column + row * 0x10u));
}

// Builds the view matrix at `destination` (0x08B509EC) from the eye, target and up vectors; up.z goes on the stack.
static void look_at_620(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 eye, u32 target, u32 up, u32 stack) {
    const float up_z = float_at(rt, up + 8u);
    const float eye_x = float_at(rt, eye), eye_y = float_at(rt, eye + 4u), eye_z = float_at(rt, eye + 8u);
    const float target_x = float_at(rt, target), target_y = float_at(rt, target + 4u), target_z = float_at(rt, target + 8u);
    const float up_x = float_at(rt, up), up_y = float_at(rt, up + 4u);
    put_float(rt, stack, up_z);
    call(rt, ctx, 0x08B509ECu, {destination},
         {eye_x, eye_y, eye_z, target_x, target_y, target_z, up_x, up_y});
}

// Widens the two x/-z, y/-z ranges at `extents` (two minima, two maxima) with a projected point, and keeps the points that
// set them: the minimum points at extents + 0x10 and the maximum points at extents + 0x28, 12 bytes per axis.
static void keep_extreme_points_620(Runtime &rt, u32 projected, u32 extents) {
    for (u32 axis = 0u; axis < 2u; ++axis) {
        const float depth = -float_at(rt, projected + 8u);
        const float ratio = float_at(rt, projected + axis * 4u) / depth;
        const u32 minimum = extents + axis * 4u;
        if (ratio < float_at(rt, minimum)) {
            put_float(rt, minimum, ratio);
            copy_vector_620(rt, extents + 0x10u + axis * 12u, projected);
        }
        if (float_at(rt, minimum + 8u) < ratio) {
            put_float(rt, minimum + 8u, ratio);
            copy_vector_620(rt, extents + 0x28u + axis * 12u, projected);
        }
    }
}

} // namespace

// Pushes a 16-byte entry (a1, a2, a3, t0) on the stack of the object a0 points to (count at +0xA4, entries from +0x64).
// Returns the entry's address minus 4.
void func_08AF2AEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 stack = word(rt, argument(ctx, 0));
    const u32 count = word(rt, stack + 0xA4u);
    const u32 slot = stack + count * 16u + 0x60u;
    put(rt, stack + 0xA4u, count + 1u);
    put(rt, slot + 4u, argument(ctx, 1));
    put(rt, slot + 0x10u, argument(ctx, 4));
    put(rt, slot + 8u, argument(ctx, 2));
    put(rt, slot + 0xCu, argument(ctx, 3));
    give(ctx, slot);
}

// Pops the top 16-byte entry of the stack a0 points to into the four words at a1, a2, a3 and t0.
void func_08AF2B20(Runtime &rt, AllegrexContext &ctx) {
    const u32 stack = word(rt, argument(ctx, 0));
    const u32 count = word(rt, stack + 0xA4u) - 1u;
    put(rt, stack + 0xA4u, count);
    const u32 slot = stack + count * 16u + 0x60u;
    put(rt, argument(ctx, 1), word(rt, slot + 4u));
    put(rt, argument(ctx, 2), word(rt, slot + 8u));
    put(rt, argument(ctx, 3), word(rt, slot + 0xCu));
    const u32 last = word(rt, slot + 0x10u);
    put(rt, argument(ctx, 4), last);
    give(ctx, last);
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

    call_virtual(rt, ctx, camera, 0xCu, {camera_matrix, camera});
    call(rt, ctx, 0x08B507B8u, {camera_matrix});
    call_virtual(rt, ctx, camera, 8u, {frame.at(0xB0u), camera});
    call(rt, ctx, 0x08B4E734u, {self + 0x20u, frame.at(0xB0u)});

    const float inverse_height = 1.0f / float_at(rt, self + 0x34u);
    const float inverse_width = 1.0f / float_at(rt, self + 0x20u);
    copy_vector_620(rt, eye, frame.at(0x120u));
    put(rt, up, word(rt, frame.at(0x100u)));
    put(rt, up + 4u, word(rt, frame.at(0x104u)));
    put_float(rt, scales + 4u, inverse_height);
    put_float(rt, scales, inverse_width);
    put(rt, up + 8u, word(rt, frame.at(0x108u)));
    copy_vector_620(rt, direction, frame.at(0x110u));

    for (u32 pass = 0u; pass < 4u; ++pass) {
        copy_vector_620(rt, target, eye);
        call(rt, ctx, 0x08B4AA68u, {target, target, direction});
        give(ctx, 0xFFFFFFFFu);  // left by two delay loops
        look_at_620(rt, ctx, view, eye, target, up, stack);
        call(rt, ctx, 0x08B4E9CCu, {view_transform, view, transform});

        put(rt, extents + 4u, 0x7F7FFFFFu);
        put(rt, extents + 0xCu, 0xFF7FFFFFu);
        put(rt, extents, 0x7F7FFFFFu);
        put(rt, extents + 8u, 0xFF7FFFFFu);
        for (s32 index = 0; index < count; ++index) {
            copy_vector_620(rt, point, points + static_cast<u32>(index) * 12u);
            call(rt, ctx, 0x08B4ACE0u, {projected, view_transform, point});
            keep_extreme_points_620(rt, projected, extents);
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
        give(ctx, other_upper);  // nothing after this writes v0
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

        // eye += direction * distance - view x axis * offset x - view y axis * offset y.
        copy_vector_620(rt, frame.at(0x38u), direction);
        call(rt, ctx, 0x08B4A5E8u, {frame.at(0x38u)}, {distance});
        const float offset_x = float_at(rt, offsets);
        copy_column_620(rt, frame.at(0x2Cu), view);
        call(rt, ctx, 0x08B4A5E8u, {frame.at(0x2Cu)}, {offset_x});
        copy_vector_620(rt, frame.at(0x44u), frame.at(0x38u));
        call(rt, ctx, 0x08B4AA68u, {frame.at(0x44u), frame.at(0x44u), frame.at(0x2Cu)});
        const float offset_y = float_at(rt, offsets + 4u);
        copy_column_620(rt, frame.at(0x20u), view + 4u);
        call(rt, ctx, 0x08B4A5E8u, {frame.at(0x20u)}, {offset_y});
        copy_vector_620(rt, frame.at(0x50u), frame.at(0x44u));
        call(rt, ctx, 0x08B4AA68u, {frame.at(0x50u), frame.at(0x50u), frame.at(0x20u)});
        call(rt, ctx, 0x08B4AA34u, {eye, eye, frame.at(0x50u)});
    }

    copy_vector_620(rt, projected, eye);
    call(rt, ctx, 0x08B4AA68u, {projected, projected, direction});
    look_at_620(rt, ctx, self + 0x60u, eye, projected, up, stack);
}

// Jumps to 0x08AF3300 when the low byte of the sixth argument (t1) is set, else to 0x08AF3870; same arguments.
void func_08AF3E2C(Runtime &rt, AllegrexContext &ctx) {
    static_cast<void>(rt);
    if ((argument(ctx, 5) & 0xFFu) != 0u) {
        tail_call(ctx, 0x08AF3300u, {});
    } else {
        tail_call(ctx, 0x08AF3870u, {});
    }
}

// Passes a1 to the virtual +0x30 of the object at a0+8; without an object, keeps a1 at a0+4.
void func_08AF4060(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 object = word(rt, self + 8u);
    if (object == 0u) {
        put(rt, self + 4u, value);
        give(ctx, 0u);
        return;
    }
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 0x30u);
    give(ctx, table);
    tail_call(ctx, method, {object, value});
}

// Calls the virtual +0x14 of a1's object (+4, else +8) with (a0, object); with neither, zeroes the three words at a0.
// Returns a0.
void func_08AF4130(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    u32 object = word(rt, owner + 4u);
    if (object == 0u) object = word(rt, owner + 8u);
    if (object == 0u) {
        put(rt, result, 0u);
        put(rt, result + 4u, 0u);
        put(rt, result + 8u, 0u);
    } else {
        call_virtual(rt, ctx, object, 0x14u, {result, object});
    }
    give(ctx, result);
}

} // namespace st_08AF2AEC
} // namespace gt::game

GT_DECOMP(0x08AF2AECu, gt::game::st_08AF2AEC::func_08AF2AEC, gt::ReturnKind::Word);
GT_DECOMP(0x08AF2B20u, gt::game::st_08AF2AEC::func_08AF2B20, gt::ReturnKind::Void);
GT_DECOMP(0x08AF3300u, gt::game::st_08AF2AEC::func_08AF3300, gt::ReturnKind::Word);
GT_DECOMP(0x08AF3E2Cu, gt::game::st_08AF2AEC::func_08AF3E2C, gt::ReturnKind::Word);
GT_DECOMP(0x08AF4060u, gt::game::st_08AF2AEC::func_08AF4060, gt::ReturnKind::Word);
GT_DECOMP(0x08AF4130u, gt::game::st_08AF2AEC::func_08AF4130, gt::ReturnKind::Word);
