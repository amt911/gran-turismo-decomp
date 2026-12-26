// Walls, batch e3: functions whose original reaches a blocking or side-effecting import (spec
// docs/superpowers/specs/2026-12-21-synth-blocking-imports-design.md). Hand-written from `tools.disasm`.
//
// Shared by 0x08B3EE94, 0x08B43014 and 0x08B452EC: a slot table of N entries (node pointers at +0, keys at +4N, one "used"
// byte each at +8N, the capacity word at +9N and the insert counter at +9N+4) that keeps its nodes {item, previous, next}
// linked in slot order. N is 4 in the first and 0x80 in the other two.
//
// 0x08B3EE94 (a0 table, a1 item with a halfword key; pool at table +0x2C): inserts a new node unless the key is present.
//
// 0x08B43014 (a0 self, a1, a2, a3, t0, t1, t2, t3): under the lock at self +0x12C takes a free id (func_08B42204), builds a
// 0x60-byte voice from the pool at self +0xCC and inserts it under that id in the table at self +0x454. v0 = the id or -1.
//
// 0x08B452EC (a0 self, a3 descriptor, t0 size): starts the descriptor's sound unless its id is already in the table at
// self +0x454, then marks the channel object found through self +0x8DC.
//
// 0x08AC8110 (a0 player): the streaming thread: reads chunks, feeds the decoder, and restarts while the loop byte +0x564 is set.
//
// 0x08BE476C (a0 out pair, a1 source pair, a2, a3): allocates from the source's pool and wraps the block in two reference-counted
// holders; out = {object, counted block}.
//
// 0x08B137E0 (a0 cache, a1 key, a2 priority): a 64-entry most-recently-used list at +0x2D4; a hit is moved up by priority,
// a miss loads the blocks into a new buffer and inserts it.
//
// 0x08AA15C0 (a0 string out): builds a name from a virtual object and assigns it to *a0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace walls_e3 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest `jal`: v0 / v1 / f0 afterwards are the callee's.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

u32 byte(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
u32 half(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
u32 signed_half(Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(address))));
}

constexpr u32 kAllocFromPool = 0x08B2CB18u;  // (pool, size, alignment) -> block or 0

// A node {item, previous, next} from the pool, or 0.
u32 new_node(Runtime &rt, AllegrexContext &ctx, u32 pool, u32 item) {
    const u32 node = call_full(rt, ctx, kAllocFromPool, {pool, 0xCu, 0x10u}).v0;
    if (node != 0u) {
        put(rt, node, item);
        put(rt, node + 4u, 0u);
        put(rt, node + 8u, 0u);
    }
    return node;
}

struct Insertion {
    bool existing;  // the key already had a node: nothing was stored
    u32 v0;         // v0 as the original leaves it
};

Insertion insert_node(Runtime &rt, u32 table, u32 slots, u32 key, u32 node) {
    const u32 keys = table + 4u * slots;
    const u32 used = table + 8u * slots;
    const u32 capacity_at = table + 9u * slots;
    const u32 capacity = word(rt, capacity_at);
    s32 index = -1;
    if (capacity != 0u) {
        for (u32 i = 0u; i != capacity; ++i) {
            if (byte(rt, used + i) != 0u && word(rt, keys + 4u * i) == key) {
                if (word(rt, table + 4u * i) != 0u) return {true, table + 4u * i};
                break;
            }
        }
        u32 i = 0u;
        if (byte(rt, used) != 0u) {
            for (i = 1u; i != capacity && byte(rt, used + i) != 0u; ++i) {
            }
        }
        if (i != capacity) {
            put_byte(rt, used + i, 1u);
            index = static_cast<s32>(i);
        }
    }
    const u32 slot = static_cast<u32>(index);
    const u32 count = word(rt, capacity_at + 4u) + 1u;
    put(rt, keys + 4u * slot, key);
    put(rt, capacity_at + 4u, count);
    put(rt, table + 4u * slot, node);
    put(rt, node + 4u, 0u);
    if (index > 0) {
        const s32 limit = static_cast<s32>(word(rt, capacity_at));
        for (s32 j = index - 1; j >= 0; --j) {
            if (j >= limit || byte(rt, used + static_cast<u32>(j)) == 0u) continue;
            const u32 previous = word(rt, table + 4u * static_cast<u32>(j));
            if (previous == 0u) continue;
            put(rt, previous + 8u, node);
            put(rt, node + 4u, previous);
            break;
        }
    }
    const s32 next = index + 1;
    put(rt, node + 8u, 0u);
    if (static_cast<u32>(next) < slots) {
        const s32 limit = static_cast<s32>(word(rt, capacity_at));
        for (s32 j = next; j != static_cast<s32>(slots); ++j) {
            if (j >= limit || j < 0 || byte(rt, used + static_cast<u32>(j)) == 0u) continue;
            const u32 following = word(rt, table + 4u * static_cast<u32>(j));
            if (following == 0u) continue;
            put(rt, following + 4u, node);
            put(rt, node + 8u, following);
            return {false, following};
        }
    }
    return {false, 0u};
}

constexpr u32 kLock = 0x08B344E0u;
constexpr u32 kUnlock = 0x08B3457Cu;
constexpr u32 kVoiceInit = 0x08B3E45Cu;
constexpr u32 kVoiceTable = 0x454u;
constexpr u32 kVoicePool = 0xCCu;

constexpr u32 kMutexLock = 0x08B34888u;
constexpr u32 kMutexUnlock = 0x08B34B24u;
constexpr u32 kJoinThread = 0x08AC69C0u;
constexpr u32 kStartThread = 0x08AC79B0u;

// Starts a thread that runs `routine` on the player: {routine, player} is a functor in the caller's frame.
u32 start_thread(Runtime &rt, AllegrexContext &ctx, u32 functor, u32 routine, u32 player) {
    put(rt, functor, routine);
    put(rt, functor + 4u, player);
    const u32 priority = call_full(rt, ctx, 0x08B2E314u, {6u, 0u}).v0;
    const u32 value = call_full(rt, ctx, 0x08B2E134u, {priority}).v0;
    return call_full(rt, ctx, kStartThread, {functor, value}).v0;
}

// Drops one strong reference of a counted block: the last one disposes, then drops the weak count.
void release(Runtime &rt, AllegrexContext &ctx, u32 block) {
    const u32 strong = word(rt, block + 4u);
    put(rt, block + 4u, strong - 1u);
    if (strong != 1u) return;
    (void)call_indirect(rt, ctx, word(rt, word(rt, block) + 8u), {block});
    const u32 weak = word(rt, block + 8u);
    put(rt, block + 8u, weak - 1u);
    if (weak != 1u) return;
    (void)call_indirect(rt, ctx, word(rt, word(rt, block) + 0xCu), {block});
}

void add_reference(Runtime &rt, u32 block) { put(rt, block + 4u, word(rt, block + 4u) + 1u); }

constexpr u32 kNew = 0x08B62344u;
constexpr u32 kAssignPair = 0x08B8E380u;
constexpr u32 kBlockVtable = 0x08CC2F90u;
constexpr u32 kObjectHolderVtable = 0x08CC6928u;

constexpr u32 kEntries = 0x2D4u;     // 8 bytes each: buffer, key halfword, class byte, priority byte
constexpr u32 kCount = 0x4D4u;
constexpr u32 kClassOf = 0x08B1205Cu;
constexpr u32 kRelease = 0x08B2C124u;
constexpr u32 kTouch = 0x08B2C1C0u;

}  // namespace
}  // namespace walls_e3
}  // namespace gt::game

