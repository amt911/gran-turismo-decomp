// Functions that share the helpers of this file.
#include "gt/globals/08CB5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 substring_t1(Game &game, u32 destination, u32 a1, u32 position, u32 count, u32 message) {
    u32 result = 0u;
    u32 kept_s0 = 0u;
    const u32 saved_s0 = kept_s0;
    const u32 data = word(game, a1);
    const u32 length = word(game, data - 12u);
    kept_s0 = destination;
    const bool past = length < position;
    GT_FRAME(0x10u);
    if (past) {
        result = static_cast<u32>(func_08B5AEDC(game, message));
        kept_s0 = saved_s0;
        return result;
    }
    const u32 rest = length - position;
    const u32 cut = (rest < count ? rest : count);
    put(game, destination, (result = func_08C76750(game, data + position, position + (data + cut))));
    kept_s0 = saved_s0;
    return result;
}

} // namespace

GT_FUNCTION(0x08C76978u, func_08C76978, Word, (Game &game, Ptr<u32> destination, Ptr<Object_08C76978_1> a1, u32 position, u32 count, u32)) {
    return substring_t1(game, destination, a1, position, count, text_08CB594C);
}

} // namespace gt::game
