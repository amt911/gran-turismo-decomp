// Structured rewrites of functions from 08AFB360 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AFB360 {

using namespace gt::game::structured;

namespace {

// v1 as the last call left it.
static u32 high_result(const AllegrexContext &ctx) { return given_high(ctx); }

} // namespace

// Initializes the object at a0: its first word is the table 0x08CD7798, the words +4..+0x20 are cleared and +0x24 is 1.0f.
// v0 = the table address.
void func_08AFB360(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    put(rt, object, 0x08CD7798u);
    put_float(rt, object + 0x24u, 1.0f);
    for (u32 offset = 4u; offset < 0x24u; offset += 4u) put(rt, object + offset, 0u);
    give(ctx, 0x08CD7798u);
}

// Tail call to 0x08AFBD44 with arguments 1 and 0xFFFF.
void func_08AFBD74(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08AFBD44u, {1u, 0xFFFFu});
}

// True when the word at a0 is 0x53584453 (0xACB7BBAD negated) or 0x73484453 (0x8CB7BBAD negated).
void func_08AFC970(Runtime &rt, AllegrexContext &ctx) {
    const u32 tag = word(rt, argument(ctx, 0));
    const u32 first = (tag + 0xACB7BBADu) == 0u ? 1u : 0u;
    const u32 second = (tag + 0x8CB7BBADu) == 0u ? 1u : 0u;
    give(ctx, first | second);
}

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
    call(rt, ctx, 0x08C45F58u, {frame.at(0x18u), origin});
    const u32 record = given(ctx);
    const u32 record_extra = high_result(ctx);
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
                        const u32 pair = call(rt, ctx, 0x08BAE278u, {self, entry});
                        const u32 pair_extra = high_result(ctx);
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

// Integrates one step into self: nothing when the scale self->+0xD8->+0x60 (a float) is 0 (v0 = self->+0xD8). Otherwise
// the 64-bit 0x08C45E40(a1; f12 = scale) goes through 0x08C46718(&v, &it, high) into the vector v at frame +0x10, which
// 0x08C46508 adds to self + 0x38; a2 is added to self + 0x44; 0x08C468E4(self + 0x50, 0x08C45E2C(self + 0x5C, self + 0x44)); and
// self->+0xD4 += 0x08C460C4(&v) x t (f12).
void func_08AFEC54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const float factor = float_argument(ctx, 0);
    const u32 holder = word(rt, self + 0xD8u);
    const float scale = float_at(rt, holder + 0x60u);
    give(ctx, holder);
    if (scale == 0.0f) return;
    GuestFrame frame(ctx, 0x60u);
    const u32 vector = frame.at(0x10u);
    const u32 low = call(rt, ctx, 0x08C45E40u, {first}, {scale});
    const u32 high = high_result(ctx);
    put(rt, frame.at(8u), low);
    put(rt, frame.at(0x20u), low);
    put(rt, frame.at(0x24u), high);
    put(rt, frame.at(0xCu), high);
    call(rt, ctx, 0x08C46718u, {vector, frame.at(8u), high});
    call(rt, ctx, 0x08C46508u, {self + 0x38u, vector});
    call(rt, ctx, 0x08C46508u, {self + 0x44u, second});
    const u32 low2 = call(rt, ctx, 0x08C45E2Cu, {self + 0x5Cu, self + 0x44u});
    const u32 high2 = high_result(ctx);
    put(rt, frame.at(0x20u), low2);
    put(rt, frame.at(0x24u), high2);
    put(rt, frame.at(0u), low2);
    put(rt, frame.at(4u), high2);
    call(rt, ctx, 0x08C468E4u, {self + 0x50u, low2, high2});
    const float before = float_at(rt, self + 0xD4u);
    const float rate = call_float(rt, ctx, 0x08C460C4u, {vector});
    put_float(rt, self + 0xD4u, before + psp_mul(rate, factor));
}

