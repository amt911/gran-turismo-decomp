// Structured rewrites of functions from 08AF3870 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AF3870_zr461 {

using namespace gt::game::structured;

namespace {

static void copy_vector_zr461(Runtime &rt, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 12u; offset += 4u) put(rt, to + offset, word(rt, from + offset));
}

// A column of a 4x4 matrix (three floats, 0x10 apart) into a vector.
static void copy_column_zr461(Runtime &rt, u32 to, u32 column) {
    for (u32 row = 0u; row < 3u; ++row) put(rt, to + row * 4u, word(rt, column + row * 0x10u));
}

// 0x08B509EC (look-at matrix into view): eye, centre and up.x / up.y in f12-f19, up.z on the stack.
static void look_at_zr461(Runtime &rt, AllegrexContext &ctx, u32 view, u32 eye, u32 centre, u32 up, u32 stack) {
    const float up_z = float_at(rt, up + 8u);
    const float eye_x = float_at(rt, eye), eye_y = float_at(rt, eye + 4u), eye_z = float_at(rt, eye + 8u);
    const float centre_x = float_at(rt, centre), centre_y = float_at(rt, centre + 4u), centre_z = float_at(rt, centre + 8u);
    const float up_x = float_at(rt, up), up_y = float_at(rt, up + 4u);
    put_float(rt, stack, up_z);
    call(rt, ctx, 0x08B509ECu, {view}, {eye_x, eye_y, eye_z, centre_x, centre_y, centre_z, up_x, up_y});
}

// Copies the 0x3C-byte record a callee built to result: three blocks of four words, then the last three.
static void copy_record_zr461(Runtime &rt, u32 result, u32 record) {
    for (u32 offset = 0u; offset < 0x30u; offset += 0x10u) {
        const u32 first = word(rt, record + offset), second = word(rt, record + offset + 4u);
        const u32 third = word(rt, record + offset + 8u), fourth = word(rt, record + offset + 12u);
        put(rt, result + offset, first);
        put(rt, result + offset + 4u, second);
        put(rt, result + offset + 8u, third);
        put(rt, result + offset + 12u, fourth);
    }
    const u32 last = word(rt, record + 0x38u), head = word(rt, record + 0x30u), middle = word(rt, record + 0x34u);
    put(rt, result + 0x38u, last);
    put(rt, result + 0x30u, head);
    put(rt, result + 0x34u, middle);
}

} // namespace

