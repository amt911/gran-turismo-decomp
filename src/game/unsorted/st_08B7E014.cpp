// Structured rewrites of functions from 08B7E014 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Multiplies the count words of the growable array `record` (count +0x10, capacity +8, data +0x14) by `multiplier` with a
// carry `carry` through the 16-bit halves; a nonzero final carry is appended (growing via 0x08B82260 / memcpy / 0x08B82318).
// `owner` is the allocator object. Returns the array (its new block after a growth).
GT_FUNCTION(0x08B81378u, func_08B81378, Word, (Game &game, u32 owner, u32 record, u32 multiplier, u32 carry)) {
    Frame frame(game, 0x20u);
    const Saved saved(game.rt, game.ctx, frame, {{20u, 0x10u}, {19u, 0xCu}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0x14u}, {16u, 0x0u}});
    const u32 count = word(game, record + 0x10u);
    u32 data = record + 0x14u;
    u32 index = 0u;
    bool more;
    do {
        const u32 element = word(game, data);
        index += 1u;
        more = signed_of(index) < signed_of(count);
        const u64 low_product = static_cast<u64>(carry) + static_cast<u64>(element & 0xFFFFu) * multiplier;
        const u32 low_part = static_cast<u32>(low_product);
        const u64 high_product_sum = static_cast<u64>(low_part >> 16) + static_cast<u64>(element >> 16) * multiplier;
        const u32 product = static_cast<u32>(high_product_sum);
        put(game, data, (product << 16) + (low_part & 0xFFFFu));
        carry = product >> 16;
        data += 4u;
    } while (more);
    if (carry != 0u) {
        if (!(static_cast<s32>(count) < static_cast<s32>(word(game, record + 8u)))) {
            const u32 block = func_08B82260(game, owner, word(game, record + 4u) + 1u);
            gt_libc_memcpy(game, block + 0xCu, record + 0xCu, word(game, record + 0x10u) * 4u + 8u);
            func_08B82318(game, owner, record);
            record = block;
        }
        put(game, record + count * 4u + 0x14u, carry);
        put(game, record + 0x10u, count + 1u);
    }
    return record;
}

// In state 3: resets eight entries, frees the handle and moves to state 1; answers 0 on success, 0x80440004 otherwise.
GT_FUNCTION(0x08B826A0u, func_08B826A0, Word, (Game &game)) {
    Frame frame(game, 0x20u);
    if (word(game, 0x08D72E4Cu) != 3u) {
        return 0x80440004u;
    }
    for (u32 index = 0u; index < 8u; ++index) func_08B82DD4(game, index);
    const u32 handle = word(game, 0x08D740E8u);
    put(game, 0x08D72E50u, 1u);
    call_address(game, 0x08C7A9A0u, {handle, 1u});
    call_address(game, 0x08C7A9D8u, {word(game, 0x08D740D4u), 0u});
    call_address(game, 0x08C7AAA0u, {word(game, 0x08D740D4u)});
    const u32 last = word(game, 0x08D740E8u);
    put(game, 0x08D72E50u, 0u);
    put(game, 0x08D72E4Cu, 1u);
    call_address(game, 0x08C7A9C8u, {last});
    put(game, 0x08D740E8u, 0xFFFFFFFFu);
    return 0u;
}

// Stores an 8-entry record (index 0..7, 0x40 bytes each, table 0x08D73CD4) from two pointers (or one shared handle when
// flags & 0x400) and flags; answers a 0x8044000x status on failure, 0 after writing the record.
GT_FUNCTION(0x08B82764u, func_08B82764, Word, (Game &game, u32 index, u32 first, u32 second, u32 flags)) {
    Frame frame(game, 0x20u);
    if (index >= 8u) {
        return 0x80440005u;
    }
    if (second > 0x01800000u) {
        return 0x80440007u;
    }
    // The callee gets the failed range test (0) and the status prefix left in the second and third argument registers.
    if (func_08B82B28(game, index) != 0u) {
        return 0x80440009u;
    }
    const bool shared = (flags & 0x400u) != 0u;
    if (shared ? first != 0u : first == 0u) {
        return 0x80440006u;
    }
    if (shared ? second != 0u : second == 0u) {
        return 0x80440007u;
    }
    const u32 record = 0x08D73CD4u + index * 0x40u;
    put(game, record + 0x00u, shared ? 0u : first);
    put(game, record + 0x04u, shared ? 0u : second);
    put(game, record + 0x08u, 0x1000u);
    put(game, record + 0x0Cu, 0x1000u);
    put(game, record + 0x10u, 0u);
    put(game, record + 0x14u, 0u);
    put(game, record + 0x18u, flags);
    put(game, record + 0x1Cu, 0u);
    put(game, record + 0x20u, 0u);
    put(game, record + 0x24u, 0u);
    put(game, record + 0x28u, 0u);
    put(game, record + 0x2Cu, 0u);
    put16(game, record + 0x30u, 0u);
    put16(game, record + 0x32u, 0u);
    put(game, record + 0x38u, 0x70u);
    put(game, record + 0x3Cu, 0u);
    return 0u;
}

} // namespace gt::game
