// Structured rewrites of functions from 089192D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (a0 = object, arg1, arg3 = value): 0x089261BC picks between the 3 and 0xC data blocks of 0x089277A4(word(object+0x1E0), kind);
// copies the 0x1D0 bytes at source+0x10 to object+0x10, then the four floats at object+0x50 to object+0x1E4. v0 = object+0x50.
GT_FUNCTION(0x089192D8u, func_089192D8, Word, (Game &game, u32 object, u32 arg1, u32, u32 arg3)) {
    Frame frame(game, 0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 choice = func_089261BC(game, object, arg1, arg3);
    u32 source;
    if (choice != 0u) {
        source = func_089277A4(game, word(game, object + 0x1E0u), 0x3u);
    } else {
        source = func_089277A4(game, word(game, object + 0x1E0u), 0xCu);
    }
    for (u32 offset = 0x10u; offset != 0x1E0u; offset += 0x10u) {
        const u32 first = word(game, source + offset);
        const u32 second = word(game, source + offset + 0x4u);
        const u32 third = word(game, source + offset + 0x8u);
        const u32 fourth = word(game, source + offset + 0xCu);
        put(game, object + offset, first);
        put(game, object + offset + 0x4u, second);
        put(game, object + offset + 0x8u, third);
        put(game, object + offset + 0xCu, fourth);
    }
    const u32 floats = object + 0x50u;
    const u32 copy = object + 0x1E4u;
    put_float(game, copy, float_at(game, floats));
    put_float(game, copy + 0x4u, float_at(game, floats + 0x4u));
    put_float(game, copy + 0x8u, float_at(game, floats + 0x8u));
    put_float(game, copy + 0xCu, float_at(game, floats + 0xCu));
    return floats;
}

// (a0 = object): runs 0x08926C2C(object), then stores 10.0f at object+0xA8; v0 is the call's result.
GT_FUNCTION(0x0891A508u, func_0891A508, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    result = func_08926C2C(game, self);
    put_float(game, self + 0xA8u, 10.0f);
    return result;
}

// (a0 = object): virtual call slot 0x44 of the object with (object), then tail-calls 0x089262EC with word(object+0x1F8).
GT_FUNCTION(0x0891A660u, func_0891A660, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    call_virtual(game, self, 0x44u, {self});
    frame.close();
    return func_089262EC(game, word(game, self + 0x1F8u));
}

// (a0 = owner): tail-calls virtual slot 0x14 on the member pointer at owner+0x1FC with the same arguments.
GT_FUNCTION(0x0891C64Cu, func_0891C64C, Word, (Game &game, u32 a0)) {
    const u32 member = word(game, a0 + 0x1FCu);
    const u32 table = word(game, member);
    low_word_before(game, table);
    return call_address(game, word(game, table + 0x14u), {member}).v0;
}

// (a0 = owner): tail-calls virtual slot 0x1C on the member pointer at owner+0x1FC with the same arguments.
GT_FUNCTION(0x0891C660u, func_0891C660, Word, (Game &game, u32 a0)) {
    const u32 member = word(game, a0 + 0x1FCu);
    const u32 table = word(game, member);
    low_word_before(game, table);
    return call_address(game, word(game, table + 0x1Cu), {member}).v0;
}

// (a0 = owner): if the member pointer at owner+0x1FC is null, returns it (v0 = 0); else tail-calls its virtual slot 0x38.
GT_FUNCTION(0x0891C67Cu, func_0891C67C, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x1FCu);
    if (object == 0u) {
        return object;
    }
    const u32 table = word(game, object);
    low_word_before(game, table);
    return call_address(game, word(game, table + 0x38u), {object}).v0;
}

// (a0 = this): 0x08926C2C(this), then this+0x224 = -1, byte +0x22C = 0, +0x218 = +0x21C = +0x228 = 0; v0 = -1.
GT_FUNCTION(0x0891C724u, func_0891C724, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    func_08926C2C(game, self);
    put(game, self + 0x224u, 0xFFFFFFFFu);
    put8(game, self + 0x22Cu, 0u);
    put(game, self + 0x218u, 0u);
    put(game, self + 0x21Cu, 0u);
    put(game, self + 0x228u, 0u);
    return 0xFFFFFFFFu;
}

