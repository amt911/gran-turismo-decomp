// Main-session batch 3568: functions no route reaches, to be verified by formal proof (tools.equiv).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3568_p15 {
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

// out = a * (1 - t) + b * t, over three floats.

// Copies the 16 bytes at self to the third argument, then writes to the second the difference between the vector at
// self[0xD8]+0x24 and what func_08BAC284 makes from the object at self+0x20.
void func_08AFD67C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 copy = ctx.gpr[6];
    const u32 saved_s0 = ctx.gpr[16];
    const u32 saved_s1 = ctx.gpr[17];
    const u32 saved_s2 = ctx.gpr[18];
    ctx.gpr[18] = out;
    ctx.gpr[17] = frame.at(0x1Cu);
    ctx.gpr[16] = self;
    const u32 w1 = word(rt, self + 4u);
    const u32 w2 = word(rt, self + 8u);
    const u32 w0 = word(rt, self);
    const u32 w3 = word(rt, self + 0xCu);
    put(rt, copy + 4u, w1);
    put(rt, copy + 8u, w2);
    put(rt, copy, w0);
    put(rt, copy + 0xCu, w3);
    const u32 source = word(rt, self + 0xD8u);
    const u32 vector = source + 0x24u;
    put(rt, frame.at(0x10u), word(rt, vector));
    put(rt, frame.at(0x14u), word(rt, vector + 4u));
    put(rt, frame.at(0x18u), word(rt, vector + 8u));
    const GuestResult first = call_full(rt, ctx, 0x08BAE278u, {self, frame.at(0x10u)});
    put(rt, frame.at(0u), first.v0);
    put(rt, frame.at(4u), first.v1);
    put(rt, frame.at(0x30u), first.v0);
    put(rt, frame.at(0x34u), first.v1);
    const GuestResult second = call_full(rt, ctx, 0x08C45F80u, {self + 0x20u, frame.at(0u)});
    put(rt, frame.at(8u), second.v0);
    put(rt, frame.at(0x30u), second.v0);
    put(rt, frame.at(0x34u), second.v1);
    put(rt, frame.at(0xCu), second.v1);
    const u32 high = word(rt, second.v1 + 4u);
    const u32 low = word(rt, second.v1);
    call(rt, ctx, 0x08BAC284u, {frame.at(0x1Cu), low, high});
    call(rt, ctx, 0x08BAC428u, {out, word(rt, frame.at(8u)), frame.at(0x1Cu)});
    ctx.gpr[16] = saved_s0;
    ctx.gpr[17] = saved_s1;
    ctx.gpr[18] = saved_s2;
}

// When the mode at 0x08D69170 allows it and the 0x44-byte request builds, adds the caller's 8 bytes and third argument
// to it and submits it; answers 0 otherwise.

// Walks the linked entries (124 bytes each, next index at +0xE) of the list at self+0x2A4, counting down each one's
// byte +0x5B; an entry already at 0 is closed through func_08C3DD14, which answers the previous node.

// 1 when the 64-bit id at self is valid, its record is found, `kind` is 20 and the record's words +0x98/+0x9C are -1.

// Looks the entry up and converts its word +0xC (soft double) times `scale` to a 64-bit integer, optionally rounded
// by func_08ADCF48; -1 when there is no entry.
void func_08ADD114(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 adjust = ctx.gpr[6];
    const u32 mode = ctx.gpr[7];
    const float scale = ctx.fpr[12];
    const u32 saved_s0 = ctx.gpr[16];
    const u32 saved_s1 = ctx.gpr[17];
    const u32 saved_s2 = ctx.gpr[18];
    const u32 saved_s3 = ctx.gpr[19];
    const u32 saved_s4 = ctx.gpr[20];
    const float saved_f20 = ctx.fpr[20];
    ctx.gpr[19] = adjust;
    ctx.gpr[20] = mode;
    ctx.fpr[20] = scale;
    const u32 entry = call(rt, ctx, 0x08ADBE98u, {ctx.gpr[4], ctx.gpr[5], 0u});
    ctx.gpr[18] = entry;
    u32 low = 0xFFFFFFFFu;
    u32 high = 0xFFFFFFFFu;
    if (entry != 0u) {
        const GuestResult value = call_full(rt, ctx, 0x08B71CE0u, {word(rt, entry + 0xCu)});
        ctx.gpr[16] = value.v0;
        ctx.gpr[17] = value.v1;
        const GuestResult factor = call_full(rt, ctx, 0x08B70F28u, {}, {scale});
        const GuestResult product = call_full(rt, ctx, 0x08B71394u, {value.v0, value.v1, factor.v0, factor.v1});
        const GuestResult integer = call_full(rt, ctx, 0x08B6F300u, {product.v0, product.v1});
        low = integer.v0;
        high = integer.v1;
        if (adjust != 0u) {
            low = call(rt, ctx, 0x08ADCF48u, {entry, ctx.gpr[5], integer.v0, integer.v1, mode});
            high = static_cast<u32>(static_cast<s32>(low) >> 31);
        }
    }
    ctx.gpr[2] = low;
    ctx.gpr[3] = high;
    ctx.fpr[20] = saved_f20;
    ctx.gpr[16] = saved_s0;
    ctx.gpr[17] = saved_s1;
    ctx.gpr[18] = saved_s2;
    ctx.gpr[19] = saved_s3;
    ctx.gpr[20] = saved_s4;
}

// Per-update step: keeps the new value at +0x84, accumulates its change at +0x8C and, past the thresholds, writes the
// clamped fraction (value * 64, truncated, / 64) to +0x88.

} // namespace
} // namespace new_batch_main_3568_p15
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3568_p15::name, gt::ReturnKind::kind)
NEWM(0x08AFD67Cu, func_08AFD67C, Word);
NEWM(0x08ADD114u, func_08ADD114, DoubleWord);
