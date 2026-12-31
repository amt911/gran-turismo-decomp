// Functions from 088F8000 on, in address order.
#include "gt/globals/08C8A.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CC4.hpp"
#include "gt/globals/08CE9.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/render/drawing.hpp"
#include "gt/render/transforms.hpp"
#include "gt/vfpu.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x088F82D0u, draw_particle_trail, Void, (Game &game, Ptr<Object_088F82D0> self, Ptr<Object_088F82D0_1> view)) {
    constexpr u32 kS000 = 0x00u;
    constexpr u32 kS001 = 0x20u;
    constexpr u32 kS002 = 0x40u;
    constexpr u32 kS003 = 0x60u;
    constexpr u32 kS010 = 0x01u;
    constexpr u32 kS011 = 0x21u;
    constexpr u32 kS012 = 0x41u;
    constexpr u32 kS013 = 0x61u;
    constexpr u32 kC000 = 0x00u;
    constexpr u32 kC010 = 0x01u;
    constexpr u32 kC020 = 0x02u;
    constexpr u32 kC030 = 0x03u;
    constexpr u32 kS100 = 0x04u;
    constexpr float kOne = 1.0f;
    constexpr u32 kS020 = 0x02u;
    constexpr u32 kS021 = 0x22u;
    constexpr u32 kS022 = 0x42u;
    constexpr u32 kS023 = 0x62u;
    constexpr u32 kS030 = 0x03u;
    constexpr u32 kS031 = 0x23u;
    constexpr u32 kS032 = 0x43u;
    constexpr u32 kS033 = 0x63u;
    GT_FRAME(0x70u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);

    vfpu::move_to(game.ctx, 0u, kS013);                      // mtv zero, S013
    vfpu::unary(game.ctx, 0u, kS003, kS013, 1u);             // vmov.s S003, S013
    vfpu::load_scalar(game.rt, game.ctx, kS000, view + 0xE0u);
    vfpu::load_scalar(game.rt, game.ctx, kS010, self);
    vfpu::load_scalar(game.rt, game.ctx, kS001, view + 0xE4u);
    vfpu::load_scalar(game.rt, game.ctx, kS002, view + 0xE8u);
    vfpu::load_scalar(game.rt, game.ctx, kS011, self + 4u);
    vfpu::load_scalar(game.rt, game.ctx, kS012, self + 8u);
    float half = self->f2C;
    float near_scale = self->near_scale;
    vfpu::binary(game.ctx, vfpu::Binary::Sub, kC010, kC010, kC000, 4u);  // vsub.q C010, C010, C000
    half = hot::psp_mul(half, 0.5f);
    vfpu::unary(game.ctx, 0u, kC000, kC010, 4u);                      // vmov.q C000, C010
    const float half_squared = hot::psp_mul(half, half);
    vfpu::dot(game.ctx, kS000, kC010, kC010, 3u);                     // vdot.t S000, C010, C010
    vfpu::unary(game.ctx, 0u, kS100, kS000, 1u);                      // vmov.s S100, S000
    if (near_scale < kOne) near_scale = kOne;
    vfpu::move_to(game.ctx, 0x4702C753u, kS020);
    vfpu::move_to(game.ctx, bits_of(near_scale), kS010);
    vfpu::move_to(game.ctx, bits_of(kOne), kS023);
    vfpu::move_to(game.ctx, 0x471BEDA4u, kS021);
    vfpu::move_to(game.ctx, 0x4730442Eu, kS022);
    vfpu::binary(game.ctx, vfpu::Binary::Div, kS000, kS020, kS010, 1u);  // vdiv.s S000..S003 = S02x / S010
    vfpu::binary(game.ctx, vfpu::Binary::Div, kS001, kS021, kS010, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Div, kS002, kS022, kS010, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Div, kS003, kS023, kS010, 1u);
    const float size = hot::psp_mul(half_squared, 500.0f);
    vfpu::unary(game.ctx, 0u, kC020, kC000, 4u);                      // vmov.q C020, C000
    vfpu::move_to(game.ctx, bits_of(kOne), kS033);
    vfpu::move_to(game.ctx, 0x59682A88u, kS030);
    vfpu::unary(game.ctx, 20u, kC020, kC000, 3u);                     // vexp2.t C020, C000
    vfpu::move_to(game.ctx, 0x5A0B8105u, kS031);
    vfpu::move_to(game.ctx, bits_of(size), kS010);
    vfpu::move_to(game.ctx, 0x5A8115F2u, kS032);
    vfpu::scale(game.ctx, kC030, kC030, kS010, 4u);                   // vscl.q C030, C030, S010
    vfpu::vector_init(game.ctx, kC010, 4u, true);                     // vone.q C010
    vfpu::binary(game.ctx, vfpu::Binary::Sub, kC020, kC020, kC010, 4u);  // vsub.q C020, C020, C010
    vfpu::unary(game.ctx, 0u, kC000, kC020, 4u);                      // vmov.q C000, C020
    vfpu::binary(game.ctx, vfpu::Binary::Div, kS000, kS030, kS020, 1u);  // vdiv.s
    vfpu::binary(game.ctx, vfpu::Binary::Div, kS001, kS031, kS021, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Div, kS002, kS032, kS022, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Div, kS000, kS000, kS100, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Div, kS001, kS001, kS100, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Div, kS002, kS002, kS100, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Div, kS003, kS003, kS100, 1u);
    vfpu::store_scalar(game.rt, game.ctx, kS002, frame.at(8u));
    vfpu::store_scalar(game.rt, game.ctx, kS000, address_of(local_0));
    vfpu::store_scalar(game.rt, game.ctx, kS001, address_of(local_4));
    // The clamp helper leaves v0 as the caller had it: the bits of the size.
    {
        clamp_components_to_maximum(game, address_of(local_0), kOne);
    }
    constexpr float kBlueLimit = 0.7f;
    if (kBlueLimit < float_at(game, frame.at(8u))) put_float(game, frame.at(8u), kBlueLimit);
    const u32 count = self->count;
    put_float(game, frame.at(0xCu), 0.5f);
    if (static_cast<s32>(count) <= 0) return;
    u32 index = self->index;

    put(game, frame.at(0x24u), count + 1u);
    const u32 block = render::take_vertices(game, (count + 1u) << 4u);
    put(game, frame.at(0x20u), block);
    const float blue = hot::psp_mul(float_at(game, frame.at(8u)), 255.0f);
    const float green = hot::psp_mul(local_4, 255.0f);
    const float red = hot::psp_mul(local_0, 255.0f);
    const u32 blue_bits = truncated_word(blue);
    const u32 green_bits = truncated_word(green);
    const u32 red_bits = truncated_word(red);
    const u32 colour = ((blue_bits << 16u) + (green_bits << 8u)) + red_bits;
    Ptr<Object_088F82D0_vertex> vertex = word(game, frame.at(0x20u));
    bool first = true;
    const Ptr<Object_088F82D0_entries> entries = address_of(self->entries);
    for (u32 done = 0u; done != count; ++done) {
        const Ptr<Object_088F82D0_entries> entry = entries + index * 20u;
        float level = static_cast<float>(entry->level);
        level = hot::psp_mul(level, float_of(0x39800000u));
        if (kOne < level) {
            level = kOne;
        } else if (level < 0.0f) {
            level = 0.0f;
        }
        ++index;
        const float alpha = first ? 0.0f : hot::psp_mul(level, 255.0f);
        (void)project_particle_trail_vector(game, frame.at(0x10u), address_of(entry->position), view);
        const float limit = float_of(0x4F000000u);
        const float shifted = alpha - limit;
        const bool wide = limit <= alpha;
        u32 alpha_bits = truncated_word(alpha);
        if (static_cast<s32>(index) >= 6) index = 0u;
        if (wide) alpha_bits = truncated_word(shifted) | 0x80000000u;
        vertex->colour = colour | (alpha_bits << 24u);
        first = false;
        vertex->f4 = word(game, frame.at(0x10u));
        vertex->f8 = word(game, frame.at(0x14u));
        vertex->fC = word(game, frame.at(0x18u));
        ++vertex;
    }
    const Ptr<Object_088F8688> anchor = address_of(self->f3C);
    transform_point_by_matrix_2(game, anchor, address_of(self->position), view);
    anchor->colour = 0x66000000u | colour;
    vertex->colour = 0xFF000000u | colour;
    vertex->f4 = self->f3C.f0;
    vertex->f8 = anchor->f4;
    vertex->fC = anchor->f8;
    render::set_vertices(game, word(game, frame.at(0x20u)));
    render::set_vertex_format(game, 0u, 0u, 0x103u, 0u, 3u, 0u);
    render::draw_vertices(game, 2u, word(game, frame.at(0x24u)));
}

