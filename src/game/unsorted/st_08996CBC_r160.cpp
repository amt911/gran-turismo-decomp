// Structured rewrites of functions from 08996CBC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08996CBC_r160 {

using namespace gt::game::structured;

// Length of the curve 0x08996A18 evaluates for `self`, summed over 8 chords at t = 0.125 .. 1.0.
// The total is stored at self + 0x20 and returned.
void func_08996CBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x60u);
    const u32 end_point = frame.at(0u);
    const u32 end_delta = frame.at(8u);
    const u32 delta = frame.at(0x10u);
    const u32 previous = frame.at(0x18u);
    const u32 point = frame.at(0x20u);
    put_float(rt, self + 0x20u, 0.0f);
    call(rt, ctx, 0x08996A18u, {previous, self}, {0.0f});
    float t = 0.0f;
    float total = 0.0f;
    for (u32 segment = 0u; segment < 7u; ++segment) {
        t += 0.125f;
        call(rt, ctx, 0x08996A18u, {point, self}, {t});
        const u32 y = word(rt, point + 4u);
        const u32 x = word(rt, point);
        put(rt, delta + 4u, y);
        put(rt, delta, x);
        const float accumulated = float_at(rt, self + 0x20u);
        call(rt, ctx, 0x08B4AC30u, {delta, delta, previous});
        const float squared = call_float(rt, ctx, 0x08B4A708u, {delta});
        const float length = std::sqrt(squared);
        const u32 next_x = word(rt, point);
        const u32 next_y = word(rt, point + 4u);
        put(rt, previous, next_x);
        put(rt, previous + 4u, next_y);
        total = accumulated + length;
        put_float(rt, self + 0x20u, total);
    }
    call(rt, ctx, 0x08996A18u, {end_point, self}, {1.0f});
    const u32 end_x = word(rt, end_point);
    const u32 end_y = word(rt, end_point + 4u);
    put(rt, end_delta, end_x);
    put(rt, end_delta + 4u, end_y);
    call(rt, ctx, 0x08B4AC30u, {end_delta, end_delta, previous});
    const float squared = call_float(rt, ctx, 0x08B4A708u, {end_delta});
    const float length = total + std::sqrt(squared);
    put_float(rt, self + 0x20u, length);
    give_float(ctx, length);
}

// Object (argument 0), rows of 8-byte entries (1), row count (2), a value for 0x08B4AC54 (3), a holder (4), a scale (float 0): draws the
// count - 1 strips between adjacent rows with 0x089A9E58, between virtual +0x150 and virtual +0x154.
void func_089AA1C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 rows = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    const u32 holder = argument(ctx, 4);
    const float scale = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x80u);
    u32 block = 0u;
    put(rt, frame.at(0x30u), 0u);
    const u32 resource = word(rt, holder);
    if (resource != 0u) {
        call(rt, ctx, 0x089E4BC4u, {resource, frame.at(0x10u), 0u});
        put8(rt, self + 0x118u, 1u);
        block = frame.at(0x10u);
        put(rt, frame.at(0x30u), block);
        put(rt, self + 0x11Cu, word(rt, holder));
    }
    const s32 strips = signed_of(count - 1u);
    call_virtual(rt, ctx, self, 0x150u, {self});
    if (strips > 0) {
        u32 row = rows;
        s32 index = 0;
        do {
            for (u32 column = 0u; column != 2u; ++column) {
                if (index != 0 && column == 0u) {
                    // The first edge of this strip is the second edge of the previous one.
                    const float x = float_at(rt, frame.at(8u));
                    const float y = float_at(rt, frame.at(0xCu));
                    put_float(rt, frame.at(0u), x);
                    put_float(rt, frame.at(4u), y);
                } else {
                    call(rt, ctx, 0x08B4AC54u, {frame.at(column * 8u), row + column * 8u, value});
                }
            }
            call(rt, ctx, 0x089A9E58u, {self, frame.at(0u), block}, {scale});
            ++index;
            row += 8u;
        } while (index != strips);
    }
    call_virtual(rt, ctx, self, 0x154u, {self});
}

