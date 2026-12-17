// 0x0890171C: segment against the triangles of one grid cell of a collision mesh (see the comment on the function). Written against the asm (tools.disasm).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>

namespace gt::game {
namespace big_0890171C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

float byte_as_float(u32 byte) { return static_cast<float>(static_cast<s32>(byte)); }

// Below zero gives zero; anything not below one (NaN included) gives one.
float clamp_unit(float value) {
    if (value < 0.0f) return 0.0f;
    if (!(value < 1.0f)) return 1.0f;
    return value;
}

// Segment p0-p1 (a2, a3) against the triangles listed in grid cell t0 of the mesh a0; the nearest hit is written to a1.
// v0 = 1 on a hit, 0 otherwise.
void func_0890171C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x60u);
    const u32 mesh = ctx.gpr[4];
    const u32 hit = ctx.gpr[5];
    const u32 from = ctx.gpr[6];
    const u32 to = ctx.gpr[7];
    const u32 cell = ctx.gpr[8];
    auto &memory = rt.memory();

    const u32 cells = word(rt, mesh + 0x90u);
    const float from_z = float_at(rt, from + 8u);
    const float to_z = float_at(rt, to + 8u);
    const u32 grid = cells + ((cell << 4) - (cell << 2));
    const float from_x = float_at(rt, from);
    const float to_x = float_at(rt, to);
    const float from_y = float_at(rt, from + 4u);
    const float to_y = float_at(rt, to + 4u);
    const u32 count = word(rt, grid);
    const float dx = to_x - from_x;
    const float dy = to_y - from_y;
    const float dz = to_z - from_z;

    if (static_cast<s32>(count) <= 0) {
        ctx.gpr[2] = 0u;
        return;
    }

    u32 list = word(rt, grid + 4u);
    const u32 triangles = word(rt, mesh + 0x88u);
    const u32 vertices = word(rt, mesh + 0x80u);
    u32 best = 0xFFFFFFFFu;
    float best_t = std::bit_cast<float>(0x7F7FFFFFu);
    float best_edge_ab = 0.0f;
    float best_edge_bc = 0.0f;
    float best_edge_ca = 0.0f;
    float best_normal_x = 0.0f;
    float best_normal_y = 0.0f;
    float best_normal_z = 0.0f;

    u32 tested = 0u;
    do {
        const u32 index = word(rt, list);
        const u32 triangle = triangles + ((index << 2) + (index << 4));
        const u32 index_b = word(rt, triangle + 4u);
        const u32 index_a = word(rt, triangle);
        const u32 index_c = word(rt, triangle + 8u);
        const u32 a = vertices + (index_a << 4);
        const u32 b = vertices + (index_b << 4);
        const float az = float_at(rt, a + 8u);
        const float bz = float_at(rt, b + 8u);
        const float ax = float_at(rt, a);
        const float ay = float_at(rt, a + 4u);
        const float bx = float_at(rt, b);
        const float by = float_at(rt, b + 4u);
        const float pax = ax - from_x;
        const float pay = ay - from_y;
        const float paz = az - from_z;
        const float pbx = bx - from_x;
        const float pby = by - from_y;
        const float pbz = bz - from_z;

        // Which side of each edge the segment passes.
        const float ab_x = psp_mul(pay, pbz) - psp_mul(paz, pby);
        const float ab_y = psp_mul(paz, pbx) - psp_mul(pax, pbz);
        const float ab_z = psp_mul(pax, pby) - psp_mul(pay, pbx);
        const float edge_ab = (psp_mul(dx, ab_x) + psp_mul(dy, ab_y)) + psp_mul(dz, ab_z);
        if (!(0.0f < edge_ab)) {
            const u32 c = vertices + (index_c << 4);
            const float cz = float_at(rt, c + 8u);
            const float cx = float_at(rt, c);
            const float cy = float_at(rt, c + 4u);
            const float pcz = cz - from_z;
            const float pcx = cx - from_x;
            const float pcy = cy - from_y;
            const float ca_x = psp_mul(paz, pcy) - psp_mul(pay, pcz);
            const float ca_y = psp_mul(pax, pcz) - psp_mul(paz, pcx);
            const float ca_z = psp_mul(pay, pcx) - psp_mul(pax, pcy);
            const float edge_ca = (psp_mul(dx, ca_x) + psp_mul(dy, ca_y)) + psp_mul(dz, ca_z);
            if (!(0.0f < edge_ca)) {
                const float bc_y = psp_mul(pbz, pcx) - psp_mul(pbx, pcz);
                const float bc_x = psp_mul(pby, pcz) - psp_mul(pbz, pcy);
                const float bc_z = psp_mul(pbx, pcy) - psp_mul(pby, pcx);
                const float edge_bc = (psp_mul(dx, bc_x) + psp_mul(dy, bc_y)) + psp_mul(dz, bc_z);
                if (!(0.0f < edge_bc)) {
                    const float acx = cx - ax;
                    const float acy = cy - ay;
                    const float acz = cz - az;
                    const float abx = bx - ax;
                    const float aby = by - ay;
                    const float abz = bz - az;
                    const float normal_y = psp_mul(abz, acx) - psp_mul(abx, acz);
                    const float normal_x = psp_mul(aby, acz) - psp_mul(abz, acy);
                    const float normal_z = psp_mul(abx, acy) - psp_mul(aby, acx);
                    const float denominator =
                        (psp_mul(dx, normal_x) + psp_mul(dy, normal_y)) + psp_mul(dz, normal_z);
                    float t = 0.0f;
                    bool inside = true;
                    if (!(denominator == 0.0f)) {
                        const float numerator =
                            (psp_mul(pax, normal_x) + psp_mul(pay, normal_y)) + psp_mul(paz, normal_z);
                        if (0.0f < numerator || numerator < denominator) {
                            inside = false;
                        } else {
                            t = numerator / denominator;
                        }
                    }
                    if (inside && t < best_t) {
                        best_edge_ab = edge_ab;
                        best = index;
                        best_edge_bc = edge_bc;
                        best_edge_ca = edge_ca;
                        best_normal_x = normal_x;
                        best_normal_y = normal_y;
                        best_normal_z = normal_z;
                        best_t = t;
                    }
                }
            }
        }
        ++tested;
        list += 4u;
    } while (count != tested);

    if (static_cast<s32>(best) < 0) {
        ctx.gpr[2] = 0u;
        return;
    }

    // Hit point, cell and triangle.
    put_float(rt, hit, from_x + psp_mul(dx, best_t));
    const float start_y = float_at(rt, from + 4u);
    const float end_y = float_at(rt, to + 4u);
    put_float(rt, hit + 4u, start_y + psp_mul(best_t, end_y - start_y));
    const float start_z = float_at(rt, from + 8u);
    const float end_z = float_at(rt, to + 8u);
    put(rt, hit + 0x34u, cell);
    put(rt, hit + 0x30u, best);
    put_float(rt, hit + 8u, start_z + psp_mul(best_t, end_z - start_z));

    const u32 triangle_base = word(rt, mesh + 0x88u);
    const u32 vertex_base = word(rt, mesh + 0x80u);
    const u32 triangle = triangle_base + ((best << 2) + (best << 4));
    const u32 index_a = word(rt, triangle);
    const u32 index_b = word(rt, triangle + 4u);
    const u32 index_c = word(rt, triangle + 8u);
    const u32 a = vertex_base + (index_a << 4);
    const u32 c = vertex_base + (index_c << 4);
    const u32 b = vertex_base + (index_b << 4);

    // Keep the hit point inside the triangle's bounding box, axis by axis.
    for (u32 offset = 0u; offset != 12u; offset += 4u) {
        const float va = float_at(rt, a + offset);
        const float vb = float_at(rt, b + offset);
        const float vc = float_at(rt, c + offset);
        float low;
        float high;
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
    const u32 flags = memory.load8(triangle + 0xCu);
    put(rt, hit + 0xCu, flags & 0x1Fu);
    const float weight_sum_part = best_edge_ab + best_edge_bc;
    const u32 kind = memory.load8(triangle + 0xDu);
    put(rt, hit + 0x10u, kind);
    const float weight_sum = weight_sum_part + best_edge_ca;
    {
        const float scale = std::bit_cast<float>(0x3B808081u);
        const u32 raw_a = memory.load8(a + 0xEu);
        const u32 raw_b = memory.load8(b + 0xEu);
        const u32 raw_c = memory.load8(c + 0xEu);
        const float at_a = psp_mul(byte_as_float(raw_a), scale);
        const float at_b = psp_mul(byte_as_float(raw_b), scale);
        const float at_c = psp_mul(byte_as_float(raw_c), scale);
        const float mix = psp_mul(at_b - at_a, best_edge_ca) + psp_mul(at_c - at_a, best_edge_ab);
        put_float(rt, hit + 0x14u, clamp_unit(at_a + mix / weight_sum));
    }
    {
        const float scale = std::bit_cast<float>(0x3C010204u);
        const u32 raw_b = memory.load8(b + 0xFu);
        const u32 raw_c = memory.load8(c + 0xFu);
        const u32 raw_a = memory.load8(a + 0xFu);
        const float at_a = psp_mul(byte_as_float(raw_a & 0x7Fu), scale);
        const float at_b = psp_mul(byte_as_float(raw_b & 0x7Fu), scale);
        const float at_c = psp_mul(byte_as_float(raw_c & 0x7Fu), scale);
        const float mix = psp_mul(at_b - at_a, best_edge_ca) + psp_mul(at_c - at_a, best_edge_ab);
        put_float(rt, hit + 0x18u, clamp_unit(at_a + mix / weight_sum));
    }

    // Unit normal and plane distance.
    const float length = std::sqrt((psp_mul(best_normal_x, best_normal_x) + psp_mul(best_normal_y, best_normal_y)) +
                                   psp_mul(best_normal_z, best_normal_z));
    const float inverse = 1.0f / length;
    const float unit_z = psp_mul(best_normal_z, inverse);
    const float unit_x = psp_mul(best_normal_x, inverse);
    const float unit_y = psp_mul(best_normal_y, inverse);
    put_float(rt, hit + 0x24u, unit_z);
    put_float(rt, hit + 0x1Cu, unit_x);
    put_float(rt, hit + 0x20u, unit_y);
    const float corner_x = float_at(rt, a);
    const float corner_y = float_at(rt, a + 4u);
    const float stored_y = float_at(rt, hit + 0x20u);
    const float product_x = psp_mul(unit_x, corner_x);
    const float stored_z = float_at(rt, hit + 0x24u);
    const float product_y = psp_mul(stored_y, corner_y);
    const float corner_z = float_at(rt, a + 8u);
    const float dot = (product_x + product_y) + psp_mul(stored_z, corner_z);
    put_float(rt, hit + 0x2Cu, best_t);
    put_float(rt, hit + 0x28u, -dot);
    ctx.gpr[2] = 1u;
}

} // namespace
} // namespace big_0890171C
} // namespace gt::game

GT_DECOMP(0x0890171Cu, gt::game::big_0890171C::func_0890171C, gt::ReturnKind::Word);
