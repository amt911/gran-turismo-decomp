// Structured rewrites of functions from 08C66DAC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B6.hpp"
#include "gt/types/08C6.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C66DAC {

using namespace gt::game::structured;

namespace {

} // namespace

} // namespace st_08C66DAC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C66DAC;

// Formats the value in t0 with the format word's bits 0x5A/0x405A forced to 0x208 (base 8 and its flags) through
// 0x08C67404 on the pair {word a1, byte a1+4}, then restores the format word. Returns 0x08C67404's result and the
// word at frame+4, whose low byte is the byte.
GT_FUNCTION(0x08C676F0u, NumPut_do_put_pointer, DoubleWord, (Game &game, Ptr<Object_08C59E90> value_slot, Ptr<Object_08C676F0_1> source, Ptr<Object_08B659B4> format, u32 fill_character, u32 value)) {
    const u32 fill = static_cast<u32>(static_cast<s8>(fill_character));
    GT_FRAME(0x50u);
    const u32 old = format->flags;
    const u32 first = source->f0;
    const u32 extra = source->extra;
    format->flags = (old & 0xFFFFBFA5u) | 0x208u;
    put(game, frame.at(0x10u), first);
    put8(game, frame.at(0x14u), extra);
    const u64 both = put_formatted_unsigned_integer(game, value_slot, frame.at(0x10u), format, fill, value);
    const u32 result = static_cast<u32>(both);
    const u32 at_end = static_cast<u32>(both >> 32);
    put(game, frame.at(0x24u), at_end);
    put8(game, frame.at(4u), u8_at(game, frame.at(0x24u)));
    format->flags = old;
    return pair(result, word(game, frame.at(4u)));
}

} // namespace gt::game

