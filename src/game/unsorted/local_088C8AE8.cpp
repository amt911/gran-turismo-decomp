// Functions that share the helpers of this file.
#include "gt/types/088D.hpp"
#include "gt/types/shared.hpp"
#include "gt/types/088C.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

void copy3(Game &game, u32 to, u32 from) {
    put_float(game, to, float_at(game, from));
    put_float(game, to + 4u, float_at(game, from + 4u));
    put_float(game, to + 8u, float_at(game, from + 8u));
}

bool push_vertex(Game &game, u32 self, u32 from) {
    const s32 index = static_cast<s32>(word(game, self + 0xACCu));
    if (index >= 0x8C) return false;
    const u32 entry = self + 0x250u + static_cast<u32>(index) * 12u;
    put(game, self + 0xACCu, static_cast<u32>(index + 1));
    put_float(game, entry + 4u, float_at(game, from));
    put_float(game, entry + 8u, float_at(game, from + 4u));
    put_float(game, entry + 12u, float_at(game, from + 8u));
    return true;
}

s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<s32>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

} // namespace

// 0x088C8AE8 (a0 = object, f12 = first sample, f13 = last sample, void): walks the samples in 5-unit bands (0x40A00000) from f12 to
// f13. The band's two ends come from 088D32E0 (which of the object's quality modes 088D2C30 answers yes for decides the
// mode: 9/2/6 for the band start, 8/1/6 for the rest — the first mode query of each pair stores its own code first, so a
// refused query leaves the default 6 there). Each band's four corner points are subtracted pairwise (08B4AA68, in place),
// the lengths are the roots of three 08B4A720 dot products (the first two land in f21 / f22, the third scales the
// normalisation), the two directions are normalised (08B4A5E8) and 088C896C emits the pair; the vertices land in the
// table at +0x250 in 12-byte steps while the count at +0xACC stays under 0x8C. The band count is
// max(1, trunc((f13 - f12) / 5)) at +0xAC8, the row count max(1, trunc(sqrt(len) / 5)) at +0xAC4; band_start carries the band
// start into the next band and is what the s7 direction is scaled by, as in the asm.
GT_FUNCTION(0x088C8AE8u, build_ground_band_vertices, Void, (Game &game, Ptr<Object_088C8AE8> self, float start, float end)) {
    constexpr float kStep = 5.0f;  // `lui $at, 0x40A0`
    GT_FRAME(0xE0u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_C, 0xCu);
    GT_LOCAL(Object_088D32E0, local_18, 0x18u);
    GT_LOCAL(Object_088D32E0, local_24, 0x24u);
    GT_LOCAL(Object_088D32E0, local_30, 0x30u);
    GT_LOCAL(Object_088D32E0, local_3C, 0x3Cu);
    GT_LOCAL(Vector3, local_48, 0x48u);
    GT_LOCAL(Vector3, local_54, 0x54u);
    GT_LOCAL(Vector3, local_60, 0x60u);
    GT_LOCAL(Vector3, local_6C, 0x6Cu);

    float band_start = end - start;
    if (query_through_helper(game, self->f4, 6u) == 0u) {
        self->f8 = 0u;
        return;
    }
    if (band_start < 0.0f) {
        self->f8 = 0u;
        return;  // v0 = that query's non-zero answer
    }

    u32 mode_start;
    if (query_through_helper(game, self->f4, 9u) != 0u) {
        mode_start = 9u;
    } else {
        mode_start = query_through_helper(game, self->f4, 2u) == 0u ? 6u : 2u;
    }
    u32 mode_rest = 8u;
    if (query_through_helper(game, self->f4, 8u) == 0u) {
        mode_rest = query_through_helper(game, self->f4, 1u) == 0u ? 6u : 1u;
    }

    const s32 bands = trunc_w_s(band_start / kStep);
    if (bands > 0) {
        self->fAC8 = static_cast<u32>(bands);
    } else {
        self->fAC8 = 1u;
    }
    self->fACC = 0u;
    const s32 band_count = static_cast<s32>(self->fAC8);
    if (band_count <= 0) return;

    u32 band = 0;
    for (;;) {
        band_start = start + static_cast<float>(static_cast<s32>(band)) * kStep;
        if (end < band_start) band_start = end;
        const float pos_a = band_start;
        float pos_b = band_start + kStep;
        if (end < pos_b) pos_b = end;

        get_node_floor_position(game, &local_18, self->f4, mode_start, pos_a);
        get_node_floor_position(game, &local_24, self->f4, mode_start, pos_b);
        get_node_floor_position(game, &local_30, self->f4, mode_rest, pos_a);
        get_node_floor_position(game, &local_3C, self->f4, mode_rest, pos_b);

        copy3(game, address_of(local_48), address_of(local_30));
        subtract_vector3(game, &local_48.x, &local_48.x, &local_18.position.x);
        copy3(game, address_of(local_54), address_of(local_3C));
        subtract_vector3(game, &local_54.x, &local_54.x, &local_24.position.x);

        const float length_sq_a = get_squared_length_vector3(game, &local_48);
        const float length_sq_b = get_squared_length_vector3(game, &local_54);
        const float length_sq_c = get_squared_length_vector3(game, &local_48);
        const float length_a = std::sqrt(length_sq_a);  // f21
        const float length_b = std::sqrt(length_sq_b);  // f22
        scale_vector3(game, &local_48.x, 1.0f / std::sqrt(length_sq_c));
        const float length_sq_d = get_squared_length_vector3(game, &local_54);
        scale_vector3(game, &local_54.x, 1.0f / std::sqrt(length_sq_d));

        const s32 rows = trunc_w_s(length_a / kStep);
        if (rows > 0) {
            self->row_count = static_cast<u32>(rows);
        } else {
            self->row_count = 1u;
        }

        if (static_cast<s32>(self->row_count) >= 0) {
            u32 row = 0;
            for (;;) {
                for (u32 column = 0; column < 2u; ++column) {
                    const float limit = static_cast<float>(static_cast<s32>(row + column)) * kStep;
                    // f12 (the first direction's factor) is the smaller of the two, and band_start -- the band start the second
                    // direction is scaled by -- is set to f22 by the plain `bc1t`'s delay slot, then clamped by f1.
                    const float scale = length_a < limit ? length_a : limit;
                    band_start = length_b;
                    if (!(length_b < limit)) band_start = limit;

                    copy3(game, address_of(local_C), address_of(local_48));
                    scale_vector3(game, &local_C, scale);
                    copy3(game, address_of(local_60), address_of(local_18));
                    add_vector3(game, &local_60.x, &local_60.x, &local_C);
                    copy3(game, address_of(local_0), address_of(local_54));
                    scale_vector3(game, &local_0, band_start);
                    copy3(game, address_of(local_6C), address_of(local_24));
                    add_vector3(game, &local_6C.x, &local_6C.x, &local_0);
                    offset_point_above_course_floor(game, pointer_cast<Object_088C896C>(self), &local_60);
                    offset_point_above_course_floor(game, pointer_cast<Object_088C896C>(self), &local_6C);
                    // A full table skips the second vertex and both go on with the next column.
                    if (push_vertex(game, self, address_of(local_60))) push_vertex(game, self, address_of(local_6C));
                }
                row += 1u;
                if (static_cast<s32>(self->row_count) >= static_cast<s32>(row)) continue;
                break;
            }
        }
        // The band's closing edges: one from the 0x3C corner and three from the 0x24 one, each skipped once the table is
        // full (the first two leave the whole band, the last two only the rest of the tail).
        if (push_vertex(game, self, address_of(local_3C)) && push_vertex(game, self, address_of(local_24)) &&
            push_vertex(game, self, address_of(local_24))) {
            push_vertex(game, self, address_of(local_24));
        }

        band += 1u;
        if (static_cast<s32>(band) < static_cast<s32>(self->fAC8)) continue;
        break;
    }
      // the loop's last `slt` answer
}

} // namespace gt::game
