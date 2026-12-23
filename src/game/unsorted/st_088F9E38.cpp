// Structured rewrites of functions from 088F9E38 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088F9E38 {

using namespace gt::game::structured;

namespace {

// Copies the six words of a box (minimum x, y, z then maximum x, y, z).
static void copy_box_329(Runtime &rt, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0x18u; offset += 4u) put(rt, to + offset, word(rt, from + offset));
}

} // namespace

// Looks for the halfword key (a1) in the 4-byte entries of the list that word(a0) holds (first at +4, end at +8).
// On a match it calls 0x08B03A04, 0x08BBBC8C on the entry and then 0x08BBB790; on a miss it gives the last key seen.
void func_088F9E38(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 holder = word(rt, list);
    u32 cursor = word(rt, holder + 4u);
    const u32 end = word(rt, holder + 8u);
    if (cursor == end) return;
    for (;;) {
        const u32 found = static_cast<u32>(s16_at(rt, cursor));
        if (found == key) break;
        if (cursor + 4u == end) {
            give(ctx, found);
            return;
        }
        cursor += 4u;
    }
    call(rt, ctx, 0x08B03A04u, {word(rt, holder + 0x1Cu)});
    const u32 target = call(rt, ctx, 0x08BBBC8Cu, {word(rt, list) + 4u, cursor});
    const u32 limit = word(rt, word(rt, list) + 8u);
    put(rt, frame.at(0u), 0x08BBB694u);
    put(rt, frame.at(4u), 0u);
    give(ctx, 0x08BBB694u);
    call(rt, ctx, 0x08BBB790u, {target, limit, frame.at(0u)});
}

// Builds a 0x20-byte object holding the value a1 into out[0], and puts in out[1] the function-local static at
// 0x08D76158, which is constructed on first use under the guard byte 0x08D76150.
void func_088FA158(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 guard = 0x08D76150u, shared = 0x08D76158u;
    const u32 out = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x20u});
    put(rt, object, 0x08CC40C0u);
    put(rt, object + 0xCu, 0u);
    put(rt, object + 8u, 0u);
    put(rt, object + 4u, 0u);
    put(rt, object + 0x10u, 0u);
    put(rt, object + 0x18u, 0u);
    put(rt, object + 0x14u, 0u);
    put(rt, object + 0x1Cu, value);
    put(rt, out, object);
    const s32 built = s8_at(rt, guard);
    give(ctx, static_cast<u32>(built));
    if (built == 0 && call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
        put(rt, shared, 0x08CC40E0u);
        give(ctx, 0x08CC40E0u);
        call(rt, ctx, 0x08B64494u, {guard});
    }
    put(rt, out + 4u, shared);
}

// Asks 0x088FAC2C about word(a0 + 4); if it answers, fills the block a1 through 0x08BBBE68, sets its +0x10/+0x14 to 0.5
// and +0x18 to 0, and returns the index the query left, or -1 (none, or a negative status).
void func_088FA58C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    put(rt, frame.at(0x30u), 0u);
    put(rt, frame.at(0x34u), 0xFFFFFFFFu);
    u32 result = 0xFFFFFFFFu;
    if (call(rt, ctx, 0x088FAC2Cu, {word(rt, self + 4u), frame.at(0u)}) != 0u) {
        call(rt, ctx, 0x08BBBE68u, {out, frame.at(0x1Cu)});
        const s32 status = s32_at(rt, frame.at(0x34u));
        const u32 index = word(rt, frame.at(0x30u));
        result = status < 0 ? 0xFFFFFFFFu : index;
        put_float(rt, out + 0x14u, 0.5f);
        put(rt, out + 0x18u, 0u);
        put_float(rt, out + 0x10u, 0.5f);
    }
    give(ctx, result);
}

