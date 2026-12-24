// Structured rewrites of functions from 089041C8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089041C8 {

using namespace gt::game::structured;

// Recursive segment test through a split tree of boxes: a0 tree, a1 context, a2 box, a3 / t0 segment ends, t1 node
// index, t2 depth left (leaves below 0, tested by 0x08903B30), t3 lane. Returns 1 as soon as a child reports a hit.
void func_089041C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 tree = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    const u32 box = argument(ctx, 2);
    const u32 start = argument(ctx, 3);
    const u32 finish = argument(ctx, 4);
    const u32 index = argument(ctx, 5);
    const s32 level = signed_of(argument(ctx, 6));
    const u32 lane = argument(ctx, 7);
    GuestFrame frame(ctx, 0x70u);
    const Saved saved(rt, ctx, frame,
                      {{30u, 0x50u}, {31u, 0x54u}, {21u, 0x4Cu}, {22u, 0x48u}, {20u, 0x44u}, {30u, 0x40u},
                       {19u, 0x3Cu}, {18u, 0x38u}, {17u, 0x34u}, {16u, 0x30u}});
    if (level < 0) {
        call(rt, ctx, 0x08903B30u, {tree, context, start, finish, lane, index, static_cast<u32>(level), lane});
        return;
    }
    const u32 split_byte = u8_at(rt, word(rt, tree + 0x80u) + index);
    const u32 axis = split_byte >> 6;
    const float weight = (static_cast<float>(split_byte & 0x3Fu) + 0.5f) * 0.015625f;
    const u32 low = box + axis * 4u;
    const float low_value = float_at(rt, low);
    const float high_value = float_at(rt, low + 0xCu);
    const float start_value = float_at(rt, start + axis * 4u);
    const float finish_value = float_at(rt, finish + axis * 4u);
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
        for (u32 offset = 0u; offset < 0x18u; offset += 4u) put(rt, child + offset, word(rt, box + offset));
    };
    const auto descend = [&](u32 from, u32 to, u32 child_index, u32 next_lane) {
        return call(rt, ctx, 0x089041C8u, {tree, context, child, from, to, child_index, child_level, next_lane}) != 0u;
    };

    bool hit;
    if (psp_mul(to_start, to_finish) < 0.0f) {
        // The segment crosses the cut: each half is tried in its own half of the box.
        const u32 middle = frame.at(0u);
        const float inverse = 1.0f / (finish_value - start_value);
        const float along = psp_mul(inverse, cut - start_value);
        const float rest = psp_mul(to_finish, inverse);
        const float finish_x = float_at(rt, finish);
        const float finish_y = float_at(rt, finish + 4u);
        const float finish_z = float_at(rt, finish + 8u);
        const float start_z = float_at(rt, start + 8u);
        const float start_x = float_at(rt, start);
        const float start_y = float_at(rt, start + 4u);
        copy_box();
        put_float(rt, middle + 8u, psp_mul(rest, start_z) + psp_mul(along, finish_z));
        put_float(rt, middle, psp_mul(rest, start_x) + psp_mul(along, finish_x));
        put_float(rt, middle + 4u, psp_mul(rest, start_y) + psp_mul(along, finish_y));
        put_float(rt, middle + axis * 4u, cut);
        if (to_start < 0.0f) {
            put_float(rt, child_high, cut);
            hit = descend(start, middle, near_index, child_lane);
            if (!hit) {
                put_float(rt, child_high, float_at(rt, low + 0xCu));
                put_float(rt, child_low, cut);
                hit = descend(middle, finish, far_index, child_lane + 1u);
            }
        } else {
            put_float(rt, child_low, cut);
            hit = descend(start, middle, far_index, child_lane + 1u);
            if (!hit) {
                const float restored = float_at(rt, low);
                put_float(rt, child_high, cut);
                put_float(rt, child_low, restored);
                hit = descend(middle, finish, near_index, child_lane);
            }
        }
    } else {
        // Both ends on one side: only that half.
        copy_box();
        if (to_start < 0.0f) {
            put_float(rt, child_high, cut);
            hit = descend(start, finish, near_index, child_lane);
        } else {
            put_float(rt, child_low, cut);
            hit = descend(start, finish, far_index, child_lane + 1u);
        }
    }
    give(ctx, hit ? 1u : 0u);
}

