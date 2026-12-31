// Structured rewrites of functions from 08905000 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0890.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0890.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// First entry (among the halfword count at +2) of the box object a0 whose 0x08909184 value for point a1 is >= 0, else -1.0f.
GT_FUNCTION(0x08909348u, get_first_item_plane_distance, Float, (Game &game, Ptr<Object_08908F70> bounds, Ptr<Vector3> point)) {
    GT_FRAME(0x20u);
    Saved saved(game.rt, game.ctx, frame, {{16, 0x0u}, {17, 0x4u}, {18, 0x8u}});
    const float px = point->x;
    if (px < bounds->min_x) {
        return -1.0f;
    }
    const float py = point->y;
    if (py < bounds->min_y) {
        return -1.0f;
    }
    const float pz = point->z;
    if (pz < bounds->min_z) {
        return -1.0f;
    }
    if (bounds->max_x < px) {
        return -1.0f;
    }
    if (bounds->max_y < py) {
        return -1.0f;
    }
    if (bounds->max_z < pz) {
        return -1.0f;
    }
    const u32 count = bounds->plane_count;
    if (count == 0u) {
        return -1.0f;
    }
    s32 index = 0;
    do {
        const Ptr<Vector4> list = bounds->plane_list;
        const Ptr<u16> item = bounds->items[index];
        const float distance = get_min_plane_distance(game, item, point, list);
        ++index;
        if (0.0f <= distance) return distance;
    } while (index < signed_of(bounds->plane_count));
      // the failed `index < count` test
    return -1.0f;
}

} // namespace gt::game
