// Structured rewrites of functions from 0884DEA0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0884.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Looks up an object through a temporary holder; a positive count stores the value of source's object (virtual +0x3C) at
// +0x88 of it, otherwise the value stored there is copied as a new integer object into the holder `out`.
GT_FUNCTION(0x0884DEA0u, MCarDriverParameter_user_number, Word, (Game &game, u32 out, u32 script_context, s32 count, Ptr<Object_0884DEA0_3> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, found, 4u);
    mCarDriverParameter_holder_from(game, &found, script_context);
    const u32 holder = found;
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 converted = func_0884D3D8(game, holder);
    gt_core_holder_destroy(game, &found);
    if (count > 0) {
        const Ptr<Object_0884DEA0_target> target = func_08896FB0(game, converted);
        const u32 object = source->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 value = call_virtual(game, object, 0x3Cu, {object}).v0;
        target->f88 = value;
        return value;
    }
    const Ptr<Object_0884DEA0_target_v2> target = func_08896FB0(game, converted);
    GT_LOCAL(u32, integer, 0u);
    adhoc_new_integer_object(game, address_of(integer), target->f88);
    if (out != address_of(integer)) gt_core_holder_reset(game, out, integer);
    return gt_core_holder_destroy(game, &integer);
}

} // namespace gt::game
