// Structured rewrites of functions from 08903B30 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0890.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08903B30 {

using namespace gt::game::structured;

namespace {

// Axis-aligned extent of the segment at `base` (x, y, z at +0, +4, +8 and a fourth word at +0xC): the length from
// 0x08B4A720 of the delta vector, scaled by the fourth word (minus 1 when `shrink` is set). The four 0x08B4xxxx calls
// work on the frame slots at +0x24, +0x54 and +0x60; f12 comes from +0x48.
static float segment_length_547(Runtime &rt, AllegrexContext &ctx, u32 base, u32 scratch, u32 work, u32 tail, bool shrink) {
    const float dx = float_at(rt, base + 0xCu) - float_at(rt, base);
    const float dy = float_at(rt, base + 0x14u) - float_at(rt, base + 8u);
    const float dz = float_at(rt, tail + 0xCu) - float_at(rt, tail);
    put_float(rt, scratch + 0xCu, dx);
    put_float(rt, scratch + 0x14u, dy);
    put_float(rt, scratch + 0x10u, 0.0f);
    put_float(rt, scratch + 0x18u, dz);
    put_float(rt, scratch + 0x1Cu, 0.0f);
    call(rt, ctx, 0x08B4AA68u, {scratch + 0xCu, scratch + 0xCu, scratch + 0xCu});
    put_float(rt, work, float_at(rt, scratch));
    put_float(rt, work + 4u, float_at(rt, scratch + 4u));
    put_float(rt, work + 8u, float_at(rt, scratch + 8u));
    call(rt, ctx, 0x08B4A5E8u, {work}, {float_at(rt, work), float_at(rt, work + 4u), float_at(rt, work + 8u)});
    put_float(rt, tail, float_at(rt, scratch + 0xCu));
    put_float(rt, tail + 4u, float_at(rt, scratch + 0x10u));
    put_float(rt, tail + 8u, float_at(rt, scratch + 0x14u));
    call(rt, ctx, 0x08B4AA34u, {tail, tail, work});
    put_float(rt, work, float_at(rt, tail));
    put_float(rt, work + 4u, float_at(rt, tail + 4u));
    put_float(rt, work + 8u, float_at(rt, tail + 8u));
    const float squared = call_float(rt, ctx, 0x08B4A720u, {work});
    const float length = std::sqrt(squared);
    const float span = float_at(rt, scratch + 4u);
    return psp_mul(length, shrink ? span - 1.0f : span);
}

} // namespace

} // namespace st_08903B30
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08903B30;

