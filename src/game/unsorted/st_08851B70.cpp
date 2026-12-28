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

// Byte accessor: a0 = text holder, a2 = direction (> 0 writes), a3 = object holder.
// Writes the byte at object + 0x13A from the virtual accessor when writing, else reads it into a new integer object.
GT_FUNCTION(0x08851B70u, func_08851B70, Word, (Game &game, u32 text, Ptr<Object_0881BF5C_2> a1, u32 a2, Ptr<Object_08851B70_3> holder)) {
    u32 result = 0u;
    Frame frame(game, 0x20u);
    if (signed_of(a2) > 0) {
        const u32 handle = frame.at(8u);
        func_088547C4(game, handle, a1);
        const Ptr<Object_0881B068> owner = word(game, handle);
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 container = func_08854678(game, owner);
        gt_core_holder_destroy(game, handle);
        const Ptr<Object_08851B70_object> object = CarParameter_selected_block_address(game, container);
        const u32 subject = holder->f0;
        if (subject == 0u) gt_core_null_object_check(game);
        const u32 value = call_virtual(game, subject, 0x3Cu, {subject}).v0; result = value;
        object->f13A = value;
        return result;
    }
    const u32 handle = frame.at(4u);
    func_088547C4(game, handle, a1);
    const Ptr<Object_0881B068> owner = word(game, handle);
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 container = func_08854678(game, owner);
    gt_core_holder_destroy(game, handle);
    const Ptr<Object_08851B70_object_v2> object = func_088A65E8(game, container);
    const u32 value = object->f13A;
    const u32 buffer = frame.at(0u);
    adhoc_new_integer_object(game, buffer, value);
    const u32 temporary = word(game, buffer);
    if (text != buffer) gt_core_holder_reset(game, text, temporary);
    return gt_core_holder_destroy(game, buffer);
}

} // namespace gt::game
