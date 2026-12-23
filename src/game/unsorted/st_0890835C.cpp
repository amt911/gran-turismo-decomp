// Structured rewrites of functions from 0890835C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0890835C {

using namespace gt::game::structured;

// Segment (a2) against `count` (t0) triangles of mesh a1; writes the closest crossing into hit a0. Returns 1 if found.
void func_0890835C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 hit = argument(ctx, 0);
    const u32 mesh = argument(ctx, 1);
    const u32 segment = argument(ctx, 2);
    const u32 indices = argument(ctx, 3);
    const s32 count = signed_of(argument(ctx, 4));
    const float epsilon = float_of(0x358637BDu);
    const float near_limit = float_argument(ctx, 0) - epsilon;
    const float far_limit = float_argument(ctx, 1) + epsilon;
    u32 found = 0u;
    if (count > 0) {
        const u32 vertices = word(rt, mesh + 0x80u);
        const u32 records = word(rt, mesh + 0x88u);
        const float point_x = float_at(rt, segment);
        const float point_y = float_at(rt, segment + 4u);
        const float point_z = float_at(rt, segment + 8u);
        const float direction_x = float_at(rt, segment + 0xCu);
        const float direction_y = float_at(rt, segment + 0x10u);
        const float direction_z = float_at(rt, segment + 0x14u);
        float bary_u = 0.0f;
        float bary_v = 0.0f;
        float crossing_t = 0.0f;
        float best = float_of(0x7F7FFFFFu);
        s32 best_index = -1;
        for (s32 k = 0; k != count; ++k) {
            const u32 index = word(rt, indices + static_cast<u32>(k) * 4u);
            const u32 record = records + index * 20u;
            const u32 at0 = vertices + word(rt, record) * 16u;
            const u32 at1 = vertices + word(rt, record + 4u) * 16u;
            const u32 at2 = vertices + word(rt, record + 8u) * 16u;
            const float v0x = float_at(rt, at0), v0y = float_at(rt, at0 + 4u), v0z = float_at(rt, at0 + 8u);
            const float v1x = float_at(rt, at1), v1y = float_at(rt, at1 + 4u), v1z = float_at(rt, at1 + 8u);
            const float v2x = float_at(rt, at2), v2y = float_at(rt, at2 + 4u), v2z = float_at(rt, at2 + 8u);
            // edge_a = vertex2 - vertex0, edge_b = vertex1 - vertex0.
            const float edge_a_x = v2x - v0x, edge_a_y = v2y - v0y, edge_a_z = v2z - v0z;
            const float edge_b_x = v1x - v0x, edge_b_y = v1y - v0y, edge_b_z = v1z - v0z;
            // pvec = direction x edge_a.
            const float pvec_x = edge_a_z * direction_y - edge_a_y * direction_z;
            const float pvec_y = edge_a_x * direction_z - edge_a_z * direction_x;
            const float pvec_z = edge_a_y * direction_x - edge_a_x * direction_y;
            const float det = (edge_b_x * pvec_x + edge_b_y * pvec_y) + edge_b_z * pvec_z;
            const float inverse_det = 1.0f / det;
            const float offset_x = point_x - v0x;
            const float offset_y = point_y - v0y;
            const float offset_z = point_z - v0z;
            // qvec = offset x edge_b.
            const float qvec_x = edge_b_z * offset_y - edge_b_y * offset_z;
            const float qvec_y = edge_b_x * offset_z - edge_b_z * offset_x;
            const float qvec_z = edge_b_y * offset_x - edge_b_x * offset_y;
            if (epsilon < det) {
                bary_u = (pvec_x * offset_x + pvec_y * offset_y) + pvec_z * offset_z;
                if (!(bary_u < 0.0f) && !(det < bary_u)) {
                    bary_v = (direction_x * qvec_x + direction_y * qvec_y) + direction_z * qvec_z;
                    if (!(bary_v < 0.0f) && !(det < bary_u + bary_v)) {
                        const float t = inverse_det * ((edge_a_x * qvec_x + edge_a_y * qvec_y) + edge_a_z * qvec_z);
                        const bool in_range = near_limit <= t;
                        bary_u = bary_u * inverse_det;
                        crossing_t = t;
                        if (in_range && t <= far_limit && t < best) {
                            best = t;
                            best_index = static_cast<s32>(index);
                        }
                    }
                }
            } else if (det < -epsilon) {
                bary_u = (pvec_x * offset_x + pvec_y * offset_y) + pvec_z * offset_z;
                if (!(0.0f < bary_u) && !(bary_u < det)) {
                    bary_v = (direction_x * qvec_x + direction_y * qvec_y) + direction_z * qvec_z;
                    if (!(bary_v < 0.0f) && !(bary_u + bary_v < det)) {
                        const float t = inverse_det * ((edge_a_x * qvec_x + edge_a_y * qvec_y) + edge_a_z * qvec_z);
                        const bool in_range = near_limit <= t;
                        bary_u = bary_u * inverse_det;
                        crossing_t = t;
                        if (in_range && t <= far_limit && t < best) {
                            best = t;
                            best_index = static_cast<s32>(index);
                        }
                    }
                }
            }
        }
        if (best_index >= 0) {
            const u32 record = records + static_cast<u32>(best_index) * 20u;
            const u32 at0 = vertices + word(rt, record) * 16u;
            const u32 at1 = vertices + word(rt, record + 4u) * 16u;
            const u32 at2 = vertices + word(rt, record + 8u) * 16u;
            put(rt, hit + 0x30u, static_cast<u32>(best_index));
            put_float(rt, hit, point_x + direction_x * crossing_t);
            put_float(rt, hit + 4u, point_y + direction_y * crossing_t);
            put_float(rt, hit + 8u, point_z + direction_z * crossing_t);
            for (u32 axis = 0u; axis < 3u; ++axis) {
                const float first = float_at(rt, at0 + axis * 4u);
                const float second = float_at(rt, at1 + axis * 4u);
                const float third = float_at(rt, at2 + axis * 4u);
                float lowest, highest;
                if (first < second) {
                    lowest = first < third ? first : third;
                    highest = second < third ? third : second;
                } else {
                    lowest = second < third ? second : third;
                    highest = first < third ? third : first;
                }
                float bound = float_at(rt, hit + axis * 4u);
                if (highest < bound) bound = highest;
                if (!(lowest < bound)) bound = lowest;
                put_float(rt, hit + axis * 4u, bound);
            }
            put(rt, hit + 0xCu, u8_at(rt, record + 0xCu) & 0x1Fu);
            put(rt, hit + 0x10u, u8_at(rt, record + 0xDu));
            const float scale_255 = float_of(0x3B808081u);
            const float byte0 = static_cast<float>(u8_at(rt, at0 + 0xEu)) * scale_255;
            const float byte1 = static_cast<float>(u8_at(rt, at1 + 0xEu)) * scale_255;
            const float byte2 = static_cast<float>(u8_at(rt, at2 + 0xEu)) * scale_255;
            float blended = (byte0 + (byte1 - byte0) * bary_u) + (byte2 - byte0) * bary_v;
            if (blended < 0.0f) {
                blended = 0.0f;
            } else if (!(blended < 1.0f)) {
                blended = 1.0f;
            }
            put_float(rt, hit + 0x14u, blended);
            const float scale_127 = float_of(0x3C010204u);
            const float low0 = static_cast<float>(u8_at(rt, at0 + 0xFu) & 0x7Fu) * scale_127;
            const float low1 = static_cast<float>(u8_at(rt, at1 + 0xFu) & 0x7Fu) * scale_127;
            const float low2 = static_cast<float>(u8_at(rt, at2 + 0xFu) & 0x7Fu) * scale_127;
            float blended_low = (low0 + (low1 - low0) * bary_u) + (low2 - low0) * bary_v;
            if (blended_low < 0.0f) {
                blended_low = 0.0f;
            } else if (!(blended_low < 1.0f)) {
                blended_low = 1.0f;
            }
            put_float(rt, hit + 0x18u, blended_low);
            const float p0x = float_at(rt, at0), p0y = float_at(rt, at0 + 4u), p0z = float_at(rt, at0 + 8u);
            const float p1x = float_at(rt, at1), p1y = float_at(rt, at1 + 4u), p1z = float_at(rt, at1 + 8u);
            const float p2x = float_at(rt, at2), p2y = float_at(rt, at2 + 4u), p2z = float_at(rt, at2 + 8u);
            // The Newell normal of the three vertices, then normalised.
            const float normal_x = ((p0y - p1y) * (p0z + p1z) + (p1y - p2y) * (p1z + p2z)) + (p2y - p0y) * (p0z + p2z);
            const float normal_y = ((p0z - p1z) * (p0x + p1x) + (p1z - p2z) * (p1x + p2x)) + (p2z - p0z) * (p0x + p2x);
            const float normal_z = ((p0x - p1x) * (p0y + p1y) + (p1x - p2x) * (p1y + p2y)) + (p2x - p0x) * (p0y + p2y);
            const float length = std::sqrt((normal_x * normal_x + normal_y * normal_y) + normal_z * normal_z);
            const float unit_x = normal_x / length;
            const float unit_y = normal_y / length;
            const float unit_z = normal_z / length;
            put_float(rt, hit + 0x1Cu, unit_x);
            put_float(rt, hit + 0x24u, unit_z);
            put_float(rt, hit + 0x20u, unit_y);
            put_float(rt, hit + 0x2Cu, crossing_t);
            put_float(rt, hit + 0x28u, -(unit_x * p0x + unit_y * p0y + unit_z * p0z));
            found = 1u;
        }
    }
    give(ctx, found);
    give_pair(ctx, found, found);
}