// Transforms the point at a1 (floats x, y, z) by the matrix at a2 into the three floats at a0: component r = x*m[+0x40+4r] + y*m[+0x50+4r]
// + z*m[+0x60+4r] + m[+0x70+4r], summed in that order. f0 ends as the last row's z term, z*m[+0x68].
GT_FUNCTION(0x088F8688u, transform_point_by_matrix_2, Void, (Game &game, Ptr<Object_088F8688> out, Ptr<Vector3> point, Ptr<Object_088F82D0_1> matrix)) {
    for (u32 row = 0u; row < 3u; ++row) {
        const u32 step = row * 4u;
        // The point is read again for every row, after the previous row's store: out may be the point itself.
        const float x = point->x;
        const float y = point->y;
        const float z = point->z;
        const float xt = hot::psp_mul(x, float_at(game, matrix + 0x40u + step));
        const float yt = hot::psp_mul(y, float_at(game, matrix + 0x50u + step));
        const float zt = hot::psp_mul(z, float_at(game, matrix + 0x60u + step));
        put_float(game, out + step, xt + yt + zt + float_at(game, matrix + 0x70u + step));
    }
}

GT_FUNCTION(0x088F8734u, project_point, Void, (Game &game, Ptr<Object_088F7BE8> input, Ptr<Vector4> out, Ptr<Object_088F7BE8_1> matrix)) {
    GT_FRAME(0x20u);
    render::transform_point_to_vector(game, frame.at(0u), input);
    const float depth = float_at(game, frame.at(8u));
    const float epsilon = std::bit_cast<float>(0x3A83126Fu);
    const float d = enforce_minimum_magnitude(game, depth, epsilon);

    const float negd = -d;
    const float x = float_at(game, frame.at(0u));
    const float y = float_at(game, frame.at(4u));
    const float out0 = -(hot::psp_mul(x, matrix->matrix_row0_col0) + hot::psp_mul(y, matrix->fC4)
                         + hot::psp_mul(d, matrix->matrix_row0_col2) + hot::psp_mul(negd, matrix->matrix_row0_col3)) / d;
    const float out1 = -(hot::psp_mul(x, matrix->matrix_row1_col0) + hot::psp_mul(y, matrix->matrix_row1_col1)
                         + hot::psp_mul(d, matrix->fD8) + hot::psp_mul(negd, matrix->matrix_row1_col3)) / d;
    out->x = out0;
    out->w = negd;
    out->z = d;
    out->y = out1;
}

GT_FUNCTION(0x088F8804u, project_particle_trail_vector, Void, (Game &game, Ptr<Vector4> out, Ptr<Vector4> a, Ptr<Object_088F82D0_1> b)) {
    const float denominator = b->f130 + b->f130;
    const float x = (a->x * a->w * b->f110
                     - a->z * b->f114) / denominator;
    out->x = x;
    const float y = (a->y * a->w * b->f118
                     - a->z * b->f11C) / (b->f130 + b->f130);
    out->y = y;
    const float z = a->z;
    out->w = 1.0f;
    out->z = z;
}

GT_FUNCTION(0x088F8884u, Class_08CC3E60_construct, Void, (Game &game, Ptr<Object_08898E64> self)) {
    constexpr u32 kVtable3E60 = methods_08CC3E60;
    self->method_table = kVtable3E60;
    self->fC = 1u;
    self->f10 = 0u;
    self->f4 = 0u;
    for (u32 offset = 0x8u; offset <= 0xBu; ++offset) put8(game, self + offset, 0u);
}

// Class_08CC3E60_construct with other constants:
GT_FUNCTION(0x088F88B4u, construct_returning_vtable, Word, (Game &game, Ptr<Object_088F88B4> self)) {
    constexpr u32 kVtable3E60 = methods_08CC3E60;
    self->method_table = kVtable3E60;
    self->fC = 1u;
    self->f10 = 0u;
    self->f4 = 0u;
    for (u32 offset = 0x8u; offset <= 0xBu; ++offset) put8(game, self + offset, 0u);
    return kVtable3E60;
}

// func_088F88E4 / func_088F88FC(this, u8 value): the byte at +0x9 / +0x8 unless the one at +0xA is set.
GT_FUNCTION(0x088F88E4u, func_088F88E4, Word, (Game &game, Ptr<Object_088F88E4> self, u32 flag)) {
    const u32 flag_byte = flag & 0xFFu;
    const u32 result = self->fA;
    if (result == 0u) self->f9 = static_cast<u8>(flag_byte);
    return result;
}

GT_FUNCTION(0x088F88FCu, func_088F88FC, Word, (Game &game, Ptr<Object_088F88FC> self, u32 flag)) {
    const u32 flag_byte = flag & 0xFFu;
    const u32 result = self->fA;
    if (result == 0u) self->f8 = static_cast<u8>(flag_byte);
    return result;
}

GT_FUNCTION(0x088F8914u, func_088F8914, Void, (Game &)) {
}

GT_FUNCTION(0x088F891Cu, func_088F891C, Void, (Game &)) {
}

GT_FUNCTION(0x088F8924u, func_088F8924, Word, (Game &game, Ptr<Object_088F8924> self)) {
    self->f9 = 1u;
    self->f8 = 0u;
    self->fA = 1u;
    return 1u;
}

GT_FUNCTION(0x088F8938u, func_088F8938, Void, (Game &game, Ptr<Object_088F8938> self)) {
    self->fA = 0u;
}

GT_FUNCTION(0x088F8940u, func_088F8940, Void, (Game &)) {
}

GT_FUNCTION(0x088F8948u, func_088F8948, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x088F8950u, func_088F8950, Word, (Game &)) {
    return 0u;
}

// Resets the state flags, with the first one set.
GT_FUNCTION(0x088F8958u, reset_state_flags, Word, (Game &game, Ptr<Object_088F8958> self)) {
    self->f8 = 1u;
    self->f10 = 0u;
    self->f9 = 0u;
    self->fA = 0u;
    self->fB = 0u;
    return 1u;
}

GT_FUNCTION(0x088F8974u, func_088F8974, Void, (Game &)) {
}

GT_FUNCTION(0x088F897Cu, func_088F897C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3EC8;
    return methods_08CC3EC8;
}

GT_FUNCTION(0x088F898Cu, Class_08CC3EC8_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3EC8;
    return methods_08CC3EC8;
}

GT_FUNCTION(0x088F899Cu, Class_08CC3EC8_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3EC8;
    operator_delete(game, self);
}

// clear_slots_2(this): +0x2C = 0; for i in 0..3: the words +4+8i and +8+8i cleared, the bytes +0x24+i and +0x28+i = -1.
GT_FUNCTION(0x088F89ACu, clear_slots_2, Void, (Game &game, Ptr<Object_088F89AC> self)) {
    self->f2C = 0u;
    for (u32 i = 0u; i < 4u; ++i) {
        self->f4[i].f0 = 0u;
        self->f4[i].f4 = 0u;
        self->f24[i] = 0xFFu;
        self->f28[i] = 0xFFu;
    }
}

GT_FUNCTION(0x088F8A14u, func_088F8A14, Word, (Game &game, u32 base, u32 offset)) {
    const Ptr<Object_088F8A14_next_a0> record = base + offset;
    return static_cast<u32>(record->f24);
}

// Clears bit a1 of the bit set at +0x2C.
GT_FUNCTION(0x088F8A58u, unmask_slot, Void, (Game &game, Ptr<Object_088F8A58> self, s32 bit)) {
    const Ptr<Object_088F8A58_address> address = address_of(self->f2C[bit >> 5]);
    const u32 old = address->mask_word;
    const u32 mask = ~(1u << (static_cast<u32>(bit) & 31u));
    address->mask_word = old & mask;
}

// Sets entry `index` of the byte table at +0x24 (func_088F8A14 reads it).
GT_FUNCTION(0x088F8A84u, func_088F8A84, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 index, u32 value)) {
    const Ptr<Object_088F8A84_next_a0> entry = self + index;
    entry->f24 = static_cast<u8>(value);
}

// func_088F8A84 with other constants:
GT_FUNCTION(0x088F8A90u, func_088F8A90, Void, (Game &game, u32 self, u32 index, u32 value)) {
    const Ptr<Object_088F8A90_next_a0> entry = self + index;
    entry->f28 = static_cast<u8>(value);
}

GT_FUNCTION(0x088F8A9Cu, func_088F8A9C, Word, (Game &)) {
    return 8u;
}

// count_slot_objects(this, i) -> how many of entry i's two words (+0x4 + 8i) are set; 0 when i (0..3) is
// masked in the bit set +0x2C.
GT_FUNCTION(0x088F8AA4u, count_slot_objects, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 value)) {
    const auto i = static_cast<s32>(value);
    if (0 <= i && i < 4 && ((static_cast<s32>(self->slot_mask[i >> 5].bitmask[0u]) >> (i & 31)) & 1) != 0) {
        return 0u;
    }
    const Ptr<Object_08861CB0_1> entry = address_of(self->course_codes[i]);
    return (entry->inner != 0u ? 1u : 0u) + (entry->owner != 0u ? 1u : 0u);
}

