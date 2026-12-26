// Big function 0x08AB0588 (a0 = the owner, a1 = the result holder, a3 = the holder whose word 0 is the value object): an Adhoc
// native that builds, with 0x08A85B1C, a result from the owner's halfword (lhu) at +0x14 times the value object's virtual at vtable
// slot 0x48, into a frame holder, hands it to the result holder (0x08A5BAD8, unless that is the frame itself) and
// releases the frame holder (0x08A5B9EC). A null value object calls the null check 0x08A5BB7C(0x08CB3A78) first, which is
// an empty function, so the reads go on. v0 = the last call's.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08AB0588 {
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
}  // namespace big_08AB0588
}  // namespace gt::game

