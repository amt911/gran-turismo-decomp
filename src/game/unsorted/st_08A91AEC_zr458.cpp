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
GT_FUNCTION(0x08AAE4E4u, func_08AAE4E4, Void, (Game &game, u32 value, Ptr<Object_08AAE4E4_1> list)) {
    Frame frame(game, 0x30u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u}, {21u, 0x24u}, {31u, 0x28u}});
    const u32 first_slot = frame.at(0xCu);
    const u32 second_slot = frame.at(0x8u);
    const u32 third_slot = frame.at(0x4u);
    const u32 value_slot = frame.at(0x0u);

    func_08AAE358(game, first_slot, value);
    const u32 first = word(game, first_slot);  // read before the release (its delay slot)
    gt_core_holder_destroy(game, first_slot);
    if (first != 0u) {
        func_08AAE358(game, second_slot, value);
        const u32 second = word(game, second_slot);
        if (second == 0u) gt_core_null_object_check(game);
        func_08AAE4E4(game, second, list);
        gt_core_holder_destroy(game, second_slot);
    }

    put(game, value_slot, value);
    func_08AAE20C(game, third_slot, value_slot);

    const Ptr<Object_08808608> finish = list->f4;
    const u32 end = list->f8;
    if (finish == end) {
        func_08C3548C(game, list, finish, third_slot);
    } else {
        Ptr<Object_08808608> next = finish;
        if (finish != 0u) {
            func_08AAE214(game, finish, third_slot);
            next = list->f4;
        }
        list->f4 = next + 4u;
    }
    gt_core_holder_destroy(game, third_slot);
}

} // namespace gt::game