// Finds the wall segment of object a0 that the move from point a2 to point a3 crosses (x/z plane). For a hit, block a1
// gets the segment's unit normal, -(normal . start) at +0xC, 0.5, 0.5, 0 and t0 is returned; otherwise -1.
void func_088FA60C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 origin = argument(ctx, 2);
    const u32 target = argument(ctx, 3);
    const u32 answer = argument(ctx, 4);
    GuestFrame frame(ctx, 0xD0u);

    const u64 motion = call_wide(rt, ctx, 0x08BAC270u, {target, origin});
    const u32 motion_low = static_cast<u32>(motion), motion_high = static_cast<u32>(motion >> 32);
    put(rt, frame.at(0x18u), motion_low);
    put(rt, frame.at(4u), frame.at(0x18u));
    put(rt, frame.at(0x1Cu), motion_high);
    call(rt, ctx, 0x08BAC428u, {frame.at(0x2Cu), motion_low, motion_high, frame.at(0x18u)});

    const float minus_x = -float_at(rt, frame.at(0x2Cu));
    const u32 segments = word(rt, self + 4u);
    const float motion_z = float_at(rt, frame.at(0x34u));
    put_float(rt, frame.at(0x40u), motion_z);
    put_float(rt, frame.at(0x44u), minus_x);
    put_float(rt, frame.at(0x38u), motion_z);
    put_float(rt, frame.at(0x3Cu), minus_x);
    put(rt, frame.at(0x10u), answer);
    put(rt, frame.at(0x14u), answer);
    call(rt, ctx, 0x088FAD1Cu, {frame.at(0x80u), segments, frame.at(0x10u)});

    u32 cursor = word(rt, frame.at(0x84u));
    const u32 points = word(rt, frame.at(0x80u));
    const u32 end = word(rt, frame.at(0x88u));

    u32 result = 0xFFFFFFFFu;
    while (cursor < end && points != 0u) {
        const s32 index = s16_at(rt, cursor);
        cursor += 2u;
        const u32 first = points + static_cast<u32>(index) * 16u;
        const s32 wrap = s16_at(rt, first + 0xCu);
        u32 second = first + 0x10u;
        if (wrap < 0) second += static_cast<u32>(wrap) * 16u;  // a negative link leads back to the start of the loop

        const float origin_z = float_at(rt, origin + 8u);
        const float origin_x = float_at(rt, origin);
        const float first_z = float_at(rt, first + 8u);
        const float second_x = float_at(rt, second);
        const float second_z = float_at(rt, second + 8u);
        const float first_x = float_at(rt, first);
        put_float(rt, frame.at(0x4Cu), first_z - origin_z);
        put_float(rt, frame.at(0x48u), first_x - origin_x);
        put_float(rt, frame.at(0x50u), second_x - origin_x);
        put_float(rt, frame.at(0x54u), second_z - origin_z);

        const u64 pair = call_wide(rt, ctx, 0x08BBBE54u, {frame.at(0x48u), frame.at(0x38u)});
        const u32 pair_low = static_cast<u32>(pair), pair_high = static_cast<u32>(pair >> 32);
        put(rt, frame.at(8u), pair_low);
        put(rt, frame.at(0xCu), pair_high);
        call(rt, ctx, 0x08BBBF50u, {frame.at(0x58u), pair_low, pair_high});

        const float side_first = float_at(rt, frame.at(0x58u)) + float_at(rt, frame.at(0x5Cu));
        const float side_second = float_at(rt, frame.at(0x60u)) + float_at(rt, frame.at(0x64u));
        if (0.0f < side_first) continue;
        if (side_second < 0.0f) continue;
        const float difference = side_second - side_first;
        const float cross = psp_mul(float_at(rt, frame.at(0x48u)), float_at(rt, frame.at(0x54u))) -
                            psp_mul(float_at(rt, frame.at(0x4Cu)), float_at(rt, frame.at(0x50u)));
        if (0.0f < cross) continue;
        if (cross + difference < 0.0f) continue;

        const float end_x = float_at(rt, second);
        const float start_z = float_at(rt, first + 8u);
        const float end_z = float_at(rt, second + 8u);
        const float start_x = float_at(rt, first);
        put_float(rt, frame.at(0x30u), 0.0f);
        put_float(rt, frame.at(0x2Cu), end_z - start_z);
        put_float(rt, frame.at(0x34u), start_x - end_x);
        const u32 length = call(rt, ctx, 0x08BBBE8Cu, {frame.at(0x2Cu)});
        put(rt, frame.at(0u), length);
        call(rt, ctx, 0x08BBBEF8u, {frame.at(0x2Cu), length});

        const float normal_z = float_at(rt, frame.at(0x34u));
        const float normal_x = float_at(rt, frame.at(0x2Cu));
        const float normal_y = float_at(rt, frame.at(0x30u));
        put_float(rt, out + 8u, normal_z);
        put_float(rt, out, normal_x);
        put_float(rt, out + 4u, normal_y);
        const float point_z = float_at(rt, first + 8u);
        const float point_x = float_at(rt, first);
        put_float(rt, out + 0x18u, 0.0f);
        const float along_z = psp_mul(normal_z, point_z);
        const float along_x = psp_mul(normal_x, point_x);
        put_float(rt, out + 0x14u, 0.5f);
        const float distance = along_x + along_z;
        put_float(rt, out + 0x10u, 0.5f);
        put_float(rt, out + 0xCu, -distance);
        result = answer;
        break;
    }
    give(ctx, result);
}

