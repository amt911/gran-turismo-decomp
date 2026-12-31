// Functions that share the helpers of this file.
#include "gt/types/0880.hpp"
#include "gt/types/08A0.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

inline float quiet_nan(float value) {
    return std::bit_cast<float>(std::bit_cast<u32>(value) | 0x00400000u);
}
inline float add_left(float left, float right) {
    if (std::isnan(left)) return quiet_nan(left);
    if (std::isnan(right)) return quiet_nan(right);
    return left + right;
}
inline float add_right(float left, float right) {
    if (std::isnan(right)) return quiet_nan(right);
    if (std::isnan(left)) return quiet_nan(left);
    return left + right;
}
inline float mul_left(float left, float right) {
    if ((std::isinf(left) && right == 0.0f) || (std::isinf(right) && left == 0.0f)) {
        return std::bit_cast<float>(0x7FC00000u);
    }
    if (std::isnan(left)) return quiet_nan(left);
    if (std::isnan(right)) return quiet_nan(right);
    return left * right;
}

} // namespace

// Lays out a grid of nodes behind object->+0xF4: mode selects which axis is the outer one, count sets the division and the
// two scales give the step lengths; places the corners and each unmarked node with set_bounds_2 / get_rectangle_by_mode.
GT_FUNCTION(0x08A01C8Cu, lay_out_nodes_in_grid, Void, (Game &game, Ptr<Object_08A01014> object, u32 mode, u32 count, float scale_first, float scale_second)) {
    GT_FRAME(0x60u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    GT_LOCAL(float, local_10, 0x10u);
    GT_LOCAL(float, local_14, 0x14u);
    const bool mode_set = (mode & 0xFFu) != 0u;
    bits(local_0) = 0u;
    bits(local_4) = 0u;
    const u32 produced = measure_largest_child_size(game, object, &local_0, &local_4);
    const s32 numerator = signed_of((produced + count) - 1u);
    const s32 per_axis = quotient(numerator, signed_of(count));
    // mode != 0: bound_s3 = count, bound_s2 = per_axis; mode == 0: the other way round.
    const u32 bound_s3 = mode_set ? count : static_cast<u32>(per_axis);
    const u32 bound_s2 = mode_set ? static_cast<u32>(per_axis) : count;
    const float first_word = local_0;
    const float second_word = local_4;
    const float doubled = add_left(scale_first, scale_first);
    const float along_s3 = mul_left(static_cast<float>(signed_of(bound_s3)), first_word);
    const float along_s2 = mul_left(static_cast<float>(signed_of(bound_s2)), second_word);
    const float tail_s3 = mul_left(static_cast<float>(signed_of(bound_s3 - 1u)), scale_second);
    const float tail_s2 = mul_left(scale_second, static_cast<float>(signed_of(bound_s2 - 1u)));
    const float corner_first = add_left(add_left(along_s3, doubled), tail_s3);
    const float corner_second = add_left(add_left(doubled, along_s2), tail_s2);
    local_8 = corner_first;
    local_C = corner_second;
    set_bounds_2(game, pointer_cast<Object_08808D54>(object), 0u, 0u, &local_8, &local_C);
    // f21 follows the first word, f20 the second (both start half a step past scale_first).
    float from_first = add_right(scale_first, mul_left(local_0, 0.5f));
    float from_second = add_right(scale_first, mul_left(local_4, 0.5f));
    Ptr<Object_08808D54> node = object->first_child;
    if (node == 0u) return;
    s32 step = 0;
    for (;;) {
        if ((node->state_flags & 0x1000u) == 0u) {
            get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(node), 0u, 0u, &local_8, &local_C);
            const float offset_second = mul_left(local_C, -0.5f);
            const float offset_first = mul_left(local_8, -0.5f);
            const float out_first = add_left(from_second, offset_second);
            const float out_second = add_right(from_first, offset_first);
            local_10 = out_first;
            local_14 = out_second;
            set_bounds_2(game, node, &local_14, &local_10, 0u, 0u);
            if (mode_set) {
                const float base = local_0;
                const float half_step = mul_left(base, 0.5f);
                const float increment = add_right(scale_second, base);
                step += 1;
                if (step < signed_of(bound_s3)) {
                    from_first = add_right(from_first, increment);
                } else {
                    from_first = add_left(scale_first, half_step);
                    step = 0;
                    from_second = add_right(from_second, add_right(scale_second, local_4));
                }
            } else {
                const float base = local_4;
                const float half_step = mul_left(base, 0.5f);
                const float increment = add_right(scale_second, base);
                step += 1;
                if (step < signed_of(bound_s2)) {
                    from_second = add_right(from_second, increment);
                } else {
                    from_second = add_left(scale_first, half_step);
                    step = 0;
                    from_first = add_right(from_first, add_right(scale_second, local_0));
                }
            }
        }
        const Ptr<Object_08808D54> next = func_08968A38(game, node);
        if (next == 0u) break;
        node = next;
    }
}

} // namespace gt::game
