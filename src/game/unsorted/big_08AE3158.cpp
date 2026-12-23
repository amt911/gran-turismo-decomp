// Big function 0x08AE3158 (a0 = owner, a1 = user, a2 = column, a3 = mode, t0 = count): takes a node of the static list and links it as a slot record.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08AE3158 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// v0 / v1 / f0 of a callee stay in the context, as after the original's `jal`.
inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A call with no argument register set by hand (the callee only takes what the caller already has).
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// A call with the argument registers set as the original sets them before the `jal` (a0-a3, t0-t3 in order): what the
// callee does not take keeps the caller's value.
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments).v0;
}
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// 0x08AE31DC: unlinks the node from where it is and links it in front of the list's head sentinel (the end of the list).
void move_to_list_end(Runtime &rt, u32 node) {
    const u32 previous = word(rt, node);
    if (previous != node) {
        const u32 next = word(rt, node + 4u);
        put(rt, previous + 4u, next);
        put(rt, next, previous);
        put(rt, node + 4u, node);
        put(rt, node, node);
    }
    const u32 last = word(rt, 0x08D4095Cu);
    put(rt, node + 4u, 0x08D4095Cu);
    put(rt, last + 4u, node);
    put(rt, node, last);
    put(rt, 0x08D4095Cu, node);
}

} // namespace
} // namespace big_08AE3158
} // namespace gt::game

