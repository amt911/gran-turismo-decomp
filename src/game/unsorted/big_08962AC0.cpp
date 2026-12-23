// Big function 0x08962AC0 (a0 = the result block, a1 = the shared-pool owner holder, a2 = the request {size, name}):
// builds two shared objects out of the pool holder in a1 and stores them in the four result words.
//   * out[0..3] start at zero. When request.size (a2[0]) is nonzero, 0x08BE476C(tmp, a1, size, 0x80) allocates it
//     (tmp = {pointer, shared holder}); the pointer goes to out[0], the holder is retained into out[1] (the old
//     out[1] is released) and the temporary's reference is dropped.
//   * When request.name (a2[1]) is nonzero, the second holder at a1+8 supplies its base: 0x089625E0 allocates the
//     name text, a 0x18-byte control block {vtable 0x08CC2FA8, 1, 1, text, base, holder} is built (0x0896264C
//     frees the text if that allocation came back null), 0x08B8E380 links the shared pointer, then
//     0x08BE449C(tmp2, {text, block}, name, base + 8 or 0) creates the second object into out[2] / out[3].
// A shared holder keeps a retain counter at +4 and a weak counter at +8; the virtual slots +8 / +0xC of the holder run
// when each counter falls from 1 to 0 (the original does the counting with ll/sc; v0 is 1 after each successful sc).
// Sibling of 0x08963814 (the same code with other helper functions).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08962AC0 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kPoolOwner = 0x089624ECu;      // identity on a1
constexpr u32 kHolderAt8 = 0x089624F4u;      // a1 + 8
constexpr u32 kAllocate = 0x08BE476Cu;       // (out {ptr, holder}, owner holder, size, align)
constexpr u32 kAllocateText = 0x089625E0u;   // (a1+8 holder, name, 0x80)
constexpr u32 kFreeText = 0x0896264Cu;       // (base, text)
constexpr u32 kLink = 0x08B8E380u;           // (shared pointer out, text, text)
constexpr u32 kCreate = 0x08BE449Cu;         // (out {ptr, holder}, {text, block}, name, base)
constexpr u32 kOperatorNew = 0x08B62344u;
constexpr u32 kControlVtable = 0x08CC2FA8u;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

void call_slot(Runtime &rt, AllegrexContext &ctx, u32 value, u32 slot) {
    const u32 table = word(rt, value);
    const u32 function = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    const GuestResult result = call_guest(rt, ctx, function, {value}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

// One more reference on a non-null holder (ll/sc: v0 = 1 afterwards).
void retain(Runtime &rt, AllegrexContext &ctx, u32 value) {
    if (value == 0u) return;
    put(rt, value + 4u, word(rt, value + 4u) + 1u);
    ctx.gpr[2] = 1u;
}

// Drops one reference; the virtuals run as the counters reach zero.
void release(Runtime &rt, AllegrexContext &ctx, u32 value) {
    if (value == 0u) return;
    const u32 count = word(rt, value + 4u);
    put(rt, value + 4u, count - 1u);
    ctx.gpr[2] = 1u;
    if (count != 1u) return;
    call_slot(rt, ctx, value, 0x08u);
    const u32 weak = word(rt, value + 8u);
    put(rt, value + 8u, weak - 1u);
    ctx.gpr[2] = 1u;
    if (weak == 1u) call_slot(rt, ctx, value, 0x0Cu);
}

} // namespace
} // namespace big_08962AC0
} // namespace gt::game

