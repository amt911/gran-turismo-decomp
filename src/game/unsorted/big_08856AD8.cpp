// 0x08856AD8: an Adhoc script native (a0 = result slot, a1 = pointer to the Ref holding `self`, a2 = argc,
// a3 = argv) that formats a measurement as text. `self` is cast by 0x088547C4 (-> 0x08854718) into a Ref at sp+0xC;
// its object at +0x14 (0x08854678) gives, through 0x088A5A6C, a float (sp+0x10) and a halfword (sp+0x14). With
// argc > 0, argv[0]'s vtable slot 0x3C picks the long form. The float is scaled by the unit settings at 0x08D6950C
// (0x08B48F54 value, 0x08B48CB8 unit name, 0x08B48CFC second name), truncated, and printed into a 0x80-byte frame
// buffer with 0x08B3767C (format 0x08C9E518: value, unit; or 0x08C9E520: value, unit, the halfword, second name), copied into
// a std::string (0x08B85EB8) and wrapped by 0x08A6D2D4 into a Ref that goes to the result slot. The string body
// is released unless it is the shared empty one 0x08D74FD0. 0x08A5BB7C is the null-object error stub (`jr ra`).
// f20 is saved and restored by the original (no net effect).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08856AD8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that also hands on v0/v1/f0 as the callee left them.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

} // namespace
} // namespace big_08856AD8
} // namespace gt::game

