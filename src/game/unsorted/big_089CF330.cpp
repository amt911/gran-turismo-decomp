// 0x089CF330 (a0 = self, a1 = key, a2 = value, a3 = holder), rewritten from the asm. When 0x089CE09C(self, key)
// answers 0 nothing happens (v0 = 0). Otherwise the kernel mutex 0x08CF5134 is taken and 0x089CE1F4(self, key)'s
// word +0xC is compared with word(holder): equal unlocks and returns (v0 = the unlock's). A non-zero word(holder)
// builds a temporary at sp + 4 (0x08969178) and fills the node it holds: 0x089BA6CC(node, self + 0xE8),
// 0x089687D8(node, 0x089CF134(self, key)), 0x08968850(node, 0x089CF084(self, key)), node[0x60] |= 8 and, when value
// is not 0, 0x089BAA60(node, value). The second half builds the holder at sp from 0x08CF6ED8 (0x08969188), takes the
// mutex again, copies the element's +0xC word into it and the holder's word over the element, flags self[0x1C0] when
// key == self[0x198], unlocks, and releases the node. Each use of a temporary's word reports through 0x08A5BB7C when
// the word is null and then goes on with it. v0 ends as the last 0x08A5B9EC answer.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_089CF330 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kMutex = 0x08CF5134u;
constexpr u32 kNullReport = 0x08CA6984u;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// `lw s0, 0(slot)` followed by the null check of the original.
u32 node_of(Runtime &rt, AllegrexContext &ctx, u32 slot) {
    const u32 node = word(rt, slot);
    if (node == 0u) call(rt, ctx, 0x08A5BB7Cu, {kNullReport});
    return node;
}

} // namespace
} // namespace big_089CF330
} // namespace gt::game

