// Functions from 088AC000 on, in address order.
#include "gt/functions/088A.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x088AC0C4u, func_088AC0C4, Float, (Game &, float value)) {
    const float limit = std::bit_cast<float>(0x427B53D2u);
    if (std::fabs(value) < limit) {
        return value;
    }
    const bool negative = value < 0.0f;
    const float next_f0 = negative ? std::bit_cast<float>(0xC27B53D2u) : limit;
    return next_f0;
}

// ---------------------------------------------------------------------------------------------------
// 0x088AC6DC (a0 = self, a1 = other, f0 ignored): 1 when the segment from self to other crosses the ring
// of eight 0x44-byte records each object holds from +0x64 (the pairs wrap around: record 7 to record 0
// first), 0 otherwise. The first two tests cull on the height (|self+0x10 - other+0x10| <= 4.0) and on
// the radius sum at +0x3C4 against the horizontal distance. The ring walk keeps the furthest crossing
// (f18/f19/f21), halves it and hands both objects the two float arguments 0x088AC66C takes.
// Only the last comparison's sign survives each step, as in the asm.
GT_FUNCTION(0x088AC6DCu, func_088AC6DC, Void, (Game &game, u32 self, u32 other)) {
    const Frame original_frame(game, 0x20u);
    const float height = float_at(game, self + 0x10u) - float_at(game, other + 0x10u);
    if (4.0f < std::fabs(height)) {
        return;
    }
    const float other_z = float_at(game, other + 8u);
    const float self_z = float_at(game, self + 8u);
    const float self_x = float_at(game, self + 0xCu);
    const float other_x = float_at(game, other + 0xCu);
    const float radius_self = float_at(game, self + 0x3C4u);
    const float delta_z = other_z - self_z;
    const float radius_other = float_at(game, other + 0x3C4u);
    const float delta_x = other_x - self_x;
    const float squared_z = delta_z * delta_z;
    const float squared_x = delta_x * delta_x;
    const float radius_sum = radius_self + radius_other;
    const float distance = std::sqrt(squared_z + squared_x);
    if (radius_sum < distance) {
        return;
    }
    float best_distance = 0.0f;
    float best_x = 0.0f;
    float best_y = 0.0f;
    u32 other_record = other + 0x64u;
    for (u32 outer = 0u; outer < 8u; ++outer, other_record += 0x44u) {
        const float point_x = float_at(game, other_record + 0x10u);
        const float point_y = float_at(game, other_record + 0x14u);
        float near_x = 0.0f;
        float near_y = 0.0f;
        float near_distance = 0.0f;
        u32 a = self + 0x240u;
        u32 b = self + 0x64u;
        bool exhausted = true;
        for (u32 inner = 0u; inner < 8u; ++inner) {
            const float a_x = float_at(game, a + 0x10u);
            const float a_y = float_at(game, a + 0x14u);
            const float b_x = float_at(game, b + 0x10u);
            const float b_y = float_at(game, b + 0x14u);
            const float point_to_a_y = point_y - a_y;
            const float point_to_a_x = point_x - a_x;
            const float a_to_b_x = b_x - a_x;
            const float a_to_b_y = b_y - a_y;
            const float side_1 = a_to_b_x * point_to_a_y;
            const float side_2 = a_to_b_y * point_to_a_x;
            const float side_3 = delta_z * point_to_a_y;
            const float side_4 = delta_x * point_to_a_x;
            const float first_cross = side_1 - side_2;
            const float second_cross = side_3 - side_4;
            if (first_cross < 0.0f) {
                // Out of the inner ring: the asm's jump skips the best-value update below.
                exhausted = false;
                break;
            }
            if (second_cross < 0.0f) {
                // The asm tests its "already crossing" flag here but both answers continue the walk.
                a = b;
                b += 0x44u;
                continue;
            }
            const float point_to_b_y = point_y - b_y;
            const float point_to_b_x = point_x - b_x;
            const float third_cross = delta_z * point_to_b_y - delta_x * point_to_b_x;
            if (0.0f < third_cross) {
                a = b;
                b += 0x44u;
                continue;
            }
            const float denominator = second_cross - third_cross;
            const float scale = denominator != 0.0f ? second_cross / denominator : 0.0f;
            const float offset_y = scale * a_to_b_y - point_to_a_y;
            const float offset_x = scale * a_to_b_x - point_to_a_x;
            near_y = offset_y;
            near_x = offset_x;
            near_distance = delta_z * offset_x + delta_x * offset_y;
            a = b;
            b += 0x44u;
        }
        if (exhausted && best_distance < near_distance) {
            best_y = near_y;
            best_x = near_x;
            best_distance = near_distance;
        }
    }
    if (!(0.0f < best_distance)) {
        return;
    }
    const float half = 0.5f;
    const float scaled_y = best_y * half;
    const float scaled_x = best_x * half;
    func_088AC66C(game, other, scaled_x, scaled_y);
    func_088AC66C(game, self, -scaled_x, -scaled_y);
}