// count_unmasked_slot_objects(this) -> the sum of count_slot_objects(this, i) over the bits i in 0..3 that are clear in the bit set +0x2C.
GT_FUNCTION(0x088F8B18u, count_unmasked_slot_objects, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x20u);
    u32 total = 0u;
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 bits = self->slot_mask[0u].bitmask[0u];
        if (((bits >> i) & 1u) == 0u) total += count_slot_objects(game, self, i);
    }
    return total;
}

// get_slot_object(this, i, j) -> word j of pair i (8 bytes from +0x4), or 0 for i in 0..3 masked at +0x2C.
GT_FUNCTION(0x088F8CC0u, get_slot_object, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 pair_index, u32 word_index)) {
    const auto i = static_cast<s32>(pair_index);
    const u32 at = self + ((pair_index * 2u + word_index) << 2);
    if (i >= 0 && i < 4 && ((self->slot_mask[static_cast<u32>(i) >> 5].bitmask[0u] >> (i & 31)) & 1u) != 0u) {
        return 0u;
    }
    return word(game, at + 4u);
}

// get_slot_entry_2(this, i, j) -> the word at this->+4 + (2i + j) * 4, or 0 when i is 0..3 and bit i
// of the mask at +0x2C is set.
GT_FUNCTION(0x088F8D0Cu, get_slot_entry_2, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 value, u32 index)) {
    const auto i = static_cast<s32>(value);
    if (i >= 0 && i < 4 &&
        ((self->slot_mask[i >> 5].bitmask[0u] >> (i & 31)) & 1u) != 0u) {
        return 0u;
    }
    return word(game, (static_cast<u32>(i) * 2u + index) * 4u + self + 0x4u);
}

// get_selected_slot_object(this, i) -> the word picked by the signed byte index at +0x24 + i
// (this->+4 + (2i + index) * 4); 0 when that index is negative, or when i is 0..3 and bit i of the
// mask at +0x2C is set.
GT_FUNCTION(0x088F8D58u, get_selected_slot_object, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 value)) {
    const auto i = static_cast<s32>(value);
    if (i >= 0 && i < 4) {
        const u32 mask = self->slot_mask[i >> 5].bitmask[0u];
        if (((mask >> (i & 31)) & 1u) != 0u) {
            return 0u;
        }
    }
    const auto index = static_cast<s32>(static_cast<s8>(u8_at(game, self + static_cast<u32>(i) + 0x24u)));
    return index < 0 ? 0u : word(game, self + static_cast<u32>(i * 2 + index) * 4u + 0x4u);
}

// 0x088F8DB4: for an index a1 in 0..3, the bit a1 of the word at a0 + 0x2C + 4 * (a1 >> 5) makes the result 0. Otherwise the signed
// byte at a0 + a1 + 0x24 (negative: result 0) selects the word at 4 * (2 * a1 + byte) + a0 + 4.
GT_FUNCTION(0x088F8DB4u, find_selected_slot_object, Word, (Game &game, Ptr<Object_08865F04_2> base, u32 index)) {
    const Ptr<Object_088F8A20_slot> table = address_of(base->slot_mask[0u]);
    if (static_cast<s32>(index) >= 0 && static_cast<s32>(index) < 4) {
        const u32 bits = table->bitmask[static_cast<s32>(index) >> 5u];
        if ((static_cast<u32>(static_cast<s32>(bits) >> (index & 31u)) & 1u) != 0u) {
            return 0u;
        }
    }
    const u32 byte = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (base + index + 0x24u)))));
    if (static_cast<s32>(byte) < 0) {
        return 0u;
    }
    const u32 entry = (((index << 1) + byte) << 2) + base;
    return word(game, entry + 4u);
}

// call_unmasked_slot_objects(this): virtual +0x30 of each of the four entries (get_selected_slot_object) whose bit in the mask at
// +0x2C is clear.
GT_FUNCTION(0x088F9350u, call_unmasked_slot_objects, Void, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x20u);
    for (u32 i = 0; i < 4u; ++i) {
        if (((self->slot_mask[i >> 5].bitmask[0u] >> (i & 31u)) & 1u) != 0u) continue;
        const u32 entry = get_selected_slot_object(game, self, i);
        if (entry != 0u) call_slot(game, entry, 0x30u, {entry});
    }
}

// func_088F946C with other constants:
GT_FUNCTION(0x088F9458u, func_088F9458, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3EC8;
    self[11u] = 0u;
    clear_slots_2(game, pointer_cast<Object_088F89AC>(self));
}

// func_088F946C(this): vtable 0x08CC3EC8, then clear_slots_2(this) (tail call).
GT_FUNCTION(0x088F946Cu, func_088F946C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3EC8;
    self[11u] = 0u;
    clear_slots_2(game, pointer_cast<Object_088F89AC>(self));
}

// set_slot_object(this, v, bit, index): the word at (+0x4 + 8 bit + 4 index) = v; with v the bit `bit` of the bit set
// +0x2C is cleared and nothing else happens, otherwise it is set (only 0..3) and the signed bytes +0x24 / +0x28
// (+ bit) that equal `index` become -1.
GT_FUNCTION(0x088F9480u, set_slot_object, Void, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_088F8924> value, u32 bit, u32 index)) {
    put(game, self + bit * 8u + index * 4u + 4u, value);
    const s32 signed_bit = static_cast<s32>(bit);
    const Ptr<Object_088F8A20_slot> at = address_of(self->slot_mask[signed_bit >> 5]);
    if (value != 0u) {
        at->bitmask[0u] &= ~(1u << (bit & 31u));
        return;
    }
    if (signed_bit >= 0 && signed_bit < 4) at->bitmask[0u] |= (1u << (bit & 31u));
    for (const u32 offset : {36u, 40u}) {
        const Ptr<s8> byte_at = bit + self + offset;
        if (static_cast<u32>(*byte_at) == index)
            *byte_at = 0xFFu;
    }
}

// Forwards to 08B1BF1C on the member at +0x40.
GT_FUNCTION(0x088F9528u, func_088F9528, Void, (Game &game, Ptr<Object_088F9528> self, Ptr<Object_088881C8_1> event)) {
    const Ptr<Object_088F9528_member> member = self->member;
    const Ptr<Object_08B1BE58> argument_value = event->f10;
    store_accepted_value(game, address_of(member->f40), argument_value);
}

// func_08909A28 with other constants:
GT_FUNCTION(0x088F9538u, func_088F9538, Word, (Game &game, Ptr<Object_088F9538> member)) {
    const u32 p = member->f8;
    return p != 0u ? p + 0x18u : 0u;
}

// Static initialiser: sets a global float to 400.
GT_FUNCTION(0x088F9548u, init_global_float, Word, (Game &game, u32 initialise, u32 priority)) {
    u32 result = 0xFFFFu;
    if (initialise == 1u) {
        result = 0x08CF0000u;
        if (priority == 0xFFFFu) g_nearby_object_scale = 400.0f;
    }
    return result;
}

// Records the node +0x18 in the block at +8 and passes both to 08AF1DC8.
GT_FUNCTION(0x088F957Cu, Class_08CC3F38_record_block_node, Void, (Game &game, Ptr<Object_088F957C> self, Ptr<Object_088F957C_1> object)) {
    const Ptr<Object_08BBA578> block = self->state;
    const Ptr<Object_08885F78_1> first = object->f4;
    const u32 node = block + 0x18u;
    if (block == 0u || node == 0u) return;
    block->fC = node;
    func_08AF1DC8(game, first, block, 0x90u);
}

// Class_08CC3F08_update_flag_from_source(this): when this->ptr8's flag byte +0x14 is clear and it has a source at +0x10,
// sets the flag to the source's virtual +8 (source, &ptr8->member4).
GT_FUNCTION(0x088F960Cu, Class_08CC3F08_update_flag_from_source, Void, (Game &game, Ptr<Object_088F95A8> self)) {
    const Ptr<Object_08BBB630> q = self->part;
    if (q->f14 != 0u) return;
    const Ptr<Object_088F9888_1> source = q->source;
    if (source == 0u) return;
    GT_FRAME(0x10u);
    const u32 flag = call_pointer(game, source->method_table->f8, {source, q + 0x4u}).v0;
    q->f14 = static_cast<u8>(flag);
}

