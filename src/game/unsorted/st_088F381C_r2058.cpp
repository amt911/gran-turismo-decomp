// Structured rewrites of functions from 088F381C on, in address order (each was a register-style body before; same address, same behaviour).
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
GT_FUNCTION(0x08900F94u, func_08900F94, Word, (Game &game, u32 self, float x)) {
    const u32 table = word(game, self + 0x58u);
    const float first_key = float_at(game, table + 0x24u);
    x -= first_key;
    const bool wrapped = x < 0.0f;
    const s32 count = s32_at(game, self + 0x54u);
    if (wrapped) x += float_at(game, self + 0x14u);
    if (count < 2) {
        return 0u;
    }
    s32 high = count;
    s32 low = 1;
    do {
        // The sum wraps as `addu` does.
        const s32 mid = signed_of(static_cast<u32>(high) + static_cast<u32>(low)) / 2;
        float key = float_at(game, table + 40u * static_cast<u32>(mid) + 0x24u) - first_key;
        if (key < 0.0f) key += float_at(game, self + 0x14u);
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
GT_FUNCTION(0x08907634u, func_08907634, Void, (Game &game, u32 object, u32 amount)) {
    const u32 sum = __builtin_bswap32(word(game, object + 4u)) + amount;
    put(game, object + 4u, __builtin_bswap32(sum));
    func_0890815C(game, sum);
}

// Walks the node list at path+0x98 of a path object (a1) with a stack of 24-byte records in the frame, starting from
// the two parameters 0x08908260 writes at sp+0 and sp+4 (path+0x20, the control array a2). Each leaf asks 0x0890835C;
// an accepted one stores its offset at out+0x34 (a0) and returns 1; 0 when the list is exhausted.
GT_FUNCTION(0x08908A14u, func_08908A14, Word, (Game &game, u32 out, u32 path, u32 control)) {
    Frame frame(game, 0x4F0u);
    const Saved saved(game.rt, game.ctx, frame,
                      {{21u, 0x4D4u}, {22u, 0x4D8u}, {20u, 0x4D0u}, {31u, 0x4DCu}, {19u, 0x4CCu}, {18u, 0x4C8u},
                       {17u, 0x4C4u}, {16u, 0x4C0u}});
    const u32 answer = func_08908260(game, path + 0x20u, control, frame.at(0u), frame.at(4u));
    if (answer == 0u) {
        return 0u;
    }
    // Record `which`: +8 the node to resume at, +0xC the parent level, +0x10 the parameter, +0x14..+0x1C the three
    // stencil values.
    const auto record = [&](u32 which) { return frame.at(0u) + which * 24u; };
    const auto stencil_value = [&](u32 which, u32 index) { return float_at(game, record(which) + 0x14u + index * 4u); };

    const float first = float_at(game, frame.at(0u));
    u32 node = word(game, path + 0x98u);
    // Level 0: the control values advanced by the first parameter (or just the values when it is negative).
    const bool advance = 0.0f <= first;
    const float value0 = float_at(game, control);
    const float value1 = float_at(game, control + 4u);
    const float value2 = float_at(game, control + 8u);
    const float weight0 = float_at(game, control + 0xCu);
    const float weight1 = float_at(game, control + 0x10u);
    const float weight2 = float_at(game, control + 0x14u);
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
    const float second = float_at(game, frame.at(4u));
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
        const u32 flags = word(game, node);
        const u32 count = flags & 3u;
        if (count == 0u) {
            (void)(record(parent));
            const u32 answer_2 = func_0890835C(game, out, path, control, node + 8u, flags >> 2, float_at(game, record(parent) + 0x10u), float_at(game, record(level) + 0x10u));
            if (answer_2 != 0u) {
                put(game, out + 0x34u, node - path);
                return 1u;
            }
            node = 0u;
        } else {
            const u32 index = count - 1u;
            const float node_value = float_at(game, node + 4u);
            const float difference = node_value - stencil_value(parent, index);
            const u32 far_link = flags >> 3;
            const u32 inner = (flags & 4u) != 0u ? node + 8u : 0u;
            const u32 far_node = far_link != 0u ? node + far_link : 0u;
            bool push = false;
            u32 resume = 0u;
            u32 next = 0u;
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
                const float inverse_span = 1.0f / float_at(game, control + 0xCu + index * 4u);
                const float delta = node_value - float_at(game, control + index * 4u);
                const u32 previous_index = count < 3u ? count : count - 3u;
                const u32 following_index = count + 1u < 3u ? count + 1u : count - 2u;
                const float previous_value =
                    float_at(game, control + previous_index * 4u) +
                    psp_mul(inverse_span, psp_mul(delta, float_at(game, control + 0xCu + previous_index * 4u)));
                const float following_value =
                    float_at(game, control + following_index * 4u) +
                    psp_mul(inverse_span, psp_mul(delta, float_at(game, control + 0xCu + following_index * 4u)));
                const u32 new_level = parent == level + 1u ? level + 2u : level + 1u;
                const u32 target = record(new_level);
                put_float(game, target + 0x14u + index * 4u, node_value);
                put_float(game, target + 0x14u + previous_index * 4u, previous_value);
                put(game, target + 0xCu, level);
                put(game, target + 8u, resume);
                put_float(game, target + 0x14u + following_index * 4u, following_value);
                put_float(game, target + 0x10u, psp_mul(inverse_span, delta));
                level = new_level;
                node = next;
            }
        }
        if (node == 0u) {
            // Back to the level below.
            const u32 top = record(level);
            node = word(game, top + 8u);
            parent = level;
            level = word(game, top + 0xCu);
            if (node == 0u) {
                return 0u;
            }
        }
    }
}

} // namespace gt::game

