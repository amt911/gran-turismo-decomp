// Structured rewrites of functions from 08B7E014 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D72.hpp"
#include "gt/globals/08D73.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/threads.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Multiplies the count words of the growable array `record` (count +0x10, capacity +8, data +0x14) by `multiplier` with a
// carry `carry` through the 16-bit halves; a nonzero final carry is appended (growing via 0x08B82260 / memcpy / 0x08B82318).
// `owner` is the allocator object. Returns the array (its new block after a growth).
GT_FUNCTION(0x08B81378u, multiply_add_big_integer, Word, (Game &game, Ptr<Object_08B35E30> owner, Ptr<Object_08B81378_1> record, u32 multiplier, u32 carry)) {
    GT_FRAME(0x20u);
    const Saved saved(game.rt, game.ctx, frame, {{20u, 0x10u}, {19u, 0xCu}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0x14u}, {16u, 0x0u}});
    const u32 count = record->f10;
    Ptr<u32> data = address_of(record->f14[0u]);
    u32 index = 0u;
    bool more;
    do {
        const u32 element = *data;
        index += 1u;
        more = signed_of(index) < signed_of(count);
        const u64 low_product = static_cast<u64>(carry) + static_cast<u64>(element & 0xFFFFu) * multiplier;
        const u32 low_part = static_cast<u32>(low_product);
        const u64 high_product_sum = static_cast<u64>(low_part >> 16) + static_cast<u64>(element >> 16) * multiplier;
        const u32 product = static_cast<u32>(high_product_sum);
        *data = (product << 16) + (low_part & 0xFFFFu);
        carry = product >> 16;
        ++data;
    } while (more);
    if (carry != 0u) {
        if (!(static_cast<s32>(count) < static_cast<s32>(record->f8))) {
            const Ptr<Object_08B81378_1> block = allocate_block_of_class(game, owner, record->f4 + 1u);
            gt_libc_memcpy(game, address_of(block->fC), address_of(record->fC.f0[0u]), record->f10 * 4u + 8u);
            free_block_2(game, owner, pointer_cast<Object_08B82318_1>(record));
            record = block;
        }
        record->f14[count] = carry;
        record->f10 = count + 1u;
    }
    return record;
}

// In state 3: resets eight entries, frees the handle and moves to state 1; answers 0 on success, 0x80440004 otherwise.
GT_FUNCTION(0x08B826A0u, shut_down_channel_thread, Word, (Game &game)) {
    GT_FRAME(0x20u);
    if (g_08D72E4C != 3u) {
        return 0x80440004u;
    }
    for (u32 index = 0u; index < 8u; ++index) stop_channel(game, index);
    const u32 handle = g_08D740E8;
    g_08D72E50 = 1u;
    platform::set_event_flag(game, handle, 1u);
    platform::wait_thread_end(game, g_08D740D4, 0u);
    platform::delete_thread(game, g_08D740D4);
    const u32 last = g_08D740E8;
    g_08D72E50 = 0u;
    g_08D72E4C = 1u;
    platform::delete_event_flag(game, last);
    g_08D740E8 = 0xFFFFFFFFu;
    return 0u;
}

// Stores an 8-entry record (index 0..7, 0x40 bytes each, table 0x08D73CD4) from two pointers (or one shared handle when
// flags & 0x400) and flags; answers a 0x8044000x status on failure, 0 after writing the record.
GT_FUNCTION(0x08B82764u, set_channel_data, Word, (Game &game, u32 index, u32 first, u32 second, u32 flags)) {
    GT_FRAME(0x20u);
    if (index >= 8u) {
        return 0x80440005u;
    }
    if (second > 0x01800000u) {
        return 0x80440007u;
    }
    // The callee gets the failed range test (0) and the status prefix left in the second and third argument registers.
    if (is_channel_playing(game, index) != 0u) {
        return 0x80440009u;
    }
    const bool shared = (flags & 0x400u) != 0u;
    if (shared ? first != 0u : first == 0u) {
        return 0x80440006u;
    }
    if (shared ? second != 0u : second == 0u) {
        return 0x80440007u;
    }
    const Ptr<Object_08B82764_record> record = table_08D73CD4 + index * 0x40u;
    record->f0 = shared ? 0u : first;
    record->f4 = shared ? 0u : second;
    record->f8 = 0x1000u;
    record->fC = 0x1000u;
    record->f10 = 0u;
    record->f14 = 0u;
    record->f18 = flags;
    record->f1C = 0u;
    record->f20 = 0u;
    record->f24 = 0u;
    record->f28 = 0u;
    record->f2C = 0u;
    record->f30 = 0u;
    record->f32 = 0u;
    record->f38 = 0x70u;
    record->f3C = 0u;
    return 0u;
}

} // namespace gt::game
