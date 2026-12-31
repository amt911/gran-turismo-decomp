// Structured rewrites of functions from 08ABFBE8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD6.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/shared.hpp"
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

} // namespace st_08ABFBE8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08ABFBE8;

// Virtual call through slot 0x2C of the object at a0; v0 holds the object's vtable word when the callee starts.
GT_FUNCTION(0x08ABFBE8u, func_08ABFBE8, Word, (Game &game, Ptr<Object_08ABFBE8> object)) {
    low_word_before(game, object->f0);
    return call_address(game, object->f0->f2C, {object}).v0;
}

// Virtual call through slot 0x30 of the object at a0; v0 holds the object's vtable word when the callee starts.
GT_FUNCTION(0x08ABFBF8u, func_08ABFBF8, Word, (Game &game, Ptr<Object_08ABFBF8> object)) {
    low_word_before(game, object->f0);
    return call_address(game, object->f0->f30, {object}).v0;
}

// Virtual call through slot 0x3C of the object at a0; v0 holds the object's vtable word when the callee starts.
GT_FUNCTION(0x08ABFC08u, func_08ABFC08, Word, (Game &game, Ptr<Object_08ABFC08> object)) {
    low_word_before(game, object->f0);
    return call_address(game, object->f0->f3C, {object}).v0;
}

// Virtual call through slot 0x40 of the object at a0; v0 holds the object's vtable word when the callee starts.
GT_FUNCTION(0x08ABFC18u, func_08ABFC18, Word, (Game &game, Ptr<Object_08ABFC18> object)) {
    low_word_before(game, object->f0);
    return call_address(game, object->f0->f40, {object}).v0;
}

// Virtual call through slot 0x10 of the object at a0; v0 holds the object's vtable word when the callee starts.
GT_FUNCTION(0x08ABFC28u, func_08ABFC28, Word, (Game &game, Ptr<Object_08ABFC28> object)) {
    low_word_before(game, object->f0);
    return call_address(game, object->f0->f10, {object}).v0;
}

// Virtual call through slot 0x38 of the object at a0; v0 holds the object's vtable word when the callee starts.
GT_FUNCTION(0x08ABFC38u, func_08ABFC38, Word, (Game &game, Ptr<Object_08ABFC38> object)) {
    low_word_before(game, object->f0);
    return call_address(game, object->f0->f38, {object}).v0;
}

// Constructor chain: stores the vtable word at self, runs 0x08AC00D8(self, a1, a2, a3) and 0x08B28BE0(self + 4), then tail-calls 0x08B64654(self).
GT_FUNCTION(0x08AC0124u, Class_08CD6450_destroy_and_delete, Void, (Game &game, Ptr<Object_08A1AA24> self)) {
    {
        GT_FRAME(0x10u);
        Saved saved(game.rt, game.ctx, frame, {{16u, 0u}, {31u, 4u}});
        self->method_table = methods_08CD6450;
        wait_if_flag_set(game, self);
        func_08B28BE0(game);
    }
    operator_delete(game, self);
}

// Constructor: stores the vtable word at self, runs 0x08AC00D8(self), then tail-calls 0x08B28BE0(self + 4).
GT_FUNCTION(0x08AC0160u, Class_08CD6450_destroy, Void, (Game &game, Ptr<Object_08A1AA24> self)) {
    {
        GT_FRAME(0x10u);
        Saved saved(game.rt, game.ctx, frame, {{16u, 0u}, {31u, 4u}});
        self->method_table = methods_08CD6450;
        wait_if_flag_set(game, self);
    }
    func_08B28BE0(game);
}

// Constructor: stores the vtable word at self, runs 0x08AC00D8(self), then tail-calls 0x08B28BE0(self + 4).
GT_FUNCTION(0x08AC0194u, func_08AC0194, Void, (Game &game, Ptr<Object_08A1AA24> self)) {
    {
        GT_FRAME(0x10u);
        Saved saved(game.rt, game.ctx, frame, {{16u, 0u}, {31u, 4u}});
        self->method_table = methods_08CD6450;
        wait_if_flag_set(game, self);
    }
    func_08B28BE0(game);
}

// Checks `holder` with 0x08B0C880; on success runs the table callback at +0x130 with the context at +0x134 (or returns -1),
// releases the holder and returns the result.
GT_FUNCTION(0x08AC0290u, run_callback_on_open_file, Word, (Game &game, u32, Ptr<Object_08AC0290_1> holder)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0u}, {17u, 4u}, {18u, 8u}, {31u, 12u}});
    const Ptr<Object_08AC0248_1> table = holder->stream;
    const u32 status = open_file_through_device(game, holder);
    u32 result = status;
    if (static_cast<s32>(status) >= 0) {
        const u32 callback = table->callback;
        result = 0xFFFFFFFFu;
        if (callback != 0u) {
            const Ptr<Object_088AFBA4> context = table->callback_context;
            result = call_pointer(game, callback, {context}).v0;
        }
        close_open_file_through_device(game, holder);
    }
    return result;
}

// Sends (first, second) through 0x08B1554C with the flag byte, or as a two-word stack record through 0x08B0C650 without it;
// stores the answer at self+0x1C and returns 1 when it is >= 0.
GT_FUNCTION(0x08AC03E0u, read_into_buffer, Word, (Game &game, Ptr<Object_088AFBA4> self, Ptr<u32> first, u32 second, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x20u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const Ptr<Object_08C3C65C> object = word(game, self->child + 0x54u);
    if (flag != 0u) {
        const u32 result = read_in_aligned_chunks(game, object, first, second);
        self->f1C = result;
    } else {
        put(game, frame.at(0u), first);
        put(game, frame.at(4u), second);
        const u32 result = forward_value_with_flag(game, object, frame.at(0u));
        self->f1C = result;
    }
    return static_cast<s32>(self->f1C) >= 0 ? 1u : 0u;
}

} // namespace gt::game

