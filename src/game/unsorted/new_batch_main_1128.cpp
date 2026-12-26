// ---- from main-session batch 1128 ----
// New batch main 1128: ten functions the gate could never run with useful inputs, written by hand from `tools.disasm`.
// Nothing here is verified yet; the synthetic shapes handed over with this batch (/home/andres/repos/gt-ops/shapes/
// shapes_main1128.txt) are what give the vector/quaternion arguments valid memory. Registered at the bottom, one address
// one body.
//
// Every call_guest / call_set / call_setf passes the argument registers the original sets before the jal (a0-a3 and the
// float ones from f12); a callee that writes v0 / v1 / f0 hands them on to the caller's next instruction. The delay slot of
// a `jal` runs before the call and the delay slot of a non-likely branch on both paths. Callee-saved registers (s0-s7,
// f20-f23) are never written here (locals stand in), so they keep the caller's values like the original's restored ones.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1128 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call whose v0 / v1 / f0 stay in the context like the original's: the next instruction sees them.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// A guest call with the integer argument registers set in order from a0 (a0-a3, t0-t3).
GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments);
}
// The same with the float argument registers set in order from f12 (f12-f19).
GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : floats) {
        if (freg <= 19u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, floats);
}

constexpr float kPi = 3.14159274101257324f;        // 0x40490FDB
constexpr float kHalfPi = 1.57079637050628662f;    // 0x3FC90FDB
constexpr float kTwoPi = 6.28318548202514648f;     // 0x40C90FDB

// ---------------------------------------------------------------------------------------------------------------
// 0x08AFD7B0 (a0 = object, f12 / f13 = two scales): 0x08BAC230(object) and 0x08C46020(&object, object + 0x38) only
// hand back their arguments (v0 = the frame slot, v1 = object + 0x38); the first four floats of the object (the first
// three negated) become a rotation (0x08BAC284) whose scaled axis is accumulated into object + 0x80. The magnitude
// from the object's +0xD8 points and that rotation's three floats (0x08BBBEC4) becomes f22; a zero stops here. The
// answer's v0 is the frame slot +4 on the working path (0x08C45E00 returns its a0) and the object itself when the
// magnitude is zero.

// ---------------------------------------------------------------------------------------------------------------
} // namespace
} // namespace new_batch_main_1128
} // namespace gt::game

#define NEW1128(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1128::name, gt::ReturnKind::kind)

