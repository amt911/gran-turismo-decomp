// Main-session batch 133 (drafted, unverified). Structured C from tools.disasm; no names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_133_p23 {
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
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }
void put_half(Runtime &rt, u32 a, u32 value) { rt.memory().store16(a, static_cast<std::uint16_t>(value)); }

float bits_float(u32 bits) { return std::bit_cast<float>(bits); }
u32 float_word(float value) { return std::bit_cast<u32>(value); }

// 0x08B6E920 (f12 = x): the shape of fdlibm's expm1f. The constants are floats in .rodata (0x08CB6568..0x08CB65B8). The result is f0 (= f12).
// The tail (label 0x08B6E9FC) takes the reduced argument `hi` (f12), its correction `lo` (f7) and the exponent `k` (a0).

// 0x08B00E90 (a0 = object with the halfword cursor at +0xEC, a1 = container): walks the cursor list. The frame holds copies of an iterator
// (sp+0x00..0x7C, only 0x60/0x62 and 0x80..0x8C are read again), the loop state lives in sp+0x84/0x88.
// A node with bit 0 clear and a failing +0xE2 mask test is handed to 0x08C46854 (out: sp+0x90..0x9C) and then to 0x08B016F4.
// v0 = the cursor halfword stored back to +0xEC; a negative cursor returns at once with v0 = that cursor. t1 is the delay-slot leftover
// of the original's loop test (its value on the first pass is the caller's).

} // namespace
} // namespace new_batch_main_133_p23
} // namespace gt::game

#define NEW_MAIN133(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_133_p23::name, gt::ReturnKind::kind)
