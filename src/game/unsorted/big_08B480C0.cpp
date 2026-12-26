// Big function 0x08B480C0 (a0 = the registry: virtual slot 0x14 locks it and 0x18 unlocks it, word +0x30 = the first list
// node; a1 = name object or 0; a2 = second name object or 0; a3 = mode byte).
// Finds, under the registry's lock, the first live entry (byte +0x30 set, id word +0 not negative) whose name (entry + 4)
// equals a1 and whose second name (entry + 0x1A) equals a2: a name that is 0 is not compared, and with both 0 nothing
// matches. The comparison is 0x08B3F980 when the mode byte is 0 and 0x08B3F9E0 otherwise. Returns the entry's id word,
// or -1 when none matches (v0 = the id).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B480C0 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kCompareMode0 = 0x08B3F980u;
constexpr u32 kCompareMode1 = 0x08B3F9E0u;

// A guest call as the compiler issues it: v0 / v1 / f0 keep the callee's values.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0`: v0 starts as the target.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = target;
    return call_full(rt, ctx, target, arguments);
}

} // namespace
} // namespace big_08B480C0
} // namespace gt::game