// ---- 0x088ACD24: for each of the eight 0x44-byte entries at self+0x60 whose word at +0x24 has bit 1 set, build two
// vectors (entry+0x14/+0x18 and a 68-byte-stride table entry), test the angle between them (outside [0,1] clears the
// entry's bit 1), and otherwise offset self+8 and entry+8 by a half-scale cross product, plus a second correction on
// self+0x3C / entry+0x3C when the cross of two stored vectors points back. v0 = 8 on exit. ----
GT_FUNCTION(0x088ACD24u, func_088ACD24, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x70u);
    const u32 pair_value = self + 0x3Cu;
    const u32 first = frame.at(0u);
    const u32 forward = frame.at(8u);
    const u32 side = frame.at(0x10u);
    const u32 stored = frame.at(0x18u);
    const u32 offset = frame.at(0x20u);
    u32 entry = self + 0x60u;
    for (u32 index = 0u; index != 8u; ++index) {
        if ((word(game, entry + 0x24u) & 2u) == 0u) {
            entry += 0x44u;
            continue;
        }
        u32 row = word(game, entry + 0x44u);
        const u32 table = word(game, entry + 0x40u);
        put_float(game, forward + 0u, float_at(game, entry + 0x14u));
        put_float(game, forward + 4u, float_at(game, entry + 0x18u));
        const u32 target = table + 0x74u + 68u * row;
        func_08B4AC30(game, forward, forward, target);
        row = (row + 1u) & 7u;
        const u32 sample = table + 0x70u + 68u * row;
        put_float(game, side + 0u, float_at(game, sample + 4u));
        put_float(game, side + 4u, float_at(game, sample + 8u));
        func_08B4AC30(game, side, side, target);
        const float length = func_08B4ABCC(game, side, side);
        const float inverse = 1.0f / length;
        const float cosine = hot::psp_mul(inverse, func_08B4ABCC(game, forward, side));
        if (cosine < 0.0f || 1.0f < cosine) {
            put(game, entry + 0x24u, word(game, entry + 0x24u) & ~2u);
            entry += 0x44u;
            continue;
        }
        if (0.0f < func_08B4ABEC(game, forward, side)) {
            put(game, entry + 0x24u, word(game, entry + 0x24u) & ~2u);
        } else {
            put_float(game, first + 0u, float_at(game, side + 0u));
            put_float(game, first + 4u, float_at(game, side + 4u));
            func_08B4A560(game, first, cosine);
            put_float(game, offset + 0u, float_at(game, first + 0u));
            put_float(game, offset + 4u, float_at(game, first + 4u));
            func_08B4AC30(game, offset, offset, forward);
            func_08B4A560(game, offset, 0.5f);
            func_08B4AC0C(game, self + 8u, self + 8u, offset);
            func_08B4AC30(game, table + 8u, table + 8u, offset);
        }
        put_float(game, stored + 0u, float_at(game, pair_value + 0u));
        put_float(game, stored + 4u, float_at(game, pair_value + 4u));
        func_08B4AC30(game, stored, stored, table + 0x3Cu);
        if (func_08B4ABEC(game, stored, side) < 0.0f) {
            const float scale = hot::psp_mul(inverse, func_08B4ABCC(game, stored, side));
            func_08B4A560(game, side, scale);
            func_08B4AC30(game, side, side, stored);
            func_08B4A560(game, side, 0.5f);
            func_08B4AC0C(game, pair_value, pair_value, side);
            func_08B4AC30(game, table + 0x3Cu, table + 0x3Cu, side);
        }
        entry += 0x44u;
    }
}

