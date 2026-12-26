// Structured rewrites of functions from 088B859C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088B.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// One-shot guard: a0 must be 1 (else returns 1) and a1 must be 0xFFFF (else returns 0xFFFF); advances the 64-bit
// counter at 0x08D75F48/0x08D75F4C and on (1, 0) sets up and releases the block at 0x08D75F5C then calls 0x08B77B1C.
// Always advances 0x08D75F88/0x08D75F8C; on (1, 0) tail-calls 0x08BB1F48, otherwise returns 1.
GT_FUNCTION(0x088BA30Cu, func_088BA30C, Word, (Game &game, u32 command, u32 value)) {
    Frame frame(game, 0x10u);
    if (command != 1u) {
        return 1u;
    }
    if (value != 0xFFFFu) {
        return 0xFFFFu;
    }
    const u32 low = word(game, 0x08D75F48u), high = word(game, 0x08D75F4Cu);
    const u32 next_low = low + 1u;
    const u32 next_high = (next_low < low ? 1u : 0u) + high;
    put(game, 0x08D75F48u, next_low);
    put(game, 0x08D75F4Cu, next_high);
    if (next_low == 1u && next_high == 0u) {
        const u32 guard = 0x08D75F50u;
        if (s8_at(game, guard) == 0 && static_cast<u32>(func_08B6441C(game, guard)) != 0u) {
            const u32 block = 0x08D75F5Cu;
            const u32 table = 0x08D75F68u;
            put(game, block + 0x18u, 0x1001u);
            put(game, block + 0xCu, table);
            put(game, block + 0x10u, 0u);
            put(game, block + 0x4u, 0u);
            put(game, block + 0x8u, 0u);
            put(game, block + 0x14u, table);
            put(game, block + 0x1Cu, 0u);
            put(game, block + 0x20u, 0u);
            put(game, block + 0x24u, 0u);
            put(game, block, 0u);
            func_08B64494(game, guard);
            func_08B77B1C(game, 0x088B8234u);
        }
    }
    const u32 low_again = word(game, 0x08D75F88u), high_again = word(game, 0x08D75F8Cu);
    const u32 next_low_again = low_again + 1u;
    const u32 next_high_again = (next_low_again < low_again ? 1u : 0u) + high_again;
    put(game, 0x08D75F88u, next_low_again);
    put(game, 0x08D75F8Cu, next_high_again);
    if (next_low_again == 1u && next_high_again == 0u) { frame.close(); return func_08BB1F48(game); }
    return 1u;
}

} // namespace gt::game
