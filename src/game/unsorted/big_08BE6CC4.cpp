// Big function 0x08BE6CC4 (a0 = begin, a1 = end, a2 = destination): copies the 0x28-byte records [a0, a1) to the
// destination (a null destination slot is skipped but still advanced): the words at +4 / +8 and the floats at +0xC..+0x1C
// first, then the floats at +0x24 / +0x20 (read after those stores, as the original does), the class's vtable
// 0x08CCE6E0 at +0 and the two floats at +0x20 / +0x24. v0 = the destination after the last record (a2 when empty).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08BE6CC4 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest `jal` with its argument registers set as the original sets them (a0 in order); afterwards v0 / v1 / f0
// are the callee's.
GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

}  // namespace
}  // namespace big_08BE6CC4
}  // namespace gt::game

