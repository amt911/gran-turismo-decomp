// Functions that share the helpers of this file.
#include "gt/types/088A.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

// Kept out of line so that the operands of each FPU operation stay in the original's order, which decides the bits of a NaN.
[[gnu::noinline]] float fpu_add(float a, float b) { return a + b; }
[[gnu::noinline]] float fpu_sub(float a, float b) { return a - b; }
[[gnu::noinline]] float fpu_mul(float a, float b) { return psp_mul(a, b); }

} // namespace

// Walks 16 steps over a ring of 8 records (0x44 bytes each, at body + 0x64) and tests the segment from each free record's point
// (+0x18) to its neighbour's against the 2D point of `probe`; a hit adds a correction to body + 0x1C, the last case also marking
// the record. Returns 0.
GT_FUNCTION(0x088AC1D4u, resolve_outline_collision_2, Float, (Game &game, Ptr<Object_088AC1D4> probe, Ptr<Object_088AB42C> body)) {
    GT_FRAME(0x60u);
    GT_LOCAL(float[2], local_0, 0u);
    GT_LOCAL(float[2], local_8, 8u);
    u32 entry = probe + 0x10u;
    const s32 shift = probe->shift;
    if (shift < 0) entry += static_cast<u32>(shift) << 4;
    const Ptr<Object_088AB6C4_entry> ring = address_of(body->outline);
    const Ptr<Object_088AC1D4_total> total = body + 0x1Cu;
    const float point_x = probe->x;
    // Volatile: the negations stay separate steps, which keeps the sign of a NaN as the original has it.
    const volatile float negated_point = -probe->y;
    const float point_y = negated_point;
    const volatile float negated_end = -float_at(game, entry + 8u);
    const float end_y = negated_end;
    const float end_x = float_at(game, entry);
    const float ray_x = fpu_sub(end_x, point_x);
    const float ray_y = fpu_sub(end_y, point_y);
    const float one = 1.0f;
    const float zero = 0.0f;
    const float ray_squared = fpu_add(fpu_mul(ray_x, ray_x), fpu_mul(ray_y, ray_y));
    u32 step = 0u;
    do {
        const Ptr<Object_088AB6C4_entry> record = ring + (step & 7u) * 0x44u;
        if (record->f20 != 0u) {
            ++step;
            continue;
        }
        const u32 next = step + 1u;
        const u32 beside = (step & 8u) != 0u ? next : step - 1u;
        const Ptr<Object_088AC1D4_neighbour> neighbour = address_of(ring[beside & 7u].neighbour);
        const float record_x = record->neighbour.x;
        const float record_y = record->neighbour.y;
        const float other_x = neighbour->x;
        const float other_y = neighbour->y;
        const float from_record_y = fpu_sub(record_y, point_y);
        const float from_record_x = fpu_sub(record_x, point_x);
        const float from_other_x = fpu_sub(other_x, point_x);
        const float from_other_y = fpu_sub(other_y, point_y);
        const float edge_x = fpu_sub(record_x, other_x);
        const float edge_y = fpu_sub(record_y, other_y);
        const float past_x = fpu_sub(other_x, end_x);
        const float past_y = fpu_sub(other_y, end_y);
        const float record_side = fpu_sub(fpu_mul(ray_x, from_record_y), fpu_mul(ray_y, from_record_x));
        const float other_side = fpu_sub(fpu_mul(ray_x, from_other_y), fpu_mul(ray_y, from_other_x));
        const float point_side = fpu_sub(fpu_mul(from_other_y, edge_x), fpu_mul(from_other_x, edge_y));
        const float end_side = fpu_sub(fpu_mul(edge_x, past_y), fpu_mul(edge_y, past_x));
        if (zero <= record_side || other_side <= zero || point_side < zero || zero < end_side) {
            step = next;
            continue;
        }
        float along = fpu_add(fpu_mul(ray_y, from_record_y), fpu_mul(ray_x, from_record_x));
        // Adds to the total the vector from the point to the foot of the perpendicular from (x, y) onto the edge.
        const auto push_to_edge = [&](float x, float y, float cross_part) {
            const float edge_squared = fpu_add(fpu_mul(edge_x, edge_x), fpu_mul(edge_y, edge_y));
            float ratio = zero;
            if (!(edge_squared == zero)) ratio = fpu_sub(fpu_mul(edge_x, -x), cross_part) / edge_squared;
            const float out_y = fpu_add(y, fpu_mul(ratio, edge_y));
            const float out_x = fpu_add(x, fpu_mul(ratio, edge_x));
            local_8[1] = out_y;
            local_8[0] = out_x;
            subtract_vector2(game, address_of(total->x), address_of(total->x), &local_8[0]);
            place_wheel_points_at_pose(game, body, address_of(body->wheel_pose), 0u);
        };
        if (along < zero) {
            push_to_edge(from_other_x, from_other_y, fpu_mul(from_other_y, edge_y));
            step = next;
            continue;
        }
        if (ray_squared < along) {
            push_to_edge(past_x, past_y, fpu_mul(edge_y, past_y));
            step = next;
            continue;
        }
        float inverse_length = one;
        if (ray_squared != zero) {
            const float root = std::sqrt(ray_squared);
            along = along / ray_squared;
            inverse_length = one / root;
        }
        const float away_x = fpu_sub(fpu_mul(along, ray_x), from_record_x);
        const float away_y = fpu_sub(fpu_mul(along, ray_y), from_record_y);
        local_0[0] = away_x;
        local_0[1] = away_y;
        const float distance = func_08B4A708(game, pointer_cast<Object_088AB868_2>(&local_0[0]));
        if (float_of(0x3E800000u) < distance) {
            const float scale = signed_of(step) < 8 ? one - along : -along;
            const float scaled_y = fpu_mul(ray_y, scale);
            // The two branches differ only in which NaN operand comes first.
            const float scaled_x = signed_of(step) < 8 ? fpu_mul(scale, ray_x) : fpu_mul(ray_x, scale);
            local_0[1] = scaled_y;
            local_0[0] = scaled_x;
            add_vector2(game, address_of(total->x), address_of(total->x), &local_0[0]);
            place_wheel_points_at_pose(game, body, address_of(body->wheel_pose), 0u);
            step = next;
            continue;
        }
        add_vector2(game, address_of(total->x), address_of(total->x), &local_0[0]);
        place_wheel_points_at_pose(game, body, address_of(body->wheel_pose), 0u);
        const u32 flags = record->f20;
        const float direction_y = fpu_mul(ray_y, inverse_length);
        const float direction_x = fpu_mul(ray_x, inverse_length);
        step = next;
        record->direction_y = direction_y;
        record->f20 = flags | 1u;
        record->direction_x = direction_x;
        record->probe = probe;
    } while (signed_of(step) < 16);
    return zero;
}

} // namespace gt::game
