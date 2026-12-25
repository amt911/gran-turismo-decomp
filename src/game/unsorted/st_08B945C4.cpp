// Structured rewrites of functions from 08B945C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B945C4 {

using namespace gt::game::structured;

// Allocates a 0x400-byte object (0x08B62344) with vtable 0x08CBFF58 and copies the 0x3FC bytes at `source` (a2) to
// its +4; stores it at *slot (a1) and, when an old object was there, tail-calls its vtable +4 with it.
void func_08B9C078(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    u32 old = 0u;
    u32 method = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 block = call(rt, ctx, 0x08B62344u, {0x400u});
        put(rt, block, 0x08CBFF58u);
        const u32 copy = block + 4u;
        for (u32 offset = 0u; offset < 0x3F0u; offset += 16u) {
            // Four words are read before any is written: the two ranges may overlap.
            const u32 first = word(rt, source + offset);
            const u32 second = word(rt, source + offset + 4u);
            const u32 third = word(rt, source + offset + 8u);
            const u32 fourth = word(rt, source + offset + 0xCu);
            put(rt, copy + offset, first);
            put(rt, copy + offset + 4u, second);
            put(rt, copy + offset + 8u, third);
            put(rt, copy + offset + 0xCu, fourth);
        }
        const u32 middle = word(rt, source + 0x3F4u);
        const u32 last = word(rt, source + 0x3F8u);
        const u32 head = word(rt, source + 0x3F0u);
        put(rt, copy + 0x3F4u, middle);
        put(rt, copy + 0x3F8u, last);
        put(rt, copy + 0x3F0u, head);
        old = word(rt, slot);
        put(rt, slot, block);
        if (old == 0u) {
            give(ctx, last);
            return;
        }
        const u32 table = word(rt, old);
        give(ctx, table);
        method = word(rt, table + 4u);
    }
    tail_call(ctx, method, {old});
}

// Loop test of a byte fill of [a0, a1): while not at the end, loads the word at a2 into v0 and goes on at 0x08BB88F4,
// which stores it; when at the end v0 is left alone.
void func_08BB88FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 begin = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    if (begin != end) {
        give(ctx, word(rt, source));
        tail_call(ctx, 0x08BB88F4u, {begin, end, source});
    }
}

} // namespace st_08B945C4
} // namespace gt::game

GT_DECOMP(0x08B9C078u, gt::game::st_08B945C4::func_08B9C078, gt::ReturnKind::Word);
GT_DECOMP(0x08BB88FCu, gt::game::st_08B945C4::func_08BB88FC, gt::ReturnKind::Word);
