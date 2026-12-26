// Big function 0x088B0520 (a0 = a locked std::map-like container): empties it under its own mutex.
//   * the mutex sits at a0 + 0x20 (lock 0x08B34888, unlock 0x08B34B24, which run the mutex routines 0x08B34748 / 0x08B349C4);
//   * the tree header is the node at a0 + 0xC (end), a0 + 0x14 holds its leftmost node, a0 + 0x1C the element count;
//   * while 0x088AFB3C (first node a holder does not keep alive) answers a node other than the end: 0x08B5F444 unlinks it from the
//     tree (the red-black erase, answering the node itself), then the node's pieces are released:
//       - its holder (word +0x18, when non-null): atomic decrement of the holder's count (+8); when it was 1 the holder's virtual
//         slot 0xC runs (the last reference is gone);
//       - its std::string characters (word +0x10): a string that is not the empty rep 0x08D75298 has its shared count (chars - 4)
//         decremented through 0x08B60804, and when that leaves <= 0 the rep (chars - 0xC) is freed (0x08B93554 -> 0x08B35254);
//     then the node itself is freed (0x08B35254) and the count (+0x1C) drops by one;
//   * at the end the mutex is unlocked, and the unlock call's v0 is the result.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088B0520 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kLock = 0x08B34888u;           // (mutex): a1 = 0 is set by the stub
constexpr u32 kUnlock = 0x08B34B24u;
constexpr u32 kFirstNode = 0x088AFB3Cu;      // (container) -> first erasable node, or the end node
constexpr u32 kErase = 0x08B5F444u;          // (node, header) -> the unlinked node
constexpr u32 kExchangeAndAdd = 0x08B60804u;
constexpr u32 kStringRepDestroy = 0x08B93554u;
constexpr u32 kFree = 0x08B35254u;
constexpr u32 kEmptyStringRep = 0x08D75298u;

u32 call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

} // namespace
} // namespace big_088B0520
} // namespace gt::game

