// 0x089E8408 (a0 = self, a1 = flag, a2 = width, a3 = height), rewritten from the asm. Resizes the double-buffered
// element vectors at self + 0x160 + 12 * selector + 8 (selector = self[0x180], begin at +0, end at +4) to width *
// height elements: when the active vector already has that size v0 = the record base and nothing else happens.
// Otherwise (under the kernel mutex 0x08CF5734) the other vector is shrunk (0x08C028F0) or grown with fresh
// shared elements (0x08C02A4C), its elements are overwritten from the active vector (0x08A5BAD8) or created
// (0x08A5BC20 + 0x08A1A720 + 0x08A5BAB8), the selector flips under the second mutex 0x08CF575C, and with a flag a
// map entry is registered (0x089B9E60 key, 0x08BF9104 / 0x08BF99BC lookup / insert, a 12-byte block from 0x08B62344,
// 0x089A9314, 0x089FD82C). The old vector's surplus elements are then released (0x08969178 / 0x08969188 / 0x089BA4D8 /
// 0x089BA6CC). v0 is the last unlock's.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_089E8408 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kMutexA = 0x08CF5734u;
constexpr u32 kMutexB = 0x08CF575Cu;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// The vector record of buffer `selector`: (self + 12 * selector + 0x160).
u32 record_of(u32 self, u32 selector) { return self + selector * 12u + 0x160u; }

} // namespace
} // namespace big_089E8408
} // namespace gt::game

