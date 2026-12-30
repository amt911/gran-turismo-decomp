// Structured rewrites of functions from 088511E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/shared.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Builds an array (a0) from a temporary smart pointer to a fresh object (source is the caller's argument to 0x088547C4); fills five
// floats in the frame with 0x088A5CC0 and each float becomes a string object (0x08A87EEC) stored in array->data[i].
GT_FUNCTION(0x088511E0u, adhoc_init_04B808_computeQuickTunePerformance, Word, (Game &game, u32 output, Ptr<Object_0881BF5C_2> source)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, temporary, 4u);
    mCarParameter_holder_from(game, &temporary, source);
    const Ptr<Object_0881B068> object = temporary;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_088A5CC0> converted = func_08854678(game, object);
    gt_core_holder_destroy(game, &temporary);
    const u32 values = frame.at(0xCu);
    GT_LOCAL(u32, array, 8u);
    func_088A5CC0(game, converted, values, frame.at(0x10u), frame.at(0x14u), frame.at(0x18u), frame.at(0x1Cu));
    ArrayObject_make(game, &array, 5u);
    for (u32 index = 0u; index != 0x14u; index += 4u) {
        const u32 base = word(game, array + 0x14u);
        const float value = float_at(game, values + index);
        adhoc_new_float_object(game, address_of(local_0), value);
        const u32 element = base + index;
        if (element != address_of(local_0)) gt_core_holder_reset(game, element, local_0);
        gt_core_holder_destroy(game, &local_0);
    }
    if (output != address_of(array)) gt_core_holder_reset(game, output, array);
    return gt_core_holder_destroy(game, &array);
}

} // namespace gt::game
