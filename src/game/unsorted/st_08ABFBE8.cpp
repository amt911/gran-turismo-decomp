// Structured rewrites of functions from 08ABFBE8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ABFBE8 {

using namespace gt::game::structured;

// Virtual call through slot 0x2C of the object at a0; v0 holds the object's vtable word when the callee starts.
void func_08ABFBE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    give(ctx, word(rt, object));
    tail_call(ctx, word(rt, word(rt, object) + 0x2Cu), {object});
}

// Virtual call through slot 0x30 of the object at a0; v0 holds the object's vtable word when the callee starts.
void func_08ABFBF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    give(ctx, word(rt, object));
    tail_call(ctx, word(rt, word(rt, object) + 0x30u), {object});
}

// Virtual call through slot 0x3C of the object at a0; v0 holds the object's vtable word when the callee starts.
void func_08ABFC08(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    give(ctx, word(rt, object));
    tail_call(ctx, word(rt, word(rt, object) + 0x3Cu), {object});
}

// Virtual call through slot 0x40 of the object at a0; v0 holds the object's vtable word when the callee starts.
void func_08ABFC18(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    give(ctx, word(rt, object));
    tail_call(ctx, word(rt, word(rt, object) + 0x40u), {object});
}

// Virtual call through slot 0x10 of the object at a0; v0 holds the object's vtable word when the callee starts.
void func_08ABFC28(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    give(ctx, word(rt, object));
    tail_call(ctx, word(rt, word(rt, object) + 0x10u), {object});
}

// Virtual call through slot 0x38 of the object at a0; v0 holds the object's vtable word when the callee starts.
void func_08ABFC38(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    give(ctx, word(rt, object));
    tail_call(ctx, word(rt, word(rt, object) + 0x38u), {object});
}

// Constructor: sets up `self` with 0x08C3C654(self, base), stores `second` at +0xC and `third` at +0x10; returns that call's v0.
void func_08ABFD8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 base = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    u32 result;
    {
        GuestFrame frame(ctx, 0x10u);
        Saved saved(rt, ctx, frame, {{16u, 0u}, {17u, 4u}, {18u, 8u}, {31u, 12u}});
        result = call(rt, ctx, 0x08C3C654u, {self, base});
        put(rt, self + 0x10u, third);
        put(rt, self + 0xCu, second);
    }
    give(ctx, result);
}

// Constructor chain: stores the vtable word at self, runs 0x08AC00D8(self, a1, a2, a3) and 0x08B28BE0(self + 4), then tail-calls 0x08B64654(self).
void func_08AC0124(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg1 = argument(ctx, 1);
    const u32 arg2 = argument(ctx, 2);
    const u32 arg3 = argument(ctx, 3);
    {
        GuestFrame frame(ctx, 0x10u);
        Saved saved(rt, ctx, frame, {{16u, 0u}, {31u, 4u}});
        give(ctx, 0x08CD6450u);
        put(rt, self, 0x08CD6450u);
        call(rt, ctx, 0x08AC00D8u, {self, arg1, arg2, arg3});
        call(rt, ctx, 0x08B28BE0u, {self + 4u});
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// Constructor: stores the vtable word at self, runs 0x08AC00D8(self), then tail-calls 0x08B28BE0(self + 4).
void func_08AC0160(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        Saved saved(rt, ctx, frame, {{16u, 0u}, {31u, 4u}});
        give(ctx, 0x08CD6450u);
        put(rt, self, 0x08CD6450u);
        call(rt, ctx, 0x08AC00D8u, {self});
    }
    tail_call(ctx, 0x08B28BE0u, {self + 4u});
}

// Constructor: stores the vtable word at self, runs 0x08AC00D8(self), then tail-calls 0x08B28BE0(self + 4).
void func_08AC0194(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        Saved saved(rt, ctx, frame, {{16u, 0u}, {31u, 4u}});
        give(ctx, 0x08CD6450u);
        put(rt, self, 0x08CD6450u);
        call(rt, ctx, 0x08AC00D8u, {self});
    }
    tail_call(ctx, 0x08B28BE0u, {self + 4u});
}

// Checks `holder` with 0x08B0C880; on success runs the table callback at +0x130 with the context at +0x134 (or returns -1),
// releases the holder and returns the result.
void func_08AC0290(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0u}, {17u, 4u}, {18u, 8u}, {31u, 12u}});
    const u32 table = word(rt, holder + 8u);
    const u32 status = call(rt, ctx, 0x08B0C880u, {holder});
    u32 result = status;
    if (static_cast<s32>(status) >= 0) {
        const u32 callback = word(rt, table + 0x130u);
        result = 0xFFFFFFFFu;
        if (callback != 0u) {
            const u32 context = word(rt, table + 0x134u);
            give(ctx, context);
            result = call_pointer(rt, ctx, callback, {context});
        }
        call(rt, ctx, 0x08B0C71Cu, {holder});
    }
    give(ctx, result);
}

// Sends (first, second) through 0x08B1554C with the flag byte, or as a two-word stack record through 0x08B0C650 without it;
// stores the answer at self+0x1C and returns 1 when it is >= 0.
void func_08AC03E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 flag = argument(ctx, 3) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 object = word(rt, word(rt, self + 8u) + 0x54u);
    if (flag != 0u) {
        const u32 result = call(rt, ctx, 0x08B1554Cu, {object, first, second, flag});
        put(rt, self + 0x1Cu, result);
    } else {
        put(rt, frame.at(0u), first);
        put(rt, frame.at(4u), second);
        const u32 result = call(rt, ctx, 0x08B0C650u, {object, frame.at(0u)});
        put(rt, self + 0x1Cu, result);
    }
    give(ctx, static_cast<s32>(word(rt, self + 0x1Cu)) >= 0 ? 1u : 0u);
}

} // namespace st_08ABFBE8
} // namespace gt::game

GT_DECOMP(0x08ABFBE8u, gt::game::st_08ABFBE8::func_08ABFBE8, gt::ReturnKind::Word);
GT_DECOMP(0x08ABFBF8u, gt::game::st_08ABFBE8::func_08ABFBF8, gt::ReturnKind::Word);
GT_DECOMP(0x08ABFC08u, gt::game::st_08ABFBE8::func_08ABFC08, gt::ReturnKind::Word);
GT_DECOMP(0x08ABFC18u, gt::game::st_08ABFBE8::func_08ABFC18, gt::ReturnKind::Word);
GT_DECOMP(0x08ABFC28u, gt::game::st_08ABFBE8::func_08ABFC28, gt::ReturnKind::Word);
GT_DECOMP(0x08ABFC38u, gt::game::st_08ABFBE8::func_08ABFC38, gt::ReturnKind::Word);
GT_DECOMP(0x08ABFD8Cu, gt::game::st_08ABFBE8::func_08ABFD8C, gt::ReturnKind::Word);
GT_DECOMP(0x08AC0124u, gt::game::st_08ABFBE8::func_08AC0124, gt::ReturnKind::Word);
GT_DECOMP(0x08AC0160u, gt::game::st_08ABFBE8::func_08AC0160, gt::ReturnKind::Word);
GT_DECOMP(0x08AC0194u, gt::game::st_08ABFBE8::func_08AC0194, gt::ReturnKind::Word);
GT_DECOMP(0x08AC0290u, gt::game::st_08ABFBE8::func_08AC0290, gt::ReturnKind::Word);
GT_DECOMP(0x08AC03E0u, gt::game::st_08ABFBE8::func_08AC03E0, gt::ReturnKind::Word);
