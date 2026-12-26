// 0x089BB55C (a0 = this, a1 = other): copies a node's link onto its twin and recurses over the two child trees.
// 0x089BA708 stores `other` as this's +0x3C reference; then the lists at +0x44 (each record: first child +0xC, next
// record +0x18; children are chained by +0x54) are walked in step and the function is called on every pair.
// Then other's vtable slot 0x10C fills a Ref (sp+0xC) from the key at 0x08CF6F30; when it holds an object, that
// object's vtable slot 0x1C is called with the Ref at sp+8 and a bound-this Ref made at sp+4 by 0x089BAC3C; and when
// the Ref at sp+8 ends up holding an object its vtable slot 0xCC is called with an empty Ref at sp+0x10.
// 0x08A5BB7C is the null-object error stub (`jr ra`). Every walk step keeps the original's delay-slot loads.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_089BB55C {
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
} // namespace big_089BB55C
} // namespace gt::game

