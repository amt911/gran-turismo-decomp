// Structured rewrites of functions from 08B08D30 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B08D30 {

using namespace gt::game::structured;

// If `flag` (a1) is set, tail-calls 0x08B08B60 with the word at *`object` (a0) as its argument.
void func_08B08D30(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 flag = argument(ctx, 1);
    if (flag == 0u) return;
    tail_call(ctx, 0x08B08B60u, {word(rt, object)});
}

// Maps the mode in a1: 0x10 gives 4, 0x100 gives 5, others 1, returned in both v0 and v1.
void func_08B093A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 1);
    u32 kind = 1u;
    if (mode == 0x10u) kind = 4u;
    else if (mode == 0x100u) kind = 5u;
    give_pair(ctx, kind, kind);
}

// Calls 0x08B3453C on the string at 0x08D473E8 and returns the low byte of its result.
void func_08B0976C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    give(ctx, call(rt, ctx, 0x08B3453Cu, {0x08D473E8u}) & 0xFFu);
}

// Returns slot `index` (a1) at +0xC4 of the object at *a0 when index < 4, otherwise 1.
void func_08B099A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    if (index >= 4u) {
        give(ctx, 1u);
        return;
    }
    give(ctx, word(rt, word(rt, object) + index * 4u + 0xC4u));
}

// Locks the heap mutex 0x08D473C0, clears the byte at +0x28 of the sub-object at +0xD4 when its +0x29 byte is set,
// and tail-calls guest::heap_unlock with the same mutex.
void func_08B09A7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        Saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        call(rt, ctx, guest::heap_lock, {0x08D473C0u});
        const u32 sub = word(rt, object) + 0xD4u;
        if (u8_at(rt, sub + 0x29u) != 0u) {
            if (u8_at(rt, sub + 0x28u) != 0u) put8(rt, sub + 0x28u, 0u);
        }
    }
    tail_call(ctx, guest::heap_unlock, {0x08D473C0u});
}

} // namespace st_08B08D30
} // namespace gt::game

GT_DECOMP(0x08B08D30u, gt::game::st_08B08D30::func_08B08D30, gt::ReturnKind::Word);
GT_DECOMP(0x08B093A4u, gt::game::st_08B08D30::func_08B093A4, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08B0976Cu, gt::game::st_08B08D30::func_08B0976C, gt::ReturnKind::Word);
GT_DECOMP(0x08B099A4u, gt::game::st_08B08D30::func_08B099A4, gt::ReturnKind::Word);
GT_DECOMP(0x08B09A7Cu, gt::game::st_08B08D30::func_08B09A7C, gt::ReturnKind::Word);
