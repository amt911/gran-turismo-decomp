// Structured rewrites of functions from 08B8543C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/functions/08B5.hpp"
#include "game_exception.hpp"
#include "gt/globals/08C97.hpp"
#include "gt/globals/08C9F.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Allocates a string block for a0 characters over old capacity a1: at least doubles, rounds large blocks up to whole pages,
// calls 0x08A5BC20(size, 4), stores the capacity at +4 and answers the block. Too long a request throws through 0x08B5ADDC.
GT_FUNCTION(0x08B8543Cu, func_08B8543C, Word, (Game &game, u32 requested, u32 old)) {
    const u32 limit = 0x3FFFFFFCu;
    Frame frame(game, 0x10u);
    if (limit < requested) {
        Saved saved(game, frame, {{16u, 0u}, {31u, 4u}});
        leave_through(game, frame, throw_length_error_address, 0x08B85468u, {text_08C97B8C, old, limit});
        return 0x3FFF0000u;
    }
    u32 capacity = requested;
    if (old < requested) {
        const u32 doubled = old * 2u;
        if (requested < doubled) capacity = doubled;
    }
    u32 size = capacity + 0xDu;
    const u32 padded = capacity + 0x1Du;
    if (padded >= 0x1001u && old < capacity) {
        capacity += 0x1000u - (padded & 0xFFFu);
        size = capacity + 0xDu;
        if (limit < capacity) {
            capacity = limit;
            size = 0x40000009u;
        }
    }
    const u32 block = allocate_memory(game, size, 4u);
    put(game, block + 4u, capacity);
    return block;
}

// Allocates a block for a0 characters over old length a1: at least doubles, rounds large blocks up to whole pages, calls
// 0x08B35DA0(size, old, limit) unless size is zero, stores the length at +4. Too long a request throws through 0x08B5ADDC.
GT_FUNCTION(0x08B93B20u, func_08B93B20, Word, (Game &game, u32 requested, u32 old)) {
    u32 result = 0u;
    u32 answer = 0u;
    const u32 max_length = 0x3FFFFFFCu;
    Frame frame(game, 0x10u);
    if (max_length < requested) {
        Saved saved(game, frame, {{16u, 0u}, {31u, 4u}});
        leave_through(game, frame, throw_length_error_address, 0x08B93B4Cu, {text_08C9F670, old, max_length});
        return 0x3FFF0000u;
    }
    u32 length = requested;
    if (old < requested) {
        const u32 doubled = old * 2u;
        if (requested < doubled) length = doubled;
    }
    u32 size = length + 0xDu;
    const u32 padded = length + 0x1Du;
    if (padded >= 0x1001u && old < length) {
        length += 0x1000u - (padded & 0xFFFu);
        size = length + 0xDu;
        if (max_length < length) {
            length = max_length;
            size = 0x40000009u;
        }
    }
    if (size == 0u) {
        answer = 0u; result = answer;
    } else {
        answer = (result = gt_libc_malloc(game, size));
    }
    put(game, answer + 4u, length);
    return result;
}

} // namespace gt::game
