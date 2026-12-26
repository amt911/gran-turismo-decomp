// New batch (main session 886): the "member forwarder" family — a0 is the outer object and the callee takes one of its
// members — plus small call-and-return / call-and-retrieve wrappers. Structured C from tools.disasm.
// Every function here is a wrapper: the frame size is the prologue's addiu, v0 carries the callee's answer unless the
// listed body overrides it, and the tail calls pop the frame before jumping (the addiu sits in the delay slot).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_886 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }

} // namespace
} // namespace new_batch_main_886
} // namespace gt::game

#define NEW886(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_886::name, gt::ReturnKind::kind)