GT_FUNCTION(0x088AD9B8u, func_088AD9B8, Void, (Game &game, u32 a0, float f0, float f1, float f2, float f3, float f4, float f5)) {
    float kept_f0 = 0.0f;
    put(game, a0 + 0x41Cu, bits_of(f0));
    put(game, a0 + 0x420u, bits_of(f1));
    put(game, a0 + 0x424u, bits_of(f2));
    put(game, a0 + 0x428u, bits_of(f3));
    put(game, a0 + 0x42Cu, bits_of(f4));
    kept_f0 = hot::psp_mul(float_at(game, 0x08CDD104u), f5);
    put(game, a0 + 0x430u, bits_of(kept_f0));
    func_088AD76C(game, a0);
}

// 0x088AD9E0 (a0 = object): the per-frame pass over the eight 0x44-byte slots at a0+0x44*k (flags word +0x84, node at
// +0x98, the frame's point at +0x70 and chain at +0x80). Each live slot walks its node path, normalises the segment
// direction, and accumulates into the object's +0x48. v0 = 8 (the loop counter's last value).
GT_FUNCTION(0x088AD9E0u, func_088AD9E0, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x80u);
    const u32 aim = self + 0x3Cu;     // +0x38(sp)
    const u32 base = self + 0x8u;     // +0x30(sp)
    u32 chain = self + 0x80u;
    u32 point = self + 0x70u;
    u32 slot = self;
    u32 node = 0u;
    for (u32 round = 0u;;) {
        if ((word(game, slot + 0x84u) & 1u) != 0u) {
            const u32 flags = slot + 0x84u;
            node = word(game, slot + 0x98u);
            u32 next = node + 0x10u;
            if (s16_at(game, node + 0xCu) < 0) next += (static_cast<u32>(static_cast<s16>(u16_at(game, (node + 0xCu)))) << 4);
            const u32 direction = chain + 0x10u;
            const u32 forward = point + 4u;
            put_float(game, frame.at(0xCu), float_at(game, point + 8u) + float_at(game, node + 8u));
            put_float(game, frame.at(8u), float_at(game, point + 4u) - float_at(game, node));
            float f20 = func_08B4ABCC(game, frame.at(8u), direction);
            bool have_segment = false;
            if (!(f20 < 0.0f)) {
                const float near = float_at(game, next);
                const float far = float_at(game, next + 8u);
                const float cross = hot::psp_mul(near - float_at(game, node), float_at(game, direction)) -
                                    hot::psp_mul(far - float_at(game, node + 8u), float_at(game, direction + 4u));
                if (cross < f20) {
                    u32 other = next + 0x10u;
                    if (s16_at(game, next + 0xCu) < 0) other += (static_cast<u32>(static_cast<s16>(u16_at(game, (next + 0xCu)))) << 4);
                    put_float(game, frame.at(0x10u), float_at(game, other) - near);
                    put_float(game, frame.at(0x14u), far - float_at(game, other + 8u));
                    node = next;
                    have_segment = true;
                }
            } else {
                const u32 link = word(game, slot + 0x98u);
                u32 other = link - 0x10u;
                if (s16_at(game, link + 0xCu) > 0) other += (static_cast<u32>(static_cast<s16>(u16_at(game, (link + 0xCu)))) << 4);
                put_float(game, frame.at(0x14u), float_at(game, other + 8u) - float_at(game, node + 8u));
                put_float(game, frame.at(0x10u), float_at(game, node) - float_at(game, other));
                node = other;
                have_segment = true;
            }
            if (have_segment) {
                const float norm = std::sqrt(func_08B4A708(game, frame.at(0x10u)));
                func_08B4A560(game, frame.at(0x10u), 1.0f / norm);
                put_float(game, chain + 0x10u, float_at(game, frame.at(0x10u)));
                put_float(game, direction + 4u, float_at(game, frame.at(0x14u)));
                put(game, slot + 0x98u, node);
                put_float(game, frame.at(0xCu), float_at(game, forward + 4u) + float_at(game, node + 8u));
                put_float(game, frame.at(8u), float_at(game, point + 4u) - float_at(game, node));
                f20 = func_08B4ABCC(game, frame.at(8u), frame.at(0x10u));
            }
            bool clear = false;
            const float reach = func_08B4ABEC(game, aim, direction);
            if (0.0f <= reach) {
                const float ahead = func_08B4ABEC(game, frame.at(8u), direction);
                if (0.0f < ahead) {
                    put_float(game, frame.at(0x14u), hot::psp_mul(f20, float_at(game, direction + 4u)) -
                                                        float_at(game, node + 8u) - float_at(game, forward + 4u));
                    put_float(game, frame.at(0x10u), hot::psp_mul(f20, float_at(game, direction)) + float_at(game, node) -
                                                        float_at(game, forward));
                    func_08B4AC0C(game, base, base, frame.at(0x10u));
                    put_float(game, frame.at(0x1Cu), float_at(game, aim + 4u));
                    put_float(game, frame.at(0x18u), float_at(game, self + 0x3Cu));
                    const float length = func_08B4ABCC(game, direction, aim);
                    put_float(game, frame.at(0u), float_at(game, direction));
                    put_float(game, frame.at(4u), float_at(game, direction + 4u));
                    func_08B4A560(game, frame.at(0u), length);
                    put_float(game, self + 0x3Cu, float_at(game, frame.at(0u)));
                    put_float(game, aim + 4u, float_at(game, frame.at(4u)));
                    func_08B4AC30(game, frame.at(0x18u), frame.at(0x18u), aim);
                    put_float(game, frame.at(0x24u), float_at(game, forward + 4u));
                    put_float(game, frame.at(0x20u), float_at(game, forward));
                    func_08B4AC30(game, frame.at(0x20u), frame.at(0x20u), base);
                    const float energy = float_at(game, self + 0x48u);
                    const float ahead_gain = func_08B4ABEC(game, frame.at(0x20u), frame.at(0x18u));
                    const float scale = hot::psp_mul(ahead_gain, float_at(game, self + 0x42Cu)) *
                                        (-1.0f / float_at(game, self + 0x430u));
                    put_float(game, self + 0x48u, energy + scale);
                } else {
                    clear = true;
                }
            } else {
                clear = true;
            }
            if (clear) {
                const u32 live = word(game, flags);
                put(game, flags, live & ~1u);
            }
        }
        ++round;
        chain += 0x44u;
        point += 0x44u;
        slot += 0x44u;
        if (round == 8u) break;
    }
}

