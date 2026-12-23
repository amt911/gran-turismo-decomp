// 0x088676F0 (a0 = the sound mixer object `self`, a2 = the item list {begin, end} of 8-byte items {float, voice index}, a3 = the
// voice counter, t0 = the processed-items counter, t1 = a voice index to skip): the per-item voice weights of a mixer update.
// With `base` = the mixer state block 0x08893788(self + 0x600): [self+0x600] + signed byte 1 of it * 0x26D0 + 0xFD8.
// For every item, with `remaining` = the item count minus the items already handled:
//   weight = clamp((|item[0]| - 100) * -0.01 + 1, 0, 1), * 0.4 when remaining >= 2, 0 when remaining >= 4; the object's voice
//   level (float at self + 4 * index + 0x4260) moves 8 % toward the weight, then (*t0)++ and the new level is read: when it is
//   above 0, the counter is below 6 and remaining < 5, the item starts a voice: 0x088DA588(word(self + 0x5AC), index) gives a
//   voice object (null ends the item) whose virtual slots 0x50 / 0x54 answer two strings stored by 0x08892F74 / 0x08892FE4 at
//   base + counter * 0x80 + 0x230C / counter * 8 + 0x260C; 0x088DCD28(word(self + 0x5AC), index) finds a record that
//   0x088A3BD0(record, sp, sp + 0x40) fills: the floats at sp+0x18, +0x1C, +0x14 go to base + 0x2644 / 0x265C / 0x2674 +
//   4 * counter and the counter grows; a missing record (or the skipped index) zeroes those three slots instead. The level and
//   the index go to base + 0x22C4 / + 0x22F4 + 4 * counter. v0 is path-dependent in the original, so the registration is Void.
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088676F0 {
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

// ---------------------------------------------------------------------------------------------------------------------
} // namespace
} // namespace big_088676F0
} // namespace gt::game

#define BIG088676F0(address, name, kind) GT_DECOMP(address, gt::game::big_088676F0::name, gt::ReturnKind::kind)
