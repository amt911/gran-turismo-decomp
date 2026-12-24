// Structured rewrites of functions from 08B3141C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B3141C {

using namespace gt::game::structured;

// Calls 0x08C7A930(0x08CB549C, 1, a0, 0) and returns its result clamped to at least 0.
void func_08B318E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 result = call(rt, ctx, 0x08C7A930u, {0x08CB549Cu, 1u, value, 0u});
    give(ctx, signed_of(result) < 0 ? 0u : result);
}

// Walks the list that 0x08C7AEF8 returns for the record at a0 (whose word +4 must be 2) and copies up to a2 entries of
// 0x14 bytes into the output at a1: word +4 to +0, words +8..+0xF to +4, and the six bytes at +0x10 to +0xC. Returns
// -1 when the record is not of type 2, 0 for an empty or failed list, else the number of entries copied.
void func_08B31FAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    GuestFrame frame(ctx, 0x1F0u);
    u32 written = 0xFFFFFFFFu;
    if (word(rt, record + 4u) == 2u) {
        put(rt, frame.at(0u), 0u);
        const s32 status = signed_of(call(rt, ctx, 0x08C7AEF8u, {frame.at(0u), 0u}));
        if (status >= 0) {
            if (word(rt, frame.at(0u)) == 0u) {
                written = 0u;
            } else {
                const s32 second_status = signed_of(call(rt, ctx, 0x08C7AEF8u, {frame.at(0u), frame.at(4u)}));
                u32 node = word(rt, frame.at(0u));
                if (second_status >= 0 && node != 0u) {
                    u32 dest = out;
                    u32 copied = 0u;
                    for (;;) {
                        put(rt, dest, word(rt, node + 4u));
                        call(rt, ctx, 0x08B7C830u, {dest + 4u, node + 8u, 8u});
                        put(rt, dest + 0xCu, unaligned_word(rt, node + 0x10u));
                        put8(rt, dest + 0x10u, u8_at(rt, node + 0x14u));
                        put8(rt, dest + 0x11u, u8_at(rt, node + 0x15u));
                        ++copied;
                        dest += 0x14u;
                        if (copied == count) break;
                        node = word(rt, node);
                        if (node == 0u) break;
                    }
                    written = copied;
                } else {
                    written = 0u;
                }
            }
        }
    }
    give(ctx, written);
}

// Swaps the shared-pointer handle at `slot` with the held handle at `held_at`: releases the old held handle, takes the
// new one over and retains it, then releases the temporary handle at `slot`.
static void swap_handle_r182(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 held_at) {
    release_block(rt, ctx, word(rt, held_at));
    const u32 next = word(rt, slot);
    if (next != 0u) {
        put(rt, held_at, next);
        count_up(rt, ctx, next + 4u);
    }
    release_block(rt, ctx, slot);
}

} // namespace st_08B3141C
} // namespace gt::game

GT_DECOMP(0x08B318E4u, gt::game::st_08B3141C::func_08B318E4, gt::ReturnKind::Word);
GT_DECOMP(0x08B31FACu, gt::game::st_08B3141C::func_08B31FAC, gt::ReturnKind::Word);
