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

// Looks up the record from 0x08B51F38; returns 1 when the record exists and its byte +4 (taken as 0 while byte +0xC is clear) equals
// the signed byte `wanted_byte`, else 0.
GT_FUNCTION(0x08B520F8u, read_and_match_character, Word, (Game &game, Ptr<Object_08B51EE8> object, u32 wanted_byte)) {
    const s32 wanted = static_cast<s8>(wanted_byte);
    GT_FRAME(0x10u);
    const Ptr<Object_08B520F8_record> record = read_next_or_mark_end(game, object);
    u32 result = 1u;
    if (record == 0u) {
        result = 0u;
    } else {
        const u32 flag = record->fC;
        s32 current = 0;
        if (flag != 0u) current = record->current_character;
        if (current != wanted) result = 0u;
    }
    return result;
}

} // namespace gt::game