// a0 = mesh, a1 = hit record (output), a2/a3 = segment ends, t0 = cell index: tests the segment against the triangles
// of collision cell mesh+0x7C[t0], keeps the nearest crossing and fills the hit record (+0x0..+0x34). Returns 1 on a
// hit, 0 otherwise.
GT_FUNCTION(0x08903B30u, func_08903B30, Word, (Game &game, u32 mesh, u32 hit, u32 from, u32 to, u32 cell_index)) {
    struct Vec {
        float x, y, z;
    };
    Frame frame(game, 0x60u);
    const auto at = [&](u32 address) {
        return Vec{float_at(game, address), float_at(game, address + 4u), float_at(game, address + 8u)};
    };
    const u32 cell = word(game, mesh + 0x7Cu) + cell_index * 16u;
    const Vec p = at(from);
    const Vec end = at(to);
    const float dx = end.x - p.x;
    const float dy = end.y - p.y;
    const float dz = end.z - p.z;
    const s32 count = s16_at(game, cell);
    if (count <= 0) {
        return 0u;
    }
    const u32 triangles = word(game, mesh + 0x78u);
    const u32 vertices = word(game, mesh + 0x74u);
    const auto vertex = [&](u32 triangle, u32 corner) {
        return vertices + u16_at(game, triangles + triangle * 12u + corner * 2u) * 16u;
    };
    const auto along = [&](float x, float y, float z) { return (psp_mul(dx, x) + psp_mul(dy, y)) + psp_mul(dz, z); };
    float best = float_of(0x7F7FFFFFu);
    s32 best_triangle = -1;
    float best_u = 0.0f;
    float best_v = 0.0f;
    float best_w = 0.0f;
    Vec normal{0.0f, 0.0f, 0.0f};
    u32 list = word(game, cell + 8u);
    for (s32 i = 0; i < count; ++i, list += 2u) {
        const u32 triangle = u16_at(game, list);
        const Vec va = at(vertex(triangle, 0u));
        const Vec vb = at(vertex(triangle, 1u));
        const Vec a{va.x - p.x, va.y - p.y, va.z - p.z};
        const Vec b{vb.x - p.x, vb.y - p.y, vb.z - p.z};
        const float u = along(psp_mul(a.y, b.z) - psp_mul(a.z, b.y), psp_mul(a.z, b.x) - psp_mul(a.x, b.z),
                              psp_mul(a.x, b.y) - psp_mul(a.y, b.x));
        if (0.0f < u) continue;
        const Vec vc = at(vertex(triangle, 2u));
        const Vec c{vc.x - p.x, vc.y - p.y, vc.z - p.z};
        const float v = along(psp_mul(a.z, c.y) - psp_mul(a.y, c.z), psp_mul(a.x, c.z) - psp_mul(a.z, c.x),
                              psp_mul(a.y, c.x) - psp_mul(a.x, c.y));
        if (0.0f < v) continue;
        const float w = along(psp_mul(b.y, c.z) - psp_mul(b.z, c.y), psp_mul(b.z, c.x) - psp_mul(b.x, c.z),
                              psp_mul(b.x, c.y) - psp_mul(b.y, c.x));
        if (0.0f < w) continue;
        const Vec e0{vb.x - va.x, vb.y - va.y, vb.z - va.z};
        const Vec e1{vc.x - va.x, vc.y - va.y, vc.z - va.z};
        const Vec n{psp_mul(e0.y, e1.z) - psp_mul(e0.z, e1.y), psp_mul(e0.z, e1.x) - psp_mul(e0.x, e1.z),
                    psp_mul(e0.x, e1.y) - psp_mul(e0.y, e1.x)};
        const float denominator = along(n.x, n.y, n.z);
        float fraction = 0.0f;
        if (!(denominator == 0.0f)) {
            const float numerator = (psp_mul(a.x, n.x) + psp_mul(a.y, n.y)) + psp_mul(a.z, n.z);
            if (0.0f < numerator || numerator < denominator) continue;
            fraction = numerator / denominator;
        }
        if (!(fraction < best)) continue;
        best = fraction;
        best_triangle = static_cast<s32>(triangle);
        best_u = u;
        best_v = v;
        best_w = w;
        normal = n;
    }
    if (best_triangle < 0) {
        return 0u;
    }
    const u32 triangle = static_cast<u32>(best_triangle);
    put_float(game, hit, p.x + psp_mul(dx, best));
    const float y0 = float_at(game, from + 4u);
    put_float(game, hit + 4u, y0 + psp_mul(best, float_at(game, to + 4u) - y0));
    put(game, hit + 0x34u, cell_index);
    const float z0 = float_at(game, from + 8u);
    const float z1 = float_at(game, to + 8u);
    put(game, hit + 0x30u, triangle);
    put_float(game, hit + 8u, z0 + psp_mul(best, z1 - z0));
    const u32 corner_a = vertex(triangle, 0u);
    const u32 corner_b = vertex(triangle, 1u);
    const u32 corner_c = vertex(triangle, 2u);
    for (u32 axis = 0u; axis < 12u; axis += 4u) {
        const float fa = float_at(game, corner_a + axis);
        const float fb = float_at(game, corner_b + axis);
        const float fc = float_at(game, corner_c + axis);
        float low;
        float high;
        if (fa < fb) {
            low = fa < fc ? fa : fc;
            high = fb < fc ? fc : fb;
        } else {
            low = fb < fc ? fb : fc;
            high = fa < fc ? fc : fa;
        }
        float value = float_at(game, hit + axis);
        if (high < value) value = high;
        if (low < value) low = value;
        put_float(game, hit + axis, low);
    }
    const u32 record = triangles + triangle * 12u;
    put(game, hit + 0xCu, u8_at(game, record + 6u) & 0x1Fu);
    put(game, hit + 0x10u, u8_at(game, record + 7u));
    const float scale = 1.0f / (best_v + (best_u + best_w));
    const auto blend = [&](u32 offset, u32 mask, u32 step_bits) {
        const float step = float_of(step_bits);
        const auto weight = [&](u32 corner) {
            return psp_mul(static_cast<float>(signed_of(u8_at(game, corner + offset) & mask)), step);
        };
        const float wa = weight(corner_a);
        const float wb = weight(corner_b);
        const float wc = weight(corner_c);
        float value = wa + psp_mul(scale, psp_mul(best_v, wb - wa) + psp_mul(wc - wa, best_u));
        if (value < 0.0f) {
            value = 0.0f;
        } else if (!(value < 1.0f)) {
            value = 1.0f;
        }
        return value;
    };
    put_float(game, hit + 0x14u, blend(0xEu, 0xFFu, 0x3B808081u));
    put_float(game, hit + 0x18u, blend(0xFu, 0x7Fu, 0x3C010204u));
    const float inverse = 1.0f / std::sqrt((psp_mul(normal.x, normal.x) + psp_mul(normal.y, normal.y)) + psp_mul(normal.z, normal.z));
    const float nx = psp_mul(normal.x, inverse);
    put_float(game, hit + 0x24u, psp_mul(normal.z, inverse));
    put_float(game, hit + 0x1Cu, nx);
    put_float(game, hit + 0x20u, psp_mul(normal.y, inverse));
    const Vec origin = at(corner_a);
    const float offset = (psp_mul(nx, origin.x) + psp_mul(float_at(game, hit + 0x20u), origin.y)) +
                         psp_mul(float_at(game, hit + 0x24u), origin.z);
    put_float(game, hit + 0x2Cu, best);
    put_float(game, hit + 0x28u, -offset);
    return 1u;
}