// One integration step on self; nothing when the scale self->+0xD8->+0x60 is zero (v0 = self->+0xD8). The 64-bit
// 0x08C45E40(self + 0x80; scale), 0x08C45FB8(&that, a1) and 0x08C45DC0(&that; f12 = dt) build a step through 0x08C46718 /
// 0x08BAE2FC into frame vectors that 0x08C46508 adds to self + 0x38; 0x08C45E40(self + 0x8C; dt) through 0x08C46718 is added
// to self + 0x44; 0x08C468E4(self + 0x50, 0x08C45E2C(self + 0x5C, self + 0x44)); then the floats self + 0x80..+0x94 are cleared.
void func_08AFF62C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const float step = float_argument(ctx, 0);
    const u32 force = self + 0x80u;
    const u32 torque = self + 0x8Cu;
    const u32 holder = word(rt, self + 0xD8u);
    const float scale = float_at(rt, holder + 0x60u);
    give(ctx, holder);
    if (scale == 0.0f) return;
    GuestFrame frame(ctx, 0xA0u);
    const auto keep_pair = [&](u32 slot, u32 low, u32 high) {
        put(rt, frame.at(slot), low);
        put(rt, frame.at(slot + 4u), high);
        put(rt, frame.at(0x50u), low);
        put(rt, frame.at(0x54u), high);
    };
    u32 low = call(rt, ctx, 0x08C45E40u, {force}, {scale});
    keep_pair(0x10u, low, high_result(ctx));
    low = call(rt, ctx, 0x08C45FB8u, {frame.at(0x10u), second});
    keep_pair(0x18u, low, high_result(ctx));
    low = call(rt, ctx, 0x08C45DC0u, {frame.at(0x18u)}, {step});
    const u32 handle = high_result(ctx);
    put(rt, frame.at(0x20u), low);
    put(rt, frame.at(0x50u), low);
    put(rt, frame.at(0x54u), handle);
    put(rt, frame.at(0x24u), handle);
    const u32 first = word(rt, handle);
    call(rt, ctx, 0x08C46718u, {frame.at(0x40u), first, word(rt, first + 4u)});
    call(rt, ctx, 0x08BAE2FCu, {frame.at(0x34u), frame.at(0x40u), word(rt, handle + 4u)});
    call(rt, ctx, 0x08C46718u, {frame.at(0x28u), frame.at(0x20u), frame.at(0x34u)});
    call(rt, ctx, 0x08C46508u, {self + 0x38u, frame.at(0x28u)});
    low = call(rt, ctx, 0x08C45E40u, {torque}, {step});
    const u32 high = high_result(ctx);
    put(rt, frame.at(8u), low);
    put(rt, frame.at(0x50u), low);
    put(rt, frame.at(0x54u), high);
    put(rt, frame.at(0xCu), high);
    call(rt, ctx, 0x08C46718u, {frame.at(0x40u), frame.at(8u), high});
    call(rt, ctx, 0x08C46508u, {self + 0x44u, frame.at(0x40u)});
    low = call(rt, ctx, 0x08C45E2Cu, {self + 0x5Cu, self + 0x44u});
    const u32 low_high = high_result(ctx);
    put(rt, frame.at(0u), low);
    put(rt, frame.at(4u), low_high);
    put(rt, frame.at(0x50u), low);
    put(rt, frame.at(0x54u), low_high);
    call(rt, ctx, 0x08C468E4u, {self + 0x50u, low, low_high});
    for (const u32 offset : {0u, 8u, 4u}) put_float(rt, force + offset, 0.0f);
    for (const u32 offset : {0u, 8u, 4u}) put_float(rt, torque + offset, 0.0f);
}

