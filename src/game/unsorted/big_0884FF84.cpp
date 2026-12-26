// 0x0884FF84 (a0 = result Ref slot, a1 = pointer to the Ref holding `self`): hands a copy of a block of an object to the
// native-object builder. `self` is cast by 0x088547C4 -> 0x08854718 (class getter 0x08854634; a null Ref sends the error
// 0x08A5BB7C), its member at +0x14 is read by 0x08854678, and 0x088A5D0C answers the object whose 0x1B0 bytes from +0x38
// are copied into a fresh 0x1B0-byte allocation (0x08B2B5E0). 0x08A52AB8 wraps the copy (class word at 0x08CE2D04,
// deleter 0x0884F734) into a Ref at sp, which goes to the result slot through 0x08A5BAD8 and is released; the counter at
// 0x08CE2CEC is incremented and v0 is its new value. The 0x08A5BB7C stub is a `jr ra` that leaves v0/v1/f0 alone, so
// every call goes through call_keep.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0884FF84 {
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
} // namespace big_0884FF84
} // namespace gt::game

