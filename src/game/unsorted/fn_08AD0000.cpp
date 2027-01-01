// Functions from 08AD0000 on, in address order.
#include "gt/globals/08C90.hpp"
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CD6.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/modules.hpp"
#include "gt/render/drawing.hpp"
#include "gt/render/lists.hpp"
#include "gt/render/matrices.hpp"
#include "gt/render/pixels.hpp"
#include "gt/render/shapes.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// func_08AD0018(this): +0x60 = 0, then start_once(this) (tail call).
GT_FUNCTION(0x08AD0018u, func_08AD0018, Void, (Game &game, Ptr<Object_08A1AA24> self)) {
    put(game, self + 96u, 0u);
    start_once(game, self);
}

GT_FUNCTION(0x08AD0020u, func_08AD0020, Void, (Game &)) {
}

// Virtual call through slot +0x54 with the word at object+4.
GT_FUNCTION(0x08AD0038u, func_08AD0038, Word, (Game &game, Ptr<Object_08AD0038> self, Ptr<Object_08AD0038_1> object)) {
    const Ptr<Object_08AD0038_vtable> vtable = self->f0;
    const u32 method = vtable->method;
    const u32 argument_value = object->f4;
    low_word_before(game, vtable);
    return call_address(game, method, {self, argument_value}).v0;
}

GT_FUNCTION(0x08AD0048u, func_08AD0048, Void, (Game &)) {
}

GT_FUNCTION(0x08AD0050u, func_08AD0050, Void, (Game &)) {
}

// count_request_and_dispatch(this): counts a request (+0x60, under RecursiveLock_acquire / RecursiveLock_release on this + 4); the first
// two go to dispatch_virtual_by_flag(this), from the fifth on to dispatch_late_request_under_lock(this).
GT_FUNCTION(0x08AD0058u, count_request_and_dispatch, Void, (Game &game, Ptr<Object_08ABFAB8> self)) {
    u32 count;
    bool late = false;
    {
        GT_FRAME(0x10u);
        (void)RecursiveLock_acquire(game, address_of(self->lock));
        count = word(game, self + 0x60u);
        if (count != 0u) {
            late = static_cast<s32>(count + 1u) >= 5;
            put(game, self + 0x60u, count + 1u);
        }
        RecursiveLock_release(game, address_of(self->lock));
    }
    if (static_cast<s32>(count) < 2) dispatch_virtual_by_flag(game, self);
    else if (late) dispatch_late_request_under_lock(game, self);
}

// Class_08CD6B88_construct_2(this): constructor — base Class_08CD6450_construct_2(this, 0x08D77204, 0x08D771D0), vtable 0x08CD6B88,
// +0x60 = 0.
GT_FUNCTION(0x08AD023Cu, Class_08CD6B88_construct_2, Void, (Game &game, Ptr<Object_08ACFF80> self)) {
    {
        GT_FRAME(0x10u);
        (void)Class_08CD6450_construct_2(game, pointer_cast<Object_08A1AA24>(self), table_screen_frame_callbacks, &g_screen_frame_entries);
    }
    self->method_table = methods_08CD6B88;
    self->f60 = 0u;
}

// set_pending_flag(this): RecursiveLock_acquire(this + 4), the word +0x60 = 1 when it was 0, then RecursiveLock_release(this + 4)
// (tail call).
GT_FUNCTION(0x08AD0280u, set_pending_flag, Void, (Game &game, Ptr<Object_08AD0280> self)) {
    {
        GT_FRAME(0x10u);
        (void)RecursiveLock_acquire(game, address_of(self->lock));
        if (word(game, self + 96u) == 0u) put(game, self + 96u, 1u);
    }
    RecursiveLock_release(game, address_of(self->lock));
}

// update_unless_pending(this, t): unless a request is pending (+0x60, read under the lock at +0x4), virtual +0x48,
// +0x44 and then +0x0 (when +0x5D is set) or +0x28, with t.
GT_FUNCTION(0x08AD02C8u, update_unless_pending, Void, (Game &game, Ptr<Object_08AD02C8> self, float t)) {
    {
        GT_FRAME(0x20u);
        (void)RecursiveLock_acquire(game, address_of(self->lock));
        const u32 pending = word(game, self + 96u);
        (void)RecursiveLock_release(game, address_of(self->lock));
        call_pointer(game, self->method_table->f48, {self});
        if (pending != 0u) return;
        call_slot(game, self, 0x44u, {self});
    }
    call_address(game, word(game, self->method_table + (u8_at(game, self + 93u) != 0u ? 0x0u : 0x28u)), {self}, {t});
}

// invoke_virtual_with_two_callbacks(this) -> the virtual +0x50 (this, &{the table at 0x08CD6BE8, func_08AFAA04(),
// func_08AFAA1C()}).
GT_FUNCTION(0x08AD039Cu, invoke_virtual_with_two_callbacks, Word, (Game &game, Ptr<Object_08AD039C> self)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), methods_08CD6BE8);
    put(game, frame.at(4u), func_08AFAA04(game));
    put(game, frame.at(8u), func_08AFAA1C(game));
    return call_pointer(game, self->method_table->f50, {self, frame.at(0u)}).v0;
}

// 0x08AD03EC (a0 = this): the object's fields are set (-2 at +0, flags at +4..+F, 4.0f at +0x42C, zeros in between),
// 0x08B2DE38(sp, 0x20, 1) and 0x08B37640(this+0x11, 0x08CB49E0, sp) run, then 0x08CB4A00..+4 is copied to this+0x211
// and the byte at 0x08CB4A04 to this+0x215; v0 = the word at 0x08CB4A00.
GT_FUNCTION(0x08AD03ECu, set_default_settings_2, Word, (Game &game, Ptr<Object_08AD03EC> self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, local_0, 0u);
    self->f0 = 0xFFFFFFFEu;
    self->f428 = 1u;
    self->f420 = 1u;
    self->f424 = 1u;
    self->f10 = 1u;
    self->f42C = 0x40800000u;
    self->fC = 1u;
    self->f8 = 0x20u;
    self->f4 = 0u;
    self->f6 = 0u;
    self->fD = 0u;
    self->fE = 0u;
    self->fF = 0u;
    self->f414 = 0u;
    self->f418 = 0u;
    self->f41C = 0u;
    self->f430 = 0u;
    copy_constant_string(game, &local_0, 0x20u);
    gt_libc_sprintf(game, self + 0x11u, text_08CB49E0, address_of(local_0));
    for (u32 i = 0; i < 4u; ++i) self->default_settings[i] = table_default_settings[i];
    self->f215 = g_08CB4A04;
    return word(game, table_default_settings);
}

GT_FUNCTION(0x08AD056Cu, func_08AD056C, Void, (Game &)) {
}

GT_FUNCTION(0x08AD0574u, func_08AD0574, Void, (Game &)) {
}

GT_FUNCTION(0x08AD057Cu, func_08AD057C, Void, (Game &)) {
}

GT_FUNCTION(0x08AD0584u, func_08AD0584, Void, (Game &)) {
}

// Advances the cursor of a sprite-sheet animation.
GT_FUNCTION(0x08AD058Cu, advance_sprite_frame, Void, (Game &game, Ptr<Object_08AD058C> self)) {
    const u32 ticks = self->tick_count + 1u;
    const bool waiting = static_cast<s32>(ticks) < static_cast<s32>(self->wait_ticks);
    self->tick_count = ticks;
    if (waiting) return;
    const u32 columns = self->columns;
    const u32 column = self->column;
    self->tick_count = 0xFFFFFFFEu;
    if (static_cast<s32>(column) < static_cast<s32>(columns - 1u)) {
        self->column = column + 1u;
        return;
    }
    const u32 rows = self->rows;
    const u32 row = self->row;
    if (static_cast<s32>(row) < static_cast<s32>(rows - 1u)) {
        self->row = row + 1u;
        self->column = 0u;
        return;
    }
    self->f4 = 0u;
    self->row = 0u;
    self->column = 0u;
}

// Progress ratio: count / total when the flag is set, else 1 (0 for a negative count with the flag).
GT_FUNCTION(0x08AD0608u, get_progress_ratio_2, Float, (Game &game, Ptr<Object_08AD0608> self)) {
    const s32 count = static_cast<s32>(self->progress_count);
    float result = 0.0f;
    if (count < 0) {
        if (self->fC == 0u) result = 1.0f;
    } else {
        result = 1.0f;
        if (self->fC != 0u)
            result = static_cast<float>(count) / static_cast<float>(static_cast<s32>(self->total_count));
    }
    return result;
}

// func_0889362C with other constants:
GT_FUNCTION(0x08AD0660u, func_08AD0660, Word, (Game &game, Ptr<u32> destination)) {
    *destination = 4294967294u;
    return 4294967294u;
}

GT_FUNCTION(0x08AD066Cu, func_08AD066C, Word, (Game &game, u32 self, u32 src)) {
    return libc_strcpy(game, self + 0x11u, src);
}

GT_FUNCTION(0x08AD0674u, func_08AD0674, Word, (Game &game, u32 self, u32 src)) {
    return libc_strcpy(game, self + 0x211u, src);
}

GT_FUNCTION(0x08AD067Cu, func_08AD067C, Void, (Game &game, Ptr<Object_08AD067C> self, u32 second, u32 first)) {
    self->f424 = first;
    self->f420 = second;
}

GT_FUNCTION(0x08AD0688u, func_08AD0688, Void, (Game &)) {
}

GT_FUNCTION(0x08AD0690u, func_08AD0690, Void, (Game &)) {
}

GT_FUNCTION(0x08AD0698u, func_08AD0698, Void, (Game &)) {
}

GT_FUNCTION(0x08AD06A0u, func_08AD06A0, Void, (Game &)) {
}

GT_FUNCTION(0x08AD06A8u, func_08AD06A8, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08AD06B0u, func_08AD06B0, Void, (Game &)) {
}

GT_FUNCTION(0x08AD06B8u, func_08AD06B8, Void, (Game &)) {
}

GT_FUNCTION(0x08AD06C0u, func_08AD06C0, Void, (Game &)) {
}

GT_FUNCTION(0x08AD06C8u, func_08AD06C8, Void, (Game &)) {
}

GT_FUNCTION(0x08AD06D0u, func_08AD06D0, Void, (Game &)) {
}

GT_FUNCTION(0x08AD06D8u, func_08AD06D8, Void, (Game &)) {
}

GT_FUNCTION(0x08AD06E0u, func_08AD06E0, Void, (Game &)) {
}

GT_FUNCTION(0x08AD06E8u, func_08AD06E8, Void, (Game &)) {
}

GT_FUNCTION(0x08AD06F0u, func_08AD06F0, Void, (Game &)) {
}

GT_FUNCTION(0x08AD06F8u, func_08AD06F8, Void, (Game &)) {
}

