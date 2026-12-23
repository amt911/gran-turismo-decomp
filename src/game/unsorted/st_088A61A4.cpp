// Structured rewrites of functions from 088A61A4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088A61A4 {

using namespace gt::game::structured;

// Checks the three 0x180-byte records of (self->+0) against two wanted values (arguments 4 and 5) according to the course condition of
// arguments 2 and 3: condition 0 refills all records on a hit; conditions 2 and 3 re-key them inside a parts change on a mismatch.
void func_088A66A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first_wanted = argument(ctx, 4);
    const u32 second_wanted = argument(ctx, 5);
    const u32 course = argument(ctx, 2);
    const u32 extra = argument(ctx, 3);
    u32 ended = 0u;
    {
        GuestFrame frame(ctx, 0x40u);
        put(rt, frame.at(0u), self);
        const u32 condition = call(rt, ctx, guest::get_course_condition, {course, extra});
        const u32 records = word(rt, word(rt, frame.at(0u))) + 0x38u;
        u32 record = records;
        u32 walked = 0u;
        for (;;) {
            const u32 front = call(rt, ctx, 0x08932D40u, {record});
            const u32 rear = call(rt, ctx, 0x08932DA0u, {record});
            if (condition == 0u) {
                if (front == first_wanted || front == second_wanted || rear == first_wanted || rear == second_wanted) {
                    const u32 selected = call(rt, ctx, guest::selected_block_address, {word(rt, frame.at(0u))});
                    const u64 found = call_wide(rt, ctx, 0x08932558u, {selected});
                    call(rt, ctx, 0x08934F78u, {static_cast<u32>(found), static_cast<u32>(found >> 32)});
                    const u64 pair_a = call_wide(rt, ctx, 0x0893389Cu);
                    const u64 pair_b = call_wide(rt, ctx, 0x089338B0u);
                    call(rt, ctx, 0x0893388Cu);
                    record = records;
                    for (u32 index = 0u; index != 3u; ++index, record += 0x180u) {
                        call(rt, ctx, 0x089348D0u, {record, 0u, static_cast<u32>(pair_a), static_cast<u32>(pair_a >> 32)});
                        call(rt, ctx, 0x089348D0u, {record, 0u, static_cast<u32>(pair_b), static_cast<u32>(pair_b >> 32)});
                    }
                    give(ctx, 3u);  // the loop bound
                    return;
                }
            } else if (condition == 2u || condition == 3u) {
                const u32 wanted = condition == 2u ? first_wanted : second_wanted;
                if ((front != wanted || rear != wanted) && first_wanted != 0xFFFFFFFFu) break;
            }
            if (++walked == 3u) return;
            record += 0x180u;
        }

        call(rt, ctx, guest::begin_parts_change, {word(rt, frame.at(0u))});
        const auto rekey = [&](u32 kind) {
            const u32 owner = word(rt, word(rt, frame.at(0u)));
            return call_wide(rt, ctx, 0x0892F95Cu, {word(rt, owner + 0x4C0u), kind, first_wanted});
        };
        const auto rewrite = [&](u64 value) {
            u32 target = records;
            for (u32 index = 0u; index != 3u; ++index, target += 0x180u) {
                call(rt, ctx, 0x089348D0u, {target, 0u, static_cast<u32>(value), static_cast<u32>(value >> 32)});
            }
        };
        const u64 front_key = rekey(0x19u);
        if (front_key != ~u64{0}) {
            rewrite(front_key);
        }
        const u64 rear_key = rekey(0x1Au);
        give(ctx, 0xFFFFFFFFu);
        if (rear_key != ~u64{0}) rewrite(rear_key);
        ended = word(rt, frame.at(0u));
    }
    tail_call(ctx, guest::end_parts_change, {ended});
}

