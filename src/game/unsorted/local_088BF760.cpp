// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/types/088B.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/sound.hpp"

namespace gt::game {

using namespace structured;

// Answers a request for `self`: when the flag byte of the request's owner (+4, byte 0x69E) is set and virtual slot 0x18 (self, 3) is
// non-zero the answer is 3; otherwise the point of 0x088DF13C(+8, +0xC) and the request's floats go to 088BBED4 (flag set) or 088BDC24.
GT_FUNCTION(0x088BF760u, choose_path_point_id, Word, (Game &game, Ptr<Object_088BBED4> self, Ptr<Object_088BC9A8> request)) {
    GT_FRAME(0x10u);
    const bool flagged = request->scale_object->f69E != 0u;
    if (flagged && call_virtual(game, self, 0x18u, {self, 3u}).v0 != 0u) return 3u;
    const Ptr<float> point = get_entry_data(game, request->data_table, request->index);
    const Ptr<CarRecord> first = flagged ? nullptr : Ptr<CarRecord>(request->car_record);
    const Ptr<Object_088BC31C_scale_object> owner = request->scale_object;
    const float x = *point;
    const float limit = flagged ? 0.0f : float(first->width);
    const float z = owner->z_coordinate;
    const float y = owner->x_coordinate;
    frame.close();
    if (flagged) return find_nearest_point_id(game, self, 0u, x, y, z);
    return choose_nearest_candidate_id(game, self, 0u, x, y, z, limit);
}

// Blends the four floats of `first` and `second` with the per-element factors and one strength, through 089C1FDC on each pair;
// nothing is done when the two vectors are already equal.
GT_FUNCTION(0x089C2024u, step_vector_toward_target, Void, (Game &game, Ptr<Vector4> first, Ptr<Vector4> second, Ptr<Object_089C2024_2> factors, float strength)) {
    GT_FRAME(0x20u);
    if (first->x == second->x && first->y == second->y
        && first->z == second->z && first->w == second->w) {
        return;
    }
    for (u32 offset = 0u; offset < 0xCu; offset += 4u) {
        step_value_toward_target(game, first + offset, second + offset, float_at(game, factors + offset), strength);
    }
    const float factor = factors->factor;
    frame.close();
    step_value_toward_target(game, address_of(first->w), address_of(second->w), factor, strength);
}

} // namespace gt::game