// Recomputes the bounding box this + 0x98 (minimum, FLT_MAX) / this + 0xA4 (maximum, -FLT_MAX) of the mesh at a0: the
// transform at frame +0x44 is built by 0x08C45F08(a0, a0 + 0x20) and 0x08C46184(frame + 0x44, pair). For each block of
// 0x200 bytes at pool + 0x80 (pool = a0->+0xD8; pool +0x7E halfwords of them; count = word +0x1FC bits 8-11) and each
// 16-byte entry, 0x08C45D84 / 0x08C45F1C build the (transform, entry) pair, 0x08C46A5C(frame + 0x34, transform, entry)
// transforms the entry, its three floats go to frame + 0x28, and 0x08C45E6C / 0x08C46594 fold them into the minimum while
// 0x08C45E58 / 0x08C4653C fold them into the maximum. v0 = the end of the block table.
void func_08AFFCF4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0xE0u);
    const u32 self = argument(ctx, 0);
    const u32 minimum = self + 0x98u;
    const u32 maximum = self + 0xA4u;
    const u32 pair_low = call(rt, ctx, 0x08C45F08u, {self, self + 0x20u});
    const u32 pair_high = high_result(ctx);
    put(rt, frame.at(0x90u), pair_low);
    put(rt, frame.at(0x94u), pair_high);
    put(rt, frame.at(0x20u), pair_low);
    put(rt, frame.at(0x24u), pair_high);
    call_full(rt, ctx, 0x08C46184u, {frame.at(0x44u), pair_low, pair_high});
    put(rt, self + 0x98u, 0x7F7FFFFFu);
    put(rt, minimum + 8u, 0x7F7FFFFFu);
    put(rt, minimum + 4u, 0x7F7FFFFFu);
    put(rt, self + 0xA4u, 0xFF7FFFFFu);
    put(rt, maximum + 8u, 0xFF7FFFFFu);
    put(rt, maximum + 4u, 0xFF7FFFFFu);
    const u32 pool = word(rt, self + 0xD8u);
    u32 block = pool + 0x80u;
    const u32 end = block + (u16_at(rt, pool + 0x7Eu) << 9);
    put(rt, frame.at(0xA0u), end);
    give(ctx, end);
    if (block == end) return;
    for (;;) {
        const u32 last = block + bit_field(word(rt, block + 0x1FCu), 8u, 4u) * 16u;
        put(rt, frame.at(4u), block);
        if (last != block) {
            do {
                const u32 element = call(rt, ctx, 0x08C45D84u, {frame.at(4u)});
                const u32 entry_low = call(rt, ctx, 0x08C45F1Cu, {frame.at(0x44u), element});
                const u32 entry_high = high_result(ctx);
                put(rt, frame.at(0u), frame.at(0x18u));
                const u32 source = word(rt, frame.at(0u));
                put(rt, frame.at(0x18u), entry_low);
                put(rt, frame.at(0x1Cu), entry_high);
                put(rt, frame.at(0x90u), entry_low);
                put(rt, frame.at(0x94u), entry_high);
                call(rt, ctx, 0x08C46A5Cu, {frame.at(0x34u), word(rt, source), word(rt, source + 4u)});
                put(rt, frame.at(0x28u), word(rt, frame.at(0x34u)));
                put(rt, frame.at(0x2Cu), word(rt, frame.at(0x38u)));
                put(rt, frame.at(0x30u), word(rt, frame.at(0x3Cu)));
                const u32 low = call(rt, ctx, 0x08C45E6Cu, {minimum, frame.at(0x28u)});
                const u32 low_high = high_result(ctx);
                put(rt, frame.at(0x10u), low);
                put(rt, frame.at(0x14u), low_high);
                put(rt, frame.at(0x90u), low);
                put(rt, frame.at(0x94u), low_high);
                call(rt, ctx, 0x08C46594u, {minimum, word(rt, frame.at(0x10u)), word(rt, frame.at(0x14u))});
                const u32 high = call(rt, ctx, 0x08C45E58u, {maximum, frame.at(0x28u)});
                const u32 high_extra = high_result(ctx);
                put(rt, frame.at(8u), high);
                put(rt, frame.at(0xCu), high_extra);
                put(rt, frame.at(0x90u), high);
                put(rt, frame.at(0x94u), high_extra);
                call(rt, ctx, 0x08C4653Cu, {maximum, word(rt, frame.at(8u)), word(rt, frame.at(0xCu))});
                put(rt, frame.at(4u), word(rt, frame.at(4u)) + 0x10u);
            } while (last != word(rt, frame.at(4u)));
        }
        give(ctx, word(rt, frame.at(0xA0u)));
        block += 0x200u;
        if (block == word(rt, frame.at(0xA0u))) break;
    }
}

} // namespace st_08AFB360
} // namespace gt::game

GT_DECOMP(0x08AFB360u, gt::game::st_08AFB360::func_08AFB360, gt::ReturnKind::Word);
GT_DECOMP(0x08AFBD74u, gt::game::st_08AFB360::func_08AFBD74, gt::ReturnKind::Word);
GT_DECOMP(0x08AFC970u, gt::game::st_08AFB360::func_08AFC970, gt::ReturnKind::Word);
GT_DECOMP(0x08AFE0C4u, gt::game::st_08AFB360::func_08AFE0C4, gt::ReturnKind::Word);
GT_DECOMP(0x08AFEC54u, gt::game::st_08AFB360::func_08AFEC54, gt::ReturnKind::Word);
GT_DECOMP(0x08AFF62Cu, gt::game::st_08AFB360::func_08AFF62C, gt::ReturnKind::Word);
GT_DECOMP(0x08AFFCF4u, gt::game::st_08AFB360::func_08AFFCF4, gt::ReturnKind::Word);