// Copies the object's two positions (+0x1C and +0x3C) and its angle (+0x28, folded by whole turns from 8 turns on) into the
// output, then stores at +0x2C what 0x088AC0C4 gives for the float at +0x48. Arguments: object, output.
void func_088AC10C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const float two_pi = float_of(0x40C90FDBu);
    GuestFrame frame(ctx, 0x10u);
    put(rt, out, word(rt, object + 0x1Cu));
    put(rt, out + 4u, word(rt, object + 0x20u));
    put(rt, out + 8u, word(rt, object + 0x24u));
    put(rt, out + 0xCu, word(rt, object + 0x3Cu));
    put(rt, out + 0x10u, word(rt, object + 0x40u));
    put(rt, out + 0x14u, word(rt, object + 0x44u));
    float angle = float_at(rt, object + 0x28u);
    const s32 turns = gt::trunc_word((std::fabs(angle) + float_of(0x40490FDBu)) / two_pi);
    if (turns >= 8) {
        const float step = angle < 0.0f ? two_pi : -two_pi;
        angle = angle + step * static_cast<float>(turns);
    }
    put_float(rt, out + 0x20u, angle);
    give(ctx, turns < 8 ? 1u : 0u);
    const float value = float_at(rt, object + 0x48u);
    put_float(rt, out + 0x2Cu, call_float(rt, ctx, 0x088AC0C4u, {object, static_cast<u32>(turns)}, {value}));
}

// Runs 0x08B4AC0C with the two floats (f12, f13) on the vector at object+8 and on the eight 0x44-byte entries from +0x74.
void func_088AC66C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const float x = float_argument(ctx, 0);
    const float y = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    put_float(rt, frame.at(0u), x);
    put_float(rt, frame.at(4u), y);
    give(ctx, object);
    call(rt, ctx, 0x08B4AC0Cu, {object + 8u, object + 8u, frame.at(0u)});
    u32 entry = object + 0x74u;
    for (u32 index = 0u; index != 8u; ++index, entry += 0x44u) {
        call(rt, ctx, 0x08B4AC0Cu, {entry, entry, frame.at(0u)});
    }
}

// Writes to out (argument 3) a capped, speed-scaled 3D direction from the second point to the first point scaled by the
// projection ratio; the third component is the negated float at object+0x44. Arguments: object, first, second, out.
void func_088ACA78(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 out = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const float length_squared = call_float(rt, ctx, 0x08B4A708u, {first});
    float ratio = 0.0f;
    if (length_squared != 0.0f) ratio = call_float(rt, ctx, 0x08B4ABCCu, {second, first}) / length_squared;
    const float scaled_y = psp_mul(ratio, float_at(rt, first + 4u));
    const float scaled_x = psp_mul(ratio, float_at(rt, first));
    const float dy = scaled_y - float_at(rt, second + 4u);
    const float dx = scaled_x - float_at(rt, second);
    const float dz = -float_at(rt, object + 0x44u);
    const float speed_root = std::sqrt(length_squared);
    const float squared = dx * dx + dy * dy + dz * dz;
    if (squared == 0.0f) {
        put_float(rt, out + 8u, 0.0f);
        put_float(rt, out, 0.0f);
        put_float(rt, out + 4u, 0.0f);
        return;
    }
    const float inverse = 1.0f / std::sqrt(squared);
    const float gain = psp_mul(speed_root, float_at(rt, 0x08CDD100u));
    const float cap = float_at(rt, object + 0x42Cu);
    float scale = psp_mul(inverse, gain);
    if (cap < scale) scale = cap;
    put_float(rt, out + 8u, psp_mul(scale, dz));
    put_float(rt, out, psp_mul(scale, dx));
    put_float(rt, out + 4u, psp_mul(scale, dy));
    give(ctx, 0x08CE0000u);  // the base of the constant's address
}

