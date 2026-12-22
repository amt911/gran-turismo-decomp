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

void func_08B3EE94(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = ctx.gpr[4];
    const u32 item = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 pool = word(rt, table + 0x2Cu);
    const u32 key = half(rt, item);
    const u32 node = new_node(rt, ctx, pool, item);
    ctx.gpr[2] = insert_node(rt, table, 4u, key, node).v0;
}

constexpr u32 kLock = 0x08B344E0u;
constexpr u32 kUnlock = 0x08B3457Cu;
constexpr u32 kVoiceInit = 0x08B3E45Cu;
constexpr u32 kVoiceTable = 0x454u;
constexpr u32 kVoicePool = 0xCCu;

void func_08B43014(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    const u32 third = ctx.gpr[7];
    const u32 byte_t0 = ctx.gpr[8] & 0xFFu;
    const u32 byte_t1 = ctx.gpr[9] & 0xFFu;
    const u32 value_t2 = ctx.gpr[10];
    u32 flag = ctx.gpr[11] & 0xFFu;
    GuestFrame frame(ctx, 0x50u);
    u32 vtable = word(rt, self);
    const s32 ready = static_cast<s32>(call_indirect(rt, ctx, word(rt, vtable + 0x90u), {self}));
    if (ready < 0) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    const bool check_byte = flag != 0u;
    vtable = word(rt, self);
    if (check_byte) flag = byte(rt, self + 0x936u) != 0u ? 1u : 0u;
    const u32 lock = self + 0x12Cu;
    put(rt, frame.at(0x10u), lock);
    const u32 kind = call_indirect(rt, ctx, word(rt, vtable + 0x90u), {self}) & 0xFFFFu;
    (void)call_full(rt, ctx, kLock, {word(rt, frame.at(0x10u))});
    const u32 id = call_full(rt, ctx, 0x08B42204u, {self}).v0;
    if (static_cast<s32>(id) < 0) {
        (void)call_full(rt, ctx, kUnlock, {word(rt, frame.at(0x10u))});
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    const u32 pool = self + kVoicePool;
    const u32 voice = call_full(rt, ctx, kAllocFromPool, {pool, 0x60u, 0x10u}).v0;
    if (voice != 0u) {
        put(rt, frame.at(0u), kind);
        put(rt, frame.at(8u), 0xFFFFFFFFu);
        put(rt, frame.at(4u), flag);
        put(rt, frame.at(0xCu), pool);
        const u32 short_id = static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(id)));
        (void)call_full(rt, ctx, kVoiceInit, {voice, short_id, first, value_t2, second, third, byte_t0, byte_t1});
    }
    vtable = word(rt, self);
    const u32 voice_id = signed_half(rt, voice);
    const u32 voice_group = signed_half(rt, voice + 0x28u);
    const u32 table = self + kVoiceTable;
    const u32 current = call_indirect(rt, ctx, word(rt, vtable + 0x90u), {self});
    const u32 short_current = static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(current)));
    put(rt, frame.at(0u), 0xFFFFFFFFu);
    (void)call_full(rt, ctx, 0x08B42E74u, {self, voice_id, voice_group, short_current, 0u, 0u, value_t2, flag});
    const u32 node = new_node(rt, ctx, pool, voice);
    (void)insert_node(rt, table, 0x80u, id, node);
    (void)call_full(rt, ctx, kUnlock, {word(rt, frame.at(0x10u))});
    ctx.gpr[2] = id;
}

