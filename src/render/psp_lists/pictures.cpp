// Pictures that the game draws into and then uses as a texture.
#include "gt/functions/08B5.hpp"
#include "gt/game/structured.hpp"
#include "gt/game/typed.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"

namespace gt::game {

using namespace structured;

// func_08B52814(a0, a1, a2): v0 = a2.
GT_FUNCTION(0x08B52814u, func_08B52814, Word, (Game &, u32, u32, u32 a2)) {
    return a2;
}

GT_FUNCTION(0x08B5281Cu, func_08B5281C, Void, (Game &game, u32 a0)) {
    func_08B59ADC(game, a0);
}

GT_FUNCTION(0x08B52824u, func_08B52824, Word, (Game &, u32, u32 second)) {
    return second;
}

GT_FUNCTION(0x08B5282Cu, func_08B5282C, Void, (Game &)) {
}

GT_FUNCTION(0x08B52834u, func_08B52834, Void, (Game &)) {
}

GT_FUNCTION(0x08B5283Cu, func_08B5283C, Void, (Game &)) {
}

GT_FUNCTION(0x08B52844u, func_08B52844, Void, (Game &)) {
}

GT_FUNCTION(0x08B5284Cu, func_08B5284C, Void, (Game &game, Ptr<Object_08B5284C> a0)) {
    for (u32 offset = 0u; offset < 0x20u; offset += 4u) put(game, a0 + offset, 0u);
}

// Allocates unit * (width rounded up to 64) * height bytes, unit 4 for kind 3 else 2, and describes the block in the object.
// Returns 1 when the block was allocated, else 0.
GT_FUNCTION(0x08B52870u, func_08B52870, Word, (Game &game, Ptr<Object_08B5284C> object, u32 width, u32 height, u32 kind)) {
    GT_FRAME(0x20u);
    const SavedAndReloaded callers(game, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    VisibleRegisters visible(game);
    visible.set(0u, object);
    visible.set(1u, height);
    visible.set(2u, width);
    visible.set(3u, kind);
    const u32 unit = kind == 3u ? 4u : 2u;
    const u32 stride = (width + 0x3Fu) & ~0x3Fu;
    const u32 block = func_08B59AC8(game, unit * stride * height);
    object->f0 = block;
    if (block == 0u) return 0u;
    object->f1C = height;
    object->f4 = kind;
    object->f18 = width;
    object->f8 = width;
    object->fC = height;
    object->f10 = 0u;
    object->f14 = 0u;
    return 1u;
}

GT_FUNCTION(0x08B52910u, func_08B52910, Word, (Game &game, Ptr<Object_08B52910> self)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    result = func_08B59ADC(game, self->f0);
    self->f0 = 0u;
    return result;
}

// Stores a rectangle in the object a0: the origin (a1, a2) at +0x10/+0x14 and the far corner origin + (a3, t0) at
// +0x18/+0x1C.
GT_FUNCTION(0x08B5293Cu, func_08B5293C, Void, (Game &game, Ptr<Object_08B5284C> object, u32 x, u32 y, u32 a3, u32 a4)) {
    const u32 right = x + a3;
    const u32 bottom = y + a4;
    object->f1C = bottom;
    object->f18 = right;
    object->f10 = x;
    object->f14 = y;
}

GT_FUNCTION(0x08B52958u, func_08B52958, Void, (Game &game, Ptr<Object_08B5284C> self)) {
    // Rebuilds the rectangle at +0x10 (left, top, right, bottom) as origin and size for 0x08B58A54, then draws it
    // with 0x08B58978.
    const u32 left = self->f10;
    const u32 top = self->f14;
    const u32 width = self->f18 - left;
    const u32 height = self->f1C - top;
    {
        GT_FRAME(0x20u);
        func_08B58A54(game, left, top, width, height);
    }
    func_08B58978(game, left, top, width, height);
}

GT_FUNCTION(0x08B529C8u, func_08B529C8, Word, (Game &game, Ptr<Object_08B5284C> a0)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08B5284C> self = a0;
        const u32 a1 = self->f4;
        const u32 a2 = self->f8;
        const u32 a3 = self->fC;
        func_08B58D08(game, self->f0, a1, a2, a3);
        func_08B52958(game, self);
        return 1u;
    }
}

GT_FUNCTION(0x08B52A08u, func_08B52A08, Word, (Game &game, Ptr<Object_08B5284C> a0)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08B5284C> self = a0;
        const u32 a1 = self->f4;
        const u32 a2 = self->f8;
        const u32 a3 = self->fC;
        func_08B58C9C(game, self->f0, a1, a2, a3);
        func_08B52958(game, self);
        return 1u;
    }
}