// 0x08AD07EC: Class_08CD7B80_construct(this + 0x248), clears +0x360/+0x364, tail func_08B1A5B4(this + 0x368).
GT_FUNCTION(0x08AD07ECu, construct_cd7b80_and_subobject, Void, (Game &game, Ptr<Object_08AD07EC> self)) {
    GT_FRAME(0x10u);
    Class_08CD7B80_construct(game, address_of(self->f248));
    self->f248.archive_data.file_request.method_table = 0u;
    self->f248.archive_data.file_request.f4 = 0u;
    frame.close();
    func_08B1A5B4(game, self + 0x368u);
}

GT_FUNCTION(0x08AD0820u, func_08AD0820, Void, (Game &game)) {
    func_08B2ECE0(game);
}

GT_FUNCTION(0x08AD0828u, func_08AD0828, Void, (Game &game)) {
    func_08B2ECE8(game);
}

// 0x08AD0830: lui a0, 0x9; j 0x08B3252C; addiu a0, a0, -0x3390 -> a0 = 0x08D69170.
GT_FUNCTION(0x08AD0830u, func_08AD0830, Void, (Game &game)) {
    Class_08CDA730_shut_down_network(game, &g_network_manager);
}

GT_FUNCTION(0x08AD08A4u, create_thread_and_notify_instance, Void, (Game &game)) {
    {
        GT_FRAME(0x10u);
        create_global_thread_once(game);
    }
    const Ptr<Object_08AD08A4_object> object = g_global_manager;
    const Ptr<Object_08AD08A4_table> table = object->method_table;
    call_address(game, table->create_thread, {object});
}

GT_FUNCTION(0x08AD08D0u, func_08AD08D0, Void, (Game &)) {
}

// 0x08AD08D8: func_08B1A8D4(a0) and then request_shutdown(a0) run under a 0x10 frame; v0 = 0.
GT_FUNCTION(0x08AD08D8u, request_shutdown_and_return_zero, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        func_08B1A8D4(game);
        request_shutdown(game);
    }
    return 0u;
}

// ---- 0x08AD0900: 0x08B1A8BC(0x08AD093C); 0x08B2ECAC(0x08CB4A18, 0x08AD08D8, 0); tail platform::register_exit_callback(that). ----
GT_FUNCTION(0x08AD0900u, install_exit_callback, Void, (Game &game)) {
    u32 handle;
    {
        GT_FRAME(0x10u);
        func_08B1A8BC(game, 0x08AD093Cu);
        handle = create_callback_on_owner_thread(game, text_08CB4A18, 0x08AD08D8u, 0u);
    }
    platform::register_exit_callback(game, handle);
}

// ---- 0x08AD093C ---- Final shutdown: tears things down, then keeps calling platform::exit_game for ever.
GT_FUNCTION(0x08AD093Cu, exit_game_forever, Void, (Game &game)) {
    GT_FRAME(0x10u);
    raise_thread_priority(game);
    const u32 handle = func_08B35214(game);
    gt_libc_page_heap_heap_lock(game, handle);
    for (;;) platform::exit_game(game);
}

// 0x08AD096C: j 0x08B2E9F8; nop
GT_FUNCTION(0x08AD096Cu, func_08AD096C, Void, (Game &game)) {
    release_global_object_clear_flag(game);
}

GT_FUNCTION(0x08AD0974u, func_08AD0974, Void, (Game &game)) {
    create_singleton_thread_once(game);
}

GT_FUNCTION(0x08AD097Cu, Class_08CD6BF8_construct, Word, (Game &game, Ptr<Object_08AD097C> self)) {
    GT_FRAME(0x10u);
    Class_08CD6DA8_construct(game, pointer_cast<Object_08AD40BC>(self));
    self->method_table = pointer_cast<Object_08AD0C9C_vtable>(methods_08CD6BF8);
    return methods_08CD6BF8;
}

GT_FUNCTION(0x08AD09ACu, Class_08CD6BF8_construct_2, Void, (Game &game, Ptr<Object_08AD097C> self)) {
    GT_FRAME(0x10u);
    Class_08CD6DA8_construct(game, pointer_cast<Object_08AD40BC>(self));
    self->method_table = pointer_cast<Object_08AD0C9C_vtable>(methods_08CD6BF8);
}

GT_FUNCTION(0x08AD09DCu, func_08AD09DC, Void, (Game &game, Ptr<Object_08AD097C> self)) {
    self->method_table = pointer_cast<Object_08AD0C9C_vtable>(methods_08CD6BF8);
    func_08AD414C(game, pointer_cast<Object_08AD40BC>(self));
}

GT_FUNCTION(0x08AD09ECu, func_08AD09EC, Void, (Game &game, Ptr<Object_08AD097C> self)) {
    self->method_table = pointer_cast<Object_08AD0C9C_vtable>(methods_08CD6BF8);
    func_08AD414C(game, pointer_cast<Object_08AD40BC>(self));
}

GT_FUNCTION(0x08AD09FCu, Class_08CD6BF8_destroy_and_free, Void, (Game &game, Ptr<Object_08AD097C> self)) {
    self->method_table = pointer_cast<Object_08AD0C9C_vtable>(methods_08CD6BF8);
    {
        GT_FRAME(0x10u);
        func_08AD414C(game, pointer_cast<Object_08AD40BC>(self));
    }
    operator_delete(game, self);
}

// Draws the highlight of the entry selected by the object's index: a tinted quad over its picture.
GT_FUNCTION(0x08AD0A30u, Class_08CD6BF8_draw_selected_entry_highlight, Void, (Game &game, Ptr<Object_08AD097C> self)) {
    GT_FRAME(0x10u);
    render::set_clear_colour(game, 0.0f, 0.0f, 0.0f, 1.0f);
    render::clear(game, 2u);
    const u32 index = word(game, self + 0x68u);
    if (index >= 8u) return;
    const Ptr<Object_08AD0A30_entry> entry = word(game, (index << 2u) + self + 0x74u);
    if (entry == 0u) return;
    if (has_3sxt_tag(game, pointer_cast<Object_08AF6CE8>(entry)) == 0u) return;
    func_08AF6CE0(game, entry->f18);
    render::select_matrices(game, 1u);
    render::push_matrix(game);
    render::load_identity(game);
    render::orthographic(game, -240.0f, 240.0f, -136.0f, 136.0f, -1.0f, 1.0f);
    render::select_matrices(game, 0u);
    render::push_matrix(game);
    render::load_identity(game);
    render::disable(game, 0x6Au);
    render::disable(game, 0x70u);
    render::disable(game, 0x6Fu);
    render::disable(game, 0x6Cu);
    render::enable(game, 0x8002u);
    render::enable(game, 2u);
    render::set_blend_factors(game, 0x302u, 0x303u);
    if (g_entry_highlight_is_ready == 0) {
        if (static_cast<u32>(cxa_guard_acquire(game, &g_entry_highlight_is_ready)) != 0u) {
            g_08CDFB2C = -136.0f;
            g_08CDFB18 = -240.0f;
            g_08CDFB1C = -136.0f;
            g_selected_entry_highlight_points->x = -240.0f;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_entry_highlight_is_ready));
        }
    }
    render::send_pending(game);
    render::draw_textured_points(game, 4u, data_08C907B0, 4u, &g_selected_entry_highlight_points, &g_selected_entry_highlight, data_08C90750, float_at(game, self + 0x6Cu));
    render::select_matrices(game, 1u);
    render::pop_matrix(game);
    render::select_matrices(game, 0u);
    render::pop_matrix(game);
}

// Class_08CD6BF8_destroy_slot_objects(this): under the lock +0x4, the eight slots +0x74.. are emptied, each object closed
// (reset_entries_if_held) and freed (gt_libc_free).
GT_FUNCTION(0x08AD0C10u, Class_08CD6BF8_destroy_slot_objects, Void, (Game &game, Ptr<Object_08AD097C> self)) {
    {
        GT_FRAME(0x20u);
        (void)RecursiveLock_acquire(game, address_of(self->lock));
        for (u32 k = 0u; k < 8u; ++k) {
            const Ptr<Object_08AD0C10_slot> slot = self + 116u + 4u * k;
            const Ptr<Object_0890153C> object = slot->f0;
            slot->f0 = 0u;
            if (object == 0u) continue;
            (void)reset_entries_if_held(game, object);
            (void)gt_libc_free(game, object);
        }
    }
    RecursiveLock_release(game, address_of(self->lock));
}

// reset_to_default_values_2 with other constants:
GT_FUNCTION(0x08AD0F80u, reset_to_default_values, Void, (Game &game, Ptr<Object_08AD0F80> self)) {
    const u32 one = bits_of(1.0f);
    self->f1C = one;
    self->f0 = 0u;
    self->f4 = 0u;
    self->f8 = one;
    self->fC = 0u;
    self->f10 = one;
    self->f14 = one;
    self->f18 = one;
}

// 0x08AD0FAC: write 1.0f at +0x1C/+0x08/+0x10/+0x14/+0x18 and 0 at +0x00/+0x04/+0x0C.
GT_FUNCTION(0x08AD0FACu, reset_to_default_values_2, Void, (Game &game, Ptr<Object_08AD0FAC> self)) {
    const u32 one = bits_of(1.0f);
    self->f1C = one;
    self->f0 = 0u;
    self->f4 = 0u;
    self->f8 = one;
    self->fC = 0u;
    self->f10 = one;
    self->f14 = one;
    self->f18 = one;
}

// 0x08AD0FD8 (a0 = a vector of three floats, a1 = three signed bytes): the bytes become floats at +0 / +4 / +8, the
// magnitude 0x08B4A720 answers (a1 is the third byte by then) is square-rooted, and the function ends in 0x08B4A5E8 with
// f12 = 1 / sqrt and a0 = the vector.
GT_FUNCTION(0x08AD0FD8u, unpack_normalized_vector, Void, (Game &game, Ptr<Vector3> out, Ptr<Object_08AD0FD8_1> source)) {
    GT_FRAME(0x10u);
    const s32 x = source->f0;
    const s32 y = source->y;
    const s32 z = source->z;
    out->x = static_cast<float>(x);
    out->y = static_cast<float>(y);
    out->z = static_cast<float>(z);
    const float result = get_squared_length_vector3(game, out);
    const float inverse_length = 1.0f / std::sqrt(result);
    frame.close();
    scale_vector3(game, address_of(out->x), inverse_length);
}

// set_axes_from_rotation(this, x): rotate_vector3(x, this + 0x4C, &{0, 0, -1}) and (x, this + 0x58, &{0, 1, 0}).
GT_FUNCTION(0x08AD10F4u, set_axes_from_rotation, Void, (Game &game, Ptr<Object_08AD1040> self, Ptr<Vector4> x)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Vector3, local_C, 0xCu);
    put(game, frame.at(0x8u), std::bit_cast<u32>(-1.0f));
    bits(local_C.y) = std::bit_cast<u32>(1.0f);
    for (const u32 offset : {0x0u, 0x4u, 0xCu, 0x14u}) put(game, frame.at(offset), 0u);
    (void)rotate_vector3(game, x, address_of(self->f4C), frame.at(0u));
    rotate_vector3(game, x, address_of(self->f58), &local_C);
}

