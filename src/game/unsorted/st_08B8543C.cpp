// Structured rewrites of functions from 08B8543C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B8543C {

using namespace gt::game::structured;

// Allocates a string block for a0 characters over old capacity a1: at least doubles, rounds large blocks up to whole pages,
// calls 0x08A5BC20(size, 4), stores the capacity at +4 and answers the block. 0x08B5ADDC(message, a1, limit) is the length error.
void func_08B8543C(Runtime &rt, AllegrexContext &ctx) {
    const u32 requested = argument(ctx, 0);
    u32 needed = requested;
    u32 old = argument(ctx, 1);
    const u32 limit = 0x3FFFFFFCu;
    GuestFrame frame(ctx, 0x10u);
    if (limit < requested) {
        // The error call does not return in the game. If it did, the original would go on with the a0 and a1 it leaves;
        // only a1 comes back from a call here.
        old = call_full(rt, ctx, 0x08B5ADDCu, {0x08C97B8Cu, old, limit}).a1;
        needed = argument(ctx, 0);
    }
    u32 capacity = requested;
    if (old < needed) {
        const u32 doubled = old * 2u;
        if (needed < doubled) capacity = doubled;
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
    const u32 block = call(rt, ctx, 0x08A5BC20u, {size, 4u, limit});
    put(rt, block + 4u, capacity);
}

// Allocates a block for a0 characters over old length a1: at least doubles, rounds large blocks up to whole pages, calls
// 0x08B35DA0(size) unless size is zero, stores the length at +4. 0x08B5ADDC(message, a1, limit) is the length error.
void func_08B93B20(Runtime &rt, AllegrexContext &ctx) {
    const u32 requested = argument(ctx, 0);
    u32 needed = requested;
    u32 old = argument(ctx, 1);
    const u32 max_length = 0x3FFFFFFCu;
    GuestFrame frame(ctx, 0x10u);
    if (max_length < requested) {
        // The error call does not return in the game. If it did, the original would go on with the a0 and a1 it leaves;
        // only a1 comes back from a call here.
        old = call_full(rt, ctx, 0x08B5ADDCu, {0x08C9F670u, old, max_length}).a1;
        needed = argument(ctx, 0);
    }
    u32 length = requested;
    if (old < needed) {
        const u32 doubled = old * 2u;
        if (needed < doubled) length = doubled;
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
    u32 block = 0u;
    give(ctx, 0u);
    if (size != 0u) block = call(rt, ctx, 0x08B35DA0u, {size, old, max_length});
    put(rt, block + 4u, length);
}

} // namespace st_08B8543C
} // namespace gt::game

GT_DECOMP(0x08B8543Cu, gt::game::st_08B8543C::func_08B8543C, gt::ReturnKind::Word);
GT_DECOMP(0x08B93B20u, gt::game::st_08B8543C::func_08B93B20, gt::ReturnKind::Word);
