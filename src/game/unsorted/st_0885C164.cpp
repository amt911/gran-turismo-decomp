// Structured rewrites of functions from 0885C164 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0885C164 {

using namespace gt::game::structured;

// Tail call to 0x0885D52C with record `index` (a1, 0x188 bytes each) of the array at **a0; also passes index * 8 and *a0.
void func_0885C164(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 owner = word(rt, object);
    const u32 record = word(rt, owner) + index * 0x188u;
    give(ctx, index * 0x38u);
    tail_call(ctx, 0x0885D52Cu, {record, index * 8u, owner});
}

// Tail call to 0x0885D9E4 with record `index` (a1, 0x188 bytes each) of the array at **a0; also passes index * 8 and *a0.
void func_0885C290(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 owner = word(rt, object);
    const u32 record = word(rt, owner) + index * 0x188u;
    give(ctx, index * 0x38u);
    tail_call(ctx, 0x0885D9E4u, {record, index * 8u, owner});
}

// Advances the timer object (a0) to the 64-bit tick count a2:a3, converted to seconds (ticks * 0.001). Keeps the start (+0x8458) or elapsed
// time (+0x8450), calls the callback (+0x30) with {8 or 7, whole seconds} when a countdown second changes, and updates the time left (+0x844C).
void func_088932A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 tick_lo = argument(ctx, 2);
    const u32 tick_hi = argument(ctx, 3);
    GuestFrame frame(ctx, 0x150u);
    const Saved saved(rt, ctx, frame, {{17u, 0x134u}, {16u, 0x130u}, {18u, 0x138u}, {31u, 0x13Cu}});
    put_float(rt, frame.at(0x140u), float_argument(ctx, 8u));  // the caller's f20
    float ticks;
    if (signed_of(call(rt, ctx, 0x08B6EE4Cu, {tick_lo, tick_hi, 0u, 0u})) > 0) {
        ticks = call_float(rt, ctx, 0x08B6EF68u, {tick_lo, tick_hi});
    } else {
        const float half = call_float(rt, ctx, 0x08B6EF68u, {(tick_lo & 1u) | ((tick_hi << 31) | (tick_lo >> 1)), tick_hi >> 1});
        ticks = half + half;
    }
    const u32 at_time = object + 0x8454u;
    const u32 at_start = object + 0x8458u;
    const u32 at_elapsed = object + 0x8450u;
    const u32 at_active = object + 0x8448u;
    const u32 at_end = object + 0x845Cu;
    const u32 at_left = object + 0x844Cu;
    const u32 at_count = object + 0x8460u;
    const float now = psp_mul(ticks, float_of(0x3A83126Fu));
    if (float_at(rt, at_time) == 0.0f) put_float(rt, at_start, now);
    else put_float(rt, at_elapsed, now - float_at(rt, at_start));
    const u32 callback = word(rt, object + 0x30u);
    put_float(rt, at_time, now);
    give(ctx, 0x10000u);
    if (callback == 0u) return;
    const u32 active = u8_at(rt, at_active);
    give(ctx, active);
    if (active == 0u) return;
    const u32 count = word(rt, at_count);
    if (count != 0u) {
        const float step = psp_mul(static_cast<float>(signed_of(count)), float_of(0x3A83126Fu));
        const u32 left = static_cast<u32>(gt::trunc_word(float_at(rt, at_left) - step));
        const u32 remaining = static_cast<u32>(gt::trunc_word((float_at(rt, at_end) - now) - step));
        if (left != remaining && signed_of(left) < 4 && signed_of(left) > 0) {
            put(rt, frame.at(0u), 8u);
            put(rt, frame.at(8u), left);
            give(ctx, 8u);
            call(rt, ctx, callback, {word(rt, object + 0x34u), frame.at(0u), callback});
        }
    }
    const float remaining_time = float_at(rt, at_end) - now;
    const u32 whole_left = static_cast<u32>(gt::trunc_word(float_at(rt, at_left)));
    const u32 whole_remaining = static_cast<u32>(gt::trunc_word(remaining_time));
    if (whole_left != whole_remaining && signed_of(whole_left) < 4 && signed_of(whole_left) > 0) {
        const u32 handler = word(rt, object + 0x30u);
        const u32 target = word(rt, object + 0x34u);
        put(rt, frame.at(0x98u), 7u);
        put(rt, frame.at(0xA0u), whole_left);
        call_pointer(rt, ctx, handler, {target, frame.at(0x98u), whole_left});
    }
    put_float(rt, at_left, remaining_time);
    if (remaining_time <= 0.0f) {
        put_float(rt, at_left, 0.0f);
        put8(rt, at_active, 0u);
    }
    give(ctx, object + 0x10000u);
}

// When the virtual 0x20 of self (a0) returns nonzero, ends in 0x0889AB24(self + 0x28, a2, byte a1[0x25]) with f12 = float a1[0x1C].
void func_0889DB3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x10u);
        call_virtual(rt, ctx, self, 0x20u, {self});
    }
    if (given(ctx) == 0u) return;
    // A call, not tail_call: the float argument has to be set too.
    call(rt, ctx, 0x0889AB24u, {self + 0x28u, value, u8_at(rt, source + 0x25u)}, {float_at(rt, source + 0x1Cu)});
}

} // namespace st_0885C164
} // namespace gt::game

GT_DECOMP(0x0885C164u, gt::game::st_0885C164::func_0885C164, gt::ReturnKind::Word);
GT_DECOMP(0x0885C290u, gt::game::st_0885C164::func_0885C290, gt::ReturnKind::Word);
GT_DECOMP(0x088932A0u, gt::game::st_0885C164::func_088932A0, gt::ReturnKind::Word);
GT_DECOMP(0x0889DB3Cu, gt::game::st_0885C164::func_0889DB3C, gt::ReturnKind::Word);
