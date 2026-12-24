// Structured rewrites of functions from 08AFE0C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AFE0C4 {

using namespace gt::game::structured;

// For an enabled self (half +0xE2 bit 0, word +0xD0 not negative) whose plane (+0x20.., 1.0) lies at or below the float +0x20
// of self->+0xD8, builds a record (0x08BAC230, 0x08C45F58) whose negated plane goes into a frame vector and whose distance
// 0x08BBBEC4 adds to the fourth float. For each 16-byte item of each 0x200-byte group at owner +0x80 (owner +0x7E groups;
// count = word +0x1FC bits 8-11) whose 0x08C46364 distance from the plane vector is negative, 0x08B01D1C(a, &out, 0, b,
// group, item, record, -1) makes an object (+0x30 = -distance, +0x24/+0x28 = half sums of owner +0x68/+0x64 with self
// +0xC4/+0xC0, +0x2C = owner +0x6C x self +0xC8). A null object returns (out != 0); at the end out gets bit 0 on its half and
// 0x08B012D8(out, a) runs. Returns (out != 0).
void func_08AFE0C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first_argument = argument(ctx, 1);
    const u32 second_argument = argument(ctx, 2);
    GuestFrame frame(ctx, 0xD0u);
    put(rt, frame.at(0x80u), first_argument);
    put(rt, frame.at(0x84u), second_argument);
    if ((u16_at(rt, self + 0xE2u) & 1u) == 0u || s32_at(rt, self + 0xD0u) < 0) {
        give(ctx, 0u);
        return;
    }
    const u32 bounds = self + 0x20u;
    const u32 origin = self + 0xB0u;
    put_float(rt, frame.at(0x40u), float_at(rt, bounds));
    put_float(rt, frame.at(0x44u), float_at(rt, bounds + 4u));
    put_float(rt, frame.at(0x48u), float_at(rt, bounds + 8u));
    put_float(rt, frame.at(0x4Cu), 1.0f);
    const float plane_distance = call_float(rt, ctx, 0x08C46364u, {origin, frame.at(0x40u)});
    if (float_at(rt, word(rt, self + 0xD8u) + 0x20u) < plane_distance) {
        give(ctx, 0u);
        return;
    }
    const u32 source = call(rt, ctx, 0x08BAC230u, {self});
    put(rt, frame.at(0x18u), source);
    call_full(rt, ctx, 0x08C45F58u, {frame.at(0x18u), origin});
    const u32 record = given(ctx);
    const u32 record_extra = given_high(ctx);
    const u32 plane_vector = frame.at(0x50u);
    const u32 plane = frame.at(0x60u);
    put(rt, frame.at(0x74u), record_extra);
    put(rt, frame.at(0x30u), record_extra);
    put(rt, frame.at(0x70u), record);
    put(rt, frame.at(0x2Cu), record);
    const u32 normal = word(rt, record);
    put_float(rt, plane, -float_at(rt, normal));
    put_float(rt, plane + 4u, -float_at(rt, normal + 4u));
    put_float(rt, plane + 8u, -float_at(rt, normal + 8u));
    put_float(rt, plane + 0xCu, float_at(rt, normal + 0xCu));
    call(rt, ctx, 0x08C4624Cu, {plane_vector, plane, record_extra});
    put_float(rt, plane, float_at(rt, origin));
    put_float(rt, plane + 4u, float_at(rt, origin + 4u));
    put_float(rt, plane + 8u, float_at(rt, origin + 8u));
    put(rt, frame.at(0x14u), origin);
    const float box_distance = call_float(rt, ctx, 0x08BBBEC4u, {plane, bounds});
    const float offset = float_at(rt, frame.at(0x5Cu)) + box_distance;
    u32 owner = word(rt, self + 0xD8u);
    put(rt, frame.at(0x1Cu), 0u);
    put_float(rt, frame.at(0x5Cu), offset);
    const u32 cursor = frame.at(0x20u);
    if (s16_at(rt, owner + 0x7Eu) > 0) {
        u32 group_index = 0u;
        u32 group_offset = 0x80u;
        do {
            const u32 group = owner + group_offset;
            const u32 end = group + bit_field(word(rt, group + 0x1FCu), 8u, 4u) * 16u;
            put(rt, cursor, group);
            if (end != group) {
                u32 item_index = 0u;
                do {
                    const u32 item = call(rt, ctx, 0x08C45D84u, {cursor});
                    const float distance = call_float(rt, ctx, 0x08C46364u, {item, plane_vector});
                    if (distance < 0.0f) {
                        const u32 entry = call(rt, ctx, 0x08C45D7Cu, {cursor});
                        call_full(rt, ctx, 0x08BAE278u, {self, entry});
                        const u32 pair = given(ctx);
                        const u32 pair_extra = given_high(ctx);
                        put(rt, frame.at(0x74u), pair_extra);
                        put(rt, frame.at(0x28u), pair_extra);
                        put(rt, frame.at(0x70u), pair);
                        put(rt, frame.at(0x24u), pair);
                        call(rt, ctx, 0x08BAC284u, {plane, pair, pair_extra});
                        put_float(rt, frame.at(0x34u), float_at(rt, origin));
                        put_float(rt, frame.at(0x38u), float_at(rt, origin + 4u));
                        put_float(rt, frame.at(0x3Cu), float_at(rt, origin + 8u));
                        put(rt, frame.at(0xCu), frame.at(0x34u));
                        put(rt, frame.at(0x10u), origin);
                        put(rt, frame.at(0u), 0u);
                        put(rt, frame.at(4u), 0u);
                        put(rt, frame.at(8u), plane);
                        const u32 object = call(rt, ctx, 0x08B01D1Cu,
                                                {first_argument, frame.at(0x1Cu), 0u, second_argument, group_index, item_index,
                                                 plane, 0xFFFFFFFFu});
                        if (object == 0u) {
                            give(ctx, word(rt, frame.at(0x1Cu)) != 0u ? 1u : 0u);
                            return;
                        }
                        put_float(rt, object + 0x30u, -distance);
                        const u32 body = word(rt, self + 0xD8u);
                        put_float(rt, object + 0x24u, psp_mul(float_at(rt, body + 0x68u) + float_at(rt, self + 0xC4u), 0.5f));
                        put_float(rt, object + 0x28u, psp_mul(float_at(rt, body + 0x64u) + float_at(rt, self + 0xC0u), 0.5f));
                        const u32 body_again = word(rt, self + 0xD8u);
                        put_float(rt, object + 0x2Cu, psp_mul(float_at(rt, body_again + 0x6Cu), float_at(rt, self + 0xC8u)));
                    }
                    ++item_index;
                    put(rt, cursor, word(rt, cursor) + 0x10u);
                } while (word(rt, cursor) != end);
            }
            owner = word(rt, self + 0xD8u);
            ++group_index;
            group_offset += 0x200u;
        } while (static_cast<s32>(group_index) < static_cast<s32>(u16_at(rt, owner + 0x7Eu)));
    }
    const u32 out = word(rt, frame.at(0x1Cu));
    if (out != 0u) {
        put16(rt, out, u16_at(rt, out) | 1u);
        call(rt, ctx, 0x08B012D8u, {word(rt, frame.at(0x1Cu)), first_argument});
    }
    give(ctx, word(rt, frame.at(0x1Cu)) != 0u ? 1u : 0u);
}

// a1 and a2 are records (halfword at +2): keeps the first in t0 and, when a1's halfword shifted left 18 is below a2's,
// swaps a1 and a2, then jumps to 0x08B02D8C. Equal pointers return a1 at once.
void func_08B02F64(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    if (first == second) {
        give(ctx, first);
        return;
    }
    const s32 first_value = static_cast<s32>(u16_at(rt, first + 2u) << 18);
    const s32 second_value = static_cast<s32>(u16_at(rt, second + 2u) << 18);
    if (first_value < second_value) {
        tail_call(ctx, 0x08B02D8Cu, {argument(ctx, 0), second, first, first});
    } else {
        tail_call(ctx, 0x08B02D8Cu, {argument(ctx, 0), first, second, first});
    }
}

} // namespace st_08AFE0C4
} // namespace gt::game

GT_DECOMP(0x08AFE0C4u, gt::game::st_08AFE0C4::func_08AFE0C4, gt::ReturnKind::Word);
GT_DECOMP(0x08B02F64u, gt::game::st_08AFE0C4::func_08B02F64, gt::ReturnKind::Word);
