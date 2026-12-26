// Main-session batch 1119 (draft, unverified): 30 functions, structured C from tools.disasm.
// Input shapes: gt-ops/shapes/shapes_main1119.txt (one line per address that dereferences an argument register).
// Before registering: run the four audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate; drop what never compares.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1119 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// The 0x30-byte frames of 08AC0BF0..08AC12E4: the six words at sp+0..+0x14 are zeroed, then the two words at `data`
// are copied to sp+copy_at (0x10 or 0x08). The caller passes sp, sp+8 and the flag to the callee.
void fill_block(Runtime &rt, const GuestFrame &frame, u32 data, u32 copy_at) {
    const u32 lo = word(rt, data);
    const u32 hi = word(rt, data + 4u);
    for (u32 offset = 0u; offset <= 0x14u; offset += 4u) put(rt, frame.at(offset), 0u);
    put(rt, frame.at(copy_at), lo);
    put(rt, frame.at(copy_at + 4u), hi);
}

// 0x08AF49EC family: t = field(a0 + in_off) -/+ 1.0f; s = 0x08AF49B4(a0) (float result); v0 = t * s / field(a0 + div_off).
void float_ratio(Runtime &rt, AllegrexContext &ctx, u32 in_off, bool subtract, u32 div_off) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    float t = float_at(rt, self + in_off);
    t = subtract ? t - 1.0f : t + 1.0f;
    const GuestResult scale = call_guest(rt, ctx, 0x08AF49B4u, {self}, {});
    const float product = psp_mul(t, scale.f0);
    const float divisor = float_at(rt, self + div_off);
    ctx.fpr[1] = divisor;
    ctx.fpr[0] = product / divisor;
}

// 0x08A5D7F0 / 0x08A5D83C / 0x08A82B40: a0 gets a copy of the (+0x18, +0x1C) pair of a1 and a vtable word.
void copy_pair_and_tag(Runtime &rt, AllegrexContext &ctx, u32 tag) {
    GuestFrame frame(ctx, 0x10u);
    const u32 dst = ctx.gpr[4];
    const u32 src = ctx.gpr[5];
    call(rt, ctx, 0x08A782D8u, {dst});
    const u32 first = word(rt, src + 0x18u);
    const u32 second = word(rt, src + 0x1Cu);
    put(rt, dst + 0x18u, first);
    put(rt, dst + 0x1Cu, second);
    put(rt, dst, tag);
    ctx.gpr[2] = first;
}

// 0x08A647F4 / 0x08A64AA0: a0 gets vtable, a delegated call, then tail-calls 0x08A90480 with a0 = +0xC and a1 = a2.
void tail_with_block(Runtime &rt, AllegrexContext &ctx, u32 tag, u32 vtable) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 src = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    call(rt, ctx, 0x08A644FCu, {self, tag, src});
    put(rt, self, vtable);
    tail_call(ctx, 0x08A90480u, {self + 0xCu, third});
}

} // namespace

// 0x08AC1264 (72 B): copies the pair at a2 to sp+8, calls 0x08AC1060(a0, a1, sp, sp+8, a3 & 0xFF).

// 0x08AC12E4 (72 B): copies the pair at a3 to sp+8, calls 0x08AC0F08(a0, a1, a2, sp, sp+8, t0 & 0xFF).

// 0x08A66D6C (76 B): tagged block with byte 0x24 at +4 and vtable 0x08CD2E30.

// 0x08A67074 (76 B): tagged block with byte 0x26 at +4 and vtable 0x08CD2E80.

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1119::name, gt::ReturnKind::kind)
#undef NEWM

} // namespace new_batch_main_1119
} // namespace gt::game
