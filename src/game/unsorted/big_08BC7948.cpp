// Big function 0x08BC7948 (a0 = the result pair {object, holder}, a1 = the owner pair {owner, holder}, a2 = a pointer to the
// name's characters (a copy-on-write std::string: its length is at chars - 0xC), a4 = the alignment): finds the named entry
// in the owner's list at +0x98 and instances its resource.
//   * The owner (the pool owner of the 0x08BE45C4 family: pool at +8, mutex at +0x6C, entry list at +0x98) is locked for the
//     whole call (the guard 0x08BBCFA0 unlocks it at the end). Without an owner the result is {0, 0}.
//   * The entries are walked from the list head to the sentinel (owner + 0x98); an entry matches when its key (a string at
//     entry + 8) has the name's length and the first bytes compare equal (0x08B36170). No match leaves the result {0, 0}.
//   * A match allocates a 0x124-byte object from the owner's pool (0x08B2CB18, locking the mutex again around it), clears its
//     fields, wraps it in a 0x18-byte control block {vtable 0x08CC5258, 1, 1, object, owner, owner holder} (the owner holder
//     is retained for the block and released again), links the shared pointer (0x08B8E380), stores the object in entry + 0xC
//     and the block (weak count +8) in entry + 0x10, and returns {object, block}.
//   * When the block cannot be allocated the object is torn down and handed back to the pool (0x08B2CE7C).
// A shared holder keeps a retain counter at +4 and a weak counter at +8; the virtual slots +8 / +0xC of the holder run
// when each counter falls from 1 to 0 (the original counts with ll/sc; v0 is 1 after each successful sc).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08BC7948 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kLock = 0x08B34888u;           // lock (mutex, 0)
constexpr u32 kUnlock = 0x08B34B24u;
constexpr u32 kMemcmp = 0x08B36170u;
constexpr u32 kPoolAllocate = 0x08B2CB18u;   // (pool, size, alignment)
constexpr u32 kPoolFree = 0x08B2CE7Cu;
constexpr u32 kPoolLargest = 0x08B2D1A8u;
constexpr u32 kUnlockAll = 0x08B34CA0u;
constexpr u32 kOperatorNew = 0x08B62344u;
constexpr u32 kLink = 0x08B8E380u;
constexpr u32 kFailureCleanup = 0x08BBFF7Cu; // (owner, entry)
constexpr u32 kEntryReset = 0x08905A94u;
constexpr u32 kListRelease = 0x08BC0750u;
constexpr u32 kFreeBlock = 0x08B35254u;
constexpr u32 kListErase = 0x08BBEA18u;
constexpr u32 kGuard = 0x08BBCFA0u;
constexpr u32 kControlVtable = 0x08CC5258u;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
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
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
}

// One more reference on a non-null holder.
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
} // namespace big_08BC7948
} // namespace gt::game

