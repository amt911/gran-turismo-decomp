// Structured rewrites of functions from 08903208 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08903208 {

using namespace gt::game::structured;

// With the object's words +0x8C and +0x90 set: query the inner object at +0x20 with (value, source) and, on a hit, run 0x08901DB8 into destination.
// Otherwise copy the two 12-byte vectors value and source to the stack and hand them to 0x08908A14(destination, object, vectors).
void func_08903208(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    if (word(rt, object + 0x8Cu) != 0u) {
        const u32 field_90 = word(rt, object + 0x90u);
        if (field_90 != 0u) {
            const u32 inner = object + 0x20u;
            const u32 near_point = frame.at(0u);
            const u32 far_point = frame.at(0xCu);
            give(ctx, field_90);
            if (call(rt, ctx, 0x088FB728u, {inner, near_point, far_point, value, source}) != 0u) {
                const u32 top_level = word(rt, object + 0x94u) - 1u;
                call(rt, ctx, 0x08901DB8u, {object, destination, inner, near_point, far_point, 0u, top_level, 0u});
            }
            return;
        }
    }
    call(rt, ctx, guest::memmove, {frame.at(0x18u), value, 0xCu});
    call(rt, ctx, guest::memmove, {frame.at(0x24u), source, 0xCu});
    call(rt, ctx, 0x08908A14u, {destination, object, frame.at(0x18u)});
}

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

// Prepares a query over the inner object at self+0x20 (0x088FB8F8) and, when it succeeds, walks the tree with 0x089041C8.
// Arguments: self, the walk's argument, and two values for the preparation. Returns the walk's result, else 0.
void func_08904970(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 query = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    const u32 fourth = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    const u32 inner = self + 0x20u;
    const u32 near_point = frame.at(0u);
    const u32 far_point = frame.at(0xCu);
    u32 result = 0u;
    if (call(rt, ctx, 0x088FB8F8u, {inner, near_point, far_point, third, fourth}) != 0u) {
        const u32 top_level = u16_at(rt, self + 0x4Cu) - 1u;
        result = call(rt, ctx, 0x089041C8u, {self, query, inner, near_point, far_point, 0u, top_level, 0u});
    }
    give(ctx, result);
}

// Releases the members of the object (+4..+0x18 with 0x08BD2D48, +0x50 and +0x54 with 0x08BD2C50), then hands +0x84, if set, to 0x08AF75A0.
void func_08905A18(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 component = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        for (u32 offset = 4u; offset <= 0x18u; offset += 4u) call(rt, ctx, 0x08BD2D48u, {word(rt, object + offset)});
        call(rt, ctx, 0x08BD2C50u, {word(rt, object + 0x50u)});
        call(rt, ctx, 0x08BD2C50u, {word(rt, object + 0x54u)});
        component = word(rt, object + 0x84u);
    }
    give(ctx, component);
    if (component != 0u) tail_call(ctx, 0x08AF75A0u, {component});
}

// With a component (word +0x84 of the block at +0x48) the work goes to 0x08AF7CB8. Otherwise 0x08AF7C8C runs for up to four slots
// of the block at +0xA8 (count = word +0xC / word +0x10).
void func_08905AE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 holder = word(rt, object + 0x48u);
    const u32 component = word(rt, holder + 0x84u);
    if (component != 0u) {
        give(ctx, holder);
        call(rt, ctx, 0x08AF7CB8u, {component});
        return;
    }
    const u32 block = word(rt, object + 0xA8u);
    u32 total = 0u;
    u32 per_slot = 0u;
    if (block != 0u) {
        per_slot = word(rt, block + 0x10u);
        total = word(rt, block + 0xCu);
    }
    const s32 available = quotient(signed_of(total), signed_of(per_slot));
    const u32 limit_slot = frame.at(4u);
    put(rt, limit_slot, 4u);
    const u32 smaller = available < 4 ? frame.at(0u) : limit_slot;
    put(rt, frame.at(0u), static_cast<u32>(available));
    const s32 slots = s32_at(rt, smaller);
    if (slots <= 0) {
        give(ctx, smaller);
        return;
    }
    const u32 step = per_slot * per_slot;
    u32 offset = 0u;
    u32 index = 0u;
    do {
        const u32 slot = block + static_cast<u32>(signed_of(offset) / 2);
        const u32 entry = block != 0u ? slot + 0x80u : 0u;
        give(ctx, slot);
        call(rt, ctx, 0x08AF7C8Cu, {index, entry, per_slot, per_slot, 8u});
        ++index;
        offset += step;
    } while (index != static_cast<u32>(slots));
    give(ctx, offset >> 31);
}