// Refreshes the byte at state+0x14 through the helper's virtual +8, asks `source` (virtual +0x28) for an item, resizes the
// entry list of the owner's state to the item's size (virtual +8) and fills it from the item (virtual +0xC), then 0x08B1C324(list, index).
// a0 = owner, a1 = request, a2 = source. Returns the last call's result, or the item when the request has no list.
GT_FUNCTION(0x088F9658u, Class_08CC3F38_reload_entry_list, Word, (Game &game, Ptr<Object_088F957C> owner, Ptr<Object_088F9658_1> request, u32 source)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_10, 0x10u);
    const Ptr<Object_08BBA578> state = owner->state;
    if (state->f14 == 0u) {
        const u32 helper = state->helper;
        if (helper != 0u) {
            const GuestResult flag = call_virtual(game, helper, 8u, {helper, state + 4u});
            state->f14 = flag.v0;
        }
    }
    const Ptr<Object_08BBA578> object = owner->state;
    const GuestResult made = call_virtual(game, source, 0x28u, {source});
    const u32 item = made.v0;
    if (item == 0u) return item;
    const Ptr<Object_08B1C2BC> list = address_of(object->group_entries);
    const Ptr<Object_08B1BE48> request_list = request->request_list;
    const u32 old_index = list->slot_index;
    if (request_list == 0u) return item;
    update_second_word_if_given_2(game, pointer_cast<Object_08B1BE50>(list), request_list);
    const u32 index = list->slot_index;
    const Ptr<Object_08BBA6AC> old_vector = address_of(object->entries[old_index]);
    const Ptr<Object_088FFFF8> old_begin = old_vector->begin;
    const Ptr<Object_08BBA69C_1> old_end = old_vector->end;
    const s32 old_count = static_cast<s32>(old_end - old_begin) >> 5;
    const Ptr<Object_08BBA6AC> vector = address_of(object->entries[index]);
    const u32 wanted = call_virtual(game, item, 8u, {item, old_begin}).v0;
    for (u32 offset = 0x10u; offset < 0x30u; offset += 4u) put(game, frame.at(offset), 0u);
    const Ptr<Object_088FFFF8> first = vector->begin;
    const Ptr<Object_08BBA69C_1> last = vector->end;
    const u32 have = static_cast<u32>(static_cast<s32>(last - first) >> 5);
    if (wanted < have) {
        erase_vector_record_range(game, vector, first + (wanted << 5), address_of(last->f0[0u]));
    } else {
        insert_32_byte_element_copies(game, vector, last, wanted - have, &local_10);
    }
    Ptr<Object_088FFFF8> cursor = vector->begin;
    if (static_cast<s32>(wanted) > 0) {
        u32 i = 0;
        do {
            const GuestResult got = call_virtual(game, item, 0xCu, {item, i, frame.at(0u)});
            const bool in_range = static_cast<s32>(i) < old_count;
            if (got.v0 != 0u || !in_range) {
                load_from_record(game, cursor, frame.at(0u));
            } else {
                const Ptr<Object_088FFFF8> from = old_vector->begin + (i << 5);
                u32 words[8];
                for (u32 k = 0; k < 8u; ++k) words[k] = from->f0[k];
                for (u32 k = 0; k < 8u; ++k) cursor->f0[k] = words[k];
            }
            ++i;
            ++cursor;
        } while (i != wanted);
    }
    return set_bit_3(game, pointer_cast<Object_08B1BE50>(list), index);
}

// 0x088F9888 (a0 = self, a1 = value): vtable 0x08CC3F08, +4 = 0, an 0x18-byte block from 0x08B62344 with vtable
// 0x08CC3FD8 at +0 / 0x08CC4004 at +4 / zero +8..+0x10 / byte +0x14 = 0 stored at +8; the guarded 0x08D76140 global
// (vtable 0x08CC4090) initialized once; then the block is read again from self+8, self+0xC = 0x08D7614C and
// block+0x10 = the value. Returns the block.
GT_FUNCTION(0x088F9888u, construct_with_part, Word, (Game &game, Ptr<Object_088F95A8> self, Ptr<Object_088F9888_1> value)) {
    GT_FRAME(0x20u);
    self->method_table = methods_08CC3F08;
    self->f4 = 0u;
    const Ptr<Object_08BBB630> block = static_cast<u32>(operator_new(game, 0x18u));
    block->method_table = methods_08CC3FD8;
    block->secondary_method_table = methods_08CC4004;
    block->f8 = 0u;
    block->request_result = 0u;
    block->source = 0u;
    block->f14 = 0u;
    self->part = block;
    if (g_value_part_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_value_part_is_ready)) != 0u) {
        g_value_part = methods_08CC4090;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_value_part_is_ready));
    }
    const Ptr<Object_08BBB630> kept = self->part;
    self->fC = &g_value_part;
    kept->source = value;
    return kept;
}

// 0x088F9A58 (a0 = this, a1 = tag): constructor. this+4 = 0; a new 0x4C-byte object (vtable 0x08CC3F68, zeroed fields and a
// 3 x 12-byte block at +0x1C, 0x08B1C2BC(object + 0x40)) goes to this+8; a function-local static (guard 0x08D76138, slot
// 0x08D76148) is created on first use and its address stored at this+0xC; the tag goes to object+0x10. v0 = the object.
GT_FUNCTION(0x088F9A58u, construct_tag_object, Word, (Game &game, Ptr<Object_088F957C> self, u32 tag)) {
    GT_FRAME(0x20u);
    self->method_table = methods_08CC3F38;
    self->f4 = 0u;
    const Ptr<Object_08BBA578> object = static_cast<u32>(operator_new(game, 0x4Cu));
    object->method_table = pointer_cast<Object_08BBA578_0>(methods_08CC3F68);
    object->method_table_2 = methods_08CC3FA0;
    object->method_table_3 = methods_08CC3FBC;
    object->f8 = 0u;
    object->fC = 0u;
    object->helper = 0u;
    object->f14 = 0u;
    Ptr<Object_08BBA6AC> block = address_of(object->entries[0u]);
    for (u32 index = 0; index < 3u; ++index) {
        block->begin = 0u;
        block->end = 0u;
        block->capacity = 0u;
        ++block;
    }
    func_08B1C2BC(game, address_of(object->group_entries));
    self->state = object;
    const Ptr<s8> guard = pointer_cast<s8>(&g_owner_record_is_ready);
    const Ptr<Object_08BBA65C> slot = pointer_cast<Object_08BBA65C>(&g_owner_record);
    if (*guard == 0) {
        if (static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
            if (slot != 0u) slot->method_table = methods_08CC4060;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
        }
    }
    const Ptr<Object_08BBA578> created = self->state;
    self->owner = slot;
    created->helper = tag;
    return created;
}

GT_FUNCTION(0x088F9C78u, func_088F9C78, Word, (Game &game, Ptr<Object_088DAF78_1> self)) {
    return self->container;
}

// 0x088F9C80 (self = holder of a table, a1 = a key): the table's records are at word(holder) + 4 .. + 8, four bytes each with a
// signed halfword key at +0 and a value at +2. v0 = the value (its low 17 bits sign-extended) of the first record whose key is
// `key`, -1 when none is.
GT_FUNCTION(0x088F9C80u, find_signed_table_value, Word, (Game &game, Ptr<Object_088DAF78_1> self, u32 key)) {
    const Ptr<Object_088CE7F0_result> container = self->container;
    const Ptr<Object_08BBB6F8_2> end = pointer_cast<Object_08BBB6F8_2>(container->item_list.end);
    Ptr<Object_08BBB6F8_1> record = pointer_cast<Object_08BBB6F8_1>(container->item_list.begin);
    if (record == end) {
        return 0xFFFFFFFFu;
    }
    for (;;) {
        if (static_cast<u32>(s16(record->records[0u].pairs[0u].f0)) == key) {
            const u32 value = record->records[0u].pairs[0u].f2;
            return static_cast<u32>(static_cast<s32>(value << 17) >> 17);
        }
        const Ptr<Object_08BBB6F8_1> next = record + 4u;
        if (end == next) {
            return 0xFFFFFFFFu;
        }
        record = next;
    }
}

// Number of words between the two pointers.
GT_FUNCTION(0x088FA074u, func_088FA074, Word, (Game &game, Ptr<Object_088FA074> self)) {
    const Ptr<Object_088FA074_vector> vector = self->vector;
    const u32 begin = vector->begin;
    const u32 end = vector->end;
    return static_cast<u32>(static_cast<s32>(end - begin) >> 2);
}

// 0x088FA08C (a0 = out pointer, a1 = value): allocates 0x20 bytes, vtable 0x08CC40C0 at +0, clears +4/+8/+0xC/+0x10/
// +0x14/+0x18, stores a1 at +0x1C, *a0 = it, then the 0x08D76150 one-time init (table 0x08D76158, 0x08CC40E0, hook
// 0x08B64494) at out+4. v0 = the flag byte, sign-extended, when set, else 0x08B6441C's answer / 0x08B64494's result.
GT_FUNCTION(0x088FA08Cu, create_object_with_static, Word, (Game &game, Ptr<Object_088FA08C> out, Ptr<Object_08889BB4> value)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08BBB988> allocated = static_cast<u32>(operator_new(game, 0x20u));
    allocated->head = pointer_cast<Object_08889D4C_1>(methods_08CC40C0);
    const Ptr<Object_088FA08C_first> first = address_of(allocated->first_list);
    const Ptr<Object_088FA08C_second> second = address_of(allocated->second_list);
    first->f8 = 0u;
    first->f4 = 0u;
    put(game, allocated + 4u, 0u);
    put(game, allocated + 0x10u, 0u);
    second->f8 = 0u;
    second->f4 = 0u;
    allocated->f1C = value;
    out->allocated_object = allocated;
    u32 result = static_cast<u32>(g_08D76150);
    if (result == 0u) {
        result = static_cast<u32>(cxa_guard_acquire(game, &g_08D76150));
        if (result != 0u) {
            g_08D76158 = methods_08CC40E0;
            result = static_cast<u32>(cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D76150)));
        }
    }
    out->static_data = &g_08D76158;
    return result;
}

