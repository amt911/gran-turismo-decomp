// Structured rewrites of functions from 088F3484 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8A.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CC4.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/matrices.hpp"
#include "gt/render/transforms.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088F3484 {

using namespace gt::game::structured;

namespace {

// Calls 0x089467AC on the curve at `curve` with `input`; the other argument registers go through as they stand.
static float curve_value_328(Runtime &rt, AllegrexContext &ctx, u32 curve, float input) {
    return call_float(rt, ctx, 0x089467ACu,
                      {curve, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3), argument(ctx, 4), argument(ctx, 5),
                       argument(ctx, 6)},
                      {input});
}

} // namespace

} // namespace st_088F3484
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088F3484;

// Destructor body shared by 088F4094 and 088F40CC: restores the vtable, frees the buffer at +4 and runs the base destructor.
static u32 destroy_buffer_owner_328(Game &game, u32 object) {
    {
        GT_FRAME(0x10u);
        const u32 buffer = word(game, object + 4u);
        put(game, object, methods_08CC3C58);
        gt_libc_free(game, buffer);
    }
    return func_08AF20E8(game, object);
}

// Builds a polygon outline: one block of fixed rows / coordinate pairs, then the corners from `corner` up to `last`
// (both arguments plus one, modulo 4). Returns the number of points.
GT_FUNCTION(0x088F3484u, build_polygon_outline, Word,
            (Game &game, Ptr<Object_088F2BA8> owner, u32 start_corner, u32 end_corner, Ptr<u32> rows, Ptr<Object_088F3484_4> pairs, Ptr<u32> second_block, Ptr<u32> first_block, Ptr<Object_088F3484_7> corner_rows)) {
    u32 corner = (start_corner + 1u) & 3u;
    const u32 last = (end_corner + 1u) & 3u;
    for (u32 i = 0u; i < 3u; ++i) rows[i] = first_block[i];
    for (u32 i = 0u; i < 2u; ++i) pairs->f0[i] = first_block[i + 3u];
    for (u32 i = 0u; i < 3u; ++i) rows[i + 3u] = second_block[i];
    for (u32 i = 0u; i < 2u; ++i) pairs->f8[i] = second_block[i + 3u];
    u32 row_out = rows + 0x18u;
    Ptr<Object_088F3484_pair_out> pair_out = address_of(pairs->f10);
    u32 count = 2u;
    while (corner != last) {
        const Ptr<Object_088F3484_7> row = corner_rows + corner * 12u;
        const u32 pair_offset = corner * 8u;
        for (u32 i = 0u; i < 3u; ++i) put(game, row_out + i * 4u, row->f0[i]);
        corner = (corner + 1u) & 3u;
        ++count;
        row_out += 0xCu;
        pair_out->f0 = word(game, owner->scale + pair_offset);
        pair_out->f4 = word(game, owner->scale + pair_offset + 4u);
        ++pair_out;
    }
    return count;
}

// Destructor: sets the vtable, frees the buffer at +4 of the object and tail-calls the base destructor 0x08AF20E8.
GT_FUNCTION(0x088F4094u, destroy_buffer_owner_subclass, Word, (Game &game, Ptr<Object_088F2BA8> object)) {
    return destroy_buffer_owner_328(game, object);
}

// Destructor: sets the vtable, frees the buffer at +4 of the object and tail-calls the base destructor 0x08AF20E8.
GT_FUNCTION(0x088F40CCu, Class_08CC3C58_destroy_2, Word, (Game &game, Ptr<Object_088F2BA8> object)) {
    return destroy_buffer_owner_328(game, object);
}

