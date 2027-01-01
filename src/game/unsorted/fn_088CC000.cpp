// Functions from 088CC000 on, in address order.
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08CE9.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/render/drawing.hpp"
#include "gt/render/lights.hpp"
#include "gt/render/matrices.hpp"
#include "gt/render/pixels.hpp"
#include "gt/render/transforms.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// 0x088CC114 (self, position): 34 steps of a three-vec3 ring buffer (36 entries of 0x24 bytes at self+0x640, its head
// word(self+0xB50) advancing by the step) turned into four 16-byte records each ({colour, x, y, z} at the buffer that
// 0x08B550E0(0x880) hands out), the colour from 0x088CB53C and the geometry from 0x088CC058. v0 = 0 when the flag byte
// self+0x28 is clear, -1 when the s32 self+0x2C is negative or self+0x30 is -1, else the last draw call's v0.
GT_FUNCTION(0x088CC114u, draw_colored_trail, Word, (Game &game, Ptr<Object_088CB910> self, u32 position_source)) {
    GT_FRAME(0x210u);
    GT_LOCAL(float[4], local_0, 0u);
    GT_LOCAL(float[4], local_20, 0x20u);
    GT_LOCAL(Object_088CC114_destination_copy_vec3, local_70, 0x70u);
    GT_LOCAL(Object_088CC114_destination_copy_vec3, local_B8, 0xB8u);
    GT_LOCAL(Object_088CB910_2, local_17C, 0x17Cu);
    GT_LOCAL(Object_088CB910_2, local_18C, 0x18Cu);
    GT_LOCAL(Object_088CB910_2, local_19C, 0x19Cu);
    const Ptr<Vector3> place = get_active_object_vector(game, position_source);
    put_float(game, frame.at(0x40u), place->x);
    put_float(game, frame.at(0x44u), place->y);
    put_float(game, frame.at(0x48u), place->z);
    put_float(game, frame.at(0x4Cu), 1.0f);
    if (self->f28 == 0u) {
        return 0u;
    }
    if (static_cast<s32>(self->f2C) < 0) {
        return 0xFFFFFFFFu;
    }
    if (self->f30 == 0xFFFFFFFFu) {
        return 0xFFFFFFFFu;
    }
    set_up_render_state(game);
    render::leave_switches(game, 0x481u);
    render::disable(game, 0x64u);
    render::disable(game, 0x78u);
    render::disable(game, 0x6Cu);
    render::enable(game, 0x70u);
    render::set_depth_test(game, 5u);
    render::set_depth_written(game, 0u);
    render::set_colour_written(game, 1u, 1u, 1u, 1u);
    render::disable(game, 0x6Du);
    render::enable(game, 0x8002u);
    render::enable(game, 0x6Fu);
    render::set_alpha_test_scaled(game, 6u, 0.0f);
    render::set_blend(game, 0x400u, 0x302u, 0x303u);
    func_08B57104(game);
    const Ptr<Object_088CC114_head> head = address_of(self->head);
    func_08B570FC(game);
    render::disable(game, 2u);
    const Ptr<Vector4> buffer = render::take_vertices(game, 0x880u);
    render::select_matrices(game, 0u);
    const float colour_end = std::bit_cast<float>(0x3E000000u);
    const float colour_mid = std::bit_cast<float>(0x3EBC0000u);
    const float colour_high = std::bit_cast<float>(0x3F7F0000u);
    const auto copy_vec3 = [&](Ptr<Object_088CC114_destination_copy_vec3> destination, Ptr<Object_088CC114_current> source) {
        destination->f0 = source->f0;
        destination->f4 = source->f4;
        destination->f8 = source->f8;
    };
    u32 written = 0u;
    for (u32 step = 0u; step < 0x22u; ++step) {
        const u32 base = head->f0 + step;
        const u32 index = static_cast<s32>(base) < 0x24 ? base : base - 0x24u;
        const u32 after = index + 1u;
        const u32 next = static_cast<s32>(after) < 0x24 ? after : after - 0x24u;
        const Ptr<Object_088CC114_current> current = address_of(self->current_array[index]);
        const Ptr<Object_088CC114_current> following = address_of(self->current_array[next]);
        copy_vec3(frame.at(0x148u), current);
        copy_vec3(frame.at(0x148u) + 0xCu, current + 0xCu);
        const float current_mid = current->midpoint;  // f21
        put_float(game, frame.at(0x160u), current->f18);
        put_float(game, frame.at(0x164u), current_mid);
        put_float(game, frame.at(0x168u), current->f20);
        copy_vec3(frame.at(0x124u), following);
        copy_vec3(frame.at(0x124u) + 0xCu, following + 0xCu);
        const float following_mid = following->midpoint;  // f22
        put_float(game, frame.at(0x13Cu), following->f18);
        put_float(game, frame.at(0x140u), following_mid);
        put_float(game, frame.at(0x144u), following->f20);
        copy_vec3(frame.at(0x100u), current);
        copy_vec3(frame.at(0x100u) + 0xCu, current + 0xCu);
        put_float(game, frame.at(0x118u), current->f18);
        put_float(game, frame.at(0x11Cu), current_mid);
        put_float(game, frame.at(0x120u), current->f20);
        const float current_high = current->f20;  // f20
        // The first colour: (0.125, 0.3671875, 0.99609375) scaled by the entry's high float, added to (1, 0, 0) scaled
        // by one minus its middle float.
        put_float(game, frame.at(0x30u), 1.0f);
        put_float(game, frame.at(0x34u), 0.0f);
        put_float(game, frame.at(0x38u), 0.0f);
        put_float(game, frame.at(0x3Cu), current_high);
        scale_vector4(game, frame.at(0x30u), 1.0f - current_mid);
        local_20[0] = colour_end;
        local_20[1] = colour_mid;
        local_20[2] = colour_high;
        local_20[3] = current_high;
        scale_vector4(game, &local_20[0], current_mid);
        for (u32 part = 0u; part < 4u; ++part) {
            put(game, frame.at(0x50u) + part * 4u, word(game, frame.at(0x30u) + part * 4u));
        }
        add_vector4(game, frame.at(0x50u), frame.at(0x50u), &local_20[0]);
        // The second colour, from the following entry.
        put_float(game, frame.at(0x10u), 1.0f);
        put_float(game, frame.at(0x14u), 0.0f);
        put_float(game, frame.at(0x18u), 0.0f);
        put_float(game, frame.at(0x1Cu), current_high);
        scale_vector4(game, frame.at(0x10u), 1.0f - following_mid);
        local_0[0] = colour_end;
        local_0[1] = colour_mid;
        local_0[2] = colour_high;
        local_0[3] = current_high;
        scale_vector4(game, &local_0[0], following_mid);
        for (u32 part = 0u; part < 4u; ++part) {
            put(game, frame.at(0x60u) + part * 4u, word(game, frame.at(0x10u) + part * 4u));
        }
        add_vector4(game, frame.at(0x60u), frame.at(0x60u), &local_0[0]);
        // Both colours, with the alpha words the second call reads set first (0x6C before the first call, 0x5C in its
        // delay slot).
        put_float(game, frame.at(0x6Cu), current_high);
        put_float(game, frame.at(0x5Cu), current_high);
        const u32 first_colour = pack_rgba_color(game, frame.at(0x50u));  // s7
        const u32 second_colour = pack_rgba_color(game, frame.at(0x60u));  // s5
        // Three spare cycles before the four picks (the original's own wait loop).
        for (u32 wait = 0u; wait < 3u; ++wait) {
        }
        // The four picks: the current entry's two vec3s and the following entry's two, each widened to a vec4.
        copy_vec3(frame.at(0xDCu), current);
        copy_vec3(frame.at(0xDCu) + 0xCu, current + 0xCu);
        put_float(game, frame.at(0xF4u), current->f18);
        put_float(game, frame.at(0xF8u), current_mid);
        put_float(game, frame.at(0xFCu), current_high);
        copy_vector_as_point_3(game, self, frame.at(0xDCu), frame.at(0x16Cu));
        copy_vec3(&local_B8, current);
        copy_vec3(frame.at(0xB8u) + 0xCu, current + 0xCu);
        put_float(game, frame.at(0xD0u), current->f18);
        put_float(game, frame.at(0xD4u), current_mid);
        put_float(game, frame.at(0xD8u), current_high);
        copy_vector_as_point_3(game, self, frame.at(0xC4u), &local_17C);
        copy_vec3(frame.at(0x94u), following);
        copy_vec3(frame.at(0x94u) + 0xCu, following + 0xCu);
        put_float(game, frame.at(0xACu), following->f18);
        put_float(game, frame.at(0xB0u), following_mid);
        put_float(game, frame.at(0xB4u), following->f20);
        copy_vector_as_point_3(game, self, frame.at(0x94u), &local_18C);
        copy_vec3(&local_70, following);
        copy_vec3(frame.at(0x70u) + 0xCu, following + 0xCu);
        put_float(game, frame.at(0x88u), following->f18);
        put_float(game, frame.at(0x8Cu), following_mid);
        put_float(game, frame.at(0x90u), following->f20);
        copy_vector_as_point_3(game, self, frame.at(0x7Cu), &local_19C);
        // 0x088CC058 extends each pick along the stroke and 0x08B5A7F0 normalises it; the first two records take the
        // current colour, the last two the following one.
        u32 quad = frame.at(0x16Cu);
        for (u32 part = 0u; part < 4u; ++part, quad += 0x10u) {
            step_toward_target_2(game, self, frame.at(0x40u), quad);
            render::transform_vector(game, quad, quad);
            const Ptr<Vector4> record = buffer + written * 16u;
            bits(record->x) = part < 2u ? first_colour : second_colour;
            record->y = float_at(game, quad);
            record->z = float_at(game, quad + 4u);
            record->w = float_at(game, quad + 8u);
            ++written;
        }
    }
    render::push_matrix(game);
    render::load_identity(game);
    render::set_vertices(game, buffer);
    render::set_vertex_format(game, 0u, 0u, 0x103u, 0u, 3u, 0u);
    render::draw_vertices(game, 4u, written);
    render::pop_matrix(game);
    render::disable(game, 0x8002u);
    render::set_depth_written(game, 1u);
    return render::enable(game, 0x6Du);
}

