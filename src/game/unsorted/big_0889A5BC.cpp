// Big function 0x0889A5BC (a0 = the skin owner, a1 = the painter object): fills the 32-byte skin entries at
// owner + 0x8E0 from the painter's entries, each updated with the quaternion product of its reference transform.
// The frame (0xB0) holds the out-parameters the painter's methods and the quaternion helpers fill.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0889A5BC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose v0 / v1 / f0 stay in the context like the original's (a callee that sets no v0 hands the previous
// one on to the code after it, so ctx starts it with whatever the original's v0 was at the `jal`).
inline GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                               std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
} // namespace

} // namespace big_0889A5BC
} // namespace gt::game

