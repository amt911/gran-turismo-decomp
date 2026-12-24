// Structured rewrites of functions from 089AD2F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089AD2F8 {

using namespace gt::game::structured;

namespace {

// The object in a holder slot; a null one is reported first.
static u32 held_object_r230(Runtime &rt, AllegrexContext &ctx, u32 slot) {
    const u32 object = word(rt, slot);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA59E4u});
    return object;
}

// Drops one use of a string's characters and frees its block on the last one; the shared empty string is left alone.
static void release_text_r230(Runtime &rt, AllegrexContext &ctx, u32 characters, u32 scratch) {
    const u32 block = characters - 0xCu;
    if (block == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {block, scratch});
}

} // namespace

// Pushes a clip box (x, y, w, h floats) on the object's stack (top index +0x5C, boxes +0x58), intersected with the
// previous one, and applies it through virtual +0x144 when it is not empty.
void func_089AD2F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 box = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    if (call(rt, ctx, 0x089A8EA8u, {object, box}) == 0u) return;
    u32 top_index = word(rt, object + 0x5Cu) + 1u;
    put(rt, object + 0x5Cu, top_index);
    u32 boxes = 0u;
    if (signed_of(top_index) > 0) {
        boxes = word(rt, object + 0x58u);
        const u32 entry = boxes + top_index * 16u;
        const u32 previous = entry - 16u;
        const float x = float_at(rt, box);
        const float previous_x = float_at(rt, previous);
        const float left = previous_x < x ? x : previous_x;
        const float y = float_at(rt, box + 4u);
        const float previous_y = float_at(rt, previous + 4u);
        const float top = previous_y < y ? y : previous_y;
        const float previous_right = previous_x + float_at(rt, previous + 8u);
        const float box_right = x + float_at(rt, box + 8u);
        const float right = previous_right < box_right ? previous_right : box_right;
        const float previous_bottom = previous_y + float_at(rt, previous + 0xCu);
        const float box_bottom = y + float_at(rt, box + 0xCu);
        const float bottom = previous_bottom < box_bottom ? previous_bottom : box_bottom;
        float width = right - left;
        float height = bottom - top;
        if (width <= 0.0f || height <= 0.0f) {
            width = 0.0f;
            height = 0.0f;
        }
        put_float(rt, frame.at(0u), left);
        put_float(rt, frame.at(4u), top);
        put_float(rt, frame.at(8u), width);
        put_float(rt, frame.at(0xCu), height);
        if (entry != frame.at(0u)) {
            put_float(rt, entry + 0xCu, height);
            put_float(rt, entry, left);
            put_float(rt, entry + 4u, top);
            put_float(rt, entry + 8u, width);
            top_index = word(rt, object + 0x5Cu);
            boxes = word(rt, object + 0x58u);
        }
    } else {
        const u32 entry = word(rt, object + 0x58u) + top_index * 16u;
        if (entry != box) {
            const float height = float_at(rt, box + 0xCu);
            const float x = float_at(rt, box);
            const float y = float_at(rt, box + 4u);
            const float width = float_at(rt, box + 8u);
            put_float(rt, entry + 0xCu, height);
            put_float(rt, entry, x);
            put_float(rt, entry + 4u, y);
            put_float(rt, entry + 8u, width);
        }
        call_virtual(rt, ctx, object, 0x13Cu, {object});
        top_index = word(rt, object + 0x5Cu);
        boxes = word(rt, object + 0x58u);
    }
    const u32 current = boxes + top_index * 16u;
    give(ctx, top_index * 16u);
    if (!(0.0f < float_at(rt, current + 8u))) return;
    if (!(0.0f < float_at(rt, current + 0xCu))) return;
    call_virtual(rt, ctx, object, 0x144u, {object, current});
}

// a0 = output, a2 = selector, a3 = pointer to the source object: selector > 0 stores the source's virtual slot 0x3C at
// +0x248 of the object 0x089BEE4C looks up; otherwise builds the output from that object's +0x248.
void func_089C0450(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source_holder = argument(ctx, 3);
    const s32 selector = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x20u);
    if (selector > 0) {
        call(rt, ctx, 0x089BEE4Cu, {frame.at(8u)});
        const u32 object = word(rt, frame.at(8u));
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5EB4u});
        const u32 node = word(rt, source_holder);
        if (node == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5E6Cu});
        const u32 vtable = word(rt, node);
        const u32 value = call_pointer(rt, ctx, word(rt, vtable + 0x3Cu), {node});
        put(rt, object + 0x22Cu + 0x1Cu, value);
        call(rt, ctx, guest::holder_destroy, {frame.at(8u)});
        return;
    }
    call(rt, ctx, 0x089BEE4Cu, {frame.at(0u)});
    const u32 object = word(rt, frame.at(0u));
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5EB4u});
    const u32 value = word(rt, object + 0x248u);
    const u32 text = frame.at(4u);
    call(rt, ctx, guest::new_integer_object, {text, value});
    if (out != frame.at(4u)) call(rt, ctx, guest::holder_reset, {out, word(rt, text)});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Constructor: base 0x089B0EAC(self), vtable 0x08CCD190, +0x180 = -1, +0x184 = 2, member at +0x188 initialized by 0x08AFB4B4,
// +0x25C = 0; then rounds the two floats at 0x08CDE760/0x08CDE764 to whole numbers and stores them at +0xC/+8 of the object
// pointed to by 0x08CF68E8. v0 ends as 0x08CF0000.
void func_089C4590(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x089B0EACu, {self});
    put(rt, self, 0x08CCD190u);
    put(rt, self + 0x180u, 0xFFFFFFFFu);
    put(rt, self + 0x184u, 2u);
    call(rt, ctx, 0x08AFB4B4u, {self + 0x188u});
    put(rt, self + 0x25Cu, 0u);
    const float first_whole = static_cast<float>(gt::trunc_word(float_at(rt, 0x08CDE760u)));
    const float second_whole = static_cast<float>(gt::trunc_word(float_at(rt, 0x08CDE764u)));
    const u32 target = word(rt, 0x08CF68E8u);
    put_float(rt, target + 0xCu, first_whole);
    put_float(rt, target + 8u, second_whole);
    give(ctx, 0x08CF0000u);
}

} // namespace st_089AD2F8
} // namespace gt::game

GT_DECOMP(0x089AD2F8u, gt::game::st_089AD2F8::func_089AD2F8, gt::ReturnKind::Word);
GT_DECOMP(0x089C0450u, gt::game::st_089AD2F8::func_089C0450, gt::ReturnKind::Void);
GT_DECOMP(0x089C4590u, gt::game::st_089AD2F8::func_089C4590, gt::ReturnKind::Word);
