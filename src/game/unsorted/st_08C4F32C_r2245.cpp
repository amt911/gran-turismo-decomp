// Structured rewrites of functions from 08C4F32C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C4F32C_r2245 {

using namespace gt::game::structured;

// reserve(vector {begin, end, capacity end}, wanted) for 16-byte elements: moves them to new storage when the capacity
// is below `wanted`; more than 0x0FFFFFFF elements raises the length error 0x08B5ADDC. Returns 0 when nothing changed,
// else the new end pointer.
void func_08C4F32C(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    u32 wanted = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if (0x0FFFFFFFu < wanted) {
        call_full(rt, ctx, 0x08B5ADDCu, {0x08CB538Cu});
        wanted = argument(ctx, 1);  // the original goes on with a1 as the callee left it
    }
    const u32 capacity_end = word(rt, vector + 8u);
    const u32 begin = word(rt, vector);
    const u32 capacity = static_cast<u32>(signed_of(capacity_end - begin) >> 4);
    if (!(capacity < wanted)) {
        give(ctx, 0u);
        return;
    }
    const u32 end = word(rt, vector + 4u);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 4);
    u32 storage = 0u;
    u32 bytes = 0u;
    if (wanted != 0u) {
        bytes = wanted * 16u;
        storage = call(rt, ctx, 0x08B35DA0u, {bytes});
    }
    call(rt, ctx, 0x08C4F268u, {begin, end, storage, frame.at(0u)});
    const u32 old_begin = word(rt, vector);
    const u32 old_end = word(rt, vector + 4u);
    call(rt, ctx, 0x08C4F218u, {old_begin, old_end, frame.at(1u)});
    const u32 old_storage = word(rt, vector);
    if (old_storage != 0u) {
        give(ctx, size * 16u);
        call(rt, ctx, 0x08B35254u, {old_storage});
    }
    const u32 new_end = storage + size * 16u;
    put(rt, vector + 8u, storage + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, storage);
    give(ctx, new_end);
}

} // namespace st_08C4F32C_r2245
} // namespace gt::game

GT_DECOMP(0x08C4F32Cu, gt::game::st_08C4F32C_r2245::func_08C4F32C, gt::ReturnKind::Word);
