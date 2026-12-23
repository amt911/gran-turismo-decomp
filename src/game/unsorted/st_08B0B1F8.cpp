// Structured rewrites of functions from 08B0B1F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B0B1F8 {

using namespace gt::game::structured;

// If table (arg 0) starts with the byte-swapped magic 0x33627067, takes the byte-swapped size at table+4 from arg 1, stores the rest there
// swapped and, when it is not zero, calls 0x08B0B1D8 on each 16-byte entry from table+0x20, as many as the swapped count at table+0xC.
void func_08B0B1F8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 table = argument(ctx, 0);
    const u32 available = argument(ctx, 1);
    constexpr u32 magic = 0x33627067u;
    if (__builtin_bswap32(word(rt, table)) != magic) {
        give(ctx, magic);
        return;
    }
    const u32 size = __builtin_bswap32(word(rt, table + 4u));
    const u32 remaining = available - size;
    put(rt, table + 4u, __builtin_bswap32(remaining));
    if (remaining == 0u) {
        give(ctx, size);
        return;
    }
    u32 entry = table + 0x20u;
    for (s32 index = 0; index < signed_of(__builtin_bswap32(word(rt, table + 0xCu))); ++index) {
        give(ctx, 1u);  // the successful index test, still there when the callee starts
        call(rt, ctx, 0x08B0B1D8u, {entry, remaining});
        entry += 0x10u;
    }
    give(ctx, 0u);
}

// Initialises self (arg 0) with vtable 0x08CD7B98 and links its node at self+4 at the head of the list at 0x08D7734C.
void func_08B0D800(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    put(rt, self, 0x08CD7B98u);
    const u32 next = word(rt, 0x08D7734Cu);
    put(rt, self + 8u, self);
    put(rt, self + 4u, next);
    put(rt, 0x08D7734Cu, self + 4u);
    give(ctx, next);
}

// Sets up the fields of the object at self (arg 0): +0x54, +0x6C, +0x74, +0x78 and +0x70.
void func_08B0DBCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    put(rt, self + 0x54u, self + 0xF8u);
    put(rt, self + 0x6Cu, 0x08B1094Cu);
    put(rt, self + 0x74u, 0x08B10590u);
    put(rt, self + 0x78u, 0u);
    put(rt, self + 0x70u, 0u);
    give(ctx, 0x08B1094Cu);
}

} // namespace st_08B0B1F8
} // namespace gt::game

GT_DECOMP(0x08B0B1F8u, gt::game::st_08B0B1F8::func_08B0B1F8, gt::ReturnKind::Word);
GT_DECOMP(0x08B0D800u, gt::game::st_08B0B1F8::func_08B0D800, gt::ReturnKind::Word);
GT_DECOMP(0x08B0DBCCu, gt::game::st_08B0B1F8::func_08B0DBCC, gt::ReturnKind::Word);
