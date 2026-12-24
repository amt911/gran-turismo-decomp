// Structured rewrites of functions from 08B931BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B931BC {

using namespace gt::game::structured;

namespace {

// Takes one off the count at object + offset; when it drops below zero the object goes to 0x08B64654. v0 is the new count.
static void drop_reference_875(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset) {
    const u32 count = word(rt, object + offset) - 1u;
    put(rt, object + offset, count);
    give(ctx, count);
    if (count == 0xFFFFFFFFu) tail_call(ctx, 0x08B64654u, {object});
}

} // namespace

// Runs 0x0886A804 on the object (second argument) and hands it to 0x08B64654; does nothing for a null object.
void func_08B939A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x0886A804u, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Copies the words (floats) of [first, last) to `to`, skipping the store while `to` is null. Returns the end of the destination.
void func_08B9A594(Runtime &rt, AllegrexContext &ctx) {
    const u32 last = argument(ctx, 1);
    u32 to = argument(ctx, 2);
    for (u32 from = argument(ctx, 0); from != last; from += 4u) {
        if (to != 0u) put(rt, to, word(rt, from));
        to += 4u;
    }
    give(ctx, to);
}

// Destructor: sets the class table, destroys the member at +4 through 0x0887C8E8, sets the base table and passes itself to 0x08B64654.
void func_08B9AE20(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object, 0x08CBFF08u);
        call(rt, ctx, 0x0887C8E8u, {object + 4u});
        put(rt, object, 0x08CD7118u);
        give(ctx, 0x08CD7118u);
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Drops a reference of the object (second argument) counted at +0x3FC; the last one sends it to 0x08B64654.
void func_08B9B03C(Runtime &rt, AllegrexContext &ctx) {
    drop_reference_875(rt, ctx, argument(ctx, 1), 0x3FCu);
}

// Drops a reference of the object (second argument) counted at +0x10; the last one sends it to 0x08B64654.
void func_08B9B1FC(Runtime &rt, AllegrexContext &ctx) {
    drop_reference_875(rt, ctx, argument(ctx, 1), 0x10u);
}

// Drops a reference of the object (second argument) counted at +0x3EC; the last one sends it to 0x08B64654.
void func_08B9B270(Runtime &rt, AllegrexContext &ctx) {
    drop_reference_875(rt, ctx, argument(ctx, 1), 0x3ECu);
}

// Drops a reference of the object (second argument) counted at +0x10; the last one sends it to 0x08B64654.
void func_08B9B2F8(Runtime &rt, AllegrexContext &ctx) {
    drop_reference_875(rt, ctx, argument(ctx, 1), 0x10u);
}

// Drops a reference of the object (second argument) counted at +0x74; the last one sends it to 0x08B64654.
void func_08B9B354(Runtime &rt, AllegrexContext &ctx) {
    drop_reference_875(rt, ctx, argument(ctx, 1), 0x74u);
}

// Drops a reference of the object (second argument) counted at +0x1C; the last one sends it to 0x08B64654.
void func_08B9B3E4(Runtime &rt, AllegrexContext &ctx) {
    drop_reference_875(rt, ctx, argument(ctx, 1), 0x1Cu);
}

// Drops a reference of the object (second argument) counted at +0x1C; the last one sends it to 0x08B64654.
void func_08B9B458(Runtime &rt, AllegrexContext &ctx) {
    drop_reference_875(rt, ctx, argument(ctx, 1), 0x1Cu);
}

// Drops a reference of the object (second argument) counted at +0x4; the last one sends it to 0x08B64654.
void func_08B9B4CC(Runtime &rt, AllegrexContext &ctx) {
    drop_reference_875(rt, ctx, argument(ctx, 1), 0x4u);
}

} // namespace st_08B931BC
} // namespace gt::game

GT_DECOMP(0x08B939A8u, gt::game::st_08B931BC::func_08B939A8, gt::ReturnKind::Word);
GT_DECOMP(0x08B9A594u, gt::game::st_08B931BC::func_08B9A594, gt::ReturnKind::Word);
GT_DECOMP(0x08B9AE20u, gt::game::st_08B931BC::func_08B9AE20, gt::ReturnKind::Word);
GT_DECOMP(0x08B9B03Cu, gt::game::st_08B931BC::func_08B9B03C, gt::ReturnKind::Word);
GT_DECOMP(0x08B9B1FCu, gt::game::st_08B931BC::func_08B9B1FC, gt::ReturnKind::Word);
GT_DECOMP(0x08B9B270u, gt::game::st_08B931BC::func_08B9B270, gt::ReturnKind::Word);
GT_DECOMP(0x08B9B2F8u, gt::game::st_08B931BC::func_08B9B2F8, gt::ReturnKind::Word);
GT_DECOMP(0x08B9B354u, gt::game::st_08B931BC::func_08B9B354, gt::ReturnKind::Word);
GT_DECOMP(0x08B9B3E4u, gt::game::st_08B931BC::func_08B9B3E4, gt::ReturnKind::Word);
GT_DECOMP(0x08B9B458u, gt::game::st_08B931BC::func_08B9B458, gt::ReturnKind::Word);
GT_DECOMP(0x08B9B4CCu, gt::game::st_08B931BC::func_08B9B4CC, gt::ReturnKind::Word);
