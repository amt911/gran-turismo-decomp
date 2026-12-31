// Structured rewrites of functions from 088E1C04 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8A.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088F.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/pixels.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Draws particle a1 of system a0 as a rotated quad: colour from 0x088F3084, corners from the rotation 0x08B580F0 gives
// for the record's angle, texture coordinates chosen by the top bits of the record's byte +2.
GT_FUNCTION(0x088F3140u, draw_particle, Void, (Game &game, Ptr<Object_088F2BA8> system, Ptr<Vector4> particle)) {
    GT_FRAME(0x60u);
    const Ptr<Object_088F2D38_row> record = address_of(system->buffer->rows[bits(particle->w)]);
    const u32 colour = compute_particle_colour(game, system, pointer_cast<Object_088F3084_1>(particle));
    const float angle = record->angle;
    const u32 frame_index = u8_at(game, record + 2u) >> 6;
    GT_LOCAL(float, low_slot, 0u);
    GT_LOCAL(float, high_slot, 4u);
    render::sin_cos(game, address_of(low_slot), address_of(high_slot), angle);
    const float low = low_slot;
    const float high = high_slot;
    const float size = record->size;
    const float x = particle->x;
    const float y = particle->y;
    const float z = particle->z;
    const float sum = size * (high + low);
    const float difference = (high - low) * size;
    const u32 corners = frame.at(8u);
    put_float(game, corners + 0x0u, difference + x);
    put_float(game, corners + 0x4u, sum + y);
    put_float(game, corners + 0x8u, z);
    put_float(game, corners + 0xCu, x - sum);
    put_float(game, corners + 0x10u, difference + y);
    put_float(game, corners + 0x14u, z);
    put_float(game, corners + 0x18u, sum + x);
    put_float(game, corners + 0x1Cu, y - difference);
    put_float(game, corners + 0x20u, z);
    put_float(game, corners + 0x24u, x - difference);
    put_float(game, corners + 0x28u, y - sum);
    put_float(game, corners + 0x2Cu, z);
    draw_colored_vertices(game, system, corners, data_particle_corner_frames + frame_index * 32u, colour, colour, 4u);
}

} // namespace gt::game
