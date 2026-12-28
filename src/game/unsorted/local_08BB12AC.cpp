// Functions that share the helpers of this file.
#include "gt/types/08BB.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 locate_position(Game &game, u32 a0, u32 a1, u32 locate) {
    return call_address(game, locate, {a0, a1}).v0;
}

} // namespace

GT_FUNCTION(0x08BB12ACu, func_08BB12AC, Word, (Game &game, Ptr<Object_08BB0C98_1> a0, Ptr<Object_08BB0C98_1> second, Ptr<Object_08BB0DF4_3> third)) {
    u32 result = 0u;
    u32 position;
    {
        Frame frame(game, 0x10u);
        position = (result = locate_position(game, a0, second, 0x08BB1180u));
    }
    if (second != position) return func_08BB0DF4(game, address_of(Ptr<Object_08BB0DF4_2>(position)->f0[1u]), second, position, third);
    return result;
}

GT_FUNCTION(0x08BB8A64u, func_08BB8A64, Word, (Game &game, Ptr<u16> a0, Ptr<u16> second, Ptr<Object_08BB8A38_3> third)) {
    u32 result = 0u;
    u32 position;
    {
        Frame frame(game, 0x10u);
        position = (result = locate_position(game, a0, second, 0x08BB890Cu));
    }
    if (second != position) return func_08BB8A38(game, address_of(Ptr<Object_08BB8A38_2>(position)->f2), second, position, third);
    return result;
}

} // namespace gt::game
