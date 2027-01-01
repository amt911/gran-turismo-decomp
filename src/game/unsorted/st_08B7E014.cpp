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
    const u32 count = record->count;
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
        if (!(static_cast<s32>(count) < static_cast<s32>(record->capacity))) {
            const Ptr<Object_08B81378_1> block = allocate_block_of_class(game, owner, record->f4 + 1u);
            gt_libc_memcpy(game, address_of(block->buffer), address_of(record->buffer.buffer[0u]), record->count * 4u + 8u);
            free_block_2(game, owner, pointer_cast<Object_08B82318_1>(record));
            record = block;
        }
        record->f14[count] = carry;
        record->count = count + 1u;
    }
    return record;
}

} // namespace gt::game
