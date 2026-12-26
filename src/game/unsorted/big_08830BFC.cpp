// Big function 0x08830BFC: an Adhoc native taking (a0 = the result slot, a1 = a pointer to the Ref holding `self`,
// a2 = argc, a3 = argv, an array of Refs).
//
// 0x088297A8 casts the Ref to its class (null reports through 0x08A5BB7C) and 0x088294D0 reads the field +0x18 of the
// object (the viewer the call works on). With two or more arguments the second is asked for a number through its
// virtual slot +0x3C (the "count"); with one it stays zero; with none the first argument is not looked at. When the first
// Ref holds an object, 0x08847008 casts it and 0x08846E50 reads its field +0x14, which goes to 0x08860500 together with
// 0 and `count != 0`; otherwise 0x08860500 gets 0, 1 and `count != 0`. The answer becomes a boxed bool (0x08A85B1C),
// which is assigned to the result slot (0x08A5BAD8) before the local Refs are released (0x08A5B9EC).
// v0 is the last call's (0x08A5B9EC on the local result), as the original's epilogue leaves it.

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08830BFC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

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

constexpr u32 kCastToSelf = 0x088297A8u;
constexpr u32 kViewer = 0x088294D0u;
constexpr u32 kCastToHolder = 0x08847008u;
constexpr u32 kHolderValue = 0x08846E50u;
constexpr u32 kApply = 0x08860500u;
constexpr u32 kBoxBool = 0x08A85B1Cu;
constexpr u32 kAssignRef = 0x08A5BAD8u;
constexpr u32 kReleaseRef = 0x08A5B9ECu;
constexpr u32 kNullRef = 0x08A5BB7Cu;

} // namespace

} // namespace big_08830BFC
} // namespace gt::game

