// 0x0895DEC8 (a0 = the driver object, word(a0+8) is the car, word(a0+0xC) the state block; a1 = assist mode): the gear /
// assist state machine of a car. Returns in v0 what the original leaves in a0: a gear to select, -1 for none (also every
// countdown exit) or the next counter value.
// Written from tools.disasm as structured C.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0895DEC8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call as the compiler issues it: v0 / v1 / f0 keep the callee's values.
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                        std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_result(rt, ctx, target, arguments).v0;
}
u32 call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
               std::initializer_list<float> floats) {
    return call_result(rt, ctx, target, arguments, floats).v0;
}
u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }


} // namespace
} // namespace big_0895DEC8
} // namespace gt::game

