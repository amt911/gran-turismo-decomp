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

void func_08BC7948(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 pair = ctx.gpr[5];
    const u32 name_pointer = ctx.gpr[6];
    const u32 alignment = ctx.gpr[8];
    GuestFrame frame(ctx, 0x50u);
    u32 owner = word(rt, pair);
    if (owner == 0u) {
        put(rt, out, 0u);
        put(rt, out + 4u, 0u);
        ctx.gpr[2] = out;
        return;
    }
    call(rt, ctx, kLock, {owner + 0x6Cu});
    owner = word(rt, pair);
    const u32 sentinel = owner + 0x98u;
    u32 entry = sentinel;
    if (word(rt, sentinel) != sentinel) {
        entry = word(rt, sentinel);
        const u32 name = word(rt, name_pointer);  // read only when the list has an entry (a2 may be null otherwise)
        for (;;) {
            const u32 key = word(rt, entry + 8u);
            const u32 key_length = word(rt, key - 0xCu);
            put(rt, frame.at(0x04u), key_length);
            const u32 name_length = word(rt, name - 0xCu);
            put(rt, frame.at(0x08u), name_length);
            const u32 shorter = name_length < key_length ? frame.at(0x08u) : frame.at(0x04u);
            const u32 differs = call(rt, ctx, kMemcmp, {key, name, word(rt, shorter)});
            if (differs == 0u && key_length == name_length) break;
            entry = word(rt, entry);
            if (entry == sentinel) break;
        }
    }
    if (entry == sentinel) {
        put(rt, out, 0u);
        put(rt, out + 4u, 0u);
        call(rt, ctx, kGuard, {pair});
        ctx.gpr[2] = out;
        return;
    }
    const u32 mutex = owner + 0x6Cu;
    call(rt, ctx, kLock, {mutex});
    call(rt, ctx, kPoolAllocate, {owner + 8u, 0x124u, alignment});
    const u32 object = ctx.gpr[2];
    call(rt, ctx, kUnlock, {mutex});
    if (object == 0u) {
        put(rt, out, 0u);
        put(rt, out + 4u, 0u);
        call(rt, ctx, kFailureCleanup, {owner, entry});
        call(rt, ctx, kGuard, {pair});
        ctx.gpr[2] = out;
        return;
    }
    put(rt, object + 0x48u, 0u);
    for (u32 offset : {0x58u, 0x68u, 0x78u, 0x88u, 0x98u, 0xA8u, 0xB8u}) put(rt, object + offset, 0u);
    for (u32 k = 0u; k < 5u; ++k) put(rt, object + 0xC8u + 0x10u * k, 0u);
    put(rt, object + 0x110u, 0u);
    put(rt, object + 0x114u, 0u);
    put(rt, object + 0x118u, 0u);
    put(rt, object + 0x11Cu, 0u);
    put(rt, object + 0x120u, 0u);
    const u32 holder = word(rt, pair + 4u);
    owner = word(rt, pair);
    retain(rt, ctx, holder);
    put(rt, frame.at(0x0Cu), object);
    retain(rt, ctx, holder);
    retain(rt, ctx, holder);
    call(rt, ctx, kOperatorNew, {0x18u});
    const u32 block = ctx.gpr[2];
    put(rt, block + 4u, 1u);
    put(rt, block, kControlVtable);
    put(rt, block + 8u, 1u);
    put(rt, block + 12u, object);
    put(rt, block + 16u, owner);
    put(rt, block + 20u, holder);
    retain(rt, ctx, holder);
    put(rt, frame.at(0x10u), block);
    release(rt, ctx, holder);
    ctx.gpr[2] = word(rt, frame.at(0x10u));
    if (ctx.gpr[2] == 0u) {
        if (word(rt, object + 0x110u) != 0u) call(rt, ctx, kEntryReset, {object, 0u});
        call(rt, ctx, kListRelease, {word(rt, object + 0x118u), word(rt, object + 0x11Cu), frame.at(0x00u)});
        if (word(rt, object + 0x118u) != 0u) call(rt, ctx, kFreeBlock, {word(rt, object + 0x118u), ctx.gpr[5]});
        const u32 cached = word(rt, object + 0x114u);
        release(rt, ctx, cached);
        call(rt, ctx, kLock, {owner + 0x6Cu});
        call(rt, ctx, kPoolFree, {owner + 8u, object});
        const u32 largest = call(rt, ctx, kPoolLargest, {owner + 8u});
        if (largest == word(rt, owner + 0x68u)) call(rt, ctx, kUnlockAll, {owner + 0x6Cu});
        call(rt, ctx, kUnlock, {owner + 0x6Cu});
        call(rt, ctx, kListErase, {owner + 0x98u, owner + 8u});
    }
    release(rt, ctx, holder);
    call(rt, ctx, kLink, {frame.at(0x10u), object, object});
    release(rt, ctx, holder);
    put(rt, entry + 0xCu, word(rt, frame.at(0x0Cu)));
    const u32 shared = word(rt, frame.at(0x10u));
    const u32 cache = entry + 0x10u;
    if (shared != 0u) put(rt, shared + 8u, word(rt, shared + 8u) + 1u), ctx.gpr[2] = 1u;
    const u32 old = word(rt, cache);
    if (old != 0u) {
        const u32 weak = word(rt, old + 8u);
        put(rt, old + 8u, weak - 1u);
        ctx.gpr[2] = 1u;
        if (weak == 1u) call_slot(rt, ctx, old, 0x0Cu);
    }
    put(rt, cache, shared);
    const u32 result_object = word(rt, frame.at(0x0Cu));
    const u32 result_block = word(rt, frame.at(0x10u));
    put(rt, out, result_object);
    put(rt, out + 4u, result_block);
    if (result_block != 0u) {
        retain(rt, ctx, result_block);
        release(rt, ctx, word(rt, frame.at(0x10u)));
    }
    call(rt, ctx, kGuard, {pair});
    ctx.gpr[2] = out;
}

} // namespace
} // namespace big_08BC7948
} // namespace gt::game

GT_DECOMP(0x08BC7948u, gt::game::big_08BC7948::func_08BC7948, gt::ReturnKind::Word);