// Builds the 0x828-byte object with its self-referencing links, publishes it at *out, builds the function-local static
// on first use, stores it at out+4 and tail-calls 0x088F574C.
GT_FUNCTION(0x088F5594u, func_088F5594, Word, (Game &game, Ptr<Object_088F5594> out)) {
    constexpr Ptr<s8> guard = pointer_cast<s8>(table_08D76128);
    constexpr Ptr<u32> instance = table_08D76130;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08BB8EAC> object = static_cast<u32>(operator_new(game, 0x828u));
        object->entry_count = 0u;
        object->f80C = 0u;
        object->secondary_method_table = methods_08CC3DF0;
        object->subobject_method_table = methods_08CC3BA8;
        object->method_table = methods_08CC3BA8;
        object->magic = 0x12345678u;
        object->subobject = object + 0x408u;
        object->f820 = 0u;
        object->self = object;
        object->f824 = 1u;
        out->f0 = object;
        const s32 built = *guard;
        if (built == 0) {
            const u32 acquired = static_cast<u32>(cxa_guard_acquire(game, guard));
            if (acquired != 0u) {
                *instance = methods_08CC3E20;
                cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
            }
        }
        out->instance = instance;
    }
    return init_suspension_records(game);
}

// Looks up a target with 0x088F5C8C and, if found, passes it to 0x088F6DFC with stack copies of the point `position`
// (w = 1), the vector `direction` and the 4-word value `colour`, plus the two floats.
GT_FUNCTION(0x088F5D20u, spawn_sphere_node, Void, (Game &game, Ptr<Object_088F5AFC> self, Ptr<u32> position, Ptr<u32> direction, Ptr<u32> colour, float first, float second)) {
    GT_FRAME(0x50u);
    const Ptr<Object_088F5BB8_2> target = activate_free_node(game, self);
    if (target == 0u) return;
    const u32 position_copy = frame.at(0xCu);
    const u32 direction_copy = frame.at(0u);
    const u32 colour_copy = frame.at(0x1Cu);
    for (u32 i = 0u; i < 3u; ++i) put(game, position_copy + i * 4u, position[i]);
    put_float(game, position_copy + 0xCu, 1.0f);
    for (u32 i = 0u; i < 3u; ++i) put(game, direction_copy + i * 4u, direction[i]);
    for (u32 i = 0u; i < 4u; ++i) put(game, colour_copy + i * 4u, colour[i]);
    init_with_sphere_properties(game, target, position_copy, direction_copy, colour_copy, first, second);
}

