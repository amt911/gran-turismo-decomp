// Structured rewrites of functions from 08B18534 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B18534 {

using namespace gt::game::structured;

namespace {

// Copies `count` words (rounded up to a pair of words, 16 bytes at a time) from `source` to `destination`.
static void copy_words_r411(Runtime &rt, u32 destination, u32 source, u32 count) {
    u32 offset = 0u;
    while (offset < count) {
        put(rt, destination + offset * 4u, word(rt, source + offset * 4u));
        put(rt, destination + offset * 4u + 4u, word(rt, source + offset * 4u + 4u));
        offset += 2u;
    }
}

} // namespace

// Reads the console's MAC address into the 6-byte buffer `out` (a1) when `length` (a2) is at least 6: calls
// sceWlanGetEtherAddr (0x08C7B1F0) into a stack buffer and copies the six bytes on success. Returns 1 on success, 0 otherwise.
void func_08B31C14(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 1);
    const u32 length = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    u32 result = 0u;
    if (length >= 6u) {
        if (call(rt, ctx, 0x08C7B1F0u, {frame.at(0u)}) == 0u) {
            put_unaligned(rt, out, unaligned_word(rt, frame.at(0u)));
            put8(rt, out + 4u, u8_at(rt, frame.at(4u)));
            put8(rt, out + 5u, u8_at(rt, frame.at(5u)));
            result = 1u;
        }
    }
    give(ctx, result);
}

} // namespace st_08B18534
} // namespace gt::game

GT_DECOMP(0x08B31C14u, gt::game::st_08B18534::func_08B31C14, gt::ReturnKind::Word);
