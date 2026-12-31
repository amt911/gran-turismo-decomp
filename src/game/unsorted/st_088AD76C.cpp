// Structured rewrites of functions from 088AD76C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088A.hpp"
#include "gt/types/088B.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Rebuilds the object's eight box corners (0x44-byte elements at +0x60) and edge records (0x28 bytes at +0x280) from the
// values at +0x41C..+0x428, stores the largest corner distance at +0x3C4, then continues in 0x088AB45C. Argument: the object.
GT_FUNCTION(0x088AD76Cu, rebuild_box_corners, Void, (Game &game, Ptr<Object_088AB45C> object)) {
    {
        GT_FRAME(0x40u);
        const float a = object->first_extent;
        const float b = object->fourth_extent;
        const float c = object->second_extent;
        const float half_d = object->third_extent * 0.5f;
        const float cb = b * c;
        const float ab = a * b;
        object->corners[0u].position.y = a - ab;
        object->corners[1u].position.x = half_d - ab;
        object->corners[1u].position.y = a;
        object->corners[2u].position.x = ab - half_d;
        object->corners[2u].position.y = a;
        object->corners[3u].position.y = a - ab;
        object->corners[4u].position.x = -half_d;
        object->corners[4u].position.y = cb - c;
        object->corners[5u].position.x = cb - half_d;
        object->corners[5u].position.y = -c;
        object->corners[6u].position.x = half_d - cb;
        object->corners[6u].position.y = -c;
        object->corners[7u].position.x = half_d;
        object->corners[7u].position.y = cb - c;
        object->corners[0u].position.x = half_d;
        object->corners[3u].position.x = -half_d;
        float largest = 0.0f;
        for (u32 index = 0u; index < 8u; ++index) {
            const u32 element = object + 0x60u + index * 0x44u;
            const Ptr<Object_088AD76C_record> record = object + 0x280u + index * 0x28u;
            const Ptr<Object_088AD76C_next> next = address_of(object->corners[(index + 1u) & 7u]);
            const float y = object->corners[index].position.y;
            const float x = object->corners[index].position.x;
            object->corners[index].position.fC = y;
            object->corners[index].position.f8 = x;
            const float length_squared = func_08B4A708(game, element + 0x0Cu);
            scale_vector2(game, address_of(object->corners[index].position.f8), 1.0f / std::sqrt(length_squared));
            put(game, element + 0x44u, 0xFFFFFFFFu);
            object->corners[index].position.offer = 0.0f;
            object->corners[index].f38 = 0u;
            object->corners[index].f40 = 0u;
            object->corners[index].f3C = 0u;
            put8(game, record + 0x20u, 0u);
            record->first_x = bits(object->corners[index].position.x);
            record->first_y = bits(object->corners[index].position.y);
            record->second_x = bits(next->position.x);
            record->second_y = bits(next->position.y);
            const float dx = next->position.x - object->corners[index].position.x;
            const float dy = next->position.y - object->corners[index].position.y;
            record->delta.x = dy;
            record->delta.y = -dx;
            const float edge_squared = func_08B4A708(game, address_of(record->delta));
            scale_vector2(game, address_of(record->delta.x), 1.0f / std::sqrt(edge_squared));
            const float cross = psp_mul(-record->delta.x, object->corners[index].position.x) -
                                psp_mul(record->delta.y, object->corners[index].position.y);
            record->delta.f8 = cross;
            const float side = func_08B4A708(game, address_of(object->corners[index].position));
            if (largest < side) largest = side;
        }
        object->f43E = 1u;
        object->f438 = 0u;
        object->radius = std::sqrt(largest);
    }
    reset_contact_state(game, object);
}

// Scales the source vector at word(a1) into self: +0x4C = 0.5 * (+8), +0x50 = 0.9 * (+0xC), +0x54 = (+0),
// +0x58 = 0.5 * (+8), +0x5C = 0.1 * (+0xC), +0x60 = (+4). Then tail-calls 0x088B5534(self, a1).
GT_FUNCTION(0x088B55ECu, set_dimensions_from_car_record, Void, (Game &game, Ptr<Object_088B5534> self, Ptr<Object_088B5534_1> source_slot)) {
    const Ptr<CarRecord> source = source_slot->car_record;
    self->half_width = source->width * 0.5f;
    self->height_90_percent = source->height * 0.9f;
    self->f54 = source->x_position;
    self->f58 = source->width * 0.5f;
    self->height_10_percent = source->height * 0.1f;
    self->f60 = source->f4;
    copy_transformed_source_floats(game, self, source_slot);
}

} // namespace gt::game
