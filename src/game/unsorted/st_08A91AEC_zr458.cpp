// Structured rewrites of functions from 08A91AEC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A91AEC_zr458 {

using namespace gt::game::structured;

} // namespace st_08A91AEC_zr458
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A91AEC_zr458;

// Inserts `value` (a0) into the list header at `list` (a1): when a temporary of the value is not null, a second
// temporary (null fails through 0x08A5BB7C) is inserted recursively and released; then the value is pushed at the finish
// pointer (0x08C3548C reallocates when it is at the end) and its temporary is released.
GT_FUNCTION(0x08AAE4E4u, insert_recursive_value_into_list, Void, (Game &game, u32 value, Ptr<Object_08AAE4E4_1> list)) {
    GT_FRAME(0x30u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u}, {21u, 0x24u}, {31u, 0x28u}});
    GT_LOCAL(u32, first_slot, 0xCu);
    GT_LOCAL(u32, second_slot, 8u);
    GT_LOCAL(u32, third_slot, 4u);
    GT_LOCAL(u32, value_slot, 0u);

    set_from_source_object(game, &first_slot, value);
    const u32 first = first_slot;  // read before the release (its delay slot)
    gt_core_holder_destroy(game, &first_slot);
    if (first != 0u) {
        set_from_source_object(game, &second_slot, value);
        const u32 second = second_slot;
        if (second == 0u) gt_core_null_object_check(game);
        insert_recursive_value_into_list(game, second, list);
        gt_core_holder_destroy(game, &second_slot);
    }

    value_slot = value;
    func_08AAE20C(game, &third_slot, address_of(value_slot));

    const Ptr<u32> finish = list->end;
    const u32 end = list->capacity;
    if (finish == end) {
        insert_one_element_2(game, list, finish, address_of(third_slot));
    } else {
        Ptr<u32> next = finish;
        if (finish != 0u) {
            func_08AAE214(game, finish, &third_slot);
            next = list->end;
        }
        list->end = next + 4u;
    }
    gt_core_holder_destroy(game, &third_slot);
}

} // namespace gt::game

