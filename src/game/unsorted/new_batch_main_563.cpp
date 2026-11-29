// New batch, main session 563: functions the extra seeds made emittable, written by hand as structured C from
// `tools.disasm`. Draft only: not through the differential gate yet.
//
//  0x0895DEC8  the gear / assist state machine of a car (word(a0+8)) with its state block (word(a0+0xC)): the countdown
//              at +0x512, the speed bands, the angle the next gear needs, the score of the current gear (three global
//              percentages on top), the boundary at +0x58E, and the four-slot counter search. The result is always what
//              the original leaves in a0 (the epilogue does `addu $v0, $a0, $zero`).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_563 {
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
// A call with $f12 = `speed` (0x0895DD80 takes the speed in f12 and answers a gear index in v0).
u32 call_speed(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments, float speed) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {speed});
    ctx.gpr[2] = result.v0;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
u32 byte_at(Runtime &rt, u32 a) { return rt.memory().load8(a); }

// --- 0x0895DEC8: a0 = the object, a1 = a flag. s0 = word(a0+8) is the car, s3 = word(a0+0xC) the state whose +0x270 is
// the tuned block. Three screens before the work: a running countdown at +0x512 (decremented, and restarted when the
// step left it at 0, the kind is 2 and +0x511 is set), a latched state at +0x510, and the bit-2 test of +0x74B that
// 0x089557BC answers.

} // namespace
} // namespace new_batch_main_563
} // namespace gt::game

#define NEW563(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_563::name, gt::ReturnKind::kind)
