// Big function 0x08C515B4 (a0 = the tree object, a1 = the key): the lookup half of a std::map-style
// insert_unique over a red-black tree whose nodes hold {left +8, right +0xC, value at +0x10}. A key is a
// flag byte at +0 followed by a (data pointer +4, length +8) byte string; keys order by flag, then length, then
// bytes. The tree (+4 header, +8 root, +0xC leftmost) is walked down, the predecessor is taken through
// 0x08B5F174 when the walk ended on a left edge, and an equal key answers the existing node (v0 = node, v1 =
// 0); a new key calls the inserter 0x08C51360 (v0 = the new node, v1 = 1).
// Drafted by the equivalence fuzzer's batch (eq-3586), simplified: no callee-saved register is touched.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08C515B4 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A call keeping both result words (v0 and v1) in the context.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const auto result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}

} // namespace
} // namespace big_08C515B4
} // namespace gt::game

