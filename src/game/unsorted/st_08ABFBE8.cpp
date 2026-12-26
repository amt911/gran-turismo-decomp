// Structured rewrites of functions from 08ABFBE8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ABFBE8 {

using namespace gt::game::structured;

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

} // namespace st_08ABFBE8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08ABFBE8;

// Virtual call through slot 0x2C of the object at a0; v0 holds the object's vtable word when the callee starts.
GT_FUNCTION(0x08ABFBE8u, func_08ABFBE8, Word, (Game &game, u32 object)) {
    low_word_before(game, word(game, object));
    return call_address(game, word(game, word(game, object) + 0x2Cu), {object}).v0;
}

// Virtual call through slot 0x30 of the object at a0; v0 holds the object's vtable word when the callee starts.
GT_FUNCTION(0x08ABFBF8u, func_08ABFBF8, Word, (Game &game, u32 object)) {
    low_word_before(game, word(game, object));
    return call_address(game, word(game, word(game, object) + 0x30u), {object}).v0;
}

// Virtual call through slot 0x3C of the object at a0; v0 holds the object's vtable word when the callee starts.
GT_FUNCTION(0x08ABFC08u, func_08ABFC08, Word, (Game &game, u32 object)) {
    low_word_before(game, word(game, object));
    return call_address(game, word(game, word(game, object) + 0x3Cu), {object}).v0;
}

// Virtual call through slot 0x40 of the object at a0; v0 holds the object's vtable word when the callee starts.
GT_FUNCTION(0x08ABFC18u, func_08ABFC18, Word, (Game &game, u32 object)) {
    low_word_before(game, word(game, object));
    return call_address(game, word(game, word(game, object) + 0x40u), {object}).v0;
}

// Virtual call through slot 0x10 of the object at a0; v0 holds the object's vtable word when the callee starts.
GT_FUNCTION(0x08ABFC28u, func_08ABFC28, Word, (Game &game, u32 object)) {
    low_word_before(game, word(game, object));
    return call_address(game, word(game, word(game, object) + 0x10u), {object}).v0;
}

// Virtual call through slot 0x38 of the object at a0; v0 holds the object's vtable word when the callee starts.
GT_FUNCTION(0x08ABFC38u, func_08ABFC38, Word, (Game &game, u32 object)) {
    low_word_before(game, word(game, object));
    return call_address(game, word(game, word(game, object) + 0x38u), {object}).v0;
}

// Constructor chain: stores the vtable word at self, runs 0x08AC00D8(self, a1, a2, a3) and 0x08B28BE0(self + 4), then tail-calls 0x08B64654(self).
GT_FUNCTION(0x08AC0124u, func_08AC0124, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        Saved saved(game.rt, game.ctx, frame, {{16u, 0u}, {31u, 4u}});
        put(game, self, 0x08CD6450u);
        func_08AC00D8(game, self);
        func_08B28BE0(game);
    }
    func_08B64654(game, self);
}

// Constructor: stores the vtable word at self, runs 0x08AC00D8(self), then tail-calls 0x08B28BE0(self + 4).
GT_FUNCTION(0x08AC0160u, func_08AC0160, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        Saved saved(game.rt, game.ctx, frame, {{16u, 0u}, {31u, 4u}});
        put(game, self, 0x08CD6450u);
        func_08AC00D8(game, self);
    }
    func_08B28BE0(game);
}

// Constructor: stores the vtable word at self, runs 0x08AC00D8(self), then tail-calls 0x08B28BE0(self + 4).
GT_FUNCTION(0x08AC0194u, func_08AC0194, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        Saved saved(game.rt, game.ctx, frame, {{16u, 0u}, {31u, 4u}});
        put(game, self, 0x08CD6450u);
        func_08AC00D8(game, self);
    }
    func_08B28BE0(game);
}

// Checks `holder` with 0x08B0C880; on success runs the table callback at +0x130 with the context at +0x134 (or returns -1),
// releases the holder and returns the result.
GT_FUNCTION(0x08AC0290u, func_08AC0290, Word, (Game &game, u32, u32 holder)) {
    Frame frame(game, 0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0u}, {17u, 4u}, {18u, 8u}, {31u, 12u}});
    const u32 table = word(game, holder + 8u);
    const u32 status = func_08B0C880(game, holder);
    u32 result = status;
    if (static_cast<s32>(status) >= 0) {
        const u32 callback = word(game, table + 0x130u);
        result = 0xFFFFFFFFu;
        if (callback != 0u) {
            const u32 context = word(game, table + 0x134u);
            result = call_pointer(game, callback, {context}).v0;
        }
        func_08B0C71C(game, holder);
    }
    return result;
}

// Sends (first, second) through 0x08B1554C with the flag byte, or as a two-word stack record through 0x08B0C650 without it;
// stores the answer at self+0x1C and returns 1 when it is >= 0.
GT_FUNCTION(0x08AC03E0u, func_08AC03E0, Word, (Game &game, u32 self, u32 first, u32 second, u32 a3)) {
    const u32 flag = a3 & 0xFFu;
    Frame frame(game, 0x20u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 object = word(game, word(game, self + 8u) + 0x54u);
    if (flag != 0u) {
        const u32 result = func_08B1554C(game, object, first, second);
        put(game, self + 0x1Cu, result);
    } else {
        put(game, frame.at(0u), first);
        put(game, frame.at(4u), second);
        const u32 result = func_08B0C650(game, object, frame.at(0u));
        put(game, self + 0x1Cu, result);
    }
    return static_cast<s32>(word(game, self + 0x1Cu)) >= 0 ? 1u : 0u;
}

} // namespace gt::game

GT_DECOMP(0x08ABFD8Cu, gt::game::st_08ABFBE8::func_08ABFD8C, gt::ReturnKind::Word);
