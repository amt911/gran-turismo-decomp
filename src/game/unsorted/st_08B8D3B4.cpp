// Structured rewrites of functions from 08B8D3B4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B8D3B4 {

using namespace gt::game::structured;

// Null-checked destructor-style thunk: if object (a1) is non-null, calls 0x08931C38(object) in a 0x10 frame, then
// tail-calls 0x08B64654(object); returns untouched v0 when null.
void func_08B8D3B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08931C38u, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Null-checked destructor-style thunk: if object (a1) is non-null, calls 0x088D435C(object) in a 0x10 frame, then
// tail-calls 0x08B64654(object); returns untouched v0 when null.
void func_08B8DB00(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x088D435Cu, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Null-checked destructor-style thunk: if object (a1) is non-null, calls 0x08893CC0(object) in a 0x10 frame, then
// tail-calls 0x08B64654(object); returns untouched v0 when null.
void func_08B8DBFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08893CC0u, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Null-checked destructor-style thunk: if object (a1) is non-null, calls 0x08894028(object) in a 0x10 frame, then
// tail-calls 0x08B64654(object); returns untouched v0 when null.
void func_08B8DCF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08894028u, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Null-checked destructor-style thunk: if object (a1) is non-null, calls 0x088D5CF0(object) in a 0x10 frame, then
// tail-calls 0x08B64654(object); returns untouched v0 when null.
void func_08B8DDF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x088D5CF0u, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Null-checked destructor-style thunk: if object (a1) is non-null, calls 0x088978B4(object) in a 0x10 frame, then
// tail-calls 0x08B64654(object); returns untouched v0 when null.
void func_08B8DEF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x088978B4u, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Stores vtable 0x08CBEDF8 at [self], calls the virtual at slot +4 of the child at self+0x38 when non-null, then
// stores 0x08CB7440 at [self] and tail-calls 0x08A7D4E4(self).
void func_08B8E080(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 child = word(rt, self + 0x38u);
        put(rt, self, 0x08CBEDF8u);
        give(ctx, 0x08CBEDF8u);
        if (child != 0u) call_virtual(rt, ctx, child, 4u, {child});
        put(rt, self, 0x08CB7440u);
        give(ctx, 0x08CB7440u);
    }
    tail_call(ctx, 0x08A7D4E4u, {self});
}

// Null-checked destructor-style thunk: if object (a1) is non-null, calls 0x088A7548(object) in a 0x10 frame, then
// tail-calls 0x08B64654(object); returns untouched v0 when null.
void func_08B8E160(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x088A7548u, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Null-checked destructor-style thunk: if object (a1) is non-null, calls 0x088A5160(object) in a 0x10 frame, then
// tail-calls 0x08B64654(object); returns untouched v0 when null.
void func_08B8E25C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x088A5160u, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Null-checked destructor-style thunk: if object (a1) is non-null, calls 0x0890AFC0(object) in a 0x10 frame, then
// tail-calls 0x08B64654(object); returns untouched v0 when null.
void func_08B8E67C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x0890AFC0u, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

} // namespace st_08B8D3B4
} // namespace gt::game

GT_DECOMP(0x08B8D3B4u, gt::game::st_08B8D3B4::func_08B8D3B4, gt::ReturnKind::Word);
GT_DECOMP(0x08B8DB00u, gt::game::st_08B8D3B4::func_08B8DB00, gt::ReturnKind::Word);
GT_DECOMP(0x08B8DBFCu, gt::game::st_08B8D3B4::func_08B8DBFC, gt::ReturnKind::Word);
GT_DECOMP(0x08B8DCF8u, gt::game::st_08B8D3B4::func_08B8DCF8, gt::ReturnKind::Word);
GT_DECOMP(0x08B8DDF4u, gt::game::st_08B8D3B4::func_08B8DDF4, gt::ReturnKind::Word);
GT_DECOMP(0x08B8DEF0u, gt::game::st_08B8D3B4::func_08B8DEF0, gt::ReturnKind::Word);
GT_DECOMP(0x08B8E080u, gt::game::st_08B8D3B4::func_08B8E080, gt::ReturnKind::Word);
GT_DECOMP(0x08B8E160u, gt::game::st_08B8D3B4::func_08B8E160, gt::ReturnKind::Word);
GT_DECOMP(0x08B8E25Cu, gt::game::st_08B8D3B4::func_08B8E25C, gt::ReturnKind::Word);
GT_DECOMP(0x08B8E67Cu, gt::game::st_08B8D3B4::func_08B8E67C, gt::ReturnKind::Word);
