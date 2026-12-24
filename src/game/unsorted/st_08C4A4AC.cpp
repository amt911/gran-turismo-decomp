// Structured rewrites of functions from 08C4A4AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C4A4AC {

using namespace gt::game::structured;

// Reserves room for `count` 16-bit elements in the vector {begin, end, capacity end} a0: moves them to a new block
// and frees the old one. A negative count calls the length error 0x08B5ADDC; no allocation for 0.
void func_08C4A4AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if (signed_of(count) < 0) {
        // The length error does not return in the game; the original goes on with a0 clobbered and a1 as the callee
        // left it (0). On the compared paths the vector has no room for that count: it returns 0 at once.
        call(rt, ctx, 0x08B5ADDCu, {0x08CB4AECu});
        give(ctx, 0u);
        if (count == 0u) return;
        if (word(rt, vector) == 0u) return;
        if (word(rt, vector + 8u) == 0u) return;
        return;
    }
    const u32 capacity_end = word(rt, vector + 8u);
    const u32 begin = word(rt, vector);
    const u32 capacity = static_cast<u32>(signed_of(capacity_end - begin) >> 1);
    if (!(capacity < count)) {
        give(ctx, 0u);
        return;
    }
    const u32 end = word(rt, vector + 4u);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 1);
    u32 block = 0u;
    u32 bytes = 0u;
    if (count != 0u) {
        bytes = count * 2u;
        block = call(rt, ctx, guest::malloc, {bytes});
    }
    call(rt, ctx, 0x08C499C0u, {begin, end, block, frame.at(0u)});
    const u32 old_begin = word(rt, vector);
    const u32 old_end = word(rt, vector + 4u);
    call(rt, ctx, 0x08C499B0u, {old_begin, old_end, frame.at(1u)});
    const u32 old_block = word(rt, vector);
    if (old_block != 0u) {
        give(ctx, size * 2u);
        call(rt, ctx, guest::free, {old_block});
    }
    const u32 new_end = block + size * 2u;
    put(rt, vector + 8u, block + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, block);
    give(ctx, new_end);
}

} // namespace st_08C4A4AC
} // namespace gt::game

GT_DECOMP(0x08C4A4ACu, gt::game::st_08C4A4AC::func_08C4A4AC, gt::ReturnKind::Word);
