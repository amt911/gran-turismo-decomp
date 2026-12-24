// Structured rewrites of functions from 08C219C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C219C4_r3039 {

using namespace gt::game::structured;

// Reserves room for `count` 4-byte elements (a1) in the vector {begin, end, capacity end} at a0; more than 0x3FFFFFFF raises an
// error. When it has to grow, it moves the elements to a new block, frees the old one and returns the new end; else 0.
void func_08C219C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    u32 count = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    u32 tested = vector;
    if (0x3FFFFFFFu < count) {
        // The capacity test reads a0 and a1 as the error call leaves them.
        count = call_full(rt, ctx, 0x08B5ADDCu, {0x08CB02C0u}).a1;
        tested = 0x08CB02C0u;
    }
    const u32 begin = word(rt, tested);
    const u32 capacity = static_cast<u32>(signed_of(word(rt, tested + 8u) - begin) >> 2);
    if (capacity >= count) {
        give(ctx, 0u);
        return;
    }
    const u32 end = word(rt, tested + 4u);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
    const u32 bytes = count * 4u;
    const u32 fresh = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    call(rt, ctx, 0x08B856F4u, {begin, end, fresh, frame.at(0x0u)});
    call(rt, ctx, 0x08B856B0u, {word(rt, vector), word(rt, vector + 4u), frame.at(0x1u)});
    const u32 old = word(rt, vector);
    const s32 old_capacity = signed_of(word(rt, vector + 8u) - old) >> 2;
    if (old != 0u) call(rt, ctx, 0x08A5BC54u, {old, static_cast<u32>(old_capacity) * 4u, 4u});
    const u32 new_end = fresh + size * 4u;
    put(rt, vector + 8u, fresh + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, fresh);
    give(ctx, new_end);
}

} // namespace st_08C219C4_r3039
} // namespace gt::game

GT_DECOMP(0x08C219C4u, gt::game::st_08C219C4_r3039::func_08C219C4, gt::ReturnKind::Word);