GT_FUNCTION(0x088FA314u, Class_08CC4110_has_first_flag, Word, (Game &game, Ptr<Object_088FA314> self)) {
    const Ptr<u32> object = self->record;
    u32 result = 0u;
    if (object != 0u && (*object & 0x1u) != 0u) result = 1u;
    return result;
}

// Byte field (bits 5-12) of the record at +4, or 0 without one.
GT_FUNCTION(0x088FA33Cu, Class_08CC4110_get_first_byte_field, Word, (Game &game, Ptr<Object_088FA314> self)) {
    const Ptr<u32> record = self->record;
    u32 field = 0u;
    if (record != 0u) field = (*record >> 5) & 0xFFu;
    return field;
}

// Byte field (bits 13-20) of the record at +4, or 0 without one.
GT_FUNCTION(0x088FA358u, Class_08CC4110_get_second_byte_field, Word, (Game &game, Ptr<Object_088FA314> self)) {
    const Ptr<u32> record = self->record;
    u32 field = 0u;
    if (record != 0u) field = (*record >> 13) & 0xFFu;
    return field;
}

// Whether the attached record exists and has flag 0x2 set.
GT_FUNCTION(0x088FA374u, Class_08CC4110_has_second_flag, Word, (Game &game, Ptr<Object_088FA314> self)) {
    const Ptr<u32> record = self->record;
    const u32 result = record != 0u && (*record & 0x2u) != 0u ? 1u : 0u;
    return result;
}

// Whether the attached record exists and has flag 0x4 set.
GT_FUNCTION(0x088FA39Cu, Class_08CC4110_has_third_flag, Word, (Game &game, Ptr<Object_088FA314> self)) {
    const Ptr<u32> record = self->record;
    const u32 result = record != 0u && (*record & 0x4u) != 0u ? 1u : 0u;
    return result;
}

// Whether the attached record exists and has flag 0x8 set.
GT_FUNCTION(0x088FA3C4u, Class_08CC4110_has_fourth_flag, Word, (Game &game, Ptr<Object_088FA314> self)) {
    const Ptr<u32> record = self->record;
    const u32 result = record != 0u && (*record & 0x8u) != 0u ? 1u : 0u;
    return result;
}

// Whether the attached record exists and has flag 0x10 set.
GT_FUNCTION(0x088FA3ECu, Class_08CC4110_has_fifth_flag, Word, (Game &game, Ptr<Object_088FA314> self)) {
    const Ptr<u32> record = self->record;
    const u32 result = record != 0u && (*record & 0x10u) != 0u ? 1u : 0u;
    return result;
}

GT_FUNCTION(0x088FA414u, func_088FA414, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x088FA41Cu, func_088FA41C, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x088FA424u, func_088FA424, Word, (Game &)) {
    return 1u;
}

// Class_08CC4160_is_point_near_segments(self, point, key, f12 = radius) -> 1 when the point (x +0, z +8) lies within radius of one of the segments
// that get_entry_index_range_2(&range, self->+4, &key, point) selects: halfword node indices [begin, end) into 16-byte nodes
// {x, z at +8, link at +0xC}, each segment running from a node to node + 1, or back by the negative link. The test is the
// squared distance to the start when the projection is negative, to the end when it overruns, else the perpendicular one.
GT_FUNCTION(0x088FA42Cu, Class_08CC4160_is_point_near_segments, Word, (Game &game, Ptr<Object_088FA42C> self, Ptr<Object_088FA42C_1> point, u32 key, float radius)) {
    const float radius2 = hot::psp_mul(radius, radius);
    GT_FRAME(0x50u);
    put(game, frame.at(4u), key);
    const float pz = point->z;
    const float px = point->x;
    put(game, frame.at(0u), key);
    GT_LOCAL(Object_088FAD1C, range, 0x20u);
    get_entry_index_range_2(game, &range, self->segments, frame.at(0u));
    const Ptr<Object_088FA42C_nodes> nodes = range.begin;
    Ptr<u16> cursor = range.cursor;
    const u32 end = range.end;
    put(game, frame.at(8u), nodes);
    put(game, frame.at(0xCu), cursor);
    put(game, frame.at(0x10u), end);
    while (cursor < end && nodes != 0u) {
        const u32 node = nodes + (static_cast<u32>(static_cast<s32>(static_cast<s16>(*cursor))) << 4);
        ++cursor;
        const u32 link = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, node + 0xCu))));
        u32 other = node + 0x10u;
        if (signed_of(link) < 0) other += link << 4;
        const float nz = float_at(game, node + 8u);
        const float nx = float_at(game, node);
        const float oz = float_at(game, other + 8u);
        const float ox = float_at(game, other);
        const float dz = pz - nz;
        const float dx = px - nx;
        const float sz = oz - nz;
        const float sx = ox - nx;
        const float near2 = hot::psp_mul(dx, dx) + hot::psp_mul(dz, dz);
        const float length2 = hot::psp_mul(sx, sx) + hot::psp_mul(sz, sz);
        const float dot = hot::psp_mul(sx, dx) + hot::psp_mul(sz, dz);
        bool inside;
        if (dot < 0.0f) {
            inside = near2 < radius2;
        } else {
            const float ex = px - ox;
            const float ez = pz - oz;
            float distance2 = hot::psp_mul(ex, ex) + hot::psp_mul(ez, ez);
            const float start2 = hot::psp_mul(dx, dx) + hot::psp_mul(dz, dz);
            if (!(length2 < dot)) distance2 = start2 - hot::psp_mul(dot, dot) / length2;
            inside = distance2 < radius2;
        }
        if (inside) {
            return 1u;
        }
    }
    return 0u;
}

// Class_08CC4140_find_line_hit(self, out) -> -1 when intersect_line_3(self->+4, record) fails; otherwise copy_four_floats_2(out, record + 0x1C),
// out->+0x10 = out->+0x14 = 0.5, out->+0x18 = 0, and the record's +0x30 (or -1 when its +0x34 is negative).
GT_FUNCTION(0x088FAB04u, Class_08CC4140_find_line_hit, Word, (Game &game, Ptr<Object_088FAB04> self, Ptr<Object_088FAB04_1> out, u32 value, Ptr<Object_088FAB04_3> source)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_088D2D10_1, record, 0u);
    record.f30 = 0u;
    record.f34 = 0xFFFFFFFFu;
    if (intersect_line_3(game, self->f4, &record, value, source) == 0u) {
        return 0xFFFFFFFFu;
    }
    copy_four_floats_2(game, address_of(out->normal_x), pointer_cast<u32>(&record.normal_x));
    const u32 high = record.f34;
    const u32 low = record.f30;
    out->f14 = 0.5f;
    out->f18 = 0u;
    out->f10 = 0.5f;
    return signed_of(high) < 0 ? 0xFFFFFFFFu : low;
}

// cast_down_to_floor(this, a, b) -> cast_down_from_position(this->second (+0x4), a, b, 0) when set, else
// cast_segment_down_to_floor(this->first, a, b, 0) when set, else 0.
GT_FUNCTION(0x088FAB84u, cast_down_to_floor, Word, (Game &game, Ptr<Object_08898918_1> self, Ptr<Object_088D2D10_1> query, Ptr<Vector3> position)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    if (const Ptr<Object_08900DE8> second = self->f4; second != 0u)
        result = cast_down_from_position(game, second, query, position);
    else if (const Ptr<Object_08903350> first = self->f0; first != 0u)
        result = cast_segment_down_to_floor(game, first, query, position);
    return result;
}

GT_FUNCTION(0x088FABD8u, intersect_line_3, Word, (Game &game, Ptr<Object_088FABD8> self, Ptr<Object_088D2D10_1> destination, u32 value, Ptr<Object_088FAB04_3> source)) {
    GT_FRAME(0x10u);
    u32 result = 0u;
    if (const Ptr<Object_08900DE8> first = self->f4; first != 0u) result = intersect_line(game, first, destination, value, source);
    else if (const Ptr<Object_08903350> second = self->f0; second != 0u)
        result = intersect_line_2(game, second, destination, value, address_of(source->x));
    return result;
}

GT_FUNCTION(0x088FAC2Cu, intersect_segment_3, Word, (Game &game, Ptr<Object_088FAC2C> self, Ptr<Object_088D2D10_1> query, Ptr<Object_088FA58C_2> from, Ptr<Object_088FA58C_3> to)) {
    GT_FRAME(0x10u);
    u32 result = 0u;
    if (const Ptr<Object_08900DE8> first = self->f4; first != 0u) result = intersect_segment(game, first, query, from, to);
    else if (const Ptr<Object_08903350> second = self->f0; second != 0u) result = intersect_segment_2(game, second, query, address_of(from->x), address_of(to->x));
    return result;
}

