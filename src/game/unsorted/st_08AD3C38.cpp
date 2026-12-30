// Structured rewrites of functions from 08AD3C38 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CD6.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Forwards (context, x) to 0x08AD3A14 when the global context at 0x08D404CC is set, otherwise answers -1.
GT_FUNCTION(0x08AD3C38u, func_08AD3C38, Word, (Game &game, Ptr<u8> text)) {
    const Ptr<Object_08AD393C> context = g_08D404CC;
    if (context == 0u) {
        return 0xFFFFFFFFu;
    }
    return func_08AD3A14(game, context, text);
}

// Forwards x to 0x08AD3A14 with the global context at 0x08D404CC and passes the result to 0x08AD39E4; answers 0 without a context.
GT_FUNCTION(0x08AD3C5Cu, func_08AD3C5C, Word, (Game &game, Ptr<u8> x)) {
    const Ptr<Object_08AD393C> context = g_08D404CC;
    if (context == 0u) {
        return 0u;
    }
    u32 value;
    {
        GT_FRAME(0x10u);
        value = func_08AD3A14(game, context, x);
    }
    return func_08AD39E4(game, context, value);
}

// The first time the counter at 0x08D404D0 reaches 1: formats the number from 0x08AD354C(1) into a frame buffer, converts it to a
// 0x3C-byte block copied to the frame base, and stores the block's word at +0x20 into 0x08D404CC before calling 0x08AD3D7C.
GT_FUNCTION(0x08AD3E70u, func_08AD3E70, Void, (Game &game)) {
    GT_FRAME(0x490u);
    const u32 count = g_08D404D0 + 1u;
    g_08D404D0 = count;
    if (count != 1u) {
          // the lui result still in v0
        return;
    }
    const u32 number = func_08AD354C(game);
    gt_libc_sprintf(game, frame.at(0x40u), text_08CB4A3C, number);
    func_08B10204(game, frame.at(0x440u), frame.at(0x40u), 1u);
    for (u32 offset = 0u; offset < 0x30u; offset += 4u) put(game, frame.at(offset), word(game, frame.at(0x440u + offset)));
    for (u32 offset = 0x30u; offset < 0x3Cu; offset += 4u) put(game, frame.at(offset), word(game, frame.at(0x440u + offset)));
    const Ptr<Object_08AD3D7C> value = word(game, frame.at(0x20u));
    g_08D404CC = value;
    func_08AD3D7C(game, value);
}

// Calls the callback's function pointer at +0xC with its argument at +0x10 and the callback itself, when the pointer is set.
GT_FUNCTION(0x08AD4050u, func_08AD4050, Void, (Game &game, Ptr<Object_08AD4050> callback)) {
    const u32 function = callback->fC;
    if (function != 0u) call_address(game, function, {callback->f10, callback});
}

// Tail call to 0x08AD4FE8 with (1, 0xFFFF).
GT_FUNCTION(0x08AD508Cu, func_08AD508C, Word, (Game &game)) {
    return func_08AD4FE8(game, 1u, 0xFFFFu);
}

// If the flag byte at self+0x10C is set, clears it, calls 0x08B1FA64(0x08D40598, self+0x48) and tail calls 0x08AD8294(self).
GT_FUNCTION(0x08AD5940u, func_08AD5940, Void, (Game &game, Ptr<Object_08AD5834> self)) {
    const u32 flag = self->f10C;
    if (flag == 0u) {
        return;
    }
    {
        GT_FRAME(0x10u);
        self->f10C = 0u;
        func_08B1FA64(game, &g_08D40598, address_of(self->f48));
    }
    func_08AD8294(game, pointer_cast<Object_08AD7CC0>(self));
}

// Tail call to 0x08AD5E4C with (0, 0xFFFF).
GT_FUNCTION(0x08AD5E98u, func_08AD5E98, Word, (Game &game)) {
    return func_08AD5E4C(game, 0u, 0xFFFFu);
}

// Tail call to 0x08AD5E4C with (1, 0xFFFF).
GT_FUNCTION(0x08AD5EA4u, func_08AD5EA4, Word, (Game &game)) {
    return func_08AD5E4C(game, 1u, 0xFFFFu);
}

// Releases each child pointer at +0x94, +0x84, +0x74, +0x64, +0x54, +0x44 and +0x34 of the object through 0x08B64654 when set,
// then tail calls 0x08AD690C with the object + 8.
GT_FUNCTION(0x08AD6950u, func_08AD6950, Void, (Game &game, Ptr<Object_08AD6950> object)) {
    {
        GT_FRAME(0x10u);
        for (const u32 offset : {0x94u, 0x84u, 0x74u, 0x64u, 0x54u, 0x44u, 0x34u}) {
            const u32 child = word(game, object + offset);
            if (child != 0u) operator_delete(game, child);
        }
    }
    func_08AD690C(game, address_of(object->f8));
}

// Same as 0x08AD6950: releases the seven child pointers of the object through 0x08B64654 and tail calls 0x08AD690C with object + 8.
GT_FUNCTION(0x08AD6A08u, func_08AD6A08, Word, (Game &game, Ptr<Object_08AD6A08> object)) {
    {
        GT_FRAME(0x10u);
        for (const u32 offset : {0x94u, 0x84u, 0x74u, 0x64u, 0x54u, 0x44u, 0x34u}) {
            const u32 child = word(game, object + offset);
            if (child != 0u) operator_delete(game, child);
        }
    }
    return func_08AD690C(game, address_of(object->f8));
}

// Initialises the object: vtable 0x08CD6EE8 at +0, float 1.0 at +0x30, and zero at +4..+0x2C.
GT_FUNCTION(0x08AD6BD4u, func_08AD6BD4, Word, (Game &game, Ptr<Object_08AD5F18> self)) {
    self->f30 = 1.0f;
    self->f0 = methods_08CD6EE8;
    for (u32 offset = 0x4u; offset <= 0x18u; offset += 4u) put(game, self + offset, 0u);
    for (u32 offset = 0x1Cu; offset <= 0x23u; ++offset) put8(game, self + offset, 0u);
    self->f24 = 0u;
    self->f28 = 0u;
    self->f2C = 0u;
    return methods_08CD6EE8;
}

// Initialises the object: vtable 0x08CD6EE8 at +0, float 1.0 at +0x30, and zero at +4..+0x2C.
GT_FUNCTION(0x08AD6C34u, func_08AD6C34, Void, (Game &game, Ptr<Object_08AD5F18> self)) {
    self->f30 = 1.0f;
    self->f0 = methods_08CD6EE8;
    for (u32 offset = 0x4u; offset <= 0x18u; offset += 4u) put(game, self + offset, 0u);
    for (u32 offset = 0x1Cu; offset <= 0x23u; ++offset) put8(game, self + offset, 0u);
    self->f24 = 0u;
    self->f28 = 0u;
    self->f2C = 0u;
}

} // namespace gt::game