// ---- 0x08B52A48 ---- Calls itself without any exit condition.
GT_FUNCTION(0x08B52A48u, func_08B52A48, Word, (Game &game, Ptr<Object_08B5284C> a0)) {
    GT_FRAME(0x10u);
    return func_08B52A48(game, a0);
}

// Sets up the texture described by `texture` into the display list object `list`: the image with its row size rounded up
// to 64 (times 4 for format 3, 2 otherwise), then two filter/wrap style settings (5 and 6).
GT_FUNCTION(0x08B52A64u, func_08B52A64, Void, (Game &game, Ptr<Object_08B52A64> texture, Ptr<Object_08AFA3F0> list)) {
    {
        GT_FRAME(0x10u);
        func_08B54808(game, pointer_cast<Object_08AF6D2C_1>(list));
        const u32 format = texture->f4;
        const u32 width = (texture->f8 + 0x3Fu) & ~0x3Fu;
        const u32 units = format == 3u ? 4u : 2u;
        const u32 field_1c = texture->f1C;
        const u32 field_00 = texture->f0;
        const u32 field_18 = texture->f18;
        func_08B5236C(game, pointer_cast<Object_08B52308>(list), field_00, format, 0u, field_18, field_1c, 0u, units * width);
        func_08B52560(game, pointer_cast<Object_08AF6D2C_1>(list), 5u, 1u);
    }
    func_08B52560(game, pointer_cast<Object_08AF6D2C_1>(list), 6u, 1u);
}

GT_FUNCTION(0x08B52AF8u, func_08B52AF8, Void, (Game &)) {
}

GT_FUNCTION(0x08B52B00u, func_08B52B00, Void, (Game &)) {
}

// Byte address of a pixel: base + bytes-per-pixel (2 for format 3, else 4) * (x + y * stride rounded up to 64).
GT_FUNCTION(0x08B52B08u, func_08B52B08, Word, (Game &game, Ptr<Object_08B5284C> self, u32 x, u32 y)) {
    const u32 stride = (self->f8 + 0x3Fu) & ~0x3Fu;
    const u32 format = self->f4;
    const u32 pixel = x + stride * y;
    const u32 base = self->f0;
    const u32 bytes = (format ^ 0x3u) != 0u ? 0x2u : 0x4u;
    return base + bytes * pixel;
}

// two_step_add rows
GT_FUNCTION(0x08B52B48u, func_08B52B48, Void, (Game &game, Ptr<Object_08B5284C> self)) {
    {
        GT_FRAME(0x10u);
        func_08B5284C(game, self);
    }
    func_08B54808(game, address_of(self->f20));
}

