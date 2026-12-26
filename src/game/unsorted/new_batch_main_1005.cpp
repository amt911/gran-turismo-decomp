// Main-session batch 1005: functions drafted before but never green (stream helpers, pose rows, record builders and the
// key lookup at 0x08B43B3C). Structured C read from tools.disasm; the differential gate is the judge.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1005 {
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

// 0x0891E2A8 (a0 = the output, a1 = the owner object, a2 = the 0x48-byte row, f12 = the step): lerps the row's first
// three components (and its 3, 4, 5 and 6, 7 ones) from the row's own +0 block toward its +0x20 block by a factor that
// depends on the row's mode (+0x40): 0 lerps by f12, 1 advances the owner's +0x238 swirl and clamps the +0x234 amount,
// 2 sets the amount from f12 (15 / 130 / 100 / 30) and clamps nothing. v0 = the output.


// 0x08A1D07C (a0 = the object, a1 = the mode, a2 = the source words, a3 = the record, t0 = the value): constructs the
// base at a0 + 8 (08A1CDBC), copies the source blocks into a0 + 0x44 / 0x54 / 0x6C / 0x88 / 0x108 / 0x188 and the record's
// words into a0 + 0x58C .. 0x5C4, copies the 16-byte constant at 0x08C8E450 to a0 + 0x5E4 and, in mode 8, registers the
// three stack temporaries at a0 + 0x5D8 .. 0x5E0, runs 08ACB5B4 / 08ACB1BC and stores the measured size at a0 + 0x608
// (answered), otherwise just runs the iteration and answers 08A1CB1C.

// 0x08A1E0BC (a0 = the object, a1 = the output, a2 = the source, a3 = the mode, t0 = the list): builds a formatted
// string out of the list's two entries (their +0xC virtuals fill the frame's +0x10 / +0x14) and, in mode 3, out of the
// 20-byte records the collection at list + 8 hands out (its +0x7C count, each entry's +0x84 producing one), then gives
// the pair and the record array to 0x08A1D398 and moves the answer into the output. v0 = the release at the end.

} // namespace
} // namespace new_batch_main_1005
} // namespace gt::game

#define NEW1005(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1005::name, gt::ReturnKind::kind)