// Computes a pair of floats for out from the object (+0x3E0, +0x3E4, current 40-byte entry at +0x284, +0x42C, +0x430), a
// 4-float vector and a further record. Arguments: object, out, vector, record.
void func_088AD4C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 vector = argument(ctx, 2);
    const u32 record = argument(ctx, 3);
    GuestFrame frame(ctx, 0x70u);
    const u32 copy = frame.at(0u), pair = frame.at(8u), turned = frame.at(0x10u), pushed = frame.at(0x18u);
    const u32 quad = frame.at(0x20u);
    const float negated = -float_at(rt, object + 0x3E4u);
    const float vector_z = float_at(rt, vector + 8u);
    const float vector_y = float_at(rt, vector + 4u);
    const float vector_w = float_at(rt, vector + 0xCu);
    const float lateral = float_at(rt, object + 0x3E0u);
    const float vector_x = float_at(rt, vector);
    put_float(rt, quad + 8u, vector_z);
    put_float(rt, quad + 4u, vector_y);
    put_float(rt, quad + 0xCu, vector_w);
    put_float(rt, pair + 4u, lateral);
    put_float(rt, quad, vector_x);
    put_float(rt, pair, negated);
    const float constant = float_at(rt, 0x08CDD108u);
    give(ctx, 0x08CE0000u);
    call(rt, ctx, 0x08B4D0C8u, {quad});
    call(rt, ctx, 0x08B4AD90u, {turned, quad, pair});
    u32 index = word(rt, object + 0x3E8u);
    give(ctx, index << 5);
    const float projected = call_float(rt, ctx, 0x08B4ABECu, {object + 0x284u + index * 40u, turned});
    const float divisor = float_at(rt, object + 0x430u);
    index = word(rt, object + 0x3E8u);
    float term = psp_mul(projected, -1.0f / divisor);
    give(ctx, index << 5);
    call(rt, ctx, 0x088AB868u, {pushed, vector, object + 0x284u + index * 40u});
    const float inverse = 1.0f / float_at(rt, object + 0x42Cu);
    term = psp_mul(term, call_float(rt, ctx, 0x08B4ABCCu, {pushed, pair}));
    const float denominator = inverse + term;
    float factor = 0.0f;
    if (denominator != 0.0f) {
        const float along = call_float(rt, ctx, 0x08B4ABCCu, {record, pair}, {0.0f});
        factor = psp_mul(-(constant + 1.0f), along) / denominator;
    }
    const float x = float_at(rt, pair);
    const float y = float_at(rt, pair + 4u);
    put_float(rt, copy, x);
    put_float(rt, copy + 4u, y);
    call(rt, ctx, 0x08B4A560u, {copy}, {factor});
    const float result_y = float_at(rt, copy + 4u);
    const float result_x = float_at(rt, copy);
    put_float(rt, out + 4u, result_y);
    put_float(rt, out, result_x);
}

// Scales the pair (argument 3) into out by a factor from 0x08B4ABEC(argument 4, pair), the object's +0x42C / +0x430 and
// 0x08B4ABCC(vector, pair). Arguments: object, out, vector, pair, other.
void func_088AD680(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 vector = argument(ctx, 2);
    const u32 pair = argument(ctx, 3);
    const u32 other = argument(ctx, 4);
    GuestFrame frame(ctx, 0x40u);
    const float constant = float_at(rt, 0x08CDD108u);
    give(ctx, 0x08CE0000u);
    const float projected = call_float(rt, ctx, 0x08B4ABECu, {other, pair});
    const float second_divisor = float_at(rt, object + 0x430u);
    const float first_divisor = float_at(rt, object + 0x42Cu);
    const float denominator = 1.0f / first_divisor + psp_mul(projected * projected, 1.0f / second_divisor);
    float factor = 0.0f;
    if (denominator != 0.0f) {
        const float along = call_float(rt, ctx, 0x08B4ABCCu, {vector, pair}, {0.0f});
        factor = psp_mul(-(constant + 1.0f), along) / denominator;
    }
    const float y = float_at(rt, pair + 4u);
    const float x = float_at(rt, pair);
    put_float(rt, frame.at(4u), y);
    put_float(rt, frame.at(0u), x);
    call(rt, ctx, 0x08B4A560u, {frame.at(0u)}, {factor});
    const float result_y = float_at(rt, frame.at(4u));
    const float result_x = float_at(rt, frame.at(0u));
    put_float(rt, out + 4u, result_y);
    put_float(rt, out, result_x);
}