// draw_four_colored_trails(this, x): when is_entry_flag_set(this, 0) holds, draw_colored_trail(func_088CB360(i), x, +0x10,
// +0x14) for i 0..3.
GT_FUNCTION(0x088CC7B0u, draw_four_colored_trails, Word, (Game &game, Ptr<Object_088CB414> self, u32 x)) {
    u32 result = 0u;
    GT_FRAME(0x20u);
    if ((result = is_entry_flag_set(game, self, 0u)) == 0u) return result;
    for (u32 i = 0; i < 4u; ++i) {
        const Ptr<Object_088CB910> entry = func_088CB360(game, i);
        result = draw_colored_trail(game, entry, x);
    }
    return result;
}

// Class_08CC34D8_update_light_enables_and_upload(this, source, a, b): the four lights (func_088CB360(i)) are enabled (+0x28) when a is not
// off (virtual +0x44), b's flags (virtual +0x5C) have 0x400 without 0x1000 and b's id (virtual +0x64)
// matches the light's +0x2C; then +0x10 = source's +0x1C and the shared light table (a static, vtable
// 0x08CC3508) is uploaded (func_08AF1DC8).
GT_FUNCTION(0x088CC828u, Class_08CC34D8_update_light_enables_and_upload, Void, (Game &game, Ptr<Object_088CB414> self, Ptr<Object_088CC828_1> source, u32 a, u32 b)) {
    constexpr Ptr<u8> kGuard = table_08CE9B90;
    constexpr u32 kTable = &g_light_enables_method_table;
    self->f10 = source->f1C;
    {
        GT_FRAME(0x20u);
        const auto method = [&](Ptr<Object_088CC828_object_method> object, u32 offset) { return word(game, object->f0 + offset); };
        for (u32 i = 0u; i < 4u; ++i) {
            u32 on = (call_pointer(game, method(a, 68u), {a}).v0 ^ 1u) & 0xFFu;
            if ((call_pointer(game, method(b, 92u), {b}).v0 & 1024u) == 0u) on = 0u;
            if ((call_pointer(game, method(b, 92u), {b}).v0 & 4096u) != 0u) on = 0u;
            const u32 id = call_pointer(game, method(b, 100u), {b}).v0;
            const Ptr<Object_088CC828_light> light = func_088CB360(game, i);
            if ((id ^ light->light_id) != 0u) on = 0u;
            light->enabled = static_cast<u8>(static_cast<u8>(on));
        }
        if (*kGuard == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(kGuard))) != 0u) {
            put(game, kTable, methods_08CC3508);
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(kGuard));
            (void)libc_atexit(game, 0x088CC970u);
        }
    }
    func_08AF1DC8(game, source->f4, kTable, 1u);
}

GT_FUNCTION(0x088CC95Cu, func_088CC95C, Word, (Game &game)) {
    g_driving_line_display_object->method_table = methods_08CBF518;
    return methods_08CBF518;
}

GT_FUNCTION(0x088CC970u, func_088CC970, Word, (Game &game)) {
    g_light_enables_method_table = methods_08CC1730;
    return func_08AF20E8(game, &g_light_enables_method_table);
}

// Fills entry index (40 bytes each) of object with a placement for mode and descriptor
// (scale = f12, height = f13); adjuster, when not null, may adjust the matrix.
// first_tag and second_tag are stored in the entry and returned as a pair.
GT_FUNCTION(0x088CC988u, set_entry_placement, DoubleWord, (Game &game, Ptr<Object_088CB668> obj, u32 md, u32 dsc, u32 ix, u32 tg1, u32 tg2, Ptr<Object_088C4D5C> adj, float scl, float hgt)) {
    GT_FRAME(0xF0u);
    SavedAndReloaded saved(game, frame, {{16u, 0xA0u}, {17u, 0xA4u}, {18u, 0xA8u}, {19u, 0xACu}, {20u, 0xB0u},
                                          {21u, 0xB4u}, {22u, 0xB8u}, {23u, 0xBCu}, {30u, 0xC0u}, {31u, 0xC4u}});
    save_floats(game, frame, 0xD0u, 6u);
    auto &context = (&game)->ctx;
    GT_LOCAL(float[3], unit, 0u);
    const u32 matrix = frame.at(0x10u);
    const u32 request = frame.at(0x48u);
    const float raised = hgt + 1.0f;
    const Ptr<Object_088CB668_state> state = obj->state;
    put_float(game, request + 0x10u, scl);
    put(game, request + 0xCu, dsc);
    put(game, request + 0x8u, md);
    put(game, request, 3u);
    put(game, request + 0x4u, md == 4u ? 2u : 0u);
    put(game, request + 0x14u, 0u);
    const u32 inner = call_virtual(game, state, 0x1Cu, {state}).v0;
    call_virtual(game, inner, 0x8u, {inner, obj->state, request});
    const float mirrored = -float_at(game, request + 0x2Cu);
    const float across = float_at(game, request + 0x28u);
    const float upward = float_at(game, request + 0x30u);
    reset_surface_query_record(game, matrix);
    const u32 offset = ix * 40u;
    const Ptr<Object_088CC988_entry> entry = obj + offset + 0x30u;
    const Ptr<Object_088CC988_record> record = obj + offset;
    const Ptr<Vector3> position = address_of(entry->position);
    const Ptr<Vector3> direction = address_of(entry->direction);
    put8(game, frame.at(0x3Cu), 1u);
    put_float(game, matrix + 0x4u, raised);
    put_float(game, matrix, across);
    put_float(game, matrix + 0x8u, mirrored);
    position->x = across;
    position->z = mirrored;
    record->scale = scl;
    put(game, frame.at(0x40u), tg1);
    put(game, frame.at(0x44u), tg2);
    if (adj != 0u) call_virtual(game, adj, 0x18u, {adj, matrix});
    if (u8_at(game, frame.at(0x3Cu)) != 0u) {
        position->y = upward;
        record->f50 = tg1;
        record->f54 = tg2;
        direction->x = 0.0f;
        direction->y = 1.0f;
        direction->z = 0.0f;
    } else {
        position->y = float_at(game, matrix + 0xCu);
        tg1 = word(game, frame.at(0x40u));
        tg2 = word(game, frame.at(0x44u));
        const float y = float_at(game, frame.at(0x2Cu));
        const float z = float_at(game, frame.at(0x30u));
        const float x = float_at(game, frame.at(0x28u));
        record->f50 = tg1;
        record->f54 = tg2;
        direction->x = x;
        direction->y = y;
        direction->z = z;
        const float squared = get_squared_length_vector3(game, direction);
        scale_vector3(game, address_of(direction->x), 1.0f / std::sqrt(squared));
    }
    unit[0] = direction->x;
    unit[1] = direction->y;
    unit[2] = direction->z;
    scale_vector3(game, &unit[0], float_of(0x3D23D70Au));
    add_vector3(game, address_of(position->x), address_of(position->x), &unit[0]);
    for (unsigned n = 0u; n < 6u; ++n) context.fpr[20u + n] = float_at(game, frame.at(0xD0u + 4u * n));
    return pair(tg1, tg2);
}

// Stepped setup of self: two virtual calls on object (slots 0x18, 0x1C) give a source and a target; 36 steps of the source's
// base value, wrapped into [0, period), go through 0x088CC988 (option is its seventh argument).
GT_FUNCTION(0x088CCBCCu, build_entry_placements, Void, (Game &game, Ptr<Object_088CB668> self, Ptr<Object_088CB668_1> object, Ptr<Object_088C4D5C> option)) {
    GT_FRAME(0x40u);
    const u32 context = self->id;
    const u32 source = call_virtual(game, object, 0x18u, {object, context}).v0;
    const u32 context_again = self->id;
    const GuestResult target_result = call_virtual(game, object, 0x1Cu, {object, context_again});
    const u32 target = target_result.v0;
    if (target == 0u || source == 0u) return;
    // The next virtual calls do not set a1: each callee sees what the previous one left there.
    const Ptr<Object_088CB668_state> stepper = self->state;
    const GuestResult period_result = call_virtual(game, stepper, 0x14u, {stepper, target_result.a1});
    const float period = period_result.f0;
    const GuestResult base_result = call_virtual(game, source, 0x50u, {source, period_result.a1});
    const float base = base_result.f0;
    const float scale = self->f608;
    self->index = 0x23u;
    self->count = 0u;
    self->f5E0 = base + psp_mul(scale, 35.0f);
    self->f5E4 = base + psp_mul(scale, -0.0f);
    self->f5E8 = base;
    // f0 still holds the 35.0 of the multiplication: a period getter that writes nothing hands it back.
    float_before(game, 35.0f);
    wrap_angles_and_steps(game, self);
    self->f5F8 = 0u;
    self->f5FC = 0u;
    call_virtual(game, target, 0x10u, {target, frame.at(0u)});
    float value = base - psp_mul(self->f608, 0.0f);
    float element = float_at(game, frame.at(4u));
    while (period <= value) value = value - period;
    while (value < 0.0f) value = value + period;
    u32 mode = self->mode;
    float_before(game, 0.0f);  // f0 at the call, as the wrap above leaves it
    const u64 first = set_entry_placement(game, self, mode, 0u, 0u, self->f5F8, self->f5FC, option, value, element);
    element = self->f3C[0u].f0;
    self->f5F8 = static_cast<u32>(first);
    self->f5FC = static_cast<u32>(first >> 32);
    self->f5F0 = 0u;
    self->f5F4 = 0u;
    Ptr<Object_088CCBCC_cursor> cursor = address_of(self->cursor);
    for (u32 index = 1u; index != 0x24u; ++index) {
        const float offset = psp_mul(self->f608, static_cast<float>(signed_of(index)));
        value = base + offset;
        while (period <= value) value = value - period;
        // f0 at the call: the offset, or the 0.0 the test for a negative value loaded.
        float_before(game, value < 0.0f ? 0.0f : offset);
        while (value < 0.0f) value = value + period;
        mode = self->mode;
        const u64 stepped =
            set_entry_placement(game, self, mode, 0u, index, self->f5F0, self->f5F4, option, value, element);
        self->f5F0 = static_cast<u32>(stepped);
        self->f5F4 = static_cast<u32>(stepped >> 32);
        element = cursor->f0;
        ++cursor;
    }
    self->f635 = 1u;
}

