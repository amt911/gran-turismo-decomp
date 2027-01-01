// Structured rewrites of functions from 0880BD18 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBA.hpp"
#include "gt/types/0880.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0896.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0880BD18 {

using namespace gt::game::structured;

} // namespace st_0880BD18
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0880BD18;

// Constructor of the object at `self`: runs the base constructor 0x0896BDF8, then stores the vtables 0x08CBA148 and
// 0x08CBA380 and clears the words at +0xE8 and +0xEC.
GT_FUNCTION(0x0880BD18u, mSceneFace_construct_2, Word, (Game &game, Ptr<mSceneFace> self)) {
    GT_FRAME(0x10u);
    mWidget_construct_2(game, pointer_cast<mWidget>(self));
    self->method_table = methods_of_mSceneFace;
    self->secondary_method_table = methods_08CBA380;
    self->fE8.held_value = 0u;
    self->fE8.locked_member = 0u;
    return methods_of_mSceneFace;
}

} // namespace gt::game