GT_FUNCTION(0x08AD11C4u, clamp_value_to_limit, Void, (Game &game, Ptr<Object_08AD11C4> state)) {
    float clamped_value = state->level;
    const float limit = state->limit;
    if (!(clamped_value < limit)) clamped_value = limit;
    bits(state->level) = bits_of(clamped_value);
}

GT_FUNCTION(0x08AD1518u, func_08AD1518, Void, (Game &game, Ptr<Object_08AD1518> self, u32 out, u32 argument)) {
    transform_point_by_matrix4(game, out, self, argument);
}

// reset_base_matrix(this): func_08B4E648(this + 0x40), then copy_matrix4_vfpu(this, entry i (80 bytes) at
// +0x80), i the word at +0x1C0.
GT_FUNCTION(0x08AD1528u, reset_base_matrix, Void, (Game &game, Ptr<Object_08AD1528> self)) {
    {
        GT_FRAME(0x10u);
        (void)func_08B4E648(game, self + 0x40u);
    }
    const u32 i = self->entry_index;
    copy_matrix4_vfpu(game, self, self + i * 80u + 0x80u);
}

// 0x08AD156C (a0 = the object): the object holds at most four records of 80 bytes from +0x80. When the count at
// +0x1C0 is below four it is incremented (the store sits in the call's delay slot), 0x08B4E734(new, previous) runs on
// the two records and the three floats at +0x40 / +0x44 / +0x48 are copied to the new one; v0 = the new record + 0x40.
// A full object changes nothing and answers the new record's offset instead (the `addiu` the test leaves in v0).
GT_FUNCTION(0x08AD156Cu, push_matrix_3, Word, (Game &game, Ptr<Object_08AD156C> self)) {
    GT_FRAME(0x10u);
    const s32 count = static_cast<s32>(self->count);
    const u32 next_offset = static_cast<u32>(count + 1) * 80u + 0x80u;
    const Ptr<Object_08AD156C_next> next = self + next_offset;
    const Ptr<Object_08AD156C_previous> previous = address_of(self->previous_matrices[count]);
    if (count >= 4) return next_offset;
    self->count = static_cast<u32>(count + 1);
    copy_matrix4_vfpu(game, next, previous);
    const Ptr<Vector3> source_fields = address_of(previous->source_fields);
    const Ptr<Vector3> target_fields = address_of(next->f40);
    target_fields->x = source_fields->x;
    target_fields->y = source_fields->y;
    target_fields->z = source_fields->z;
    return target_fields;
}

// load_identity_matrix(this): entry i (80 bytes) at +0x80: func_08B4E648, clears its +0x40 triple, then
// copy_matrix4_vfpu(this, this + 0x40).
GT_FUNCTION(0x08AD1660u, load_identity_matrix, Void, (Game &game, Ptr<Object_08AD1528> self)) {
    const Ptr<Object_08AD1660_entry> entry = address_of(self->entries[self->entry_index]);
    {
        GT_FRAME(0x10u);
        (void)func_08B4E648(game, entry);
    }
    entry->f40 = 0u;
    entry->f48 = 0u;
    entry->f44 = 0u;
    copy_matrix4_vfpu(game, self, self + 0x40u);
}

GT_FUNCTION(0x08AD16C0u, reset_matrices, Void, (Game &game, Ptr<Object_08AD1528> object)) {
    {
        GT_FRAME(0x10u);
        object->entry_index = 0u;
        reset_base_matrix(game, object);
    }
    load_identity_matrix(game, object);
}

// Transforms (x, y, z) by the current entry (transform_vector4_by_matrix), then add_vector3(the entry's +0x40, the same, &result).
GT_FUNCTION(0x08AD1740u, translate_position_locally, Void, (Game &game, Ptr<Object_08AD1740> self, float x, float y, float z)) {
    const Ptr<Object_08AD1740_entry> entry = address_of(self->entries[self->index]);
    GT_FRAME(0x30u);
    put(game, frame.at(12u), std::bit_cast<u32>(x));
    put(game, frame.at(16u), std::bit_cast<u32>(y));
    put(game, frame.at(20u), std::bit_cast<u32>(z));
    put(game, frame.at(24u), 0u);
    transform_vector4_by_matrix(game, frame.at(12u), entry, frame.at(12u));
    for (u32 i = 0; i < 3u; ++i) put(game, frame.at(4u * i), word(game, frame.at(12u + 4u * i)));
    add_vector3(game, address_of(entry->position), address_of(entry->position), frame.at(0u));
}

// Drops one entry of the 80-byte record list and passes the freed slot on.
GT_FUNCTION(0x08AD1960u, pop_matrix_3, Void, (Game &game, Ptr<Object_08AD1960> self)) {
    s32 count = static_cast<s32>(self->f1C0);
    if (count > 0) {
        --count;
        self->f1C0 = static_cast<u32>(count);
    }
    const u32 index = static_cast<u32>(count);
    multiply_matrix4(game, self, self + 0x40u, self + (index << 4) + (index << 6) + 0x80u);
}

// translate_matrix_3(this, x, y, z): the current entry's matrix (80-byte entries at +0x80, index +0x1C0) set
// to the translation (x, y, z), then multiply_matrix4(this, this + 0x40, that matrix).
GT_FUNCTION(0x08AD1990u, translate_matrix_3, Void, (Game &game, Ptr<Object_08AD1990> self, float x, float y, float z)) {
    GT_FRAME(0x50u);
    {
        u32 object = self + self->matrix_index * 80u + 0x80u;
        u32 at_given = frame.at(0u);
        for (u32 i = 0; i < 16u; ++i) put(game, at_given + 4u * i, 0u);
        const u32 one = std::bit_cast<u32>(1.0f);
        put(game, at_given + 0x0u, one);
        put(game, at_given + 0x14u, one);
        put(game, at_given + 0x28u, one);
        put(game, at_given + 0x3Cu, one);
        put(game, at_given + 0x30u, std::bit_cast<u32>(x));
        put(game, at_given + 0x34u, std::bit_cast<u32>(y));
        put(game, at_given + 0x38u, std::bit_cast<u32>(z));
        (void)func_08B4E9D4(game, object, at_given);
    }
    multiply_matrix4(game, self, self + 0x40u, self + self->matrix_index * 80u + 0x80u);
}

// rotate_by_quaternion(this, x): build_matrix4_from_quaternion_translation(x, &local, 0, 0, 0), func_08B4E9D4(current entry, &local), then
// multiply_matrix4(this, this + 0x40, current entry) (80-byte entries at +0x80, index +0x1C0); that last
// callee leaves v0 alone, so the original returns index << 6.
GT_FUNCTION(0x08AD1A3Cu, rotate_by_quaternion, Void, (Game &game, Ptr<Object_08AD1A3C> self, Ptr<Object_08AD1A3C_1> object)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08B4B114_1, local_0, 0u);
    (void)build_matrix4_from_quaternion_translation(game, address_of(object->matrix), &local_0, 0.0f, 0.0f, 0.0f);
    (void)func_08B4E9D4(game, self + self->matrix_index * 80u + 0x80u, address_of(local_0));
      // the index scaling the original leaves in v0
    multiply_matrix4(game, self, self + 0x40u, self + self->matrix_index * 80u + 0x80u);
}

GT_FUNCTION(0x08AD1AB8u, rotate_matrix_about_x, Void, (Game &game, Ptr<Object_08AD1AB8> self, float angle)) {
    {
        GT_FRAME(0x10u);
        rotate_about_x(game, self + self->matrix_index * 80u + 0x80u, angle);
    }
    const u32 index = self->matrix_index;
      // `sll v0, index, 6`: v0 still holds it when the tail call starts
    multiply_matrix4(game, self, self + 0x40u, self + index * 80u + 0x80u);
}

GT_FUNCTION(0x08AD1B14u, rotate_matrix_about_y, Void, (Game &game, Ptr<Object_08AD1B14> self, float angle)) {
    {
        GT_FRAME(0x10u);
        rotate_about_y(game, self + self->f1C0 * 80u + 0x80u, angle);
    }
    const u32 index = self->f1C0;
      // `sll v0, index, 6`: v0 still holds it when the tail call starts
    multiply_matrix4(game, self, self + 0x40u, self + index * 80u + 0x80u);
}

GT_FUNCTION(0x08AD1B70u, rotate_matrix_about_z, Void, (Game &game, Ptr<Object_08AD1B70> self, float angle)) {
    {
        GT_FRAME(0x10u);
        rotate_about_z(game, self + self->f1C0 * 80u + 0x80u, angle);
    }
    const u32 index = self->f1C0;
      // `sll v0, index, 6`: v0 still holds it when the tail call starts
    multiply_matrix4(game, self, self + 0x40u, self + index * 80u + 0x80u);
}

GT_FUNCTION(0x08AD1BCCu, func_08AD1BCC, Void, (Game &)) {
}

GT_FUNCTION(0x08AD1BD4u, func_08AD1BD4, Void, (Game &)) {
}

GT_FUNCTION(0x08AD1BDCu, func_08AD1BDC, Void, (Game &)) {
}

// Sets bit 0 of +0x58, clears bit 0 of +0x59 and zeroes +0x5A.
GT_FUNCTION(0x08AD1BE4u, Class_08CD6C70_update_flag_bits, Word, (Game &game, Ptr<Object_08AD1BE4> self)) {
    const u32 set = self->flag_low | 1u;
    const u32 cleared = self->flag_high & ~1u;
    self->state = 0u;
    self->flag_high = static_cast<u8>(cleared);
    self->flag_low = static_cast<u8>(set);
    return cleared;
}

GT_FUNCTION(0x08AD1C04u, func_08AD1C04, Void, (Game &)) {
}

GT_FUNCTION(0x08AD1C0Cu, func_08AD1C0C, Void, (Game &game, Ptr<Object_08AD1BE4> self, u32 value)) {
    self->active_flag = value;
}

GT_FUNCTION(0x08AD1C14u, func_08AD1C14, Void, (Game &game, Ptr<Object_08AD1BE4> self, float value)) {
    self->magnitude = value;
}

GT_FUNCTION(0x08AD1C1Cu, func_08AD1C1C, Void, (Game &game, Ptr<Object_08AD1BE4> self, float value)) {
    self->limit = value;
}

GT_FUNCTION(0x08AD1C24u, func_08AD1C24, Void, (Game &game, Ptr<Object_08AD1BE4> self, float value)) {
    self->f64 = std::bit_cast<u32>(value);
}

