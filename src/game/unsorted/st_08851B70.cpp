// Structured rewrites of functions from 08851B70 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0885.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Byte accessor: a0 = text holder, count = direction (> 0 writes), a3 = object holder.
// Writes the byte at object + 0x13A from the virtual accessor when writing, else reads it into a new integer object.
GT_FUNCTION(0x08851B70u, mCarParameter_FrontSpringRate, Word, (Game &game, u32 text, Ptr<Object_0881BF5C_2> source, u32 count, Ptr<Object_08851B70_3> holder)) {
    GT_FRAME(0x20u);
    if (signed_of(count) > 0) {
        GT_LOCAL(u32, handle, 8u);
        mCarParameter_holder_from(game, &handle, source);
        const Ptr<Object_0881B068> owner = handle;
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 container = func_08854678(game, owner);
        gt_core_holder_destroy(game, &handle);
        const Ptr<Object_08851B70_object> object = CarParameter_selected_block_address(game, container);
        const u32 subject = holder->front_spring_rate;
        if (subject == 0u) gt_core_null_object_check(game);
        const u32 value = call_virtual(game, subject, 0x3Cu, {subject}).v0;
        const u32 result = value;
        object->f13A = value;
        return result;
    }
    GT_LOCAL(u32, handle, 4u);
    mCarParameter_holder_from(game, &handle, source);
    const Ptr<Object_0881B068> owner = handle;
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 container = func_08854678(game, owner);
    gt_core_holder_destroy(game, &handle);
    const Ptr<Object_08851B70_object_v2> object = get_selected_parameter_block(game, container);
    const u32 value = object->f13A;
    GT_LOCAL(u32, buffer, 0u);
    adhoc_new_integer_object(game, address_of(buffer), value);
    const u32 temporary = buffer;
    if (text != address_of(buffer)) gt_core_holder_reset(game, text, temporary);
    return gt_core_holder_destroy(game, &buffer);
}

} // namespace gt::game
