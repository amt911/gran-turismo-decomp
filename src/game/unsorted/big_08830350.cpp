// 0x08830350: an Adhoc script native (a0 = result slot, a1 = pointer to the Ref holding `self`; no arguments read).
// It casts `self` (0x088297A8 -> 0x088296FC, class getter 0x088292D0) into a Ref at sp+4, takes the object at
// self+0x18 (0x088294D0), its record R = *(*object + 0x5AC) and the count at R+0x59C, builds a list Ref of that
// many slots at sp+8 (0x08A98C1C) and fills slot i with a new Int Ref wrapping the entry 0x088D6294(R+4, i)
// (a table of four byte-swapped halfwords at (*(R+4))+0x40 when the byte at +0x4E is set, else i itself). The
// list is assigned to the result slot. 0x08A5BB7C is the null-object error stub (`jr ra`).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08830350 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that also hands on v0/v1/f0 as the callee left them.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

} // namespace
} // namespace big_08830350
} // namespace gt::game

