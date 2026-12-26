// 0x089A9E58: from the equivalence fuzzer's draft, re-read against the asm and verified with synthetic cases (see the commit).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_089A9E58 {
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
u32 address_high(u32 address) { return (address + 0x8000u) & 0xFFFF0000u; }
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                      std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}

} // namespace
} // namespace big_089A9E58
} // namespace gt::game

#define BIG_089A9E58(address, name, kind) GT_DECOMP(address, gt::game::big_089A9E58::name, gt::ReturnKind::kind)
