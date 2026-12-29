// Structured rewrites of functions from 08B5209C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// a1 (s8): looks up the record from 0x08B51F38; returns 1 when the record exists, has byte +0xC set and byte +4 equals a1, else 0.
GT_FUNCTION(0x08B520F8u, func_08B520F8, Word, (Game &game, Ptr<Object_08B51EE8> a0, u32 a1)) {
    const s32 wanted = static_cast<s8>(a1);
    GT_FRAME(0x10u);
    const Ptr<Object_08B520F8_record> record = func_08B51F38(game, a0);
    u32 result = 1u;
    if (record == 0u) {
        result = 0u;
    } else {
        const u32 flag = record->fC;
        s32 value = 0;
        if (flag != 0u) value = record->f4;
        if (value != wanted) result = 0u;
    }
    return result;
}

} // namespace gt::game
