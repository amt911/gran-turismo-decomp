// Structured rewrites of functions from 088F381C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0890.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0890.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088F381C_r2058 {

using namespace gt::game::structured;

} // namespace st_088F381C_r2058
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088F381C_r2058;

// Binary search over the 0x28-byte entries of the table at word(self + 0x58) (keys at +0x24 relative to the first key,
// f12 the key shifted by +0x14 when negative): returns the last index whose key is below f12, or 0 when fewer than two.
GT_FUNCTION(0x08900F94u, find_key_index_before, Word, (Game &game, Ptr<Object_08900DE8> self, float x)) {
    const Ptr<Object_08900F94_table> table = self->table;
    const float first_key = table->first_key;
    x -= first_key;
    const bool wrapped = x < 0.0f;
    const s32 count = signed_of(self->row_count);
    if (wrapped) x += self->wrap_period;
    if (count < 2) {
        return 0u;
    }
    s32 high = count;
    s32 low = 1;
    do {
        // The sum wraps as `addu` does.
        const s32 mid = signed_of(static_cast<u32>(high) + static_cast<u32>(low)) / 2;
        float key = table[mid].first_key - first_key;
        if (key < 0.0f) key += self->wrap_period;
        if (key < x) {
            low = signed_of(static_cast<u32>(mid) + 1u);
        } else {
            high = mid;
        }
    } while (low < high);
    return static_cast<u32>(low) - 1u;
}

// Adds a1 to the byte-swapped word at object + 4 and stores the byte-swapped sum back; tail-calls 0890815C(sum, a1) with
// the object left in v0.
GT_FUNCTION(0x08907634u, add_offset_and_relocate, Void, (Game &game, Ptr<Object_08907634> object, u32 amount)) {
    const Ptr<Object_0890815C> sum = __builtin_bswap32(object->offset) + amount;
    object->offset = __builtin_bswap32(sum);
    relocate_resource(game, sum);
}