// Builds the frame of element `index` (stride 40 at +0x30) from its own floats and the next element's (index + 1, or
// index - 35 when that reaches 0x24), normalises both directions, and writes three values to the 36-byte slot at +0x640,
// +0x64C and +0x658. Index 0x46 takes the two points in the other order.
GT_FUNCTION(0x088CD2FCu, compute_segment_edge_points, Void, (Game &game, Ptr<Object_088CB9B0> object, u32 index)) {
    GT_FRAME(0xD0u);
    GT_LOCAL(float[3], local_0, 0u);
    GT_LOCAL(float[3], local_C, 0xCu);
    GT_LOCAL(float[3], local_18, 0x18u);
    GT_LOCAL(float[3], local_24, 0x24u);
    GT_LOCAL(float[3], local_30, 0x30u);
    GT_LOCAL(float[3], local_3C, 0x3Cu);
    GT_LOCAL(float[3], local_48, 0x48u);
    GT_LOCAL(float[3], local_54, 0x54u);
    GT_LOCAL(Vector3, local_60, 0x60u);
    GT_LOCAL(Vector3, local_6C, 0x6Cu);
    GT_LOCAL(Vector3, local_78, 0x78u);
    GT_LOCAL(Vector3, local_84, 0x84u);
    const u32 index_times_8 = index << 3;
    const u32 index_times_32 = index << 5;
    const Ptr<Object_088CD2FC_element> element = object + (index_times_8 + index_times_32 + 0x30u);
    const u32 next_index = (signed_of(index + 1u) < 0x24) ? (index + 1u) : (index - 0x23u);
    const Ptr<Object_088CD2FC_next> next = address_of(object->next[next_index]);
    const float one = 1.0f;

    const float x = element->x, y = element->y, z = element->z;
    const float next_x = next->x, next_y = next->y, next_z = next->z;
    local_48[0] = x;
    local_48[1] = y;
    local_48[2] = z;
    local_54[0] = next_x;
    local_54[1] = next_y;
    local_54[2] = next_z;
    local_60.x = next->f14;
    local_60.y = next->f18;
    local_60.z = next->f1C;

    if (index == 0x46u) {
        local_3C[0] = next_x;
        local_3C[1] = next_y;
        local_3C[2] = next_z;
        subtract_vector3(game, &local_3C[0], &local_3C[0], &local_48[0]);
        local_78.x = local_3C[0];
        local_78.y = local_3C[1];
        local_78.z = local_3C[2];
    } else {
        local_30[0] = x;
        local_30[1] = y;
        local_30[2] = z;
        subtract_vector3(game, &local_30[0], &local_30[0], &local_54[0]);
        local_78.x = local_30[0];
        local_78.y = local_30[1];
        local_78.z = local_30[2];
    }

    const float normal_length = std::sqrt(get_squared_length_vector3(game, &local_78));
    scale_vector3(game, &local_78.x, one / normal_length);
    const float second_length = std::sqrt(get_squared_length_vector3(game, &local_60));
    scale_vector3(game, &local_60.x, one / second_length);
    cross_vector3_interleaved(game, &local_84, &local_60, &local_78);

    local_6C.x = local_84.x;
    local_6C.y = local_84.y;
    local_6C.z = local_84.z;
    const u32 slot = (index << 2) + index_times_32;
    const Ptr<Vector3> first_out = object + (slot + 0x640u);
    const Ptr<Vector3> second_out = object + (slot + 0x64Cu);

    const float third_length = std::sqrt(get_squared_length_vector3(game, &local_6C));
    scale_vector3(game, &local_6C.x, one / third_length);
    local_18[0] = local_6C.x;
    local_18[1] = local_6C.y;
    local_18[2] = local_6C.z;
    scale_vector3(game, &local_18[0], object->scale);

    local_24[0] = local_48[0];
    local_24[1] = local_48[1];
    local_24[2] = local_48[2];
    subtract_vector3(game, &local_24[0], &local_24[0], &local_18[0]);
    first_out->y = local_24[1];
    first_out->x = local_24[0];
    first_out->z = local_24[2];

    local_0[0] = local_6C.x;
    local_0[1] = local_6C.y;
    local_0[2] = local_6C.z;
    scale_vector3(game, &local_0[0], object->scale);

    local_C[0] = local_48[0];
    local_C[1] = local_48[1];
    local_C[2] = local_48[2];
    add_vector3(game, &local_C[0], &local_C[0], &local_0[0]);
    second_out->y = local_C[1];
    second_out->x = local_C[0];
    second_out->z = local_C[2];
    put_float(game, object + slot + 0x658u, object->edge_values[index].f0);
}

GT_FUNCTION(0x088CD5DCu, compute_all_segment_edge_points, Void, (Game &game, Ptr<Object_088CB9B0> self)) {
    GT_FRAME(0x10u);
    for (u32 index = 0u; index != 0x24u; ++index) compute_segment_edge_points(game, self, index);
}

// Class_08CC34D8_refresh_all_segment_edges(_, object, x): refresh_segment_edges_and_weights(func_088CB360(i), x, the float at +0x20 of object) for i 0..3.
GT_FUNCTION(0x088CD6D8u, Class_08CC34D8_refresh_all_segment_edges, Void, (Game &game, Ptr<Object_088CB414>, u32 object, u32 x)) {
    GT_FRAME(0x20u);
    for (u32 i = 0u; i < 4u; ++i) {
        const Ptr<Object_088CB9B0> entry = func_088CB360(game, i);
        refresh_segment_edges_and_weights(game, entry);
    }
}

// read_values_and_flags(this, object): read_vectors_from_object(this, object); this[0x11] = slot 0x48 of `object` (float); bits 0-3 of this[0x12] = the answers of slots 0x24, 0x28, 0x30, 0x34 (each inserted with
// `ins`, the word reloaded and stored after every call). v0 = the last answer.
// Branches: none, the function is straight-line.
GT_FUNCTION(0x088CDC48u, read_values_and_flags, Void, (Game &game, Ptr<Object_0888233C_1> self, Ptr<Object_0889DE44_2> object)) {
    GT_FRAME(0x10u);
    read_vectors_from_object(game, self, pointer_cast<Object_088CDE3C_1>(object));
    GuestResult result = call_pointer(game, object->vtable->f48, {object});
    self->f44 = result.f0;
    result = call_pointer(game, object->vtable->f24, {object});
    self->f48 = (self->f48 & ~1u) | (result.v0 & 1u);
    unsigned bit = 1u;
    for (const u32 slot : {0x28u, 0x30u, 0x34u}) {
        const Ptr<Object_088CDC48_vtable> vtable = object->vtable;
        const u32 answer = call_pointer(game, word(game, vtable + slot), {object, vtable}).v0;
        const u32 current = self->f48;
        const u32 value = (current & ~(1u << bit)) | ((answer & 1u) << bit);
        self->f48 = value;
        ++bit;
    }
}

// read_vectors_and_values(this, other): read_vectors_from_object(this, other), then three values read from `other` through its vtable: this[0x44] = (byte) slot 0x24, this[0x48] =
// slot 0x28 (a float), this[0x4C] = slot 0x2C, this[0x50] = slot 0x30. v0 / v1 / f0 are the last call's.
// Branches: none, the function is straight-line.
GT_FUNCTION(0x088CDCFCu, read_vectors_and_values, Void, (Game &game, Ptr<Object_088A84B0> self, Ptr<Object_088A84B0_1> other)) {
    GuestResult result;
    {
        GT_FRAME(0x10u);
        read_vectors_from_object(game, pointer_cast<Object_0888233C_1>(self), pointer_cast<Object_088CDE3C_1>(other));
        u32 slot = other->vtable->f24;
        result = call_pointer(game, slot, {other});
        self->f44 = static_cast<u8>(result.v0);
        slot = other->vtable->f28;
        low_word_before(game, other->vtable);
        result = call_address(game, slot, {other});
        bits(self->f48) = std::bit_cast<u32>(result.f0);
        slot = other->vtable->f2C;
        low_word_before(game, other->vtable);
        result = call_address(game, slot, {other});
        self->f4C = std::bit_cast<u32>(result.f0);
        slot = other->vtable->f30;
        low_word_before(game, other->vtable);
        result = call_address(game, slot, {other});
        self->f50 = std::bit_cast<u32>(result.f0);
    }
}

// copy_values_from_object(this, object): this[0] = slot 8, this[1] = slot 0x10, this[2] = slot 0x14, this[3] = slot 0xC, this[4] = slot 0x1C of `object` (floats, in f0); slot 0x18 fills this + 0x14 (a1 = this + 0x14),
// and the byte at this + 0x20 = slot 0x20. v0 = the last answer (a byte).
// Branches: none, the function is straight-line.
GT_FUNCTION(0x088CDD7Cu, copy_values_from_object, Void, (Game &game, Ptr<Object_088CDD7C> self, Ptr<Object_088CDD7C_1> object)) {
    GT_FRAME(0x10u);
    GuestResult result = call_pointer(game, object->vtable->f8, {object});
    self->f0 = result.f0;
    result = call_slot(game, object, 0x10u, {object});
    self->f4 = result.f0;
    result = call_slot(game, object, 0x14u, {object});
    self->f8 = result.f0;
    result = call_slot(game, object, 0xCu, {object});
    self->fC = result.f0;
    result = call_slot(game, object, 0x1Cu, {object});
    self->f10 = result.f0;
    call_slot(game, object, 0x18u, {object, self + 0x14u});
    const Ptr<Object_088CDD7C_vtable> vtable = object->vtable;
    const u32 value = call_pointer(game, vtable->method, {object, vtable}).v0;
    self->f20 = static_cast<u8>(value);
}

GT_FUNCTION(0x088CDE34u, func_088CDE34, Void, (Game &)) {
}

// 0x088CDE3C (a0 = an object, a1 = another one; v0 = the last virtual's answer): calls the virtual at +0x14 of a1 with
// (a1, a0), then the ones at +0x10, +0x18, +0x1C and +0x20 of a1 with a0 and the out-params at +0x10, +0x1C, +0x28 and
// +0x34; a zero answer from the last clears the 16 bytes at +0x34.
GT_FUNCTION(0x088CDE3Cu, read_vectors_from_object, Void, (Game &game, Ptr<Object_0888233C_1> self, Ptr<Object_088CDE3C_1> object)) {
    GT_FRAME(0x10u);
    call_pointer(game, object->table->f14, {object, self});
    const Ptr<Object_088CDE3C_table> table = object->table;  // the compiler leaves the table pointer in a2 for the rest
    call_pointer(game, table->method, {object, self + 0x10u, table});
    call_pointer(game, object->table->f18, {object, self + 0x1Cu, table});
    call_pointer(game, object->table->f1C, {object, self + 0x28u, table});
    if (call_pointer(game, object->table->f20, {object, self + 0x34u, table}).v0 == 0u) {
        const Ptr<Object_088CDE3C_state> state = address_of(self->state);
        state->f0 = 0u;
        state->fC = 0u;
        state->f4 = 0u;
        state->f8 = 0u;
    }
}

