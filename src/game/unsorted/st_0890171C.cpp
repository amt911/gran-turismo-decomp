// Structured rewrites of functions from 0890171C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0890.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0890.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// a0 = mesh, a1 = hit (output), a2/a3 = segment ends, t0 = grid cell: tests the segment against the cell's triangles
// (nearest hit wins) and fills the hit record (+0x0..+0x34). v0 = 1 on a hit, 0 otherwise.
GT_FUNCTION(0x0890171Cu, intersect_segment_with_cell, Word, (Game &game, Ptr<Object_08900DE8> mesh, Ptr<Object_088D2D10_1> hit, Ptr<Vector3> from, Ptr<Vector3> to, u32 cell)) {
    GT_FRAME(0x60u);

    const Ptr<Object_0890171C_grid> grid = mesh->grid + cell * 12u;
    const float from_x = from->x, from_y = from->y, from_z = from->z;
    const float to_x = to->x, to_y = to->y, to_z = to->z;
    const float dx = to_x - from_x, dy = to_y - from_y, dz = to_z - from_z;
    const s32 count = grid->f0;
    if (count <= 0) {
        return 0u;
    }

    const Ptr<Object_089012D4_node> triangles = mesh->triangles;
    const Ptr<Object_0890171C_a> vertices = mesh->vertices;
    Ptr<u32> list = grid->f4;
    u32 best = 0xFFFFFFFFu;
    float best_t = float_of(0x7F7FFFFFu);
    float best_edge_ab = 0.0f, best_edge_bc = 0.0f, best_edge_ca = 0.0f;
    float best_normal_x = 0.0f, best_normal_y = 0.0f, best_normal_z = 0.0f;

    for (s32 tested = 0; tested != count; ++tested, ++list) {
        const u32 index = *list;
        const Ptr<Object_089012D4_node> triangle = triangles + index * 20u;
        const Ptr<Object_0890171C_a> a = vertices + triangle->vertex_index_a * 16u;
        const Ptr<Object_0890171C_a> b = vertices + triangle->vertex_index_b * 16u;
        const float pax = a->f0 - from_x, pay = a->f4 - from_y, paz = a->f8 - from_z;
        const float pbx = b->f0 - from_x, pby = b->f4 - from_y, pbz = b->f8 - from_z;

        // Which side of each edge the segment passes.
        const float ab_x = psp_mul(pay, pbz) - psp_mul(paz, pby);
        const float ab_y = psp_mul(paz, pbx) - psp_mul(pax, pbz);
        const float ab_z = psp_mul(pax, pby) - psp_mul(pay, pbx);
        const float edge_ab = psp_mul(dx, ab_x) + psp_mul(dy, ab_y) + psp_mul(dz, ab_z);
        if (0.0f < edge_ab) continue;

        const Ptr<Object_0890171C_a> c = vertices + triangle->vertex_index_c * 16u;
        const float pcx = c->f0 - from_x, pcy = c->f4 - from_y, pcz = c->f8 - from_z;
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

        const float ax = a->f0, ay = a->f4, az = a->f8;
        const float abx = b->f0 - ax, aby = b->f4 - ay, abz = b->f8 - az;
        const float acx = c->f0 - ax, acy = c->f4 - ay, acz = c->f8 - az;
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
        return 0u;
    }

    // Hit point, cell and triangle.
    hit->x = from_x + dx * best_t;
    hit->y = from->y + best_t * (to->y - from->y);
    hit->f34 = cell;
    hit->f30 = best;
    hit->z = from->z + best_t * (to->z - from->z);

    const Ptr<Object_089012D4_node> triangle = mesh->triangles + best * 20u;
    const Ptr<Object_0890171C_a> vertex_base = mesh->vertices;
    const Ptr<Object_0890171C_a> a = vertex_base + triangle->vertex_index_a * 16u;
    const Ptr<Object_0890171C_a> c = vertex_base + triangle->vertex_index_c * 16u;
    const Ptr<Object_0890171C_a> b = vertex_base + triangle->vertex_index_b * 16u;

    // Keep the hit point inside the triangle's bounding box, axis by axis.
    for (u32 offset = 0u; offset != 12u; offset += 4u) {
        const float va = float_at(game, a + offset), vb = float_at(game, b + offset), vc = float_at(game, c + offset);
        float low, high;
        if (va < vb) {
            low = va < vc ? va : vc;
            high = vb < vc ? vc : vb;
        } else {
            low = vb < vc ? vb : vc;
            high = va < vc ? vc : va;
        }
        float value = float_at(game, hit + offset);
        if (high < value) value = high;
        if (low < value) low = value;
        put_float(game, hit + offset, low);
    }

    // Attribute bytes, then two vertex attributes interpolated with the edge weights.
    hit->fC = triangle->fC & 0x1Fu;
    hit->f10 = triangle->fD;
    const float weight_sum = best_edge_ab + best_edge_bc + best_edge_ca;
    {
        const float scale = float_of(0x3B808081u);
        const float at_a = psp_mul(static_cast<float>(s32_at(game, a + 0xEu) & 0xFF), scale);
        const float at_b = psp_mul(static_cast<float>(s32_at(game, b + 0xEu) & 0xFF), scale);
        const float at_c = psp_mul(static_cast<float>(s32_at(game, c + 0xEu) & 0xFF), scale);
        const float mix = psp_mul(at_b - at_a, best_edge_ca) + psp_mul(at_c - at_a, best_edge_ab);
        const float value = at_a + mix / weight_sum;
        hit->f14 = value < 0.0f ? 0.0f : value < 1.0f ? value : 1.0f;
    }
    {
        const float scale = float_of(0x3C010204u);
        const float at_a = psp_mul(static_cast<float>(s32_at(game, a + 0xFu) & 0x7F), scale);
        const float at_b = psp_mul(static_cast<float>(s32_at(game, b + 0xFu) & 0x7F), scale);
        const float at_c = psp_mul(static_cast<float>(s32_at(game, c + 0xFu) & 0x7F), scale);
        const float mix = psp_mul(at_b - at_a, best_edge_ca) + psp_mul(at_c - at_a, best_edge_ab);
        const float value = at_a + mix / weight_sum;
        hit->f18 = value < 0.0f ? 0.0f : value < 1.0f ? value : 1.0f;
    }

    // Unit normal and plane distance.
    const float length = std::sqrt(psp_mul(best_normal_x, best_normal_x) + psp_mul(best_normal_y, best_normal_y) +
                                   psp_mul(best_normal_z, best_normal_z));
    const float inverse = 1.0f / length;
    const float unit_x = psp_mul(best_normal_x, inverse), unit_y = psp_mul(best_normal_y, inverse);
    const float unit_z = psp_mul(best_normal_z, inverse);
    hit->normal_z = unit_z;
    hit->normal_x = unit_x;
    hit->normal_y = unit_y;
    const float dot = psp_mul(unit_x, a->f0) + psp_mul(unit_y, a->f4) +
                      psp_mul(unit_z, a->f8);
    hit->hit_t = best_t;
    hit->plane_offset = -dot;
    return 1u;
}

} // namespace gt::game
