// Structured rewrites of functions from 088A9464 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C89.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088A9464 {

using namespace gt::game::structured;

} // namespace st_088A9464
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088A9464;

// Answers the object at +0x10 of a0, or the constant 0x08C89CDC when there is none; with an object, tail-calls
// 0x088A6088 with the object in a0 and its default string in v0.
GT_FUNCTION(0x088A9464u, Class_08CC2CB8_get_model_code_or_default, Word, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Object_088A5928> object = self->car_parameters;
    if (object == 0u) {
        return data_default_model_code;
    }
    return get_selected_model_code_2(game, object);
}

// Forwards to the object at +0xC of a0 through 0x0893A808 when there is one, with 1 in v0; with no object it just
// answers 1.
GT_FUNCTION(0x088A9504u, Class_08CC2CB8_check_car_or_one, Word, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Car> object = self->car;
    if (object == 0u) {
        return 1u;
    }
    return func_0893A808(game, object);
}

// Releases the object at a0: locks a0 + 0x20 (0x08B344E0), drops the shared references in its slots +0x50 and +0x58
// (each cleared first), clears the byte at +0x2DC, and tail-calls 0x08B3457C with a0 + 0x20.
GT_FUNCTION(0x088AAF00u, release_shared_references, Void, (Game &game, Ptr<Object_0889C2C0_2> object)) {
    const u32 inner = object + 0x20u;
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, inner);
    const u32 first = object->f50;
    object->f4C = 0u;
    object->f50 = 0u;
    if (first != 0u) release_block(game, first);
    const u32 second = object->f58;
    object->f54 = 0u;
    object->f58 = 0u;
    if (second != 0u) release_block(game, second);
    object->f2DC = 0u;
    frame.close();
    gt_libc_page_heap_heap_unlock(game, inner);
}

// Tail-calls 0x088AB45C with a0 = word(a0 + 0x10) + a1 * 0x428 (a1 * 0x400 + a1 * 0x40 + a1 * 0x28).
GT_FUNCTION(0x088AF2F8u, func_088AF2F8, Void, (Game &game, Ptr<Object_088AF0F8> object, u32 index)) {
    const Ptr<Object_088AB42C> base = object->record_array;
    reset_contact_state(game, base + (index << 6) + (index << 10));
}

} // namespace gt::game