// Initialises the transform: zero vectors with a w of 1 in the first and last.
GT_FUNCTION(0x088CDEF0u, initialize_transform, Void, (Game &game, Ptr<Object_088CDEF0> self)) {
    self->f0 = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    self->fC = 1.0f;
    self->f10 = 0u;
    self->f18 = 0u;
    self->f14 = 0u;
    self->f1C = 0u;
    self->f24 = 0u;
    self->f20 = 0u;
    self->f28 = 0u;
    self->f30 = 0u;
    self->f2C = 0u;
    self->f34 = 0u;
    self->f38 = 1.0f;
    self->f40 = 0u;
    self->f3C = 0u;
}

// Signed byte +1 of the object at +4, or -1 without one.
GT_FUNCTION(0x088CDF50u, func_088CDF50, Word, (Game &game, Ptr<Object_088CDF50> self)) {
    const Ptr<Object_088CDF50_object> object = self->record;
    s32 value = -1;
    if (object != 0u) value = s8_at(game, object + 0x1u);
    return static_cast<u32>(value);
}

// Whether the object at +4 exists and has bit 0 of its first word set.
GT_FUNCTION(0x088CDF68u, Class_08CC3528_has_flag_bit_one, Word, (Game &game, Ptr<Object_088CDF50> self)) {
    const Ptr<Object_088CDF50_object> object = self->record;
    u32 result = 0u;
    if (object != 0u && (object->flags & 0x1u) != 0u) result = 1u;
    return result;
}

// Whether the attached record exists and has flag 0x2 set.
GT_FUNCTION(0x088CDF90u, Class_08CC3528_has_flag_bit_two, Word, (Game &game, Ptr<Object_088CDF50> self)) {
    const Ptr<Object_088CDF50_object> record = self->record;
    const u32 result = record != 0u && (record->flags & 0x2u) != 0u ? 1u : 0u;
    return result;
}

// Whether the attached record exists and has flag 0x4 set.
GT_FUNCTION(0x088CDFB8u, Class_08CC3528_has_flag_bit_four, Word, (Game &game, Ptr<Object_088CDF50> self)) {
    const Ptr<Object_088CDF50_object> record = self->record;
    const u32 result = record != 0u && (record->flags & 0x4u) != 0u ? 1u : 0u;
    return result;
}

// func_088CDF50 with other constants:
GT_FUNCTION(0x088CDFE0u, func_088CDFE0, Word, (Game &game, Ptr<Object_088CDF50> self)) {
    const Ptr<Object_088CDF50_object> object = self->record;
    s32 value = -1;
    if (object != 0u) value = s8_at(game, object + 0x2u);
    return static_cast<u32>(value);
}

// Signed halfword +4 of the object at +4, or 0 without one.
GT_FUNCTION(0x088CDFF8u, func_088CDFF8, Word, (Game &game, Ptr<Object_088CDF50> self)) {
    const Ptr<Object_088CDF50_object> object = self->record;
    s32 value = 0;
    if (object != 0u) value = object->f4;
    return static_cast<u32>(value);
}

GT_FUNCTION(0x088CE010u, func_088CE010, Word, (Game &game, Ptr<Object_088CDF50> self)) {
    const Ptr<Object_088CDF50_object> object = self->record;
    return object == 0u ? 0u : u32(object->f8);
}

GT_FUNCTION(0x088CE028u, func_088CE028, Word, (Game &game, Ptr<Object_088CDF50> self)) {
    const Ptr<Object_088CDF50_object> object = self->record;
    return object == 0u ? 0u : u32(object->fC);
}

GT_FUNCTION(0x088CE040u, func_088CE040, Word, (Game &game, Ptr<Object_088CDF50> self)) {
    const Ptr<Object_088CDF50_object> object = self->record;
    return object == 0u ? 0u : u32(object->f10);
}

GT_FUNCTION(0x088CE058u, func_088CE058, Word, (Game &game, Ptr<Object_088CDF50> self)) {
    const Ptr<Object_088CDF50_object> object = self->record;
    return object == 0u ? 0u : u32(object->f14);
}

GT_FUNCTION(0x088CE070u, func_088CE070, Word, (Game &game, Ptr<Object_088CDF50> self)) {
    const Ptr<Object_088CDF50_object> object = self->record;
    return object == 0u ? 0u : u32(object->f18);
}

// Element `index` of the table at +4 (field 0x1C), or 0 without a table.
GT_FUNCTION(0x088CE088u, Class_08CC3528_get_first_table_element, Word, (Game &game, Ptr<Object_088CDF50> self, u32 index)) {
    const Ptr<Object_088CDF50_object> table = self->record;
    const u32 value = table != 0u ? u32(table->first_table[index]) : 0u;
    return value;
}

// Class_08CC3528_get_first_table_element with other constants:
GT_FUNCTION(0x088CE0A8u, Class_08CC3528_get_second_table_element, Word, (Game &game, Ptr<Object_088CDF50> self, u32 index)) {
    const Ptr<Object_088CDF50_object> table = self->record;
    const u32 value = table != 0u ? u32(table->second_table[index]) : 0u;
    return value;
}

// Whether the attached record exists and has flag 0x8 set.
GT_FUNCTION(0x088CE0C8u, Class_08CC3528_has_flag_bit_eight, Word, (Game &game, Ptr<Object_088CDF50> self)) {
    const Ptr<Object_088CDF50_object> record = self->record;
    const u32 result = record != 0u && (record->flags & 0x8u) != 0u ? 1u : 0u;
    return result;
}

// Whether the attached record exists and has flag 0x10 set.
GT_FUNCTION(0x088CE0F0u, Class_08CC3528_has_record_flag_bit_4, Word, (Game &game, Ptr<Object_088CDF50> self)) {
    const Ptr<Object_088CDF50_object> record = self->record;
    const u32 result = record != 0u && (record->flags & 0x10u) != 0u ? 1u : 0u;
    return result;
}

// Whether the attached record exists and has flag 0x20 set.
GT_FUNCTION(0x088CE118u, Class_08CC3528_has_record_flag_bit_5, Word, (Game &game, Ptr<Object_088CDF50> self)) {
    const Ptr<Object_088CDF50_object> record = self->record;
    const u32 result = record != 0u && (record->flags & 0x20u) != 0u ? 1u : 0u;
    return result;
}

// Whether the attached record exists and has flag 0x40 set.
GT_FUNCTION(0x088CE140u, Class_08CC3528_has_record_flag_bit_6, Word, (Game &game, Ptr<Object_088CDF50> self)) {
    const Ptr<Object_088CDF50_object> record = self->record;
    const u32 result = record != 0u && (record->flags & 0x40u) != 0u ? 1u : 0u;
    return result;
}

// Whether the attached record exists and has flag 0x80 set.
GT_FUNCTION(0x088CE168u, Class_08CC3528_has_record_flag_bit_7, Word, (Game &game, Ptr<Object_088CDF50> self)) {
    const Ptr<Object_088CDF50_object> record = self->record;
    const u32 result = record != 0u && (record->flags & 0x80u) != 0u ? 1u : 0u;
    return result;
}

// Float +0x9C of the object at +4, or 0 without one.
GT_FUNCTION(0x088CE190u, func_088CE190, Float, (Game &game, Ptr<Object_088CDF50> self)) {
    const Ptr<Object_088CDF50_object> object = self->record;
    float value = 0.0f;
    if (object != 0u) value = object->f9C;
    return value;
}

// Class_08CC3528_has_flag_bit_one with other constants:
GT_FUNCTION(0x088CE1A8u, Class_08CC3528_has_state_flag_bit_0, Word, (Game &game, Ptr<Object_088CDF50> self)) {
    const Ptr<Object_088CDF50_object> object = self->record;
    u32 result = 0u;
    if (object != 0u && (object->state_flags & 0x1u) != 0u) result = 1u;
    return result;
}

GT_FUNCTION(0x088CE1D0u, func_088CE1D0, Word, (Game &game, Ptr<Object_088CDF50> self)) {
    const Ptr<Object_088CDF50_object> object = self->record;
    s32 value = -1;
    if (object != 0u) value = s8_at(game, object + 0xA1u);
    return static_cast<u32>(value);
}

// Whether the object at +4 has bit 16 of its flags (+0xA0) set.
GT_FUNCTION(0x088CE1E8u, Class_08CC3528_has_state_flag_bit_16, Word, (Game &game, Ptr<Object_088CDF50> self)) {
    const Ptr<Object_088CDF50_object> object = self->record;
    u32 set = 0u;
    if (object != 0u && (object->state_flags & 0x10000u) != 0u) set = 1u;
    return set;
}

// Class_08CC3528_has_state_flag_bit_16 with other constants:
GT_FUNCTION(0x088CE214u, Class_08CC3528_has_state_flag_bit_17, Word, (Game &game, Ptr<Object_088CDF50> self)) {
    const Ptr<Object_088CDF50_object> object = self->record;
    u32 set = 0u;
    if (object != 0u && (object->state_flags & 0x20000u) != 0u) set = 1u;
    return set;
}

// func_088A1420 with other constants:
GT_FUNCTION(0x088CE240u, func_088CE240, Word, (Game &game, Ptr<Object_088CE240> self)) {
    const Ptr<Object_088CE240_object> object = self->record;
    return object != 0u ? u32(object->f24) : 0u;
}

GT_FUNCTION(0x088CE258u, func_088CE258, Word, (Game &game, Ptr<Object_088CE240> self)) {
    const Ptr<Object_088CE240_object> object = self->record;
    return object != 0u ? u32(object->f25) : 0u;
}

GT_FUNCTION(0x088CE270u, func_088CE270, Word, (Game &game, Ptr<Object_088CE240> self)) {
    const Ptr<Object_088CE240_object> object = self->record;
    return object != 0u ? u32(object->f26) : 0u;
}

GT_FUNCTION(0x088CE288u, func_088CE288, Word, (Game &game, Ptr<Object_088CE240> self)) {
    const Ptr<Object_088CE240_object> object = self->record;
    return object != 0u ? u32(object->f27) : 0u;
}

// The 64-bit value behind the pointer at +4, or 0.
GT_FUNCTION(0x088CE2A0u, get_record_first_doubleword, DoubleWord, (Game &game, Ptr<Object_088CE240> self)) {
    const Ptr<Object_088CE240_object> pointer = self->record;
    const u64 result = pair(0u, 0u);
    if (pointer != 0u) {
        return pair(pointer->first_value_low, pointer->first_value_high);
    }
    return result;
}

