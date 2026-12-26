// Functions that share the helpers of this file.
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 new_node(Game &game, u32 pool, u32 item) {
    const u32 node = func_08B2CB18(game, pool, 0xCu, 0x10u);
    if (node != 0u) {
        put(game, node, item);
        put(game, node + 4u, 0u);
        put(game, node + 8u, 0u);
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
            if (u8_at(rt, used + i) != 0u && word(rt, keys + 4u * i) == key) {
                if (word(rt, table + 4u * i) != 0u) return {true, table + 4u * i};
                break;
            }
        }
        u32 i = 0u;
        if (u8_at(rt, used) != 0u) {
            for (i = 1u; i != capacity && u8_at(rt, used + i) != 0u; ++i) {
            }
        }
        if (i != capacity) {
            put8(rt, used + i, 1u);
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
            if (j >= limit || u8_at(rt, used + static_cast<u32>(j)) == 0u) continue;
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
            if (j >= limit || j < 0 || u8_at(rt, used + static_cast<u32>(j)) == 0u) continue;
            const u32 following = word(rt, table + 4u * static_cast<u32>(j));
            if (following == 0u) continue;
            put(rt, following + 4u, node);
            put(rt, node + 8u, following);
            return {false, following};
        }
    }
    return {false, 0u};
}

u32 start_thread(Game &game, u32 functor, u32 routine, u32 player) {
    put(game, functor, routine);
    put(game, functor + 4u, player);
    const u32 priority = func_08B2E314(game, 6u, 0u);
    const u32 value = func_08B2E134(game, priority);
    return func_08AC79B0(game, functor, value);
}

void release(Game &game, u32 block) {
    const u32 strong = word(game, block + 4u);
    put(game, block + 4u, strong - 1u);
    if (strong != 1u) return;
    call_pointer(game, word(game, word(game, block) + 8u), {block});
    const u32 weak = word(game, block + 8u);
    put(game, block + 8u, weak - 1u);
    if (weak != 1u) return;
    call_pointer(game, word(game, word(game, block) + 0xCu), {block});
}

void add_reference(Runtime &rt, u32 block) {
    put(rt, block + 4u, word(rt, block + 4u) + 1u);
}

} // namespace

GT_FUNCTION(0x08AC8110u, func_08AC8110, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x60u);
    const u32 source = self + 0x34u;
    const u32 buffer = self + 0x640u;
    const u32 mutex = self + 8u;
    const u32 file = self + 0x438u;
    const u32 decoder = self + 0x5BCu;
    for (;;) {
        const u32 opened = func_08B0C99C(game, file, source, 0u, 0u);
        if (static_cast<s32>(opened) < 0) break;
        put(game, frame.at(0x14u), buffer);
        put(game, frame.at(0x18u), 0x20000u);  // the read size; the asm sets it in the delay slot of the test of `opened`
        u32 position = func_08B0C650(game, file, frame.at(0x14u));
        if (static_cast<s32>(position) < 0) put8(game, self + 0x566u, 0u);
        u32 blocks = 0u;
        if (u8_at(game, self + 0x566u) != 0u) {
            if (func_08AC6FE0(game, decoder, buffer, 0x20000u) != 0u) {
                blocks = word(game, decoder + 0x30u);
                const u32 a = word(game, decoder + 0x3Cu);
                const u32 b = word(game, decoder + 0x40u);
                const u32 c = word(game, decoder + 0x44u);
                put(game, self + 0x5ACu, a);
                put(game, self + 0x5B0u, b);
                put(game, self + 0x5B4u, c);
                put(game, self + 0x5A8u, 0u);
                put(game, self + 0x5B8u, 0u);
            } else {
                put8(game, self + 0x566u, 0u);
            }
        }
        if (static_cast<s32>(word(game, self + 0x598u)) < 0 && u8_at(game, self + 0x566u) != 0u) {
            func_08B34888(game, mutex);
            put(game, self + 0x5A0u, blocks << 11);
            const u32 handle = func_08AF0508(game, 0xFFFFFFFFu, blocks, self + 0x26680u, blocks << 11);
            put(game, self + 0x598u, handle);
            put8(game, self + 0x568u, 1u);
            const u32 thread = start_thread(game, frame.at(0x24u), 0x08AC7E54u, self);
            put(game, self + 0x574u, thread);
            func_08B34B24(game, mutex);
        }
        u32 finished = 0u;
        if (u8_at(game, self + 0x566u) != 0u) {
            put8(game, self + 0x567u, 1u);
            const u32 thread = start_thread(game, frame.at(0x1Cu), 0x08AC7D2Cu, self);
            put(game, self + 0x570u, thread);
        }
        while (u8_at(game, self + 0x566u) != 0u && finished == 0u) {
            finished = func_08AC7508(game, decoder);
            if (func_08AC7488(game, decoder) == 0u) {
                func_08B2E2B8(game, 0x4E20u);
                continue;
            }
            if (func_08AC7384(game, decoder, frame.at(0u), frame.at(4u), frame.at(8u)) == 0u) {
                put8(game, self + 0x566u, 0u);
                break;
            }
            u32 length = word(game, frame.at(4u));
            if (length == 0u) continue;
            const u32 offset = word(game, frame.at(8u));
            if (position != offset) {
                const u64 seek = func_08B0C5C0(game, file, 0u, offset, 0u);
                if (static_cast<s32>(static_cast<u32>(seek >> 32)) < 0) put8(game, self + 0x566u, 0u);
                if (u8_at(game, self + 0x566u) == 0u) break;
                length = word(game, frame.at(4u));
                position = offset;
            }
            put(game, frame.at(0xCu), word(game, frame.at(0u)));
            put(game, frame.at(0x10u), length);
            const u32 read = func_08B0C650(game, file, frame.at(0xCu));
            position += read;
            if (read != word(game, frame.at(4u))) put8(game, self + 0x566u, 0u);
            if (u8_at(game, self + 0x566u) == 0u) break;
            if (func_08AC7428(game, decoder, read) == 0u) put8(game, self + 0x566u, 0u);
            if (u8_at(game, self + 0x566u) == 0u) break;
        }
        const u32 reader = word(game, self + 0x570u);
        put8(game, self + 0x567u, 0u);
        if (reader != 0u) {
            func_08AC69C0(game, reader);
            put(game, self + 0x570u, 0u);
        }
        func_08AC7140(game, decoder);
        func_08B0C778(game, file);
        func_08B34888(game, mutex);
        u32 again = 0u;
        if (u8_at(game, self + 0x566u) != 0u) again = u8_at(game, self + 0x564u);
        func_08B34B24(game, mutex);
        if (again == 0u) break;
    }
    func_08AC7E5C(game, self);
    func_08B34888(game, mutex);
    const u32 player_thread = word(game, self + 0x574u);
    put8(game, self + 0x568u, 0u);
    put(game, self + 0x574u, 0u);
    func_08B34B24(game, mutex);
    if (player_thread != 0u) (void)func_08AC69C0(game, player_thread);
    func_08AF07C8(game, word(game, self + 0x598u), 1u);
    put8(game, self + 0x569u, 1u);
    return 1u;
}