// Camera fitting for a point cloud (self, camera, count, points, transform): computes the camera matrix and projection,
// then four passes aim the view at the points' centre and solve a shift and a scale per axis. Writes view at self+0x60,
// projection at self+0x20.
void func_08AF3870(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 camera = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 points = argument(ctx, 3);
    const u32 transform = argument(ctx, 4);
    GuestFrame frame(ctx, 0x240u);
    const u32 stack = frame.at(0x0u);
    const u32 centre = frame.at(0x58u);
    const u32 eye = frame.at(0x64u);
    const u32 up = frame.at(0x70u);
    const u32 scales = frame.at(0x7Cu);
    const u32 shifts = frame.at(0x88u);
    const u32 camera_matrix = frame.at(0xB0u);
    const u32 projection = frame.at(0xF0u);
    const u32 view = frame.at(0x130u);
    const u32 view_transform = frame.at(0x170u);
    const u32 extents = frame.at(0x1B0u);

    // The two trailing arguments are stored into the caller's own argument area before the first call.
    put(rt, frame.at(0x1F0u), points);
    put(rt, frame.at(0x1F4u), transform);

    call_virtual(rt, ctx, camera, 0xCu, {camera_matrix, camera});
    call(rt, ctx, 0x08B507B8u, {camera_matrix});
    call_virtual(rt, ctx, camera, 8u, {projection, camera});
    const float aspect = call_float(rt, ctx, 0x08AF4B0Cu, {projection});

    put(rt, centre, 0u);
    put(rt, eye, word(rt, frame.at(0xE0u)));
    put(rt, eye + 4u, word(rt, frame.at(0xE4u)));
    put(rt, centre + 4u, 0u);
    put(rt, eye + 8u, word(rt, frame.at(0xE8u)));
    put(rt, up, word(rt, frame.at(0xC0u)));
    put(rt, centre + 8u, 0u);
    put(rt, up + 4u, word(rt, frame.at(0xC4u)));
    put(rt, up + 8u, word(rt, frame.at(0xC8u)));

    for (s32 index = 0; index < count; ++index) {
        copy_vector_zr461(rt, scales, points + static_cast<u32>(index) * 12u);
        call(rt, ctx, 0x08B4ACE0u, {shifts, transform, scales});
        call(rt, ctx, 0x08B4AA34u, {centre, centre, shifts});
    }
    call(rt, ctx, 0x08B4A610u, {centre}, {static_cast<float>(count)});

    for (u32 pass = 0u; pass < 4u; ++pass) {
        give(ctx, 0xFFFFFFFFu);  // left by the two delay loops below
        look_at_zr461(rt, ctx, view, eye, centre, up, stack);
        call(rt, ctx, 0x08B4E9CCu, {view_transform, view, transform});

        put(rt, extents + 4u, 0x7F7FFFFFu);
        put(rt, extents + 0xCu, 0xFF7FFFFFu);
        put(rt, extents, 0x7F7FFFFFu);
        put(rt, extents + 8u, 0xFF7FFFFFu);
        for (s32 index = 0; index < count; ++index) {
            copy_vector_zr461(rt, frame.at(0x94u), points + static_cast<u32>(index) * 12u);
            call(rt, ctx, 0x08B4ACE0u, {frame.at(0xA0u), view_transform, frame.at(0x94u)});
            // Track the points with the lowest and highest projected coordinate per axis; the records at extents+0x10.. and
            // extents+0x28.. walk in steps of 12 bytes, one record per axis updated.
            u32 low_record = extents + 0x10u;
            u32 high_record = extents + 0x20u;
            for (u32 axis = 0u; axis < 2u; ++axis) {
                const float scaled = float_at(rt, frame.at(0xA0u) + axis * 4u) / -float_at(rt, frame.at(0xA8u));
                if (scaled < float_at(rt, extents + axis * 4u)) {
                    put_float(rt, extents + axis * 4u, scaled);
                    put_float(rt, low_record, float_at(rt, frame.at(0xA0u)));
                    put_float(rt, low_record + 4u, float_at(rt, frame.at(0xA4u)));
                    put_float(rt, low_record + 8u, float_at(rt, frame.at(0xA8u)));
                }
                low_record += 0xCu;
                if (float_at(rt, extents + 8u + axis * 4u) < scaled) {
                    put_float(rt, extents + 8u + axis * 4u, scaled);
                    put_float(rt, high_record + 8u, float_at(rt, frame.at(0xA0u)));
                    put_float(rt, high_record + 0xCu, float_at(rt, frame.at(0xA4u)));
                    put_float(rt, high_record + 0x10u, float_at(rt, frame.at(0xA8u)));
                }
                high_record += 0xCu;
            }
        }

        for (u32 axis = 0u; axis < 2u; ++axis) {
            const float upper = float_at(rt, extents + 8u + axis * 4u);
            const float lower = float_at(rt, extents + axis * 4u);
            const float window_low = float_at(rt, self + 4u + axis * 4u);
            const float window_high = float_at(rt, self + 0xCu + axis * 4u);
            const float low_lower = psp_mul(window_low, lower);
            const float high_lower = psp_mul(window_high, lower);
            const float high_upper = psp_mul(window_high, upper);
            const float middle = window_low - window_high - psp_mul(upper, low_lower) + psp_mul(upper, high_lower);
            const float constant = psp_mul(psp_mul(psp_mul(window_low, upper) - high_lower, -4.0f), high_upper - low_lower);
            const float leading = low_lower - high_upper;
            const float root = std::sqrt(psp_mul(middle, middle) + constant);
            const u32 shift_slot = shifts + axis * 4u;
            if (leading == 0.0f) {
                put_float(rt, shift_slot, (lower + upper) / (psp_mul(lower, upper) - 1.0f));
            } else {
                const float half = 0.5f / leading;
                float shift = psp_mul(half, middle + root);
                const float alternate = psp_mul(half, middle - root);
                if (1.0f <= psp_mul(lower, shift) || 1.0f <= psp_mul(upper, shift)) shift = alternate;
                put_float(rt, shift_slot, shift);
            }
            const float shift = float_at(rt, shift_slot);
            const float span = window_high - window_low;
            const float lower_ratio = (lower + shift) / (1.0f - psp_mul(lower, shift));
            const float upper_ratio = (upper + shift) / (1.0f - psp_mul(upper, shift));
            put_float(rt, scales + axis * 4u, (upper_ratio - lower_ratio) / span);
        }

        const float scale_y = float_at(rt, scales + 4u);
        const float scale_x = float_at(rt, scales);
        const float fitted_x = psp_mul(aspect, scale_y);
        if (fitted_x < scale_x) {
            const float fitted_y = scale_x / aspect;
            const float inverse_x = 1.0f / scale_x;
            const float window_low = float_at(rt, self + 8u);
            const float window_high = float_at(rt, self + 0x10u);
            const float lower = float_at(rt, extents + 4u);
            const float upper = float_at(rt, extents + 0xCu);
            const float inverse_y = 1.0f / fitted_y;
            put_float(rt, projection, inverse_x);
            put_float(rt, projection + 0x14u, inverse_y);
            const float shift = call_float(rt, ctx, 0x08AF3270u, {}, {fitted_y, window_low, window_high, lower, upper});
            put_float(rt, shifts + 4u, shift);
        } else {
            const float inverse_y = 1.0f / scale_y;
            const float inverse_x = 1.0f / fitted_x;
            const float window_low = float_at(rt, self + 4u);
            const float window_high = float_at(rt, self + 0xCu);
            const float lower = float_at(rt, extents);
            const float upper = float_at(rt, extents + 8u);
            put_float(rt, projection + 0x14u, inverse_y);
            put_float(rt, projection, inverse_x);
            const float shift = call_float(rt, ctx, 0x08AF3270u, {}, {fitted_x, window_low, window_high, lower, upper});
            put_float(rt, shifts, shift);
        }

        put(rt, frame.at(0x4Cu), word(rt, centre));
        put(rt, frame.at(0x54u), word(rt, centre + 8u));
        put(rt, frame.at(0x50u), word(rt, centre + 4u));
        call(rt, ctx, 0x08B4AA68u, {frame.at(0x4Cu), frame.at(0x4Cu), eye});
        const float distance = std::sqrt(call_float(rt, ctx, 0x08B4A720u, {frame.at(0x4Cu)}));

        copy_column_zr461(rt, frame.at(0x28u), view);
        call(rt, ctx, 0x08B4A5E8u, {frame.at(0x28u)}, {distance});
        const float shift_x = float_at(rt, shifts);
        copy_vector_zr461(rt, frame.at(0x34u), frame.at(0x28u));
        call(rt, ctx, 0x08B4A5E8u, {frame.at(0x34u)}, {shift_x});

        copy_column_zr461(rt, frame.at(0x10u), view + 4u);
        call(rt, ctx, 0x08B4A5E8u, {frame.at(0x10u)}, {distance});
        const float shift_y = float_at(rt, shifts + 4u);
        copy_vector_zr461(rt, frame.at(0x1Cu), frame.at(0x10u));
        call(rt, ctx, 0x08B4A5E8u, {frame.at(0x1Cu)}, {shift_y});

        copy_vector_zr461(rt, frame.at(0x40u), frame.at(0x34u));
        call(rt, ctx, 0x08B4AA34u, {frame.at(0x40u), frame.at(0x40u), frame.at(0x1Cu)});
        call(rt, ctx, 0x08B4AA68u, {centre, centre, frame.at(0x40u)});
    }

    give(ctx, 2u);  // the delay slot of the pass loop's branch
    look_at_zr461(rt, ctx, self + 0x60u, eye, centre, up, stack);
    call(rt, ctx, 0x08B4E734u, {self + 0x20u, projection});
}