// Stores the angle pi - 0.0087 * f12, clamped to [0, pi].
GT_FUNCTION(0x08AD1C2Cu, Class_08CD6C70_set_first_clamped_angle, Void, (Game &game, Ptr<Object_08AD1BE4> self, float degrees)) {
    const float pi = std::bit_cast<float>(0x40490FDBu);
    float angle = hot::psp_mul(degrees, std::bit_cast<float>(0xBC0EFA35u)) + pi;
    if (angle < 0.0f) {
        angle = 0.0f;
    } else if (!(angle < pi)) {
        angle = pi;
    }
    self->first_clamped_angle = angle;
}

GT_FUNCTION(0x08AD1C80u, func_08AD1C80, Void, (Game &game, Ptr<Object_08AD1BE4> self, float value)) {
    self->f60 = std::bit_cast<u32>(value);
}

// Class_08CD6C70_apply_transformed_direction(this, arg) -> the virtual +0x40 (this, &query) after transform_direction_by_matrix(this->source
// (+0x78), &query, arg) fills a local query.
GT_FUNCTION(0x08AD1C88u, Class_08CD6C70_apply_transformed_direction, Word, (Game &game, Ptr<Object_08AD1BE4> self, Ptr<Vector3> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector3, local_0, 0u);
    (void)transform_direction_by_matrix(game, self->matrix, &local_0, source);
    return call_pointer(game, self->method_table->f40, {self, address_of(local_0)}).v0;
}

// Stores `value` at +0x54 when the flag byte is clear.
GT_FUNCTION(0x08AD1CCCu, func_08AD1CCC, Void, (Game &game, Ptr<Object_08AD1BE4> self, u32 flag, float value)) {
    if ((flag & 0xFFu) == 0u) self->f54 = value;
}

