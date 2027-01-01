// Structured rewrites of functions from 08905000 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0890.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Same body as 0x08902C00 (a0 = output pair, a1 = object, a2/a3/t0 = three geometry structs): measures the gap through
// 0x08905594 and the 0x08B4xxxx vector helpers, writes (length, wrapped distance or -1) to the output and returns it.
GT_FUNCTION(0x08905000u, locate_point_between_rows_2, Void, (Game &game, Ptr<Object_08905000> output, Ptr<Object_08903350> object, Ptr<Object_08905000_2> first, Ptr<Object_08905000_3> second, Ptr<Object_08905000_4> third)) {
    GT_FRAME(0xB0u);
    GT_LOCAL(Vector3, record, 0x48u);

    const u32 first_hit = locate_point_in_quad(game, &record, first, address_of(second->f0), address_of(third->first_point), second + 0xCu, third + 0xCu);
    if (first_hit == 0u) {
        if (locate_point_in_quad(game, &record, first, address_of(second->fC), address_of(third->middle_point), address_of(second->f18), address_of(third->third_point)) == 0u) {
            output->f0 = 0.0f;
            output->f4 = -1.0f;
            return;
        }
    }
    float wrapped = -1.0f;
    if (std::fabs(record.z) < float_of(0x7F7FFFFFu)) {
        const float limit = second->track_position;
        const float span = object->period;
        float end = third->f24;
        if (end < limit) end += span;
        const float fraction = record.x;
        wrapped = limit + (end - limit) * fraction;
        if (span < wrapped) wrapped -= span;
    }
    float length;
    if (first_hit != 0u) {
        GT_LOCAL(float[3], scratch, 0x24u);
        GT_LOCAL(float[3], tail, 0x54u);
        GT_LOCAL(float[3], mid, 0x30u);
        GT_LOCAL(float[3], second_end, 0x3Cu);
        GT_LOCAL(Vector3, measure, 0x60u);
        scratch[2] = third->middle_point.z - third->first_point.z;
        tail[2] = second->fC.z - second->f0.z;
        tail[0] = second->fC.x - second->f0.x;
        scratch[0] = third->middle_point.x - third->first_point.x;
        bits(tail[1]) = 0u;
        bits(scratch[1]) = 0u;
        subtract_vector3(game, &scratch[0], &scratch[0], &tail[0]);
        mid[0] = scratch[0];
        mid[1] = scratch[1];
        mid[2] = scratch[2];
        scale_vector3(game, &mid[0], record.x);
        second_end[0] = tail[0];
        second_end[1] = tail[1];
        second_end[2] = tail[2];
        add_vector3(game, &second_end[0], &second_end[0], &mid[0]);
        measure.x = second_end[0];
        measure.y = second_end[1];
        measure.z = second_end[2];
        const float squared = get_squared_length_vector3(game, &measure);
        length = std::sqrt(squared) * (record.y - 1.0f);
    } else {
        GT_LOCAL(float[3], scratch, 0u);
        GT_LOCAL(float[3], tail, 0x54u);
        GT_LOCAL(float[3], mid, 0xCu);
        GT_LOCAL(float[3], second_end, 0x18u);
        GT_LOCAL(Vector3, measure, 0x60u);
        tail[2] = second->f18.z - second->fC.z;
        scratch[2] = third->third_point.z - third->middle_point.z;
        tail[0] = second->f18.x - second->fC.x;
        scratch[0] = third->third_point.x - third->middle_point.x;
        bits(tail[1]) = 0u;
        bits(scratch[1]) = 0u;
        subtract_vector3(game, &scratch[0], &scratch[0], &tail[0]);
        mid[0] = scratch[0];
        mid[1] = scratch[1];
        mid[2] = scratch[2];
        scale_vector3(game, &mid[0], record.x);
        second_end[0] = tail[0];
        second_end[1] = tail[1];
        second_end[2] = tail[2];
        add_vector3(game, &second_end[0], &second_end[0], &mid[0]);
        measure.x = second_end[0];
        measure.y = second_end[1];
        measure.z = second_end[2];
        const float squared = get_squared_length_vector3(game, &measure);
        length = std::sqrt(squared) * record.y;
    }
    output->f0 = length;
    output->f4 = wrapped;
}

} // namespace gt::game