void func_08B452EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 descriptor = ctx.gpr[7];
    const u32 size = ctx.gpr[8];
    GuestFrame frame(ctx, 0x50u);
    if (size < 0x18u) {
        put(rt, frame.at(0x14u), self);
        ctx.gpr[2] = 1u;
        return;
    }
    put(rt, frame.at(0x14u), self);
    const u32 entry = call_full(rt, ctx, 0x08B3EBD0u, {self + 0x154u, signed_half(rt, descriptor + 0xAu)}).v0;
    if (entry == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 bank = word(rt, entry);
    if (bank == 0u) {
        ctx.gpr[2] = self;
        return;
    }
    const u32 table = self + kVoiceTable;
    const u32 capacity = word(rt, table + 0x480u);
    const u32 sound_id = signed_half(rt, descriptor + 8u);
    for (u32 i = 0u; i != capacity; ++i) {
        if (byte(rt, table + 0x400u + i) != 0u && word(rt, table + 0x200u + 4u * i) == sound_id) {
            if (word(rt, table + 4u * i) != 0u) {
                ctx.gpr[2] = table + 4u * i;
                return;
            }
            break;
        }
    }
    u32 stream = 0u;
    if (byte(rt, descriptor + 0xEu) != 0u) {
        stream = size < bank + 0x18u ? 0u : descriptor + 0x18u;
    }
    put(rt, frame.at(0x10u), stream);
    const u32 pool = self + kVoicePool;
    const u32 format = word(rt, entry + 4u);
    const u32 byte8 = byte(rt, entry + 8u);
    const u32 byte9 = byte(rt, entry + 9u);
    const u32 voice = call_full(rt, ctx, kAllocFromPool, {pool, 0x60u, 0x10u}).v0;
    if (voice != 0u) {
        const u32 voice_id = signed_half(rt, descriptor + 8u);
        const u32 halfword_c = half(rt, descriptor + 0xCu);
        const u32 byte_f = byte(rt, descriptor + 0xFu);
        const u32 halfword_a = signed_half(rt, descriptor + 0xAu);
        const u32 data = word(rt, frame.at(0x10u));
        put(rt, frame.at(0u), halfword_c);
        put(rt, frame.at(4u), byte_f);
        put(rt, frame.at(8u), halfword_a);
        put(rt, frame.at(0xCu), pool);
        (void)call_full(rt, ctx, kVoiceInit, {voice, voice_id, 0u, data, bank, format, byte8, byte9});
    }
    const u32 low = word(rt, descriptor + 0x10u);
    const u32 high = word(rt, descriptor + 0x14u);
    put(rt, voice + 0x18u, low);
    put(rt, voice + 0x1Cu, high);
    {
        const u32 a1 = word(rt, entry + 0xCu);
        const u32 a2 = word(rt, entry + 0x10u);
        const u32 a3 = word(rt, entry + 0x14u);
        (void)call_full(rt, ctx, 0x08B3E64Cu, {voice, a1, a2, a3});
    }
    const u32 key = signed_half(rt, voice);
    const u32 node = new_node(rt, ctx, pool, voice);
    (void)insert_node(rt, table, 0x80u, key, node);
    if (static_cast<s32>(signed_half(rt, voice + 0x28u)) >= 0 && word(rt, entry + 0xCu) != 0u) {
        const u32 a1 = signed_half(rt, descriptor + 0xCu);
        const u32 a2 = signed_half(rt, voice);
        (void)call_full(rt, ctx, 0x08B3ED00u, {entry, a1, a2});
    }
    const u32 channel_key = signed_half(rt, voice + 0x16u);
    const u32 channel = call_full(rt, ctx, 0x08B3F098u,
                                  {word(rt, frame.at(0x14u)) + 0x8DCu, ctx.gpr[5], channel_key,
                                   static_cast<u32>(static_cast<s32>(channel_key) >> 31)})
                            .v0;
    if (channel == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    if (byte(rt, channel + 5u) == 0u) put_byte(rt, channel + 5u, 1u);
    ctx.gpr[2] = 1u;
}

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

void func_08AC8110(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x60u);
    const u32 source = self + 0x34u;
    const u32 buffer = self + 0x640u;
    const u32 mutex = self + 8u;
    const u32 file = self + 0x438u;
    const u32 decoder = self + 0x5BCu;
    for (;;) {
        const u32 opened = call_full(rt, ctx, 0x08B0C99Cu, {file, source, 0u, 0u}).v0;
        if (static_cast<s32>(opened) < 0) break;
        put(rt, frame.at(0x14u), buffer);
        put(rt, frame.at(0x18u), opened);
        u32 position = call_full(rt, ctx, 0x08B0C650u, {file, frame.at(0x14u)}).v0;
        if (static_cast<s32>(position) < 0) put_byte(rt, self + 0x566u, 0u);
        u32 blocks = 0u;
        if (byte(rt, self + 0x566u) != 0u) {
            if (call_full(rt, ctx, 0x08AC6FE0u, {decoder, buffer, 0x20000u}).v0 != 0u) {
                blocks = word(rt, decoder + 0x30u);
                const u32 a = word(rt, decoder + 0x3Cu);
                const u32 b = word(rt, decoder + 0x40u);
                const u32 c = word(rt, decoder + 0x44u);
                put(rt, self + 0x5ACu, a);
                put(rt, self + 0x5B0u, b);
                put(rt, self + 0x5B4u, c);
                put(rt, self + 0x5A8u, 0u);
                put(rt, self + 0x5B8u, 0u);
            } else {
                put_byte(rt, self + 0x566u, 0u);
            }
        }
        if (static_cast<s32>(word(rt, self + 0x598u)) < 0 && byte(rt, self + 0x566u) != 0u) {
            (void)call_full(rt, ctx, kMutexLock, {mutex});
            put(rt, self + 0x5A0u, blocks << 11);
            const u32 handle = call_full(rt, ctx, 0x08AF0508u, {0xFFFFFFFFu, blocks, self + 0x26680u, blocks << 11}).v0;
            put(rt, self + 0x598u, handle);
            put_byte(rt, self + 0x568u, 1u);
            const u32 thread = start_thread(rt, ctx, frame.at(0x24u), 0x08AC7E54u, self);
            put(rt, self + 0x574u, thread);
            (void)call_full(rt, ctx, kMutexUnlock, {mutex});
        }
        u32 finished = 0u;
        if (byte(rt, self + 0x566u) != 0u) {
            put_byte(rt, self + 0x567u, 1u);
            const u32 thread = start_thread(rt, ctx, frame.at(0x1Cu), 0x08AC7D2Cu, self);
            put(rt, self + 0x570u, thread);
        }
        while (byte(rt, self + 0x566u) != 0u && finished == 0u) {
            finished = call_full(rt, ctx, 0x08AC7508u, {decoder}).v0;
            if (call_full(rt, ctx, 0x08AC7488u, {decoder}).v0 == 0u) {
                (void)call_full(rt, ctx, 0x08B2E2B8u, {0x4E20u});
                continue;
            }
            if (call_full(rt, ctx, 0x08AC7384u, {decoder, frame.at(0u), frame.at(4u), frame.at(8u)}).v0 == 0u) {
                put_byte(rt, self + 0x566u, 0u);
                break;
            }
            u32 length = word(rt, frame.at(4u));
            if (length == 0u) continue;
            const u32 offset = word(rt, frame.at(8u));
            if (position != offset) {
                const GuestResult seek = call_full(rt, ctx, 0x08B0C5C0u, {file, 0u, offset, 0u});
                if (static_cast<s32>(seek.v1) < 0) put_byte(rt, self + 0x566u, 0u);
                if (byte(rt, self + 0x566u) == 0u) break;
                length = word(rt, frame.at(4u));
                position = offset;
            }
            put(rt, frame.at(0xCu), word(rt, frame.at(0u)));
            put(rt, frame.at(0x10u), length);
            const u32 read = call_full(rt, ctx, 0x08B0C650u, {file, frame.at(0xCu)}).v0;
            position += read;
            if (read != word(rt, frame.at(4u))) put_byte(rt, self + 0x566u, 0u);
            if (byte(rt, self + 0x566u) == 0u) break;
            if (call_full(rt, ctx, 0x08AC7428u, {decoder}).v0 == 0u) put_byte(rt, self + 0x566u, 0u);
            if (byte(rt, self + 0x566u) == 0u) break;
        }
        const u32 reader = word(rt, self + 0x570u);
        put_byte(rt, self + 0x567u, 0u);
        if (reader != 0u) {
            (void)call_full(rt, ctx, kJoinThread, {reader});
            put(rt, self + 0x570u, 0u);
        }
        (void)call_full(rt, ctx, 0x08AC7140u, {decoder});
        (void)call_full(rt, ctx, 0x08B0C778u, {file});
        (void)call_full(rt, ctx, kMutexLock, {mutex});
        u32 again = 0u;
        if (byte(rt, self + 0x566u) != 0u) again = byte(rt, self + 0x564u);
        (void)call_full(rt, ctx, kMutexUnlock, {mutex});
        if (again == 0u) break;
    }
    (void)call_full(rt, ctx, 0x08AC7E5Cu, {self});
    (void)call_full(rt, ctx, kMutexLock, {mutex});
    const u32 player_thread = word(rt, self + 0x574u);
    put_byte(rt, self + 0x568u, 0u);
    put(rt, self + 0x574u, 0u);
    (void)call_full(rt, ctx, kMutexUnlock, {mutex});
    if (player_thread != 0u) (void)call_full(rt, ctx, kJoinThread, {player_thread});
    (void)call_full(rt, ctx, 0x08AF07C8u, {word(rt, self + 0x598u), 1u});
    put_byte(rt, self + 0x569u, 1u);
    ctx.gpr[2] = 1u;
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

void func_08BE476C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 pair = ctx.gpr[5];
    const u32 size = ctx.gpr[6];
    const u32 alignment = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    u32 owner = word(rt, pair);
    if (owner == 0u) {
        put(rt, frame.at(8u), 0u);
        put(rt, frame.at(0xCu), 0u);
    } else {
        const u32 owner_mutex = owner + 0x6Cu;
        (void)call_full(rt, ctx, kMutexLock, {owner_mutex});
        const u32 memory = call_full(rt, ctx, kAllocFromPool, {owner + 8u, size, alignment}).v0;
        (void)call_full(rt, ctx, kMutexUnlock, {owner_mutex});
        const u32 counted = word(rt, pair + 4u);
        const u32 pool_owner = word(rt, pair);
        if (counted != 0u) add_reference(rt, counted);
        put(rt, frame.at(8u), memory);
        if (counted != 0u) {
            add_reference(rt, counted);
            add_reference(rt, counted);
        }
        const u32 block = call_full(rt, ctx, kNew, {0x18u}).v0;
        put(rt, block + 4u, 1u);
        put(rt, block, kBlockVtable);
        put(rt, block + 8u, 1u);
        put(rt, block + 0xCu, memory);
        put(rt, block + 0x10u, pool_owner);
        put(rt, block + 0x14u, counted);
        if (counted != 0u) add_reference(rt, counted);
        put(rt, frame.at(0xCu), block);
        if (counted != 0u) release(rt, ctx, counted);
        if (word(rt, frame.at(0xCu)) == 0u) {
            const u32 mutex = pool_owner + 0x6Cu;
            const u32 pool = pool_owner + 8u;
            (void)call_full(rt, ctx, kMutexLock, {mutex});
            (void)call_full(rt, ctx, 0x08B2CE7Cu, {pool, memory});
            if (call_full(rt, ctx, 0x08B2D1A8u, {pool}).v0 == word(rt, pool_owner + 0x68u)) {
                (void)call_full(rt, ctx, 0x08B34CA0u, {mutex});
            }
            (void)call_full(rt, ctx, kMutexUnlock, {mutex});
        }
        if (counted != 0u) release(rt, ctx, counted);
        (void)call_full(rt, ctx, kAssignPair, {frame.at(0xCu), memory, memory});
        if (counted != 0u) release(rt, ctx, counted);
    }
    (void)call_full(rt, ctx, 0x08BE43B0u, {frame.at(0u), frame.at(8u)});
    const u32 object = call_full(rt, ctx, kNew, {0xA0u}).v0;
    (void)call_full(rt, ctx, 0x08BE45C4u, {object, frame.at(0u), size, 0u});
    put(rt, out, object);
    const u32 holder = call_full(rt, ctx, kNew, {0x10u}).v0;
    put(rt, holder + 4u, 1u);
    put(rt, holder, kObjectHolderVtable);
    put(rt, holder + 8u, 1u);
    put(rt, holder + 0xCu, object);
    put(rt, out + 4u, holder);
    if (holder == 0u && object != 0u) {
        (void)call_full(rt, ctx, 0x08BE427Cu, {object + 0x98u});
        (void)call_full(rt, ctx, 0x08B28BE0u, {object + 0x6Cu});
        (void)call_full(rt, ctx, 0x08B2C3BCu, {object + 8u});
        const u32 counted = word(rt, object + 4u);
        if (counted != 0u) release(rt, ctx, counted);
        (void)call_full(rt, ctx, 0x08B64654u, {object});
    }
    (void)call_full(rt, ctx, kAssignPair, {out + 4u, object, object});
    const u32 first = word(rt, frame.at(4u));
    if (first != 0u) release(rt, ctx, first);
    const u32 second = word(rt, frame.at(0xCu));
    if (second != 0u) release(rt, ctx, second);
    ctx.gpr[2] = out;
}