// 0x08AD1CE0 (self = object): with the member +0x1C set, 1 when its virtual +0x24 answers non-zero; otherwise 0.
GT_FUNCTION(0x08AD1CE0u, does_member_answer_true, Word, (Game &game, Ptr<Object_08AD1CE0> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AD1CE0_inner> inner = self->f1C;
    u32 value = 0u;
    if (inner != 0u) {
        const Ptr<Object_08AD1CE0_vtable> vtable = inner->method_table;
        if (call_pointer(game, vtable->method, {inner}).v0 != 0u) value = 1u;
    }
    return value;
}

GT_FUNCTION(0x08AD1D2Cu, func_08AD1D2C, Float, (Game &game, Ptr<Object_08AD1D2C> self)) {
    return *self->f29C;
}

// Class_08CD6C70_get_value_range_for_key(this, a, b) -> get_value_range_for_key(the word at +0x29C of the object at +0x78, this + 0x44, a, b),
// 0 without the object.
GT_FUNCTION(0x08AD1D38u, Class_08CD6C70_get_value_range_for_key, Word, (Game &game, Ptr<Object_08AD1BE4> self, Ptr<Object_08AD1D38_1> a1, u32 key)) {
    const Ptr<Object_08AD1518> object = self->matrix;
    u32 result = 0u;
    if (object != 0u) {
        GT_FRAME(0x10u);
        result = get_value_range_for_key(game, object->sync.f0, address_of(self->f44), a1, key);
    }
    return result;
}

// find_listeners_by_name(the word at +0x29C of the object at +0x78, self + 0x44, key, busy, extra), 0 without the object (as Class_08CD6C70_get_value_range_for_key).
GT_FUNCTION(0x08AD1D70u, Class_08CD6C70_find_listeners_by_name, Word, (Game &game, Ptr<Object_08AD1BE4> self, u32 key, u32 busy, u32 extra)) {
    const Ptr<Object_08AD1518> object = self->matrix;
    u32 result = 0u;
    if (object != 0u) {
        GT_FRAME(0x10u);
        result = find_listeners_by_name(game, object->sync.f0, address_of(self->f44), key, busy, extra);
    }
    return result;
}

GT_FUNCTION(0x08AD1DB0u, Class_08CD6C70_cleanup_active_state_before_destroy, Word, (Game &game, Ptr<Object_08AD1BE4> self)) {
    GT_FRAME(0x10u);
    const u32 active = self->active_flag;
    u32 result = active;
    if (active == 0u) result = call_slot(game, self, 0x54u, {self}).v0;
    self->f44.f0 = 0u;
    return result;
}

GT_FUNCTION(0x08AD1DECu, Class_08CD6C70_destroy_and_free, Void, (Game &game, Ptr<Object_08AD1BE4> self)) {
    {
        GT_FRAME(0x10u);
        {
            self->method_table = pointer_cast<Object_08AD1BE4_0>(methods_08CD6C70);
            Class_08CD6C70_cleanup_active_state_before_destroy(game, self);
            func_08AB8888(game, pointer_cast<u32>(self));
        }
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08AD1E28u, Class_08CD6C70_destroy, Word, (Game &game, Ptr<Object_08AD1BE4> self)) {
    self->method_table = pointer_cast<Object_08AD1BE4_0>(methods_08CD6C70);
    {
        GT_FRAME(0x10u);
        Class_08CD6C70_cleanup_active_state_before_destroy(game, self);
    }
    return func_08AB8888(game, pointer_cast<u32>(self));
}

GT_FUNCTION(0x08AD1E5Cu, func_08AD1E5C, Word, (Game &game, Ptr<Object_08AD1BE4> self)) {
    u32 argument_value;
    {
        GT_FRAME(0x10u);
        self->method_table = pointer_cast<Object_08AD1BE4_0>(methods_08CD6C70);
        Class_08CD6C70_cleanup_active_state_before_destroy(game, self);
        argument_value = false ? word(game, self + 4u) : self + 0u;
    }
    return func_08AB8888(game, pointer_cast<u32>(Ptr<Object_08AD1BE4>(argument_value)));
}

GT_FUNCTION(0x08AD1E90u, func_08AD1E90, Void, (Game &game, Ptr<Object_08AD1BE4> self, float value)) {
    self->f50 = value;
}

// Stores the value at +0x4C and, when it is not zero, tells the child.
GT_FUNCTION(0x08AD1F14u, Class_08CD6C70_set_value_and_flag_child, Void, (Game &game, Ptr<Object_08AD1BE4> self, float value)) {
    self->f44.f8 = value;
    if (value == 0.0f) return;
    const Ptr<Object_08AD1518> child = self->matrix;
    if (child == 0u) return;
    flag_and_release_record(game, child, self);
}

// Raises the pending flag once, then updates through +0x78 while the value at +0x4C is not zero.
GT_FUNCTION(0x08AD1F48u, Class_08CD6C70_mark_pending_and_update, Word, (Game &game, Ptr<Object_08AD1BE4> self)) {
    u32 state = self->state;
    if (state == 0u) {
        const u32 bits = self->flag_high | 1u;
        state = 1u;
        self->state = 1u;
        self->flag_high = static_cast<u8>(bits);
    }
    const u32 result = state;
    if (self->f44.f8 == 0.0f) return result;
    const Ptr<Object_08AD1518> child = self->matrix;
    if (child == 0u) return child;
    return flag_and_release_record(game, child, self);
}

// 0x08AD1F9C (a0 = object, a1/a2/a3 = record): with the a0+0x29C registry check zero, release the
// old +0x1C member, create a new one from a2, store a1 at +4 and the flag byte at +0x23; v0 = 1 on
// success, 0 otherwise.
GT_FUNCTION(0x08AD1F9Cu, replace_pooled_voice, Void, (Game &game, Ptr<Object_08AD1518> self, Ptr<Object_08AD1BE4> first, Ptr<Object_08AD1F9C_2> second, u32 flag)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08AD1F9C_2> member = address_of(first->voice_data);
    if (call_virtual_30_if_object(game, self->sync.f0, bits(member->f8), second) == 0u) {
        const Ptr<Object_08AD5ED8_1> old = bits(member->f8);
        if (old != 0u) shut_down_and_release_item(game, self->sync.f0, pointer_cast<Object_08AD6334_1>(old));
        const Ptr<Object_08AD5ED8_1> created = start_pooled_voice(game, self->sync.f0, second);
        bits(member->f8) = created;
        if (created == 0u) {
        } else {
            created->f23 = static_cast<u8>(flag);
            created->f4 = first;
        }
    }
}

// 0x08AD5EC8(word(self + 0x29C)), then 0x08AD203C(self, a1, 0); the same member is reloaded and tail-called through
// 0x08AD5ED0.
GT_FUNCTION(0x08AD2060u, release_slot_item_between_hooks, Void, (Game &game, Ptr<Object_08AD1518> self, Ptr<Object_08AD1BE4> argument_value)) {
    {
        GT_FRAME(0x10u);
        func_08AD5EC8(game);
        release_slot_item(game, self, argument_value, 0u);
    }
    func_08AD5ED0(game);
}

// Copies the vector at a1 into the member at +0x38.
GT_FUNCTION(0x08AD20A8u, Class_08CD6C70_set_third_vector, Word, (Game &game, Ptr<Object_08AD1BE4> self, Ptr<Object_08AD20A8_1> source)) {
    const Ptr<Object_08AD20A8_result> member = address_of(self->third_vector);
    const u32 x = source->x;
    self->third_vector.f0 = x;
    const u32 y = source->y;
    member->y = y;
    const u32 z = source->z;
    member->z = z;
    return member;
}

// Class_08CD6C70_set_third_vector with other constants:
GT_FUNCTION(0x08AD20C8u, Class_08CD6C70_set_first_vector, Word, (Game &game, Ptr<Object_08AD1BE4> self, Ptr<Object_08AD20C8_1> source)) {
    const Ptr<Object_08AD20C8_result> member = address_of(self->first_vector);
    const u32 x = source->x;
    bits(self->first_vector.f0) = x;
    const u32 y = source->y;
    member->f4 = y;
    const u32 z = source->z;
    member->z = z;
    return member;
}

GT_FUNCTION(0x08AD20E8u, Class_08CD6C70_set_second_vector, Word, (Game &game, Ptr<Object_08AD1BE4> self, Ptr<Object_08AD20E8_1> source)) {
    const Ptr<Object_08AD20E8_result> member = address_of(self->second_vector);
    const u32 x = source->f0;
    self->second_vector.f0 = x;
    const u32 y = source->y;
    member->y = y;
    const u32 z = source->z;
    member->z = z;
    return member;
}

// --- 0x08AD2108: rotates two bytes of every entry of a 124-byte-strided chain of a table --------------------------------------
GT_FUNCTION(0x08AD2108u, shift_chain_flag_bytes, Void, (Game &game, Ptr<Object_08AD1518> self)) {
    const Ptr<Object_08C3DAA0> base = address_of(self->pool);
    const s32 count = s16_at(game, base + 6u);
      // the `bltz` delay slot
    if (count < 0) return;
    Ptr<Object_08AD1BE4> entry = base + static_cast<u32>(count) * 124u + 0x0Cu;
    for (;;) {
        if (entry == 0u) return;
        const s32 next = entry->fE;
        const u8 low = entry->flag_low;
        const u8 high = entry->flag_high;
        entry->flag_low = static_cast<u8>(low << 1);
        entry->flag_high = static_cast<u8>((high << 1) | (high & 1u));
        entry = base + static_cast<u32>(next) * 124u + 0x0Cu;
        if (next < 0) return;
    }
}

// Class_08CD6C70_update_points_from_owner(this, x): this+0x20 = the point func_08AD1518(owner +0x78, &p, x) gives; this+0x2C = the
// current entry's +0x40 point of the owner (80-byte entries at +0x80, index +0x1C0).
GT_FUNCTION(0x08AD2174u, Class_08CD6C70_update_points_from_owner, Void, (Game &game, Ptr<Object_08AD1BE4> self, u32 a1)) {
    GT_FRAME(0x20u);
    (void)func_08AD1518(game, self->matrix, frame.at(0u), a1);
    bits(self->first_vector.f0) = word(game, frame.at(0u));
    self->first_vector.z = word(game, frame.at(8u));
    self->first_vector.f4 = word(game, frame.at(4u));
    const Ptr<Object_08AD1518> owner = self->matrix;
    const Ptr<Object_08AD2174_point> point = address_of(owner->points[owner->point_index]);
    put(game, frame.at(0u), point->x);
    put(game, frame.at(4u), point->y);
    self->second_vector.f0 = point->x;
    self->second_vector.z = point->f8;
    self->second_vector.y = point->y;
}

// 0x08AD2204 (self = the owner): walks a list of 124-byte nodes that starts at owner + 0x2A4 (the head index is the signed
// halfword at +6, every node's next index the signed halfword at +0xE; a negative index ends the list). Per node: a counter
// byte at +0x5B (set to 1 first when the float at +0x4C is not 0.0) counts down and the walk goes on; at zero the node's
// link object at +0x1C gets bytes +0x1E, +0x1F cleared and 0x08C3DD14(list, node) answers the node to continue from (0 ends).
// v0 = the last index loaded (or the head index shifted by 7 for a negative head, the node base when the head node is 0,
// 0 when the helper answered 0).
GT_FUNCTION(0x08AD2204u, reap_expired_nodes, Void, (Game &game, Ptr<Object_08AD1518> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08C3DAA0> list = address_of(self->pool);
    const s32 head = s16_at(game, list + 6u);
    if (head < 0) {
        return;
    }
    const Ptr<Object_08AD2204_head_base> head_base = list + static_cast<u32>(head) * 124u;
    Ptr<Object_08AD1BE4> node = address_of(head_base->node);
    if (node == 0u) return;
    for (;;) {
        if (node->f44.f8 != 0.0f) node->f5B = 1u;  // the original's c.eq.s: NaN counts as different
        const u32 count = node->f5B;
        Ptr<Object_08AD1BE4> current = node;  // the node whose next index is read
        if (count != 0u) {
            node->f5B = count - 1u;
        } else {
            const Ptr<Object_08AD2204_link> link = bits(node->voice_data.f8);
            if (link != 0u) {
                link->low_bit = 0u;
                link->f1F = 0u;
            }
            current = unlink_node_3(game, list, node);
            if (current == 0u) return;  // v0 = 0
        }
        const s32 next = current->fE;
        if (next < 0) return;
        node = list + static_cast<u32>(next) * 124u + 0xCu;
        if (node == 0u) return;
    }
}

// 0x08AD230C (a0 = self, a1 = a value): sets the floats and words of a 0x60-byte object (f0 = 5 at +0x70, 1 at +0x60 / +0x64 / +0x74,
// zero bytes at +0x58..+0x5C, the value at +0x78) and calls 0x08AD5EBC(frame + 0x24), whose two words at frame + 0x24 / + 0x28 are
// stored at +0x44 / +0x48. The rest of the object's floats are set to the constants the asm uses (0.0, 0x4C088344 and 1.0).
// v0 = self + 0x2C and v1 = self + 0x38 as the asm leaves them.
GT_FUNCTION(0x08AD230Cu, initialize_with_value, Void, (Game &game, Ptr<Object_08AD230C> self, Ptr<Object_08AD230C_1> value)) {
    GT_FRAME(0x60u);
    GT_LOCAL(Object_08AD1F9C_2, local_24, 0x24u);
    float initial_value = 5.0f;
    const float one = 1.0f;
    const Ptr<Object_08AD230C_region> region = address_of(self->region);
    self->f78 = value;
    self->initial_value = initial_value;
    self->f60 = one;
    self->f64 = one;
    self->f74 = one;
    self->f5A = 0u;
    self->f5B = 0u;
    self->f5C = 0u;
    self->f68 = 0u;
    self->f6C = 0u;
    func_08AD5EBC(game, &local_24);
    const float zero = 0.0f;
    const u32 stored_a = local_24.f0;
    const u32 stored_b = local_24.flags;
    const float constant = std::bit_cast<float>(0x4C088344u);
    initial_value = constant;
    self->region.f0 = zero;
    region->initial_value = initial_value;
    region->f8 = zero;
    self->region.fC = zero;
    self->region.f14 = zero;
    self->region.f10 = zero;
    self->region.f18 = zero;
    self->region.f20 = zero;
    self->region.f1C = zero;
    region->f34 = zero;
    region->stored_a = stored_a;
    region->stored_b = stored_b;
    region->f30 = one;
    region->f2C = zero;
    self->f14 = 0u;
    self->f58 = 0u;
    self->f59 = 0u;
}

// Per-frame update of the node list at self+0x2A4: dt, clamped to [0, 1] and scaled by pi/2, gives a strength through 08B49CC8.
// At or below 0 the nodes' child objects are cleared; above it the nodes are brought up to date and their children get flags and values.
GT_FUNCTION(0x08AD2438u, update_voice_nodes, Void, (Game &game, Ptr<Object_08AD1518> self, u32 flag, float, float dt)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Vector3, local_0, 0u);
    float delta = dt;
    if (delta < 0.0f) delta = 0.0f;
    const float quarter_turn = float_of(0x3FC90FDBu);
    const float turn = delta < 1.0f ? psp_mul(delta, quarter_turn) : quarter_turn;
    const float strength = compute_cosine(game, turn);
    const Ptr<Object_08C3DAA0> list = address_of(self->pool);
    // The nodes are 0x7C bytes; a level is the index of the next one, negative at the end.
    const auto node_at = [list](s32 level) { return list + static_cast<u32>(level) * 0x7Cu + 0x0Cu; };
    s32 level = s16_at(game, list + 0x06u);
    if (strength <= 0.0f) {
        while (level >= 0) {
            const Ptr<Object_08AD1BE4> node = node_at(level);
            if (node == 0u) break;
            const Ptr<Object_08AD2204_link> child = bits(node->voice_data.f8);
            if (child != 0u) {
                child->f1F = 0u;
                child->f8 = 0.0f;
                child->fC = 0.0f;
            }
            level = node->fE;
        }
        return;
    }
    const auto update_child = [&](Ptr<Object_08AD2204_link> child, Ptr<Object_08AD1BE4> node) {
        const u32 high = node->flag_high;
        const u32 low = node->flag_low;
        const u32 shared = node->active_flag;
        const u32 combined = high & (low | ~(high >> 1u));
        u32 second = high & 1u;
        if (shared != 0u) second = (combined & 1u) | (child->f1F != 0u ? 1u : 0u);
        child->low_bit = low & 1u;
        child->f1F = second;
        const float momentum = psp_mul(strength, node->f44.f8);
        if (momentum == 0.0f) {
            child->fC = momentum;
            child->f8 = 0.0f;
            return;
        }
        subtract_vector3(game, &local_0.x, address_of(node->first_vector.f0), address_of(self->state_block.f40.x));
        float length = std::sqrt(get_squared_length_vector3(game, &local_0));
        const float limit = node->limit;
        if (length < limit) length = limit;
        const float scaled = psp_mul(momentum, limit / length);
        const float magnitude = std::fabs(psp_mul(scaled, node->magnitude));
        child->fC = scaled;
        child->f8 = magnitude;
    };
    while (level >= 0) {
        const Ptr<Object_08AD1BE4> node = node_at(level);
        if (node == 0u) break;
        const u32 target = node->f44.f0;
        const bool same = node->voice_data.f0 == target && node->voice_data.flags == node->f44.flags;
        if (!same) {
            if (target != 0u) {
                replace_pooled_voice(game, self, node, address_of(node->f44), flag);
            } else {
                release_slot_item(game, self, node, flag);
            }
            const u32 filled = node->f44.f0;
            const u32 paired = node->f44.flags;
            const Ptr<Object_08AD2204_link> created = bits(node->voice_data.f8);
            node->voice_data.f0 = filled;
            node->voice_data.flags = paired;
            if (created != 0u) created->active_flag = node->active_flag != 0u ? 1u : 0u;
            if (created == 0u) {
                level = node->fE;
                continue;
            }
        }
        const Ptr<Object_08AD2204_link> child = bits(node->voice_data.f8);
        if (child != 0u) update_child(child, node);
        level = node->fE;
    }
}

// Class_08CD6C70_set_first_clamped_angle with other constants:
GT_FUNCTION(0x08AD26D8u, Class_08CD6C70_set_second_clamped_angle, Void, (Game &game, Ptr<Object_08AD1BE4> self, float degrees)) {
    const float pi = std::bit_cast<float>(0x40490FDBu);
    float angle = hot::psp_mul(degrees, std::bit_cast<float>(0xBC0EFA35u)) + pi;
    if (angle < 0.0f) {
        angle = 0.0f;
    } else if (!(angle < pi)) {
        angle = pi;
    }
    self->second_clamped_angle = angle;
}

GT_FUNCTION(0x08AD272Cu, func_08AD272C, Word, (Game &game, Ptr<Object_08AD1518> self)) {
    constexpr u32 kNodeSize = 0x7Cu;
    constexpr u32 kPoolObjects = 0x80u;
    const u32 lock = self + 0x40B0u;
    const Ptr<Object_08AD272C_sync> sync = address_of(self->sync);
    const Ptr<Object_08C3DAA0> pool = address_of(self->pool);
    GT_FRAME(0x20u);

    gt_libc_page_heap_heap_lock(game, lock);
    func_08AD5EC8(game);
    const s32 head = s16_at(game, pool);
    if (head >= 0) {
        Ptr<Object_08AD1BE4> node = pool + static_cast<u32>(head) * kNodeSize + 0xCu;
        while (node != 0u) {
            release_item_and_pool_node(game, self, node);
            const s32 next = s16(node->next_index);
            node = pool + static_cast<u32>(next) * kNodeSize + 0xCu;
            if (next < 0) break;
        }
    }
    func_08AD5ED0(game);
    gt_libc_page_heap_heap_unlock(game, lock);
    u32 result = LightMutex_delete_mutex(game, lock);

    // The pool's objects (`pool + 0xC` is never null or the end mark), the last one first.
    u32 object = pool + 0x3E0Cu - kNodeSize;
    for (u32 left = kPoolObjects; left != 0u; --left) {
        // `lw v0, 0(s0); lw v1, 0(v0); jalr v1`: v0 holds the vptr and v1 the target, so a callee that never writes
        // v0 (an empty virtual) leaves the vptr in v0.
        const u32 vptr = word(game, object);
        low_word_before(game, vptr); result = call_table(game, vptr, 0u, {object}).v0;
        object -= kNodeSize;
    }
    const Ptr<Object_08AD272C_listener> listener = sync->listener;
    if (listener != 0u) {
        result = call_pointer(game, *listener->callback, {listener, sync->f0}).v0;
        sync->f0 = 0u;
        sync->listener = 0u;
    }
    return result;
}

// release_item_under_lock(self): under the lock at o + 0x40B0 (o = self->+0x78): func_08AD5EC8(o->+0x29C), release_item_and_pool_node(o, self),
// func_08AD5ED0(o->+0x29C).
GT_FUNCTION(0x08AD2848u, release_item_under_lock, Word, (Game &game, Ptr<Object_08AD1BE4> self)) {
    const Ptr<Object_08AD1518> owner = self->matrix;
    const u32 lock = owner + 0x40B0u;
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, lock);
    func_08AD5EC8(game);
    release_item_and_pool_node(game, owner, self);
    func_08AD5ED0(game);
    frame.close();
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

// 0x08AD28A8 (a0 = object, a1 = entry): refreshes the entry's geometry from the object's field at +4 and hands three
// numbers to the entry's virtual slot 0xC. The object's virtual slot 8 runs first (a1 = 0, f12 = field[0x54]); the
// entry's +0x10 receives field[0x50] and its +0x14 the float 0x08AD11E4(object + 0x210, object + 0x234, field + 0x20,
// field + 0x2C) answers. 0x08B4AA68(frame, field + 0x20, object + 0x210) fills the frame's vector, whose
// (frame[0xC], frame[0x14]) is turned into an angle in quarter turns (0x08B4A430 with the sign of the negated second
// component, flipped to its absolute value when byte object[0x27A] is zero, times 0x3F22F983) into the entry's +0x18.
// The first slot 0xC call gets field[0x60], ramped by field[0x64] between field[0x68] and field[0x6C] when it is below
// that limit; then the value 0x08AD23E4(object, f12 = max(that ramp with field[0x70] as answer, f13 = object[0x260]),
// scaled by object[0x244], goes to slot 0xC with a1 = 1.
GT_FUNCTION(0x08AD28A8u, update_entry_spatial_parameters, Void, (Game &game, Ptr<Object_08AD1518> self, Ptr<Object_08AD28A8_1> entry)) {
    const Ptr<Object_08AD28A8_field> field = entry->f4;
    const Ptr<Object_08AD28A8_base> base = address_of(field->base);
    const Ptr<Object_08AD1040> state_block = address_of(self->state_block);
    GT_FRAME(0x90u);
    GT_LOCAL(Vector3, local_0, 0u);
    GT_LOCAL(Vector3, local_C, 0xCu);
    const float one = 1.0f;
    // The object's virtual slot 8, then field[0x50] into the entry.
    const u32 slot8 = entry->table->f8;
    const float amount = base->amount;
    call_pointer(game, slot8, {entry, 0u}, {amount});
    const float direct = base->direct;
    const Ptr<Vector3> scratch = address_of(self->state_block.f40);
    entry->direct_value = direct;
    const float geometry = compute_geometry_interpolation_ratio(game, scratch, self + 0x234u, address_of(base->f0), field + 0x2Cu);
    entry->geometry_value = geometry;
    // The frame's vector and the object's axis length.
    subtract_vector3(game, &local_0.x, address_of(base->f0), address_of(scratch->x));
    const float length = get_squared_length_vector3(game, &local_0);
    const float inverse = 1.0f / std::sqrt(length);
    float magnitude = hot::psp_mul(length, inverse);  // the jal's delay slot: f21 = length x (1 / sqrt(length))
    scale_vector3(game, &local_0.x, inverse);
    copy_matrix4_vfpu(game, frame.at(0x20u), state_block);
    transform_point_by_matrix4(game, address_of(local_C), frame.at(0x20u), base);
    // The angle: sqrt(y^2 + z^2) / object[0x254] below 1 takes sqrt(1 - (y / scale)^2) with the sign of -z, else -z.
    const float y = local_C.x;
    const float z = local_C.z;
    const float scale = self->scale;
    float angle_x = y;
    float angle_z = -z;
    if (std::sqrt(y * y + z * z) / scale < one) {
        angle_x = y / scale;
        angle_z = std::copysign(std::fabs(std::sqrt(one - angle_x * angle_x)), angle_z);
    }
    if (self->f27A == 0u) angle_z = std::fabs(angle_z);
    const float ratio = compute_arctangent2(game, angle_x, angle_z);
    entry->scaled_ratio = hot::psp_mul(ratio, std::bit_cast<float>(0x3F22F983u));
    // The entry's gain: field[0x60], ramped by field[0x64] between field[0x68] and field[0x6C].
    float gain = field->gain;
    if (field->f64 < one) {
        const Ptr<Vector3> ramp = field + 0x38u;  // the asm's $v0
        local_C.x = ramp->x;
        local_C.y = ramp->y;
        local_C.z = ramp->z;
        const float moved = dot_vector3(game, &local_0, &local_C);
        const float projected = compute_arccosine(game, moved);
        const float limit = field->f6C;
        if (projected < limit) {
            const float lower = field->lower;
            const float upper = field->f64;
            float scaled = upper;
            if (lower < projected) {
                float weight = (projected - lower) / (limit - lower);
                if (weight < 0.0f) {
                    weight = 0.0f;
                } else if (!(weight < one)) {
                    weight = one;
                }
                scaled = upper + hot::psp_mul(weight, one - upper);
            }
            gain = hot::psp_mul(gain, scaled);
        }
    }
    {
        const u32 slot = entry->table->slot;
        call_pointer(game, slot, {entry, 0u}, {gain});
    }
    const float ceiling = field->f70;
    if (magnitude < ceiling) magnitude = ceiling;
    const Ptr<Object_08AD28A8_table> table = entry->table;  // read in the jal's delay slot, before the call
    const float answer = compute_scaled_x_ratio(game, self, magnitude, self->f260);
    const u32 slot = table->slot;
    call_pointer(game, slot, {entry, 1u}, {hot::psp_mul(answer, state_block->spatial_factor)});
}

// One step of `dt`, under the lock at self + 0x40B0.
// With the byte at +0x279 set, it is cleared and every record of the chain of 124-byte records runs its virtual slot 0x58
// (each record holds the index of the next one; a negative index ends the chain).
// Then the parts are updated; every record of the set from select_voices_within_budget whose byte +0x21 is zero adds the square of what
// its virtual slot 0x10 answers, and the square root of that sum goes to +0x26C.
GT_FUNCTION(0x08AD2B50u, update_voices, Void, (Game &game, Ptr<Object_08AD1518> self, float dt)) {
    GT_FRAME(0x30u);
    const u32 lock = self + 0x40B0u;
    gt_libc_page_heap_heap_lock(game, lock);
    const Ptr<Object_08C3DAA0> records = address_of(self->pool);
    const Ptr<Object_08AD1040> part_address = address_of(self->state_block);
    if (self->f279 != 0u) {
        self->f279 = 0u;
        s32 index = static_cast<s16>(u16_at(game, records + 6u));
        if (index >= 0) {
            Ptr<Object_08AD2B50_record> record = records + ((static_cast<u32>(index) << 7u) - (static_cast<u32>(index) << 2u)) + 0xCu;
            while (record != 0u) {
                call_pointer(game, record->method_table->f58, {record});
                index = static_cast<s16>(record->index);
                record = records + ((static_cast<u32>(index) << 7u) - (static_cast<u32>(index) << 2u)) + 0xCu;
                if (index < 0) break;
            }
        }
    }
    update_look_at_matrix(game, part_address);
    const u32 pending = part_address->pending;
    part_address->pending = 0u;
    reap_expired_nodes(game, self);
    const float factor = self->f278 != 0u ? 1.0f : 0.0f;
    update_voice_nodes(game, self, 0u, dt, hot::psp_mul(factor, part_address->factor));
    float sum_of_squares = 0.0f;
    const u32 set = select_voices_within_budget(game, self->sync.f0);
    func_08AD5EC8(game);
    s32 member = signed_of(find_next_set_bit(game, set, 0u));
    while (member >= 0) {
        const Ptr<Object_08AD28A8_1> entry = Class_08CD6FA8_get_slot_address(game, self->sync.f0 + 8u, static_cast<u32>(member));
        update_entry_spatial_parameters(game, self, entry);
        if (entry->f21 == 0u) {
            const float answer = call_slot(game, entry, 0x10u, {entry}).f0;
            sum_of_squares = sum_of_squares + hot::psp_mul(answer, answer);
        }
        member = signed_of(find_next_set_bit(game, set, static_cast<u32>(member) + 1u));
    }
    const float root = std::sqrt(sum_of_squares);
    self->root = root;
    const Ptr<Object_08AD11C4> state = address_of(self->state);
    if (pending != 0u) (void)clamp_value_to_limit(game, state);
    state->root_bits = bits(self->root);
    update_level_envelope(game, pointer_cast<Object_08AD1374>(state), dt);
    const float level = state->level;
    update_voice_states(game, self->sync.f0, hot::psp_mul(level, self->f264));
    func_08AD5ED0(game);
    shift_chain_flag_bytes(game, self);
    gt_libc_page_heap_heap_unlock(game, lock);
}

// create_shared_pooled_object(shared_ptr *out, x) -> out: a shared pointer to x's object at +0x2A4 (allocate_slot),
// prepared by initialize_with_value, with a 20-byte control block (vtable 0x08CD6CD8, counts 1 / 1, deleter
// 0x08AD2848) registered by ignore_variadic_arguments; empty without it.
GT_FUNCTION(0x08AD2D48u, create_shared_pooled_object, Void, (Game &game, Ptr<Object_08AB86C0> out, Ptr<Object_08AD230C_1> x)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08AD230C> object = allocate_slot(game, address_of(x->pool));
    if (object == 0u) {
        out->f0 = 0u;
        out->f4 = 0u;
        return;
    }
    (void)initialize_with_value(game, object, x);
    out->f0 = object;
    const Ptr<Object_08C3DB14> control = static_cast<u32>(operator_new(game, 20u));
    control->method_table = methods_08CD6CD8;
    control->f4 = 1u;
    control->method = 0x08AD2848u;
    control->f8 = 1u;
    control->fC = object;
    out->f4 = control;
    (void)ignore_variadic_arguments(game, out + 0x4u, object, object, 1u);
}

GT_FUNCTION(0x08AD2E04u, func_08AD2E04, Word, (Game &game, Ptr<Object_08AD1518> self)) {
    constexpr u32 kNodeSize = 0x7Cu;
    constexpr u32 kPoolObjects = 0x80u;
    const u32 lock = self + 0x40B0u;
    const Ptr<Object_08AD272C_sync> sync = address_of(self->sync);
    const Ptr<Object_08C3DAA0> pool = address_of(self->pool);
    GT_FRAME(0x20u);

    gt_libc_page_heap_heap_lock(game, lock);
    func_08AD5EC8(game);
    const s32 head = s16_at(game, pool);
    if (head >= 0) {
        Ptr<Object_08AD1BE4> node = pool + static_cast<u32>(head) * kNodeSize + 0xCu;
        while (node != 0u) {
            release_item_and_pool_node(game, self, node);
            const s32 next = s16(node->next_index);
            node = pool + static_cast<u32>(next) * kNodeSize + 0xCu;
            if (next < 0) break;
        }
    }
    func_08AD5ED0(game);
    gt_libc_page_heap_heap_unlock(game, lock);
    u32 result = LightMutex_delete_mutex(game, lock);

    // The pool's objects (`pool + 0xC` is never null or the end mark), the last one first.
    u32 object = pool + 0x3E0Cu - kNodeSize;
    for (u32 left = kPoolObjects; left != 0u; --left) {
        // `lw v0, 0(s0); lw v1, 0(v0); jalr v1`: v0 holds the vptr and v1 the target, so a callee that never writes
        // v0 (an empty virtual) leaves the vptr in v0.
        const u32 vptr = word(game, object);
        low_word_before(game, vptr); result = call_table(game, vptr, 0u, {object}).v0;
        object -= kNodeSize;
    }
    const Ptr<Object_08AD272C_listener> listener = sync->listener;
    if (listener != 0u) {
        result = call_pointer(game, *listener->callback, {listener, sync->f0}).v0;
        sync->f0 = 0u;
        sync->listener = 0u;
    }
    return result;
}

// 0x08AD2F20 (a0 = self): sixteen-bit fields -1 at +4, +6, +8, +0xC, +0xE and 0 at +0xA, the vtable at +0, two
// 0x08AD5EBC sub-constructors at +0x14 and +0x44, 1.0f at +0x50 and 0x4C088344 at +0x24, zeros to +0x78; v0 = self+0x2C.
GT_FUNCTION(0x08AD2F20u, Class_08CD6C70_construct, Word, (Game &game, Ptr<Object_08AD1BE4> self)) {
    GT_FRAME(0x10u);
    self->fE = 0xFFFFu;
    self->next_index = 0xFFFFu;
    self->f8 = 0xFFFFu;
    self->reference_count = 0u;
    self->fC = 0xFFFFu;
    self->prev_index = 0xFFFFu;
    self->method_table = pointer_cast<Object_08AD1BE4_0>(methods_08CD6C70);
    func_08AD5EBC(game, address_of(self->voice_data));
    self->voice_data.f8 = 0.0f;
    func_08AD5EBC(game, address_of(self->f44));
    self->f50 = 1.0f;
    self->f44.f8 = 0.0f;
    self->f54 = 0.0f;
    self->first_vector.f0 = 0.0f;
    self->first_vector.f4 = 0x4C088344u;
    self->first_vector.z = 0u;
    self->second_vector.f0 = 0u;
    self->second_vector.z = 0u;
    self->second_vector.y = 0u;
    self->third_vector.f0 = 0u;
    self->third_vector.z = 0u;
    self->third_vector.y = 0u;
    self->matrix = 0u;
    return self + 0x2Cu;
}

// Class_08CD6C70_construct_2(this): constructor — vtable 0x08CD6C70, the ids +0x4..+0xE (-1, slot +0xA = 0), two
// func_08AD5EBC members (+0x14, +0x44), scale +0x50 = 1, the range +0x24 = 3.58e7, the rest cleared.
GT_FUNCTION(0x08AD2FE8u, Class_08CD6C70_construct_2, Void, (Game &game, Ptr<Object_08AD1BE4> self)) {
    for (const u32 at : {14u, 6u, 8u}) put16(game, self + at, 0xFFFFu);
    self->reference_count = 0u;
    self->fC = 0xFFFFu;
    self->prev_index = 0xFFFFu;
    self->method_table = pointer_cast<Object_08AD1BE4_0>(methods_08CD6C70);
    GT_FRAME(0x10u);
    (void)func_08AD5EBC(game, address_of(self->voice_data));
    self->voice_data.f8 = 0.0f;
    (void)func_08AD5EBC(game, address_of(self->f44));
    self->f50 = 1.0f;
    self->f44.f8 = 0.0f;
    self->f54 = 0.0f;
    self->first_vector.f0 = 0.0f;
    self->first_vector.f4 = 0x4C088344u;
    for (const u32 at : {40u, 44u, 52u, 48u, 56u, 64u, 60u, 120u}) put(game, self + at, 0u);
}

// 08AD30B0: init of the object at a0: sub-initialisers, the float/flag fields, a 0xA0 buffer into +0x29C via 08AD6AB8,
// one-time init of 0x08D77260/0x08D77268, then 08C3DECC and 08B28DCC.
GT_FUNCTION(0x08AD30B0u, initialize_voice_pool_object, Word, (Game &game, Ptr<Object_08AD1528> self)) {
    u32 result = 0u;
    {
        GT_FRAME(0x20u);
        reset_matrices(game, self);
        reset_08ad1528_record_fields(game, address_of(self->f1D0));
        self->f260 = float_of(0x42480000u);
        self->f268 = float_of(0x3F800000u);
        self->f250 = float_of(0x3F800000u);
        self->f254 = float_of(0x3F800000u);
        self->f258 = float_of(0x3F800000u);
        self->f25C = float_of(0x3F800000u);
        self->f264 = float_of(0x3F800000u);
        self->f27A = 1u;
        self->f26C = 0u;
        self->f270 = 0u;
        self->f272 = 0u;
        self->f274 = 0u;
        self->f276 = 0u;
        self->f278 = 0u;
        self->f279 = 0u;
        reset_to_default_values_2(game, address_of(self->f27C));
        const Ptr<Object_08AD6AB8> buffer = static_cast<u32>(operator_new(game, 0xA0u));
        initialize_voice_pool(game, buffer, 0x80u, 0x18u);
        self->member.allocation = buffer;
        if (g_voice_pool_object_is_ready == 0) {
            if (static_cast<u32>(cxa_guard_acquire(game, &g_voice_pool_object_is_ready)) != 0u) {
                g_voice_pool_object = methods_08CD6CF0;
                cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_voice_pool_object_is_ready));
            }
        }
        self->member.table = &g_voice_pool_object;
        func_08C3DECC(game, address_of(self->f2A4));
        result = LightMutex_create(game, address_of(self->mutex));
        self->f1D0.f70 = 0x3F800000u;
    }
    return result;
}

