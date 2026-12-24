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

// Per-frame pass over the list self[0x58][0x10] (a0 = self, a1 = flag byte): virtual 0xA8 of self[0xB04] fills four 0x10-byte entries;
// when some entry's first float is above 0, links a stack record into self[0xB88][0x68] and draws each element whose entry is lit.
void func_0889B810(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    GuestFrame frame(ctx, 0xA0u);
    const u32 holder = word(rt, self + 0x58u);
    put(rt, frame.at(0x50u), flag);
    give(ctx, holder);
    if (holder == 0u) return;
    const u32 list = word(rt, holder + 0x10u);
    if (list == 0u) return;
    const u32 objects = word(rt, self + 0xB88u);
    give(ctx, objects);
    if (objects == 0u) return;
    const u32 entries = frame.at(0xCu);
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 entry = entries + index * 0x10u;
        put(rt, entry, 0u);
        put_float(rt, entry + 4u, 1.0f);
        put(rt, entry + 8u, 0u);
        put8(rt, entry + 0xCu, 0u);
    }
    u32 lit = 0u;
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 object = word(rt, self + 0xB04u);
        call_virtual(rt, ctx, object, 0xA8u, {object, entries + index * 0x10u, index});
        if (0.0f < float_at(rt, entries + index * 0x10u)) lit = 1u;
    }
    if (lit == 0u) return;
    const u32 owner = word(rt, word(rt, self + 0xB88u) + 0x68u);
    const u32 record = frame.at(0u);
    put(rt, record, 0x08CC2260u);
    put(rt, record + 4u, owner);
    put(rt, record + 8u, 0u);
    put(rt, owner + 4u, record);
    s32 count = s32_at(rt, list + 0x38u);
    u32 offset = 0u;
    for (s32 index = 0; index < count; ++index, offset += 0x18u) {
        const u32 entry = entries + (static_cast<u32>(index) & 3u) * 0x10u;
        const float height = float_at(rt, entry);
        if (height <= 0.0f) continue;
        const u32 element = word(rt, list + 0x3Cu) + offset;
        call(rt, ctx, 0x08B569A0u);
        call_float(rt, ctx, 0x08B56364u, {}, {float_at(rt, element), float_at(rt, element + 4u), float_at(rt, element + 8u)});
        const float raw = call_float(rt, ctx, 0x08B66D54u, {}, {float_at(rt, element + 0x10u)});
        const float angle = psp_mul(raw, 180.0f) / float_of(0x40490FDBu) - 90.0f;
        const float other = call_float(rt, ctx, 0x08B66FBCu, {}, {float_at(rt, element + 0xCu), float_at(rt, element + 0x14u)});
        call_float(rt, ctx, 0x08B5606Cu, {}, {psp_mul(other, 180.0f) / float_of(0x40490FDBu)});
        float scale;
        if (flag == 0u) {
            call_float(rt, ctx, 0x08B56128u, {}, {angle});
            call_float(rt, ctx, 0x08B55FB0u, {}, {float_at(rt, entry + 8u)});
            scale = float_at(rt, 0x08CE2FE0u + 8u);
        } else {
            scale = float_at(rt, 0x08CE2FE0u + 0xCu);
        }
        const float size = psp_mul(scale, float_at(rt, entry + 4u));
        call_float(rt, ctx, 0x08B562E0u, {}, {size, size, size});
        put_float(rt, record + 8u, height);
        put_float(rt, owner + 0x1Cu, height);
        call(rt, ctx, 0x08B54FB8u, {0x6Du});
        call(rt, ctx, 0x08AFA170u, {word(rt, self + 0xB88u), word(rt, self + 0xB8Cu + flag * 4u), 0u, 0u});
        call(rt, ctx, 0x08B58874u, {0x6Du});
        call(rt, ctx, 0x08B56940u);
        count = s32_at(rt, list + 0x38u);
    }
    put(rt, owner + 4u, 0u);
    put(rt, record, 0x08CC2260u);
    call(rt, ctx, 0x08AF86DCu, {record});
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
GT_DECOMP(0x0889B810u, gt::game::st_0885C164::func_0889B810, gt::ReturnKind::Word);
GT_DECOMP(0x0889DB3Cu, gt::game::st_0885C164::func_0889DB3C, gt::ReturnKind::Word);
