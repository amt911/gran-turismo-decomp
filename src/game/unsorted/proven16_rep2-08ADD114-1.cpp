// Main-session batch 3568: functions no route reaches, to be verified by formal proof (tools.equiv).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3568_p16 {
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

// When the mode at 0x08D69170 allows it and the 0x44-byte request builds, adds the caller's 8 bytes and third argument
// to it and submits it; answers 0 otherwise.

// Walks the linked entries (124 bytes each, next index at +0xE) of the list at self+0x2A4, counting down each one's
// byte +0x5B; an entry already at 0 is closed through func_08C3DD14, which answers the previous node.

// 1 when the 64-bit id at self is valid, its record is found, `kind` is 20 and the record's words +0x98/+0x9C are -1.

// Looks the entry up and converts its word +0xC (soft double) times `scale` to a 64-bit integer, optionally rounded
// by func_08ADCF48; -1 when there is no entry.
void func_08ADD114(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x0Cu), ctx.gpr[19]);
    ctx.gpr[19] = ctx.gpr[6];
    put(rt, frame.at(0x10u), ctx.gpr[20]);
    ctx.gpr[20] = ctx.gpr[7];
    put(rt, frame.at(0x08u), ctx.gpr[18]);
    put_float(rt, frame.at(0x20u), ctx.fpr[20]);
    ctx.fpr[20] = ctx.fpr[12];
    put(rt, frame.at(0x14u), ctx.gpr[31]);
    put(rt, frame.at(0x04u), ctx.gpr[17]);
    put(rt, frame.at(0x00u), ctx.gpr[16]);
    ctx.gpr[18] = call(rt, ctx, 0x08ADBE98u, {ctx.gpr[4], ctx.gpr[5], 0u});
    u32 low = 0xFFFFFFFFu;
    u32 high = 0xFFFFFFFFu;
    if (ctx.gpr[18] != 0u) {
        const GuestResult value = call_full(rt, ctx, 0x08B71CE0u, {word(rt, ctx.gpr[18] + 0xCu)});
        ctx.gpr[16] = value.v0;
        ctx.gpr[17] = value.v1;
        const GuestResult factor = call_full(rt, ctx, 0x08B70F28u, {}, {ctx.fpr[20]});
        const GuestResult product =
            call_full(rt, ctx, 0x08B71394u, {ctx.gpr[16], ctx.gpr[17], factor.v0, factor.v1});
        const GuestResult integer = call_full(rt, ctx, 0x08B6F300u, {product.v0, product.v1});
        low = integer.v0;
        high = integer.v1;
        if (ctx.gpr[19] != 0u) {
            // The original leaves a1 as func_08B6F300 left it.
            low = call(rt, ctx, 0x08ADCF48u, {ctx.gpr[18], integer.a1, integer.v0, integer.v1, ctx.gpr[20]});
            high = static_cast<u32>(static_cast<s32>(low) >> 31);
        }
    }
    ctx.gpr[2] = low;
    ctx.gpr[3] = high;
    ctx.gpr[31] = word(rt, frame.at(0x14u));
    ctx.gpr[20] = word(rt, frame.at(0x10u));
    ctx.gpr[19] = word(rt, frame.at(0x0Cu));
    ctx.gpr[18] = word(rt, frame.at(0x08u));
    ctx.gpr[17] = word(rt, frame.at(0x04u));
    ctx.gpr[16] = word(rt, frame.at(0x00u));
    ctx.fpr[20] = float_at(rt, frame.at(0x20u));
}

// Per-update step: keeps the new value at +0x84, accumulates its change at +0x8C and, past the thresholds, writes the
// clamped fraction (value * 64, truncated, / 64) to +0x88.

} // namespace
} // namespace new_batch_main_3568_p16
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3568_p16::name, gt::ReturnKind::kind)
NEWM(0x08ADD114u, func_08ADD114, DoubleWord);
