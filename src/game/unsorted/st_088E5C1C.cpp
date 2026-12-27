// Structured rewrites of functions from 088E5C1C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088E.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Forwards to the handler at +8 with the id at +4; returns -1 when there is no handler.
GT_FUNCTION(0x088E70C0u, func_088E70C0, Word, (Game &game, Ptr<Object_088E70C0> self)) {
    const Ptr<Object_08865F04_2> object = self->f8;
    if (object == 0u) {
        return 0xFFFFFFFFu;
    }
    return func_088DB6E4(game, object, self->f4);
}

// Forwards to the handler at +8 with the id at +4; returns -1 when there is no handler.
GT_FUNCTION(0x088E7154u, func_088E7154, Word, (Game &game, Ptr<Object_088E70C0> self)) {
    const Ptr<Object_08865F04_2> object = self->f8;
    if (object == 0u) {
        return 0xFFFFFFFFu;
    }
    return func_088DA1C8(game, object, self->f4);
}

// Forwards to the handler at +8 with the id at +4; returns 0 when there is no handler.
GT_FUNCTION(0x088E7260u, func_088E7260, Word, (Game &game, Ptr<Object_088E70C0> self)) {
    const Ptr<Object_08865F04_2> object = self->f8;
    if (object == 0u) {
        return 0u;
    }
    return func_088DF160(game, object, self->f4);
}

// Forwards to the handler at +8 with the id at +4; returns -1 when there is no handler.
GT_FUNCTION(0x088E7544u, func_088E7544, Word, (Game &game, Ptr<Object_088E70C0> self)) {
    const Ptr<Object_08865F04_2> object = self->f8;
    if (object == 0u) {
        return 0xFFFFFFFFu;
    }
    return func_088DC858(game, object, self->f4);
}

// Returns 0 when both +0x4 and +0x2C4 of the object are 3, else 1.
GT_FUNCTION(0x088E7F6Cu, func_088E7F6C, Word, (Game &game, Ptr<Object_088E7E94> self)) {
    u32 result = 0u;
    if (self->f4 != 3u || self->f2C4 != 3u) result = 1u;
    return result;
}

} // namespace gt::game
