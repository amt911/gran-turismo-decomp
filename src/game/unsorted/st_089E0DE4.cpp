// Structured rewrites of functions from 089E0DE4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089E0DE4 {

using namespace gt::game::structured;

namespace {

// Drops one use of the text of a guest string (count at text-4, header at text-0xC) unless it is the shared empty one; the
// last use frees the header. `scratch` is the stack byte the deallocator takes.
static void release_string_075(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_089E0DE4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089E0DE4;

// Lets `source` (virtual +8) fill a parser record on the stack whose output is a float, and stores that float at self+0x1E4.
static void read_float_into_1E4_075(Game &game, u32 self, u32 source) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 table = word(game, source);
    put(game, frame.at(0xCu), &g_empty_string_table);  // the empty string
    put(game, frame.at(0x10u), 0xFFFFFFFFu);
    put(game, frame.at(0x14u), address_of(local_4));  // where the float goes
    put(game, frame.at(8u), methods_08CCD9F0);
    call_pointer(game, word(game, table + 8u), {source, frame.at(8u), table});
    const u32 text = word(game, frame.at(0xCu));
    put(game, frame.at(8u), methods_08CCD990);
    release_string_075(game.rt, game.ctx, text, frame.at(0u));
    put(game, self + 0x1E4u, local_4);
}

// (self, object, flag): with the flag set, runs object's virtual +0x108 on self+0x130 and continues in 0x089E0768 with
// (self, object, flag, 0, 1, 0.0, 0.0); without it, tail call to 0x08A07CE0 with the arguments unchanged.
GT_FUNCTION(0x089E0DE4u, draw_border_or_textured_quad, Void, (Game &game, Ptr<Object_089BE884> self, Ptr<Object_08809BB0_1> object, Ptr<Object_089E02C4_2> flag)) {
    if (flag == 0u) {
        draw_front_border(game, pointer_cast<Object_08A076B4>(self), object);
        return;
    }
    {
        GT_FRAME(0x10u);
        call_virtual(game, object, 0x108u, {object, self + 0x130u, flag});
    }
    draw_textured_quad_2(game, self, object, flag, 0u, 1u, 0.0f, 0.0f);
}

// (self, out_x, out_y): writes the two halfwords at +0x12 / +0x14 of what 0x089E0570 returns for self as floats into the
// non-null outputs; with nothing returned, 0x0896A35C fills them.
GT_FUNCTION(0x089E0F48u, mImageFace_get_image_size, Word, (Game &game, Ptr<Object_089E0570_1> self, Ptr<float> out_x, Ptr<float> out_y)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    copy_member_under_lock_2(game, address_of(local_0), self);
    const Ptr<Object_089E0F48_reference> reference = local_0;
    if (reference == 0u) {
        get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(self), 0u, 0u, out_x, out_y);
    } else {
        if (out_x != 0u) *out_x = static_cast<float>(reference->f12);
        if (out_y != 0u) {
            const s32 y = reference->y;
            *out_y = static_cast<float>(y);
        }
    }
    return gt_core_holder_destroy(game, &local_0);
}

// (self, a, b): under the lock 0x08CF55FC, builds an object from (a, b) with 0x089C4DE0, keeps it in the holder at
// self+0x20C and sets the flag at self+0x224.
GT_FUNCTION(0x089E1C08u, load_image_from_data_block, Void, (Game &game, Ptr<Object_089E1C08> self, u32 first, u32 second)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_089C4DE0, local_0, 0u);
    gt_libc_page_heap_heap_lock(game, &g_m_image_face_texture_mutex);
    load_object_from_data_block(game, &local_0, first, second);
    const u32 destination = self + 0x20Cu;
    if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0.f0);
    gt_core_holder_destroy(game, &local_0.f0);
    self->image_loaded = 1u;
    gt_libc_page_heap_heap_unlock(game, &g_m_image_face_texture_mutex);
}

