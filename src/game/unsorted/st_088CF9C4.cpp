// Structured rewrites of functions from 088CF9C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088C.hpp"
#include "gt/functions/088C.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// If word[+0xC0] < word[+0x64] (signed) leaves v0 = 1, else calls 0x088CF978 then 0x088CF2CC(self, word[+0xB4], its
// result), stores that at +0xB4 and adds the float +0xD4 into +0xD0; always clears +0xD4 and +0xB8.
GT_FUNCTION(0x088CF9C4u, accumulate_amount_above_threshold, Void, (Game &game, Ptr<Object_088CEA34> object)) {
    GT_FRAME(0x10u);
    if (signed_of(object->current_index) < signed_of(object->index_threshold)) {
    } else {
        const u32 answer = compute_amount_above_threshold(game, object);
        const u32 result = func_088CF2CC(game, object, object->excess_value, answer);
        object->excess_value = result;
        object->accumulated_value += object->increment_value;
    }
    object->increment_value = 0.0f;
    object->scale_value = 0u;
}

} // namespace gt::game
