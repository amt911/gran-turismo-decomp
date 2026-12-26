// 0x089E9620: an Adhoc script native (a0 = result slot, a1 = pointer to the Ref holding `self`, a2 = argc, a3 = argv).
// It casts `self` (0x089E5E50 -> 0x089E5AB0, class getter 0x089E4D18) into a Ref at sp+4. With argc > 0 it asks
// argv[0] (a value object, vtable slot 0x3C) for a number, default 1; then 0x089E7F74(self, number) picks an
// entry, 0x08A85B1C wraps it as a new Ref at sp+0 and that Ref is assigned to the result slot (unless it is the
// frame itself). Both Refs are released at the end. 0x08A5BB7C is the null-object error stub (`jr ra`).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_089E9620 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that also hands on v0/v1/f0 as the callee left them.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

} // namespace
} // namespace big_089E9620
} // namespace gt::game

