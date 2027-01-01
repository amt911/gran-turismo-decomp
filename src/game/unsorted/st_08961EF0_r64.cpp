// Structured rewrites of functions from 08961EF0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/089A.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Object holder (argument 0): replaces it with a new Adhoc integer holding bit 9 of the word at +0x138 of the object that
// 0x089A354C fetches.
GT_FUNCTION(0x089A3FECu, MRootWindow_isClosed, Word, (Game &game, u32 self, Ptr<Object_0880B184_2> window_holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, value, 0u);
    GT_LOCAL(u32, source, 4u);
    mRootWindow_holder_from(game, address_of(source), window_holder);
    const Ptr<Object_089A3FEC_object> object = source;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 flag = bit_field(object->flags, 9u, 1u);
    adhoc_new_integer_object(game, address_of(value), flag);
    if (self != address_of(value)) gt_core_holder_reset(game, self, value);
    gt_core_holder_destroy(game, &value);
    return gt_core_holder_destroy(game, &source);
}

} // namespace gt::game