// 0x088AECC8 (a0 = the vehicle state): one steering/attitude step, all floats. The frame builds a point
// pair at sp (0x08B67C24 with the float at +0x14 gives sp+0 / sp+4), a zero point at sp+0x28 from the
// object selected by the index at +0x3DC (records of 0x28 bytes from +0x280, the object at +0x28 of the
// record holds two floats pitted against the object's +0x8 / +0xC), 0x08B4AD90 builds the pair at sp+0x18
// from sp+0x48 and the record's +0x14; the heading pair at sp+0x20 is the +0x3C / +0x40 pair plus that
// pair scaled by the float at +0x48. 0x088AD680 and 0x088ACA78 integrate (sp+0x10 / sp+0x20 / sp+0x30), the
// cross product of sp+0x28 with sp+0x10 over +0x430 updates the float at +0x48, the merged pair at sp+0x8
// is scaled by 1/+0x42C and added into the +0x3C pair, and the heading at +0x44 grows by (sp+0x38)/+0x42C.
// The +0x44 clamp only fires for an unordered / negative value; when the heading is positive and the +0x3C
// pair is longer than 5.0 the heading is negated. With the word at +0x3FC set, +0x400..+0x418 are filled
// (0x089552E8's +0xC float times 0.3 into +0x404) and +0x43F is set. v0 is not a result: $f0 = sqrt of the
// squared length of sp+0x10.
GT_FUNCTION(0x088AECC8u, func_088AECC8, Float, (Game &game, u32 self)) {
    Frame frame(game, 0x90u);
    const float one = 1.0f;
    func_08B67C24(game, frame.at(0x00u), frame.at(0x04u), float_at(game, self + 0x14u));
    const float sine = float_at(game, frame.at(0x00u));
    const float cosine = float_at(game, frame.at(0x04u));
    const u32 block = self + 0x280u + word(game, self + 0x3DCu) * 0x28u;
    put_float(game, frame.at(0x50u), -sine);
    put_float(game, frame.at(0x4Cu), sine);
    put_float(game, frame.at(0x54u), cosine);
    put_float(game, frame.at(0x48u), cosine);
    const u32 link = word(game, block + 0x28u);
    put_float(game, frame.at(0x28u), float_at(game, link) - float_at(game, self + 0x08u));
    put_float(game, frame.at(0x2Cu), -float_at(game, link + 0x08u) - float_at(game, self + 0x0Cu));
    func_08B4AD90(game, frame.at(0x18u), frame.at(0x48u), block + 0x14u);
    const float speed = float_at(game, self + 0x48u);
    const float along = hot::psp_mul(speed, float_at(game, frame.at(0x28u)));
    const float across = hot::psp_mul(speed, float_at(game, frame.at(0x2Cu)));
    put_float(game, frame.at(0x24u), float_at(game, self + 0x40u) + along);
    put_float(game, frame.at(0x20u), float_at(game, self + 0x3Cu) - across);
    func_088AD680(game, self, frame.at(0x10u), frame.at(0x20u), frame.at(0x18u), frame.at(0x28u));
    func_088ACA78(game, self, frame.at(0x10u), frame.at(0x20u), frame.at(0x30u));
    float travelled = float_at(game, self + 0x48u);
    const float cross = func_08B4ABEC(game, frame.at(0x28u), frame.at(0x10u));
    const float inverse_side = one / float_at(game, self + 0x430u);
    const float inverse_turn = one / float_at(game, self + 0x42Cu);
    const float merged_x = float_at(game, frame.at(0x14u)) + float_at(game, frame.at(0x34u));
    const float merged_y = float_at(game, frame.at(0x10u)) + float_at(game, frame.at(0x30u));
    put_float(game, frame.at(0x0Cu), merged_x);
    put_float(game, frame.at(0x08u), merged_y);
    put_float(game, frame.at(0x10u), merged_y);
    put_float(game, frame.at(0x14u), merged_x);
    travelled = travelled + hot::psp_mul(cross, inverse_side);
    put_float(game, self + 0x48u, travelled);
    func_08B4A560(game, frame.at(0x08u), inverse_turn);
    func_08B4AC0C(game, self + 0x3Cu, self + 0x3Cu, frame.at(0x08u));
    const float turn_rate = one / float_at(game, self + 0x42Cu);
    const float previous = float_at(game, self + 0x44u);
    const float heading = previous + hot::psp_mul(float_at(game, frame.at(0x38u)), turn_rate);
    put_float(game, self + 0x44u, heading);
    float clamped = heading;
    // The heading stops at zero when it crosses it (the compare uses the value before the step).
    if (0.0f <= previous) {
        if (heading < 0.0f) {
            clamped = 0.0f;
            put_float(game, self + 0x44u, 0.0f);
        }
    } else if (0.0f < heading) {
        clamped = 0.0f;
        put_float(game, self + 0x44u, 0.0f);
    }
    if (0.0f < clamped) {
        if (5.0f < std::sqrt(func_08B4A708(game, self + 0x3Cu))) {
            put_float(game, self + 0x44u, -float_at(game, self + 0x44u));
        }
    }
    if (word(game, self + 0x3FCu) != 0u) {
        put_float(game, self + 0x40Cu, -float_at(game, frame.at(0x18u)));
        put_float(game, self + 0x414u, float_at(game, frame.at(0x1Cu)));
        put(game, self + 0x410u, 0u);
        const float squared = func_08B4ABCC(game, frame.at(0x10u), frame.at(0x10u));
        put_float(game, self + 0x418u, squared);
        put_float(game, self + 0x400u, float_at(game, frame.at(0x28u)) + float_at(game, self + 0x1Cu));
        float drift = float_at(game, self + 0x24u);
        put_float(game, frame.at(0x44u), -float_at(game, frame.at(0x2Cu)));
        put_float(game, frame.at(0x3Cu), float_at(game, frame.at(0x28u)));
        put_float(game, frame.at(0x40u), 0.0f);
        const float rate = func_089552E8(game, word(game, self + 0x3FCu));
        drift = drift + hot::psp_mul(rate, 0.3f);
        put_float(game, self + 0x404u, drift);
        put_float(game, self + 0x408u, float_at(game, frame.at(0x44u)) - float_at(game, self + 0x20u));
        put8(game, self + 0x43Fu, 1u);
    }
    return std::sqrt(func_08B4A708(game, frame.at(0x10u)));
}

