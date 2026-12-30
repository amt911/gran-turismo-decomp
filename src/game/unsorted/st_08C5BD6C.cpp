// Structured rewrites of functions from 08C5BD6C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDB.hpp"
#include "gt/types/08B6.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Object setup: vtable 0x08CDB800 at +0, flag (raw_flag != 0) at +4, value at +8; then base constructor 0x08B60C98(object, 0, 0).
GT_FUNCTION(0x08C5D538u, MoneypunctInternational_construct_3, Word, (Game &game, Ptr<Object_08B60A94> object, Ptr<Object_08C5905C> value, u32 raw_flag)) {
    const u32 flag = raw_flag != 0u ? 1u : 0u;
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    object->inner = value;
    object->f4 = flag;
    object->method_table = methods_08CDB800;
    return initialize_international_money_punctuation(game, pointer_cast<Object_08B60C98>(object));
}

// Same object setup as 08C5D538: vtable 0x08CDB800, flag (raw_flag != 0) at +4, value at +8, then 0x08B60C98(object, 0, 0).
GT_FUNCTION(0x08C5D598u, MoneypunctInternational_construct_4, Word, (Game &game, Ptr<Object_08B60A94> object, Ptr<Object_08C5905C> value, u32 raw_flag)) {
    const u32 flag = raw_flag != 0u ? 1u : 0u;
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    object->inner = value;
    object->f4 = flag;
    object->method_table = methods_08CDB800;
    return initialize_international_money_punctuation(game, pointer_cast<Object_08B60C98>(object));
}

} // namespace gt::game
