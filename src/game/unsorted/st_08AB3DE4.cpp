// Structured rewrites of functions from 08AB3DE4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AB3DE4 {

using namespace gt::game::structured;

// Tail-calls 0x08AB3D94 with a0 = 1 and a1 = 0xFFFF; no arguments read.
void func_08AB3DE4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08AB3D94u, {1u, 0xFFFFu});
}

// Tail-calls 0x08AB4248 with a0 = word at 0x08CFF90C (the address is left in v0).
void func_08AB43A8(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08AB4248u, {word(rt, 0x08CFF90Cu)});
}

// Resets the object at self: writes vtable 0x08CD4A58 to *self; unless the sub-object at self+0x24 (minus 0xC) is the
// 0x08D74FD0 singleton, releases the word at self+0x20 and, if that returned <= 0, runs 0x08B8542C(self+0xC, sp).
// Then calls 0x08B1E9F0(self+0x14, a1) and tail-returns 0x08A780B0(self, a1).
void func_08AB47A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 inner = word(rt, self + 0x24u);
    const u32 sub = inner - 0xCu;
    put(rt, self, 0x08CD4A58u);
    if (sub != 0x08D74FD0u) {
        const s32 result = static_cast<s32>(call(rt, ctx, 0x08B60804u, {inner - 4u, 0xFFFFFFFFu}));
        if (result <= 0) call(rt, ctx, 0x08B8542Cu, {sub, frame.at(0u)});
    }
    call(rt, ctx, 0x08B1E9F0u, {self + 0x14u, given(ctx)});
    tail_call(ctx, 0x08A780B0u, {self, given(ctx)});
}

// Tail-calls 0x08AB4B78 with a0 = 1 and a1 = 0xFFFF; no arguments read.
void func_08AB4BC8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08AB4B78u, {1u, 0xFFFFu});
}

// Tail-calls 0x08AB4EE8 with a0 = word at 0x08CFF928 (the address is left in v0).
void func_08AB4FE0(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08AB4EE8u, {word(rt, 0x08CFF928u)});
}

// Tail-calls 0x08C37B00(a0, (s16)a1).
void func_08AB5510(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08C37B00u, {argument(ctx, 0), static_cast<u32>(static_cast<s32>(static_cast<s16>(argument(ctx, 1))))});
}

// Tail-calls 0x08AB5558 with a0 = 1 and a1 = 0xFFFF; no arguments read.
void func_08AB55A8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08AB5558u, {1u, 0xFFFFu});
}

// Tail-calls 0x08AB5B2C with a0 = word at 0x08CFF948 (the address is left in v0).
void func_08AB5E44(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08AB5B2Cu, {word(rt, 0x08CFF948u)});
}

// Tail-calls 0x08AB5FE8 with a0 = 1 and a1 = 0xFFFF; no arguments read.
void func_08AB6038(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08AB5FE8u, {1u, 0xFFFFu});
}

// Tail-calls 0x08AB6654 with a0 = word at 0x08CFF964 (the address is left in v0).
void func_08AB6958(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08AB6654u, {word(rt, 0x08CFF964u)});
}

// String scanner (leaf): the cursor at *(self+4) is advanced past blanks; returns 0x3B at NUL, 0x20 at ';', 9 at ' ',
// 0xA at '\t', 0xD at '\n' (cursor not advanced), 0xD at '\r' (advanced). A null cursor returns with v0 unchanged.
void func_08AB83CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 cursor = word(rt, self + 4u);
    if (cursor == 0u) return;
    s32 ch = s8_at(rt, cursor);
    for (;;) {
        if (ch == 0) { give(ctx, 0x3Bu); return; }
        if (ch == 0x3B) { give(ctx, 0x20u); return; }
        if (ch == 0x20) { give(ctx, 0x9u); return; }
        if (ch == 0x9) { give(ctx, 0xAu); return; }
        if (ch == 0xA) { give(ctx, 0xDu); return; }
        give(ctx, 0xDu);
        if (ch == 0xD) return;
        cursor += 1u;
        put(rt, self + 4u, cursor);
        ch = s8_at(rt, cursor);
    }
}

// Calls 0x08B93CD8(self, a1, sp), clears *(self+8), sets *(self+4) to *self (refreshing *self through 0x08BAFF30 when
// *(v1-4) >= 0), then calls 0x08AB836C(self).
void func_08AB859C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg1 = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B93CD8u, {self, arg1, frame.at(0u)});
    put(rt, self + 8u, 0u);
    u32 object = word(rt, self);
    if (s32_at(rt, object - 4u) >= 0) {
        call(rt, ctx, 0x08BAFF30u, {self});
        object = word(rt, self);
    }
    put(rt, self + 4u, object);
    call(rt, ctx, 0x08AB836Cu, {self});
}

} // namespace st_08AB3DE4
} // namespace gt::game

GT_DECOMP(0x08AB3DE4u, gt::game::st_08AB3DE4::func_08AB3DE4, gt::ReturnKind::Word);
GT_DECOMP(0x08AB43A8u, gt::game::st_08AB3DE4::func_08AB43A8, gt::ReturnKind::Word);
GT_DECOMP(0x08AB47A0u, gt::game::st_08AB3DE4::func_08AB47A0, gt::ReturnKind::Word);
GT_DECOMP(0x08AB4BC8u, gt::game::st_08AB3DE4::func_08AB4BC8, gt::ReturnKind::Word);
GT_DECOMP(0x08AB4FE0u, gt::game::st_08AB3DE4::func_08AB4FE0, gt::ReturnKind::Word);
GT_DECOMP(0x08AB5510u, gt::game::st_08AB3DE4::func_08AB5510, gt::ReturnKind::Word);
GT_DECOMP(0x08AB55A8u, gt::game::st_08AB3DE4::func_08AB55A8, gt::ReturnKind::Word);
GT_DECOMP(0x08AB5E44u, gt::game::st_08AB3DE4::func_08AB5E44, gt::ReturnKind::Word);
GT_DECOMP(0x08AB6038u, gt::game::st_08AB3DE4::func_08AB6038, gt::ReturnKind::Word);
GT_DECOMP(0x08AB6958u, gt::game::st_08AB3DE4::func_08AB6958, gt::ReturnKind::Word);
GT_DECOMP(0x08AB83CCu, gt::game::st_08AB3DE4::func_08AB83CC, gt::ReturnKind::Word);
GT_DECOMP(0x08AB859Cu, gt::game::st_08AB3DE4::func_08AB859C, gt::ReturnKind::Word);
