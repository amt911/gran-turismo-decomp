// Functions from 089C4000 on, in address order.
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CA6.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFC.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/render/drawing.hpp"
#include "gt/render/lights.hpp"
#include "gt/render/lists.hpp"
#include "gt/render/matrices.hpp"
#include "gt/render/pixels.hpp"
#include "gt/render/shapes.hpp"
#include "gt/render/textures.hpp"
#include "gt/render/transforms.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x089C40A0u, mManager_the_class, Word, (Game &game)) {
    return g_manager_class;
}

GT_FUNCTION(0x089C40ACu, mManager_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_manager_class = result;
    return result;
}

GT_FUNCTION(0x089C40D0u, mManager_forget_class, Word, (Game &game)) {
    g_manager_class = 0u;
    return ((data_manager_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x089C40DCu, mManager_holder_class, Word, (Game &game)) {
    return mManager_the_class(game);
}

GT_FUNCTION(0x089C40E4u, MManager_registerComponents, Void, (Game &)) {
}

GT_FUNCTION(0x089C40ECu, MManager_setBufferDecryptManager, Void, (Game &)) {
}

GT_FUNCTION(0x089C40F4u, mRenderContextPSP_the_class, Word, (Game &game)) {
    return g_render_context_psp_class;
}

GT_FUNCTION(0x089C4100u, mUpdateContextPSP_the_class, Word, (Game &game)) {
    return g_update_context_psp_class;
}

GT_FUNCTION(0x089C410Cu, mUpdateContextPSP_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_update_context_psp_class = result;
    return result;
}

GT_FUNCTION(0x089C4130u, mUpdateContextPSP_forget_class, Word, (Game &game)) {
    g_update_context_psp_class = 0u;
    return ((data_update_context_psp_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x089C413Cu, mUpdateContextPSP_holder_class, Word, (Game &game)) {
    return mUpdateContextPSP_the_class(game);
}

// mUpdateContextPSP_construct with other constants:
GT_FUNCTION(0x089C4144u, mUpdateContextPSP_construct_2, Void, (Game &game, Ptr<Object_089771F4> self, u32 owner)) {
    {
        GT_FRAME(0x10u);
        mUpdateContext_construct(game, pointer_cast<mUpdateContext>(self), owner);
        self->method_table = pointer_cast<Object_08977320_table>(methods_of_mUpdateContextPSP);
        Class_08CD9588_construct_2(game, address_of(self->f208));
    }
    Class_08CD05F0_construct_2(game, self + 0x240u);
}

// 0x089C4180: 0x0897B108(self); self->[0] = 0x08CCD338; 0x08B22A74(self + 0x208); tail-calls 0x08A187BC(self + 0x240).
GT_FUNCTION(0x089C4180u, mUpdateContextPSP_construct, Void, (Game &game, Ptr<Object_089771F4> self, u32 owner)) {
    {
        GT_FRAME(0x10u);
        mUpdateContext_construct(game, pointer_cast<mUpdateContext>(self), owner);
        self->method_table = pointer_cast<Object_08977320_table>(methods_of_mUpdateContextPSP);
        Class_08CD9588_construct_2(game, address_of(self->f208));
    }
    Class_08CD05F0_construct_2(game, self + 0x240u);
}

// mUpdateContextPSP_configure_and_append_node(this): mUpdateContext_create_and_configure_handle(this), +0x26C = get_table_entry_3(0), then append_object_node_locked(this + 0x208, this + 0x240)
// (tail call).
GT_FUNCTION(0x089C41BCu, mUpdateContextPSP_configure_and_append_node, Void, (Game &game, Ptr<Object_089771F4> self)) {
    {
        GT_FRAME(0x10u);
        (void)mUpdateContext_create_and_configure_handle(game, pointer_cast<mUpdateContext>(self));
        self->f208.light_mutex.channel.node.f8.interrupt_state = get_table_entry_3(game, 0u);
    }
    append_object_node_locked(game, address_of(self->f208), self + 576u);
}

GT_FUNCTION(0x089C41F4u, func_089C41F4, Word, (Game &game, Ptr<Object_089771F4> self)) {
    return mUpdateContext_release_handle_and_clear_list(game, pointer_cast<mUpdateContext>(self));
}

// Collects 23 option flags of a device into one mask and sends it, then sends its 22 signed levels scaled by 1/128.
GT_FUNCTION(0x089C41FCu, mUpdateContextPSP_send_device_flags_and_levels, Word, (Game &game, Ptr<Object_089771F4> self)) {
    GT_FRAME(0x30);
    Class_08CD9588_call_entries_slot_c_locked(game, address_of(self->f208));
    const u32 options = func_08A189A8(game, self + 0x240);
    u32 mask = is_bit_set_2(game, options, 1);
    const auto add = [&](u32 id, u32 bit) {
        if (is_bit_set_2(game, options, id) != 0) mask |= bit;
    };
    add(2, 0x2);
    add(3, 0x4);
    add(4, 0x8);
    add(7, 0x4000);
    add(8, 0x8000);
    add(0xD, 0x10);
    add(0xE, 0x20);
    add(0xF, 0x40);
    add(0x10, 0x80);
    add(0x11, 0x100);
    add(0x12, 0x200);
    add(0x13, 0x400);
    add(0x14, 0x800);
    add(0x15, 0x1000);
    add(0x16, 0x2000);
    add(5, 0x10000);
    add(6, 0x20000);
    add(0xA, 0x40000);
    add(0xB, 0x80000);
    add(0xC, 0x100000);
    add(9, 0x200000);
    add(0, 0x400000);
    func_08977358(game, self, 0, mask);
    const u32 levels = func_08A189B4(game, self + 0x240);
    u32 returned = levels;
    for (u32 i = 0; i != 0x16; ++i) {
        const auto level = static_cast<s16>(get_signed_entry(game, levels, i));
        const u32 result = set_current_value(game, self, 0, i, hot::psp_mul(static_cast<float>(level), 0.0078125f));
        returned = result;
    }
    return returned;
}

GT_FUNCTION(0x089C44A0u, func_089C44A0, Word, (Game &game)) {
    return func_08AFAA04(game);
}

GT_FUNCTION(0x089C44A8u, func_089C44A8, Word, (Game &game, Ptr<Object_089771F4> self, float value)) {
    return mUpdateContext_forward_value_to_target_alternate(game, pointer_cast<mUpdateContext>(self), value);
}

GT_FUNCTION(0x089C44B0u, mUpdateContextPSP_update_active_object, Void, (Game &game, Ptr<Object_089771F4> self, float step)) {
    // Updates the active object once with the frame time, unless paused.
    u32 target = 0u;
    Ptr<Object_089C44B0_object> object = 0u;
    {
        GT_FRAME(0x20u);
        const u32 paused = self->f1B4;
        if (paused != 0u) return;
        object = func_08977260(game, pointer_cast<Object_08977260>(self));
        if (object->active_flag == 0u) {
            return;
        }
        const Ptr<Object_089C44B0_other> other = func_08AFAA04(game);
        call_pointer(game, other->method_table->f18, {other});
        call_pointer(game, object->f0->f160, {object});
        call_pointer(game, object->f0->f16C, {object}, {step});
        target = object->f0->f164;
    }
    call_address(game, target, {object}, {step});
}

GT_FUNCTION(0x089C4558u, func_089C4558, Word, (Game &game, u32 vblank_count)) {
    return render::wait_vblanks(game, vblank_count);
}

GT_FUNCTION(0x089C4560u, mRenderContextPSP_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_render_context_psp_class = result;
    return result;
}

GT_FUNCTION(0x089C4584u, mRenderContextPSP_forget_class, Word, (Game &game)) {
    g_render_context_psp_class = 0u;
    return ((data_render_context_psp_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x089C460Cu, func_089C460C, Word, (Game &game, Ptr<Object_089C460C> self)) {
    return self->f14;
}

// mRenderContextPSP_setup_2d_render_state(): resets the GU state for 2D drawing — states 100..120 on, 109 / 105 off, full colour
// masks, the viewport (render::orthographic with the screen size at 0x08CDE760 / 0x08CDE764, depth 0..100).
GT_FUNCTION(0x089C4614u, mRenderContextPSP_setup_2d_render_state, Void, (Game &game)) {
    {
        GT_FRAME(0x10u);
        (void)render::set_front_face(game, 0u);
        for (const u32 state : {100u, 106u, 2u, 108u, 0x8002u, 111u, 112u, 113u, 116u, 117u, 120u})
            (void)render::disable(game, state);
        (void)render::enable(game, 109u);
        (void)render::enable(game, 105u);
        (void)render::set_colour_written(game, 1u, 1u, 1u, 1u);
        (void)render::set_depth_written(game, 0u);
        (void)render::select_matrices(game, 1u);
        (void)render::load_identity(game);
        (void)render::orthographic(game, 0.0f, g_default_width, g_default_height, 0.0f, 0.0f, 100.0f);
        render::select_matrices(game, 0u);
    }
    render::load_identity(game);
}

// mRenderContextPSP_set_colour_with_scaled_alpha(this, const float rgba[4]): packs rgba scaled by the current entry's width, stores
// it at +0x180 and applies it.
GT_FUNCTION(0x089C46F4u, mRenderContextPSP_set_colour_with_scaled_alpha, Word, (Game &game, Ptr<Object_08809BB0_1> self, u32 rgba)) {
    u32 packed;
    {
        GT_FRAME(0x10u);
        const float width = mRenderContext_get_opacity(game, self);
        packed = pack_color_scaled_alpha(game, rgba, width);
    }
    self->colour_state.f8 = packed;
    return render::set_colour(game, packed);
}

// mRenderContextPSP_draw_stencil_rect(this, const float rect[4], blend): GU sprite state (render::set_stencil_test(1, 128 when blending, 128),
// render::set_stencil_action) and the rect drawn as two vertices of the template at 0x08C8CC30 (render::draw_points(6, ...)).
GT_FUNCTION(0x089C4738u, mRenderContextPSP_draw_stencil_rect, Void, (Game &game, Ptr<Object_08809BB0_1>, Ptr<Vector4> rect, u32 blend_flag)) {
    const bool blend = (blend_flag & 0xFFu) != 0u;
    GT_FRAME(0x50u);
    GT_LOCAL(u32[4], local_0, 0u);
    (void)render::set_stencil_test(game, 1u, blend ? 128u : 0u, 128u);
    (void)render::set_stencil_action(game, 0x8000u, 0x8000u, 0x8023u);
    const float x = rect->x, y = rect->y;
    const float right = x + rect->z, bottom = y + rect->w;
    local_0[0] = std::bit_cast<u32>(x);
    local_0[1] = std::bit_cast<u32>(y);
    local_0[2] = std::bit_cast<u32>(right);
    local_0[3] = std::bit_cast<u32>(bottom);
    for (u32 i = 0; i < 36u; i += 4u) put(game, frame.at(16u + i), word(game, data_08C8CC30 + i));
    (void)render::send_pending(game);
    render::draw_points(game, 6u, frame.at(16u), 2u, address_of(local_0[0]));
}

// func_08B2EFF0 with other constants:
GT_FUNCTION(0x089C4808u, func_089C4808, Word, (Game &game)) {
    return render::disable(game, 0x71u);
}

// Runs the same routine for 0x8002 and then for 0x6F.
GT_FUNCTION(0x089C48B4u, mRenderContextPSP_disable_blend_states, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        render::disable(game, 0x8002u);
    }
    return render::disable(game, 0x6Fu);
}

GT_FUNCTION(0x089C48D4u, func_089C48D4, Word, (Game &game)) {
    return render::enable(game, 0x77u);
}

GT_FUNCTION(0x089C48DCu, func_089C48DC, Word, (Game &game)) {
    return render::disable(game, 0x77u);
}

// mRenderContextPSP_project_rect_to_screen(this, float out[4], const float rect[4]): the rect projected to screen pixels through the
// current GU matrix (render::store_matrix) and screen size (render::get_viewport): x, y, width, height.
GT_FUNCTION(0x089C4990u, mRenderContextPSP_project_rect_to_screen, Void, (Game &game, Ptr<Object_08809BB0_1>, Ptr<Object_089C4990_1> out, Ptr<Vector4> rect)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    (void)render::get_viewport(game, 0u, 0u, address_of(local_0), address_of(local_4));
    (void)render::select_matrices(game, 1u);
    (void)render::store_matrix(game, frame.at(8u));
    (void)render::select_matrices(game, 0u);
    const float y = rect->y, h = rect->w, x = rect->x, w = rect->z;
    const float m5 = float_at(game, frame.at(28u)), m0 = float_at(game, frame.at(8u));
    const float m13 = float_at(game, frame.at(60u)), m12 = float_at(game, frame.at(56u));
    const float bottom = m13 + hot::psp_mul(y + h, m5), top = hot::psp_mul(y, m5) + m13;
    const float right = m12 + hot::psp_mul(x + w, m0), left = hot::psp_mul(x, m0) + m12;
    const float half_h = hot::psp_mul(static_cast<float>(static_cast<s32>(local_4)), 0.5f);
    const float half_w = hot::psp_mul(static_cast<float>(static_cast<s32>(local_0)), 0.5f);
    const float screen_bottom = hot::psp_mul(half_h, 1.0f - bottom), screen_left = hot::psp_mul(half_w, left + 1.0f);
    const float screen_right = hot::psp_mul(half_w, right + 1.0f), screen_top = hot::psp_mul(half_h, 1.0f - top);
    out->left = std::bit_cast<u32>(screen_left);
    out->top = std::bit_cast<u32>(screen_top);
    out->fC = std::bit_cast<u32>(screen_bottom - screen_top);
    out->width = std::bit_cast<u32>(screen_right - screen_left);
}

GT_FUNCTION(0x089C4A90u, func_089C4A90, Void, (Game &)) {
}

GT_FUNCTION(0x089C4A98u, func_089C4A98, Void, (Game &)) {
}

// 0x089C4AA0: first = 0x08B55100(self), stored at *a1; second = 0x08B55108(self), stored at *a2; returns second.
GT_FUNCTION(0x089C4AA0u, mRenderContextPSP_get_screen_size, Word, (Game &game, Ptr<Object_08809BB0_1> self, Ptr<Object_089C4AA0_1> first_out, Ptr<Object_089C4AA0_2> second_out)) {
    GT_FRAME(0x10u);
    const u32 first = render::screen_width(game);
    first_out->first_size = first;
    const u32 second = render::screen_height(game);
    second_out->second_size = second;
    return second;
}

GT_FUNCTION(0x089C4ADCu, func_089C4ADC, Void, (Game &)) {
}

GT_FUNCTION(0x089C4AE4u, func_089C4AE4, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x089C4AECu, func_089C4AEC, Void, (Game &)) {
}

GT_FUNCTION(0x089C4AF4u, func_089C4AF4, Void, (Game &)) {
}

// Increments the counter at +0x25C.
GT_FUNCTION(0x089C4AFCu, func_089C4AFC, Word, (Game &game, Ptr<Object_08809BB0_1> object)) {
    const u32 count = word(game, object + 0x25Cu) + 1u;
    put(game, object + 0x25Cu, count);
    return count;
}

// Counts +0x25C down, never below 0.
GT_FUNCTION(0x089C4B0Cu, func_089C4B0C, Word, (Game &game, Ptr<Object_08809BB0_1> self)) {
    const s32 next = static_cast<s32>(word(game, self + 0x25Cu) - 1u);
    const u32 value = next > 0 ? static_cast<u32>(next) : 0u;
    put(game, self + 0x25Cu, value);
    return value;
}

GT_FUNCTION(0x089C4B98u, func_089C4B98, Void, (Game &)) {
}

GT_FUNCTION(0x089C4BA0u, func_089C4BA0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x089C4BA8u, func_089C4BA8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x089C4C18u, func_089C4C18, Void, (Game &)) {
}

// 0x089C4C20 (a0/attribute inputs, a2 = output): build the 0x3C-byte record 0x08B10204 returns with mode 1,
// copy it into the frame, and when the first word is zero store the +0x10 word at a2 and return the
// +0x20 word (0 otherwise).
GT_FUNCTION(0x089C4C20u, load_file_data_and_size, Word, (Game &game, u32, u32 attribute, Ptr<u32> output)) {
    GT_FRAME(0x90u);
    *output = 0u;
    request_file_with_zero_pair_2(game, frame.at(0x40), attribute, 1u);
    u32 source = frame.at(0x40);
    u32 dest = frame.at(0);
    const u32 source_end = frame.at(0x70);
    for (; source != source_end; source += 0x10u, dest += 0x10u) {
        put(game, dest, word(game, source));
        put(game, dest + 4u, word(game, source + 4u));
        put(game, dest + 8u, word(game, source + 8u));
        put(game, dest + 0xCu, word(game, source + 0xCu));
    }
    put(game, dest + 8u, word(game, source + 8u));
    put(game, dest, word(game, source));
    put(game, dest + 4u, word(game, source + 4u));
    Ptr<Object_0880D054_2> result = 0u;
    if (word(game, frame.at(0)) == 0u) {
        *output = word(game, frame.at(0x10));
        result = word(game, frame.at(0x20));
    }
    return result;
}

// func_089C4CC4(this, x): libc_strncpy(this + 0x60, x, 32) (tail call).
GT_FUNCTION(0x089C4CC4u, func_089C4CC4, Void, (Game &game, Ptr<Object_089C4CC4> self, Ptr<u8> src)) {
    libc_strncpy(game, address_of(self->string_buffer), src, 32u);
}

// Static constructors and destructors of one translation unit.
GT_FUNCTION(0x089C4CD0u, init_static_objects, Word, (Game &game, u32 initialize, u32 priority)) {
    if (initialize == 1u) {
        if (priority != 0xFFFFu) return 0xFFFFu;
        {
            GT_FRAME(0x10u);
            ClassRecord_enlist(game, &g_static_class_record_3, text_08CA630C, 0x80u, 0x089C40ACu, 0x089C79E4u, 0x089C40D0u);
            LightMutex_create(game, &g_entries_mutex);
            ClassRecord_enlist(game, &g_static_class_record_2, text_08CA6318, 0x4D0u, 0x089C410Cu, 0x089C85A0u, 0x089C4130u);
        }
        return ClassRecord_enlist(game, &g_static_class_record_1, text_08CA632C, 0x260u, 0x089C4560u, 0x089C8674u, 0x089C4584u);
    }
    if (initialize != 0u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    return LightMutex_delete_mutex(game, &g_entries_mutex);
}

GT_FUNCTION(0x089C4DD8u, func_089C4DD8, Word, (Game &game, Ptr<Object_089C4DD8> self)) {
    return self->f38;
}

GT_FUNCTION(0x089C4FD4u, func_089C4FD4, Word, (Game &game, Ptr<Object_089C4FD4> self)) {
    return self->f30.f8;
}

// mRenderContextPSP_draw_children_into_stencil(this): when the list +0x12C..+0x130 is not empty, draws mRenderContext_draw_visible_children(this) with GU
// state 113 off (render::set_colour_written(0, 0, 0, 0) masks), then restores it: masks (1, 1, 1, 1), state 113,
// render::set_stencil_test(2, 0, 128) and render::set_stencil_action(0x8000, 0x8000, 0x8000).
GT_FUNCTION(0x089C507Cu, mRenderContextPSP_draw_children_into_stencil, Void, (Game &game, Ptr<Object_08809BB0_1> self)) {
    if (self->widget_list.f0 == self->widget_list.f4) {
        return;
    }
    {
        GT_FRAME(0x10u);
        (void)render::set_colour_written(game, 0u, 0u, 0u, 0u);
        (void)render::enable(game, 113u);
        (void)mRenderContext_draw_visible_children(game, pointer_cast<Object_089A8CA8>(self));
        (void)render::disable(game, 113u);
        (void)render::set_colour_written(game, 1u, 1u, 1u, 1u);
        (void)render::enable(game, 113u);
        render::set_stencil_test(game, 2u, 0u, 128u);
    }
    render::set_stencil_action(game, 0x8000u, 0x8000u, 0x8000u);
}

// Whether both counts of the block at +0x188 are positive.
GT_FUNCTION(0x089C5120u, mRenderContextPSP_has_positive_counts, Word, (Game &game, Ptr<Object_08809BB0_1> object)) {
    const Ptr<Object_08AFA5C0> block = object + 0x188u;
    u32 result = 0u;
    if (static_cast<s32>(block->picture[0u].f4) > 0 && static_cast<s32>(block->picture[0u].f8) > 0) result = 1u;
    return result;
}

// mRenderContextPSP_update_textured_picture(self): self[0x25C] <= 0: v0 = self[0x18C]; when that is above 0 (signed) reset_and_free_textured_picture(self + 0x188) runs and v0 is its answer. Otherwise o = func_08AFAA04(self), (w, h) = (o[0x18], o[0x1C]): reset_and_free_textured_picture(self + 0x188), create_textured_picture(self + 0x188, w, h, o[0xC], 0, 0), the slot 0x24 of o fills 0x88 bytes at sp + 0x90 (a0 = sp + 0x90, a1 = o), which are copied to sp + 0 and given to render::use_texture(sp);
// render::enable(2), render::disable(0x6D), render::set_colour_from(1.0f x4), call_virtual_with_zero(self + 0x188), subdivide_pairs_2(f12..f19 = 0, 0, (float)w, (float)h, 0, 0, (float)w, (float)h), render::enable(0x6D), render::disable(2), the slot 0x18 of o, q = apply_picture_size(self + 0x188, 0) and q[8] = (float)(int)self[0x18C] * 2^-9, q[0xC] = (float)(int)self[0x190] * 2^-9; v0 = q.
// Branches the compared cases do not take (checked against the asm by hand, branch targets and delay slots included): see the PR.
GT_FUNCTION(0x089C54B8u, mRenderContextPSP_update_textured_picture, Word, (Game &game, Ptr<Object_08809BB0_1> self)) {
    GT_FRAME(0x140u);
    if (signed_of(word(game, self + 0x25Cu)) <= 0) {
        const u32 pending = word(game, self + 0x18Cu);
        u32 result = pending;
        if (signed_of(pending) > 0) (void)(result = reset_and_free_textured_picture(game, self + 0x188u));
        return result;
    }
    const Ptr<Object_08AFA5C0> block = self + 0x188u;
    const Ptr<Object_089C54B8_object> object = func_08AFAA04(game);
    const u32 width = object->width;
    const u32 height = object->f1C;
    reset_and_free_textured_picture(game, block);
    create_textured_picture(game, block, width, height, object->fC, 0u, 0u);
    call_pointer(game, object->method_table->f24, {frame.at(0x90u), object});
    for (u32 offset = 0u; offset != 0x88u; offset += 4u) put(game, frame.at(offset), word(game, frame.at(0x90u + offset)));
    render::use_texture(game, frame.at(0u));
    render::enable(game, 2u);
    render::disable(game, 0x6Du);
    render::set_colour_from(game, 1.0f, 1.0f, 1.0f, 1.0f);
    call_virtual_with_zero(game, block);
    const float fw = static_cast<float>(signed_of(width));
    const float fh = static_cast<float>(signed_of(height));
    subdivide_pairs_2(game, 0.0f, 0.0f, fw, fh, 0.0f, 0.0f, fw, fh);
    render::enable(game, 0x6Du);
    render::disable(game, 2u);
    call_pointer(game, object->method_table->f18, {object});
    const Ptr<Object_089C54B8_q> q = apply_picture_size(game, block);
    const float scale = std::bit_cast<float>(0x3B000000u);
    q->f8 = hot::psp_mul(static_cast<float>(signed_of(block->picture[0u].f4)), scale);
    q->fC = hot::psp_mul(static_cast<float>(signed_of(block->picture[0u].f8)), scale);
    return q;
}

// open_popup_list_if_closed with other constants:
GT_FUNCTION(0x089C5664u, mUpdateContextPSP_save_previous_values_once, Word, (Game &game, Ptr<Object_089771F4> self)) {
    const u32 result = self->f1B4;
    if (result != 0u) return result;
    return save_previous_values(game, self);
}

// 0x089C5680 (a0 = object, a1 = value): builds a value at sp (0x08A12E38), passes it to the virtual at +0x1C of the
// object it holds (with a1 = value), reports the pair through 0x089C160C(object, sp), releases sp; v0 = a0.
GT_FUNCTION(0x089C5680u, build_and_report_held_value, Void, (Game &game, u32 self, u32 value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    create_and_attach_block(game, address_of(local_0));
    const u32 object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0x1Cu, {object, value});
    func_089C160C(game, self, address_of(local_0));
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x089C5700u, func_089C5700, Void, (Game &game, Ptr<Object_089C5700> self)) {
    const u32 value = &g_empty_string_table;
    self->f0 = value;
}

GT_FUNCTION(0x089C5718u, func_089C5718, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x089C5720u, func_089C5720, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x089C5728u, func_089C5728, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x089C5730u, func_089C5730, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x089C5738u, mManager_take_if_class, Word, (Game &game, u32 out, Ptr<Object_089C5738_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mManager_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x089C57A4u, mManager_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_089C57A4_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = mManager_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x089C5850u, mManager_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mManager_take_or_empty(game, out, source);
}

// 0x089C5890 (a0, a1 = object): 0x08A76AB4(a0, 0x08CF6ED8); tail 0x089C57A4(a0, a1).
GT_FUNCTION(0x089C5890u, mManager_holder_from_2, Word, (Game &game, Ptr<u32> object, u32 second)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, object, &g_empty_holder);
    }
    return mManager_take_or_empty(game, object, second);
}

GT_FUNCTION(0x089C59E8u, mUpdateContextPSP_holder_from, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        func_08977ADC(game, self, &g_empty_holder);
    }
    return mUpdateContextPSP_take_or_empty(game, self, argument_value);
}

// unload_and_remove_entry(this, holder, flag): with flag, the virtual +0x154 of the object *holder (this) (gt_core_null_object_check(message) when null); clear_caches_recursively(the
// object *holder), then remove_registry_entry_by_key(the object this +0x3C, func_08A7BCC0(the object *holder)) (tail call).
GT_FUNCTION(0x089C5A28u, unload_and_remove_entry, Void, (Game &game, Ptr<Object_089C4FD4> self, Ptr<Object_089C5A28_1> holder, u32 flag)) {
    u32 target;
    u32 value;
    {
        GT_FRAME(0x10u);
        if ((flag & 255u) != 0u) {
            const Ptr<Object_08808D54> object = holder->f0;
            if (object == 0u) (void)gt_core_null_object_check(game);
            call_pointer(game, object->method_table->f154, {object, self});
        }
        (void)clear_caches_recursively(game, pointer_cast<Object_089675A0>(holder->f0));
        target = self->f30.fC;
        if (target == 0u) (void)gt_core_null_object_check(game);
        const Ptr<Object_08808D54> object = holder->f0;
        if (object == 0u) (void)gt_core_null_object_check(game);
        value = func_08A7BCC0(game, object);
    }
    remove_registry_entry_by_key(game, target, value);
}

// 0x089C5AD8 (a0 = object whose list head is at +0x54 and whose end node is +0x4C, a1 = pointer to a key): under the
// global lock 0x08CF4E98 the list is walked from the head; each node's +0x14 is asked through 0x089F0B0C (a hit answers
// 0x089F0B28 on it) and the walk goes on through 0x08B5F100 until the end node, which answers 0. v0 = the answer
// (0 when nothing matched); the unlock 0x08B3457C comes last.
GT_FUNCTION(0x089C5AD8u, find_value_in_entries, Word, (Game &game, Ptr<Object_089C5AD8> self, Ptr<Object_089A33F0_1> key)) {
    GT_FRAME(0x20u);
    gt_libc_page_heap_heap_lock(game, &g_entries_mutex);
    const u32 end = self + 0x4Cu;
    Ptr<Object_089C5AD8_cursor> cursor = self->f54;
    u32 result = 0u;
    while (cursor != end) {
        const u32 value = cursor->f14;
        if (value == 0u) gt_core_null_object_check(game);
        if (contains_key(game, value, key->key) != 0u) {
            const u32 found = cursor->f14;
            if (found == 0u) gt_core_null_object_check(game);
            result = func_089F0B28(game, found, key->key);
            break;
        }
        cursor = tree_increment(game, pointer_cast<Object_08B5F100>(cursor));
    }
    gt_libc_page_heap_heap_unlock(game, &g_entries_mutex);
    return result;
}

// 0x089C5BB8 (a0 = destination, a1 = source): build the wrapper at sp+8, the handle at sp, then
// pass both to 0x08A9D890, release the handle, release the source and the wrapper.
GT_FUNCTION(0x089C5BB8u, require_script_for_source, Void, (Game &game, u32 destination, Ptr<Object_089B3448> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_08A9C1C0_3, wrapper_slot, 8u);
    const u32 value = get_live_attached_object(game, pointer_cast<Object_08A7BDBC>(source));
    local_4 = value;
    func_08A7C0E0(game, &wrapper_slot.f0, address_of(local_4));
    acquire_initialized_instance(game, address_of(local_0));
    const Ptr<Object_08A9BED4> handle = local_0;
    if (handle == 0u) gt_core_null_object_check(game);
    require_script(game, handle, destination, &wrapper_slot);
    gt_core_holder_destroy(game, &local_0);
    validate_tree_2(game, source);
    gt_core_holder_destroy(game, &wrapper_slot.f0);
}

GT_FUNCTION(0x089C5C58u, func_089C5C58, Word, (Game &game, u32 target, u32 source)) {
    return func_08977ADC(game, target, source);
}

GT_FUNCTION(0x089C5C60u, func_089C5C60, Word, (Game &game, u32 target, u32 source)) {
    return func_08977ADC(game, target, source);
}

GT_FUNCTION(0x089C5C68u, func_089C5C68, Word, (Game &game, u32 target, u32 source)) {
    return func_08977AEC(game, target, source);
}

GT_FUNCTION(0x089C5C70u, func_089C5C70, Word, (Game &game, u32 target, u32 source)) {
    return func_08977AEC(game, target, source);
}

GT_FUNCTION(0x089C5C78u, mUpdateContextPSP_holder_from_2, Void, (Game &game, u32 out, u32 source)) {
    func_08977ADC(game, out, &g_empty_holder);  // a holder that holds nothing
    mUpdateContextPSP_take_or_empty(game, out, source);
}

// --- 0x089C5CB8: MManager::finishProject (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x089C5CB8u, MManager_finishProject, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    mManager_holder_from(game, &holder, source);
                                    const Ptr<Object_089C4FD4> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    clear_all_bits_2(game, object + 0u);
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

// get_project_value_by_name(this, other, x) -> this: mProject_new_object(...), then lookup_named_value_by_key(the object at other's +0x3C, this, &local) with a
// local made by set_interned_name(&local, x), released by Symbol_release.
GT_FUNCTION(0x089C5D04u, get_project_value_by_name, Void, (Game &game, Ptr<u32> self, Ptr<Object_089C5D04_1> other, u32 x)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69654, local_0, 0u);
    (void)mProject_new_object(game, self);
    const u32 object = other->f3C;
    if (object == 0u) (void)gt_core_null_object_check(game);
    (void)set_interned_name(game, &local_0, x);
    (void)lookup_named_value_by_key(game, object, self, address_of(local_0));
    (void)Symbol_release(game, &local_0.name);
}

// MManager_unloadProject(_, _, n, x): with n > 0: mManager_holder_from(&a, ...), mProject_holder_from(&b, x); the flag is 1, or for n == 2 the virtual +0x30 of the object x +0x4
// (gt_core_null_object_check(message) when null; it also replaces the object); unload_and_remove_entry(object, &b, flag); both locals released.
GT_FUNCTION(0x089C5D80u, MManager_unloadProject, Void, (Game &game, u32, u32 source, u32 n, Ptr<Object_089C5D80_3> x)) {
    if (static_cast<s32>(n) <= 0) return;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_089C5A28_1, local_4, 4u);
    u32 flag = 1u;
    (void)mManager_holder_from(game, &local_0, source);
    (void)mProject_holder_from(game, address_of(local_4), x);
    Ptr<Object_089C4FD4> object = local_0;
    if (n == 2u) {
        const u32 second = x->f4;
        if (second == 0u) (void)gt_core_null_object_check(game);
        flag = call_virtual(game, second, 0x30u, {second}).v0;
        object = local_0;
    }
    if (object == 0u) (void)gt_core_null_object_check(game);
    (void)unload_and_remove_entry(game, object, &local_4, flag);
    (void)gt_core_holder_destroy(game, pointer_cast<u32>(&local_4));
    (void)gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x089C649Cu, func_089C649C, Void, (Game &game, Ptr<Object_089C4FD4> self)) {
    GT_FRAME(0x50u);
    const u32 tree = frame.at(0x8u);
    const u32 header = frame.at(0xCu);
    GT_LOCAL(u32, ref, 4u);
    GT_LOCAL(u32, empty, 0u);
    Ptr<Object_08808D54> registry = self->f30.fC;
    put(game, frame.at(0x1Cu), 0u);
    put(game, header, 0u);
    put(game, frame.at(0x10u), 0u);
    put(game, frame.at(0x14u), header);
    put(game, frame.at(0x18u), header);
    if (registry == 0u) gt_core_null_object_check(game);
    insert_entries_under_lock(game, registry, tree);
    Ptr<Object_089C649C_node> node = word(game, frame.at(0x14u));
    if (node != header) {
        do {
            mProject_new_object(game, &ref);
            const Ptr<Object_089C649C_value> value = node->f14;
            if (value == 0u) gt_core_null_object_check(game);
            const u32 method = value->method_table->f1C;
            Holder_make_empty(game, address_of(empty));
            call_address(game, method, {value, address_of(ref), address_of(empty)});
            gt_core_holder_destroy(game, &empty);
            const Ptr<Object_089C649C_made> made = ref;
            if (made == 0u) gt_core_null_object_check(game);
            const Ptr<Object_089C649C_made_table> made_table = made->method_table;
            const u32 argument_value = func_089C4FD4(game, self);
            call_address(game, made_table->f15C, {made, argument_value});
            node = tree_increment(game, pointer_cast<Object_08B5F100>(node));
            gt_core_holder_destroy(game, &ref);
        } while (node != header);
    }
    const u32 last = self->f30.f8;
    if (last == 0u) gt_core_null_object_check(game);
    call_virtual(game, last, 0x130u, {last});
    erase_subtree(game, tree, word(game, frame.at(0x10u)));
}

// query_items_for_key(this, const key *k, bool *flag, int *value) -> the first answer (func_089F0B04) of the items
// in this's map (+0x4C, first +0x54) for k, under the lock 0x08CF4E98; 0 when none answers.
GT_FUNCTION(0x089C6610u, query_items_for_key, Word, (Game &game, Ptr<Object_089C6610> self, Ptr<Object_089C6610_1> key, Ptr<u8> flag, Ptr<u32> value)) {
    constexpr u32 kLock = &g_entries_mutex;
    GT_FRAME(0x30u);
    (void)gt_libc_page_heap_heap_lock(game, kLock);
    *value = 0u;
    *flag = 0u;
    u32 answer = 0u;
    for (Ptr<Object_089C6610_node> node = self->root; node != self + 76u; node = tree_increment(game, pointer_cast<Object_08B5F100>(node))) {
        const u32 item = node->item;
        if (item == 0u) (void)gt_core_null_object_check(game);
        answer = func_089F0B04(game, item, key->key_value, flag, pointer_cast<Object_089F0B04_3>(value));
        if (answer != 0u) break;
    }
    (void)gt_libc_page_heap_heap_unlock(game, kLock);
    return answer;
}

// 0x089C677C (a0 = this, a1 = pointer to a key): under the lock 0x08CF4E98 (0x08B344E0 / 0x08B3457C), the list at +0x4C
// (first node at +0x54, next through 0x08B5F100) is searched for a node whose object (+0x14; null asserts with 0x08CA638C)
// accepts the key through 0x089F0B0C; v0 = 1 when one does, else 0.
GT_FUNCTION(0x089C677Cu, has_key_in_entries, Word, (Game &game, Ptr<Object_089C677C> self, Ptr<Object_089A32C4_1> key)) {
    GT_FRAME(0x20u);
    const u32 sentinel = self + 0x4Cu;
    gt_libc_page_heap_heap_lock(game, &g_entries_mutex);
    Ptr<Object_089C677C_node> node = self->f54;
    u32 found = 0u;
    if (node != sentinel) {
        for (;;) {
            const u32 object = node->f14;
            if (object == 0u) gt_core_null_object_check(game);
            if (contains_key(game, object, key->string_rep) != 0u) {
                found = 1u;
                break;
            }
            node = tree_increment(game, pointer_cast<Object_08B5F100>(node));
            if (node == sentinel) break;
        }
    }
    gt_libc_page_heap_heap_unlock(game, &g_entries_mutex);
    return found;
}

// mUpdateContextPSP_create_render_context(x) -> a new 608-byte object (allocate_memory(608, 4)) constructed by mRenderContextPSP_construct(object, x).
GT_FUNCTION(0x089C6844u, mUpdateContextPSP_create_render_context, Word, (Game &game, Ptr<Object_089771F4> x)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08809BB0_1> object = allocate_memory(game, 608u, 4u);
    (void)mRenderContextPSP_construct(game, object, x);
    return object;
}

GT_FUNCTION(0x089C688Cu, func_089C688C, Void, (Game &game, Ptr<Object_089C4FD4> self)) {
    GT_FRAME(0x50u);
    const u32 tree = frame.at(0x8u);
    const u32 header = frame.at(0xCu);
    GT_LOCAL(u32, ref, 4u);
    GT_LOCAL(u32, empty, 0u);
    u32 first = self->f30.f8;
    if (first == 0u) gt_core_null_object_check(game);
    call_virtual(game, first, 0x12Cu, {first});
    Ptr<Object_08808D54> registry = self->f30.fC;
    put(game, frame.at(0x1Cu), 0u);
    put(game, header, 0u);
    put(game, frame.at(0x10u), 0u);
    put(game, frame.at(0x14u), header);
    put(game, frame.at(0x18u), header);
    if (registry == 0u) gt_core_null_object_check(game);
    insert_entries_under_lock(game, registry, tree);
    Ptr<Object_089C688C_node> node = word(game, frame.at(0x14u));
    if (node != header) {
        do {
            mProject_new_object(game, &ref);
            const Ptr<Object_089C688C_value> value = node->f14;
            if (value == 0u) gt_core_null_object_check(game);
            const u32 method = value->method_table->f1C;
            Holder_make_empty(game, address_of(empty));
            call_address(game, method, {value, address_of(ref), address_of(empty)});
            gt_core_holder_destroy(game, &empty);
            const Ptr<Object_089C688C_made> made = ref;
            if (made == 0u) gt_core_null_object_check(game);
            const Ptr<Object_089C688C_made_table> made_table = made->f0;
            const u32 argument_value = func_089C4FD4(game, self);
            call_address(game, made_table->f158, {made, argument_value});
            node = tree_increment(game, pointer_cast<Object_08B5F100>(node));
            gt_core_holder_destroy(game, &ref);
        } while (node != header);
    }
    erase_subtree(game, tree, word(game, frame.at(0x10u)));
}

// 0x089C6A58 (a0 = an object): installs the vtable 0x08CCD338, destroys the member at +0x240 through its first vtable
// word (unless it is empty or the end marker at +0x4D0), 0x08B22AF0(object + 0x208), tail call 0x08978B04(object).
GT_FUNCTION(0x089C6A58u, mUpdateContextPSP_destroy, Word, (Game &game, Ptr<Object_089771F4> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = pointer_cast<Object_08977320_table>(methods_of_mUpdateContextPSP);
        const Ptr<Object_08A18764> member = self + 0x240u;
        if (member != 0u && member != self + 0x4D0u) {
            const Ptr<Object_089C69FC_table> inner = member->method_table;
            const u32 target = inner->callback;
            low_word_before(game, inner); call_address(game, target, {member});
        }
        Class_08CD9588_destroy(game, address_of(self->f208));
    }
    return release_update_context_reference(game, pointer_cast<mUpdateContext>(self));
}

// ---- the member-only destructors ----
GT_FUNCTION(0x089C6B20u, mRenderContextPSP_destroy_2, Word, (Game &game, Ptr<Object_08809BB0_1> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = pointer_cast<Object_08988F44_answer>(methods_of_mRenderContextPSP);
        Class_08CD77F0_destroy(game, self + 0x188u);
    }
    return destroy_render_context_vectors(game, pointer_cast<Object_089A8CA8>(self));
}

// ---- the member-only destructors ----
GT_FUNCTION(0x089C6B58u, mRenderContextPSP_destroy, Word, (Game &game, Ptr<Object_08809BB0_1> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = pointer_cast<Object_08988F44_answer>(methods_of_mRenderContextPSP);
        Class_08CD77F0_destroy(game, self + 0x188u);
    }
    return destroy_render_context_vectors(game, pointer_cast<Object_089A8CA8>(self));
}

// 0x089C6B90 (a0 = object): vtable 0x08CCD190 stored at +0, 0x08AFB0F8(object + 0x188), 0x089AE074(object), then a tail
// call of 0x08A5BC54(object, 0x260, 4).
GT_FUNCTION(0x089C6B90u, mRenderContextPSP_destroy_and_free, Void, (Game &game, Ptr<Object_08809BB0_1> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = pointer_cast<Object_08988F44_answer>(methods_of_mRenderContextPSP);
        Class_08CD77F0_destroy(game, self + 0x188u);
        destroy_render_context_vectors(game, pointer_cast<Object_089A8CA8>(self));
    }
    free_memory(game, self);
}

// 0x089C7090(target): a value object at frame +8 (message 0x08CA63A0) unwrapped by func_089C4FD4 whose word goes into
// the argument word at frame +0, func_08977AE4 builds the value object at frame +4 from it, which the target receives;
// then both temporaries are destroyed.
GT_FUNCTION(0x089C7090u, MManager_getUpdateContext, Word, (Game &game, u32 target, u32 source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, outer, 8u);
    GT_LOCAL(u32, inner, 4u);
    mManager_holder_from(game, &outer, source);
    u32 value = outer;
    if (value == 0u) gt_core_null_object_check(game);
    value = func_089C4FD4(game, value);
    local_0 = value;
    func_08977AE4(game, &inner, address_of(local_0));
    {
        if (target != address_of(inner)) gt_core_holder_reset(game, target, inner);
        gt_core_holder_destroy(game, &inner);
    }
    return gt_core_holder_destroy(game, &outer);
}

// get_value_clone_by_key(out, a, b) -> out: emptied (func_089BAC3C with kLookupTable), then, when find_cached_record_by_key(a,
// b) finds a record, its +0x4 object as a value (clone_with_weak_references).
GT_FUNCTION(0x089C719Cu, get_value_clone_by_key, Void, (Game &game, Ptr<u32> out, Ptr<Object_089C7128> a, u32 b)) {
    constexpr u32 kLookupTable = &g_empty_holder;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)func_089BAC3C(game, out, kLookupTable);
    const Ptr<Object_089C719C_record> record = find_cached_record_by_key(game, a, b);
    if (record != 0u) {
        const Ptr<Object_089BA9E4_1> object = record->f4;
        if (object == 0u) (void)gt_core_null_object_check(game);
        (void)clone_with_weak_references(game, pointer_cast<Object_089BB3E8>(&local_0), object);
        if (out != address_of(local_0)) (void)gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), local_0);
        (void)gt_core_holder_destroy(game, &local_0);
    }
}

