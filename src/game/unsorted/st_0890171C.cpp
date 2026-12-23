// Structured rewrites of functions from 0890171C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0890171C {

using namespace gt::game::structured;

// a0 = mesh, a1 = hit (output), a2/a3 = segment ends, t0 = grid cell: tests the segment against the cell's triangles
// (nearest hit wins) and fills the hit record (+0x0..+0x34). v0 = 1 on a hit, 0 otherwise.
void func_0890171C(Runtime &rt, AllegrexContext &ctx) {
    const u32 mesh = argument(ctx, 0);
    const u32 hit = argument(ctx, 1);
    const u32 from = argument(ctx, 2);
    const u32 to = argument(ctx, 3);
    const u32 cell = argument(ctx, 4);
    GuestFrame frame(ctx, 0x60u);

    const u32 grid = word(rt, mesh + 0x90u) + cell * 12u;
    const float from_x = float_at(rt, from), from_y = float_at(rt, from + 4u), from_z = float_at(rt, from + 8u);
    const float to_x = float_at(rt, to), to_y = float_at(rt, to + 4u), to_z = float_at(rt, to + 8u);
    const float dx = to_x - from_x, dy = to_y - from_y, dz = to_z - from_z;
    const s32 count = s32_at(rt, grid);
    if (count <= 0) {
        give(ctx, 0u);
        return;
    }

    const u32 triangles = word(rt, mesh + 0x88u);
    const u32 vertices = word(rt, mesh + 0x80u);
    u32 list = word(rt, grid + 4u);
    u32 best = 0xFFFFFFFFu;
    float best_t = float_of(0x7F7FFFFFu);
    float best_edge_ab = 0.0f, best_edge_bc = 0.0f, best_edge_ca = 0.0f;
    float best_normal_x = 0.0f, best_normal_y = 0.0f, best_normal_z = 0.0f;

    for (s32 tested = 0; tested != count; ++tested, list += 4u) {
        const u32 index = word(rt, list);
        const u32 triangle = triangles + index * 20u;
        const u32 a = vertices + word(rt, triangle) * 16u;
        const u32 b = vertices + word(rt, triangle + 4u) * 16u;
        const float pax = float_at(rt, a) - from_x, pay = float_at(rt, a + 4u) - from_y, paz = float_at(rt, a + 8u) - from_z;
        const float pbx = float_at(rt, b) - from_x, pby = float_at(rt, b + 4u) - from_y, pbz = float_at(rt, b + 8u) - from_z;

        // Which side of each edge the segment passes.
        const float ab_x = psp_mul(pay, pbz) - psp_mul(paz, pby);
        const float ab_y = psp_mul(paz, pbx) - psp_mul(pax, pbz);
        const float ab_z = psp_mul(pax, pby) - psp_mul(pay, pbx);
        const float edge_ab = psp_mul(dx, ab_x) + psp_mul(dy, ab_y) + psp_mul(dz, ab_z);
        if (0.0f < edge_ab) continue;

        const u32 c = vertices + word(rt, triangle + 8u) * 16u;
        const float pcx = float_at(rt, c) - from_x, pcy = float_at(rt, c + 4u) - from_y, pcz = float_at(rt, c + 8u) - from_z;
        const float ca_x = psp_mul(paz, pcy) - psp_mul(pay, pcz);
        const float ca_y = psp_mul(pax, pcz) - psp_mul(paz, pcx);
        const float ca_z = psp_mul(pay, pcx) - psp_mul(pax, pcy);
        const float edge_ca = psp_mul(dx, ca_x) + psp_mul(dy, ca_y) + psp_mul(dz, ca_z);
        if (0.0f < edge_ca) continue;

        const float bc_x = psp_mul(pby, pcz) - psp_mul(pbz, pcy);
        const float bc_y = psp_mul(pbz, pcx) - psp_mul(pbx, pcz);
        const float bc_z = psp_mul(pbx, pcy) - psp_mul(pby, pcx);
        const float edge_bc = psp_mul(dx, bc_x) + psp_mul(dy, bc_y) + psp_mul(dz, bc_z);
        if (0.0f < edge_bc) continue;

        const float ax = float_at(rt, a), ay = float_at(rt, a + 4u), az = float_at(rt, a + 8u);
        const float abx = float_at(rt, b) - ax, aby = float_at(rt, b + 4u) - ay, abz = float_at(rt, b + 8u) - az;
        const float acx = float_at(rt, c) - ax, acy = float_at(rt, c + 4u) - ay, acz = float_at(rt, c + 8u) - az;
        const float normal_x = psp_mul(aby, acz) - psp_mul(abz, acy);
        const float normal_y = psp_mul(abz, acx) - psp_mul(abx, acz);
        const float normal_z = psp_mul(abx, acy) - psp_mul(aby, acx);
        const float denominator = psp_mul(dx, normal_x) + psp_mul(dy, normal_y) + psp_mul(dz, normal_z);
        float t = 0.0f;
        if (denominator != 0.0f) {
            const float numerator = psp_mul(pax, normal_x) + psp_mul(pay, normal_y) + psp_mul(paz, normal_z);
            if (0.0f < numerator || numerator < denominator) continue;
            t = numerator / denominator;
        }
        if (!(t < best_t)) continue;
        best_t = t;
        best = index;
        best_edge_ab = edge_ab;
        best_edge_bc = edge_bc;
        best_edge_ca = edge_ca;
        best_normal_x = normal_x;
        best_normal_y = normal_y;
        best_normal_z = normal_z;
    }
    if (signed_of(best) < 0) {
        give(ctx, 0u);
        return;
    }

    // Hit point, cell and triangle.
    put_float(rt, hit, from_x + dx * best_t);
    put_float(rt, hit + 4u, float_at(rt, from + 4u) + best_t * (float_at(rt, to + 4u) - float_at(rt, from + 4u)));
    put(rt, hit + 0x34u, cell);
    put(rt, hit + 0x30u, best);
    put_float(rt, hit + 8u, float_at(rt, from + 8u) + best_t * (float_at(rt, to + 8u) - float_at(rt, from + 8u)));

    const u32 triangle = word(rt, mesh + 0x88u) + best * 20u;
    const u32 vertex_base = word(rt, mesh + 0x80u);
    const u32 a = vertex_base + word(rt, triangle) * 16u;
    const u32 c = vertex_base + word(rt, triangle + 8u) * 16u;
    const u32 b = vertex_base + word(rt, triangle + 4u) * 16u;

    // Keep the hit point inside the triangle's bounding box, axis by axis.
    for (u32 offset = 0u; offset != 12u; offset += 4u) {
        const float va = float_at(rt, a + offset), vb = float_at(rt, b + offset), vc = float_at(rt, c + offset);
        float low, high;
        if (va < vb) {
            low = va < vc ? va : vc;
            high = vb < vc ? vc : vb;
        } else {
            low = vb < vc ? vb : vc;
            high = va < vc ? vc : va;
        }
        float value = float_at(rt, hit + offset);
        if (high < value) value = high;
        if (low < value) low = value;
        put_float(rt, hit + offset, low);
    }

    // Attribute bytes, then two vertex attributes interpolated with the edge weights.
    put(rt, hit + 0xCu, u8_at(rt, triangle + 0xCu) & 0x1Fu);
    put(rt, hit + 0x10u, u8_at(rt, triangle + 0xDu));
    const float weight_sum = best_edge_ab + best_edge_bc + best_edge_ca;
    {
        const float scale = float_of(0x3B808081u);
        const float at_a = psp_mul(static_cast<float>(s32_at(rt, a + 0xEu) & 0xFF), scale);
        const float at_b = psp_mul(static_cast<float>(s32_at(rt, b + 0xEu) & 0xFF), scale);
        const float at_c = psp_mul(static_cast<float>(s32_at(rt, c + 0xEu) & 0xFF), scale);
        const float mix = psp_mul(at_b - at_a, best_edge_ca) + psp_mul(at_c - at_a, best_edge_ab);
        const float value = at_a + mix / weight_sum;
        put_float(rt, hit + 0x14u, value < 0.0f ? 0.0f : value < 1.0f ? value : 1.0f);
    }
    {
        const float scale = float_of(0x3C010204u);
        const float at_a = psp_mul(static_cast<float>(s32_at(rt, a + 0xFu) & 0x7F), scale);
        const float at_b = psp_mul(static_cast<float>(s32_at(rt, b + 0xFu) & 0x7F), scale);
        const float at_c = psp_mul(static_cast<float>(s32_at(rt, c + 0xFu) & 0x7F), scale);
        const float mix = psp_mul(at_b - at_a, best_edge_ca) + psp_mul(at_c - at_a, best_edge_ab);
        const float value = at_a + mix / weight_sum;
        put_float(rt, hit + 0x18u, value < 0.0f ? 0.0f : value < 1.0f ? value : 1.0f);
    }

    // Unit normal and plane distance.
    const float length = std::sqrt(psp_mul(best_normal_x, best_normal_x) + psp_mul(best_normal_y, best_normal_y) +
                                   psp_mul(best_normal_z, best_normal_z));
    const float inverse = 1.0f / length;
    const float unit_x = psp_mul(best_normal_x, inverse), unit_y = psp_mul(best_normal_y, inverse);
    const float unit_z = psp_mul(best_normal_z, inverse);
    put_float(rt, hit + 0x24u, unit_z);
    put_float(rt, hit + 0x1Cu, unit_x);
    put_float(rt, hit + 0x20u, unit_y);
    const float dot = psp_mul(unit_x, float_at(rt, a)) + psp_mul(unit_y, float_at(rt, a + 4u)) +
                      psp_mul(unit_z, float_at(rt, a + 8u));
    put_float(rt, hit + 0x2Cu, best_t);
    put_float(rt, hit + 0x28u, -dot);
    give(ctx, 1u);
}

} // namespace st_0890171C
} // namespace gt::game

GT_DECOMP(0x0890171Cu, gt::game::st_0890171C::func_0890171C, gt::ReturnKind::Word);
