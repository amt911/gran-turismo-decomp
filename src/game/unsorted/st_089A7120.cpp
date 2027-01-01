// Structured rewrites of functions from 089A7120 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CA5.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Decides whether `object` (a0) is active: 0 when the first probe is 0 or the second returns 3, else 0 when the third
// returns 2, otherwise 1.
GT_FUNCTION(0x089A7120u, is_active, Word, (Game &game, u32 object)) {
    GT_FRAME(0x10u);
    if (get_root_transition_held_value(game, object) != 0u) {
        if (get_first_state(game, object) != 3u) {
            if (get_second_state(game, object) != 2u) {
                return 1u;
            }
        }
    }
    return 0u;
}

// Tail-calls virtual slot 0xC of the object's vtable (vtable at +0, vtable slot at +0xC) found at a0+0x64, with (that object,
// a0, a1); v0 is a0, and v0 is left as a0 when the pointer is null.
GT_FUNCTION(0x089A8D3Cu, notify_delegate_step_back, Void, (Game &game, Ptr<Object_08809BB0_1> object, Ptr<Object_08808D54> aux)) {
    const Ptr<Object_089A8990_1> target = bits(object->navigation_state.step_scale);
    if (target == 0u) {
        return;
    }
    call_virtual(game, target, 0xCu, {target, object, aux});
}

// When `mode` (ratio_x) is zero, fills a handle at sp+0 with 0x089AB370(sp, a1, 0), reports a null handle via
// 0x08A5BB7C(0x08CA50C4), calls 0x0897BB68(handle->+0x14) and releases the handle with 0x08A5B9EC(sp); v0 is untouched when
// ratio_x is non-zero.
GT_FUNCTION(0x089AB5D8u, MRenderContext_finish, Void, (Game &game, u32, u32 source, u32 mode)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (mode != 0u) return;
    mRenderContext_holder_from(game, &local_0, source);
    const Ptr<Object_089AB5D8_handle> handle = local_0;
    if (handle == 0u) gt_core_null_object_check(game);
    reset_event_state(game, handle->event_state);
    gt_core_holder_destroy(game, &local_0);
}

// Draws a quad through virtual slot 0x10C of `object` with four corners built in the frame from its position and size,
// and the texture list 0x08C8CC14.
GT_FUNCTION(0x089AC0A0u, draw_textured_quad, Word, (Game &game, u32 object, float left, float top, float width, float height)) {
    GT_FRAME(0x30u);
    const float right = left + width;
    const float bottom = top + height;
    put_float(game, frame.at(0x10u), left);
    put_float(game, frame.at(0x18u), right);
    put_float(game, frame.at(0x1Cu), bottom);
    put_float(game, frame.at(0u), left);
    put_float(game, frame.at(4u), top);
    put_float(game, frame.at(8u), right);
    put_float(game, frame.at(0xCu), top);
    put_float(game, frame.at(0x14u), bottom);
    return call_virtual(game, object, 0x10Cu, {object, g_quad_texture, 4u, frame.at(0u), 0u, 0u}).v0;
}

// Writes a text into `object` (a0) through 0x08B85EB8 from `source` (a1): when source+0xC0 is set and source+0xFC is non-zero,
// 0x089DFAAC fills two stack words and the text 0x08CA510C/114/11C/128 (chosen ext_y source+0xF0/+0xF4) is written with the
// matching word at sp+4/3/2/1; otherwise the plain text 0x08C8C74C with sp+0. v0 = object.
GT_FUNCTION(0x089ACBB4u, mRenderContext_get_cursor, Word, (Game &game, u32 object, Ptr<Object_08809BB0_1> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_089DFAAC_1, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    const Ptr<Object_08808D54> pending = source->cursor;
    if (pending != 0u && source->cursor_visible != 0u) {
        func_089DFAAC(game, pending, &local_8, &local_C);
        const bool first_set = source->target_x != 0u;
        const bool second_set = source->target_y != 0u;
        u32 text;
        u32 off;
        if (!first_set) {
            if (second_set) { text = text_08CA5114; off = 3u; }
            else { text = text_08CA510C; off = 4u; }
        } else {
            if (second_set) { text = text_08CA5128; off = 1u; }
            else { text = text_08CA511C; off = 2u; }
        }
        String_from_text(game, object, text, frame.at(off));
        return object;
    }
    String_from_text(game, object, table_render_context_text, frame.at(0u));
    return object;
}

// When `mode` (ratio_x) is 1: 0x089A354C fills the handle at sp+4 from a3, 0x089AB370 fills sp+0 from a1, a null handle reports
// via 0x08A5BB7C(0x08CA50C4), 0x089AFC78 takes both handles and both are released with 0x08A5B9EC. v0 = 1.
GT_FUNCTION(0x089AFE00u, MRenderContext_closePage, Word, (Game &game, u32, u32 source, u32 mode, Ptr<Object_0880B184_2> extra)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    if (mode != 1u) return 1u;
    mRootWindow_holder_from(game, address_of(local_4), extra);
    mRenderContext_holder_from(game, &local_0, source);
    const Ptr<Object_08809BB0_1> handle = local_0;
    if (handle == 0u) gt_core_null_object_check(game);
    close_page(game, handle, local_4);
    gt_core_holder_destroy(game, &local_0);
    return gt_core_holder_destroy(game, &local_4);
}

// Replaces `object`'s (a0) pointer at +0x40 with `value` (a1) under the lock 0x08CF4ACC: retains value (0x08A5BA08), releases
// the old one (0x08A5B930), stores it, announces it (0x089AFE84) and tail-calls the unlock 0x08B3457C.
GT_FUNCTION(0x089B0044u, replace_held_object_2, Void, (Game &game, Ptr<Object_08809BB0_1> object, Ptr<Object_08808D54> value)) {
    constexpr u32 kLock = data_state_lock;
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, kLock);
    if (value != 0u) gt_core_object_retain_weak(game, value);
    const Ptr<Object_08808D54> old = object->navigation_state.f28;
    if (old != 0u) gt_core_object_release_weak(game, old);
    object->navigation_state.f28 = value;
    repoint_weak_reference_from_source(game, object, value);
    frame.close();
    gt_libc_page_heap_heap_unlock(game, kLock);
}

} // namespace gt::game
