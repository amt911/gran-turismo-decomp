// Structured rewrites of functions from 08902C00 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08902C00 {

using namespace gt::game::structured;

// Asks 0x08905594 which of two quad edges (from `second` / `third`) is hit and writes (distance along it, wrapped
// position or -1) to `output`, or (0, -1) on a miss. a0 = output, a1 = object, a2 = input, a3 / t0 = point rows.
void func_08902C00(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 first = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    const u32 third = argument(ctx, 4);
    GuestFrame frame(ctx, 0xB0u);
    const u32 record = frame.at(0x48u);

    const u32 first_hit = call(rt, ctx, 0x08905594u, {record, first, second, third, second + 0xCu, third + 0xCu});
    if (first_hit == 0u) {
        if (call(rt, ctx, 0x08905594u, {record, first, second + 0xCu, third + 0xCu, second + 0x18u, third + 0x18u}) == 0u) {
            put_float(rt, output, 0.0f);
            put_float(rt, output + 4u, -1.0f);
            give(ctx, output);
            return;
        }
    }
    float wrapped = -1.0f;
    if (std::fabs(float_at(rt, record + 8u)) < float_of(0x7F7FFFFFu)) {
        const float limit = float_at(rt, second + 0x24u);
        float end = float_at(rt, third + 0x24u);
        const float span = float_at(rt, object + 0x14u);
        if (end < limit) end += span;
        wrapped = limit + psp_mul(end - limit, float_at(rt, record));
        if (span < wrapped) wrapped -= span;
    }

    // The edge that was hit starts at point 0 or point 1 of each row.
    const u32 step = first_hit != 0u ? 0u : 0xCu;
    const u32 work = first_hit != 0u ? 0x24u : 0u;
    const u32 across = frame.at(work);
    const u32 mid = frame.at(work + 0xCu);
    const u32 reach = frame.at(work + 0x18u);
    const u32 along = frame.at(0x54u);
    const u32 measure = frame.at(0x60u);
    const u32 row_a = second + step;
    const u32 row_b = third + step;
    const float second_dx = float_at(rt, row_a + 0xCu) - float_at(rt, row_a);
    const float second_dz = float_at(rt, row_a + 0x14u) - float_at(rt, row_a + 8u);
    const float third_dx = float_at(rt, row_b + 0xCu) - float_at(rt, row_b);
    const float third_dz = float_at(rt, row_b + 0x14u) - float_at(rt, row_b + 8u);
    put_float(rt, across + 8u, third_dz);
    put_float(rt, along + 8u, second_dz);
    put_float(rt, along, second_dx);
    put_float(rt, across, third_dx);
    put(rt, along + 4u, 0u);
    put(rt, across + 4u, 0u);
    call(rt, ctx, 0x08B4AA68u, {across, across, along});
    put_float(rt, mid, float_at(rt, across));
    put_float(rt, mid + 4u, float_at(rt, across + 4u));
    put_float(rt, mid + 8u, float_at(rt, across + 8u));
    call(rt, ctx, 0x08B4A5E8u, {mid}, {float_at(rt, record)});
    put_float(rt, reach, float_at(rt, along));
    put_float(rt, reach + 4u, float_at(rt, along + 4u));
    put_float(rt, reach + 8u, float_at(rt, along + 8u));
    call(rt, ctx, 0x08B4AA34u, {reach, reach, mid});
    put_float(rt, measure, float_at(rt, reach));
    put_float(rt, measure + 4u, float_at(rt, reach + 4u));
    put_float(rt, measure + 8u, float_at(rt, reach + 8u));
    const float squared = call_float(rt, ctx, 0x08B4A720u, {measure});
    float scale = float_at(rt, record + 4u);
    if (first_hit != 0u) scale -= 1.0f;
    put_float(rt, output, psp_mul(std::sqrt(squared), scale));
    put_float(rt, output + 4u, wrapped);
    give(ctx, output);
}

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

// Binary search of the table (a0: count at +0, then 8-byte (value, key) entries) by the key f12, then linear
// interpolation between the two entries around it, returned in f0.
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

} // namespace st_08902C00
} // namespace gt::game

GT_DECOMP(0x08902C00u, gt::game::st_08902C00::func_08902C00, gt::ReturnKind::Word);
GT_DECOMP(0x089041C8u, gt::game::st_08902C00::func_089041C8, gt::ReturnKind::Word);
GT_DECOMP(0x08907874u, gt::game::st_08902C00::func_08907874, gt::ReturnKind::Float);
