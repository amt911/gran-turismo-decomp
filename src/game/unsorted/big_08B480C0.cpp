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

void func_08B480C0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 name = ctx.gpr[5];
    const u32 other = ctx.gpr[6];
    const u32 raw_mode = ctx.gpr[7];
    const u32 mode = raw_mode & 0xFFu;
    call_virtual(rt, ctx, self, 0x14u, {self, name, other, raw_mode});

    u32 found = 0xFFFFFFFFu;
    for (u32 node = word(rt, self + 0x30u); node != 0u; node = word(rt, node + 8u)) {
        const u32 entry = word(rt, node);
        if (rt.memory().load8(entry + 0x30u) == 0u) continue;
        if (static_cast<std::int32_t>(word(rt, entry)) < 0) continue;
        if (name == 0u && other == 0u) continue;
        const u32 compare = mode != 0u ? kCompareMode1 : kCompareMode0;
        if (name != 0u && call_full(rt, ctx, compare, {name, entry + 4u}).v0 == 0u) continue;
        if (other != 0u && call_full(rt, ctx, compare, {other, entry + 0x1Au}).v0 == 0u) continue;
        found = word(rt, entry);
        break;
    }

    call_virtual(rt, ctx, self, 0x18u, {self});
    ctx.gpr[2] = found;
}

} // namespace
} // namespace big_08B480C0
} // namespace gt::game

GT_DECOMP(0x08B480C0u, gt::game::big_08B480C0::func_08B480C0, gt::ReturnKind::Word);