// Property accessor (object, argument, mode, value): mode 0 stores into the holder `object` what 0x089DFA30 gives for the
// instance of `argument`; mode 1 converts *value to a string (virtual +0xC) and hands it to 0x089E2F88. Others return 1.
GT_FUNCTION(0x089E30BCu, mImageFace_emission_path, Word, (Game &game, u32 object, u32 source, u32 mode, Ptr<Object_089E30BC_3> value)) {
    GT_FRAME(0x30u);
    if (mode != 0u && mode != 1u) {
        return 1u;
    }
    GT_LOCAL(u32, holder, 0xCu);
    mImageFace_holder_from(game, address_of(holder), source);
    const u32 instance = holder;
    if (instance == 0u) gt_core_null_object_check(game);
    if (mode == 0u) {
        const u32 result = func_089DFA30(game, instance);
        GT_LOCAL(u32, pending, 8u);
        StringObject_make(game, &pending, result);
        if (object != address_of(pending)) gt_core_holder_reset(game, object, pending);
        gt_core_holder_destroy(game, &pending);
    } else {
        const Ptr<Object_089E30BC_entry> entry = value->entry;
        if (entry == 0u) gt_core_null_object_check(game);
        const Ptr<Object_089E30BC_table> table = entry->method_table;
        GT_LOCAL(u32, text_slot, 4u);
        call_pointer(game, table->path_method, {address_of(text_slot), entry});
        set_emission_path(game, instance, address_of(text_slot));
        release_string_075(game.rt, game.ctx, text_slot, frame.at(0u));
    }
    return gt_core_holder_destroy(game, &holder);
}

// Property accessor (object, argument, mode, value): mode 0 stores into the holder `object` what 0x089DFA38 gives for the
// instance of `argument`; mode 1 converts *value to a string (virtual +0xC) and hands it to 0x089E3478. Others return 1.
GT_FUNCTION(0x089E35ACu, mImageFace_shadow_path, Word, (Game &game, u32 object, u32 source, u32 mode, Ptr<Object_089E35AC_3> value)) {
    GT_FRAME(0x30u);
    if (mode != 0u && mode != 1u) {
        return 1u;
    }
    GT_LOCAL(u32, holder, 0xCu);
    mImageFace_holder_from(game, address_of(holder), source);
    const u32 instance = holder;
    if (instance == 0u) gt_core_null_object_check(game);
    if (mode == 0u) {
        const u32 result = func_089DFA38(game, instance);
        GT_LOCAL(u32, pending, 8u);
        StringObject_make(game, &pending, result);
        if (object != address_of(pending)) gt_core_holder_reset(game, object, pending);
        gt_core_holder_destroy(game, &pending);
    } else {
        const Ptr<Object_089E35AC_entry> entry = value->f0;
        if (entry == 0u) gt_core_null_object_check(game);
        const Ptr<Object_089E35AC_table> table = entry->method_table;
        GT_LOCAL(u32, text_slot, 4u);
        call_pointer(game, table->path_method, {address_of(text_slot), entry});
        set_shadow_path(game, instance, address_of(text_slot));
        release_string_075(game.rt, game.ctx, text_slot, frame.at(0u));
    }
    return gt_core_holder_destroy(game, &holder);
}

// (self, source): reads a float from `source` into self+0x1E4.
GT_FUNCTION(0x089E4558u, mImageFace_load_tex_blur_y, Void, (Game &game, Ptr<mImageFace> self, u32 source)) {
    read_float_into_1E4_075(game, self, source);
}

// (self, source): reads a float from `source` into self+0x1E4 (same code as 0x089E4558).
GT_FUNCTION(0x089E4854u, mImageFace_load_blur_y, Void, (Game &game, Ptr<mImageFace> self, u32 source)) {
    read_float_into_1E4_075(game, self, source);
}

// Float computed for `self` from the limits of 0x089E4E3C / 0x089E55A8, the count of 0x089E4EC8 (negative: 0) and its
// fields; unless bit 2 of +0x150 is set, the result is adjusted against those limits.
GT_FUNCTION(0x089E55E4u, get_vertical_scroll_offset, Float, (Game &game, Ptr<Object_089699D8> self)) {
    GT_FRAME(0x20u);
    if (signed_of(compute_vertical_cursor_position(game, pointer_cast<Object_089E4EC8>(self))) < 0) {
        return 0.0f;
    }
    const float start = self->source.f14 + static_cast<float>(s16_at(game, self + 0x12Au));
    const float upper = get_height_minus_margins(game, pointer_cast<Object_089E4E3C>(self));
    const float lower = get_total_height(game, self);
    const s32 count = signed_of(compute_vertical_cursor_position(game, pointer_cast<Object_089E4EC8>(self)));
    const float step = self->offset_x;
    const u32 flags = self->source.f0;
    const float offset = psp_mul(step, self->source.f14);
    const float used = psp_mul(start, static_cast<float>(count)) + offset;
    float result = psp_mul(upper, step) - used;
    if ((flags & 4u) == 0u) {
        if (!(upper <= lower)) {
            result = psp_mul(upper - lower, self->vertical_scale);
        } else {
            if (0.0f < result) result = 0.0f;
            if (result + lower < upper) result = upper - lower;
        }
    }
    return result;
}

} // namespace gt::game