// (a0 = object): 0x08926C2C(object), then clears three records at +0x1F8, +0x204, +0x210 (third +8 = 1.0f) and +0x238, +0x23C; v0 = object+0x1F8.
GT_FUNCTION(0x0891C840u, func_0891C840, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    func_08926C2C(game, self);
    const u32 first = self + 0x1F8u;
    const u32 second = self + 0x204u;
    const u32 third = self + 0x210u;
    put(game, first + 8u, 0u);
    put(game, first + 4u, 0u);
    put(game, second + 8u, 0u);
    put(game, second + 4u, 0u);
    put_float(game, third + 8u, 1.0f);
    put(game, third + 4u, 0u);
    put(game, first, 0u);
    put(game, second, 0u);
    put(game, self + 0x23Cu, 0u);
    put(game, third, 0u);
    put(game, self + 0x238u, 0u);
    return first;
}

// (a0 = object): 0x08926D60(object), vtable 0x08CC5D70 at +0, fields zeroed, 46.0f at +0x210, -1 at +0x224; v0 = -1.
GT_FUNCTION(0x0891E198u, func_0891E198, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    func_08926D60(game, self);
    put(game, self, 0x08CC5D70u);
    put(game, self + 0x1F8u, 0u);
    put(game, self + 0x200u, 0u);
    put(game, self + 0x1FCu, 0u);
    put(game, self + 0x204u, 0u);
    put(game, self + 0x20Cu, 0u);
    put(game, self + 0x208u, 0u);
    put_float(game, self + 0x210u, 46.0f);
    put(game, self + 0x224u, 0xFFFFFFFFu);
    put(game, self + 0x230u, 0u);
    put(game, self + 0x214u, 0u);
    put(game, self + 0x218u, 0u);
    put(game, self + 0x21Cu, 0u);
    put(game, self + 0x220u, 0u);
    put(game, self + 0x228u, 0u);
    put8(game, self + 0x22Cu, 0u);
    put(game, self + 0x234u, 0u);
    put(game, self + 0x238u, 0u);
    return 0xFFFFFFFFu;
}

// (a0 = this, arg1, arg2 = b, arg3 = c, arg4 = d): base constructor 0x08925FE4(this, arg1), vtable 0x08CC5E80 at +0, +0xC = d, +0x8 = c, +0x10 = b.
GT_FUNCTION(0x0891FC34u, func_0891FC34, Void, (Game &game, u32 self, u32 arg1, u32 b, u32 c, u32 d)) {
    Frame frame(game, 0x20u);
    func_08925FE4(game, self, arg1);
    put(game, self + 0xCu, d);
    put(game, self, 0x08CC5E80u);
    put(game, self + 0x8u, c);
    put(game, self + 0x10u, b);
}

// (a0 = self, arg1..arg3, arg4): 0x08925FE4(self, arg1, arg2, arg3), vtable 0x08CC5E80 at +0,
// +0xC = arg4, +0x8 = arg3, +0x10 = arg2; v0 = 0x08CC5E80.
GT_FUNCTION(0x08920154u, func_08920154, Word, (Game &game, u32 self, u32 arg1, u32 arg2, u32 arg3, u32 arg4)) {
    Frame frame(game, 0x20u);
    func_08925FE4(game, self, arg1);
    put(game, self + 0xCu, arg4);
    put(game, self, 0x08CC5E80u);
    put(game, self + 0x8u, arg3);
    put(game, self + 0x10u, arg2);
    return 0x08CC5E80u;
}

// (a0 = self, arg1, arg2 = value): base constructor 0x08925FE4(self, arg1), then +8 = value and vtable 0x08CC5FA0 at +0; v0 = 0x08CC5FA0.
GT_FUNCTION(0x089203D8u, func_089203D8, Word, (Game &game, u32 self, u32 arg1, u32 value)) {
    Frame frame(game, 0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    func_08925FE4(game, self, arg1);
    put(game, self + 0x8u, value);
    put(game, self, 0x08CC5FA0u);
    return 0x08CC5FA0u;
}

} // namespace gt::game