// locate_point_on_track_pair(out, pair, x) -> out: locate_point_on_track(out, second, x) or locate_point_on_track_2(out, first, x), or
// (0, 0) when the pair is empty.
GT_FUNCTION(0x088FAC80u, locate_point_on_track_pair, Void, (Game &game, Ptr<Object_088FAC80> out, Ptr<Object_08898918_1> pair, Ptr<Object_088FAC80_2> object, float position)) {
    if (const Ptr<Object_08900DE8> second = pair->f4; second != 0u) {
        GT_FRAME(0x10u);
        (void)locate_point_on_track(game, out, second, object, position);
    } else if (const Ptr<Object_08903350> first = pair->f0; first != 0u) {
        GT_FRAME(0x10u);
        (void)locate_point_on_track_2(game, out, first, address_of(object->point), position);
    } else {
        out->f0 = 0.0f;
        out->track_position = 0.0f;
    }
}

// visit_segments_in_area(this) -> visit_node_segments_in_area(second) or visit_cell_segments_in_area(first), 0 with neither.
GT_FUNCTION(0x088FACE8u, visit_segments_in_area, Void, (Game &game, Ptr<Object_08898918_1> self, Ptr<Object_088FACE8_1> reference, u32 callback, Ptr<Object_088AB42C> callback_argument, float left, float top, float right, float bottom)) {
    if (const Ptr<Object_08900DE8> second = self->f4; second != 0u) {
        visit_node_segments_in_area(game, second, reference, callback, callback_argument, left, top, right, bottom);
        return;
    }
    const Ptr<Object_08903350> first = self->f0;
    if (first != 0u) visit_cell_segments_in_area(game, first, reference, callback, callback_argument, left, top, right, bottom);
}

// 0x088FAD1C (a0 = the output record, a1 = the source): a 12-byte value is copied into a0 from a frame temporary that
// get_record_entry_range(frame, source->+4, a2) builds when source->+4 is set, else get_entry_index_range(frame + 0x10, source->+0, a2)
// when source->+0 is set (neither set leaves a0 untouched); v0 = a0.
GT_FUNCTION(0x088FAD1Cu, get_entry_index_range_2, Void, (Game &game, Ptr<Object_088FAD1C> target, Ptr<Object_088FAD1C_1> source, Ptr<Object_088FAD1C_2> argument_value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08900D94, local_0, 0u);
    GT_LOCAL(Object_089032FC, local_10, 0x10u);
    const Ptr<Object_08900D94_1> pointer = source->f4;
    if (pointer != 0u) {
        get_record_entry_range(game, &local_0, pointer, address_of(argument_value->index));
        target->cursor = local_0.cursor;
        target->begin = local_0.begin;
        target->end = local_0.end;
    } else {
        const Ptr<Object_089032FC_1> other = source->f0;
        if (other != 0u) {
            get_entry_index_range(game, &local_10, other, argument_value);
            target->cursor = local_10.cursor;
            target->begin = local_10.begin;
            target->end = local_10.end;
        }
    }
}

// Tests one flag bit in whichever of the two sources is attached.
GT_FUNCTION(0x088FADA8u, is_flag_bit_set_2, Word, (Game &game, Ptr<Object_088FADA8> self, u32 bit_index)) {
    const u32 mask = 1u << (bit_index & 31u);
    const Ptr<Object_088FADA8_primary> primary = self->primary;
    u32 result = 0u;
    if (primary != 0u) {
        result = primary->flags & (mask != 0u ? 1u : 0u);
    } else {
        const Ptr<Object_088FADA8_fallback> fallback = self->fallback;
        if (fallback != 0u) result = (fallback->flags & mask) != 0u ? 1u : 0u;
    }
    return result;
}

// Tests a flag mask in whichever of the two sources is attached.
GT_FUNCTION(0x088FADF0u, has_flag_in_source, Word, (Game &game, Ptr<Object_088FADF0> self, u32 mask)) {
    const Ptr<Object_088FADF0_primary> primary = self->primary;
    u32 result = 0u;
    if (primary != 0u) {
        result = (primary->flags & mask) != 0u ? 1u : 0u;
    } else {
        const Ptr<Object_088FADF0_fallback> fallback = self->fallback;
        if (fallback != 0u) result = (fallback->flags & mask) != 0u ? 1u : 0u;
    }
    return result;
}

// get_pair_row_word(this) -> get_second_pair_row_word(second) or get_first_pair_row_word(first), 0 with neither.
GT_FUNCTION(0x088FAE2Cu, get_pair_row_word, Word, (Game &game, Ptr<Object_088FAE2C> self, u32 index)) {
    if (const Ptr<Object_08900DE8> second = self->f4; second != 0u) {
        return get_second_pair_row_word(game, second, index);
    }
    const Ptr<Object_08903350> first = self->f0;
    if (first != 0u) return get_first_pair_row_word(game, first, index);
    return first;
}

// get_pair_row_word with other constants:
GT_FUNCTION(0x088FAE9Cu, get_pair_row_address, Word, (Game &game, Ptr<Object_088FAE9C> self, u32 index)) {
    if (const Ptr<Object_08900E48> second = self->f4; second != 0u) {
        return get_second_pair_row_address(game, second, index);
    }
    const Ptr<Object_089033B0> first = self->f0;
    if (first != 0u) return get_first_pair_row_address(game, first, index);
    return first;
}

// get_third_header_float(pair) -> the float at +0x1C of pair->second, else of pair->first, else 0.0.
GT_FUNCTION(0x088FB000u, get_third_header_float, Float, (Game &game, Ptr<Object_08898918_1> context)) {
    const Ptr<Object_08900DE8> second = context->f4;
    const Ptr<Object_08903350> first = context->f0;
    float result = 0.0f;
    if (second != 0u) result = second->third_header_value;
    else if (first != 0u) result = first->third_header_float;
    return result;
}

// get_first_header_float(pair) -> the float at +0x14 of pair->second, else of pair->first, else 0.0.
GT_FUNCTION(0x088FB028u, get_first_header_float, Float, (Game &game, Ptr<Object_088FB028> self)) {
    const Ptr<Object_088FB028_second> second = self->f4;
    const Ptr<Object_088FB028_first> first = self->f0;
    float result = 0.0f;
    if (second != 0u) result = second->header_float;
    else if (first != 0u) result = first->f14;
    return result;
}

// Index of a 16-byte entry in whichever table is attached.
GT_FUNCTION(0x088FB050u, get_third_table_index, Word, (Game &game, Ptr<Object_088FB050> self, u32 entry)) {
    const Ptr<Object_088FB050_primary> primary = self->primary;
    u32 result = 0u;
    if (primary != 0u) {
        result = static_cast<u32>(static_cast<s32>(entry - primary->fA0) >> 4);
    } else {
        const Ptr<Object_088FB050_fallback> fallback = self->fallback;
        if (fallback != 0u) result = static_cast<u32>(static_cast<s32>(entry - fallback->f84) >> 4);
    }
    return result;
}

// Address of a 16-byte entry in whichever table is attached.
GT_FUNCTION(0x088FB08Cu, get_third_table_entry, Word, (Game &game, Ptr<Object_088FB08C> self, u32 entry_index)) {
    const u32 offset = entry_index << 4;
    const Ptr<Object_088FB08C_primary> primary = self->f4;
    u32 result = data_third_table_entry;
    if (primary != 0u) {
        result = primary->table_base + offset;
    } else {
        const Ptr<Object_088FB08C_fallback> fallback = self->fallback;
        if (fallback != 0u) result = fallback->table_base + offset;
    }
    return result;
}

GT_FUNCTION(0x088FB144u, get_turn_orientation_2, Word, (Game &game, Ptr<Object_088FB144> self, float a, float b, float c)) {
    if (const u32 preferred = self->preferred; preferred != 0u) {
        return get_angle_sign_pattern(game, preferred, a, b, c);
    }
    const Ptr<Object_08903350> fallback = self->fallback;
    if (fallback != 0u) return get_turn_orientation(game, fallback, a, b, c);
    return fallback;
}

// find_row_above_in_either / get_turn_orientation_2(this): find_first_row_above / get_angle_sign_pattern (second) or find_first_row_above_2 /
// get_turn_orientation (first), 0 with neither (the pair holders of visit_segments_in_area).
GT_FUNCTION(0x088FB1B4u, find_row_above_in_either, Word, (Game &game, Ptr<Object_08898918_1> self, float threshold)) {
    if (const Ptr<Object_08900DE8> second = self->f4; second != 0u) {
        return find_first_row_above(game, second, threshold);
    }
    const Ptr<Object_08903350> first = self->f0;
    if (first != 0u) return find_first_row_above_2(game, first, threshold);
    return first;
}

