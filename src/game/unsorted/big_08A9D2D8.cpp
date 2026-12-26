// Big function 0x08A9D2D8 (draft from the equivalence fuzzer's pool, fixed against the asm; verified by synthetic cases).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A9D2D8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u8 = std::uint8_t;

// A guest call; afterwards v0 holds its answer (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
} // namespace
} // namespace big_08A9D2D8
} // namespace gt::game

#define BIG08A9D2D8(address, name, kind) GT_DECOMP(address, gt::game::big_08A9D2D8::name, gt::ReturnKind::kind)
