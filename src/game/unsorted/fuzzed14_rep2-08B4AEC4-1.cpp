// Main-session batch 3568: functions no route reaches, to be verified by formal proof (tools.equiv).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3568_f14 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_full(rt, ctx, target, arguments).v0;
}
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }
u32 trunc_to_word(float value) {
    if (std::isnan(value)) return 0x7FFFFFFFu;
    const double t = std::trunc(static_cast<double>(value));
    if (t >= 2147483647.0) return 0x7FFFFFFFu;
    if (t <= -2147483648.0) return 0x80000000u;
    return static_cast<u32>(static_cast<s32>(t));
}
void copy_vector(Runtime &rt, u32 to, u32 from) {
    const u32 z = word(rt, from + 8u);
    const u32 x = word(rt, from);
    const u32 y = word(rt, from + 4u);
    put(rt, to + 8u, z);
    put(rt, to, x);
    put(rt, to + 4u, y);
}

// Once func_089A8EA8 agrees: with no current element (index < 0) the virtual +0x140 runs; with an element whose two
// floats +8 and +0xC are both positive, virtual +0x13C runs and then virtual +0x144 with the element.

// The 64-bit time left until the deadline at self[0x130][0x38], capped at 60000; 0 once reached or when
// func_088DAA84 answers non-zero; 60000 with no deadline.

// The original moves these vectors with lwc1/swc1: each word goes through a float register.
void put_float_bits(Runtime &rt, u32 address, float value) { put(rt, address, std::bit_cast<u32>(value)); }
void copy_float_vector(Runtime &rt, u32 to, u32 from) {
    const float z = float_at(rt, from + 8u);
    const float x = float_at(rt, from);
    const float y = float_at(rt, from + 4u);
    put_float_bits(rt, to + 8u, z);
    put_float_bits(rt, to, x);
    put_float_bits(rt, to + 4u, y);
}

// out = a * (1 - t) + b * t, over three floats.
void func_08B4AEC4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    const u32 out = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    const u32 saved_s0 = ctx.gpr[16];
    const u32 saved_s1 = ctx.gpr[17];
    const float saved_f20 = ctx.fpr[20];
    const u32 saved_ra = ctx.gpr[31];
    const float t = ctx.fpr[12];
    // The original stores its saved registers into the frame before its first call (s0 at 0x30, s1 at 0x34,
    // ra at 0x38, f20 at 0x40); memory at the call must show them.
    put(rt, frame.at(0x40u), std::bit_cast<u32>(saved_f20));
    put(rt, frame.at(0x38u), saved_ra);
    put(rt, frame.at(0x34u), saved_s1);
    put(rt, frame.at(0x30u), saved_s0);
    ctx.fpr[20] = t;
    ctx.gpr[17] = out;
    ctx.gpr[16] = second;
    copy_float_vector(rt, frame.at(0xCu), first);
    call_full(rt, ctx, 0x08B4A5E8u, {frame.at(0xCu)}, {1.0f - t});
    copy_float_vector(rt, frame.at(0u), second);
    call_full(rt, ctx, 0x08B4A5E8u, {frame.at(0u)}, {t});
    const float x = float_at(rt, frame.at(0xCu));
    const float y = float_at(rt, frame.at(0x10u));
    put_float_bits(rt, frame.at(0x18u), x);
    const float z = float_at(rt, frame.at(0x14u));
    put_float_bits(rt, frame.at(0x1Cu), y);
    put_float_bits(rt, frame.at(0x20u), z);
    call(rt, ctx, 0x08B4AA34u, {frame.at(0x18u), frame.at(0x18u), frame.at(0u)});
    const float result_y = float_at(rt, frame.at(0x1Cu));
    const float result_z = float_at(rt, frame.at(0x20u));
    const float result_x = float_at(rt, frame.at(0x18u));
    put_float_bits(rt, out + 4u, result_y);
    put_float_bits(rt, out, result_x);
    put_float_bits(rt, out + 8u, result_z);
    ctx.fpr[0] = result_x;
    // The epilogue reloads from the frame: the stores through out (or a callee) may have changed the save slots.
    ctx.gpr[31] = word(rt, frame.at(0x38u));
    ctx.gpr[17] = word(rt, frame.at(0x34u));
    ctx.gpr[16] = word(rt, frame.at(0x30u));
    ctx.fpr[20] = float_at(rt, frame.at(0x40u));
}

// Copies the 16 bytes at self to the third argument, then writes to the second the difference between the vector at
// self[0xD8]+0x24 and what func_08BAC284 makes from the object at self+0x20.

// When the mode at 0x08D69170 allows it and the 0x44-byte request builds, adds the caller's 8 bytes and third argument
// to it and submits it; answers 0 otherwise.

// Walks the linked entries (124 bytes each, next index at +0xE) of the list at self+0x2A4, counting down each one's
// byte +0x5B; an entry already at 0 is closed through func_08C3DD14, which answers the previous node.

// 1 when the 64-bit id at self is valid, its record is found, `kind` is 20 and the record's words +0x98/+0x9C are -1.

// Looks the entry up and converts its word +0xC (soft double) times `scale` to a 64-bit integer, optionally rounded
// by func_08ADCF48; -1 when there is no entry.

// Per-update step: keeps the new value at +0x84, accumulates its change at +0x8C and, past the thresholds, writes the
// clamped fraction (value * 64, truncated, / 64) to +0x88.

} // namespace
} // namespace new_batch_main_3568_f14
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3568_f14::name, gt::ReturnKind::kind)
NEWM(0x08B4AEC4u, func_08B4AEC4, Word);