// First entry (among the halfword count at +2) of the box object a0 whose 0x08909184 value for point a1 is >= 0, else -1.0f.
void func_08909348(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{16, 0x0u}, {17, 0x4u}, {18, 0x8u}});
    const u32 bounds = argument(ctx, 0);
    const u32 point = argument(ctx, 1);
    const float px = float_at(rt, point);
    if (px < float_at(rt, bounds + 0x28u)) {
        give_float(ctx, -1.0f);
        return;
    }
    const float py = float_at(rt, point + 4u);
    if (py < float_at(rt, bounds + 0x2Cu)) {
        give_float(ctx, -1.0f);
        return;
    }
    const float pz = float_at(rt, point + 8u);
    if (pz < float_at(rt, bounds + 0x30u)) {
        give_float(ctx, -1.0f);
        return;
    }
    if (float_at(rt, bounds + 0x34u) < px) {
        give_float(ctx, -1.0f);
        return;
    }
    if (float_at(rt, bounds + 0x38u) < py) {
        give_float(ctx, -1.0f);
        return;
    }
    if (float_at(rt, bounds + 0x3Cu) < pz) {
        give_float(ctx, -1.0f);
        return;
    }
    const s32 count = static_cast<s32>(u16_at(rt, bounds + 2u));
    if (count <= 0) {
        give_float(ctx, -1.0f);
        return;
    }
    for (u32 index = 0u; index < static_cast<u32>(count); ++index) {
        const u32 list = word(rt, bounds + 0x1Cu);
        const u32 item = word(rt, word(rt, bounds + 0x20u) + index * 4u);
        const float distance = call_float(rt, ctx, 0x08909184u, {item, point, list});
        if (0.0f <= distance) return;
    }
    give_float(ctx, -1.0f);
}