// func_088AEFD4(this, contact) -> whether the course (+0x4) has ground under the contact point (raised by
// 2): func_088FAB84's hit fills the contact's normal and surface (+0xC..+0x34) and clears +0x2C; a miss
// sets +0x2C.
GT_FUNCTION(0x088AEFD4u, func_088AEFD4, Word, (Game &game, u32 self, u32 contact)) {
    Frame frame(game, 0x60u);
    put(game, frame.at(64u), 0xFFFFFFFFu);
    put(game, frame.at(0u), word(game, contact + 0x0u));
    put(game, frame.at(4u), std::bit_cast<u32>(float_at(game, contact + 0x4u) + 2.0f));
    put(game, frame.at(8u), word(game, contact + 0x8u));
    put(game, frame.at(60u), 0u);
    const u32 hit = func_088FAB84(game, word(game, self + 0x4u), frame.at(12u), frame.at(0u));
    if (hit != 0u) {
        put(game, contact + 48u, word(game, frame.at(60u)));
        put(game, contact + 52u, word(game, frame.at(64u)));
        put(game, contact + 12u, word(game, frame.at(16u)));
        for (u32 i = 0; i < 6u; ++i) put(game, contact + 16u + 4u * i, word(game, frame.at(32u + 4u * i)));
        put8(game, contact + 45u, static_cast<u8>(word(game, frame.at(24u))));
        put8(game, contact + 47u, static_cast<u8>(word(game, frame.at(28u))));
        put8(game, contact + 44u, 0u);
    } else {
        put8(game, contact + 44u, 1u);
    }
    return hit;
}

