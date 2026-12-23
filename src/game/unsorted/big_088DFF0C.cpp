// 0x088DFF0C: the race object's per-frame update (see the comment on the function). Written against the asm
// (tools.disasm); verified by synthetic cases that need a hand-built corpus (config/synth_corpus/088DFF0C.txt): the
// object is larger than the 1 KiB a shape can lay out.
// Two things the earlier draft got wrong, both found against the asm: the reset path resumes the run when the byte at
// +0x5BB is CLEAR (the draft tested it set), and the step loop's call to 0x088E84B8 passes the "now" pair in a2/a3,
// which the callee stores into the entry (+0x2D8/+0x2DC); a callee on a copy of the caller's context reads those from
// the caller's own a2/a3, so the gate could not see the omission (tools.call_audit did).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088DFF0C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

} // namespace
} // namespace big_088DFF0C
} // namespace gt::game

