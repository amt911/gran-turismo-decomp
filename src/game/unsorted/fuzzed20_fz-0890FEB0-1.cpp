// New batch, main session 2096: functions that mismatched the gate in an earlier draft or were skipped twice as too hard,
// redrafted from the asm (tools.disasm). Structured C: named locals, G[n] only at the call boundary, delay slots read as
// "runs before the call/branch". Draft only: the differential gate decides.
// 0x08B1E618 and 0x089BC7E4 are not here: both walk C++ containers whose node/refcount ownership the asm alone does not
// settle (the same reason 0x08B1E618 was left out of batch 1930).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_2096_f20 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A call whose callee leaves v1 / f0 worth keeping (or takes floats in $f12..); afterwards v0 / v1 / f0 are the callee's.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
u32 unsigned_byte(Runtime &rt, u32 a) { return rt.memory().load8(a); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// ---------------------------------------------------------------------------------------------------------------------
// 0x088EE9A4 (185 insns): constructor of a large object (self = a0): vtable, four allocated members, the two 0x90-byte records
// of the pool at +0x218, the pointer / table / flag blocks and the four-record arrays at the end. No argument is read past a0.

// ---------------------------------------------------------------------------------------------------------------------
// 0x08B05084 (187 insns): the object constructor. Fills a block of 0x120 bytes from the allocator with its links and
// defaults, calls its seven sub-initialisers, writes the two global-table pointers and tail-calls the registration with
// `a1` (or 0x60 when the caller passed none). Frame 0x40.
// Stack slots of the original: 0 = (a3 ? a3<<2 : 0x100), 4 = (a3 ? a3 : 0x40), 8 = the caller's a1.

// ---------------------------------------------------------------------------------------------------------------------
// 0x088C9088 (207 insns): builds the 20-entry table at self+0x8E4 from the two procedural parameters (a1 selects the detail
// level through 0x088D2C30, f12 is the radius) and the four generated vectors: it writes 20 records of six floats.
// Returns 0x28 (the loop bound the original leaves in v0). Frame 0xD0.

// ---------------------------------------------------------------------------------------------------------------------
// 0x0890FEB0 (208 insns): per-frame update of a camera-like object (self = a0, out = a1, obj = a2 with a vtable).
// The float argument (f12) is kept across the calls. Frame 0x80.
void func_0890FEB0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x80u);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 obj = ctx.gpr[6];
    const float fa = ctx.fpr[12];

    const u32 state = call_indirect(rt, ctx, word(rt, word(rt, obj) + 0x24u), {obj}, {fa}).v0;
    const s32 st = signed_byte(rt, self + 0x28u);
    const u32 old80 = word(rt, self + 0x80u);
    put(rt, self + 0x80u, state);

    bool rebuild;
    if (st < 0) {
        put8(rt, self + 0x28u, 0);
        rebuild = true;
    } else {
        rebuild = state != old80;
    }

    // `sw $v0/$a0, 0x30($sp)` on both paths: a0 = self + 0x70 (the delay slot of the compare), reloaded for 0x08AB8930 below
    put(rt, frame.at(0x30u), self + 0x70u);

    if (rebuild) {
        put_float(rt, self + 0x58u, float_at(rt, self + 0x30u));
        put_float(rt, self + 0x5Cu, float_at(rt, self + 0x34u));
        put_float(rt, self + 0x60u, float_at(rt, self + 0x38u));
        put_float(rt, self + 0x64u, float_at(rt, self + 0x3Cu));
        put_float(rt, self + 0x68u, float_at(rt, self + 0x40u));
        put_float(rt, self + 0x6Cu, float_at(rt, self + 0x44u));
        put_float(rt, self + 0x70u, float_at(rt, self + 0x48u));
        put_float(rt, self + 0x74u, float_at(rt, self + 0x4Cu));
        put_float(rt, self + 0x78u, float_at(rt, self + 0x50u));
        put_float(rt, self + 0x7Cu, float_at(rt, self + 0x54u));

        const u32 ub = unsigned_byte(rt, self + 0x28u);
        const s32 ramp_flag = signed_byte(rt, self + 0x2Au);
        const s32 flipped = static_cast<std::int8_t>(1 - static_cast<s32>(ub));  // `seb`
        put8(rt, self + 0x28u, static_cast<u32>(flipped));
        s32 other = -1;
        if (ramp_flag != 0) other = static_cast<std::int8_t>(1 - flipped);
        put8(rt, self + 0x29u, static_cast<u32>(other));
        put_float(rt, self + 0x0Cu, 1.0f);
        put(rt, self + 0x08u, 0);

        const u32 mode = call_indirect(rt, ctx, word(rt, word(rt, obj) + 0x60u), {obj});
        const float interval = (mode == 4u) ? 2.0f : 10.0f;
        put_float(rt, self + 0x14u, interval);
        put_float(rt, self + 0x10u, interval);
        call(rt, ctx, 0x08AB8720u, {out, 0u});
    }

    // Common tail (both paths).
    const u32 scratch = frame.at(0x0Cu);
    call_indirect(rt, ctx, word(rt, word(rt, obj) + 0x10u), {obj, scratch});
    put_float(rt, self + 0x30u, float_at(rt, scratch));
    put_float(rt, self + 0x34u, float_at(rt, scratch + 4u));
    put_float(rt, self + 0x38u, float_at(rt, scratch + 8u));

    call_indirect(rt, ctx, word(rt, word(rt, obj) + 0x14u), {obj, frame.at(0x18u)});
    put_float(rt, self + 0x48u, float_at(rt, frame.at(0x18u)));
    put_float(rt, self + 0x4Cu, float_at(rt, frame.at(0x1Cu)));
    put_float(rt, self + 0x50u, float_at(rt, frame.at(0x20u)));
    put_float(rt, self + 0x54u, float_at(rt, frame.at(0x24u)));

    call_indirect(rt, ctx, word(rt, word(rt, obj) + 0x18u), {obj, scratch});
    put_float(rt, self + 0x3Cu, float_at(rt, scratch));
    put_float(rt, self + 0x40u, float_at(rt, scratch + 4u));
    put_float(rt, self + 0x44u, float_at(rt, scratch + 8u));

    put8(rt, self + 0x2Au, 1u);
    call(rt, ctx, 0x08AB8A28u, {out, static_cast<u32>(signed_byte(rt, self + 0x28u)), self + 0x30u});
    call(rt, ctx, 0x08AB8930u, {out, static_cast<u32>(signed_byte(rt, self + 0x28u)), self + 0x48u});
    call(rt, ctx, 0x08AB8A04u, {out, static_cast<u32>(signed_byte(rt, self + 0x28u)), self + 0x3Cu});

    // The +0x64..+0x6C floats go to the stack argument, then the call takes f12 (the entry's f12, kept in f20).
    const u32 vec = frame.at(0x00u);
    put_float(rt, vec, float_at(rt, self + 0x64u));
    put_float(rt, vec + 4u, float_at(rt, self + 0x68u));
    put_float(rt, vec + 8u, float_at(rt, self + 0x6Cu));
    call_full(rt, ctx, 0x08B4A5E8u, {vec}, {fa});

    call(rt, ctx, 0x08B4AA34u, {self + 0x58u, self + 0x58u, vec});
    call(rt, ctx, 0x08AB8A28u, {out, static_cast<u32>(1 - signed_byte(rt, self + 0x28u)), self + 0x58u});
    call(rt, ctx, 0x08AB8930u, {out, static_cast<u32>(1 - signed_byte(rt, self + 0x28u)), word(rt, frame.at(0x30u))});
    call(rt, ctx, 0x08AB8A04u, {out, static_cast<u32>(1 - signed_byte(rt, self + 0x28u)), self + 0x64u});
    call_full(rt, ctx, 0x08AB897Cu, {out, static_cast<u32>(signed_byte(rt, self + 0x28u)), 0u},
              {float_at(rt, self + 0x08u)});

    const s32 side = signed_byte(rt, self + 0x28u);
    const s32 ramp = signed_byte(rt, self + 0x29u);
    float blend = 0.0f;
    if (ramp >= 0) blend = 1.0f - float_at(rt, self + 0x08u);
    call_full(rt, ctx, 0x08AB897Cu, {out, static_cast<u32>(1 - side), 1u}, {blend});
}

// ---------------------------------------------------------------------------------------------------------------------
// 0x08860C80 (214 insns): one entry of the per-index block at self+0x4120+0x50*index (a1). Builds the two 0x30-byte stack
// objects, the lookup key at sp+8, drives the add/remove path through 0x088A26E0 / 0x088D7B04 and finishes with the
// 0x0885FAA4 update; returns the 0x088D7B04 answer (0 when the lookup missed). Frame 0xE0.

} // namespace
} // namespace new_batch_main_2096_f20
} // namespace gt::game

#define MAIN2096(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_2096_f20::name, gt::ReturnKind::kind)
MAIN2096(0x0890FEB0u, func_0890FEB0, Word);
