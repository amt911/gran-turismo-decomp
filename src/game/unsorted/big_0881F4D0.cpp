// 0x0881F4D0: an Adhoc script native (a0 = result slot, a1 = pointer to the Ref holding `self`, a2 = argc, a3 = argv),
// the accessor of the word at +0x2C of the record behind `self` (the object at self+0x14, 0x0881B068):
//   * argc > 0: the record's word = argv[0]'s Int value (vtable method +0x3C), stored at +0x2C (v0 = the value);
//   * argc <= 0: the word is wrapped in a new Int object (0x08A85B1C) and handed back through the result slot.
// `self` is cast to its class by 0x0881BD98 -> 0x0881BCEC (a null Ref sends the error 0x08A5BB7C, which leaves v0/v1/f0
// alone), so every call goes through call_keep (v0/v1/f0 as after the jal).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0881F4D0 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

} // namespace
} // namespace big_0881F4D0
} // namespace gt::game

