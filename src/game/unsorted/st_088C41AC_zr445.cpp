// Structured rewrites of functions from 088C41AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088C41AC_zr445 {

using namespace gt::game::structured;

namespace {

// The world x / z bounds of a box's ground rectangle: position at +0x28, half sizes at +0x4C / -(+0x58) along the axis
// (+0x34, +0x3C) and +0x54 / -(+0x60) along the axis (+0x40, +0x48). The min / max order decides what a NaN does.
struct Bounds_zr445 {
    float lo_x, hi_x, lo_z, hi_z;
};

static Bounds_zr445 ground_bounds_zr445(Runtime &rt, u32 box, float x, float z) {
    const u32 matrix = box + 0x28u;
    const float left = -float_at(rt, matrix + 0x38u);
    const float front = float_at(rt, matrix + 0x24u);
    const float side_x = float_at(rt, matrix + 0xCu);
    const float right = float_at(rt, matrix + 0x2Cu);
    const float forward_x = float_at(rt, matrix + 0x18u);
    const float back = -float_at(rt, matrix + 0x30u);
    const float side_z = float_at(rt, matrix + 0x14u);
    const float forward_z = float_at(rt, matrix + 0x20u);

    const float x_front_left = psp_mul(front, side_x) + psp_mul(forward_x, left);
    const float x_front_right = psp_mul(front, side_x) + psp_mul(right, forward_x);
    const float x_back_right = psp_mul(right, forward_x) + psp_mul(side_x, back);
    const float x_back_left = psp_mul(forward_x, left) + psp_mul(side_x, back);
    const float z_front_left = psp_mul(front, side_z) + psp_mul(forward_z, left);
    const float z_front_right = psp_mul(front, side_z) + psp_mul(right, forward_z);
    const float z_back_right = psp_mul(right, forward_z) + psp_mul(side_z, back);
    const float z_back_left = psp_mul(forward_z, left) + psp_mul(side_z, back);

    Bounds_zr445 bounds;
    bounds.hi_x = std::max(std::max(x_front_right, x_front_left), std::max(x_back_left, x_back_right)) + x;
    bounds.hi_z = std::max(std::max(z_front_right, z_front_left), std::max(z_back_left, z_back_right)) + z;
    bounds.lo_x = std::min(std::min(x_back_right, x_back_left), std::min(x_front_left, x_front_right)) + x;
    bounds.lo_z = std::min(std::min(z_back_right, z_back_left), std::min(z_front_left, z_front_right)) + z;
    return bounds;
}

} // namespace

// Swept overlap of two oriented boxes: box_a (a0), box_b (a1), index (a2), flag (a3 & 0xFF), result (t0, weight at
// +0x44, byte +0x51). With |B.y - A.y| <= 5 and, with the flag clear, B in front of A along A's +0x40 direction,
// clips the relative motion (B - A at +0x64 / +0x6C) on the x and z extents of both boxes; on a hit (t_enter <=
// t_exit) raises result->+0x44 (and sets +0x51 = index unless -1) to 2, 1.5 / t_enter or 0. v0: 3 behind, -1 after.
void func_088C41AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 box_a = argument(ctx, 0);
    const u32 box_b = argument(ctx, 1);
    const u32 index = argument(ctx, 2);
    const u32 flag = argument(ctx, 3) & 0xFFu;
    const u32 result = argument(ctx, 4);
    const u32 position_a = box_a + 0x28u;
    const u32 position_b = box_b + 0x28u;
    const float dy = float_at(rt, position_b + 4u) - float_at(rt, position_a + 4u);
    if (5.0f < std::fabs(dy)) return;
    if (flag == 0u) {
        const float dx = float_at(rt, position_b) - float_at(rt, position_a);
        const float dz = float_at(rt, position_b + 8u) - float_at(rt, position_a + 8u);
        const float dot = psp_mul(dx, float_at(rt, box_a + 0x40u)) + psp_mul(dy, float_at(rt, box_a + 0x44u)) +
                          psp_mul(dz, float_at(rt, box_a + 0x48u));
        if (dot <= 0.0f) {
            give(ctx, 3u);
            return;
        }
    }
    give_pair(ctx, 0xFFFFFFFFu, 0xFFFFFFFFu);  // the two counting loops run out at -1
    const Bounds_zr445 a = ground_bounds_zr445(rt, box_a, float_at(rt, position_a), float_at(rt, position_a + 8u));
    const Bounds_zr445 b = ground_bounds_zr445(rt, box_b, float_at(rt, position_b), float_at(rt, position_b + 8u));
    const float dv = float_at(rt, box_b + 0x64u) - float_at(rt, box_a + 0x64u);
    const float dw = float_at(rt, box_b + 0x6Cu) - float_at(rt, box_a + 0x6Cu);
    constexpr float kMax = std::bit_cast<float>(0x7F7FFFFFu);
    float t_enter = 0.0f;
    float t_exit = kMax;
    if (dv < 0.0f) {
        if (b.hi_x < a.lo_x) return;
        if (a.hi_x < b.lo_x) {
            const float q = (a.hi_x - b.lo_x) / dv;
            t_enter = q < 0.0f ? 0.0f : q;
        }
        if (a.lo_x < b.hi_x) {
            const float q = (a.lo_x - b.hi_x) / dv;
            if (q < kMax) t_exit = q;
        }
    }
    if (0.0f < dv) {
        if (a.hi_x < b.lo_x) return;
        if (b.hi_x < a.lo_x) {
            const float q = (a.lo_x - b.hi_x) / dv;
            if (!(q < t_enter)) t_enter = q;
        }
        if (b.lo_x < a.hi_x) {
            const float q = (a.hi_x - b.lo_x) / dv;
            if (q < t_exit) t_exit = q;
        }
    }
    if (dw < 0.0f) {
        if (b.hi_z < a.lo_z) return;
        if (a.hi_z < b.lo_z) {
            const float q = (a.hi_z - b.lo_z) / dw;
            if (!(q < t_enter)) t_enter = q;
        }
        if (a.lo_z < b.hi_z) {
            const float q = (a.lo_z - b.hi_z) / dw;
            if (q < t_exit) t_exit = q;
        }
    }
    if (0.0f < dw) {
        if (a.hi_z < b.lo_z) return;
        if (b.hi_z < a.lo_z) {
            const float q = (a.lo_z - b.hi_z) / dw;
            if (!(q < t_enter)) t_enter = q;
        }
        if (b.lo_z < a.hi_z) {
            const float q = (a.hi_z - b.lo_z) / dw;
            if (q < t_exit) t_exit = q;
        }
    }
    if (t_exit < t_enter) return;
    float weight = 0.0f;
    if (t_enter < 3.0f) {
        weight = 2.0f;
        if (!(t_enter < 1.5f)) weight = 1.5f / t_enter;
    }
    if (!(float_at(rt, result + 0x44u) < weight)) return;
    if (index != 0xFFFFFFFFu) put8(rt, result + 0x51u, index);
    put_float(rt, result + 0x44u, weight);
}

} // namespace st_088C41AC_zr445
} // namespace gt::game

GT_DECOMP(0x088C41ACu, gt::game::st_088C41AC_zr445::func_088C41AC, gt::ReturnKind::Word);