// get_first_pair_row_word with other constants:
GT_FUNCTION(0x088FB1ECu, get_element_first_word, Word, (Game &game, Ptr<Object_088FB1EC> self, u32 index)) {
    const auto i = static_cast<s32>(index);
    u32 value = 0u;
    if (i < static_cast<s32>(self->count))
        value = self->elements[index].f0;
    return value;
}

// Address of an 8-byte element, or zero past the count.
GT_FUNCTION(0x088FB24Cu, get_address_of_element, Word, (Game &game, Ptr<Object_088FB24C> self, s32 index)) {
    u32 element = 0u;
    if (index < static_cast<s32>(self->count))
        element = self->elements + (static_cast<u32>(index) << 3);
    return element;
}

// The point of the line `origin` + t * `direction` whose component number `axis` is `value`, stored into `out`.
GT_FUNCTION(0x088FB274u, compute_line_point_at_axis, Void, (Game &game, Ptr<Vector3> out, Ptr<Vector3> origin, Ptr<Vector3> direction, u32 axis, float value)) {
    const u32 offset = axis << 2;
    const float origin_on_axis = float_at(game, (offset + origin));
    const Ptr<float> direction_on_axis_at = offset + direction;
    const float direction_on_axis = *direction_on_axis_at;
    const float t = (value - origin_on_axis) / direction_on_axis;
    out->x = origin->x + hot::psp_mul(t, direction->x);
    out->y = origin->y + hot::psp_mul(t, direction->y);
    out->z = origin->z + hot::psp_mul(t, direction->z);
}

// 0x088FB2D0 (lower_bounds = float array A, values = float array B, a2 = first index, below 3): a leaf that builds a 2-bit code over the indices
// from a2 up to 2. Per index: bit 0 when B[i] < A[i], else bit 1 when A[i + 3] < B[i]; the code is shifted left by 2 per index.
// Returns the code in v0 and v1.
GT_FUNCTION(0x088FB2D0u, compute_bounds_outcode, Word, (Game &game, Ptr<float> lower_bounds, Ptr<float> values, u32 first)) {
    u32 code = 0u;
    if (static_cast<s32>(first) < 3) {
        u32 a = lower_bounds + (first << 2);
        Ptr<float> b = address_of(values[first]);
        u32 index = first;
        do {
            const float b_value = *b;
            const float a_value = float_at(game, a);
            code <<= 2;
            if (b_value < a_value) {
                code |= 1u;
            } else if (float_at(game, a + 0xCu) < b_value) {
                code |= 2u;
            }
            ++index;
            a += 4u;
            ++b;
        } while (index != 3u);
    }
    return code;
}

// Re-splits two boxes while their flags (from compute_bounds_outcode against `object`) still overlap, at most while depth < 3.
// Gives 0 when both flag sets share a bit, 1 when both are clear or the depth limit is reached.
GT_FUNCTION(0x088FB3D8u, is_segment_in_bounds, Word, (Game &game, Ptr<float> object, Ptr<float> first, Ptr<float> second, u32 depth)) {
    GT_FRAME(0x30u);
    if (static_cast<s32>(depth) >= 3) return 1u;
    put(game, frame.at(0u), compute_bounds_outcode(game, object, first, depth));
    const u32 answer = compute_bounds_outcode(game, object, second, depth);
    u32 low = word(game, frame.at(0u));
    put(game, frame.at(4u), answer);
    if ((answer & low) != 0u) return 0u;
    u32 either = answer | low;
    while (either != 0u) {
        const Ptr<float> start = low != 0u ? first : second;
        const u32 slot = frame.at(low != 0u ? 0u : 4u);
        const u32 flags = word(game, slot);
        static constexpr struct {
            u32 flag;
            u32 offset;
            u32 mode;
        } kRules[] = {{1u, 8u, 2u}, {2u, 0x14u, 2u}, {4u, 4u, 1u}, {8u, 0x10u, 1u}, {0x10u, 0u, 0u}, {0x20u, 0xCu, 0u}};
        for (const auto &rule : kRules) {
            if ((flags & rule.flag) == 0u) continue;
            interpolate_point_at_axis(game, start, first, second, rule.mode, float_at(game, object + rule.offset));
            break;
        }
        put(game, slot, compute_bounds_outcode(game, object, start, depth));
        low = word(game, frame.at(0u));
        const u32 high = word(game, frame.at(4u));
        if ((high & low) != 0u) return 0u;
        either = high | low;
    }
    return 1u;
}

// func_088FB560(this, n): adds n to the word at +0x8 when it is set.
GT_FUNCTION(0x088FB560u, func_088FB560, Void, (Game &game, Ptr<Object_088FB560> self, u32 delta)) {
    const u32 value = self->f8;
    const u32 adjusted_value = delta + value;
    if (value != 0u) self->f8 = adjusted_value;
}

// func_088FB578(entry, delta): the pointer +0x4 += delta when set.
GT_FUNCTION(0x088FB578u, func_088FB578, Void, (Game &game, Ptr<Object_088FB578> self, u32 delta)) {
    const u32 value = self->f4;
    const u32 adjusted_value = delta + value;
    if (value != 0u) self->f4 = adjusted_value;
}

// Fills a two-word handle from whichever of the two sources is attached.
GT_FUNCTION(0x088FB590u, get_second_table_span, Word, (Game &game, Ptr<Object_088FB590> out, Ptr<Object_088FB590_1> self)) {
    const Ptr<Object_088FB590_primary> primary = self->f4;
    if (primary != 0u) {
        const u32 first = primary->fAC;
        const u32 second = primary->fB0;
        out->f0 = first;
        out->f4 = second;
    } else {
        const Ptr<Object_088FB590_fallback> fallback = self->fallback;
        if (fallback != 0u) {
            const u32 first = fallback->f52;
            const u32 second = fallback->f90;
            out->f0 = first;
            out->f4 = second;
        } else {
            out->f0 = 0u;
            out->f4 = 0u;
        }
    }
    return out;
}

// 0x088FB5D8 (a0 = the output, a1 = the source, a2 = two floats): the word at +4 of the source (else the word at +0)
// selects the branch: 0x08902884(out, first, sp + 8, source) with the two floats at sp + 8 / sp + 0xC, or
// 0x08904A8C(out, second, sp, source) with them at sp / sp + 4; neither leaves three zero words at the output.
// v0 = the output.
GT_FUNCTION(0x088FB5D8u, get_point_beside_track_3, Void, (Game &game, Ptr<Object_088D2D2C> out, Ptr<Object_088FB5D8_1> source, Ptr<Object_088FB5D8_2> values)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08904A8C_2, local_0, 0u);
    GT_LOCAL(Object_08902884_2, local_8, 8u);
    const Ptr<Object_08900DE8> first = source->f4;
    if (first != 0u) {
        local_8.lateral = values->lateral;
        local_8.position = values->position;
        get_point_beside_track(game, address_of(out->point), first, &local_8);
        return;
    }
    const Ptr<Object_08903350> second = source->f0;
    if (second != 0u) {
        local_0.lateral = values->lateral;
        local_0.position = values->position;
        get_point_beside_track_2(game, out, second, &local_0);
        return;
    }
    out->point.x = 0.0f;
    out->point.y = 0.0f;
    out->point.z = 0.0f;
}

// get_second_table_span with other constants:
GT_FUNCTION(0x088FB668u, get_point_table_span, Word, (Game &game, Ptr<Object_088FB668> out, Ptr<Object_088FB668_1> self)) {
    const Ptr<Object_088FB668_primary> primary = self->primary;
    if (primary != 0u) {
        const u32 first = primary->f4C;
        const u32 second = primary->f50;
        out->f0 = first;
        out->f4 = second;
    } else {
        const Ptr<Object_088FB668_fallback> fallback = self->fallback;
        if (fallback != 0u) {
            const u32 first = fallback->f3A;
            const u32 second = fallback->f5C;
            out->f0 = first;
            out->f4 = second;
        } else {
            out->f0 = 0u;
            out->f4 = 0u;
        }
    }
    return out;
}

// Splits a box into two halves at a coordinate of one axis.
GT_FUNCTION(0x088FB6B0u, split_box_at_coordinate, Void, (Game &game, Ptr<Object_088FB6B0> source, Ptr<Object_088FB6B0_1> first, Ptr<Object_088FB6B0_2> second, u32 axis, float scale)) {
    const u32 index = axis << 2;
    const auto copy_pair = [&](Ptr<Object_088FB6B0> from_a, Ptr<Object_088FB6B0> from_b, Ptr<Object_088FB6B0_to_a_copy_pair> to_a, Ptr<Object_088FB6B0_to_b_copy_pair> to_b) {
        const u32 a = from_a->coordinate_a;
        const u32 b = from_b->coordinate_a;
        to_a->f0 = a;
        to_b->f0 = b;
    };
    copy_pair(source, source + 0xCu, address_of(first->f0), address_of(first->fC));
    copy_pair(source + 0x4u, source + 0x10u, address_of(first->f4), address_of(first->f10));
    copy_pair(source + 0x8u, source + 0x14u, address_of(first->f8), address_of(first->f14));
    copy_pair(source, source + 0xCu, address_of(second->f0), address_of(second->fC));
    copy_pair(source + 0x4u, source + 0x10u, address_of(second->f4), address_of(second->f10));
    copy_pair(source + 0x14u, source + 0x8u, address_of(second->f14), address_of(second->f8));
    put_float(game, index + first + 0xCu, scale);
    put_float(game, index + second, scale);
}