// Transforms the box at `box` (x, y, width, height) by `transform`: both corners go through 0x08B4AD64 and `result` gets the
// new origin and extent.
void func_089B30F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 transform = argument(ctx, 1);
    const u32 box = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 near_corner = frame.at(0u);
    const u32 far_corner = frame.at(8u);
    const float top = float_at(rt, box + 4u);
    const float left = float_at(rt, box);
    const float width = float_at(rt, box + 8u);
    const float height = float_at(rt, box + 0xCu);
    put_float(rt, near_corner, left);
    put_float(rt, far_corner, left + width);
    put_float(rt, far_corner + 4u, top + height);
    put_float(rt, near_corner + 4u, top);
    call(rt, ctx, 0x08B4AD64u, {near_corner, transform, near_corner});
    call(rt, ctx, 0x08B4AD64u, {far_corner, transform, far_corner});
    const float x = float_at(rt, near_corner);
    const float y = float_at(rt, near_corner + 4u);
    const float right = float_at(rt, far_corner);
    const float bottom = float_at(rt, far_corner + 4u);
    put_float(rt, result, x);
    put_float(rt, result + 4u, y);
    put_float(rt, result + 0xCu, bottom - y);
    put_float(rt, result + 8u, right - x);
}

// Compares two 4-float vectors (a0, a1); if any component differs, runs 0x089C1EAC (with the float argument) on each
// component pair; the last call is a tail call after the frame is closed.
void func_089C1F00(Runtime &rt, AllegrexContext &ctx) {
    const u32 left = argument(ctx, 0);
    const u32 right = argument(ctx, 1);
    const float amount = float_argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x20u);
        if (float_at(rt, left) == float_at(rt, right) &&
            float_at(rt, left + 4u) == float_at(rt, right + 4u) &&
            float_at(rt, left + 8u) == float_at(rt, right + 8u) &&
            float_at(rt, left + 0xCu) == float_at(rt, right + 0xCu)) {
            return;
        }
        call(rt, ctx, 0x089C1EACu, {left, right}, {amount});
        call(rt, ctx, 0x089C1EACu, {left + 4u, right + 4u}, {amount});
        call(rt, ctx, 0x089C1EACu, {left + 8u, right + 8u}, {amount});
    }
    tail_call(ctx, 0x089C1EACu, {left + 0xCu, right + 0xCu});  // f12 still holds `amount`
}

// Stores float f12 into the entry self->vtable[0x1D4](self, index) + 0x1C; with the byte at self+0x8C set the index counts
// from the end: count(self) - index - 1. Leaves the entry in v0.
void func_089D8474(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 index = argument(ctx, 1);
    const float value = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 vtable = word(rt, self);
    const u32 reversed = u8_at(rt, self + 0x8Cu);
    const u32 entry_at = word(rt, vtable + 0x1D4u);
    if (reversed != 0u) {
        const u32 count = call_pointer(rt, ctx, word(rt, vtable + 0x1C8u), {self, index});
        index = count - index - 1u;
    }
    const u32 entry = call_pointer(rt, ctx, entry_at, {self, index});
    put_float(rt, entry + 0x1Cu, value);
    give(ctx, entry);
}

} // namespace st_08996CBC_r160
} // namespace gt::game

GT_DECOMP(0x08996CBCu, gt::game::st_08996CBC_r160::func_08996CBC, gt::ReturnKind::Float);
GT_DECOMP(0x089AA1C0u, gt::game::st_08996CBC_r160::func_089AA1C0, gt::ReturnKind::Word);
GT_DECOMP(0x089B30F8u, gt::game::st_08996CBC_r160::func_089B30F8, gt::ReturnKind::Word);
GT_DECOMP(0x089C1F00u, gt::game::st_08996CBC_r160::func_089C1F00, gt::ReturnKind::Word);
GT_DECOMP(0x089D8474u, gt::game::st_08996CBC_r160::func_089D8474, gt::ReturnKind::Word);