// Updates a camera object from the viewport `view`: loads its matrices, stores transposed copies and the eye position,
// then derives the clip planes, the screen scale factors and the field of view.
GT_FUNCTION(0x088F6FC8u, update_from_viewport, Void, (Game &game, Ptr<Object_088F6FC8> camera, u32 viewport_index)) {
    GT_FRAME(0x40u);
    const Ptr<Object_088F6FC8_viewport> viewport = func_08AF2834(game, viewport_index);
    render::select_matrices(game, 1u);
    render::store_matrix(game, camera);
    render::select_matrices(game, 0u);
    render::store_matrix(game, camera + 0x40u);
    render::push_matrix(game);
    render::invert_matrix(game);
    render::store_matrix(game, camera + 0x80u);
    render::pop_matrix(game);

    constexpr Ptr<Object_088F6FC8_origin> origin = &g_viewport_origin;
    const u32 origin_x = origin->origin_x;
    const u32 origin_y = origin->origin_y;
    const u32 origin_z = origin->origin_z;
    const u32 origin_w = origin->origin_w;
    for (u32 row = 0u; row < 2u; ++row) {
        for (u32 column = 0u; column < 4u; ++column) {
            camera->matrix_2x4[row * 4u + column] = word(game, camera + column * 0x10u + row * 4u);
        }
    }
    put(game, frame.at(0x18u), origin_z);
    put(game, frame.at(0x1Cu), origin_w);
    put(game, frame.at(0x10u), origin_x);
    put(game, frame.at(0x14u), origin_y);
    render::push_matrix(game);
    render::invert_matrix(game);
    render::transform_point_to_vector(game, frame.at(0u), frame.at(0x10u));
    render::pop_matrix(game);

    const float depth = camera->f28;
    const float depth_minus = depth - 1.0f;
    for (u32 row = 0u; row < 3u; ++row) {
        for (u32 column = 0u; column < 3u; ++column) {
            camera->matrix_3x3[row * 3u + column] = word(game, camera + 0x40u + column * 0x10u + row * 4u);
        }
    }
    camera->f130 = 0.01f;
    camera->f134 = 1000.0f;
    if (!(depth_minus == 0.0f)) camera->f130 = camera->f38 / depth_minus;
    const float depth_plus = depth + 1.0f;
    if (!(depth_plus == 0.0f)) camera->f134 = camera->f38 / depth_plus;

    s32 width = viewport->width;
    s32 height = viewport->height;
    float width_value = static_cast<float>(width);
    if (width <= 0) {
        width_value = 1.0f;
        width = 1;
    }
    float height_value = static_cast<float>(height);
    if (height <= 0) {
        height = 1;
        height_value = 1.0f;
    }

    const float scale_x = camera->f0;
    float left = -1.0f, right = 1.0f, span_x = 2.0f, sum_x = 0.0f;
    float near_plane;
    if (scale_x == 0.0f) {
        near_plane = camera->f130;
    } else {
        const float offset = camera->offset;
        near_plane = camera->f130;
        right = psp_mul(near_plane, offset + 1.0f) / scale_x;
        left = psp_mul(offset - 1.0f, near_plane) / scale_x;
        span_x = right - left;
        sum_x = left + right;
    }
    const float scale_y = camera->scale_y;
    float bottom = -1.0f, top = 1.0f, span_y = 2.0f, sum_y = 0.0f;
    if (!(scale_y == 0.0f)) {
        const float offset = camera->f24;
        top = psp_mul(near_plane, offset + 1.0f) / scale_y;
        bottom = psp_mul(offset - 1.0f, near_plane) / scale_y;
        span_y = top - bottom;
        sum_y = bottom + top;
    }

    const float near_width = psp_mul(near_plane, width_value);
    const u32 eye_y = word(game, frame.at(4u));
    const u32 eye_z = word(game, frame.at(8u));
    const u32 eye_x = word(game, frame.at(0u));
    camera->eye_y = eye_y;
    camera->eye_x = eye_x;
    camera->eye_z = eye_z;
    camera->width = static_cast<u32>(width);
    camera->height = static_cast<u32>(height);
    camera->sum_x = sum_x;
    camera->sum_y = sum_y;
    camera->span_x = span_x;
    camera->span_y = span_y;
    camera->f120 = 1.0f;
    if (!(near_width == 0.0f)) camera->f120 = span_x / near_width;
    const float near_height = psp_mul(near_plane, height_value);
    camera->f124 = 1.0f;
    if (!(near_height == 0.0f)) camera->f124 = span_y / near_height;
    camera->left = left;
    camera->f13C = right;
    camera->bottom = bottom;
    camera->top = top;
    camera->f128 = 90.0f;
    camera->f12C = 1.0f;
    if (!(scale_y == 0.0f)) {
        const float half_angle = compute_arctangent_2(game, 1.0f / scale_y);
        const float angle = half_angle + half_angle;
        const u64 scaled = float_to_double(game, psp_mul(angle, 180.0f));
        // Divided by pi as a double, then back to float.
        const u64 degrees = divide_doubles(game, static_cast<u32>(scaled), static_cast<u32>(scaled >> 32), 0x54442D18u, 0x400921FBu);
        const float field_of_view =
            double_to_float(game, static_cast<u32>(degrees), static_cast<u32>(degrees >> 32));
        const float aspect = scale_x / scale_y;
        camera->f128 = field_of_view;
        camera->f12C = aspect;
    }
}

// Calls the member-function pointer (8-byte entry: function or vtable offset, then this-adjustment * 2 | virtual bit)
// picked by the object's byte +0x100 from the table 0x08CDD794; a null entry does nothing.
GT_FUNCTION(0x088F7440u, run_state_camera_handler, Void, (Game &game, u32 object, Ptr<Object_088F6FC8> camera, u32 flag)) {
    constexpr Ptr<Object_088F7440_entry> table = pointer_cast<Object_088F7440_entry>(method_08CDD794);
    const Ptr<Object_088F7440_entry> entry = table + u8_at(game, object + 0x100u) * 8u;
    u32 target = entry->target;
    const u32 flags = entry->flags;
    if (target == 0u) return;
    const s32 adjustment = signed_of(flags) >> 1;
    object += static_cast<u32>(adjustment);
    if ((flags & 1u) != 0u) {
        const Ptr<Object_088F7440_slot> slot = word(game, object) + target;
        target = slot->target;
    }
    call_address(game, target, {object, camera, flag & 0xFFu});
}