// Sets the default values of the a1 record; answers 1.
GT_FUNCTION(0x088AF0B0u, func_088AF0B0, Word, (Game &game, u32, u32 record)) {
    put_float(game, record + 0x10u, 1.0f);
    put(game, record + 0x30u, 0xFFFFFFFFu);
    put(game, record + 0x34u, 0xFFFFFFFFu);
    put8(game, record + 0x2Cu, 0u);
    put(game, record + 0xCu, 0u);
    put(game, record + 0x18u, 0u);
    put_float(game, record + 0x1Cu, 1.0f);
    put(game, record + 0x20u, 0u);
    put(game, record + 0x24u, 0u);
    put(game, record + 0x14u, 0u);
    put8(game, record + 0x2Du, 0u);
    put8(game, record + 0x2Fu, 0u);
    return 1u;
}

GT_FUNCTION(0x088AF0F8u, func_088AF0F8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2F48u);
    func_08B64654(game, self);
}

// Allocates and constructs an array of 0x440-byte elements plus a table of pointers, cleared.
GT_FUNCTION(0x088AF108u, func_088AF108, Word, (Game &game, u32 self, u32 count)) {
    Frame frame(game, 0x20u);
    u32 bytes = count << 6u;
    const u32 first = static_cast<u32>(func_08B6461C(game, bytes));
    bytes += count << 10u;
    put(game, self + 0xCu, first);
    const u32 block = static_cast<u32>(func_08B6461C(game, bytes + 4u));
    put(game, block, count);
    const u32 elements = block + 4u;
    if (count != 0u) {
        u32 element = elements;
        u32 index = 0u;
        do {
            func_088ABB20(game, element);
            index += 1u;
            element += 0x440u;
        } while (index != count);
    }
    put(game, self + 0x10u, elements);
    const u32 pointers = static_cast<u32>(func_08B6461C(game, count << 2u));
    put(game, self + 0x8u, pointers);
    put8(game, self + 0x20u, 1u);
    put(game, self + 0x4u, count);
    if (static_cast<s32>(count) > 0) {
        u32 index = 0u;
        u32 slot = 0u;
        do {
            const u32 base = word(game, self + 0x8u);
            slot = (index << 2u) + base;
            index += 1u;
            put(game, slot, 0u);
        } while (count != index);
        return slot;
    }
    return 1u;
}

GT_FUNCTION(0x088AF2A4u, func_088AF2A4, Void, (Game &game, u32 self, u32 second, u32 first)) {
    put(game, self + 28u, first);
    put(game, self + 24u, second);
}

// Sets word a1 of the array at +8 to 1.
GT_FUNCTION(0x088AF2B0u, func_088AF2B0, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 items = word(game, a0 + 0x8u);
    put(game, (a1 << 2u) + items, 1u);
    return items;
}

// Clears entry a1 of the array at +8.
GT_FUNCTION(0x088AF310u, func_088AF310, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 base = word(game, a0 + 0x8u);
    put(game, (a1 << 2) + base, 0u);
    return base;
}

