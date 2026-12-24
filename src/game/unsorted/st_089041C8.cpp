// Structured rewrites of functions from 089041C8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089041C8 {

using namespace gt::game::structured;

// Walks a segment (first, second) down a tree of split planes over the box `node` (six floats); `level` < 0 tests the leaf cell `index`.
// Arguments: self, argument, node, first, second, index, level, lane. Returns 1 as soon as a child reports a hit.
void func_089041C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 query = argument(ctx, 1);
    const u32 node = argument(ctx, 2);
    const u32 first = argument(ctx, 3);
    const u32 second = argument(ctx, 4);
    const u32 index = argument(ctx, 5);
    const s32 level = signed_of(argument(ctx, 6));
    const u32 lane = argument(ctx, 7);
    GuestFrame frame(ctx, 0x70u);
    if (level < 0) {
        call(rt, ctx, 0x08903B30u, {self, query, first, second, lane, index, static_cast<u32>(level), lane});
        return;
    }

    const u32 split = frame.at(0u);  // the cut point (three floats)
    const u32 box = frame.at(0xCu);  // the child's box (six floats)
    const u32 packed = u8_at(rt, word(rt, self + 0x80u) + index);
    const u32 axis = packed >> 6;
    const u32 lane_offset = axis * 4u;
    const float fraction = (static_cast<float>(packed & 0x3Fu) + 0.5f) * 0.015625f;
    const float low = float_at(rt, node + lane_offset);
    const float high = float_at(rt, node + 0xCu + lane_offset);
    const float height = psp_mul(low, 1.0f - fraction) + psp_mul(fraction, high);
    const float to_first = float_at(rt, first + lane_offset) - height;
    const float to_second = float_at(rt, second + lane_offset) - height;
    const u32 child_lane = lane * 2u;
    const u32 child_level = static_cast<u32>(level - 1);
    const u32 near_index = index + 1u;
    const u32 far_index = index + (1u << (static_cast<u32>(level) & 31u));

    const auto copy_box = [&] {
        u32 words[6];
        for (u32 i = 0u; i < 6u; ++i) words[i] = word(rt, node + i * 4u);
        for (u32 i = 0u; i < 6u; ++i) put(rt, box + i * 4u, words[i]);
    };
    const auto descend = [&](u32 from, u32 to, u32 child, u32 next_lane) {
        return call(rt, ctx, 0x089041C8u, {self, query, box, from, to, child, child_level, next_lane}) != 0u;
    };

    bool hit = false;
    if (psp_mul(to_first, to_second) < 0.0f) {
        // The segment crosses the plane: the cut point is the weighted mix of its two ends.
        const float first_lane = float_at(rt, first + lane_offset);
        const float inverse_span = 1.0f / (float_at(rt, second + lane_offset) - first_lane);
        const float along = psp_mul(inverse_span, height - first_lane);
        const float rest = psp_mul(to_second, inverse_span);
        const float second_x = float_at(rt, second);
        const float second_y = float_at(rt, second + 4u);
        const float second_z = float_at(rt, second + 8u);
        const float first_z = float_at(rt, first + 8u);
        const float first_x = float_at(rt, first);
        const float first_y = float_at(rt, first + 4u);
        copy_box();
        put_float(rt, split + 8u, psp_mul(rest, first_z) + psp_mul(along, second_z));
        put_float(rt, split, psp_mul(rest, first_x) + psp_mul(along, second_x));
        put_float(rt, split + 4u, psp_mul(rest, first_y) + psp_mul(along, second_y));
        put_float(rt, split + lane_offset, height);
        if (to_first < 0.0f) {
            put_float(rt, box + 0xCu + lane_offset, height);
            hit = descend(first, split, near_index, child_lane);
            if (!hit) {
                put(rt, box + 0xCu + lane_offset, word(rt, node + 0xCu + lane_offset));
                put_float(rt, box + lane_offset, height);
                hit = descend(split, second, far_index, child_lane + 1u);
            }
        } else {
            put_float(rt, box + lane_offset, height);
            hit = descend(first, split, far_index, child_lane + 1u);
            if (!hit) {
                const u32 node_low = word(rt, node + lane_offset);
                put_float(rt, box + 0xCu + lane_offset, height);
                put(rt, box + lane_offset, node_low);
                hit = descend(split, second, near_index, child_lane);
            }
        }
    } else {
        // Both ends on one side: a single child, its box clipped at the height.
        copy_box();
        if (to_first < 0.0f) {
            put_float(rt, box + 0xCu + lane_offset, height);
            hit = descend(first, second, near_index, child_lane);
        } else {
            put_float(rt, box + lane_offset, height);
            hit = descend(first, second, far_index, child_lane + 1u);
        }
    }
    give(ctx, hit ? 1u : 0u);
}