// find_named_entry_in_table(const vector *v, name) -> the first 32-byte entry whose name (+0x10) is name
// (gt_libc_strcmp), else 0.
GT_FUNCTION(0x08AD3310u, find_named_entry_in_table, Word, (Game &game, Ptr<Object_08AD3310> vector, Ptr<u8> name)) {
    const auto count = static_cast<s32>(vector->count);
    GT_FRAME(0x20u);
    Ptr<Object_08AD3310_result> entry = vector->entries;
    for (s32 i = 0; i < count; ++i, ++entry) {
        if (gt_libc_strcmp(game, address_of(entry->name[0u]), name) == 0u) {
            return entry;
        }
    }
    return 0u;
}

// add_entry_by_name(table = a0, name = a1): table[0] points at count = table[4] entries of 0x20 bytes whose name byte is at +0x10. When find_named_entry_in_table(table, name) answers non-zero v0 = 0. Otherwise the first entry with an empty name byte gets the name
// (libc_strncpy(entry + 0x10, name, 0xF), byte +0x1F = 0) and v0 = the entry; no free entry (or a count <= 0) gives 0.
// Branches the routes do not take (checked against the asm by hand): find_named_entry_in_table answering non-zero, a count <= 0 and a table without a free entry.
GT_FUNCTION(0x08AD337Cu, add_entry_by_name, Word, (Game &game, Ptr<Object_08AD3310> table, Ptr<u8> name)) {
    GT_FRAME(0x10u);
    const u32 known = find_named_entry_in_table(game, table, name);
      // the delay slot of the bnez: both paths
    if (known != 0u) return 0u;
    const s32 count = signed_of(table->count);
    if (count <= 0) return 0u;
    const Ptr<Object_08AD3310_result> base = table->entries;
    for (s32 i = 0; i < count; ++i) {
        const u32 offset = 0x20u * static_cast<u32>(i);
        if (static_cast<u32>(static_cast<s32>(static_cast<s8>(base->name[offset]))) != 0u) continue;
        libc_strncpy(game, address_of(base->name[offset]), name, 0xFu);
        table->entries->f1F[offset] = 0u;
        return offset + table->entries;
    }
    return 0u;
}

