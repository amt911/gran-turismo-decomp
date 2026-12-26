// Functions that share the helpers of this file.
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void copy_vector(Runtime &rt, u32 destination, u32 source) {
    for (u32 offset = 0u; offset < 12u; offset += 4u) put(rt, destination + offset, word(rt, source + offset));
}

} // namespace

GT_FUNCTION(0x08B4AEC4u, func_08B4AEC4, Void, (Game &game, u32 out, u32 first, u32 second, float t)) {
    Frame frame(game, 0x50u);
    copy_vector(game, frame.at(0xCu), first);
    func_08B4A5E8(game, frame.at(0xCu), 1.0f - t);
    copy_vector(game, frame.at(0u), second);
    func_08B4A5E8(game, frame.at(0u), t);
    copy_vector(game, frame.at(0x18u), frame.at(0xCu));
    func_08B4AA34(game, frame.at(0x18u), frame.at(0x18u), frame.at(0u));
    copy_vector(game, out, frame.at(0x18u));
}

} // namespace gt::game
