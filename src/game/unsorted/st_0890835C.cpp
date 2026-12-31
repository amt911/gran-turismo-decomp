// Structured rewrites of functions from 0890835C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088F.hpp"
#include "gt/types/0890.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Segment (a2) against `count` (t0) triangles of mesh a1; writes the closest crossing into hit a0. Returns 1 if found.
GT_FUNCTION(0x0890835Cu, intersect_segment_with_triangles, Word, (Game &game, Ptr<float> hit, Ptr<Object_08900DE8> mesh, Ptr<float> segment, Ptr<u32> indices, s32 count, float min_distance, float max_distance)) {
    GT_FRAME(0x30u);
    const float epsilon = float_of(0x358637BDu);
    const float near_limit = min_distance - epsilon;
    const float far_limit = max_distance + epsilon;
    u32 found = 0u;
    if (count > 0) {
        const Ptr<Object_0890171C_a> vertices = mesh->vertices;
        const Ptr<Object_089012D4_node> records = mesh->triangles;
        const float point_x = *segment;
        const float point_y = segment[1u];
        const float point_z = segment[2u];
        const float direction_x = segment[3u];
        const float direction_y = segment[4u];
        const float direction_z = segment[5u];
        float bary_u = 0.0f;
        float bary_v = 0.0f;
        float crossing_t = 0.0f;
        float best = float_of(0x7F7FFFFFu);
        s32 best_index = -1;
        for (s32 k = 0; k != count; ++k) {
            const u32 index = indices[k];
            const Ptr<Object_089012D4_node> record = records + index * 20u;
            const Ptr<Object_0890835C_at0> at0 = vertices + record->vertex_index_a * 16u;
            const Ptr<Object_0890835C_at0> at1 = vertices + record->vertex_index_b * 16u;
            const Ptr<Object_0890835C_at0> at2 = vertices + record->vertex_index_c * 16u;
            const float v0x = at0->f0[0u], v0y = at0->f0[1u], v0z = at0->f0[2u];
            const float v1x = at1->f0[0u], v1y = at1->f0[1u], v1z = at1->f0[2u];
            const float v2x = at2->f0[0u], v2y = at2->f0[1u], v2z = at2->f0[2u];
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
            const Ptr<Object_089012D4_node> record = records + static_cast<u32>(best_index) * 20u;
            const Ptr<Object_0890835C_at0> at0 = vertices + record->vertex_index_a * 16u;
            const Ptr<Object_0890835C_at0> at1 = vertices + record->vertex_index_b * 16u;
            const Ptr<Object_0890835C_at0> at2 = vertices + record->vertex_index_c * 16u;
            bits(hit[12u]) = static_cast<u32>(best_index);
            *hit = point_x + direction_x * crossing_t;
            hit[1u] = point_y + direction_y * crossing_t;
            hit[2u] = point_z + direction_z * crossing_t;
            for (u32 axis = 0u; axis < 3u; ++axis) {
                const float first = at0->f0[axis];
                const float second = at1->f0[axis];
                const float third = at2->f0[axis];
                float lowest, highest;
                if (first < second) {
                    lowest = first < third ? first : third;
                    highest = second < third ? third : second;
                } else {
                    lowest = second < third ? second : third;
                    highest = first < third ? third : first;
                }
                float bound = hit[axis];
                if (highest < bound) bound = highest;
                if (!(lowest < bound)) bound = lowest;
                hit[axis] = bound;
            }
            bits(hit[3u]) = record->fC & 0x1Fu;
            bits(hit[4u]) = record->fD;
            const float scale_255 = float_of(0x3B808081u);
            const float byte0 = static_cast<float>(at0->fE) * scale_255;
            const float byte1 = static_cast<float>(at1->fE) * scale_255;
            const float byte2 = static_cast<float>(at2->fE) * scale_255;
            float blended = (byte0 + (byte1 - byte0) * bary_u) + (byte2 - byte0) * bary_v;
            if (blended < 0.0f) {
                blended = 0.0f;
            } else if (!(blended < 1.0f)) {
                blended = 1.0f;
            }
            hit[5u] = blended;
            const float scale_127 = float_of(0x3C010204u);
            const float low0 = static_cast<float>(at0->fF & 0x7Fu) * scale_127;
            const float low1 = static_cast<float>(at1->fF & 0x7Fu) * scale_127;
            const float low2 = static_cast<float>(at2->fF & 0x7Fu) * scale_127;
            float blended_low = (low0 + (low1 - low0) * bary_u) + (low2 - low0) * bary_v;
            if (blended_low < 0.0f) {
                blended_low = 0.0f;
            } else if (!(blended_low < 1.0f)) {
                blended_low = 1.0f;
            }
            hit[6u] = blended_low;
            const float p0x = at0->f0[0u], p0y = at0->f0[1u], p0z = at0->f0[2u];
            const float p1x = at1->f0[0u], p1y = at1->f0[1u], p1z = at1->f0[2u];
            const float p2x = at2->f0[0u], p2y = at2->f0[1u], p2z = at2->f0[2u];
            // The Newell normal of the three vertices, then normalised.
            const float normal_x = ((p0y - p1y) * (p0z + p1z) + (p1y - p2y) * (p1z + p2z)) + (p2y - p0y) * (p0z + p2z);
            const float normal_y = ((p0z - p1z) * (p0x + p1x) + (p1z - p2z) * (p1x + p2x)) + (p2z - p0z) * (p0x + p2x);
            const float normal_z = ((p0x - p1x) * (p0y + p1y) + (p1x - p2x) * (p1y + p2y)) + (p2x - p0x) * (p0y + p2y);
            const float length = std::sqrt((normal_x * normal_x + normal_y * normal_y) + normal_z * normal_z);
            const float unit_x = normal_x / length;
            const float unit_y = normal_y / length;
            const float unit_z = normal_z / length;
            hit[7u] = unit_x;
            hit[9u] = unit_z;
            hit[8u] = unit_y;
            hit[11u] = crossing_t;
            hit[10u] = -(unit_x * p0x + unit_y * p0y + unit_z * p0z);
            found = 1u;
        }
    }
    return found;
}

// Forwards (self, argument) to 0x08AF12A4 with the pointers at self +4, +8 and +0xC that are non-null; the last is a tail call.
GT_FUNCTION(0x08909928u, forward_argument_to_children, Void, (Game &game, Ptr<Object_088FC45C_1> self, u32 value)) {
    GT_FRAME(0x10u);
    func_08AF12A4(game, self->first_child, value);
    const Ptr<Object_08885F78_1> second = self->second_child;
    if (second != 0u) func_08AF12A4(game, second, value);
    const Ptr<Object_08885F78_1> last = self->last_child;
    if (last == 0u) {
        return;
    }
    frame.close();
    func_08AF12A4(game, last, value);
}

// answer = 0x08AF26F0(source[0], source); tail call 0x08909AF0(self, answer).
GT_FUNCTION(0x08909B30u, convert_and_forward_field, Void, (Game &game, Ptr<Object_089099A0> self, Ptr<Object_08909B30_1> source)) {
    GT_FRAME(0x10u);
    const Ptr<Vector3> answer = get_active_object_vector(game, source->f0);
    frame.close();
    func_08909AF0(game, self, answer);
}

} // namespace gt::game
