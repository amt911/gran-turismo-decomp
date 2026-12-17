// Main-session batch 3568: functions no route reaches, to be verified by formal proof (tools.equiv).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3568_p3 {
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
void func_088DAC34(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 saved_s0 = ctx.gpr[16];
    ctx.gpr[16] = self;
    u32 left = 0u;
    if (call(rt, ctx, 0x088DAA84u, {self}) == 0u) {
        const GuestResult now = call_full(rt, ctx, 0x088D9C70u, {self});
        const u32 record = word(rt, self + 0x130u);
        const u32 low = word(rt, record + 0x38u);
        const u32 high = word(rt, record + 0x3Cu);
        if ((low | high) == 0u) {
            left = 60000u;
        } else if (now.v1 < high || (now.v1 == high && now.v0 < low)) {
            const u32 difference = low - now.v0;
            const u32 borrow = low < difference ? 1u : 0u;
            const u32 difference_high = high - now.v1 - borrow;
            left = (difference_high != 0u || 60000u < difference) ? 60000u : difference;
        }
    }
    ctx.gpr[16] = saved_s0;
    ctx.gpr[2] = left;
    ctx.gpr[3] = 0u;
}

// out = a * (1 - t) + b * t, over three floats.

// Copies the 16 bytes at self to the third argument, then writes to the second the difference between the vector at
// self[0xD8]+0x24 and what func_08BAC284 makes from the object at self+0x20.

// When the mode at 0x08D69170 allows it and the 0x44-byte request builds, adds the caller's 8 bytes and third argument
// to it and submits it; answers 0 otherwise.
void func_08ACBD20(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x70u);
    const u32 self = ctx.gpr[4];
    const u32 data = ctx.gpr[5];
    const u32 extra = ctx.gpr[6];
    const u32 saved_s1 = ctx.gpr[17];
    const u32 saved_s2 = ctx.gpr[18];
    const u32 saved_s3 = ctx.gpr[19];
    const u32 saved_s4 = ctx.gpr[20];
    const u32 request = frame.at(0xCu);
    ctx.gpr[17] = self;
    ctx.gpr[18] = data;
    ctx.gpr[19] = extra;
    ctx.gpr[20] = request;
    u32 result = 0u;
    bool allowed = call(rt, ctx, 0x08B31990u, {0x08D69170u}) != 0u;
    if (!allowed) allowed = call(rt, ctx, 0x08B327ACu, {0x08D69170u, 2u}) != 0u;
    if (allowed && call(rt, ctx, 0x08ACB910u, {self, request}) != 0u) {
        put(rt, frame.at(0x3Cu), 5u);
        put(rt, frame.at(8u), 0u);
        put(rt, frame.at(0u), 0u);
        put(rt, frame.at(4u), 0u);
        if (data != 0u) call(rt, ctx, 0x08B7C830u, {frame.at(0u), data, 8u});
        put(rt, frame.at(8u), extra);
        put(rt, frame.at(0x40u), frame.at(0u));
        result = call(rt, ctx, 0x08ACBC78u, {self, request});
    }
    ctx.gpr[2] = result;
    ctx.gpr[17] = saved_s1;
    ctx.gpr[18] = saved_s2;
    ctx.gpr[19] = saved_s3;
    ctx.gpr[20] = saved_s4;
}

// Walks the linked entries (124 bytes each, next index at +0xE) of the list at self+0x2A4, counting down each one's
// byte +0x5B; an entry already at 0 is closed through func_08C3DD14, which answers the previous node.

// 1 when the 64-bit id at self is valid, its record is found, `kind` is 20 and the record's words +0x98/+0x9C are -1.
void func_089343A8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x100u);
    const u32 self = ctx.gpr[4];
    const u32 kind = ctx.gpr[5];
    const u32 saved_s0 = ctx.gpr[16];
    const u32 saved_s1 = ctx.gpr[17];
    ctx.gpr[16] = self;
    ctx.gpr[17] = kind;
    u32 answer = 0u;
    {
        const u32 manager = call(rt, ctx, 0x089363FCu, {self});
        const u32 low = word(rt, self);
        const u32 high = word(rt, self + 4u);
        call(rt, ctx, 0x08936584u, {manager, ctx.gpr[5], low, high, frame.at(0u)});
    }
    const u32 id_low = word(rt, frame.at(0u));
    const u32 id_high = word(rt, frame.at(4u));
    if (id_low != 0xFFFFFFFFu || id_high != id_low) {
        const u32 manager = call(rt, ctx, 0x089363FCu);
        const u32 low = word(rt, frame.at(0u));
        const u32 high = word(rt, frame.at(4u));
        if (call(rt, ctx, 0x089368DCu, {manager, ctx.gpr[5], low, high}) != 0u) {
            const u32 owner = call(rt, ctx, 0x089363FCu);
            const u32 again_low = word(rt, frame.at(0u));
            const u32 again_high = word(rt, frame.at(4u));
            call(rt, ctx, 0x08936584u, {owner, ctx.gpr[5], again_low, again_high, frame.at(0x20u)});
            if (kind == 20u && word(rt, frame.at(0xB8u)) == 0xFFFFFFFFu && word(rt, frame.at(0xBCu)) == 0xFFFFFFFFu) {
                answer = 1u;
            }
        }
    }
    ctx.gpr[2] = answer;
    ctx.gpr[16] = saved_s0;
    ctx.gpr[17] = saved_s1;
}

// Looks the entry up and converts its word +0xC (soft double) times `scale` to a 64-bit integer, optionally rounded
// by func_08ADCF48; -1 when there is no entry.

// Per-update step: keeps the new value at +0x84, accumulates its change at +0x8C and, past the thresholds, writes the
// clamped fraction (value * 64, truncated, / 64) to +0x88.

} // namespace
} // namespace new_batch_main_3568_p3
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3568_p3::name, gt::ReturnKind::kind)
NEWM(0x088DAC34u, func_088DAC34, DoubleWord);
NEWM(0x08ACBD20u, func_08ACBD20, Word);
NEWM(0x089343A8u, func_089343A8, Word);
