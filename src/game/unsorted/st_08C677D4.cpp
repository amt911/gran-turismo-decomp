// Structured rewrites of functions from 08C677D4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDB.hpp"
#include "gt/types/08C6.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C677D4 {

using namespace gt::game::structured;

} // namespace st_08C677D4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C677D4;

// Calls 0x08C699FC(a0, copy of the pair at a1, copy of the pair at a2, io, t0, t1) and returns its result.
GT_FUNCTION(0x08C6A670u, NumGet_do_get_long, Word, (Game &game, Ptr<Object_08C59B3C> object, Ptr<Object_08C6A670_1> left, Ptr<Object_08C6A670_2> right, Ptr<Object_08C699FC_3> io, u32 value, u32 number_output)) {
    GT_FRAME(0x40u);
    const Saved saved(game, frame, {{31u, 0x38u}, {17u, 0x34u}, {16u, 0x30u}});
    const u32 right_low = right->right_low;
    const u32 left_high = left->left_high;
    const u32 left_low = left->left_low;
    const u32 right_high = right->right_high;
    put(game, frame.at(0x14u), left_high);
    put(game, frame.at(0x10u), left_low);
    put(game, frame.at(0xCu), right_high);
    put(game, frame.at(0x8u), right_low);
      // v0, v1 as the callee finds them
    return static_cast<u32>(extract_long(game, object, frame.at(0x10u), frame.at(0x8u), io, value, number_output));
}

} // namespace gt::game