constexpr u32 kEntries = 0x2D4u;     // 8 bytes each: buffer, key halfword, class byte, priority byte
constexpr u32 kCount = 0x4D4u;
constexpr u32 kClassOf = 0x08B1205Cu;
constexpr u32 kRelease = 0x08B2C124u;
constexpr u32 kTouch = 0x08B2C1C0u;

void func_08B137E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 key = ctx.gpr[5];
    const u32 priority = ctx.gpr[6] & 0xFFu;
    GuestFrame frame(ctx, 0x60u);
    const u32 heap = self + 0x280u;
    const u32 locked = word(rt, self + 0x2D0u);
    if (locked != 0u) (void)call_full(rt, ctx, 0x08B2C248u, {heap, locked});

    const s32 count = static_cast<s32>(word(rt, self + kCount));
    bool hit = count < 0;
    u32 found = 0u;
    if (count > 0) {
        for (u32 i = 0u; i != static_cast<u32>(count); ++i) {
            if (half(rt, self + kEntries + 4u + 8u * i) == key) {
                hit = true;
                found = i;
                break;
            }
        }
    }

    if (hit) {
        // Move the entry towards the front while the one before it does not rank above it.
        u32 index = found;
        for (u32 steps = 1u; index > 0u; ++steps) {
            const u32 previous = self + kEntries + 8u * (index - 1u);
            const u32 current = self + kEntries + 8u * index;
            const s32 before = static_cast<s32>(call_full(rt, ctx, kClassOf, {byte(rt, previous + 6u)}).v0);
            put(rt, frame.at(0x10u), steps);
            const s32 after = static_cast<s32>(call_full(rt, ctx, kClassOf, {byte(rt, current + 6u)}).v0);
            const bool stays = before == after ? byte(rt, previous + 7u) < byte(rt, current + 7u) : before < after;
            if (stays) break;
            const u32 current0 = word(rt, current);
            const u32 current1 = word(rt, current + 4u);
            put(rt, frame.at(0u), current0);
            put(rt, frame.at(4u), current1);
            const u32 previous0 = word(rt, previous);
            const u32 previous1 = word(rt, previous + 4u);
            put(rt, current, previous0);
            put(rt, current + 4u, previous1);
            put(rt, previous + 4u, current1);
            put(rt, previous, current0);
            --index;
        }
        const u32 buffer = word(rt, self + kEntries + 8u * index);
        const u32 result = call_full(rt, ctx, kTouch, {heap, buffer}).v0;
        put(rt, self + 0x2D0u, buffer);
        ctx.gpr[2] = result;
        return;
    }

    const u32 range = word(rt, self + 0x248u) + (key << 1);
    const u32 last = half(rt, range + 2u);
    const u32 first = half(rt, range);
    const u32 blocks = last - first;
    put(rt, frame.at(0x24u), first);
    put(rt, frame.at(0x20u), word(rt, self + 0x244u) + (first << 6));
    const u32 bytes = blocks << 6;
    u32 buffer = 0u;
    for (;;) {
        buffer = call_full(rt, ctx, 0x08B2BFDCu, {heap, bytes}).v0;
        if (buffer != 0u) break;
        const u32 evicted = word(rt, self + kCount) - 1u;
        put(rt, self + kCount, evicted);
        (void)call_full(rt, ctx, kRelease, {heap, word(rt, self + kEntries + (evicted << 3))});
    }
    s32 held = static_cast<s32>(word(rt, self + kCount));
    key &= 0xFFFFu;
    put(rt, frame.at(0x14u), key);
    put(rt, frame.at(0x18u), blocks & 0xFFu);
    put(rt, frame.at(0x1Cu), priority);
    if (held == 0x40) {
        const u32 oldest = word(rt, self + 0x4CCu);
        put(rt, self + kCount, 0x3Fu);
        (void)call_full(rt, ctx, kRelease, {heap, oldest});
        held = static_cast<s32>(word(rt, self + kCount));
    }
    s32 position = 0;
    if (held > 0) {
        const s32 wanted = static_cast<s32>(call_full(rt, ctx, kClassOf, {word(rt, frame.at(0x18u))}).v0);
        u32 entry = self + kEntries;
        do {
            const s32 other = static_cast<s32>(call_full(rt, ctx, kClassOf, {byte(rt, entry + 6u)}).v0);
            const bool before = wanted == other ? word(rt, frame.at(0x1Cu)) < byte(rt, entry + 7u) : wanted < other;
            if (before) break;
            entry += 8u;
            ++position;
        } while (position != held);
    }
    if (position < held) {
        s32 i = held;
        do {
            const u32 from = self + kEntries + 8u * static_cast<u32>(i - 1);
            const u32 low = word(rt, from);
            const u32 high = word(rt, from + 4u);
            --i;
            put(rt, from + 8u, low);
            put(rt, from + 12u, high);
        } while (position < i);
    }
    const u32 entry = self + kEntries + (static_cast<u32>(position) << 3);
    put_byte(rt, entry + 7u, word(rt, frame.at(0x1Cu)));
    put_byte(rt, entry + 6u, word(rt, frame.at(0x18u)));
    const u32 stored_key = word(rt, frame.at(0x14u));
    put(rt, entry, buffer);
    put_half(rt, entry + 4u, stored_key);
    put(rt, self + kCount, word(rt, self + kCount) + 1u);
    const u32 data = call_full(rt, ctx, kTouch, {heap, buffer}).v0;
    const u32 kind = word(rt, self + 0x208u);
    if (kind == 0x71D319F3u) {
        (void)call_full(rt, ctx, 0x08B11F30u, {self, word(rt, frame.at(0x20u)), data, bytes});
    } else if (kind == 0x515111D3u) {
        const u32 source = word(rt, self + 0x248u) + word(rt, frame.at(0x24u));
        (void)call_full(rt, ctx, 0x08B1202Cu, {data, source, bytes});
    } else {
        (void)call_full(rt, ctx, 0x08B36018u, {data, 0u, bytes});
    }
    put(rt, self + 0x2D0u, buffer);
    ctx.gpr[2] = data;
}