GT_FUNCTION(0x088CE2C0u, func_088CE2C0, Word, (Game &game, Ptr<Object_088CE240> self)) {
    const Ptr<Object_088CE240_object> object = self->record;
    return object != 0u ? u8_at(game, object + 0x34u) : 0u;
}

GT_FUNCTION(0x088CE2D8u, has_record_flag_bit_16, Word, (Game &game, Ptr<Object_088CE240> self)) {
    const Ptr<Object_088CE240_object> object = self->record;
    u32 set = 0u;
    if (object != 0u && (object->flags & 0x10000u) != 0u) set = 1u;
    return set;
}

GT_FUNCTION(0x088CE304u, has_record_flag_bit_17, Word, (Game &game, Ptr<Object_088CE240> self)) {
    const Ptr<Object_088CE240_object> object = self->record;
    u32 set = 0u;
    if (object != 0u && (object->flags & 0x20000u) != 0u) set = 1u;
    return set;
}

// Five-bit field (bits 8-12) of the object at +4, or 0 without one.
GT_FUNCTION(0x088CE330u, get_record_five_bit_field, Word, (Game &game, Ptr<Object_088CE240> self)) {
    const Ptr<Object_088CE240_object> object = self->record;
    u32 field = 0u;
    if (object != 0u) field = (object->flags >> 8) & 0x1Fu;
    return field;
}

// Whether the attached record exists and has flag 0x2000 set.
GT_FUNCTION(0x088CE34Cu, has_record_flag_bit_13, Word, (Game &game, Ptr<Object_088CE240> self)) {
    const Ptr<Object_088CE240_object> record = self->record;
    const u32 result = record != 0u && (record->flags & 0x2000u) != 0u ? 1u : 0u;
    return result;
}

// Signed halfword of the record, 0 without one.
GT_FUNCTION(0x088CE374u, func_088CE374, Word, (Game &game, Ptr<Object_088CE240> self)) {
    const Ptr<Object_088CE240_object> record = self->record;
    u32 value = 0u;
    if (record != 0u) value = static_cast<u32>(record->f28);
    return value;
}

// Signed halfword of the record, 0 without one.
GT_FUNCTION(0x088CE38Cu, func_088CE38C, Word, (Game &game, Ptr<Object_088CE240> self)) {
    const Ptr<Object_088CE240_object> record = self->record;
    u32 value = 0u;
    if (record != 0u) value = static_cast<u32>(record->f2A);
    return value;
}

// Whether the attached record exists and has flag 0x4000 set.
GT_FUNCTION(0x088CE3A4u, has_record_flag_bit_14, Word, (Game &game, Ptr<Object_088CE240> self)) {
    const Ptr<Object_088CE240_object> record = self->record;
    const u32 result = record != 0u && (record->flags & 0x4000u) != 0u ? 1u : 0u;
    return result;
}

// Signed halfword of the record, 0 without one.
GT_FUNCTION(0x088CE3ECu, func_088CE3EC, Word, (Game &game, Ptr<Object_088CE240> self)) {
    const Ptr<Object_088CE240_object> record = self->record;
    u32 value = 0u;
    if (record != 0u) value = static_cast<u32>(record->f2C);
    return value;
}

GT_FUNCTION(0x088CE404u, func_088CE404, Word, (Game &game, Ptr<Object_088CE240> self)) {
    const Ptr<Object_088CE240_object> object = self->record;
    return object == 0u ? 0u : u32(object->f18);
}

GT_FUNCTION(0x088CE41Cu, has_record_flag_bit_18, Word, (Game &game, Ptr<Object_088CE240> self)) {
    const Ptr<Object_088CE240_object> object = self->record;
    u32 set = 0u;
    if (object != 0u && (object->flags & 0x40000u) != 0u) set = 1u;
    return set;
}

// Whether the attached record exists and has flag 0x8000 set.
GT_FUNCTION(0x088CE448u, has_record_flag_bit_15, Word, (Game &game, Ptr<Object_088CE240> self)) {
    const Ptr<Object_088CE240_object> record = self->record;
    const u32 result = record != 0u && (record->flags & 0x8000u) != 0u ? 1u : 0u;
    return result;
}

GT_FUNCTION(0x088CE470u, has_record_flag_bit_19, Word, (Game &game, Ptr<Object_088CE240> self)) {
    const Ptr<Object_088CE240_object> object = self->record;
    u32 set = 0u;
    if (object != 0u && (object->flags & 0x80000u) != 0u) set = 1u;
    return set;
}

// Word of the record, -1 without one.
GT_FUNCTION(0x088CE49Cu, func_088CE49C, Word, (Game &game, Ptr<Object_088CE240> self)) {
    const Ptr<Object_088CE240_object> record = self->record;
    return record != 0u ? u32(record->f30) : 0xFFFFFFFFu;
}

GT_FUNCTION(0x088CE4B4u, has_record_flag_bit_20, Word, (Game &game, Ptr<Object_088CE240> self)) {
    const Ptr<Object_088CE240_object> object = self->record;
    u32 set = 0u;
    if (object != 0u && (object->flags & 0x100000u) != 0u) set = 1u;
    return set;
}

GT_FUNCTION(0x088CE4E0u, has_record_flag_bit_21, Word, (Game &game, Ptr<Object_088CE240> self)) {
    const Ptr<Object_088CE240_object> object = self->record;
    u32 set = 0u;
    if (object != 0u && (object->flags & 0x200000u) != 0u) set = 1u;
    return set;
}

// Word of the record, -1 without one.
GT_FUNCTION(0x088CE52Cu, func_088CE52C, Word, (Game &game, Ptr<Object_088CE240> self)) {
    const Ptr<Object_088CE240_object> record = self->record;
    return record != 0u ? u32(record->f3C) : 0xFFFFFFFFu;
}

// Start value of the record at +4 less its rate (+0xC) over 60, times the time at +0xC.
GT_FUNCTION(0x088CE56Cu, Class_08CC3630_get_linearly_decayed_value, Float, (Game &game, Ptr<Object_088CE56C> self)) {
    const Ptr<Object_088CE56C_record> record = self->left_record;
    const float time = self->left_weight;
    const float scaled = hot::psp_mul(record->decay_rate, std::bit_cast<float>(0xBC888889u));
    return record->base_value + hot::psp_mul(scaled, time);
}

GT_FUNCTION(0x088CE598u, Class_08CC3630_blend_fourth_field, Float, (Game &game, Ptr<Object_088CE56C> self)) {
    const Ptr<Object_088CE56C_record> left = self->left_record;
    const Ptr<Object_088CE598_right> right = self->right_record;
    const float rightWeight = self->right_weight;
    const float leftValue = left->decay_rate;
    const float rightValue = right->fC;
    const float leftWeight = self->left_weight;
    const float rightTerm = hot::psp_mul(rightValue, rightWeight);
    const float leftTerm = hot::psp_mul(leftValue, leftWeight);
    return leftTerm + rightTerm;
}

GT_FUNCTION(0x088CE5C0u, Class_08CC3630_blend_second_field, Float, (Game &game, Ptr<Object_088CE56C> self)) {
    const Ptr<Object_088CE56C_record> left = self->left_record;
    const Ptr<Object_088CE598_right> right = self->right_record;
    const float rightWeight = self->right_weight;
    const float leftValue = left->f4;
    const float rightValue = right->f4;
    const float leftWeight = self->left_weight;
    const float rightTerm = hot::psp_mul(rightValue, rightWeight);
    const float leftTerm = hot::psp_mul(leftValue, leftWeight);
    return leftTerm + rightTerm;
}

GT_FUNCTION(0x088CE5E8u, Class_08CC3630_blend_third_field, Float, (Game &game, Ptr<Object_088CE56C> self)) {
    const Ptr<Object_088CE56C_record> left = self->left_record;
    const Ptr<Object_088CE598_right> right = self->right_record;
    const float rightWeight = self->right_weight;
    const float leftValue = left->f8;
    const float rightValue = right->f8;
    const float leftWeight = self->left_weight;
    const float rightTerm = hot::psp_mul(rightValue, rightWeight);
    const float leftTerm = hot::psp_mul(leftValue, leftWeight);
    return leftTerm + rightTerm;
}

GT_FUNCTION(0x088CE610u, Class_08CC3630_blend_fifth_field, Float, (Game &game, Ptr<Object_088CE56C> self)) {
    const Ptr<Object_088CE56C_record> left = self->left_record;
    const Ptr<Object_088CE598_right> right = self->right_record;
    const float rightWeight = self->right_weight;
    const float leftValue = left->f10;
    const float rightValue = right->f10;
    const float leftWeight = self->left_weight;
    const float rightTerm = hot::psp_mul(rightValue, rightWeight);
    const float leftTerm = hot::psp_mul(leftValue, leftWeight);
    return leftTerm + rightTerm;
}

GT_FUNCTION(0x088CE638u, func_088CE638, Word, (Game &game, Ptr<Object_088CE56C> self)) {
    const Ptr<Object_088CE598_right> inner = self->right_record;
    return inner->f20;
}

GT_FUNCTION(0x088CE714u, func_088CE714, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    return func_088D9F80(game, self->owner);
}

GT_FUNCTION(0x088CE71Cu, func_088CE71C, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    return func_088DA168(game, self->owner);
}

GT_FUNCTION(0x088CE724u, func_088CE724, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    return func_088DA160(game, self->owner);
}

GT_FUNCTION(0x088CE72Cu, func_088CE72C, Word, (Game &game, Ptr<Object_08867D0C_1> self, u32 value)) {
    return link_and_get_slot_part(game, self->owner, value);
}

// Looks the object up and forwards to its vtable slot 8.
GT_FUNCTION(0x088CE734u, Class_08CC3660_call_entry_vehicle_virtual, Word, (Game &game, Ptr<Object_08867D0C_1> self, u32 lookup_key)) {
    u32 result = 0u;
    Ptr<Object_088CE734_found> found = 0u;
    {
        GT_FRAME(0x10u);
        found = (result = get_entry_vehicle_2(game, self->owner, lookup_key));
    }
    if (found == 0u) return result;
    const Ptr<Object_088CE734_table> table = found->table;
    const u32 method = table->method;
    low_word_before(game, method);
    return call_pointer(game, method, {found}).v0;
}