// a0 = result (float[3]), a1 = point, a2/a3/t0/t1 = four vertices (12-byte xyz triples): point-in-quad test with two
// barycentric parameters at out[0]/out[1] and the point's height difference at out[2]. Returns 1 when inside, 0 otherwise.
GT_FUNCTION(0x08905594u, func_08905594, Word, (Game &game, u32 out, u32 point, u32 first, u32 second, u32 third, u32 fourth)) {
    Frame frame(game, 0x10u);
    const float ax = float_at(game, first), ay = float_at(game, first + 4u), az = float_at(game, first + 8u);
    const float bx = float_at(game, second), by = float_at(game, second + 4u), bz = float_at(game, second + 8u);
    const float cx = float_at(game, third), cy = float_at(game, third + 4u), cz = float_at(game, third + 8u);
    const float dx = float_at(game, fourth), dy = float_at(game, fourth + 4u), dz = float_at(game, fourth + 8u);
    const float zero = 0.0f;
    const float e_cx = cx - ax;
    const float e_cz = cz - az;
    const float e_dx = dx - bx;
    const float e_dz = dz - bz;
    if (e_cx == zero && e_cz == zero && e_dx == zero && e_dz == zero) {
        return 0u;
    }
    const float px = float_at(game, point), pz = float_at(game, point + 8u);
    const float p_ax = px - ax;
    const float p_az = pz - az;
    const float cross_ac = psp_mul(e_cx, p_az) - psp_mul(e_cz, p_ax);
    if (zero < cross_ac) {
        return 0u;
    }
    const float b_ax = bx - ax;
    const float b_az = bz - az;
    const float cross_ab = psp_mul(p_az, b_ax) - psp_mul(p_ax, b_az);
    if (cross_ab < zero) return 0u;
    const float d_cx = dx - cx;
    const float d_cz = dz - cz;
    const float cross_cd = psp_mul(pz - cz, d_cx) - psp_mul(px - cx, d_cz);
    if (zero < cross_cd) return 0u;
    const float cross_bd = psp_mul(e_dx, pz - bz) - psp_mul(e_dz, px - bx);
    if (cross_bd < zero) return 0u;
    const float rel_x = d_cx - b_ax;
    const float rel_z = d_cz - b_az;
    const float edge_ab = psp_mul(p_az, rel_x) - psp_mul(p_ax, rel_z);
    if (e_cx == zero && e_cz == zero) {
        const float denominator = psp_mul(b_az, rel_x) - psp_mul(b_ax, rel_z);
        put_float(game, out, -cross_ab / edge_ab);
        put_float(game, out + 4u, edge_ab / denominator);
    } else {
        const float term_a = psp_mul(e_cx, b_az);
        const float term_b = psp_mul(e_cz, b_ax);
        const float term_c = psp_mul(e_cx, rel_z);
        const float term_d = psp_mul(e_cz, rel_x);
        const float sum = term_a - term_b;
        const float difference = term_d - term_c;
        const float four_cross = psp_mul(cross_ab, 4.0f);
        const float plus = edge_ab + sum;
        const float minus = sum - edge_ab;
        const float scaled = psp_mul(difference, four_cross);
        const float negated = psp_mul(cross_ab, -2.0f);
        const float root = std::sqrt(psp_mul(plus, plus) + scaled);
        put_float(game, out + 4u, negated / (plus - root));
        put_float(game, out, (cross_ac + cross_ac) / (minus - root));
    }
    const float u = float_at(game, out);
    const float v = float_at(game, out + 4u);
    const float one = 1.0f;
    const float rest_u = one - u;
    const float rest_v = one - v;
    const float py = float_at(game, point + 4u);
    const float height = psp_mul(psp_mul(rest_u, rest_v), ay) + psp_mul(psp_mul(u, rest_v), by) +
                         psp_mul(psp_mul(rest_u, v), cy) + psp_mul(psp_mul(u, v), dy);
    put_float(game, out + 8u, py - height);
    return 1u;
}

// a0 = object, a1 = argument passed on: hands the words at +4, +8, +0xC and +0x10 to 0x08905F30(pointer, a1) in turn
// and tail-calls it with the word at +0x14.
GT_FUNCTION(0x08905F54u, func_08905F54, Void, (Game &game, u32 object, u32 arg)) {
    {
        Frame frame(game, 0x10u);
        func_08905F30(game, word(game, object + 4u), arg);
        func_08905F30(game, word(game, object + 8u), arg);
        func_08905F30(game, word(game, object + 0xCu), arg);
        func_08905F30(game, word(game, object + 0x10u), arg);
        frame.close();
        func_08905F30(game, word(game, object + 0x14u), arg);
    }
}

// a0 = object, a1 = index, a2 = passed as a1 and a2: v0 = word(object+0x30) + (0x08907D64(object, a2, a2) + a1) * 48,
// v1 = the sum * 16.
GT_FUNCTION(0x0890804Cu, func_0890804C, Word, (Game &game, u32 object, u32 offset, u32 third)) {
    Frame frame(game, 0x10u);
    const u32 base = func_08907D64(game);
    const u32 index = base + offset;
    return word(game, object + 0x30u) + (index << 6) - (index << 4);
}

} // namespace gt::game
