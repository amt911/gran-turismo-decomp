// New batch, main session 1599: functions the recompiler emitted that no file had decompiled yet, written by hand as
// structured C from `tools.disasm`. Draft only: the differential gate (fast, sabotage, synthetic) is run by the
// verifier, not here.
//
// Conventions: every `call_set` / `call_setf` writes the argument registers the original sets before the `jal`
// (a0-a3, t0-t3, f12-f15); the delay slot of a `jal` runs BEFORE the call. `v0` is set as the original leaves it on
// every exit path. The dead stack is not reproduced; the frames callees read or write are (`GuestFrame`, size = the
// original's `addiu sp, sp, -N`).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1599 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// Sets the argument registers a0.. and f12.., calls, and leaves v0 / v1 / f0 as the callee returns them.
inline GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    return call_setf(rt, ctx, address, arguments, {}).v0;
}
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// 0x088D51BC (a0 = the holder of the source blob, a1 = the destination): 0x088D47EC gives the blob's size, the
// destination is zeroed (0x08B36018) when that is longer than the 0x116 bytes copied, the blob (the word the holder
// points at) is copied and v0 = destination + size.
void func_088D51BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 size = call_set(rt, ctx, 0x088D47ECu, {holder});
    if (static_cast<s32>(size) > 0x116) call_set(rt, ctx, 0x08B36018u, {destination, 0u, size});
    const u32 source = word(rt, holder);
    for (u32 i = 0; i < 0x116u; ++i) put8(rt, destination + i, byte_u(rt, source + i));
    ctx.gpr[2] = destination + size;
}

}  // namespace
}  // namespace new_batch_main_1599
}  // namespace gt::game

#define MAIN1599(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1599::name, gt::ReturnKind::kind)
MAIN1599(0x088D51BCu, func_088D51BC, Word);
