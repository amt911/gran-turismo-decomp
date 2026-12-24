// Structured rewrites of functions from 08C4F32C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C4F32C_r3038 {

using namespace gt::game::structured;

// Reserves room for `wanted` 16-byte elements (argument 1) in the vector {begin, end, capacity end} (argument 0).
// More than 0x0FFFFFFF raises the length error; a grown vector returns its new end, one that is big enough returns 0.
void func_08C4F32C(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 wanted = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if (0x0FFFFFFFu < wanted) call(rt, ctx, 0x08B5ADDCu, {0x08CB538Cu});  // length error: throws
    const u32 capacity_end = word(rt, vector + 8u);
    const u32 begin = word(rt, vector);
    if (static_cast<u32>(signed_of(capacity_end - begin) >> 4) >= wanted) {
        give(ctx, 0u);
        return;
    }
    const u32 end = word(rt, vector + 4u);
    const s32 size = signed_of(end - begin) >> 4;
    u32 storage = 0u;
    u32 bytes = 0u;
    give(ctx, 1u);
    if (wanted != 0u) {
        bytes = wanted * 16u;
        storage = call(rt, ctx, guest::malloc, {bytes});
        give(ctx, storage);
    }
    call(rt, ctx, 0x08C4F268u, {begin, end, storage, frame.at(0u)});
    call(rt, ctx, 0x08C4F218u, {word(rt, vector), word(rt, vector + 4u), frame.at(1u)});
    const u32 old_storage = word(rt, vector);
    const u32 used = static_cast<u32>(size) * 16u;
    if (old_storage != 0u) {
        give(ctx, used);
        call(rt, ctx, guest::free, {old_storage});
    }
    put(rt, vector + 8u, storage + bytes);
    put(rt, vector + 4u, storage + used);
    put(rt, vector, storage);
    give(ctx, storage + used);
}

} // namespace st_08C4F32C_r3038
} // namespace gt::game

GT_DECOMP(0x08C4F32Cu, gt::game::st_08C4F32C_r3038::func_08C4F32C, gt::ReturnKind::Word);
