// Structured rewrites of functions from 08A4DD6C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08A4.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Reads three decimal digits from the string whose pointer is at *cursor_slot, advancing *cursor_slot after each byte
// (a non-digit adds 0) and returns the accumulated value masked to 16 bits; v1 is 2.
GT_FUNCTION(0x08A4E01Cu, func_08A4E01C, DoubleWord, (Game &game, Ptr<Object_08A4DFB4>, Ptr<Object_08A4E01C_1> cursor_slot)) {
    Frame frame(game, 0x10u);
    Ptr<u8> cursor = cursor_slot->f0;
    u32 value = 0u;
    for (unsigned i = 0u; i < 3u; ++i) {
        const u32 digit = *cursor - 0x30u;
        value = value * 10u + (digit < 10u ? digit : 0u);
        ++cursor;
        cursor_slot->f0 = cursor;
    }
    value &= 0xFFFFu;
    return pair(value, 2u);
}

} // namespace gt::game