GT_FUNCTION(0x088CE7F0u, func_088CE7F0, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    return query_member_if_present(game, self->owner);
}

GT_FUNCTION(0x088CE7F8u, func_088CE7F8, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    return query_member_or_zero(game, self->owner);
}

GT_FUNCTION(0x088CE800u, func_088CE800, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    return func_088DA680(game, self->owner);
}

GT_FUNCTION(0x088CE808u, func_088CE808, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    return func_088DA6A0(game);
}

GT_FUNCTION(0x088CE820u, func_088CE820, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    return get_sector_count(game, self->owner);
}

// Calls the routine on the object at +0x5C8 of the one at +4.
GT_FUNCTION(0x088CE828u, Class_08CC3660_call_routine_on_submember, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08865F04_2> owner = self->owner;
    return func_08917888(game, owner->observer);
}

// Class_08CC3660_is_online_on(this) -> race_parameter::online_on(&this->ptr4->member4).
GT_FUNCTION(0x088CE848u, Class_08CC3660_is_online_on, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    GT_FRAME(0x10u);
    return RaceParameter_online_on(game, self->owner + 0x4u);
}

GT_FUNCTION(0x088CE868u, func_088CE868, DoubleWord, (Game &game, Ptr<Object_08867D0C_1> self)) {
    return get_delayed_time_left(game, self->owner);
}

// Asks the object (vtable slot 0x44) for a value and hands it to the target object at +4.
GT_FUNCTION(0x088CE870u, Class_08CC3660_get_remaining_or_elapsed_ms, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    Ptr<Object_08865F04_2> target_object = 0u;
    u32 value = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088CD73C_table> table = self->method_table;
        const u32 method = table->remaining_time_method;
        target_object = self->owner;
        value = call_pointer(game, method, {self}).v0;
    }
    return get_remaining_or_elapsed_ms(game, target_object, value);
}

// Follows self+4, then +0x618, and reads +0x230.
GT_FUNCTION(0x088CE8A4u, func_088CE8A4, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    const Ptr<Object_08865F04_2> first = self->owner;
    const Ptr<Object_088D1858_2> second = pointer_cast<Object_088D1858_2>(first->race_session.channel.head);
    return second->threshold_entry.f4;
}

// Class_08CC3660_has_any_slot(this) -> whether this->ptr4 has any slot (func_088D9F80).
GT_FUNCTION(0x088CE8B4u, Class_08CC3660_has_any_slot, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    GT_FRAME(0x10u);
    return func_088D9F80(game, self->owner) != 0u ? 1u : 0u;
}

// func_088CE8D4(this) -> func_088D9E58(the object at +0x4).
GT_FUNCTION(0x088CE8D4u, func_088CE8D4, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    const Ptr<Object_08865F04_2> object = self->owner;
    GT_FRAME(0x10u);
    return func_088D9E58(game, object);
}

GT_FUNCTION(0x088CE8F0u, func_088CE8F0, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    const Ptr<Object_08865F04_2> object = self->owner;
    GT_FRAME(0x10u);
    return func_088DA0BC(game, object);
}

GT_FUNCTION(0x088CE90Cu, func_088CE90C, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    return func_088DAD08(game, self->owner);
}

// func_088CE914(this) -> 1 when func_088D9E58(this->ptr4) holds and ptr4's byte at +0x5B8 is clear.
GT_FUNCTION(0x088CE914u, func_088CE914, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    GT_FRAME(0x10u);
    u32 result = 0u;
    if (func_088D9E58(game, self->owner) != 0u &&
        self->owner->gated_state == 0u) {
        result = 1u;
    }
    return result;
}

GT_FUNCTION(0x088CE95Cu, func_088CE95C, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    const Ptr<Object_08865F04_2> inner = self->owner;
    return inner->first_busy_flag;
}

GT_FUNCTION(0x088CE968u, func_088CE968, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    return static_cast<u32>(get_time_milliseconds(game, self->owner));
}

GT_FUNCTION(0x088CE970u, func_088CE970, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    return func_088D699C(game);
}

// Next value of a global 64-bit id whose high word is zero.
GT_FUNCTION(0x088CE978u, Class_08CC3660_get_next_global_id, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 id = g_next_global_id;
    local_4 = 0u;
    const u64 result = pair(id, local_4);
    g_next_global_id = id + 1u;
    return result;
}

// Class_08CC3660_count_entries_matching_own_value(this): count_entries_by_object_value(object, the byte func_088D4FC0(object + 4)) for the object at +0x4.
GT_FUNCTION(0x088CE9A0u, Class_08CC3660_count_entries_matching_own_value, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    const Ptr<Object_08865F04_2> object = self->owner;
    u32 value;
    {
        GT_FRAME(0x10u);
        value = func_088D4FC0(game, address_of(object->course_codes[0u]));
    }
    return count_entries_by_object_value(game, object, value);
}

GT_FUNCTION(0x088CE9D0u, func_088CE9D0, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    return RaceParameter_race_type(game, self->owner + 0x4u);
}

// fill_record_from_text with other constants:
GT_FUNCTION(0x088CE9DCu, Class_08CC3660_is_with_ghost, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    GT_FRAME(0x10u);
    return RaceParameter_with_ghost(game, self->owner + 0x4u);
}

GT_FUNCTION(0x088CE9FCu, func_088CE9FC, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    return RaceParameter_race_limit_laps(game, self->owner + 0x4u);
}

GT_FUNCTION(0x088CEA08u, func_088CEA08, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    return RaceParameter_complete_laps(game, self->owner + 0x4u);
}

// Calls the routine on the object at +0x5C8 of the one at +4.
GT_FUNCTION(0x088CEA14u, Class_08CC3660_call_second_submember_routine, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08865F04_2> owner = self->owner;
    return func_08917898(game, owner->observer);
}

// 0x088CEA34: initialise the fields at +0xE8 (1.0f) and +0x130 (0x78) and clear the five words at
// +0x128/+0x12C/+0x134/+0x138/+0x13C.
GT_FUNCTION(0x088CEA34u, reset_scalar_fields, Void, (Game &game, Ptr<Object_088CEA34> self)) {
    const u32 one = bits_of(1.0f);
    bits(self->default_divisor) = one;
    self->countdown_timer = 0x78u;
    self->f134 = 0u;
    self->counter = 0u;
    self->ratio_mode = 0u;
    self->f138 = 0.0f;
    self->short_divisor = 0.0f;
}

GT_FUNCTION(0x088CEA60u, clear_six_words_2, Void, (Game &game, Ptr<Object_088CEA34> self)) {
    for (const u32 at : {0xC4u, 0x114u, 0x118u, 0x11Cu, 0x120u, 0xC0u}) put(game, self + at, 0u);
}