// relocate_table_pointers(this, delta): relocates the pointers +0x14, +0x18, +0x1C, +0x10 (when set) by delta, then
// func_088FB578(entry, delta) for each of the +0x8 (halfword) 8-byte entries of the table +0x14.
GT_FUNCTION(0x088FB970u, relocate_table_pointers, Void, (Game &game, Ptr<Object_088FB970> self, u32 delta)) {
    for (const u32 offset : {20u, 24u, 28u, 16u}) {
        const u32 value = word(game, self + offset);
        if (value != 0u) put(game, self + offset, value + delta);
    }
    if (static_cast<s32>(self->count) <= 0) return;
    GT_FRAME(0x10u);
    s32 i = 0;
    do {
        (void)func_088FB578(game, self->table + (static_cast<u32>(i) << 3), delta);
        ++i;
    } while (i < static_cast<s32>(self->count));
}

// get_distance_along_track_3(this, x, const pair *p) -> the non-negative distance of the +0x4 path (get_distance_along_track) or,
// without one, the +0x0 path (get_distance_along_track_2), for (x, *p); 0 with neither.
GT_FUNCTION(0x088FBA1Cu, get_distance_along_track_3, Float, (Game &game, Ptr<Object_08898918_1> self, Ptr<Vector3> x, Ptr<Object_088FBA1C_2> pair)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08904E08_2, local_10, 0x10u);
    GT_LOCAL(Object_0890265C_2, local_18, 0x18u);
    float value;
    if (const Ptr<Object_08900DE8> path = self->f4; path != 0u) {
        local_18.requested = pair->high;
        local_18.f0 = pair->low;
        value = get_distance_along_track(game, path, x, &local_18);
    } else if (const Ptr<Object_08903350> other = self->f0; other != 0u) {
        local_10.key = pair->high;
        local_10.found = pair->low;
        value = get_distance_along_track_2(game, other, x, &local_10);
    } else {
        return 0.0f;
    }
    return 0.0f < value ? value : 0.0f;
}

GT_FUNCTION(0x088FBACCu, func_088FBACC, Void, (Game &)) {
}

GT_FUNCTION(0x088FBAD4u, func_088FBAD4, Void, (Game &)) {
}

GT_FUNCTION(0x088FBADCu, func_088FBADC, Void, (Game &)) {
}

GT_FUNCTION(0x088FBAE4u, func_088FBAE4, Void, (Game &)) {
}

// Virtual call through slot +0x3C.
GT_FUNCTION(0x088FBAECu, func_088FBAEC, Word, (Game &game, Ptr<Object_088FBAEC> self)) {
    const Ptr<Object_088FBAEC_vtable> vtable = self->method_table;
    const u32 method = vtable->method;
    low_word_before(game, method);
    return call_pointer(game, method, {self}).v0;
}

// Adds the named entry to the list at +0x528 of the object's owner.
GT_FUNCTION(0x088FBB00u, add_named_entry_to_owner, Void, (Game &game, Ptr<Object_088FBB00> self, Ptr<Object_088FBB00_1> reference)) {
    u32 name;
    {
        GT_FRAME(0x10u);
        const u32 owner = call_pointer(game, self->f0->f3C, {self}).v0;
        if (owner == 0u) return;
        name = reference->name;
        func_08AB8864(game, name);
        func_08910C6C(game);
    }
    func_08910C74(game);
}

// get_member_of_flagged_object(this) -> &object->member3C of this's virtual +0x30 result when that object's word at
// +0x18 is set, else NULL.
GT_FUNCTION(0x088FBB70u, get_member_of_flagged_object, Word, (Game &game, Ptr<Object_088FBB70> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088FBB70_object> object = call_pointer(game, self->f0->f30, {self}).v0;
    return (object != 0u && object->is_flagged != 0u) ? object + 0x3Cu : 0u;
}

GT_FUNCTION(0x088FBBB0u, remove_value_from_target_list, Void, (Game &game, Ptr<Object_088FBBB0> self, u32 argument_value)) {
    Ptr<Object_088FBBB0_target> target = 0u;
    {
        GT_FRAME(0x10u);
        target = call_pointer(game, self->f0->f30, {self, argument_value}).v0;
    }
    if (target != 0u) remove_node_by_value(game, address_of(target->node), argument_value);
}

GT_FUNCTION(0x088FBBFCu, func_088FBBFC, Word, (Game &)) {
    return 0u;
}

// Field 0x0u of the object at +0x28.
GT_FUNCTION(0x088FBC04u, func_088FBC04, Word, (Game &game, Ptr<Object_088FBC04> self)) {
    const Ptr<Object_088FC6FC_result> object = pointer_cast<Object_088FC6FC_result>(self->slots.source_slot);
    return object->previous_object;
}

// Field 0x0u of the object at +0x28.
GT_FUNCTION(0x088FBC10u, func_088FBC10, Word, (Game &game, Ptr<Object_088FBC04> self)) {
    const Ptr<Object_088FC6FC_result> object = pointer_cast<Object_088FC6FC_result>(self->slots.source_slot);
    return object->previous_object;
}

GT_FUNCTION(0x088FBC1Cu, func_088FBC1C, Word, (Game &game, Ptr<Object_088FBC1C> self)) {
    return self->f10;
}

GT_FUNCTION(0x088FBC24u, func_088FBC24, Word, (Game &game, Ptr<Object_088FBC1C> self)) {
    return self->f10;
}

GT_FUNCTION(0x088FBC2Cu, func_088FBC2C, Word, (Game &game, Ptr<Object_088FBC1C> self)) {
    return self->f10;
}

// Field 0x0u of the object at +0x2C.
GT_FUNCTION(0x088FBC34u, func_088FBC34, Word, (Game &game, Ptr<Object_088FBC04> self)) {
    const Ptr<Object_088FBC34_object> object = pointer_cast<Object_088FBC34_object>(self->slots.selected_slot);
    return object->f0;
}

// The list head at +0x2C: when its first entry exists, the entry's sub-object at +4 has zero at +0x2C and func_08906398
// accepts the entry's +0x34 address, the result is head + 0x6C; else 0.
GT_FUNCTION(0x088FBC40u, get_accepted_head_member, Word, (Game &game, Ptr<Object_088FBC40> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088FBC40_holder> holder = self->holder;
    u32 result = 0u;
    const Ptr<Object_088FBC40_first> first = holder->f0;
    if (first != 0u) {
        const u32 p = first + 0x34u;
        if (first->f4->f2C == 0u) {
            const u32 accepted = func_08906398(game, p);
            if (accepted != 0u) result = holder->f0 + 0x6Cu;
        }
    }
    return result;
}

// update_current_item_for_object(this, x, object): with an object whose virtuals +0x68 and +0x6C hold, has_first_or_third_word(x's
// +0x8) holding and an id (virtual +0x38, 64-bit) other than -1: the virtual +0x40(this, x's +0x8, object)
// unless this has a current item (virtual +0x30). Otherwise, with a current item, its +0x540 is reset
// (notify_and_clear_list) and the virtual +0x44(this) runs.
GT_FUNCTION(0x088FBC98u, update_current_item_for_object, Void, (Game &game, Ptr<Object_088FBC1C> self, Ptr<Object_088FBC98_1> x, Ptr<Object_088FBC98_2> object)) {
    u32 current;
    bool usable = false;
    {
        GT_FRAME(0x20u);
        current = call_pointer(game, self->method_table->f30, {self, x, object}).v0;
        if (object != 0u && call_pointer(game, object->method_table->f68, {object}).v0 != 0u &&
            call_pointer(game, object->method_table->f6C, {object}).v0 != 0u &&
            has_first_or_third_word(game, x->f8) != 0u) {
            high_word_before(game, object->method_table);  // v1 = the vtable at the jalr: a method with no high word leaves it
            const GuestResult id = call_pointer(game, object->method_table->f38, {object});
            usable = id.v0 != 0xFFFFFFFFu || id.v1 != 0xFFFFFFFFu;
        }
        if (usable) {
            if (current != 0u) return;
        } else {
            if (current == 0u) {
                return;
            }
            (void)notify_and_clear_list(game, address_of(Ptr<Object_088FBC98_current>(current)->f540));
        }
    }
    if (usable) call_slot(game, self, 64u, {self, x->f8, object});
    else call_slot(game, self, 68u, {self});
}

} // namespace gt::game
