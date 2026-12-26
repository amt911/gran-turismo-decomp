// 0x08A38540: an Adhoc script native on a Random object (a0 = result slot, a1 = pointer to the Ref holding `self`,
// a2 = argc, a3 = argv). `self` is cast by 0x08A38038 (-> 0x08A37F8C) and its generator state lives at self+0x14
// (0x08B1EEF0 draws the next 32-bit word of a 624-word twister whose index is at +0x9C0, 0x08B1EFBC a float).
// argc < 2: the raw draw is wrapped by 0x08A83160 into a new Ref. Otherwise argv[0] and argv[1] are Int objects
// (0x08A85940 casts them, 0x08A855E8 reads the number at +0x14), and the result is the truncated
// a + (b - a) * draw, wrapped by 0x08A85B1C. The new Ref goes to the result slot (unless it is the frame slot).
// 0x08A5BB7C is the null-object error stub (`jr ra`). f20/f21 are saved and restored by the original (no net effect).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A38540 {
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

// Reads the number of the Int object that a cast Ref at `slot` holds (the callee 0x08A855E8 returns *(object + 0x14)).
u32 int_of(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 argument) {
    call_keep(rt, ctx, 0x08A85940u, {slot, argument});
    const u32 object = word(rt, slot);
    if (object == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CAD294u});
    const u32 number = call_keep(rt, ctx, 0x08A855E8u, {object}).v0;
    call_keep(rt, ctx, 0x08A5B9ECu, {slot});
    return number;
}

} // namespace
} // namespace big_08A38540
} // namespace gt::game