// Relocates an object that was moved: word +0 holds its old address; every member is told the distance moved.
void func_08905BE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 distance = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 old_address = word(rt, self);
        put(rt, self, self);
        distance = self - old_address;
        call(rt, ctx, 0x08BD2BD8u, {self + 4u, distance});
        call(rt, ctx, 0x08BD2BD8u, {self + 8u, distance});
        call(rt, ctx, 0x08BD2BD8u, {self + 0xCu, distance});
        call(rt, ctx, 0x08BD2BD8u, {self + 0x10u, distance});
        call(rt, ctx, 0x08BD2BD8u, {self + 0x14u, distance});
        call(rt, ctx, 0x08BD2C68u, {self + 0x18u, distance});
        call(rt, ctx, 0x08BD2BF0u, {self + 0x4Cu, distance});
        call(rt, ctx, 0x08BD2C94u, {self + 0x64u, distance});
        call(rt, ctx, 0x08BD2C94u, {self + 0x68u, distance});
        call(rt, ctx, 0x08BD2CB8u, {self + 0x58u, distance});
        call(rt, ctx, 0x08BD2C08u, {self + 0x40u, distance});
        for (u32 offset = 0x28u; offset <= 0x3Cu; offset += 4u) call(rt, ctx, 0x08BD2CDCu, {self + offset, distance});
        call(rt, ctx, 0x08BD2D00u, {self + 0x74u, distance});
        call(rt, ctx, 0x08BD2BD8u, {self + 0x78u, distance});
        call(rt, ctx, 0x08BD2C20u, {self + 0x7Cu, distance});
        call(rt, ctx, 0x08BD2D24u, {self + 0x80u, distance});
    }
    tail_call(ctx, 0x08BD2C38u, {self + 0x84u, distance});
}

// Runs 0x08905E90(child, flag, value) on each of the five children at +4..+0x14.
void func_08905EB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 1);
    const float value = float_argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x20u);
        for (u32 offset = 4u; offset <= 0x10u; offset += 4u) call(rt, ctx, 0x08905E90u, {word(rt, self + offset), flag}, {value});
    }
    // The original jumps here with its frame closed.
    call(rt, ctx, 0x08905E90u, {word(rt, self + 0x14u), flag}, {value});
}

// Applies 100.0 and then minus `value` to the object's children, each step bracketed by 0x08905FD8 / 0x08905F54.
void func_08906038(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float value = float_argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08905FD8u, {self, 1u}, {value});
        call(rt, ctx, 0x08905EB4u, {self, 1u}, {100.0f});
        call(rt, ctx, 0x08905F54u, {self, 1u});
        call(rt, ctx, 0x08905EB4u, {self, 1u}, {-value});
    }
    tail_call(ctx, 0x08905F54u, {self, 1u});
}

// For a non-null object, tail-calls 0x08AF8214 with the first word of the record at +0x68, the record and 0.
void func_089061D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    if (object == 0u) return;
    const u32 record = word(rt, object + 0x68u);
    tail_call(ctx, 0x08AF8214u, {word(rt, record), record, 0u});
}

// Index, relative to the start 0x08907D64 gives, of the last 48-byte entry (table at +0x30, float key at +0x10) whose key is not
// above f12, by binary search over the count from 0x08907D5C; -1 if f12 is below the first entry or the count is not positive.
void func_08907D6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    const float key = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 start = call(rt, ctx, 0x08907D64u, {self, context}, {key});
    const u32 table = word(rt, self + 0x30u);
    if (key < float_at(rt, table + start * 48u + 0x10u)) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    give(ctx, 0xFFFFFFFFu);
    const s32 count = signed_of(call(rt, ctx, 0x08907D5Cu, {self, context}));
    if (count <= 0) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    s32 first = 0;
    s32 end = count;
    do {
        const s32 middle = signed_of(static_cast<u32>(first) + static_cast<u32>(end)) >> 1;
        if (key < float_at(rt, table + (start + static_cast<u32>(middle)) * 48u + 0x10u)) end = middle;
        else first = middle + 1;
    } while (first < end);
    give(ctx, static_cast<u32>(first - 1));
}