// Asks `provider` (virtual +0x28) for a buffer; when there is one, stores it at +0xC of the object at owner+8 and
// tail-calls 0x08AF1DC8 to fill that object from the data at source+4 (144).
GT_FUNCTION(0x088F95A8u, Class_08CC3F08_request_buffer_and_fill, Void, (Game &game, Ptr<Object_088F95A8> owner, Ptr<Object_088F95A8_1> source, u32 provider)) {
    u32 answer = 0u;
    Ptr<Object_08BBB630> destination = 0u;
    Ptr<Object_08885F78_1> data = 0u;
    {
        GT_FRAME(0x10u);
        destination = owner->part;
        data = source->f4;
        if ((answer = call_virtual(game, provider, 0x28u, {provider}).v0) == 0u) return;
        destination->request_result = answer;
    }
    func_08AF1DC8(game, data, destination, 144u);
}

// Constructor: sets the vtable, allocates the 0x18-byte part (stored at +8), builds the function-local static on first
// use, stores it at +0xC and writes `value` to the part's +0x10. Returns the part.
GT_FUNCTION(0x088F9970u, construct_value_part, Void, (Game &game, Ptr<Object_088F95A8> self, Ptr<Object_088F9888_1> value)) {
    constexpr Ptr<s8> guard = &g_value_part_is_ready;
    constexpr Ptr<u32> instance = &g_value_part;
    GT_FRAME(0x20u);
    self->method_table = methods_08CC3F08;
    self->f4 = 0u;
    const Ptr<Object_08BBB630> part = static_cast<u32>(operator_new(game, 0x18u));
    part->method_table = methods_08CC3FD8;
    part->secondary_method_table = methods_08CC4004;
    part->f8 = 0u;
    part->request_result = 0u;
    part->source = 0u;
    part->f14 = 0u;
    self->part = part;
    const s32 built = *guard;
    if (built == 0 && static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
        *instance = methods_08CC4090;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
    }
    const Ptr<Object_08BBB630> current = self->part;
    self->fC = instance;
    current->source = value;
}

// Creates an entry through 0x08B03BD0 (name defaults to the string at 0x08C8A444), sets it up according to which options
// are zero, appends its packed key / id word to the owner's vector and returns the id (0 on failure).
GT_FUNCTION(0x088F9CE4u, add_item_and_record_id, Word, (Game &game, Ptr<Object_088DAF78_1> self, Ptr<Object_088A82F8_2> record, u32 key, Ptr<Vector3> pair, u32 name, Ptr<Vector3> first_option, Ptr<Vector3> second_option, u32 mode)) {
    Frame frame(game, 0x40u);
    const Ptr<Object_088A386C_1> pool = self->container->f1C;
    put(game, frame.at(4u), 0x1000u);
    put(game, frame.at(8u), 1u);
    put(game, frame.at(0u), 0u);
    const u32 id = add_item_and_get_index(game, pool, record, pair, name != 0u ? name : data_default_item_name.address, first_option, second_option, mode & 0xFFu, 0u);
    if (signed_of(id) < 0) {
        return 0u;
    }
    const Ptr<Object_08AFD524> entry = get_element_3(game, pointer_cast<Object_08B03BB4>(self->container->f1C), id);
    const u32 options = name | first_option | second_option;
    if (options == 0u) align_to_plane(game, entry);
    if ((first_option | second_option) == 0u) entry->flags |= 4u;
    const u32 packed = with_bit_field(id & 0xFFFFu, key, 16u, 15u) | 0x80000000u;
    const Ptr<Object_088CE7F0_result> owner = self->container;
    put(game, frame.at(0x10u), packed);
    const Ptr<Object_08BBB6F8> vector = address_of(owner->item_list);
    const Ptr<Object_08BBB6E8> end = vector->end;
    if (end == vector->capacity) {
        insert_halfword_pair(game, vector, end, frame.at(0x10u));
    } else {
        Ptr<Object_08BBB6E8> next = 4u;
        if (end != 0u) {
            put_unaligned(game, end, packed);
            next = vector->end + 4u;
        }
        vector->end = next;
    }
    return id;
}

} // namespace gt::game

