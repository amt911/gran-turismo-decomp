// Functions that share the helpers of this file.
#include "gt/types/08BB.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 locate_position(Game &game, u32 begin, u32 end, u32 locate) {
    return call_address(game, locate, {begin, end}).v0;
}

} // namespace

GT_FUNCTION(0x08BB12ACu, remove_words_equal_to, Word, (Game &game, Ptr<Object_08BB0C98_1> begin, Ptr<Object_08BB0C98_1> second, Ptr<Object_08BB0DF4_3> third)) {
    u32 result = 0u;
    u32 position;
    {
        GT_FRAME(0x10u);
        position = (result = locate_position(game, begin, second, 0x08BB1180u));
    }
    if (second != position) return copy_words_except_value(game, address_of(Ptr<Object_08BB0DF4_2>(position)->f0[1u]), second, position, third);
    return result;
}

GT_FUNCTION(0x08BB8A64u, remove_halfwords_equal_to, Word, (Game &game, Ptr<u16> begin, Ptr<u16> second, Ptr<Object_08BB8A38_3> third)) {
    u32 result = 0u;
    u32 position;
    {
        GT_FRAME(0x10u);
        position = (result = locate_position(game, begin, second, 0x08BB890Cu));
    }
    if (second != position) return copy_halfwords_except_value(game, address_of(Ptr<Object_08BB8A38_2>(position)->f2), second, position, third);
    return result;
}

} // namespace gt::game
