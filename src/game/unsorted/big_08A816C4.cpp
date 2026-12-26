// Big function 0x08A816C4 (a0 = the owner whose entry list is a circular list with the sentinel at +0x18 and the first
// node at +0x20; a1 = the pointer to the receiver holder). For each list node: builds a two-word array (0x08A5BC20(8, 4),
// the node's +0x10 and +0x14 holders copied into it with 0x08A5BAD8 unless they already alias it), an Adhoc value
// (0x08A76AA0) at sp + 8, and sends them to the receiver's virtual slot 0xCC(receiver, value, 2, array[0]); a null
// receiver is reported through 0x08A5BB7C(0x08CB15A0) and the body goes on. 0x08B5F100(node) moves to the next node.
// The array (an std::vector-like block: begin at sp + 0xC, end at sp + 0x10, capacity at sp + 0x14) is destroyed with
// 0x08B856B0 and freed with 0x08A5BC54(begin, bytes, 4). v0 is the last call's.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A816C4 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kAllocate = 0x08A5BC20u;
constexpr u32 kMakeValue = 0x08A76AA0u;
constexpr u32 kConstruct = 0x08B85AF4u;
constexpr u32 kRelease = 0x08A5B9ECu;
constexpr u32 kAssign = 0x08A5BAD8u;
constexpr u32 kNullReport = 0x08A5BB7Cu;
constexpr u32 kNextNode = 0x08B5F100u;
constexpr u32 kDestroyRange = 0x08B856B0u;
constexpr u32 kFree = 0x08A5BC54u;
constexpr u32 kNullText = 0x08CB15A0u;

// A guest call as the compiler issues it: v0 / v1 / f0 keep the callee's values.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

} // namespace
} // namespace big_08A816C4
} // namespace gt::game