// Walks the node list at path+0x98 of a path object (a1) with a stack of 24-byte records in the frame, starting from
// the two parameters 0x08908260 writes at sp+0 and sp+4 (path+0x20, the control array a2). Each leaf asks 0x0890835C;
// an accepted one stores its offset at out+0x34 (a0) and returns 1; 0 when the list is exhausted.
GT_FUNCTION(0x08908A14u, intersect_ray_with_tree_2, Word, (Game &game, Ptr<Object_088D2D10_1> out, Ptr<Object_08900DE8> path, Ptr<float> control)) {
    GT_FRAME(0x4F0u);
    GT_LOCAL(float, local_4, 4u);
    const Saved saved(game.rt, game.ctx, frame,
                      {{21u, 0x4D4u}, {22u, 0x4D8u}, {20u, 0x4D0u}, {31u, 0x4DCu}, {19u, 0x4CCu}, {18u, 0x4C8u},
                       {17u, 0x4C4u}, {16u, 0x4C0u}});
    const u32 answer = intersect_ray_with_box(game, address_of(path->bounds), control, frame.at(0u), &local_4);
    if (answer == 0u) {
        return 0u;
    }
    // Record `which`: +8 the node to resume at, +0xC the parent level, +0x10 the parameter, +0x14..+0x1C the three
    // stencil values.
    const auto record = [&](u32 which) { return frame.at(0u) + which * 24u; };
    const auto stencil_value = [&](u32 which, u32 index) { return float_at(game, record(which) + 0x14u + index * 4u); };

    const float first = float_at(game, frame.at(0u));
    Ptr<Object_08908A14_far_node> node = path->far_nodes;
    // Level 0: the control values advanced by the first parameter (or just the values when it is negative).
    const bool advance = 0.0f <= first;
    const float value0 = *control;
    const float value1 = control[1u];
    const float value2 = control[2u];
    const float weight0 = control[3u];
    const float weight1 = control[4u];
    const float weight2 = control[5u];
    if (advance) {
        put_float(game, record(0u) + 0x10u, first);
        put_float(game, record(0u) + 0x14u, value0 + psp_mul(first, weight0));
        put_float(game, record(0u) + 0x18u, value1 + psp_mul(first, weight1));
        put_float(game, record(0u) + 0x1Cu, value2 + psp_mul(first, weight2));
    } else {
        put_float(game, record(0u) + 0x10u, 0.0f);
        put_float(game, record(0u) + 0x14u, value0);
        put_float(game, record(0u) + 0x18u, value1);
        put_float(game, record(0u) + 0x1Cu, value2);
    }
    // Level 1: the values advanced by the second parameter.
    const float second = local_4;
    put(game, record(1u) + 8u, 0u);
    put_float(game, record(1u) + 0x10u, second);
    put_float(game, record(1u) + 0x14u, value0 + psp_mul(second, weight0));
    put_float(game, record(1u) + 0x18u, value1 + psp_mul(second, weight1));
    put_float(game, record(1u) + 0x1Cu, value2 + psp_mul(second, weight2));
    if (node == 0u) {
        return 0u;
    }
    u32 parent = 0u;
    u32 level = 1u;
    for (;;) {
        const u32 flags = node->flags;
        const u32 count = flags & 3u;
        if (count == 0u) {
            (void)(record(parent));
            const u32 answer_2 = intersect_segment_with_triangles(game, address_of(out->x), path, control, address_of(node->f8), flags >> 2, float_at(game, record(parent) + 0x10u), float_at(game, record(level) + 0x10u));
            if (answer_2 != 0u) {
                out->f34 = node - path;
                return 1u;
            }
            node = 0u;
        } else {
            const u32 index = count - 1u;
            const float node_value = node->f4;
            const float difference = node_value - stencil_value(parent, index);
            const u32 far_link = flags >> 3;
            const Ptr<Object_08908A14_far_node> inner = (flags & 4u) != 0u ? node + 8u : 0u;
            const Ptr<Object_08908A14_far_node> far_node = far_link != 0u ? node + far_link : 0u;
            bool push = false;
            Ptr<Object_08908A14_far_node> resume = 0u;
            Ptr<Object_08908A14_far_node> next = 0u;
            if (0.0f <= difference) {
                if (stencil_value(level, index) <= node_value) {
                    node = inner;
                } else if (difference == 0.0f) {
                    node = far_node;
                } else {
                    // Past this level's span: resume at the far link, follow the +8 link.
                    push = true;
                    resume = far_node;
                    next = inner;
                }
            } else if (node_value < stencil_value(level, index)) {
                node = far_node;
            } else {
                // Before this level's span: resume at the +8 link, follow the far link.
                push = true;
                resume = inner;
                next = far_node;
            }
            if (push) {
                // Push a new level (skipping the one the parent uses): re-centre the stencil on the node's value.
                const float inverse_span = 1.0f / control[index + 3u];
                const float delta = node_value - control[index];
                const u32 previous_index = count < 3u ? count : count - 3u;
                const u32 following_index = count + 1u < 3u ? count + 1u : count - 2u;
                const float previous_value =
                    control[previous_index] +
                    psp_mul(inverse_span, psp_mul(delta, control[previous_index + 3u]));
                const float following_value =
                    control[following_index] +
                    psp_mul(inverse_span, psp_mul(delta, control[following_index + 3u]));
                const u32 new_level = parent == level + 1u ? level + 2u : level + 1u;
                const Ptr<Object_08908A14_target> target = record(new_level);
                target->node_values[index] = node_value;
                target->node_values[previous_index] = previous_value;
                target->level = level;
                target->resume = resume;
                target->node_values[following_index] = following_value;
                target->normalized_delta = psp_mul(inverse_span, delta);
                level = new_level;
                node = next;
            }
        }
        if (node == 0u) {
            // Back to the level below.
            const Ptr<Object_08908A14_top> top = record(level);
            node = top->node;
            parent = level;
            level = top->level;
            if (node == 0u) {
                return 0u;
            }
        }
    }
}

} // namespace gt::game