// Updates the object's helper (+4) from a source and a provider (virtual +0x6C fills a frame point): re-keys the helper when
// the source's handle (+0xC, virtual +8) changed, averages the provider's point into the helper, and forwards the results to an optional receiver.
void func_08916D48(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0u);
    const u32 source = argument(ctx, 1u);
    const u32 flag = argument(ctx, 2u);
    const u32 provider = argument(ctx, 3u);
    const u32 receiver = argument(ctx, 4u);
    GuestFrame frame(ctx, 0x30u);
    if (flag == 0u || provider == 0u) return;
    const u32 helper = self + 4u;
    const u32 handle = word(rt, source + 0xCu);
    if (handle != 0u) {
        const u32 key = call_virtual(rt, ctx, handle, 8u, {handle});
        if (u8_at(rt, self + 0x14u) == 0u || key != word(rt, self + 0x10u)) {
            call(rt, ctx, 0x0890AF70u, {helper, word(rt, source + 0xCu)});
            put8(rt, self + 0x14u, 1u);
            call(rt, ctx, 0x0890AEC4u, {helper});
            put(rt, self + 0x10u, key);
        }
    }
    const u32 count = call_virtual(rt, ctx, provider, 0x6Cu, {provider, frame.at(0u)});
    const u32 point = call(rt, ctx, 0x0890AF40u, {helper});
    if (count != 0u && point != 0u) {
        const float inverse = 1.0f / static_cast<float>(static_cast<s32>(count + 1u));
        for (u32 i = 0u; i < 3u; ++i) {
            const float sum = float_at(rt, frame.at(4u * i)) + float_at(rt, point + 4u * i);
            put_float(rt, frame.at(4u * i), psp_mul(inverse, sum));
        }
        call(rt, ctx, 0x0890AF48u, {helper, frame.at(0u)});
    } else {
        call(rt, ctx, 0x0890AF48u, {helper, 0u});
    }
    call(rt, ctx, 0x0890AEBCu, {helper}, {float_at(rt, source + 0x1Cu)});
    call(rt, ctx, 0x0890AEB4u, {helper, word(rt, source + 0xCu)});
    if (receiver == 0u) return;
    call(rt, ctx, 0x0890AF20u, {helper, frame.at(0u)});
    call_virtual(rt, ctx, receiver, 8u, {receiver, frame.at(0u)});
    const u32 helper_point = call(rt, ctx, 0x0890AF40u, {helper});
    call_virtual(rt, ctx, receiver, 0xCu, {receiver, helper_point});
}

// a0 = vector of 28-byte elements, a1 = record {count, list}: resizes the vector to `count` elements (erasing the tail or
// appending copies of a temporary built from the record), then hands element i the i-th word of the list.
void func_0892A454(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 prototype = frame.at(4u);
    const u32 wanted = word(rt, record);
    call(rt, ctx, 0x0892A424u, {prototype, record});
    const u32 end = word(rt, vector + 4u);
    const u32 begin = word(rt, vector);
    const u32 size = static_cast<u32>(signed_of(end - begin) / 28);
    if (wanted < size) {
        call(rt, ctx, 0x08BDEE7Cu, {vector, begin + wanted * 28u, end, end});
    } else {
        call(rt, ctx, 0x08BDF434u, {vector, end, wanted - size, prototype});
    }
    call(rt, ctx, 0x08BDD7C8u, {word(rt, frame.at(0x14u)), word(rt, frame.at(0x18u)), frame.at(1u)});
    const u32 second_buffer = word(rt, frame.at(0x14u));
    if (second_buffer != 0u) call(rt, ctx, 0x08B35254u, {second_buffer});
    call(rt, ctx, 0x08BDD7B8u, {word(rt, frame.at(8u)), word(rt, frame.at(0xCu)), frame.at(0u)});
    const u32 first_buffer = word(rt, frame.at(8u));
    if (first_buffer != 0u) call(rt, ctx, 0x08B35254u, {first_buffer});
    if (word(rt, record) != 0u) {
        u32 index = 0u;
        do {
            const u32 list = word(rt, record + 4u);
            const u32 value = word(rt, list + index * 4u);
            call(rt, ctx, 0x0892A37Cu, {word(rt, vector) + index * 28u, value});
            ++index;
        } while (index < word(rt, record));
    }
    give(ctx, 0u);
}

// Looks up the 64-bit id at self (a0); returns 1 when it is not (-1,-1), found, kind (a1) is 20 and record words +0xB8/+0xBC are -1, else 0.
void func_089343A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 kind = argument(ctx, 1);
    GuestFrame frame(ctx, 0x100u);
    const u32 manager = call(rt, ctx, 0x089363FCu, {self});
    call(rt, ctx, 0x08936584u, {manager, kind, word(rt, self), word(rt, self + 4u), frame.at(0u)});
    const u32 id_low = word(rt, frame.at(0u));
    const u32 id_high = word(rt, frame.at(4u));
    if (id_low == 0xFFFFFFFFu && id_high == id_low) {
        give(ctx, 0u);
        return;
    }
    const u32 owner = call(rt, ctx, 0x089363FCu);
    if (call(rt, ctx, 0x089368DCu, {owner, kind, id_low, id_high}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 owner2 = call(rt, ctx, 0x089363FCu);
    call(rt, ctx, 0x08936584u, {owner2, kind, id_low, id_high, frame.at(0x20u)});
    if (kind != 20u) {
        give(ctx, 0u);
        return;
    }
    give(ctx, word(rt, frame.at(0xB8u)) == 0xFFFFFFFFu && word(rt, frame.at(0xBCu)) == 0xFFFFFFFFu ? 1u : 0u);
}

} // namespace st_089041C8
} // namespace gt::game

GT_DECOMP(0x089041C8u, gt::game::st_089041C8::func_089041C8, gt::ReturnKind::Word);
GT_DECOMP(0x08916D48u, gt::game::st_089041C8::func_08916D48, gt::ReturnKind::Word);
GT_DECOMP(0x0892A454u, gt::game::st_089041C8::func_0892A454, gt::ReturnKind::Word);
GT_DECOMP(0x089343A8u, gt::game::st_089041C8::func_089343A8, gt::ReturnKind::Word);