GT_FUNCTION(0x08B3EE94u, func_08B3EE94, Void, (Game &game, u32 table, u32 item)) {
    Frame frame(game, 0x10u);
    const u32 pool = word(game, table + 0x2Cu);
    const u32 key = u16_at(game, item);
    const u32 node = new_node(game, pool, item);
    (void)(insert_node(game, table, 4u, key, node).v0);
}

GT_FUNCTION(0x08BE476Cu, func_08BE476C, Void, (Game &game, u32 out, u32 pair_value, u32 size, u32 alignment)) {
    constexpr u32 kBlockVtable = 0x08CC2F90u;
    constexpr u32 kObjectHolderVtable = 0x08CC6928u;
    Frame frame(game, 0x30u);
    u32 owner = word(game, pair_value);
    if (owner == 0u) {
        put(game, frame.at(8u), 0u);
        put(game, frame.at(0xCu), 0u);
    } else {
        const u32 owner_mutex = owner + 0x6Cu;
        func_08B34888(game, owner_mutex);
        const u32 memory = func_08B2CB18(game, owner + 8u, size, alignment);
        func_08B34B24(game, owner_mutex);
        const u32 counted = word(game, pair_value + 4u);
        const u32 pool_owner = word(game, pair_value);
        if (counted != 0u) add_reference(game, counted);
        put(game, frame.at(8u), memory);
        if (counted != 0u) {
            add_reference(game, counted);
            add_reference(game, counted);
        }
        const u32 block = static_cast<u32>(func_08B62344(game, 0x18u));
        put(game, block + 4u, 1u);
        put(game, block, kBlockVtable);
        put(game, block + 8u, 1u);
        put(game, block + 0xCu, memory);
        put(game, block + 0x10u, pool_owner);
        put(game, block + 0x14u, counted);
        if (counted != 0u) add_reference(game, counted);
        put(game, frame.at(0xCu), block);
        if (counted != 0u) release(game, counted);
        if (word(game, frame.at(0xCu)) == 0u) {
            const u32 mutex = pool_owner + 0x6Cu;
            const u32 pool = pool_owner + 8u;
            func_08B34888(game, mutex);
            func_08B2CE7C(game, pool, memory);
            if (func_08B2D1A8(game, pool) == word(game, pool_owner + 0x68u)) {
                func_08B34CA0(game, mutex);
            }
            func_08B34B24(game, mutex);
        }
        if (counted != 0u) release(game, counted);
        func_08B8E380(game, frame.at(0xCu), memory, memory);
        if (counted != 0u) release(game, counted);
    }
    func_08BE43B0(game, frame.at(0u), frame.at(8u));
    const u32 object = static_cast<u32>(func_08B62344(game, 0xA0u));
    func_08BE45C4(game, object, frame.at(0u), size);
    put(game, out, object);
    const u32 holder = static_cast<u32>(func_08B62344(game, 0x10u));
    put(game, holder + 4u, 1u);
    put(game, holder, kObjectHolderVtable);
    put(game, holder + 8u, 1u);
    put(game, holder + 0xCu, object);
    put(game, out + 4u, holder);
    if (holder == 0u && object != 0u) {
        func_08BE427C(game, object + 0x98u);
        func_08B28BE0(game);
        func_08B2C3BC(game, object + 8u);
        const u32 counted = word(game, object + 4u);
        if (counted != 0u) release(game, counted);
        func_08B64654(game, object);
    }
    func_08B8E380(game, out + 4u, object, object);
    const u32 first = word(game, frame.at(4u));
    if (first != 0u) release(game, first);
    const u32 second = word(game, frame.at(0xCu));
    if (second != 0u) release(game, second);
}

} // namespace gt::game
