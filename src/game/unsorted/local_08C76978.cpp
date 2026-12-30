// Functions that share the helpers of this file.
#include "gt/globals/08CB5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 substring_t1(Game &game, u32 destination, u32 source, u32 position, u32 count, u32 message) {
    u32 result = 0u;
    u32 held_destination = 0u;
    const u32 previous_held = held_destination;
    const u32 data = word(game, source);
    const u32 length = word(game, data - 12u);
    held_destination = destination;
    const bool past = length < position;
    GT_FRAME(0x10u);
    if (past) {
        result = static_cast<u32>(func_08B5AEDC(game, message));
        held_destination = previous_held;
        return result;
    }
    const u32 rest = length - position;
    const u32 cut = (rest < count ? rest : count);
    put(game, destination, (result = func_08C76750(game, data + position, position + (data + cut))));
    held_destination = previous_held;
    return result;
}

} // namespace

GT_FUNCTION(0x08C76978u, get_substring, Word, (Game &game, Ptr<u32> destination, Ptr<Object_08C76978_1> source, u32 position, u32 count, u32)) {
    return substring_t1(game, destination, source, position, count, text_08CB594C);
}

} // namespace gt::game
