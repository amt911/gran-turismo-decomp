// Structured rewrites of functions from 088B859C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088B859C {

using namespace gt::game::structured;

// One-shot guard: a0 must be 1 (else returns 1) and a1 must be 0xFFFF (else returns 0xFFFF); advances the 64-bit
// counter at 0x08D75F48/0x08D75F4C and on (1, 0) sets up and releases the block at 0x08D75F5C then calls 0x08B77B1C.
// Always advances 0x08D75F88/0x08D75F8C; on (1, 0) tail-calls 0x08BB1F48, otherwise returns 1.
void func_088BA30C(Runtime &rt, AllegrexContext &ctx) {
    const u32 command = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (command != 1u) {
        give(ctx, 1u);
        return;
    }
    if (value != 0xFFFFu) {
        give(ctx, 0xFFFFu);
        return;
    }
    const u32 low = word(rt, 0x08D75F48u), high = word(rt, 0x08D75F4Cu);
    const u32 next_low = low + 1u;
    const u32 next_high = (next_low < low ? 1u : 0u) + high;
    put(rt, 0x08D75F48u, next_low);
    put(rt, 0x08D75F4Cu, next_high);
    give(ctx, 1u);
    if (next_low == 1u && next_high == 0u) {
        const u32 guard = 0x08D75F50u;
        if (s8_at(rt, guard) == 0 && call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
            const u32 block = 0x08D75F5Cu;
            const u32 table = 0x08D75F68u;
            put(rt, block + 0x18u, 0x1001u);
            put(rt, block + 0xCu, table);
            put(rt, block + 0x10u, 0u);
            put(rt, block + 0x4u, 0u);
            put(rt, block + 0x8u, 0u);
            put(rt, block + 0x14u, table);
            put(rt, block + 0x1Cu, 0u);
            put(rt, block + 0x20u, 0u);
            put(rt, block + 0x24u, 0u);
            put(rt, block, 0u);
            call(rt, ctx, 0x08B64494u, {guard});
            call(rt, ctx, 0x08B77B1Cu, {0x088B8234u});
        }
    }
    const u32 low_again = word(rt, 0x08D75F88u), high_again = word(rt, 0x08D75F8Cu);
    const u32 next_low_again = low_again + 1u;
    const u32 next_high_again = (next_low_again < low_again ? 1u : 0u) + high_again;
    put(rt, 0x08D75F88u, next_low_again);
    put(rt, 0x08D75F8Cu, next_high_again);
    give(ctx, 1u);
    if (next_low_again == 1u && next_high_again == 0u) tail_call(ctx, 0x08BB1F48u, {});
}

} // namespace st_088B859C
} // namespace gt::game

GT_DECOMP(0x088BA30Cu, gt::game::st_088B859C::func_088BA30C, gt::ReturnKind::Word);