constexpr u32 kEmptyString = 0x08D74FD0u;
constexpr u32 kAssert = 0x08A5BB7Cu;
constexpr u32 kStringFromText = 0x08B85EB8u;
constexpr u32 kDestroyString = 0x08A5B9ECu;

// The inlined destructor of a reference-counted string: the representation starts 0xC bytes before the text.
void drop_string(Runtime &rt, AllegrexContext &ctx, u32 text, u32 allocator) {
    const u32 representation = text - 0xCu;
    if (representation == kEmptyString) return;
    if (static_cast<s32>(call_full(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}).v0) <= 0) {
        (void)call_full(rt, ctx, 0x08B8542Cu, {representation, allocator});
    }
}

void func_08AA15C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x70u);
    const u32 memory = call_full(rt, ctx, 0x08A5BC20u, {0x7Cu, 4u}).v0;
    (void)call_full(rt, ctx, 0x08A8E85Cu, {memory});
    put(rt, frame.at(0x10u), memory);
    (void)call_full(rt, ctx, 0x08A8C1D4u, {frame.at(0x14u), frame.at(0x10u)});
    (void)call_full(rt, ctx, kStringFromText, {frame.at(0xCu), 0x08C8FBD8u, frame.at(3u)});
    (void)call_full(rt, ctx, 0x08A6B5E0u, {frame.at(0x18u), frame.at(0xCu)});
    drop_string(rt, ctx, word(rt, frame.at(0xCu)), frame.at(1u));
    (void)call_full(rt, ctx, 0x08A690E4u, {frame.at(0x1Cu), frame.at(0x18u)});
    (void)call_full(rt, ctx, 0x08A76764u, {frame.at(0x2Cu), frame.at(0x1Cu)});
    const u32 target = word(rt, frame.at(0x14u));
    if (target == 0u) (void)call_full(rt, ctx, kAssert, {0x08CB2A4Cu});
    (void)call_full(rt, ctx, kStringFromText, {frame.at(8u), 0x08CB2A58u, frame.at(2u)});
    (void)call_full(rt, ctx, 0x08A76724u, {frame.at(0x20u), frame.at(8u)});
    (void)call_full(rt, ctx, 0x08A8D1E0u, {target, frame.at(0x2Cu), frame.at(0x20u)});
    (void)call_full(rt, ctx, 0x08A75A88u, {frame.at(0x20u)});
    drop_string(rt, ctx, word(rt, frame.at(8u)), frame.at(0u));
    u32 object = word(rt, frame.at(0x18u));
    if (object == 0u) (void)call_full(rt, ctx, kAssert, {0x08CB2A68u});
    const u32 name = call_indirect(rt, ctx, word(rt, word(rt, object) + 0xDCu), {object, 0u});
    object = word(rt, frame.at(0x18u));
    if (object == 0u) (void)call_full(rt, ctx, kAssert, {0x08CB2A68u});
    const u32 length = call_indirect(rt, ctx, word(rt, word(rt, object) + 0xD8u), {object});
    const u32 result = frame.at(4u);
    (void)call_full(rt, ctx, 0x08A950D0u, {result, name, length, 0x10u});
    if (out != result) (void)call_full(rt, ctx, 0x08A5BAD8u, {out, word(rt, result)});
    (void)call_full(rt, ctx, kDestroyString, {result});
    (void)call_full(rt, ctx, kDestroyString, {frame.at(0x34u)});
    (void)call_full(rt, ctx, kDestroyString, {frame.at(0x1Cu)});
    (void)call_full(rt, ctx, kDestroyString, {frame.at(0x18u)});
    (void)call_full(rt, ctx, kDestroyString, {frame.at(0x14u)});
}

}  // namespace
}  // namespace walls_e3
}  // namespace gt::game

GT_DECOMP(0x08B3EE94u, gt::game::walls_e3::func_08B3EE94, gt::ReturnKind::Word);
GT_DECOMP(0x08B43014u, gt::game::walls_e3::func_08B43014, gt::ReturnKind::Word);
GT_DECOMP(0x08B452ECu, gt::game::walls_e3::func_08B452EC, gt::ReturnKind::Word);
GT_DECOMP(0x08AC8110u, gt::game::walls_e3::func_08AC8110, gt::ReturnKind::Word);
GT_DECOMP(0x08BE476Cu, gt::game::walls_e3::func_08BE476C, gt::ReturnKind::Word);
GT_DECOMP(0x08B137E0u, gt::game::walls_e3::func_08B137E0, gt::ReturnKind::Word);
GT_DECOMP(0x08AA15C0u, gt::game::walls_e3::func_08AA15C0, gt::ReturnKind::Word);