// 0x088CEA7C: decodes the record at a1 (bytes) into the structure at a0 (floats from +0x14, flag and byte copies from +0x34,
// halfwords and words as multiples of the bytes).
GT_FUNCTION(0x088CEA7Cu, decode_parameter_record, Void, (Game &game, Ptr<Object_088CEA34> dest, Ptr<Object_088CEA7C_1> src)) {
    const u32 byte_1 = static_cast<u32>(src->f0);
    const float value_2 = std::bit_cast<float>(0x3C8EFA35u);
    const float value_3 = std::bit_cast<float>(0x3C23D70Au);
    const float value_5 = std::bit_cast<float>(0x3E8E38E4u);
    const float value_6 = std::bit_cast<float>(0x41200000u);
    const float value_7 = static_cast<float>(static_cast<s32>(byte_1));
    const float value_8 = std::bit_cast<float>(0x3DCCCCCDu);
    const float value_9 = hot::psp_mul(value_7, value_2);
    dest->trapezoid_low = value_9;
    const u32 byte_10 = static_cast<u32>(src->f1);
    const float value_12 = static_cast<float>(static_cast<s32>(byte_10));
    const float value_13 = hot::psp_mul(value_12, value_3);
    dest->trapezoid_base = value_13;
    const u32 byte_14 = static_cast<u32>(src->f2);
    const float value_16 = static_cast<float>(static_cast<s32>(byte_14));
    const float value_17 = hot::psp_mul(value_16, value_2);
    dest->trapezoid_end = value_17;
    const u32 byte_18 = static_cast<u32>(src->f3);
    const float value_20 = static_cast<float>(static_cast<s32>(byte_18));
    const float value_21 = hot::psp_mul(value_20, value_2);
    dest->trapezoid_start = value_21;
    const u32 byte_22 = static_cast<u32>(src->f4);
    const float value_24 = static_cast<float>(static_cast<s32>(byte_22));
    const float value_25 = hot::psp_mul(value_24, value_2);
    dest->trapezoid_high = value_25;
    const u32 byte_26 = static_cast<u32>(src->f5);
    const float value_28 = static_cast<float>(static_cast<s32>(byte_26));
    const float value_29 = hot::psp_mul(value_28, value_2);
    dest->f28 = value_29;
    const u32 byte_30 = static_cast<u32>(src->f6);
    const float value_32 = static_cast<float>(static_cast<s32>(byte_30));
    const float value_33 = hot::psp_mul(value_32, value_2);
    dest->ramp_low = value_33;
    const u32 byte_34 = static_cast<u32>(src->f7);
    const float value_36 = static_cast<float>(static_cast<s32>(byte_34));
    const float value_37 = hot::psp_mul(value_36, value_2);
    dest->ramp_high = value_37;
    const u32 byte_38 = static_cast<u32>(src->f8);
    const u32 byte_39 = byte_38 != 0u ? 1u : 0u;
    dest->f34 = byte_39;
    const u32 byte_40 = static_cast<u32>(src->f9);
    const float value_42 = static_cast<float>(static_cast<s32>(byte_40));
    const float value_43 = hot::psp_mul(value_42, value_5);
    dest->f38 = value_43;
    const u32 byte_44 = static_cast<u32>(src->fA);
    const float value_46 = static_cast<float>(static_cast<s32>(byte_44));
    const float value_47 = hot::psp_mul(value_46, value_3);
    dest->f3C = value_47;
    const u32 byte_48 = static_cast<u32>(src->fB);
    const float value_50 = static_cast<float>(static_cast<s32>(byte_48));
    const float value_51 = hot::psp_mul(value_50, value_5);
    dest->f40 = value_51;
    const u32 byte_52 = static_cast<u32>(src->fC);
    dest->first_level_threshold = byte_52;
    const u32 byte_53 = static_cast<u32>(src->fD);
    dest->first_level_increment = byte_53;
    const u32 byte_54 = static_cast<u32>(src->fE);
    dest->second_level_threshold = byte_54;
    const u32 byte_55 = static_cast<u32>(src->fF);
    dest->second_level_increment = byte_55;
    const u32 byte_56 = static_cast<u32>(src->f10);
    dest->third_level_threshold = byte_56;
    const u32 byte_57 = static_cast<u32>(src->f11);
    dest->third_level_increment = byte_57;
    const u32 byte_58 = static_cast<u32>(src->f13);
    dest->minimum_value = (byte_58 * 60u);
    const u32 byte_59 = static_cast<u32>(src->f15);
    dest->low_value = (byte_59 * 60u);
    const u32 byte_60 = static_cast<u32>(src->f17);
    dest->high_value = (byte_60 * 60u);
    const u32 byte_61 = static_cast<u32>(src->f12);
    const float value_63 = static_cast<float>(static_cast<s32>(byte_61));
    const float value_64 = value_63 / value_6;
    dest->first_base_value = value_64;
    const u32 byte_65 = static_cast<u32>(src->f14);
    const float value_67 = static_cast<float>(static_cast<s32>(byte_65));
    const float value_68 = value_67 / value_6;
    dest->second_base_value = value_68;
    const u32 byte_69 = static_cast<u32>(src->f16);
    const float value_71 = static_cast<float>(static_cast<s32>(byte_69));
    const float value_72 = value_71 / value_6;
    dest->interpolated_result = value_72;
    const u32 byte_73 = static_cast<u32>(src->f18);
    dest->f5C = (byte_73 * 100u);
    const u32 byte_74 = static_cast<u32>(src->f19);
    dest->f60 = (byte_74 * 6u);
    const u32 byte_75 = static_cast<u32>(src->f1A);
    dest->index_threshold = (byte_75 * 60u);
    const u32 byte_76 = static_cast<u32>(src->f1B);
    dest->f68 = (byte_76 * 60u);
    const u32 byte_77 = static_cast<u32>(src->f1C);
    dest->f6C = (byte_77 * 6u);
    const u32 byte_78 = static_cast<u32>(src->f1D);
    dest->f70 = (byte_78 * 10u);
    const u32 byte_79 = static_cast<u32>(src->f1E);
    dest->f74 = (byte_79 * 10u);
    const u32 byte_80 = static_cast<u32>(src->f1F);
    dest->f78 = (byte_80 * 10u);
    const u32 byte_81 = static_cast<u32>(src->f20);
    const float value_83 = static_cast<float>(static_cast<s32>(byte_81));
    const float value_84 = hot::psp_mul(value_83, value_8);
    dest->difference_span = value_84;
    const u32 byte_85 = static_cast<u32>(src->f21);
    const float value_87 = static_cast<float>(static_cast<s32>(byte_85));
    const float value_88 = hot::psp_mul(value_87, value_3);
    dest->distance_factor = value_88;
    const u32 byte_89 = static_cast<u32>(src->f22);
    const float value_91 = static_cast<float>(static_cast<s32>(byte_89));
    const float value_92 = hot::psp_mul(value_91, value_8);
    dest->first_knot = value_92;
    const u32 byte_93 = static_cast<u32>(src->f23);
    const float value_95 = static_cast<float>(static_cast<s32>(byte_93));
    const float value_96 = hot::psp_mul(value_95, value_3);
    dest->first_high_value = value_96;
    const u32 byte_97 = static_cast<u32>(src->f24);
    const float value_99 = static_cast<float>(static_cast<s32>(byte_97));
    const float value_100 = hot::psp_mul(value_99, value_8);
    dest->second_knot = value_100;
    const u32 byte_101 = static_cast<u32>(src->f25);
    const float value_103 = static_cast<float>(static_cast<s32>(byte_101));
    const float value_104 = hot::psp_mul(value_103, value_3);
    dest->second_high_value = value_104;
       // the last byte the original loads into v0
}

// reset_all_fields(this): the members of the record cleared (+0x130 = 120), reset_scalar_fields(this), clear_six_words_2(this), +0x13C = 1.0,
// +0x140..+0x158 = 0, decode_parameter_record(this, 0x08CDD21C), +0xA0 = 0, bytes +0xA4 / +0xA5 = 0, then clear_words_and_float_table(this) (tail call).
GT_FUNCTION(0x088CEE6Cu, reset_all_fields, Void, (Game &game, Ptr<Object_088CEA34> self)) {
    self->countdown_timer = 120u;
    for (const u32 offset : {0u, 4u, 8u, 12u, 16u, 152u, 156u}) put(game, self + offset, 0u);
    self->quiet_flag = 0u;
    self->active_flag = 0u;
    self->f134 = 0u;
    self->entry_threshold = 0u;
    {
        GT_FRAME(0x10u);
        (void)reset_scalar_fields(game, self);
        (void)clear_six_words_2(game, self);
        self->short_divisor = float_of(0x3F800000u);
        for (const u32 offset : {320u, 324u, 328u, 332u, 336u, 340u, 344u}) put(game, self + offset, 0u);
        (void)decode_parameter_record(game, self, &g_parameter_record);
    }
    self->measure_threshold = 0u;
    self->expected_result = 0u;
    self->previous_active_flag = 0u;
    clear_words_and_float_table(game, self);
}

// func_088CEF38(this, value): +0x98 = 1, +0x10 = value.
GT_FUNCTION(0x088CEF38u, func_088CEF38, Void, (Game &game, Ptr<Object_088CEA34> self, u32 value)) {
    self->state = 1u;
    self->slot_key = value;
}

GT_FUNCTION(0x088CEF48u, func_088CEF48, Word, (Game &game, Ptr<Object_088CEA34> self)) {
    return self->active_flag;
}

GT_FUNCTION(0x088CEF50u, func_088CEF50, Void, (Game &game, Ptr<Object_088CEA34> self, u32 value)) {
    self->active_flag = value;
}

GT_FUNCTION(0x088CEF58u, func_088CEF58, Void, (Game &game, Ptr<Object_088CEA34> self, u32 value)) {
    self->quiet_flag = value;
}

GT_FUNCTION(0x088CEF60u, func_088CEF60, Word, (Game &game, Ptr<Object_088CEF60> self)) {
    return self->fBC;
}

GT_FUNCTION(0x088CEF68u, func_088CEF68, Word, (Game &game, Ptr<Object_088CEA34> self)) {
    return self->previous_value;
}

GT_FUNCTION(0x088CEF70u, func_088CEF70, Word, (Game &game, Ptr<Object_088CEA34> self)) {
    return self->held_count;
}

GT_FUNCTION(0x088CEF78u, func_088CEF78, Word, (Game &game, Ptr<Object_088CEF78> self)) {
    return self->fA0;
}

GT_FUNCTION(0x088CEF80u, func_088CEF80, Word, (Game &game, Ptr<Object_088CEF80> self)) {
    return self->fE0;
}

GT_FUNCTION(0x088CEF88u, func_088CEF88, Float, (Game &game, Ptr<Object_088CEA34> self)) {
    const float addend = self->increment_value;
    const float answer = self->accumulated_value;
    return answer + addend;
}

// Divides the value of 0x088CEF88 by f20, then by 0.2f. f20 is the float at +0x13C when the word at +0x12C is below 2, else
// the float at +0xE8; the caller's f20 is saved in the frame and restored.
GT_FUNCTION(0x088CEF98u, get_scaled_ratio, Float, (Game &game, Ptr<Object_088CEA34> self)) {
    float returned = 0.0f;
    float divisor = 0.0f;
    const float saved_divisor = divisor;
    {
        GT_FRAME(0x20u);
        GT_LOCAL(u32, local_10, 0x10u);
        local_10 = bits_of(saved_divisor);
        const bool short_mode = static_cast<s32>(self->ratio_mode) < 2;
        divisor = short_mode ? float(self->short_divisor) : float(self->default_divisor);
        const float answer = func_088CEF88(game, self);
        const float ratio = answer / divisor;
        returned = ratio / std::bit_cast<float>(0x3E4CCCCDu);
    }
    divisor = saved_divisor;
    return returned;
}

// get_value_by_mode(this) -> the float at +0xDC when the mode at +0x12C is 2 or 3, else the one at +0xE4.
GT_FUNCTION(0x088CEFE8u, get_value_by_mode, Float, (Game &game, Ptr<Object_088CEFE8> self)) {
    const u32 answer = self->mode - 2u < 2u ? 1u : 0u;
    return float_of(word(game, self + (answer != 0u ? 0xDCu : 0xE4u)));
}

// get_mean_grade(self) -> a grade 0-4 of the mean of the self->+0x124 floats from self->+0xEC, divided by 0.8: below 0.25,
// 0.5, 0.75 and 1.0 give 0-3, anything else (NaN included) 4. A leaf.
GT_FUNCTION(0x088CF00Cu, get_mean_grade, Word, (Game &game, Ptr<Object_088CF00C> self)) {
    const u32 count = self->grade_count;
    float sum = 0.0f;
    for (u32 index = 0u; signed_of(count) > 0 && index != count; ++index) sum = sum + self->fEC[index];
    const float mean = sum / static_cast<float>(signed_of(count));
    const float scaled = mean / std::bit_cast<float>(0x3F4CCCCDu);
    u32 grade = 4u;
    if (scaled < 0.25f) grade = 0u;
    else if (scaled < 0.5f) grade = 1u;
    else if (scaled < 0.75f) grade = 2u;
    else if (scaled < 1.0f) grade = 3u;
    return grade;
}

GT_FUNCTION(0x088CF0B8u, func_088CF0B8, Float, (Game &game, Ptr<Object_088CF0B8> self)) {
    return self->f114;
}

GT_FUNCTION(0x088CF0C0u, func_088CF0C0, Float, (Game &game, Ptr<Object_088CF0C0> self)) {
    return self->f118;
}

// func_08AD5F74 with other constants:
GT_FUNCTION(0x088CF0C8u, func_088CF0C8, Float, (Game &game, Ptr<Object_088CF0C8> self)) {
    const float factor = self->factor;
    const float value = self->f11C;
    return hot::psp_mul(value, factor);
}

GT_FUNCTION(0x088CF0D8u, func_088CF0D8, Word, (Game &game, Ptr<Object_088CF0D8> self)) {
    return self->fC0;
}

GT_FUNCTION(0x088CF0E0u, func_088CF0E0, Void, (Game &game, Ptr<Object_088CEA34> self)) {
    self->state = 1u;
}

