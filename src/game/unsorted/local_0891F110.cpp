// Functions that share the helpers of this file.
#include "gt/globals/08CF2.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

void put_matrix(Game &game, u32 at, float x, float y, float z) {
    put_float(game, at + 0x00u, 1.0f);
    put_float(game, at + 0x04u, 0.0f);
    put_float(game, at + 0x08u, 0.0f);
    put_float(game, at + 0x0Cu, 0.0f);
    put_float(game, at + 0x10u, 0.0f);
    put_float(game, at + 0x14u, 1.0f);
    put_float(game, at + 0x18u, 0.0f);
    put_float(game, at + 0x1Cu, 0.0f);
    put_float(game, at + 0x20u, 0.0f);
    put_float(game, at + 0x24u, 0.0f);
    put_float(game, at + 0x28u, 1.0f);
    put_float(game, at + 0x2Cu, 0.0f);
    put_float(game, at + 0x30u, x);
    put_float(game, at + 0x34u, y);
    put_float(game, at + 0x38u, z);
    put_float(game, at + 0x3Cu, 1.0f);
}

} // namespace

// 0x0891F110 (a0 = entity, a1 = the asset object the index is resolved on, a2 = a step record: a float at +0 and a signed
// word at +0xC, a3 = an index, signed): advances the entity's phase counter (+0x23C) through 0..3 with the height at
// +0x238 as the timer, blends the two table rows the phase picks out of 0x08CF27B4 (7 floats each) by a 0..1 factor, writes
// them to +0x21C..+0x234 and rebuilds the entity's transform at +0x10 from the referenced node's own two vectors. When the
// index does not resolve, the transform row at +0x1E4 is cleared instead. Both exits leave v0 = entity + 0x1E4 (the row
// the asm loads into v0 before the stores) and, on the node path, v1 = the row at +0x50 it copied there.
GT_FUNCTION(0x0891F110u, Class_08CC5CC0_update_vehicle_relative_transform, Word, (Game &game, Ptr<Object_0891C578> self, Ptr<Object_08865F04_2> owner, Ptr<Object_0891F110_2> source, s32 index)) {
    GT_FRAME(0x140u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    GT_LOCAL(float, local_10, 0x10u);
    GT_LOCAL(float, local_14, 0x14u);
    GT_LOCAL(float, local_18, 0x18u);
    GT_LOCAL(float, local_1C, 0x1Cu);
    const float blend = source->blend;
    const float radians = std::bit_cast<float>(0x3C8EFA35u);  // degrees to radians
    const Ptr<Vector3> row_a = address_of(self->row_a);
    const Ptr<Vector3> row_b = address_of(self->row_b);
    const Ptr<Vector3> row_c = address_of(self->row_c);

    const s32 steps = static_cast<s32>(source->steps);
    self->step_accumulator += static_cast<float>(steps);
    add_scaled_difference(game, pointer_cast<Object_08B28DE4>(row_a), -10.0f, 2.0f);
    add_scaled_difference(game, pointer_cast<Object_08B28DE4>(row_b), 180.0f, 2.0f);
    add_scaled_difference(game, pointer_cast<Object_08B28DE4>(row_c), 4.0f, 1.0f);
    step_damped_motion(game, row_a, blend, 3.0f);
    step_damped_motion(game, row_b, blend, 2.0f);
    step_damped_motion(game, row_c, blend, 2.0f);

    // The phase: 0 starts at the bottom (a factor of the 180-unit ramp), 1 and 2 sit on one table row each, 3 hands over to
    // the node's own state (0x089281E4) or sits on the last row.
    float factor = 0.0f;
    u32 previous = 0u;
    u32 current = 1u;
    const u32 phase = self->phase;
    if (phase == 0u) {
        const float height = self->step_accumulator;
        factor = height / 180.0f;
        if (180.0f <= height) {
            self->phase = 1u;
            self->f240 = 0u;
        }
        if (1.0f < factor) factor = 1.0f;
    } else if (phase == 1u) {
        if (self->f240 == 0u) {
            self->f240 = 1u;
            self->fC0 = 1u;
        }
        if (240.0f <= self->step_accumulator) {
            self->phase = 2u;
            self->f240 = 0u;
        }
        previous = 1u;
        current = 1u;
    } else if (phase == 2u) {
        if (self->f240 == 0u) {
            self->f240 = 1u;
            self->fC0 = 1u;
        }
        if (300.0f <= self->step_accumulator) {
            self->phase = 3u;
            self->f240 = 0u;
        }
        previous = 2u;
        current = 2u;
    } else if (phase == 3u) {
        if (self->f240 == 0u) {
            self->f240 = 1u;
            self->fC0 = 1u;
        }
        const Ptr<Object_0891FC34_3> node = self->node;
        if (node->flag_a == 0u && node->flag_b == 0u) {
            set_mode_and_apply(game, node, 0u);
            self->phase += 1u;
            self->f240 = 0u;
        } else if (420.0f <= self->step_accumulator) {
            set_mode_and_apply(game, node, 3u);
            self->phase += 1u;
            self->f240 = 0u;
            previous = 3u;
            current = 3u;
        } else {
            previous = 3u;
            current = 3u;
        }
    } else if (1.0f < factor) {
        factor = 1.0f;
    }

    // The blend of the two 28-byte table rows, then the seven results into the entity.
    const Ptr<Object_0891C7C4_2> table = pointer_cast<Object_0891C7C4_2>(&g_vehicle_relative_transform_table);
    interpolate_seven_floats(game, frame.at(0x20), self, table + previous * 28u, table + current * 28u, factor);
    self->f21C = float_at(game, frame.at(0x20));
    self->f220 = float_at(game, frame.at(0x24));
    self->f224 = float_at(game, frame.at(0x28));
    self->f228 = float_at(game, frame.at(0x2C));
    self->f22C = float_at(game, frame.at(0x30));
    self->f230 = float_at(game, frame.at(0x34));
    self->f234 = float_at(game, frame.at(0x38));
    func_08B4E648(game, self + 0x10u);
    func_08B4E648(game, frame.at(0x40));
    func_08B4E648(game, frame.at(0x80));

    if (index >= 0 && get_entry_type(game, owner, static_cast<u32>(index)) == 1u) {
        const u32 node = get_entry_vehicle_2(game, owner, static_cast<u32>(index));
        if (node != 0u) {
            // The node's two vectors: +0 is the translation row, +0x10 the three angles. a1 is handed on as the index the
            // two resolutions above were given (neither callee writes it).
            const u32 index_value = static_cast<u32>(index);
            const Ptr<Vector4> origin = call_virtual(game, node, 0x38u, {node, index_value}).v0;
            local_0 = origin->x;
            local_4 = origin->y;
            local_8 = origin->z;
            local_C = origin->w;
            const Ptr<Vector4> angles = call_virtual(game, node, 0x3Cu, {node, index_value}).v0;
            local_10 = angles->x;
            local_14 = angles->y;
            local_18 = angles->z;
            local_1C = angles->w;

            put_matrix(game, frame.at(0xC0), local_0, local_4, local_8);
            func_08B4E9D4(game, frame.at(0x40), frame.at(0xC0));
            rotate_about_y(game, frame.at(0x40), local_14);
            rotate_about_x(game, frame.at(0x40), local_10);
            rotate_about_z(game, frame.at(0x40), -local_18);
            rotate_about_y(game, frame.at(0x80), self->f22C * radians);
            rotate_about_x(game, frame.at(0x80), self->f228 * radians);
            put_matrix(game, frame.at(0xC0), self->f21C, self->f220, self->f224);
            func_08B4E9D4(game, frame.at(0x80), frame.at(0xC0));
            func_08B4E9D4(game, self + 0x10u, frame.at(0x40));
            func_08B4E9D4(game, self + 0x10u, frame.at(0x80));

            // The transform's last row becomes the position row at +0x1E4 and +0x50, the two angles the Y and X rotation.
            self->f1E4 = self->f40;
            self->f1E8 = self->f44;
            self->f1EC = self->f48;
            self->f1F0 = self->f4C;
            self->f50 = self->f1E4;
            self->f54 = self->f1E8;
            self->f58 = self->f1EC;
            self->f5C = self->f1F0;
            self->f60 = self->f228 * radians;
            self->f64 = self->f22C * radians;
            self->f6C = 0u;
            self->f68 = 0u;
            return self + 0x1E4u;
        }
    }
    // No node: clear the position row (the asm zeroes +0x1E4, +0x1F0, +0x1E8 and +0x1EC in that order).
    self->f1E4 = 0.0f;
    self->f1F0 = 0.0f;
    self->f1E8 = 0.0f;
    self->f1EC = 0.0f;
    return self + 0x1E4u;
}

} // namespace gt::game