// Adds a1 to the byte-swapped word at object + 4 and stores the byte-swapped sum back; tail-calls 0890815C(object, sum).
void func_08907634(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 sum = __builtin_bswap32(word(rt, object + 4u)) + argument(ctx, 1);
    put(rt, object + 4u, __builtin_bswap32(sum));
    give(ctx, object);
    tail_call(ctx, 0x0890815Cu, {object, __builtin_bswap32(sum)});
}

// Binary search of the table (a0: count at +0, then 8-byte (value, key) entries) by the key f12, then linear
// interpolation between the two entries around it, returned in f0; v0 is the address of the upper entry.
void func_08907874(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const float key = float_argument(ctx, 0);
    const s32 count = s32_at(rt, table);
    s32 nearest = -1;
    if (count > 0) {
        s32 low = 0;
        s32 high = count;
        do {
            const s32 middle = (high + low) >> 1;
            if (key < float_at(rt, table + static_cast<u32>(middle) * 8u + 4u)) high = middle;
            else low = middle + 1;
        } while (low < high);
        nearest = low - 1;
    }
    if (!(nearest < count - 1)) nearest = count - 2;
    const u32 entry = table + static_cast<u32>(nearest) * 8u;
    const u32 next = entry + 8u;
    const float below = float_at(rt, entry + 4u);
    const float first = float_at(rt, entry + 8u);
    const float above = float_at(rt, next + 4u);
    const float last = float_at(rt, next + 8u);
    give(ctx, next);
    give_float(ctx, first + psp_mul(last - first, key - below) / (above - below));
}

