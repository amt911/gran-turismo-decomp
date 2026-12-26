// Structured rewrites of functions from 089041C8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0890.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Recursive segment test through a split tree of boxes: a0 tree, a1 context, a2 box, a3 / t0 segment ends, t1 node
// index, t2 depth left (leaves below 0, tested by 0x08903B30), t3 lane. Returns 1 as soon as a child reports a hit.
GT_FUNCTION(0x089041C8u, func_089041C8, Word,
            (Game &game, u32 tree, u32 context, u32 box, u32 start, u32 finish, u32 index, s32 level, u32 lane)) {
    Frame frame(game, 0x70u);
    const Saved saved(game.rt, game.ctx, frame,
                      {{30u, 0x50u}, {31u, 0x54u}, {21u, 0x4Cu}, {22u, 0x48u}, {20u, 0x44u}, {30u, 0x40u},
                       {19u, 0x3Cu}, {18u, 0x38u}, {17u, 0x34u}, {16u, 0x30u}});
    if (level < 0) {
        return func_08903B30(game, tree, context, start, finish, lane);
    }
    const u32 split_byte = u8_at(game, word(game, tree + 0x80u) + index);
    const u32 axis = split_byte >> 6;
    const float weight = (static_cast<float>(split_byte & 0x3Fu) + 0.5f) * 0.015625f;
    const u32 low = box + axis * 4u;
    const float low_value = float_at(game, low);
    const float high_value = float_at(game, low + 0xCu);
    const float start_value = float_at(game, start + axis * 4u);
    const float finish_value = float_at(game, finish + axis * 4u);
    const float cut = psp_mul(low_value, 1.0f - weight) + psp_mul(weight, high_value);
    const float to_start = start_value - cut;
    const float to_finish = finish_value - cut;

    const u32 child = frame.at(0xCu);
    const u32 child_low = child + axis * 4u;
    const u32 child_high = child_low + 0xCu;
    const u32 near_index = index + 1u;
    const u32 far_index = index + (1u << (static_cast<u32>(level) & 31u));
    const u32 child_level = static_cast<u32>(level - 1);
    const u32 child_lane = lane * 2u;
    const auto copy_box = [&] {
        for (u32 offset = 0u; offset < 0x18u; offset += 4u) put(game, child + offset, word(game, box + offset));
    };
    const auto descend = [&](u32 from, u32 to, u32 child_index, u32 next_lane) {
        return func_089041C8(game, tree, context, child, from, to, child_index, child_level, next_lane) != 0u;
    };

    bool hit;
    if (psp_mul(to_start, to_finish) < 0.0f) {
        // The segment crosses the cut: each half is tried in its own half of the box.
        const u32 middle = frame.at(0u);
        const float inverse = 1.0f / (finish_value - start_value);
        const float along = psp_mul(inverse, cut - start_value);
        const float rest = psp_mul(to_finish, inverse);
        const float finish_x = float_at(game, finish);
        const float finish_y = float_at(game, finish + 4u);
        const float finish_z = float_at(game, finish + 8u);
        const float start_z = float_at(game, start + 8u);
        const float start_x = float_at(game, start);
        const float start_y = float_at(game, start + 4u);
        copy_box();
        put_float(game, middle + 8u, psp_mul(rest, start_z) + psp_mul(along, finish_z));
        put_float(game, middle, psp_mul(rest, start_x) + psp_mul(along, finish_x));
        put_float(game, middle + 4u, psp_mul(rest, start_y) + psp_mul(along, finish_y));
        put_float(game, middle + axis * 4u, cut);
        if (to_start < 0.0f) {
            put_float(game, child_high, cut);
            hit = descend(start, middle, near_index, child_lane);
            if (!hit) {
                put_float(game, child_high, float_at(game, low + 0xCu));
                put_float(game, child_low, cut);
                hit = descend(middle, finish, far_index, child_lane + 1u);
            }
        } else {
            put_float(game, child_low, cut);
            hit = descend(start, middle, far_index, child_lane + 1u);
            if (!hit) {
                const float restored = float_at(game, low);
                put_float(game, child_high, cut);
                put_float(game, child_low, restored);
                hit = descend(middle, finish, near_index, child_lane);
            }
        }
    } else {
        // Both ends on one side: only that half.
        copy_box();
        if (to_start < 0.0f) {
            put_float(game, child_high, cut);
            hit = descend(start, finish, near_index, child_lane);
        } else {
            put_float(game, child_low, cut);
            hit = descend(start, finish, far_index, child_lane + 1u);
        }
    }
    return hit ? 1u : 0u;
}

// Binary search of the table (a0: count at +0, then 8-byte (value, key) entries) by the key f12, then linear
// interpolation between the two entries around it, returned in f0; v0 is the address of the upper entry.
GT_FUNCTION(0x08907874u, func_08907874, Float, (Game &game, u32 table, float key)) {
    const s32 count = s32_at(game, table);
    s32 nearest = -1;
    if (count > 0) {
        s32 low = 0;
        s32 high = count;
        do {
            const s32 middle = (high + low) >> 1;
            if (key < float_at(game, table + static_cast<u32>(middle) * 8u + 4u)) high = middle;
            else low = middle + 1;
        } while (low < high);
        nearest = low - 1;
    }
    if (!(nearest < count - 1)) nearest = count - 2;
    const u32 entry = table + static_cast<u32>(nearest) * 8u;
    const u32 next = entry + 8u;
    const float below = float_at(game, entry + 4u);
    const float first = float_at(game, entry + 8u);
    const float above = float_at(game, next + 4u);
    const float last = float_at(game, next + 8u);
    return first + psp_mul(last - first, key - below) / (above - below);
}

} // namespace gt::game
