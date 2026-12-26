// Batch main-1042: functions drafted from tools.disasm (structured C, hand-written bodies).
//   - 0x088BA628: fills its destination record (a0) from the source record (a1): byte flags, scaled bytes -> floats, then
//     ten 0x08946734 vector calls (each writes four/two/six entries) and one tail call. Straight-line, no branches on floats.
//   - 0x089823F8: a 21-entry state machine (byte at a0+0x206 selects a jump-table case; 7..9 and 13..19 fall through to
//     the tail). Each case reads/writes the floats of the object at 0x1EC..0x23C, some call 0x089A8E8C with a1, and all end
//     in the two 0x08B29034 calls (a0+0x21C with the value at 0x214, a0+0x228 with the value at 0x218).
// Skipped: 0x08B67E04 — 491 instructions of 64-bit (v0/v1 pair) arithmetic that goes through seven helpers
// (0x08B71394, 0x08B71328, 0x08B71A90, 0x08B6E268, 0x08B712B0, 0x08B71720, 0x08B69EBC) with constants from the table at
// 0x08CB6640..0x08CB66C4, normalising against 0x3FEFFFFF/0x3FDFFFFF/0x3E3FFFFF. Without the gate a single mistyped
// operand would surface only in the callee's writes; left for a pass that can compare it.
//
// Input shapes for the synthetic generator: 0x088BA628's destination is 0x2C0 bytes (memset 0x2BC, last vector write at
// 0x2B0+3*4); 0x089823F8's object runs to 0x23C (state at 0x206, floats 0x1EC..0x23C), and its +0x1EC tag is compared with
// 2/3/4/5/0x64. `config/synth_shapes.txt` takes one struct per address, so the other argument registers fall back to the
// generator's own arena layout.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1042 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A nested call: v0 / v1 / f0 are the callee's, as after the `jal`.
GuestResult callf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                  std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return callf(rt, ctx, target, arguments).v0;
}

// 0x089823F8 (a0 = object, a1 = argument passed on to the two worker calls, f12/f13/f14 = rates): one step of the object's
// 21-state machine. The byte at +0x206 selects the case (values >= 0x15, including negative bytes, jump straight to the
// tail), +0x1EC is a variant tag, +0x204/+0x1FC are flags, and +0x214/+0x218 decay or grow by the argument's rate.
}  // namespace
}  // namespace new_batch_main_1042
}  // namespace gt::game

#define NEW1042(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1042::name, gt::ReturnKind::kind)
