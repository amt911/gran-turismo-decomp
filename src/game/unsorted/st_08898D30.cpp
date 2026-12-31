// Structured rewrites of functions from 08898D30 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0889.hpp"
#include "gt/functions/0889.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08898D30 {

using namespace gt::game::structured;

} // namespace st_08898D30
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08898D30;

// Calls the object at holder->+0xB04's virtual slot 0x64 with (holder, table) and writes its float result to *out.
GT_FUNCTION(0x08899E50u, get_holder_float_c, Void, (Game &game, Ptr<float> out, Ptr<Object_08899E50_1> object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08899E50_holder> holder = object->holder;
    const Ptr<Object_08899E50_table> table = holder->table;
    const float result = call_pointer(game, table->get_float_method, {holder, table}).f0;
    *out = result;
}

} // namespace gt::game

