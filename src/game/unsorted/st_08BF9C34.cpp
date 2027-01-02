// Structured rewrites of functions from 08BF9C34 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D74.hpp"
#include "gt/types/08BF.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BF9C34 {

using namespace gt::game::structured;

} // namespace st_08BF9C34
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BF9C34;

// Tail-calls virtual slot +0x38 of the object at a0.
GT_FUNCTION(0x08BFD3F0u, func_08BFD3F0, Word, (Game &game, Ptr<Object_08BFD3F0> object)) {
    const Ptr<Object_08BFD3F0_table> table = object->method_table;
    const u32 target = table->target;
    low_word_before(game, table);
    return call_address(game, target, {object}).v0;
}

} // namespace gt::game
