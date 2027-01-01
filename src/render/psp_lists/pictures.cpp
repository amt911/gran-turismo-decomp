// Pictures that the game draws into and then uses as a texture.
#include "gt/functions/08B5.hpp"
#include "gt/game/structured.hpp"
#include "gt/game/typed.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"

namespace gt::game {

using namespace structured;

// func_08B52814(a0, a1, data): v0 = data.
GT_FUNCTION(0x08B52814u, func_08B52814, Word, (Game &, u32, u32, u32 data)) {
    return data;
}

GT_FUNCTION(0x08B5281Cu, PspLists_free_video_copy, Void, (Game &game, u32 block)) {
    PspLists_give_video_memory(game, block);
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

GT_FUNCTION(0x08B5284Cu, PspLists_reset_picture, Void, (Game &game, Ptr<Object_08B5284C> picture)) {
    for (u32 offset = 0u; offset < 0x20u; offset += 4u) put(game, picture + offset, 0u);
}

// Allocates unit * (width rounded up to 64) * height bytes, unit 4 for kind 3 else 2, and describes the block in the object.
// Returns 1 when the block was allocated, else 0.
GT_FUNCTION(0x08B52870u, PspLists_make_picture, Word, (Game &game, Ptr<Object_08B5284C> picture, u32 width, u32 height, u32 format)) {
    GT_FRAME(0x20u);
    const SavedAndReloaded callers(game, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    VisibleRegisters visible(game);
    visible.set(0u, picture);
    visible.set(1u, height);
    visible.set(2u, width);
    visible.set(3u, format);
    const u32 unit = format == 3u ? 4u : 2u;
    const u32 stride = (width + 0x3Fu) & ~0x3Fu;
    const u32 block = PspLists_take_video_memory(game, unit * stride * height);
    picture->block = block;
    if (block == 0u) return 0u;
    picture->bottom = height;
    picture->format = format;
    picture->right = width;
    picture->width = width;
    picture->height = height;
    picture->x = 0u;
    picture->y = 0u;
    return 1u;
}

GT_FUNCTION(0x08B52910u, PspLists_free_picture, Word, (Game &game, Ptr<Object_08B52910> picture)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    result = PspLists_give_video_memory(game, picture->video_memory);
    picture->video_memory = 0u;
    return result;
}

// Stores a rectangle in the object a0: the origin (a1, a2) at +0x10/+0x14 and the far corner origin + (a3, t0) at
// +0x18/+0x1C.
GT_FUNCTION(0x08B5293Cu, PspLists_set_picture_area, Void, (Game &game, Ptr<Object_08B5284C> picture, u32 x, u32 y, u32 width, u32 height)) {
    const u32 right = x + width;
    const u32 bottom = y + height;
    picture->bottom = bottom;
    picture->right = right;
    picture->x = x;
    picture->y = y;
}

GT_FUNCTION(0x08B52958u, set_viewport_and_scissor, Void, (Game &game, Ptr<Object_08B5284C> self)) {
    // Rebuilds the rectangle at +0x10 (left, top, right, bottom) as origin and size for 0x08B58A54, then draws it
    // with 0x08B58978.
    const u32 left = self->x;
    const u32 top = self->y;
    const u32 width = self->right - left;
    const u32 height = self->bottom - top;
    {
        GT_FRAME(0x20u);
        PspLists_set_viewport(game, left, top, width, height);
    }
    PspLists_set_scissor(game, left, top, width, height);
}

GT_FUNCTION(0x08B529C8u, PspLists_draw_into_picture, Word, (Game &game, Ptr<Object_08B5284C> picture)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08B5284C> self = picture;
        const u32 a1 = self->format;
        const u32 a2 = self->width;
        const u32 a3 = self->height;
        set_draw_picture(game, self->block, a1, a2, a3);
        set_viewport_and_scissor(game, self);
        return 1u;
    }
}

GT_FUNCTION(0x08B52A08u, PspLists_use_picture_as_depth, Word, (Game &game, Ptr<Object_08B5284C> picture)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08B5284C> self = picture;
        const u32 a1 = self->format;
        const u32 a2 = self->width;
        const u32 a3 = self->height;
        set_depth_buffer(game, self->block, a1, a2, a3);
        set_viewport_and_scissor(game, self);
        return 1u;
    }
}

// ---- 0x08B52A48 ---- Calls itself without any exit condition.
GT_FUNCTION(0x08B52A48u, recurse_forever, Word, (Game &game, Ptr<Object_08B5284C> picture)) {
    GT_FRAME(0x10u);
    return recurse_forever(game, picture);
}

// Sets up the texture described by `texture` into the display list object `list`: the image with its row size rounded up
// to 64 (times 4 for format 3, 2 otherwise), then two filter/wrap style settings (5 and 6).
GT_FUNCTION(0x08B52A64u, PspLists_make_texture_of_picture, Void, (Game &game, Ptr<Object_08B52A64> picture, Ptr<Object_08AFA3F0> texture)) {
    {
        GT_FRAME(0x10u);
        func_08B54808(game, pointer_cast<Object_08AF6D2C_1>(texture));
        const u32 format = picture->format;
        const u32 width = (picture->width + 0x3Fu) & ~0x3Fu;
        const u32 units = format == 3u ? 4u : 2u;
        const u32 field_1c = picture->f1C;
        const u32 field_00 = picture->f0;
        const u32 field_18 = picture->f18;
        set_image_from_byte_count(game, pointer_cast<Object_08B52308>(texture), field_00, format, 0u, field_18, field_1c, 0u, units * width);
        PspLists_set_texture_option_of(game, pointer_cast<Object_08AF6D2C_1>(texture), 5u, 1u);
    }
    PspLists_set_texture_option_of(game, pointer_cast<Object_08AF6D2C_1>(texture), 6u, 1u);
}

GT_FUNCTION(0x08B52AF8u, func_08B52AF8, Void, (Game &)) {
}

GT_FUNCTION(0x08B52B00u, func_08B52B00, Void, (Game &)) {
}

// Byte address of a pixel: base + bytes-per-pixel (2 for format 3, else 4) * (x + y * stride rounded up to 64).
GT_FUNCTION(0x08B52B08u, PspLists_picture_pixel, Word, (Game &game, Ptr<Object_08B5284C> picture, u32 x, u32 y)) {
    const u32 stride = (picture->width + 0x3Fu) & ~0x3Fu;
    const u32 format = picture->format;
    const u32 pixel = x + stride * y;
    const u32 base = picture->block;
    const u32 bytes = (format ^ 0x3u) != 0u ? 0x2u : 0x4u;
    return base + bytes * pixel;
}

// two_step_add rows
GT_FUNCTION(0x08B52B48u, PspLists_reset_textured_picture, Void, (Game &game, Ptr<Object_08B5284C> picture)) {
    {
        GT_FRAME(0x10u);
        PspLists_reset_picture(game, picture);
    }
    func_08B54808(game, address_of(picture->f20));
}

// Uploads a texture for the graphics object a0 (a1 = size, a2 = data, t0 = kind, t3 = flags, ninth argument on the stack).
// Returns 0 when 0x08B52870 refuses, else 1.
GT_FUNCTION(0x08B52B70u, PspLists_make_textured_picture, Word, (Game &game, Ptr<Object_08B5284C> picture, u32 width, u32 height, u32 unused_1, u32 format,
            u32 unused_2, u32 unused_3, u32 flags)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08AF6D2C_1> library = address_of(picture->f20);
    const u32 rounded_size = (width + 0x3Fu) & ~0x3Fu;
    const u32 accepted = PspLists_make_picture(game, picture, width, height, format);
    if (accepted == 0u) {
        return 0u;
    }
    func_08B54808(game, library);
    const u32 scale = format == 3u ? 4u : 2u;
    const u32 bytes = scale * rounded_size;
    const u32 texture_format = format != 0xBu ? format : 0u;
    set_image_from_byte_count(game, pointer_cast<Object_08B52308>(library), picture->block, texture_format, 0u, width, height, 0u, bytes);
    for (u32 setting = 3u; setting <= 6u; ++setting) PspLists_set_texture_option_of(game, library, setting, 1u);
    return 1u;
}

GT_FUNCTION(0x08B52C84u, PspLists_free_textured_picture, Word, (Game &game, u32 picture)) {
    return PspLists_free_picture(game, picture);
}

// Reads the old value of the member at +0x20, then stores a1 into it.
GT_FUNCTION(0x08B52C8Cu, PspLists_set_textured_picture_format, Word, (Game &game, Ptr<Object_08B52C8C> picture, u32 format)) {
    const Ptr<Object_08B54720> member = address_of(picture->f20);
    GT_FRAME(0x10u);
    const u32 old = func_08B54728(game, member);
    func_08B54720(game, member, format);
    return old;
}

GT_FUNCTION(0x08B52CDCu, PspLists_set_textured_picture_size, Void, (Game &game, Ptr<Object_08B5284C> picture, u32 width, u32 height)) {
    set_level_size_log2s(game, picture + 32u, width, height);
}

GT_FUNCTION(0x08B52CE4u, PspLists_set_textured_picture_area, Void, (Game &game, Ptr<Object_08B5284C> picture, u32 x, u32 y, u32 width, u32 height)) {
    PspLists_set_picture_area(game, picture, x, y, width, height);
}

GT_FUNCTION(0x08B52CECu, PspLists_draw_into_textured_picture, Word, (Game &game, Ptr<Object_08B5284C> picture)) {
    GT_FRAME(0x10u);
    return PspLists_draw_into_picture(game, picture);
}

GT_FUNCTION(0x08B52D08u, PspLists_use_textured_picture_as_depth, Word, (Game &game, Ptr<Object_08B5284C> picture)) {
    GT_FRAME(0x10u);
    return PspLists_use_picture_as_depth(game, picture);
}

// 0x08B52A48: 0x10-byte frame, ra spilled, `jal` to its own entry with a nop delay slot. Nothing can
// follow it; the reference loops here (the jal resolves to a label of the same function) until the
// guest stack runs out, which is what the jump models without exhausting the host stack.
// 0x08B52D24: the same frame and a real `jal` to 0x08B52A48 (nop delay slot) with the frame still
// up, so the callee sees sp - 0x10; the epilogue (lw ra, jr ra, addiu sp) follows the call.
GT_FUNCTION(0x08B52D24u, call_endless_recursion, Word, (Game &game, Ptr<Object_08B5284C> picture)) {
    GT_FRAME(0x10u);
    return recurse_forever(game, picture);
}

GT_FUNCTION(0x08B52D40u, func_08B52D40, Void, (Game &)) {
}

GT_FUNCTION(0x08B52D48u, PspLists_textured_picture_pixel, Word, (Game &game, Ptr<Object_08B5284C> picture, u32 x, u32 y)) {
    return PspLists_picture_pixel(game, picture, x, y);
}

GT_FUNCTION(0x08B52D50u, func_08B52D50, Word, (Game &)) {
    return 0u;
}

// PspLists_show_picture(a0 = &{w0, w1, w2, w3}): set_shown_picture(w0, w1, w2, w3) (a tail call). v0 = a0.
GT_FUNCTION(0x08B52D58u, PspLists_show_picture, Void, (Game &game, Ptr<Object_08B52D58> picture)) {
    const u32 w3 = picture->fC;
    const u32 w1 = picture->f4;
    const u32 w0 = picture->f0;
    const u32 w2 = picture->f8;
    set_shown_picture(game, w0, w1, w2, w3);
}

} // namespace gt::game