// func_088C50C4 with other constants:
GT_FUNCTION(0x088AF324u, func_088AF324, Word, (Game &game, u32 a0, u32 a1)) {
    return word(game, a0 + 0xCu) + (a1 << 6);
}

// Stores a byte in entry `index` (0x440 bytes each) of the table at +0x10.
GT_FUNCTION(0x088AF334u, func_088AF334, Void, (Game &game, u32 a0, u32 index, u32 a2)) {
    const u32 entry = (index << 6) + (index << 10) + word(game, a0 + 0x10u);
    put8(game, entry + 0x43Eu, static_cast<u8>(a2));
}

GT_FUNCTION(0x088AF350u, func_088AF350, Void, (Game &game, u32 self, u32 index)) {
    // Advances one particle's position (+0x0) and one more value (+0x20) by their rates times the step.
    const u32 flags = word(game, self + 0x8);
    if (flags == 0) return;
    const u32 entries = word(game, self + 0xC);
    if (entries == 0) return;
    const u32 active = word(game, (index << 2) + flags);
    if (active == 0) return;
    const u32 entry = entries + (index << 6);
    const float step = float_at(game, entry + 0x38);
    for (u32 axis = 0; axis < 3; ++axis) {
        const u32 value = entry + axis * 4;
        const float rate = float_at(game, value + 0xC);
        const float current = float_at(game, value);
        put_float(game, value, current + hot::psp_mul(step, rate));
    }
    const float rate = float_at(game, entry + 0x2C);
    const float current = float_at(game, entry + 0x20);
    put_float(game, entry + 0x20, current + hot::psp_mul(step, rate));
}

// func_088AF9F4(this): func_088AF3C8(this, i) for i = 0, 1, ... while it holds, when +0x8, +0xC and
// +0x14 are all set.
GT_FUNCTION(0x088AF9F4u, func_088AF9F4, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    for (const u32 offset : {0x8u, 0xCu, 0x14u}) {
        answer = word(game, self + offset); result = answer;
        if (answer == 0u) return result;
    }
    Frame frame(game, 0x10u);
    for (u32 i = 0u;; ++i) {
        answer_2 = func_088AF3C8(game, self, i); result = answer_2;
        if (answer_2 == 0u) break;
    }
    return result;
}

// func_088AFA88 with other constants:
GT_FUNCTION(0x088AFA54u, func_088AFA54, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2F18u);
    put8(game, self + 32u, 1u);
    for (u32 offset = 4u; offset <= 28u; offset += 4u) put(game, self + offset, 0u);
}

// func_088AFA88(this): vtable 0x08CC2F18, byte +0x20 = 1, the words +0x4..+0x1C cleared.
GT_FUNCTION(0x088AFA88u, func_088AFA88, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2F18u);
    put8(game, self + 32u, 1u);
    for (u32 offset = 4u; offset <= 28u; offset += 4u) put(game, self + offset, 0u);
}

GT_FUNCTION(0x088AFABCu, func_088AFABC, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC2F48u);
    return 0x08CC2F48u;
}

GT_FUNCTION(0x088AFACCu, func_088AFACC, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC2F48u);
    return 0x08CC2F48u;
}

// func_08929C64 with other constants:
GT_FUNCTION(0x088AFADCu, func_088AFADC, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC2EE8u);
    put(game, a0 + 4u, 0u);
    return 0x08CC2EE8u;
}

// func_088AFAF0 / func_088AFB14(this): base constructors, storing the vtable (and clearing +0x4).
GT_FUNCTION(0x088AFAF0u, func_088AFAF0, Void, (Game &game, u32 a0)) {
    constexpr u32 kVtable2EE8 = 0x08CC2EE8u;
    put(game, a0, kVtable2EE8);
    put(game, a0 + 0x4u, 0u);
}

GT_FUNCTION(0x088AFB04u, func_088AFB04, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC2158u);
    return 0x08CC2158u;
}

GT_FUNCTION(0x088AFB14u, func_088AFB14, Word, (Game &game, u32 a0)) {
    constexpr u32 kVtable2158 = 0x08CC2158u;
    put(game, a0, kVtable2158);
    return kVtable2158;
}

GT_FUNCTION(0x088AFB24u, func_088AFB24, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2158u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x088AFB34u, func_088AFB34, Void, (Game &)) {
}

} // namespace gt::game