// The float at +0xC of 16-byte entry a1: in the table at +0x50 of the object at a0 + 4, else in the table at +0x5C of
// the object at a0, else 0.
void func_088FAEFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 offset = argument(ctx, 1) * 16u;
    const u32 second = word(rt, self + 4u);
    if (second != 0u) {
        give_float(ctx, float_at(rt, offset + word(rt, second + 0x50u) + 0xCu));
        return;
    }
    const u32 first = word(rt, self);
    give_float(ctx, 0.0f);
    if (first != 0u) give_float(ctx, float_at(rt, offset + word(rt, first + 0x5Cu) + 0xCu));
}

// Forwards the byte flag a1 to 0x089010A0 on the object at a0 + 4, else to 0x08903568 on the object at a0; 0 with neither.
void func_088FB100(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    const u32 second = word(rt, self + 4u);
    if (second != 0u) {
        tail_call(ctx, 0x089010A0u, {second, flag, self});
        return;
    }
    const u32 first = word(rt, self);
    give_float(ctx, 0.0f);
    if (first != 0u) tail_call(ctx, 0x08903568u, {first, flag, self});
}

// Adds object a1 to the list at +0x540 of the entry that virtual slot 0x30 of a0 answers (0 without one, else 1).
// The insertion flag is 1, after the object's slot 3 has run, when neither the entry check nor its name test applies.
void func_088FC214(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 entry = call_virtual(rt, ctx, self, 0x30u, {self});
    if (entry == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 name = call_virtual(rt, ctx, object, 8u, {object});
    const u32 kind = word(rt, word(rt, entry + 4u) + 0x2Cu);
    give(ctx, kind);
    bool direct = kind == 0u && call(rt, ctx, 0x08906398u, {entry + 0x34u}) != 0u;
    if (!direct) direct = call(rt, ctx, guest::strcmp, {name, 0x08CA0DBCu}) != 0u;
    u32 flag = 0u;
    if (!direct) {
        const u32 handle = word(rt, entry + 0x18u);
        const u32 table = word(rt, object);
        const u32 holder = word(rt, handle + 0x48u);
        const u32 method = word(rt, table + 0xCu);
        call_pointer(rt, ctx, method, {object, word(rt, holder + 0x18u), 0u, table});
        flag = 1u;
    }
    call(rt, ctx, 0x089613A8u, {entry + 0x540u, object, flag});
    give(ctx, 1u);
}

// Big-endian table lookup: if the record a0 starts with the magic and index a1 is below the count of 0x088FDA60, returns
// word a1 of the table whose address is at +4 of what 0x088FD9AC gives; otherwise 0.
void func_088FDA84(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    u32 result = 0u;
    if (__builtin_bswap32(word(rt, record)) == 0x47636966u) {
        if (signed_of(index) < signed_of(call(rt, ctx, 0x088FDA60u, {record, index}))) {
            const u32 header = call(rt, ctx, 0x088FD9ACu, {record});
            const u32 table = __builtin_bswap32(word(rt, header + 4u));
            result = __builtin_bswap32(word(rt, table + index * 4u));
        }
    }
    give(ctx, result);
}

// Frees the block held at +4 of a0, if any, and clears the field.
void func_088FDF98(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 block = word(rt, self + 4u);
    give(ctx, block);
    if (block != 0u) {
        call(rt, ctx, guest::free, {block});
        put(rt, self + 4u, 0u);
    }
}

// Constructs the object a0: a new cleared 0x64-byte state at +0, the guarded static 0x08D76990 at +4, the flag bytes
// +8..+0xC (only +9 set), and then 0x08B28DCC on the member at +0x10.
void func_088FEA94(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 guard = 0x08D76988u, shared = 0x08D76990u;
    const u32 out = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 state = call(rt, ctx, 0x08B62344u, {0x64u});
        put(rt, state + 0x30u, 0xFFFFFFFFu);
        for (u32 offset = 0u; offset < 0x30u; offset += 4u) put(rt, state + offset, 0u);
        put(rt, state + 0x34u, 0u);
        put(rt, state + 0x38u, 0u);
        put(rt, state + 0x3Cu, 0u);
        put(rt, state + 0x40u, 0u);
        call(rt, ctx, guest::memset, {state + 0x44u, 0u, 0x20u});
        put(rt, out, state);
        if (s8_at(rt, guard) == 0 && call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
            put(rt, shared, 0x08CC5370u);
            give(ctx, 0x08CC5370u);
            call(rt, ctx, 0x08B64494u, {guard});
        }
        give(ctx, 1u);
        put(rt, out + 4u, shared);
        put8(rt, out + 9u, 1u);
        put8(rt, out + 8u, 0u);
        put8(rt, out + 0xAu, 0u);
        put8(rt, out + 0xBu, 0u);
        put8(rt, out + 0xCu, 0u);
    }
    tail_call(ctx, 0x08B28DCCu, {out + 0x10u});
}