// Relocates a resource tagged "REP4" (word +4 holds its old address): moves its pointers and each 0x7C-byte entry (+0x20 count,
// +0x24 array), then leaves in +0x18 the largest entry float at +8 (at least 0).
void func_0890815C(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kTag = 0x34504552u;
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    if (word(rt, object) != kTag) {
        give(ctx, kTag);
        return;
    }
    const u32 delta = object - word(rt, object + 4u);
    const u32 moved_entries = word(rt, object + 0x24u) + delta;
    u32 count = word(rt, object + 0x20u);
    put(rt, object + 4u, object);
    put(rt, object + 0x24u, moved_entries);
    if (count != 0u) {
        u32 offset = 0u;
        u32 index = 0u;
        do {
            const u32 entries = word(rt, object + 0x24u);
            call(rt, ctx, 0x08908098u, {entries + offset, delta, entries, count});
            count = word(rt, object + 0x20u);
            ++index;
            offset += 0x7Cu;
        } while (index < count);
    }
    const u32 field_30 = word(rt, object + 0x30u) + delta;
    const u32 field_38 = word(rt, object + 0x38u) + delta;
    const u32 field_40 = word(rt, object + 0x40u) + delta;
    put(rt, object + 0x30u, field_30);
    put(rt, object + 0x38u, field_38);
    put(rt, object + 0x40u, field_40);
    put(rt, object + 0x18u, 0u);
    if (count == 0u) {
        give(ctx, field_30);
        return;
    }
    const u32 entries = word(rt, object + 0x24u);
    u32 entry = entries;
    for (u32 index = 0u; index < count; ++index, entry += 0x7Cu) {
        const float sample = float_at(rt, entry + 8u);
        if (float_at(rt, object + 0x18u) < sample) put_float(rt, object + 0x18u, sample);
    }
    give(ctx, entry);
}

// Sets the word at +8 to the object's own address and tail-calls 0x08BD5C88(distance moved, object+0x14, word +0x10).
void func_08908F54(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 old_address = word(rt, object + 8u);
    const u32 field_10 = word(rt, object + 0x10u);
    put(rt, object + 8u, object);
    tail_call(ctx, 0x08BD5C88u, {object - old_address, object + 0x14u, field_10});
}

} // namespace st_08903208
} // namespace gt::game

GT_DECOMP(0x08903208u, gt::game::st_08903208::func_08903208, gt::ReturnKind::Word);
GT_DECOMP(0x089041C8u, gt::game::st_08903208::func_089041C8, gt::ReturnKind::Word);
GT_DECOMP(0x08904970u, gt::game::st_08903208::func_08904970, gt::ReturnKind::Word);
GT_DECOMP(0x08905A18u, gt::game::st_08903208::func_08905A18, gt::ReturnKind::Word);
GT_DECOMP(0x08905AE4u, gt::game::st_08903208::func_08905AE4, gt::ReturnKind::Word);
GT_DECOMP(0x08905BE0u, gt::game::st_08903208::func_08905BE0, gt::ReturnKind::Word);
GT_DECOMP(0x08905EB4u, gt::game::st_08903208::func_08905EB4, gt::ReturnKind::Word);
GT_DECOMP(0x08906038u, gt::game::st_08903208::func_08906038, gt::ReturnKind::Word);
GT_DECOMP(0x089061D8u, gt::game::st_08903208::func_089061D8, gt::ReturnKind::Word);
GT_DECOMP(0x08907D6Cu, gt::game::st_08903208::func_08907D6C, gt::ReturnKind::Word);
GT_DECOMP(0x0890815Cu, gt::game::st_08903208::func_0890815C, gt::ReturnKind::Word);
GT_DECOMP(0x08908F54u, gt::game::st_08903208::func_08908F54, gt::ReturnKind::Word);