// Forwards (self, argument) to 0x08AF12A4 with the pointers at self +4, +8 and +0xC that are non-null; the last is a tail call.
void func_08909928(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08AF12A4u, {word(rt, self + 4u), value});
    const u32 second = word(rt, self + 8u);
    if (second != 0u) call(rt, ctx, 0x08AF12A4u, {second, value});
    const u32 last = word(rt, self + 0xCu);
    if (last == 0u) {
        give(ctx, last);
        return;
    }
    tail_call(ctx, 0x08AF12A4u, {last, value});
}

// answer = 0x08AF26F0(source[0], source); tail call 0x08909AF0(self, answer).
void func_08909B30(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 answer = call(rt, ctx, 0x08AF26F0u, {word(rt, source), source});
    tail_call(ctx, 0x08909AF0u, {self, answer});
}

} // namespace st_0890835C
} // namespace gt::game

GT_DECOMP(0x0890835Cu, gt::game::st_0890835C::func_0890835C, gt::ReturnKind::Word);
GT_DECOMP(0x08909348u, gt::game::st_0890835C::func_08909348, gt::ReturnKind::Float);
GT_DECOMP(0x08909928u, gt::game::st_0890835C::func_08909928, gt::ReturnKind::Word);
GT_DECOMP(0x08909B30u, gt::game::st_0890835C::func_08909B30, gt::ReturnKind::Word);
