// Structured rewrites of functions from 0890835C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0890.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Segment (a2) against `count` (t0) triangles of mesh a1; writes the closest crossing into hit a0. Returns 1 if found.
GT_FUNCTION(0x0890835Cu, func_0890835C, Word, (Game &game, u32 hit, u32 mesh, u32 segment, u32 indices, s32 count, float f0, float f1)) {
    Frame frame(game, 0x30u);
    const float epsilon = float_of(0x358637BDu);
    const float near_limit = f0 - epsilon;
    const float far_limit = f1 + epsilon;
    u32 found = 0u;
    if (count > 0) {
        const u32 vertices = word(game, mesh + 0x80u);
        const u32 records = word(game, mesh + 0x88u);
        const float point_x = float_at(game, segment);
        const float point_y = float_at(game, segment + 4u);
        const float point_z = float_at(game, segment + 8u);
        const float direction_x = float_at(game, segment + 0xCu);
        const float direction_y = float_at(game, segment + 0x10u);
        const float direction_z = float_at(game, segment + 0x14u);
        float bary_u = 0.0f;
        float bary_v = 0.0f;
        float crossing_t = 0.0f;
        float best = float_of(0x7F7FFFFFu);
        s32 best_index = -1;
        for (s32 k = 0; k != count; ++k) {
            const u32 index = word(game, indices + static_cast<u32>(k) * 4u);
            const u32 record = records + index * 20u;
            const u32 at0 = vertices + word(game, record) * 16u;
            const u32 at1 = vertices + word(game, record + 4u) * 16u;
            const u32 at2 = vertices + word(game, record + 8u) * 16u;
            const float v0x = float_at(game, at0), v0y = float_at(game, at0 + 4u), v0z = float_at(game, at0 + 8u);
            const float v1x = float_at(game, at1), v1y = float_at(game, at1 + 4u), v1z = float_at(game, at1 + 8u);
            const float v2x = float_at(game, at2), v2y = float_at(game, at2 + 4u), v2z = float_at(game, at2 + 8u);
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
            const u32 at0 = vertices + word(game, record) * 16u;
            const u32 at1 = vertices + word(game, record + 4u) * 16u;
            const u32 at2 = vertices + word(game, record + 8u) * 16u;
            put(game, hit + 0x30u, static_cast<u32>(best_index));
            put_float(game, hit, point_x + direction_x * crossing_t);
            put_float(game, hit + 4u, point_y + direction_y * crossing_t);
            put_float(game, hit + 8u, point_z + direction_z * crossing_t);
            for (u32 axis = 0u; axis < 3u; ++axis) {
                const float first = float_at(game, at0 + axis * 4u);
                const float second = float_at(game, at1 + axis * 4u);
                const float third = float_at(game, at2 + axis * 4u);
                float lowest, highest;
                if (first < second) {
                    lowest = first < third ? first : third;
                    highest = second < third ? third : second;
                } else {
                    lowest = second < third ? second : third;
                    highest = first < third ? third : first;
                }
                float bound = float_at(game, hit + axis * 4u);
                if (highest < bound) bound = highest;
                if (!(lowest < bound)) bound = lowest;
                put_float(game, hit + axis * 4u, bound);
            }
            put(game, hit + 0xCu, u8_at(game, record + 0xCu) & 0x1Fu);
            put(game, hit + 0x10u, u8_at(game, record + 0xDu));
            const float scale_255 = float_of(0x3B808081u);
            const float byte0 = static_cast<float>(u8_at(game, at0 + 0xEu)) * scale_255;
            const float byte1 = static_cast<float>(u8_at(game, at1 + 0xEu)) * scale_255;
            const float byte2 = static_cast<float>(u8_at(game, at2 + 0xEu)) * scale_255;
            float blended = (byte0 + (byte1 - byte0) * bary_u) + (byte2 - byte0) * bary_v;
            if (blended < 0.0f) {
                blended = 0.0f;
            } else if (!(blended < 1.0f)) {
                blended = 1.0f;
            }
            put_float(game, hit + 0x14u, blended);
            const float scale_127 = float_of(0x3C010204u);
            const float low0 = static_cast<float>(u8_at(game, at0 + 0xFu) & 0x7Fu) * scale_127;
            const float low1 = static_cast<float>(u8_at(game, at1 + 0xFu) & 0x7Fu) * scale_127;
            const float low2 = static_cast<float>(u8_at(game, at2 + 0xFu) & 0x7Fu) * scale_127;
            float blended_low = (low0 + (low1 - low0) * bary_u) + (low2 - low0) * bary_v;
            if (blended_low < 0.0f) {
                blended_low = 0.0f;
            } else if (!(blended_low < 1.0f)) {
                blended_low = 1.0f;
            }
            put_float(game, hit + 0x18u, blended_low);
            const float p0x = float_at(game, at0), p0y = float_at(game, at0 + 4u), p0z = float_at(game, at0 + 8u);
            const float p1x = float_at(game, at1), p1y = float_at(game, at1 + 4u), p1z = float_at(game, at1 + 8u);
            const float p2x = float_at(game, at2), p2y = float_at(game, at2 + 4u), p2z = float_at(game, at2 + 8u);
            // The Newell normal of the three vertices, then normalised.
            const float normal_x = ((p0y - p1y) * (p0z + p1z) + (p1y - p2y) * (p1z + p2z)) + (p2y - p0y) * (p0z + p2z);
            const float normal_y = ((p0z - p1z) * (p0x + p1x) + (p1z - p2z) * (p1x + p2x)) + (p2z - p0z) * (p0x + p2x);
            const float normal_z = ((p0x - p1x) * (p0y + p1y) + (p1x - p2x) * (p1y + p2y)) + (p2x - p0x) * (p0y + p2y);
            const float length = std::sqrt((normal_x * normal_x + normal_y * normal_y) + normal_z * normal_z);
            const float unit_x = normal_x / length;
            const float unit_y = normal_y / length;
            const float unit_z = normal_z / length;
            put_float(game, hit + 0x1Cu, unit_x);
            put_float(game, hit + 0x24u, unit_z);
            put_float(game, hit + 0x20u, unit_y);
            put_float(game, hit + 0x2Cu, crossing_t);
            put_float(game, hit + 0x28u, -(unit_x * p0x + unit_y * p0y + unit_z * p0z));
            found = 1u;
        }
    }
    return found;
}

// Forwards (self, argument) to 0x08AF12A4 with the pointers at self +4, +8 and +0xC that are non-null; the last is a tail call.
GT_FUNCTION(0x08909928u, func_08909928, Void, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x10u);
    func_08AF12A4(game, word(game, self + 4u), value);
    const u32 second = word(game, self + 8u);
    if (second != 0u) func_08AF12A4(game, second, value);
    const u32 last = word(game, self + 0xCu);
    if (last == 0u) {
        return;
    }
    frame.close();
    func_08AF12A4(game, last, value);
}

// answer = 0x08AF26F0(source[0], source); tail call 0x08909AF0(self, answer).
GT_FUNCTION(0x08909B30u, func_08909B30, Void, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 answer = func_08AF26F0(game, word(game, source));
    frame.close();
    func_08909AF0(game, self, answer);
}

} // namespace gt::game