// Rebuilds the object's eight box corners (0x44-byte elements at +0x60) and edge records (0x28 bytes at +0x280) from the
// values at +0x41C..+0x428, stores the largest corner distance at +0x3C4, then continues in 0x088AB45C. Argument: the object.
void func_088AD76C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x40u);
        const float a = float_at(rt, object + 0x41Cu);
        const float b = float_at(rt, object + 0x428u);
        const float c = float_at(rt, object + 0x420u);
        const float half_d = float_at(rt, object + 0x424u) * 0.5f;
        const float cb = psp_mul(b, c);
        const float ab = psp_mul(a, b);
        put_float(rt, object + 0x68u, a - ab);
        put_float(rt, object + 0xA8u, half_d - ab);
        put_float(rt, object + 0xACu, a);
        put_float(rt, object + 0xECu, ab - half_d);
        put_float(rt, object + 0xF0u, a);
        put_float(rt, object + 0x134u, a - ab);
        put_float(rt, object + 0x174u, -half_d);
        put_float(rt, object + 0x178u, cb - c);
        put_float(rt, object + 0x1B8u, cb - half_d);
        put_float(rt, object + 0x1BCu, -c);
        put_float(rt, object + 0x1FCu, half_d - cb);
        put_float(rt, object + 0x200u, -c);
        put_float(rt, object + 0x240u, half_d);
        put_float(rt, object + 0x244u, cb - c);
        put_float(rt, object + 0x64u, half_d);
        put_float(rt, object + 0x130u, -half_d);
        float largest = 0.0f;
        for (u32 index = 0u; index < 8u; ++index) {
            const u32 element = object + 0x60u + index * 0x44u;
            const u32 record = object + 0x280u + index * 0x28u;
            const u32 next = object + 0x60u + ((index + 1u) & 7u) * 0x44u;
            const float y = float_at(rt, element + 8u);
            const float x = float_at(rt, element + 4u);
            put_float(rt, element + 0x10u, y);
            put_float(rt, element + 0x0Cu, x);
            const float length_squared = call_float(rt, ctx, 0x08B4A708u, {element + 0x0Cu});
            call(rt, ctx, 0x08B4A560u, {element + 0x0Cu}, {1.0f / std::sqrt(length_squared)});
            put(rt, element + 0x44u, 0xFFFFFFFFu);
            put(rt, element + 0x24u, 0u);
            put(rt, element + 0x38u, 0u);
            put(rt, element + 0x40u, 0u);
            put8(rt, element + 0x3Cu, 0u);
            put8(rt, record + 0x20u, 0u);
            put(rt, record + 4u, word(rt, element + 4u));
            put(rt, record + 8u, word(rt, element + 8u));
            put(rt, record + 0x0Cu, word(rt, next + 4u));
            put(rt, record + 0x10u, word(rt, next + 8u));
            const float dx = float_at(rt, next + 4u) - float_at(rt, element + 4u);
            const float dy = float_at(rt, next + 8u) - float_at(rt, element + 8u);
            put_float(rt, record + 0x14u, dy);
            put_float(rt, record + 0x18u, -dx);
            const float edge_squared = call_float(rt, ctx, 0x08B4A708u, {record + 0x14u});
            call(rt, ctx, 0x08B4A560u, {record + 0x14u}, {1.0f / std::sqrt(edge_squared)});
            const float cross = psp_mul(-float_at(rt, record + 0x14u), float_at(rt, element + 4u)) -
                                psp_mul(float_at(rt, record + 0x18u), float_at(rt, element + 8u));
            put_float(rt, record + 0x1Cu, cross);
            const float side = call_float(rt, ctx, 0x08B4A708u, {element + 4u});
            if (largest < side) largest = side;
        }
        put8(rt, object + 0x43Eu, 1u);
        put8(rt, object + 0x438u, 0u);
        put_float(rt, object + 0x3C4u, std::sqrt(largest));
        give(ctx, 1u);
    }
    tail_call(ctx, 0x088AB45Cu, {object});
}

} // namespace st_088A61A4
} // namespace gt::game

GT_DECOMP(0x088A66A4u, gt::game::st_088A61A4::func_088A66A4, gt::ReturnKind::Word);
GT_DECOMP(0x088AC10Cu, gt::game::st_088A61A4::func_088AC10C, gt::ReturnKind::Word);
GT_DECOMP(0x088AC66Cu, gt::game::st_088A61A4::func_088AC66C, gt::ReturnKind::Word);
GT_DECOMP(0x088ACA78u, gt::game::st_088A61A4::func_088ACA78, gt::ReturnKind::Word);
GT_DECOMP(0x088AD4C4u, gt::game::st_088A61A4::func_088AD4C4, gt::ReturnKind::Word);
GT_DECOMP(0x088AD680u, gt::game::st_088A61A4::func_088AD680, gt::ReturnKind::Word);
GT_DECOMP(0x088AD76Cu, gt::game::st_088A61A4::func_088AD76C, gt::ReturnKind::Word);