GT_FUNCTION(0x089C7234u, get_widget_by_name, Void, (Game &game, u32 self, Ptr<Object_089C7128> context, u32 name)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_0880B184_2, local_0, 0u);
    (void)get_value_clone_by_key(game, &local_0.f0, context, name);
    (void)mWidget_holder_from(game, self, &local_0);
    gt_core_holder_destroy(game, &local_0.f0);
}

// 0x089C7274 (self = object, key = key): 0x089C7128(self, key) answers an entry; v0 = its word +0, 0 when null.
GT_FUNCTION(0x089C7274u, lookup_entry_word_by_key, Word, (Game &game, Ptr<Object_089C7128> self, u32 key, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_089C7274_found> found = find_cached_record_by_key(game, self, key);
    u32 value = 0u;
    if (found != 0u) value = found->f0;
    return value;
}

// 0x089C72A0 (a0 = owner, a1 = key): when the pointer at +0x2C is set, 0x08C00C10(key) selects a node and a result other
// than that node's +4 base comes back as +0x14; otherwise 0x08C00C10(owner+0x14, key) searches the inline container and
// its result +0x14 is the answer, or 0 when the result is the +0x18 slot.
GT_FUNCTION(0x089C72A0u, find_manager_record_by_key, Word, (Game &game, Ptr<mManager> owner, u32 key)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> node = owner->map.string_tree.entry.key;
    if (node != 0u) {
        const u32 found = func_08C00C10(game, node, key);
        if (found != owner->map.string_tree.entry.key + 4u) {
            return found + 0x14u;
        }
    }
    const u32 found = func_08C00C10(game, address_of(owner->map), key);
    return found == owner + 0x18u ? 0u : found + 0x14u;
}

// 0x089C7F40 (a0 = the object, handle = a pointer; v0 = the last call's): word(handle) (a null one calls the assert
// 0x08A5BB7C(0x08CA65FC)) gives the list head at +0x44; each node's children at +0xC (stepping by +0x54) are walked: the
// handle +0xC is filled by 0x08A77444(handle, child), 0x089BB3A8(handle +0x10, handle) and released (0x08A5B9EC); the
// object's member +0x40 (a null one calls 0x08A5BB7C(0x08CA6384)) and the +0x10 target (a null one calls
// 0x08A5BB7C(0x08CA6444)) are read, 0x08A7BCC0(that target) and 0x089BAC2C(handle +8, handle +0x10) run, then
// 0x08C00A44(member, key, handle +8) and the handle +8 is released; 0x08B85EB8(text +4, 0x08C8CC2C, byte +1) and
// 0x089C79F0(object, 0x22, the +0x10 target, text) run, the text block is freed (0x08B60804, then 0x08B8542C(scratch)
// when it does not report a positive count) unless its base is 0x08D74FD0, and the handle +0x10 is released. Nodes step
// by +0x18.
GT_FUNCTION(0x089C7F40u, define_and_register_prototypes, Void, (Game &game, Ptr<mManager> object, Ptr<Object_089C7F40_1> handle)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08A77444, first, 0xCu);
    GT_LOCAL(u32, second, 8u);
    GT_LOCAL(u32, third, 0x10u);
    GT_LOCAL(u32, text, 4u);
    const Ptr<Object_089C7F40_holder> holder = handle->holder;
    if (holder == 0u) gt_core_null_object_check(game);
    Ptr<Object_089C7F40_node> node = holder->first_node;
    while (node != 0u) {
        Ptr<Object_089C7F40_child> child = node->first_child;
        while (child != 0u) {
            clone_object(game, &first, pointer_cast<Object_08A77444_1>(child));
            mNode_holder_from(game, address_of(third), address_of(first));
            gt_core_holder_destroy(game, pointer_cast<u32>(&first));
            const Ptr<Object_08808D54> member = object->class_list;
            if (member == 0u) gt_core_null_object_check(game);
            const Ptr<Object_08808D54> entry = third;
            if (entry == 0u) gt_core_null_object_check(game);
            const u32 key = func_08A7BCC0(game, entry);
            func_089BAC2C(game, address_of(second), address_of(third));
            define_value_under_key(game, member, key, address_of(second));
            gt_core_holder_destroy(game, &second);
            const Ptr<Object_08808D54> value = third;
            String_from_text(game, pointer_cast<Object_08B85EB8>(&text), table_08C8CC2C, frame.at(0x1u));
            register_tree_by_path(game, object, 0x22u, value, &text);
            const u32 block = text;
            const u32 base = block - 0xCu;
            if (base != &g_empty_string_sentinel && static_cast<s32>(exchange_and_add(game, block - 0x4u, 0xFFFFFFFFu)) <= 0)
                String_free_block(game, base);
            gt_core_holder_destroy(game, &third);
            child = child->f54;
        }
        node = node->next;
    }
}

} // namespace gt::game
