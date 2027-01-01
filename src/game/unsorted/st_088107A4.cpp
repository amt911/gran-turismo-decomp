// Structured rewrites of functions from 088107A4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0881.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088107A4 {

using namespace gt::game::structured;

} // namespace st_088107A4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088107A4;

// Calls 0x08B1B420(word(a0)) and writes its packed result as three words: the signed low halfword at a1, the byte at
// bits 16-23 at a2 and the byte at bits 24-31 at a3. Returns the halfword.
GT_FUNCTION(0x0881799Cu, get_date_parts_from_days, Void, (Game &game, Ptr<Object_0881799C> source, Ptr<Object_0881799C_1> out_half, Ptr<Object_0881799C_2> out_byte1, Ptr<Object_0881799C_3> out_byte2)) {
    GT_FRAME(0x30u);
    const u32 packed = convert_days_to_date(game, source->days);
    put(game, frame.at(0u), packed);
    const u32 half = static_cast<u32>(s16_at(game, frame.at(0u)));
    const u32 byte1 = u8_at(game, frame.at(2u));
    const u32 byte2 = u8_at(game, frame.at(3u));
    out_half->half = half;
    out_byte1->byte1 = byte1;
    out_byte2->byte2 = byte2;
}

} // namespace gt::game
