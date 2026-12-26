// New batch main-148 (main session, drafted by DeepSeek): large float-heavy functions the recompiler emitted that no src/ file
// defines. Written by hand from `tools.disasm` as structured C with named locals; guest memory goes through rt.memory().
// A draft: not yet verified by the differential gate. No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_148 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using s16 = std::int16_t;
using s8 = std::int8_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

u32 u8_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
s32 s8_at(Runtime &rt, u32 address) { return static_cast<s8>(rt.memory().load8(address)); }
u32 u16_at(Runtime &rt, u32 address) { return rt.memory().load16(address); }
s32 s16_at(Runtime &rt, u32 address) { return static_cast<s16>(rt.memory().load16(address)); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

float constant(u32 bits) { return std::bit_cast<float>(bits); }
// cvt.s.w of a signed integer word.
float to_float(s32 value) { return static_cast<float>(value); }
// trunc.w.s: the FPU saturates (NaN and overflow give 0x7FFFFFFF); the host cast would be undefined there.
s32 trunc_s(float value) {
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    if (value < -2147483648.0f) return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}

} // namespace
} // namespace new_batch_main_148
} // namespace gt::game

#define NEW148(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_148::name, gt::ReturnKind::kind)
