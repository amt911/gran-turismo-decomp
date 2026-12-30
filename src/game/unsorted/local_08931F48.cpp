// Functions that share the helpers of this file.
#include "gt/globals/08CC6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0893.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// 0x08931F48 / 0x08931F9C: vtable 0x08CC67A8, 0x0893168C(this, a1, a2, a3), then 0x08931D70(this, a1, a2, a3) with a1
// as the first callee left it (the original never reloads a1) and v0 = the first call's result.
u32 initialise_three_arguments(Game &game, u32 self, u32 first, u32 second, u32 third) {
    {
        GT_FRAME(0x10u);
        put(game, self, methods_08CC67A8);
        func_0893168C(game, self);
    }
    return update_pair_state_for_key(game, self, first, second, third);
}

} // namespace

GT_FUNCTION(0x08931F48u, initialize_with_three_arguments, Word, (Game &game, Ptr<Object_08838DA8> self, u32 first, u32 second, u32 third)) {
    return initialise_three_arguments(game, self, first, second, third);
}

GT_FUNCTION(0x08931F9Cu, initialize_from_three_values, Word, (Game &game, Ptr<Object_08838DA8> self, u32 first, u32 second, u32 third)) {
    return initialise_three_arguments(game, self, first, second, third);
}

} // namespace gt::game
