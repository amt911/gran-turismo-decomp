// Structured rewrites of functions from 0885E6F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0885.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Forwards three byte arguments to 0x08918298 on the member at +0x5CC of the object the holder (argument 0) points to.
GT_FUNCTION(0x0885E6F8u, func_0885E6F8, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 member = word(game, a0) + 0x5CCu;
    func_08918298(game, member, a1 & 0xFFu, a2 & 0xFFu, a3 & 0xFFu);
}

// Passes the flag 1 to the child at +0x3F98 of the held object (argument 0 is the holder), if there is one.
GT_FUNCTION(0x0885E794u, Organizer_enable_sounding_race, Void, (Game &game, u32 a0)) {
    const u32 child = word(game, word(game, a0) + 0x3F98u);
    if (child != 0u) func_08AB8858(game, child, 1u);
}

// Passes the flag 0 to the child at +0x3F98 of the held object (argument 0 is the holder), if there is one.
GT_FUNCTION(0x0885E7B8u, Organizer_disable_sounding_race, Void, (Game &game, u32 a0)) {
    const u32 child = word(game, word(game, a0) + 0x3F98u);
    if (child != 0u) func_08AB8858(game, child, 0u);
}

// Returns the 64-bit value at +0x6C0 of the member at +0x5AC of the held object (argument 0 is the holder).
GT_FUNCTION(0x0885E9D8u, func_0885E9D8, DoubleWord, (Game &game, u32 a0)) {
    const u32 member = word(game, word(game, a0) + 0x5ACu);
    const u32 low = word(game, member + 0x6C0u);
    return pair(low, word(game, member + 0x6C4u));
}

// Sets the halfword entry `index` (argument 1) of the table at +0x3E84 to argument 2, only if the entry is still -1.
GT_FUNCTION(0x0885EA04u, func_0885EA04, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 entry = word(game, a0) + a1 * 2u + 0x3E84u;
    if (s16_at(game, entry) == -1) put16(game, entry, a2);
}

// Calls 0x088DA2F4 on the member at +0x5AC of the held object, with argument 1 and two -1 values.
GT_FUNCTION(0x0885EA48u, func_0885EA48, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0);
    return func_088DA2F4(game, word(game, object + 0x5ACu), 0u, 0xFFFFFFFFu, 0xFFFFFFFFu);
}

// Sets the flag byte at +0x5BD of the member at +0x5AC of the held object (argument 0 is the holder).
GT_FUNCTION(0x0885EBB0u, func_0885EBB0, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0);
    put8(game, word(game, object + 0x5ACu) + 0x5BDu, 1u);
    return object;
}

// Calls 0x0885DFF4 on the held object with arguments 1 and 2 and a fourth argument of 1.
GT_FUNCTION(0x0885EC8Cu, func_0885EC8C, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 object = word(game, a0);
    func_0885DFF4(game, object, a1, a2, 1u);
}

// Passes the byte argument 1 to 0x088D6918 on the member at +0x5AC of the held object, if there is one.
GT_FUNCTION(0x0885F004u, func_0885F004, Void, (Game &game, u32 a0, u32)) {
    const u32 object = word(game, a0);
    const u32 member = word(game, object + 0x5ACu);
    if (member != 0u) func_088D6918(game);
}

// Calls 0x088D6984 on the member at +0x5AC of the held object, if there is one.
GT_FUNCTION(0x0885F028u, func_0885F028, Void, (Game &game, u32 a0)) {
    const u32 object = word(game, a0);
    const u32 member = word(game, object + 0x5ACu);
    if (member != 0u) func_088D6984(game);
}

// Calls 0x088D6994 on the member at +0x5AC of the held object, if there is one.
GT_FUNCTION(0x0885F048u, func_0885F048, Void, (Game &game, u32 a0)) {
    const u32 object = word(game, a0);
    const u32 member = word(game, object + 0x5ACu);
    if (member != 0u) func_088D6994(game);
}

// Calls 0x08B7C830 on the block at +0x45FB of the held object, with argument 1 and a size-like value of 0x10.
GT_FUNCTION(0x0885F0E4u, func_0885F0E4, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 block = word(game, a0) + 0x45FBu;
    return static_cast<u32>(func_08B7C830(game, block, a1, 0x10u));
}

} // namespace gt::game