// The first index below the count of 0x08900DE8(a0, 0) whose value from 0x08900E14 is above the threshold f12, or the
// count when none is.
void func_08900E70(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float threshold = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const s32 count = signed_of(call(rt, ctx, 0x08900DE8u, {self, 0u}));
    s32 index = 0;
    for (; index < count; ++index) {
        if (threshold < call_float(rt, ctx, 0x08900E14u, {self, static_cast<u32>(index), 0u})) break;
    }
    give(ctx, static_cast<u32>(index));
}

// Recursive segment test through a split tree of boxes: a0 tree, a1 context, a2 box, a3 / t0 segment ends, t1 node
// index, t2 depth left (leaves below 0, tested by 0x0890171C), t3 lane. Returns 1 as soon as a child reports a hit.
void func_08901DB8(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 self_address = 0x08901DB8u;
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
        call(rt, ctx, 0x0890171Cu, {tree, context, start, finish, lane, index, static_cast<u32>(level), lane});
        return;
    }
    const u32 split_byte = u8_at(rt, word(rt, tree + 0x98u) + index);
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
    const auto descend = [&](u32 from, u32 to, u32 child_index, u32 next_lane) {
        return call(rt, ctx, self_address, {tree, context, child, from, to, child_index, child_level, next_lane}) != 0u;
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
        copy_box_329(rt, child, box);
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
        copy_box_329(rt, child, box);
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

} // namespace st_088F9E38
} // namespace gt::game

GT_DECOMP(0x088F9E38u, gt::game::st_088F9E38::func_088F9E38, gt::ReturnKind::Word);
GT_DECOMP(0x088FA158u, gt::game::st_088F9E38::func_088FA158, gt::ReturnKind::Word);
GT_DECOMP(0x088FA58Cu, gt::game::st_088F9E38::func_088FA58C, gt::ReturnKind::Word);
GT_DECOMP(0x088FA60Cu, gt::game::st_088F9E38::func_088FA60C, gt::ReturnKind::Word);
GT_DECOMP(0x088FAEFCu, gt::game::st_088F9E38::func_088FAEFC, gt::ReturnKind::Float);
GT_DECOMP(0x088FB100u, gt::game::st_088F9E38::func_088FB100, gt::ReturnKind::Float);
GT_DECOMP(0x088FC214u, gt::game::st_088F9E38::func_088FC214, gt::ReturnKind::Word);
GT_DECOMP(0x088FDA84u, gt::game::st_088F9E38::func_088FDA84, gt::ReturnKind::Word);
GT_DECOMP(0x088FDF98u, gt::game::st_088F9E38::func_088FDF98, gt::ReturnKind::Word);
GT_DECOMP(0x088FEA94u, gt::game::st_088F9E38::func_088FEA94, gt::ReturnKind::Word);
GT_DECOMP(0x08900E70u, gt::game::st_088F9E38::func_08900E70, gt::ReturnKind::Word);
GT_DECOMP(0x08901DB8u, gt::game::st_088F9E38::func_08901DB8, gt::ReturnKind::Word);