// 0x08AD34E0 (a0 = a container): for each of the container's +0x4 entries, 0x08AB93B4 runs on the entry (32 bytes at
// +0 + 32 * index) and the entry's byte +0x10 is cleared; the count is re-read every round, and v0 ends as the last entry (the
// count when the loop never runs).
GT_FUNCTION(0x08AD34E0u, release_all_entries_2, Word, (Game &game, Ptr<Object_08AD34E0> self)) {
    GT_FRAME(0x10u);
    Ptr<Object_08AC8CF0_result> result = self->f4;
    if (static_cast<s32>(result) > 0) {
        for (u32 index = 0u;;) {
            const u32 offset = index << 5;
            ++index;
            release_owned_buffer(game, self->buffer + offset);
            const Ptr<Object_08AC8CF0_result> entry = self->buffer + offset;
            entry->f10 = 0u;
            result = entry;
            if (static_cast<s32>(index) >= static_cast<s32>(self->f4)) break;
        }
    }
    return result;
}

GT_FUNCTION(0x08AD354Cu, func_08AD354C, Word, (Game &game)) {
    return get_dynres_string_member_value(game, pointer_cast<Object_08C1A0C4>(&g_dynres_string_member));
}

// construct_or_destroy_global with other constants:
GT_FUNCTION(0x08AD3558u, construct_or_destroy_global_2, Word, (Game &game, u32 initialize, u32 priority)) {
    if (initialize == 1u) {
        if (priority == 0xFFFFu) return Class_08CD6D20_construct(game, &g_dynres_string_member, text_08CB4A20, text_08CB4A30);
        return 0xFFFFu;
    }
    if (initialize != 0u) return 1u;
    if (priority == 0xFFFFu) return Class_08CD6D20_destroy(game, &g_dynres_string_member);
    return 0xFFFFu;
}

