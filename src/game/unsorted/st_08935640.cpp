// Structured rewrites of functions from 08935640 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08935640 {

using namespace gt::game::structured;

namespace {

// One FPU operation each, kept out of line so the original's `fs op ft` order decides which NaN comes out.
[[gnu::noinline]] static float mul_r157(float fs, float ft) { return psp_mul(fs, ft); }
[[gnu::noinline]] static float add_r157(float fs, float ft) { return fs + ft; }
[[gnu::noinline]] static float sub_r157(float fs, float ft) { return fs - ft; }
[[gnu::noinline]] static float div_r157(float fs, float ft) { return fs / ft; }

} // namespace

// Writes the text a2 into entry a1 of the table at owner (a0): the entry's word +0x10 (or -1 when out of range) is tried
// under the owner's lock (0x08B344E0) with 0x0893A61C; a zero answer copies the text and commits with 0x0893A4AC.
// Returns the table's writer handle at +0xC, or 0 when the index is past the count.
void func_08938984(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 text = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 table = word(rt, owner + 4u);
    const u32 count = word(rt, table + 8u);
    if (index >= count) {
        give_pair(ctx, 0u, table);
        return;
    }
    const u32 writer = word(rt, table + 0xCu);
    u32 record = 0xFFFFFFFFu;
    if (signed_of(index) >= 0 && signed_of(index) < signed_of(count)) record = word(rt, table + index * 8u + 0x10u);
    const u32 lock = owner + 0x3Cu;
    const u32 slot = owner + 0x28u;
    call(rt, ctx, 0x08B344E0u, {lock});
    if (call(rt, ctx, 0x0893A61Cu, {slot, record, index, text}) == 0u) {
        const u32 table_now = word(rt, owner + 4u);
        const u32 entry = table_now + index * 8u;
        const u32 target = word(rt, owner + 0x24u) + word(rt, entry + 0x14u);
        if ((u16_at(rt, table_now + 4u) & 1u) != 0u) {
            call(rt, ctx, 0x08938940u, {owner, target, text});
        } else {
            call(rt, ctx, 0x08B79A88u, {text, target, writer});
        }
        call(rt, ctx, 0x0893A4ACu, {slot, record, index, text});
    }
    call(rt, ctx, 0x08B3457Cu, {lock});
    give(ctx, writer);
}

// Sets up the state (self+8) from the parameter table (self+0xC) at a scale (f12) capped by the table's float +0x1360:
// scaled vectors, a clamped rate and its angle, the four records of 0x08955300 and two more scaled floats.
void func_08940610(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float requested = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 table = word(rt, self + 0xCu);
    float scale = float_at(rt, table + 0x1360u);
    const u32 state = word(rt, self + 8u);
    if (!(scale < requested)) scale = requested;
    put(rt, state + 0x6F8u, 0u);
    put(rt, state + 0x6F0u, 0u);
    put(rt, state + 0x6F4u, 0u);
    put(rt, state + 0x6E4u, 0u);
    put(rt, state + 0x6E8u, 0u);
    put(rt, state + 0x6ECu, 0u);
    for (u32 axis = 0u; axis < 3u; ++axis) {
        put_float(rt, state + 0x6CCu + axis * 4u, mul_r157(scale, float_at(rt, state + 0x1Cu + axis * 4u)));
    }
    put(rt, state + 0x6D8u, word(rt, state + 0x704u));
    const u32 group = table + 0x270u;
    put_float(rt, state + 0x6DCu, scale);
    call(rt, ctx, 0x0894020Cu, {self}, {scale});
    const u32 handle = call(rt, ctx, 0x0895DD80u, {self, 0u}, {scale});
    call(rt, ctx, 0x0895DCACu, {self, handle});

    const u32 kind = u8_at(rt, state + 0x5F8u);
    const float ratio = float_at(rt, table + 0x2F0u + kind * 4u);
    put_float(rt, state + 0x5F0u, 1.0f);
    put_float(rt, state + 0x590u, mul_r157(scale, ratio));
    call(rt, ctx, 0x0895BBD8u, {group, state + 0x590u, state + 0x5F0u});

    // Keep the rate between the table's two limits (rpm, turned into radians per second).
    const float per_rpm = float_of(0x3DD67750u);
    const u32 lower_rpm = u16_at(rt, table + 0x23Eu);
    float rate = float_at(rt, state + 0x590u);
    const float lower = static_cast<float>(signed_of(lower_rpm)) * per_rpm;
    if (rate < lower) {
        rate = lower;
        put_float(rt, state + 0x590u, lower);
    } else {
        const float upper = static_cast<float>(signed_of(u16_at(rt, table + 0x23Cu))) * per_rpm;
        if (upper < rate) {
            rate = upper;
            put_float(rt, state + 0x590u, upper);
        }
    }
    put8(rt, state + 0x57Au, 0u);
    const u32 rpm = static_cast<u32>(gt::trunc_word(mul_r157(rate, 60.0f) / float_of(0x40C90FDBu)));
    put16(rt, state + 0x58Eu, rpm);
    if (!(float_at(rt, table + 0x26Cu) == 0.0f)) {
        put16(rt, state + 0x588u, rpm);
        if (0.0f < float_at(rt, table + 0x258u)) put16(rt, state + 0x58Au, rpm);
        const u32 current = static_cast<u32>(s16_at(rt, state + 0x58Eu));
        const float curve = call_float(rt, ctx, 0x0894C240u, {table + 0x170u, current, current, frame.at(0u)});
        const u32 current_half = u16_at(rt, state + 0x58Eu);
        put_float(rt, state + 0x5A4u, curve);
        put_float(rt, state + 0x584u, 1.0f);
        put16(rt, state + 0x58Cu, current_half);
        put_float(rt, state + 0x5A0u, 0.0f);
        put_float(rt, state + 0x59Cu, 1.0f);
        put8(rt, state + 0x57Bu, 0u);
    }
    put8(rt, state + 0x5F9u, 1u);
    put_float(rt, state + 0x5ECu, 1.0f);
    put8(rt, state + 0x732u, 0xFFFFFFFFu);
    put_float(rt, state + 0x6C4u, scale);
    put(rt, state + 0x6C8u, 0u);
    put8(rt, state + 0x733u, 0u);
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 record = call(rt, ctx, 0x08955300u, {self, index});
        put_float(rt, record + 0x30u, scale);
        put_float(rt, record + 0x34u, scale);
    }
    for (u32 index = 0u; index < 2u; ++index) {
        const u32 overridden = u8_at(rt, group + 4u);
        float value = float_at(rt, group + 0xB0u + index * 4u);
        if (overridden != 0u) value = float_at(rt, group + u8_at(rt, group + 2u) * 4u + 0xB0u);
        put_float(rt, state + 0x5FCu + index * 4u, mul_r157(scale, value));
    }
    const u32 layout = u8_at(rt, table + 0x52u);
    give(ctx, 8u);
    if (layout == 8u) call(rt, ctx, 0x08954AECu, {self});
    call(rt, ctx, 0x08957B30u, {self});
    call(rt, ctx, 0x0895F41Cu, {self});
}

} // namespace st_08935640
} // namespace gt::game

GT_DECOMP(0x08938984u, gt::game::st_08935640::func_08938984, gt::ReturnKind::Word);
GT_DECOMP(0x08940610u, gt::game::st_08935640::func_08940610, gt::ReturnKind::Word);
