// Big function 0x08BA9DB8 (a0 = the vector, a1 = the position, a2 = the count, a3 = the value to insert).
// The libstdc++ `vector<element>::insert(position, count, value)` for an 8-byte element {word +0, shared-pointer
// control block +4}; the vector is {begin +0, end +4, end of storage +8}. With room the elements behind the position
// move up (shared-pointer assignments, one use of the old block released each) and the value goes in; without room a
// fresh block of size + max(size, count) elements is built (operator new 0x08B35DA0, free 0x08B35254, the length_error
// throw 0x08B5ADDC with the message at 0x08CA0740 when size + count would not fit).

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08BA9DB8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest `jal` with its argument registers set as the original sets them before the `jal` (a0 in order): what the
// call does not pass keeps the value the context holds. Afterwards v0 / v1 / f0 are the callee's.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// `ll v0 / addiu / sc` on a use count (always succeeds on one core): v1 = the address, v0 = 1 afterwards.
void count_up(Runtime &rt, AllegrexContext &ctx, u32 address) {
    put(rt, address, word(rt, address) + 1u);
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
}
// The decrement: `ll a0 ... sc`, a0 = the count before, v0 = 1. Answers whether the count was 1.
bool count_down(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 before = word(rt, address);
    put(rt, address, before - 1u);
    ctx.gpr[3] = address;
    ctx.gpr[4] = before;
    ctx.gpr[2] = 1u;
    return before == 1u;
}

// `virtual (*object)[slot](object)`: v1 = the vtable, v0 = the target before the call.
void call_slot(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot) {
    const u32 table = word(rt, object);
    ctx.gpr[3] = table;
    ctx.gpr[2] = word(rt, table + slot);
    (void)call_set(rt, ctx, ctx.gpr[2], {object});
}

// One use of a shared block goes away: at zero its slot 8 runs, then the weak count (+8) goes down and at zero slot 0xC.
void release(Runtime &rt, AllegrexContext &ctx, u32 block) {
    if (!count_down(rt, ctx, block + 4u)) return;
    call_slot(rt, ctx, block, 8u);
    if (!count_down(rt, ctx, block + 8u)) return;
    call_slot(rt, ctx, block, 0xCu);
}

} // namespace

} // namespace big_08BA9DB8
} // namespace gt::game