// 0x08AD3638: releases the three owned pointers of a0: the one at +0x1C (its vtable's slot +4 is called on it first, then it is cleared),
// then +0x20 and +0x24 through 0x08B61FC0 (each cleared). Every release stores 0 in its slot; v0 is the last value or callee result.
GT_FUNCTION(0x08AD3638u, release_owned_pointers, Void, (Game &game, Ptr<Object_08AC9240> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B1CEF0> first = self->table;
    self->capacity = 0u;
    if (first != 0u) {
        const Ptr<Object_08AD3638_vtable> vtable = first->method_table;
        call_address(game, vtable->release_method, {first});
    }
    const Ptr<Object_08B1CF70_1> second = self->f20;
    self->table = 0u;
    if (second != 0u) operator_delete_array(game, second);
    const Ptr<u32> third = self->slot_values;
    self->f20 = 0u;
    if (third != 0u) operator_delete_array(game, third);
    self->slot_values = 0u;
}

// set_capacity(this, n): when n differs from +0x18: release_owned_pointers(this), +0x18 = n, +0x20 = operator_new_array(n << 4), +0x1C = a new
// 56-byte object (operator_new) constructed by Class_08CD9350_construct_2(object, +0x20, n), +0x24 = operator_new_array(n << 2).
GT_FUNCTION(0x08AD36ACu, set_capacity, Void, (Game &game, Ptr<Object_08AC9240> self, u32 n)) {
    if (self->capacity == n) return;
    GT_FRAME(0x10u);
    (void)release_owned_pointers(game, self);
    self->capacity = n;
    self->f20 = static_cast<u32>(operator_new_array(game, n << 4));
    const Ptr<Object_08B1CEF0> object = static_cast<u32>(operator_new(game, 56u));
    (void)Class_08CD9350_construct_2(game, object, self->f20, n);
    self->table = object;
    self->slot_values = static_cast<u32>(operator_new_array(game, n << 2));
}

// set_named_slot_value(this, name, i, value): slot i of the +0x24 array = value, and the table +0x1C maps the 64-bit
// hash of name (compute_string_hash) to i (insert_entry_sorted).
GT_FUNCTION(0x08AD372Cu, set_named_slot_value, Void, (Game &game, Ptr<Object_08AC9240> self, Ptr<u8> name, u32 i, u32 value)) {
    self->slot_values[i] = value;
    const Ptr<Object_08B1CEF0> table = self->table;
    GT_FRAME(0x10u);
    const u64 hash = compute_string_hash(game, name);
    const auto sign = static_cast<u32>(static_cast<s32>(i) >> 31);
    insert_entry_sorted(game, table, name, static_cast<u32>(hash), static_cast<u32>(hash >> 32), i, sign);
}

// find_value_by_string_key(this, x) -> -1, or get_entry_value(this[7], r) once r = find_entry_index_by_64bit_key(this[7], x, compute_string_hash(x) as a 64-bit value) is not negative.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a negative find_entry_index_by_64bit_key result (answers -1).
GT_FUNCTION(0x08AD3798u, find_value_by_string_key, Word, (Game &game, Ptr<Object_08AD3798> self, u32 x)) {
    const Ptr<Object_08B1CEF0> target = self->target;
    GT_FRAME(0x10u);
    const u64 pair = compute_string_hash(game, x);
    const u32 r = find_entry_index_by_64bit_key(game, target, x, static_cast<u32>(pair), static_cast<u32>(pair >> 32));
    if (static_cast<s32>(r) < 0) {
        return 0xFFFFFFFFu;
    }
    return get_entry_value(game, self->target, r);
}

// func_08AD37F8(this, i) -> the word table[i] (table at +0x24).
GT_FUNCTION(0x08AD37F8u, func_08AD37F8, Word, (Game &game, Ptr<Object_08AD37F8> self, u32 index)) {
    return self->f24[index];
}

GT_FUNCTION(0x08AD380Cu, release_owned_pointers_and_free_member, Void, (Game &game, Ptr<Object_08AC9240> self)) {
    u32 member;
    {
        GT_FRAME(0x10u);
        release_owned_pointers(game, self);
        member = self->record_list.begin;
    }
    if (member == 0u) return;
    operator_delete(game, member);
}

// 0x08AD388C (a0 = object): 0x08C3E064(this, this), then the block +0x10..+0x24 and +0x30..+0x38 is zeroed.
// v0 = the address of the second block (this + 0x30).
GT_FUNCTION(0x08AD388Cu, initialize_and_clear_fields, Word, (Game &game, Ptr<Object_08AD388C> self)) {
    GT_FRAME(0x10u);
    func_08C3E064(game, pointer_cast<Object_0886B5A4>(self), self);
    self->f10 = 0u;
    self->f14 = 0u;
    self->f18 = 0u;
    self->f20 = 0u;
    self->f1C = 0u;
    self->f24 = 0u;
    self->f30 = 0u;
    self->f38 = 0u;
    self->f34 = 0u;
    return self + 0x30u;
}

// initialize_and_clear_fields_2(this): func_08C3E064(this, this), then +0x10, +0x14, +0x18, +0x1C, +0x20, +0x24, +0x30, +0x38, +0x34 = 0.
GT_FUNCTION(0x08AD38E4u, initialize_and_clear_fields_2, Void, (Game &game, Ptr<Object_0886B5A4> self)) {
    {
        GT_FRAME(0x10u);
        (void)func_08C3E064(game, self, self);
    }
    for (const u32 offset : {16u, 20u, 24u, 28u, 32u, 36u, 48u, 56u, 52u}) put(game, self + offset, 0u);
}

// Returns the element at index*48 in the array at word(a0+0x14), or 0 when a1 is negative or outside the
// unsigned count at word(a0+0x10).
GT_FUNCTION(0x08AD393Cu, get_record_by_index, Word, (Game &game, Ptr<Object_08AD393C> base, u32 index)) {
    if (static_cast<s32>(index) < 0 || index >= base->record_count) {
        return 0u;
    }
    return base->records + ((index << 6) - (index << 4));
}

// 0x08AD3970: scans the table at a0 (count at +0x10, base at +0x14, 0x30-byte records) and returns the index of the first record for which
// 0x08B35FD8(record, a1) returns 0; -1 when none does or the count is 0.
GT_FUNCTION(0x08AD3970u, find_record_index_by_key_2, Word, (Game &game, Ptr<Object_08AD393C> table, Ptr<u8> key)) {
    GT_FRAME(0x20u);
    const u32 count = table->record_count;
    s32 answer = -1;
    if (count != 0u) {
        Ptr<Object_08AD3970_record> record = table->records;
        for (u32 index = 0u; index != count; ++index) {
            const u32 status = gt_libc_strcmp(game, record->key_string, key);
            ++record;
            if (status == 0u) {
                answer = static_cast<s32>(index);
                break;
            }
        }
    }
    return static_cast<u32>(answer);
}

// get_global_object_field_18 with other constants:
GT_FUNCTION(0x08AD3B40u, get_global_object_field_10, Word, (Game &game)) {
    const Ptr<Object_08AD3B40_object> object = g_global_record_table;
    return object != 0u ? u32(object->f10) : 0u;
}

GT_FUNCTION(0x08AD3BA4u, find_global_record_by_key, Word, (Game &game, Ptr<u8> key)) {
    const Ptr<Object_08AD393C> head = g_global_record_table;
    if (head == 0u) {
        return 0u;
    }
    u32 found;
    {
        GT_FRAME(0x10u);
        found = find_record_index_by_key_2(game, head, key);
    }
    return get_record_by_index(game, head, found);
}

// Field 0x18 of the object in a global, or 0 without one.
GT_FUNCTION(0x08AD3BF8u, get_global_object_field_18, Word, (Game &game)) {
    const Ptr<Object_08AD3BF8_object> object = g_global_record_table;
    return object != 0u ? u32(object->f18) : 0u;
}

GT_FUNCTION(0x08AD3CDCu, relocate_first_pointer, Void, (Game &game, Ptr<Object_08AD3CDC> self, u32 delta)) {
    if (delta == 0u) return;
    const u32 answer = self->f0;
    const u32 relocated = delta + answer;
    if (answer == 0u) return;
    self->f0 = relocated;
}

GT_FUNCTION(0x08AD3CFCu, relocate_pointer_fields, Void, (Game &game, u32 self, u32 delta)) {
    if (delta == 0u) return;
    for (const u32 off : {0u, 8u, 0xCu, 0x10u, 0x14u, 0x18u, 0x1Cu}) { const u32 old = word(game, self + off);  if (old != 0u) put(game, self + off, (delta + old)); }
}

// get_cached_default_string(): the word 0x08D404D4 = get_string_or_default(0x08CB4A50, 0x08CB4A5C) the first time.
GT_FUNCTION(0x08AD3F40u, get_cached_default_string, Word, (Game &game)) {
    const u32 answer = g_cached_default_string;
    u32 result = answer;  // v0 ends as the word, or as the lookup's result
    if (answer != 0u) return result;
    GT_FRAME(0x10u);
    const u32 answer_2 = get_string_or_default(game, text_08CB4A50, text_08CB4A5C);
    result = answer_2;
    g_cached_default_string = answer_2;
    return result;
}

GT_FUNCTION(0x08AD3F84u, func_08AD3F84, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6D70;
    operator_delete(game, self);
}

// func_089518F4 with other constants:
GT_FUNCTION(0x08AD3F94u, func_08AD3F94, Void, (Game &game, Ptr<Object_08AD3F94> self, u32 value)) {
    self->f6 = static_cast<u16>(value);
}

GT_FUNCTION(0x08AD3F9Cu, func_08AD3F9C, Void, (Game &)) {
}

GT_FUNCTION(0x08AD3FA4u, func_08AD3FA4, Void, (Game &game, Ptr<Object_08AD3FA4> self, u32 value)) {
    self->f8 = value;
}

GT_FUNCTION(0x08AD3FACu, func_08AD3FAC, Void, (Game &game, Ptr<Object_08AD3FAC> self, u32 value)) {
    self->f10 = value;
}

GT_FUNCTION(0x08AD3FB4u, func_08AD3FB4, Void, (Game &game, Ptr<Object_08AD3FB4> self, u32 value)) {
    self->fC = value;
}

GT_FUNCTION(0x08AD3FF8u, func_08AD3FF8, Word, (Game &game, Ptr<Object_08ABEA40_1> self)) {
    return insert_node_sorted_3(game, self->root, self);
}

} // namespace gt::game