GT_FUNCTION(0x088CF0ECu, clear_phase_fields, Void, (Game &game, Ptr<Object_088CEA34> self)) {
    for (const u32 at : {0xD4u, 0xB4u, 0xB8u, 0xBCu, 0xCCu, 0xD0u}) put(game, self + at, 0u);
}

GT_FUNCTION(0x088CF320u, func_088CF320, Void, (Game &)) {
}

GT_FUNCTION(0x088CF414u, evaluate_trapezoid_curve, Float, (Game &game, Ptr<Object_088CEA34> self, float t)) {
    const float low = self->trapezoid_low;
    float result = 0.0f;
    if (!(t <= low)) {
        const float high = self->trapezoid_high;
        if (!(high <= t)) {
            const float start = self->trapezoid_start;
            if (start < t) {
                const float span = high - start;
                const float along = t - start;
                const float slope = -1.0f / span;
                result = along * slope + 1.0f;
            } else {
                const float end = self->trapezoid_end;
                if (end <= t) {
                    result = 1.0f;
                } else {
                    const float base = self->trapezoid_base;
                    const float width = end - low;
                    const float along = t - low;
                    const float share = (1.0f - base) / width;
                    result = base + along * share;
                }
            }
        }
    }
    return result;
}

// Piecewise-linear value of a0's float at +0x148 minus the one at +0x14C (magnitude), over the knots at +0x7C (span), +0x80, +0x84,
// +0x88, +0x8C and +0x90 (asm 088CF554). Answers in f0.
GT_FUNCTION(0x088CF554u, interpolate_difference_curve, Float, (Game &game, Ptr<Object_088CEA34> self)) {
    const float distance = std::fabs(self->start_value - float(self->progress));
    const float span = self->difference_span;
    float result = 0.0f;
    if (distance < span) {
        result = distance * self->distance_factor / span;
    } else {
        const float knot1 = self->first_knot;
        if (distance < knot1) {
            const float low = self->distance_factor;
            const float high = self->first_high_value;
            result = low + (high - low) * (distance - span) / (knot1 - span);
        } else {
            const float knot2 = self->second_knot;
            if (distance < knot2) {
                const float low = self->first_high_value;
                const float high = self->second_high_value;
                result = low + (high - low) * (distance - knot1) / (knot2 - knot1);
            } else {
                result = self->second_high_value;
            }
        }
    }
    return result;
}

GT_FUNCTION(0x088CF6D0u, func_088CF6D0, Word, (Game &game, Ptr<Object_088CEA34> self)) {
    return self->counter;
}

GT_FUNCTION(0x088CFA28u, get_total_with_excess, Word, (Game &game, Ptr<Object_088CEA34> self)) {
    GT_FRAME(0x10u);
    const u32 base = compute_amount_above_threshold(game, self);
    return self->excess_value + base;
}

GT_FUNCTION(0x088CFA8Cu, func_088CFA8C, Word, (Game &game, Ptr<Object_088CFA8C> self)) {
    return self->f124;
}

GT_FUNCTION(0x088CFA94u, func_088CFA94, Word, (Game &game, Ptr<Object_088CFA94> self)) {
    return self->f12C;
}

// reset_car_driver_parameter_state(self): resets a state: +0x98 = 2, +0x9C = 0; clear_words_and_float_table, reset_scalar_fields and clear_six_words_2 on self; the
// words +0x140 to +0x154 cleared; +0x158 = get_slot_subobject(self->+0, self->+0x10)->+0xC; +0x124 = get_current_entry_first_word(t) when
// t = func_088FE2FC(self->+0xC) is set, then 1 when the byte +0x95 is set; update_mode_and_tagged_floats(self). When
// e = func_088984C4(self->+0->+0x14C, self->+0x10, 0) is set, +0xA0 is cleared if the byte +0xA4 differs from
// CarDriverParameter_physics_pro(e + 0x20) or the byte +0xA5 differs from +0x95.
GT_FUNCTION(0x088CFDC8u, reset_car_driver_parameter_state, Void, (Game &game, Ptr<Object_088CEA34> self)) {
    GT_FRAME(0x10u);
    self->state = 2u;
    self->phase = 0u;
    clear_words_and_float_table(game, self);
    reset_scalar_fields(game, self);
    clear_six_words_2(game, self);
    const u32 key = self->slot_key;
    const Ptr<Object_08865F04_2> owner = self->context_object;
    for (u32 offset = 0x140u; offset <= 0x154u; offset += 4u) put(game, self + offset, 0u);
    const Ptr<Object_088CFDC8_entry> entry = get_slot_subobject(game, owner, key);
    bits(self->reference_progress) = entry->fC;
    const Ptr<Object_088FD9AC> table = func_088FE2FC(game, self->fourth_context);
    if (table != 0u) self->entry_threshold = get_current_entry_first_word(game, table);
    if (self->active_flag != 0u) self->entry_threshold = 1u;
    update_mode_and_tagged_floats(game, self);
    const u32 found = func_088984C4(game, word(game, self->context_object + 0x14Cu), self->slot_key, 0u);
    if (found == 0u) return;
    const u32 expected = self->expected_result;
    if (expected != CarDriverParameter_physics_pro(game, found + 0x20u)) self->measure_threshold = 0u;
    if (self->previous_active_flag != self->active_flag) self->measure_threshold = 0u;
     // the last load stays in v0
}

// 0x088CFEB0 (self = a0, source = a1): 088DA788(self->[0], self->+0x10) answers the vector kept in s4; 088FE518(self->+0x0C)
// answers the state 088FAB84 (then 088FAC80) turn the source's virtual 0x38 into a vector at sp+0x28 / sp+0 with f12 = s4's first
// float, 088D390C(task = self->[0]->+0x61C, sp+0x10, sp+0x1C, 6) with (that float, 0.0), and the last 088FAC80(sp+8, state,
// sp+0x10) lands in self + 0x14C (sp+8) and self + 0x148 (sp+0). self->[0]->+0x14C, when set, gives +0x40 a node whose virtual
// 0x1C(self->+0x10) answer's own virtual 0x1C leaves the float in self + 0x150. The source's virtual 0x3C gives an object whose
// +4 float minus its virtual 0x18's answer goes through 088D2DE0(task) into self + 0x140 as a magnitude, the virtual 0x18 answer
// itself into self + 0x144 (in the 088FE518 delay slot). 088FB100(state, 0) with (s4->+0x0C, self + 0x158) gives self + 0x154
// (floored at 0), and self + 0x158 takes s4->+0x0C. v0 = 088FB100's answer, f0 = s4->+0x0C.
GT_FUNCTION(0x088CFEB0u, update_track_progress_measures, Void, (Game &game, Ptr<Object_088CEA34> self, Ptr<Object_088CF168_1> source)) {
    GT_FRAME(0x90u);
    GT_LOCAL(Object_088FAC80, local_0, 0u);
    GT_LOCAL(Object_088FAC80, local_8, 8u);
    GT_LOCAL(Object_088FAC80_2, local_10, 0x10u);
    GT_LOCAL(Vector3, local_1C, 0x1Cu);
    GT_LOCAL(Object_088D2D10_1, local_28, 0x28u);
    const float zero = 0.0f;
    // 0x088CFEB8: $v0 = -1, kept (not just stored) until the first call's answer replaces it, so a callee that leaves
    // $v0 alone hands -1 back to the caller; the word at sp+0x5C is that same $v0.
    local_28.f34 = 0xFFFFFFFFu;
    local_28.f30 = 0u;
    // Every `jal` leaves $v0, $v1 and $f0 as the callee left them, and a callee may leave any of the three alone (a
    // `jr $ra` stub): each call below is written through callf (no float argument, the repo's call_setf(..., {})) so the
    // three registers carry the callee's answer, not the value the previous call left.
    const Ptr<Object_088CFEB0_first> first = get_slot_subobject(game, self->context_object, self->slot_key);
    const Ptr<Object_088C9544_1> task = pointer_cast<Object_088C9544_1>(self->context_object->race_session.channel.tail);
    u32 state = func_088FE518(game, pointer_cast<Object_088FE518>(self->fourth_context));
    Ptr<Object_088CFEB0_table> table = source->table;
    u32 target = table->f38;
    const Ptr<Vector3> first_key = call_pointer(game, target, {source}).v0;
    cast_down_to_floor(game, state, &local_28, first_key);
    state = func_088FE518(game, pointer_cast<Object_088FE518>(self->fourth_context));
    table = source->table;
    target = table->f38;
    const u32 second_key = call_pointer(game, target, {source}).v0;
    locate_point_on_track_pair(game, &local_0, state, second_key, first->f0);
    compute_view_from_track(game, task, pointer_cast<Object_088D2F9C>(&local_10), &local_1C, 6u, first->f0, zero);
    state = func_088FE518(game, pointer_cast<Object_088FE518>(self->fourth_context));
    locate_point_on_track_pair(game, &local_8, state, &local_10, first->f0);
    const float moved = local_8.f0;
    const float start = local_0.f0;
    const Ptr<Object_08865F04_2> owner = self->context_object;
    self->progress = moved;
    self->start_value = start;
    const Ptr<Object_08865F04_2> holder = word(game, owner + 0x14Cu);
    if (holder != 0u) {
        const Ptr<Object_088984E4> node = word(game, holder + 0x40u);
        if (node != 0u) {
            const u32 next = call_pointer(game, node->method_table->f1C, {node, self->slot_key}).v0;
            if (next != 0u) {
                const float answer = call_slot(game, next, 0x1Cu, {next}).f0;
                self->scale = answer;
            }
        }
    }
    table = source->table;
    target = table->f3C;
    const Ptr<Object_088CFEB0_previous_object> previous_object = call_pointer(game, target, {source}).v0;
    const float previous = previous_object->previous_value;
    table = source->table;
    target = table->f18;
    const float answer_2 = call_pointer(game, target, {source}).f0;
    const float answer_3 = normalize_angle(game, previous - answer_2);
    self->progress_measure = answer_3;
    if (answer_3 < 0.0f) self->progress_measure = -answer_3;
    self->rate_seed = answer_2;
    state = func_088FE518(game, pointer_cast<Object_088FE518>(self->fourth_context));
    const float answer_4 = get_wrapped_difference_2(game, state, 0u, first->progress, self->reference_progress);
    self->increment = answer_4;
    if (answer_4 < 0.0f) self->increment = zero;
    const float answer_5 = first->progress;
    self->reference_progress = answer_5;
}

} // namespace gt::game
