// Structured rewrites of functions from 088F381C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDD.hpp"
#include "gt/types/088F.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/drawing.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088F381C {

using namespace gt::game::structured;

namespace {

// Bit `index` of the set at object + 0x2C: a set bit means that slot is left out.
static bool slot_is_skipped_042(Runtime &rt, u32 object, u32 index) {
    return ((word(rt, object + 0x2Cu + (index >> 5) * 4u) >> (index & 31u)) & 1u) != 0u;
}

// The float widened to a double by 0x08B70F28, as the two words of the double.
static u64 to_double_042(Runtime &rt, AllegrexContext &ctx, float value) {
    const auto result = call_full(rt, ctx, 0x08B70F28u, {}, {value});
    return static_cast<u64>(result.v1) << 32 | result.v0;
}

} // namespace

} // namespace st_088F381C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088F381C;

// Sets up the object at a0 (a1-a3 and f12, f13 are its parameters): computes the constants of a sphere, fills the block
// at +0x34 and updates the flags at +0x100. Returns the flags as they were before their low byte was cleared.
GT_FUNCTION(0x088F6DFCu, init_with_sphere_properties, Void, (Game &game, Ptr<Object_088F5BB8_2> object, u32 first, Ptr<Vector3> second, Ptr<Vector4> third, float field_38, float field_00)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_088F63C8, sphere, 0u);
    init_sphere_properties(game, &sphere, 7874.0f, 2.6f, 0.001f);
    initialize_record_2(game, object, first, second, pointer_cast<Object_088F7364_3>(&sphere));

    const Ptr<Object_088F6DFC_block> block = address_of(object->sphere_block);
    const float scaled = sphere.area * 0.5f * sphere.f4;
    const float divisor = sphere.mass;
    block->f0 = field_00;
    block->f4 = 27.0f;
    block->f18 = scaled / divisor;
    set_and_normalize(game, object + 0x50u, third);
    block->f3C = float_of(0xBE60389Bu);
    block->f38 = field_38;

    const u32 flags = with_bit_field(object->flags, 0u, 11u, 1u) | 0x400u;
    object->flags = flags;
    put8(game, object + 0x100u, 0u);
}

// Runs the member function of the state in the byte at a0 + 0x100 (table at 0x08CDD79C: function or vtable offset, then
// this-adjustment * 2 + virtual flag); a state without a function clears bit 8 of the flags instead.
GT_FUNCTION(0x088F73ECu, run_state_update, Void, (Game &game, Ptr<Object_088F5BB8_2> self, u32 a1, float dt)) {
    const Ptr<Object_088F73EC_entry> entry = method_08CDD79C + u8_at(game, self + 0x100u) * 8u;
    u32 function = entry->function_offset;
    const u32 info = entry->info;
    if (function == 0u) {
        const u32 flags = with_bit_field(self->flags, 0u, 8u, 1u);
        self->flags = flags;
        return;
    }
    const s32 adjustment = signed_of(info) >> 1;
    const Ptr<Object_088F73EC_object> object = self + static_cast<u32>(adjustment);
    if ((info & 1u) != 0u) {
        const Ptr<Object_088F73EC_slot> slot = object->slot_base + function;
        function = slot->function;
    }
    call_address(game, function, {object, a1}, {dt});
}

// An arctangent of the point (f12 = x, f13 = y) by octants: 0x08B65F0C on the ratio of the smaller to the larger
// absolute coordinate, then scaled and offset by the tables of the octant.
GT_FUNCTION(0x088F7A88u, compute_arctangent_of_point, Float, (Game &game, float x, float y)) {
    const float abs_x = std::fabs(x);
    const float abs_y = std::fabs(y);
    GT_FRAME(0x10u);
    u32 octant;
    float ratio;
    if (abs_x < abs_y) {
        octant = 4u;
        if (abs_y == 0.0f) {
            return 0.0f;
        }
        ratio = abs_x / abs_y;
    } else {
        octant = 0u;
        if (abs_x == 0.0f) {
            return 0.0f;
        }
        ratio = abs_y / abs_x;
    }
    if (x < 0.0f) octant |= 1u;
    if (y < 0.0f) octant |= 2u;
    const float angle = compute_arctangent_2(game, ratio);
    const float scale = table_arctangent_scales[octant];
    const float offset = table_arctangent_offsets[octant];
    return offset + psp_mul(angle, scale);
}

// Draws a textured square around the point at a0 + 0x3C (x, y, z, colour), its half side 3 * z * (a1 + 0x120):
// four vertices of (u, v, colour, x, y, z).
GT_FUNCTION(0x088F7C30u, draw_textured_square, Word, (Game &game, Ptr<Object_088F7C30> source, Ptr<Object_088F7C30_1> view)) {
    {
        GT_FRAME(0x20u);
        const Ptr<Object_088F7C30_record> record = address_of(source->record);
        const float z = record->f8;
        const float view_scale = view->view_scale;
        const float x = record->x;
        const float y = record->y;
        const u32 colour = record->fC;
        const float half = z * 3.0f * view_scale;
        const Ptr<Object_088F7C30_block> block = render::take_vertices(game, 0x60u);

        for (u32 i = 0u; i != 4u; ++i) {
            const Ptr<Object_088F7C30_block> vertex = block + i * 0x18u;
            vertex->f0 = (i & 1u) != 0u ? 0.96875f : 0.03125f;
            vertex->f4 = (i & 2u) != 0u ? 0.96875f : 0.03125f;
            vertex->colour = colour;
            vertex->x_coordinate = (i & 1u) != 0u ? x - half : x + half;
            vertex->y_coordinate = (i & 2u) != 0u ? y + half : y - half;
            vertex->f14 = z;
        }
        render::set_vertices(game, block);
        render::set_vertex_format(game, 0u, 0u, 0x103u, 0u, 3u, 0x103u);
    }
    return render::draw_vertices(game, 4u, 4u);
}

// The least non-negative value (virtual +0x2C) among the objects that 0x088F8DB4 gives for the four slots of a0 that are
// not skipped; 0 when there is none.
GT_FUNCTION(0x088F8E10u, get_least_slot_value, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x20u);
    s32 least = 0x7FFFFFFF;
    bool found = false;
    for (u32 index = 0u; index != 4u; ++index) {
        if (slot_is_skipped_042(game, self, index)) continue;
        const u32 object = find_selected_slot_object(game, self, index);
        if (object == 0u) continue;
        const s32 value = signed_of(call_virtual(game, object, 0x2Cu, {object}).v0);
        if (value >= 0 && value < least) {
            least = value;
            found = true;
        }
    }
    return found ? static_cast<u32>(least) : 0u;
}

// Copies the two 12-byte vectors a3 and t0 into a1 and a2, then calls 0x088FB3D8(a0, a1, a2, 0).
GT_FUNCTION(0x088FB8F8u, copy_and_clip_segment, Word, (Game &game, Ptr<float> self, Ptr<Object_088FB8F8_1> first, Ptr<Object_088FB8F8_2> second, Ptr<u8> first_source, Ptr<u8> second_source)) {
    GT_FRAME(0x20u);
    gt_libc_memmove(game, pointer_cast<u8>(first), first_source, 0xCu);
    gt_libc_memmove(game, pointer_cast<u8>(second), second_source, 0xCu);
    return is_segment_in_bounds(game, self, address_of(first->x), address_of(second->f0), 0u);
}

} // namespace gt::game

