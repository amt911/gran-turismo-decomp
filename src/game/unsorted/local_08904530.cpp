// Functions that share the helpers of this file.
#include "gt/functions/0890.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

u32 call_keeping_results(Game &game, u32 target, std::initializer_list<u32> arguments) {
    const u32 result = call_address(game, target, arguments, std::initializer_list<float>{}).v0;
    return result;
}

} // namespace

// Walks a tree of axis splits along a segment (origin + t * direction, t in [tmin, tmax]) with an explicit stack of
// 0x2C-byte entries at sp+0x38: tmin, tmax, node, leaf index, level, 6-float box (3 lows, 3 highs). v0 = 1 as soon as
// a leaf's callee answers non-zero, else 0.
GT_FUNCTION(0x08904530u, func_08904530, Word, (Game &game, u32 self, u32 user, u32 box, u32 ray)) {
    Frame frame(game, 0x600u);
    const u32 sp = frame.at(0u);

    if (call_keeping_results(game, 0x08908260u, {box, ray, sp, sp + 4u}) == 0u) {
        return 0u;
    }
    float start = float_at(game, sp);
    const u32 levels = static_cast<u32>(u16_at(game, self + 0x4Cu)) - 1u;
    if (start < 0.0f) start = 0.0f;
    const u32 bound5 = word(game, box + 0x14u);
    const u32 bound1 = word(game, box + 0x4u);
    const u32 bound2 = word(game, box + 0x8u);
    const u32 bound3 = word(game, box + 0xCu);
    const u32 bound4 = word(game, box + 0x10u);
    const u32 bound0 = word(game, box);
    put_float(game, sp + 0x38u, start);
    const u32 end = word(game, sp + 4u);
    put(game, sp + 0x48u, levels);
    put(game, sp + 0x3Cu, end);
    put(game, sp + 0x4Cu, bound0);
    put(game, sp + 0x50u, bound1);
    put(game, sp + 0x54u, bound2);
    put(game, sp + 0x58u, bound3);
    put(game, sp + 0x5Cu, bound4);
    put(game, sp + 0x60u, bound5);
    put(game, sp + 0x40u, 0u);
    put(game, sp + 0x44u, 0u);

    s32 depth = 1;
    do {
        --depth;
        u32 top = static_cast<u32>(depth) * 0x2Cu;
        const u32 popped = sp + top;
        const float tmin = float_at(game, popped + 0x38u);
        put_float(game, sp, tmin);
        float tmax = float_at(game, popped + 0x3Cu);
        put_float(game, sp + 4u, tmax);
        u32 node = word(game, popped + 0x40u);
        s32 level = static_cast<s32>(word(game, popped + 0x48u));
        u32 leaf = word(game, popped + 0x44u);
        const u32 high2 = word(game, popped + 0x60u);
        const u32 low0 = word(game, popped + 0x4Cu);
        const u32 low1 = word(game, popped + 0x50u);
        const u32 low2 = word(game, popped + 0x54u);
        const u32 high0 = word(game, popped + 0x58u);
        const u32 high1 = word(game, popped + 0x5Cu);
        put(game, sp + 0x20u, low0);
        put(game, sp + 0x24u, low1);
        put(game, sp + 0x28u, low2);
        put(game, sp + 0x2Cu, high0);
        put(game, sp + 0x30u, high1);
        put(game, sp + 0x34u, high2);

        while (level >= 0) {
            const u32 packed = u8_at(game, word(game, self + 0x80u) + node);
            const float steps = static_cast<float>(static_cast<s32>(packed & 0x3Fu));
            const u32 axis = (packed >> 6) << 2;
            const float high = float_at(game, sp + axis + 0x2Cu);
            float fraction = steps + 0.5f;
            const float low = float_at(game, sp + axis + 0x20u);
            fraction = hot::psp_mul(fraction, 0.015625f);
            const float origin = float_at(game, ray + axis);
            float rest = 1.0f - fraction;
            const float upper_part = hot::psp_mul(fraction, high);
            rest = hot::psp_mul(rest, low);
            const float split = rest + upper_part;
            const float distance = split - origin;
            const float direction = float_at(game, ray + axis + 0xCu);

            const u32 span = 1u << (static_cast<u32>(level) & 31u);
            const u32 next_level = static_cast<u32>(level) - 1u;
            const u32 twice = leaf << 1;
            u32 near_node, far_node, near_leaf, far_leaf;
            bool descending;
            if (0.0f < distance) {
                near_node = node + 1u;
                far_node = node + span;
                near_leaf = twice;
                far_leaf = twice + 1u;
                descending = false;
            } else {
                near_node = span + node;
                far_node = node + 1u;
                near_leaf = twice + 1u;
                far_leaf = twice;
                descending = true;
            }

            float t;
            if (direction != 0.0f) {
                t = distance / direction;
            } else {
                t = distance < 0.0f ? std::bit_cast<float>(0xFF7FFFFFu) : std::bit_cast<float>(0x7F7FFFFFu);
            }

            if (tmax < t || t < 0.0f) {
                // Only the near side is crossed.
                put_float(game, sp + axis + (descending ? 0x20u : 0x2Cu), split);
                node = near_node;
                leaf = near_leaf;
            } else if (t < tmin) {
                // Only the far side is crossed.
                put_float(game, sp + axis + (descending ? 0x2Cu : 0x20u), split);
                node = far_node;
                leaf = far_leaf;
            } else {
                // Both: push the far side, continue with the near one.
                const u32 entry = sp + top;
                const u32 saved_box = sp + top + 0x4Cu;
                put_float(game, entry + 0x3Cu, tmax);
                put_float(game, entry + 0x38u, t);
                put(game, entry + 0x40u, far_node);
                put(game, entry + 0x44u, far_leaf);
                put(game, entry + 0x48u, next_level);
                const u32 first = word(game, sp + 0x20u);
                const u32 fourth = word(game, sp + 0x2Cu);
                put(game, saved_box, first);
                put(game, saved_box + 0xCu, fourth);
                const u32 second = word(game, sp + 0x24u);
                const u32 fifth = word(game, sp + 0x30u);
                put(game, saved_box + 0x4u, second);
                put(game, saved_box + 0x10u, fifth);
                const u32 third = word(game, sp + 0x28u);
                const u32 sixth = word(game, sp + 0x34u);
                put(game, saved_box + 0x8u, third);
                put(game, saved_box + 0x14u, sixth);
                if (descending) {
                    put_float(game, sp + axis + 0x20u, split);
                    put_float(game, axis + saved_box + 0xCu, split);
                } else {
                    put_float(game, sp + axis + 0x2Cu, split);
                    put_float(game, axis + saved_box, split);
                }
                tmax = t;
                ++depth;
                top += 0x2Cu;
                put_float(game, sp + 4u, t);
                node = near_node;
                leaf = near_leaf;
            }
            level = static_cast<s32>(next_level);
        }

        const float dx = float_at(game, ray + 0xCu);
        const float dy = float_at(game, ray + 0x10u);
        const float dz = float_at(game, ray + 0x14u);
        float exit_x = hot::psp_mul(dx, tmax);
        float exit_y = hot::psp_mul(tmax, dy);
        float entry_x = hot::psp_mul(tmin, dx);
        float exit_z = hot::psp_mul(tmax, dz);
        float entry_y = hot::psp_mul(tmin, dy);
        float entry_z = hot::psp_mul(tmin, dz);
        const float ox = float_at(game, ray);
        const float oy = float_at(game, ray + 4u);
        const float oz = float_at(game, ray + 8u);
        exit_x = ox + exit_x;
        exit_y = oy + exit_y;
        exit_z = oz + exit_z;
        entry_x = ox + entry_x;
        entry_y = oy + entry_y;
        entry_z = oz + entry_z;
        put_float(game, sp + 0x8u, entry_x);
        put_float(game, sp + 0x14u, exit_x);
        put_float(game, sp + 0xCu, entry_y);
        put_float(game, sp + 0x18u, exit_y);
        put_float(game, sp + 0x10u, entry_z);
        put_float(game, sp + 0x1Cu, exit_z);
        if (call_keeping_results(game, 0x08903B30u, {self, user, sp + 0x8u, sp + 0x14u, leaf}) != 0u) {
            return 1u;
        }
    } while (depth > 0);
    return 0u;
}

} // namespace gt::game
