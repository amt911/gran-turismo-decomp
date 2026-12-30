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
        const float a = object->f41C;
        const float b = object->f428;
        const float c = object->f420;
        const float half_d = object->f424 * 0.5f;
        const float cb = b * c;
        const float ab = a * b;
        object->f60[0u].f4.f4 = a - ab;
        object->f60[1u].f4.f0 = half_d - ab;
        object->f60[1u].f4.f4 = a;
        object->f60[2u].f4.f0 = ab - half_d;
        object->f60[2u].f4.f4 = a;
        object->f60[3u].f4.f4 = a - ab;
        object->f60[4u].f4.f0 = -half_d;
        object->f60[4u].f4.f4 = cb - c;
        object->f60[5u].f4.f0 = cb - half_d;
        object->f60[5u].f4.f4 = -c;
        object->f60[6u].f4.f0 = half_d - cb;
        object->f60[6u].f4.f4 = -c;
        object->f60[7u].f4.f0 = half_d;
        object->f60[7u].f4.f4 = cb - c;
        object->f60[0u].f4.f0 = half_d;
        object->f60[3u].f4.f0 = -half_d;
        float largest = 0.0f;
        for (u32 index = 0u; index < 8u; ++index) {
            const u32 element = object + 0x60u + index * 0x44u;
            const Ptr<Object_088AD76C_record> record = object + 0x280u + index * 0x28u;
            const Ptr<Object_088AD76C_next> next = address_of(object->f60[(index + 1u) & 7u]);
            const float y = object->f60[index].f4.f4;
            const float x = object->f60[index].f4.f0;
            object->f60[index].f4.fC = y;
            object->f60[index].f4.f8 = x;
            const float length_squared = func_08B4A708(game, element + 0x0Cu);
            scale_vector2(game, address_of(object->f60[index].f4.f8), 1.0f / std::sqrt(length_squared));
            put(game, element + 0x44u, 0xFFFFFFFFu);
            object->f60[index].f4.f20 = 0.0f;
            object->f60[index].f38 = 0u;
            object->f60[index].f40 = 0u;
            object->f60[index].f3C = 0u;
            put8(game, record + 0x20u, 0u);
            record->f4 = bits(object->f60[index].f4.f0);
            record->f8 = bits(object->f60[index].f4.f4);
            record->fC = bits(next->f4.f0);
            record->f10 = bits(next->f4.f4);
            const float dx = next->f4.f0 - object->f60[index].f4.f0;
            const float dy = next->f4.f4 - object->f60[index].f4.f4;
            record->f14.f0 = dy;
            record->f14.f4 = -dx;
            const float edge_squared = func_08B4A708(game, address_of(record->f14));
            scale_vector2(game, address_of(record->f14.f0), 1.0f / std::sqrt(edge_squared));
            const float cross = psp_mul(-record->f14.f0, object->f60[index].f4.f0) -
                                psp_mul(record->f14.f4, object->f60[index].f4.f4);
            record->f14.f8 = cross;
            const float side = func_08B4A708(game, address_of(object->f60[index].f4));
            if (largest < side) largest = side;
        }
        object->f43E = 1u;
        object->f438 = 0u;
        object->f3C4 = std::sqrt(largest);
    }
    reset_contact_state(game, object);
}

// Scales the source vector at word(a1) into self: +0x4C = 0.5 * (+8), +0x50 = 0.9 * (+0xC), +0x54 = (+0),
// +0x58 = 0.5 * (+8), +0x5C = 0.1 * (+0xC), +0x60 = (+4). Then tail-calls 0x088B5534(self, a1).
GT_FUNCTION(0x088B55ECu, set_dimensions_from_car_record, Void, (Game &game, Ptr<Object_088B5534> self, Ptr<Object_088B5534_1> source_slot)) {
    const Ptr<CarRecord> source = source_slot->f0;
    self->f4C = source->width * 0.5f;
    self->f50 = source->height * 0.9f;
    self->f54 = source->f0;
    self->f58 = source->width * 0.5f;
    self->f5C = source->height * 0.1f;
    self->f60 = source->f4;
    copy_transformed_source_floats(game, self, source_slot);
}

} // namespace gt::game
