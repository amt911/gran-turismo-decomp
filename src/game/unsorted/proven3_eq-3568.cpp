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

// Once func_089A8EA8 agrees: with no current element (index < 0) the virtual +0x140 runs; with an element whose two
// floats +8 and +0xC are both positive, virtual +0x13C runs and then virtual +0x144 with the element.

// out = a * (1 - t) + b * t, over three floats.

// Copies the 16 bytes at self to the third argument, then writes to the second the difference between the vector at
// self[0xD8]+0x24 and what func_08BAC284 makes from the object at self+0x20.

// Walks the linked entries (124 bytes each, next index at +0xE) of the list at self+0x2A4, counting down each one's
// byte +0x5B; an entry already at 0 is closed through func_08C3DD14, which answers the previous node.

// Looks the entry up and converts its word +0xC (soft double) times `scale` to a 64-bit integer, optionally rounded
// by func_08ADCF48; -1 when there is no entry.

// Per-update step: keeps the new value at +0x84, accumulates its change at +0x8C and, past the thresholds, writes the
// clamped fraction (value * 64, truncated, / 64) to +0x88.

} // namespace
} // namespace new_batch_main_3568_p3
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3568_p3::name, gt::ReturnKind::kind)