// Uploads a texture for the graphics object a0 (a1 = size, a2 = data, t0 = kind, t3 = flags, ninth argument on the stack).
// Returns 0 when 0x08B52870 refuses, else 1.
GT_FUNCTION(0x08B52B70u, func_08B52B70, Word, (Game &game, Ptr<Object_08B5284C> object, u32 size, u32 data, u32, u32 kind, u32, u32, u32 flags)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08AF6D2C_1> library = address_of(object->f20);
    const u32 rounded_size = (size + 0x3Fu) & ~0x3Fu;
    const u32 accepted = func_08B52870(game, object, size, data, kind);
    if (accepted == 0u) {
        return 0u;
    }
    func_08B54808(game, library);
    const u32 scale = kind == 3u ? 4u : 2u;
    const u32 bytes = scale * rounded_size;
    const u32 format = kind != 0xBu ? kind : 0u;
    func_08B5236C(game, pointer_cast<Object_08B52308>(library), object->f0, format, 0u, size, data, 0u, bytes);
    for (u32 setting = 3u; setting <= 6u; ++setting) func_08B52560(game, library, setting, 1u);
    return 1u;
}

GT_FUNCTION(0x08B52C84u, func_08B52C84, Word, (Game &game, u32 a0)) {
    return func_08B52910(game, a0);
}

// Reads the old value of the member at +0x20, then stores a1 into it.
GT_FUNCTION(0x08B52C8Cu, func_08B52C8C, Word, (Game &game, Ptr<Object_08B52C8C> a0, u32 value)) {
    const Ptr<Object_08B54720> member = address_of(a0->f20);
    GT_FRAME(0x10u);
    const u32 old = func_08B54728(game, member);
    func_08B54720(game, member, value);
    return old;
}

GT_FUNCTION(0x08B52CDCu, func_08B52CDC, Void, (Game &game, Ptr<Object_08B5284C> a0, u32 a1, u32 a2)) {
    func_08B54760(game, a0 + 32u, a1, a2);
}

GT_FUNCTION(0x08B52CE4u, func_08B52CE4, Void, (Game &game, Ptr<Object_08B5284C> a0, u32 a1, u32 a2, u32 a3, u32 a4)) {
    func_08B5293C(game, a0, a1, a2, a3, a4);
}

GT_FUNCTION(0x08B52CECu, func_08B52CEC, Word, (Game &game, Ptr<Object_08B5284C> a0)) {
    GT_FRAME(0x10u);
    return func_08B529C8(game, a0);
}

GT_FUNCTION(0x08B52D08u, func_08B52D08, Word, (Game &game, Ptr<Object_08B5284C> a0)) {
    GT_FRAME(0x10u);
    return func_08B52A08(game, a0);
}

// 0x08B52A48: 0x10-byte frame, ra spilled, `jal` to its own entry with a nop delay slot. Nothing can
// follow it; the reference loops here (the jal resolves to a label of the same function) until the
// guest stack runs out, which is what the jump models without exhausting the host stack.
// 0x08B52D24: the same frame and a real `jal` to 0x08B52A48 (nop delay slot) with the frame still
// up, so the callee sees sp - 0x10; the epilogue (lw ra, jr ra, addiu sp) follows the call.
GT_FUNCTION(0x08B52D24u, func_08B52D24, Word, (Game &game, Ptr<Object_08B5284C> a0)) {
    GT_FRAME(0x10u);
    return func_08B52A48(game, a0);
}

GT_FUNCTION(0x08B52D40u, func_08B52D40, Void, (Game &)) {
}

GT_FUNCTION(0x08B52D48u, func_08B52D48, Word, (Game &game, Ptr<Object_08B5284C> a0, u32 a1, u32 a2)) {
    return func_08B52B08(game, a0, a1, a2);
}

GT_FUNCTION(0x08B52D50u, func_08B52D50, Word, (Game &)) {
    return 0u;
}

// func_08B52D58(a0 = &{w0, w1, w2, w3}): func_08B58E28(w0, w1, w2, w3) (a tail call). v0 = a0.
GT_FUNCTION(0x08B52D58u, func_08B52D58, Void, (Game &game, Ptr<Object_08B52D58> source)) {
    const u32 w3 = source->fC;
    const u32 w1 = source->f4;
    const u32 w0 = source->f0;
    const u32 w2 = source->f8;
    func_08B58E28(game, w0, w1, w2, w3);
}

} // namespace gt::game
