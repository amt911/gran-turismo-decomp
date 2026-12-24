// Structured rewrites of functions from 08B83B00 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B83B00 {

using namespace gt::game::structured;

// Fills `count` bytes at `destination` with the byte `value` (nothing when count is 0); v0 is not touched.
void func_08B83B00(Runtime &rt, AllegrexContext &ctx) {
    u32 destination = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    u32 done = 0u;
    if (count != 0u) {
        do {
            ++done;
            put8(rt, destination, value);
            destination += 1u;
        } while (done < count);
    }
}

// Copies count (a1) 8-byte pairs from source (a2), always the same one, to destination (a0) onwards; a null destination
// slot is skipped. v0/v1 are left with the last pair copied, untouched when none was.
void func_08B92B90(Runtime &rt, AllegrexContext &ctx) {
    u32 destination = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    u32 copied = 0u;
    if (count != 0u) {
        do {
            ++copied;
            if (destination != 0u) {
                const u32 low = word(rt, source);
                const u32 high = word(rt, source + 4u);
                put(rt, destination, low);
                put(rt, destination + 4u, high);
                give_pair(ctx, low, high);
            }
            destination += 8u;
        } while (count != copied);
    }
}

// Copies count (a1) 8-byte pairs from source (a2), always the same one, to destination (a0) onwards; a null destination
// slot is skipped. v0/v1 are left with the last pair copied, untouched when none was.
void func_08B92BF8(Runtime &rt, AllegrexContext &ctx) {
    u32 destination = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    u32 copied = 0u;
    if (count != 0u) {
        do {
            ++copied;
            if (destination != 0u) {
                const u32 low = word(rt, source);
                const u32 high = word(rt, source + 4u);
                put(rt, destination, low);
                put(rt, destination + 4u, high);
                give_pair(ctx, low, high);
            }
            destination += 8u;
        } while (count != copied);
    }
}

} // namespace st_08B83B00
} // namespace gt::game

GT_DECOMP(0x08B83B00u, gt::game::st_08B83B00::func_08B83B00, gt::ReturnKind::Word);
GT_DECOMP(0x08B92B90u, gt::game::st_08B83B00::func_08B92B90, gt::ReturnKind::Word);
GT_DECOMP(0x08B92BF8u, gt::game::st_08B83B00::func_08B92BF8, gt::ReturnKind::Word);