// Calls 0x08B0F570(record, value1, &block, flag) with block {0, 0, pair.lo, pair.hi} from the pair at a2, then copies the
// 0x3C-byte record (built at frame+0x10) to result and returns result.
void func_08B0FC00(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 value1 = argument(ctx, 1);
    const u32 pair = argument(ctx, 2);
    const u32 flag = argument(ctx, 3) & 0xFFu;
    GuestFrame frame(ctx, 0x60u);
    const Saved saved(rt, ctx, frame, {{16u, 0x50u}, {17u, 0x54u}, {31u, 0x58u}});
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(8u), word(rt, pair));
    put(rt, frame.at(0xCu), word(rt, pair + 4u));
    call(rt, ctx, 0x08B0F570u, {frame.at(0x10u), value1, frame.at(0u), flag});
    copy_record_zr461(rt, result, frame.at(0x10u));
    give(ctx, result);
}

// Calls 0x08B0F4E0(record, value1, value2, &block, flag) with block {0, 0, pair.lo, pair.hi} from the pair at a3, then
// copies the 0x3C-byte record (built at frame+0x10) to result and returns result.
void func_08B0FCA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 value1 = argument(ctx, 1);
    const u32 value2 = argument(ctx, 2);
    const u32 pair = argument(ctx, 3);
    const u32 flag = argument(ctx, 4) & 0xFFu;
    GuestFrame frame(ctx, 0x60u);
    const Saved saved(rt, ctx, frame, {{16u, 0x50u}, {17u, 0x54u}, {31u, 0x58u}});
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(8u), word(rt, pair));
    put(rt, frame.at(0xCu), word(rt, pair + 4u));
    call(rt, ctx, 0x08B0F4E0u, {frame.at(0x10u), value1, value2, frame.at(0u), flag});
    copy_record_zr461(rt, result, frame.at(0x10u));
    give(ctx, result);
}

} // namespace st_08AF3870_zr461
} // namespace gt::game

GT_DECOMP(0x08AF3870u, gt::game::st_08AF3870_zr461::func_08AF3870, gt::ReturnKind::Void);
GT_DECOMP(0x08B0FC00u, gt::game::st_08AF3870_zr461::func_08B0FC00, gt::ReturnKind::Word);
GT_DECOMP(0x08B0FCA4u, gt::game::st_08AF3870_zr461::func_08B0FCA4, gt::ReturnKind::Word);