// Walks the node list at path+0x98 of a path object (a1) with a stack of 24-byte records in the frame, starting from
// the two parameters 0x08908260 writes at sp+0 and sp+4 (path+0x20, the control array a2). Each node (flags at +0, value
// at +4) picks a stencil slot from its low two bits and is tested against the current level's span; an accepted leaf
// asks 0x0890835C, stores its offset at out+0x34 and returns 1; 0 when the list is exhausted.
void func_08908A14(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 path = argument(ctx, 1);
    const u32 control = argument(ctx, 2);
    GuestFrame frame(ctx, 0x4F0u);
    const Saved saved(rt, ctx, frame,
                      {{21u, 0x4D4u}, {22u, 0x4D8u}, {20u, 0x4D0u}, {31u, 0x4DCu}, {19u, 0x4CCu}, {18u, 0x4C8u},
                       {17u, 0x4C4u}, {16u, 0x4C0u}});
    call(rt, ctx, 0x08908260u, {path + 0x20u, control, frame.at(0u), frame.at(4u)});
    if (given(ctx) == 0u) {
        give(ctx, 0u);
        return;
    }
    const float value0 = float_at(rt, control);
    const float value1 = float_at(rt, control + 4u);
    const float value2 = float_at(rt, control + 8u);
    const float weight0 = float_at(rt, control + 0xCu);
    const float weight1 = float_at(rt, control + 0x10u);
    const float weight2 = float_at(rt, control + 0x14u);
    const float first = float_at(rt, frame.at(0u));
    const float second = float_at(rt, frame.at(4u));
    // Level 0: the control values advanced by the first parameter (or just the values when it is negative).
    if (0.0f <= first) {
        put_float(rt, frame.at(0x10u), first);
        put_float(rt, frame.at(0x14u), value0 + first * weight0);
        put_float(rt, frame.at(0x18u), value1 + first * weight1);
        put_float(rt, frame.at(0x1Cu), value2 + first * weight2);
    } else {
        put_float(rt, frame.at(0x10u), 0.0f);
        put_float(rt, frame.at(0x14u), value0);
        put_float(rt, frame.at(0x18u), value1);
        put_float(rt, frame.at(0x1Cu), value2);
    }
    // Level 1: the values advanced by the second parameter.
    put(rt, frame.at(0x20u), 0u);
    put_float(rt, frame.at(0x28u), second);
    put_float(rt, frame.at(0x2Cu), value0 + second * weight0);
    put_float(rt, frame.at(0x30u), value1 + second * weight1);
    put_float(rt, frame.at(0x34u), value2 + second * weight2);
    u32 node = word(rt, path + 0x98u);
    if (node == 0u) {
        give(ctx, 0u);
        return;
    }
    const float unit = float_of(0x3F800000u);
    u32 parent = 0u;
    u32 level = 1u;
    // Record `level`: +0 the node to resume at, +4 the parent level, +8 the step, +0xC the inverse span, +0x10..+0x14 the
    // three stencil values.
    const auto record = [&](u32 which) { return frame.at(8u) + which * 24u; };
    const auto stencil_value = [&](u32 which, u32 index) { return float_at(rt, record(which) + 0x14u + index * 4u); };
    for (;;) {
        const u32 flags = word(rt, node);
        const u32 count = flags & 3u;
        const u32 index = count - 1u;
        if (count == 0u) {
            call(rt, ctx, 0x0890835Cu, {out, path, control, node + 8u, flags >> 2},
                 {float_at(rt, record(parent) + 0x10u), float_at(rt, record(level) + 0x10u)});
            if (given(ctx) != 0u) {
                put(rt, out + 0x34u, node - path);
                give(ctx, 1u);
                return;
            }
            node = word(rt, record(level));
            parent = level;
            level = word(rt, record(level) + 4u);
            if (node == 0u) {
                give(ctx, 0u);
                return;
            }
            continue;
        }
        const float node_value = float_at(rt, node + 4u);
        const float difference = node_value - stencil_value(parent, index);
        const u32 far_link = flags >> 3;
        u32 resume;
        u32 next;
        if (0.0f <= difference) {
            if (stencil_value(level, index) <= node_value) {
                if ((flags & 4u) == 0u) {
                    node = word(rt, record(level));
                    parent = level;
                    level = word(rt, record(level) + 4u);
                    if (node == 0u) {
                        give(ctx, 0u);
                        return;
                    }
                    continue;
                }
                node += 8u;
                continue;
            }
            if (difference == 0.0f) {
                if (far_link == 0u) {
                    node = word(rt, record(level));
                    parent = level;
                    level = word(rt, record(level) + 4u);
                    if (node == 0u) {
                        give(ctx, 0u);
                        return;
                    }
                    continue;
                }
                node += far_link;
                continue;
            }
            // Past this level's span: resume at the far link, follow the +8 link.
            resume = far_link != 0u ? node + far_link : 0u;
            next = (flags & 4u) != 0u ? node + 8u : 0u;
        } else {
            if (node_value < stencil_value(level, index)) {
                if (far_link == 0u) {
                    node = word(rt, record(level));
                    parent = level;
                    level = word(rt, record(level) + 4u);
                    if (node == 0u) {
                        give(ctx, 0u);
                        return;
                    }
                    continue;
                }
                node += far_link;
                continue;
            }
            // Before this level's span: resume at the +8 link, follow the far link.
            resume = (flags & 4u) != 0u ? node + 8u : 0u;
            next = far_link != 0u ? node + far_link : 0u;
        }
        // Push the node as a new level (skipping the level the parent just used): re-centre the stencil on its value.
        const float span = float_at(rt, control + 0xCu + index * 4u);
        const float delta = node_value - float_at(rt, control + index * 4u);
        const u32 previous_index = count < 3u ? count : count - 3u;
        const u32 following_index = (count + 1u) < 3u ? count + 1u : count - 2u;
        const float previous_value =
            float_at(rt, control + previous_index * 4u) + delta * float_at(rt, control + 0xCu + previous_index * 4u);
        const float following_value =
            float_at(rt, control + following_index * 4u) + delta * float_at(rt, control + 0xCu + following_index * 4u);
        const u32 new_level = parent == level + 1u ? level + 2u : level + 1u;
        const u32 target = record(new_level);
        put(rt, target + 0xCu, level);
        put(rt, target + 8u, resume);
        put_float(rt, target + 0x10u, (unit / span) * delta);
        put_float(rt, target + 0x14u + index * 4u, node_value);
        put_float(rt, target + 0x14u + previous_index * 4u, previous_value);
        put_float(rt, target + 0x14u + following_index * 4u, following_value);
        level = new_level;
        node = next;
        if (node == 0u) {
            node = word(rt, record(level));
            parent = level;
            level = word(rt, record(level) + 4u);
            if (node == 0u) {
                give(ctx, 0u);
                return;
            }
        }
    }
}

} // namespace st_089041C8
} // namespace gt::game

GT_DECOMP(0x089041C8u, gt::game::st_089041C8::func_089041C8, gt::ReturnKind::Word);
GT_DECOMP(0x08907634u, gt::game::st_089041C8::func_08907634, gt::ReturnKind::Word);
GT_DECOMP(0x08907874u, gt::game::st_089041C8::func_08907874, gt::ReturnKind::Float);
GT_DECOMP(0x08908A14u, gt::game::st_089041C8::func_08908A14, gt::ReturnKind::Word);
