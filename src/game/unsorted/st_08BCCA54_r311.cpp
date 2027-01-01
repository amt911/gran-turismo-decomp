// Structured rewrites of functions from 08BCCA54 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08BE.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BCCA54_r311 {

using namespace gt::game::structured;

} // namespace st_08BCCA54_r311
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BCCA54_r311;

// Calls 0x0896A35C with the second argument, zeros, self as its fourth and self+4 as its fifth argument, then returns self.
GT_FUNCTION(0x08BE93ECu, mWidget_get_window_size, Word, (Game &game, Ptr<Object_08BE93EC> self, u32 value)) {
    {
        GT_FRAME(0x10u);
        get_rectangle_by_mode(game, value, 0u, 0u, address_of(self->f0), address_of(self->height));
    }
    return self;
}

} // namespace gt::game
