// New batch main 1075: one large vehicle-state update (0x088C12B0, 4112 bytes), handwritten structured C from
// tools.disasm. Draft only: the differential gate runs later.
//
// 0x088C12B0(a0 = vehicle/controller, a1 = input block, a2 & 0xFF = mode, f12 = a per-frame factor (f23),
// f13 = a blend factor (f22)). s3 = a0, s4 = a1, s5 = a0 + 4, fp = a2 & 0xFF, s2 = word(a0 + 0x24) (the per-state
// block), s6 = word(a0 + 0x18) (the configuration block). word(a1 + 0xC) == 1 selects the long body and -1 the short
// one; inside the long body the byte at s2 + 0x10 (4 / 3 / else) picks a sub-path, the byte at s2 + 0xF picks the
// follow-up, the byte at s2 + 0x6E is checked against 0x3C, and the five-way jump table at 0x08C89DFC (index s7, the
// byte at s2 + 0x12 re-assigns it) finishes with s2 + 0x28 *= f23. The tail clamps s2 + 0x28 and reports bit 8 of the
// halfword at s2 + 2 in v0.
#include "gt/fpu.hpp"
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1075 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr float f32(u32 bits) { return std::bit_cast<float>(bits); }

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A callee with float arguments ($f12, $f13) and a float result ($f0).
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                 std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
u32 load8(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 load16(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

} // namespace
} // namespace new_batch_main_1075
} // namespace gt::game

#define MAIN1075(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1075::name, gt::ReturnKind::kind)
