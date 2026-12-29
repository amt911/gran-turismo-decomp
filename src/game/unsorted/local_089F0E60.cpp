// Functions that share the helpers of this file.
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 test_then_act(Game &game, u32 holder, u32 source, u32 inner) {
    GT_FRAME(0x10u);
    const u32 object = word(game, source);
    if (object == 0u) {
        low_word_before(game, 0u);
        return 0u;
    }
    const u32 x = call_address(game, inner, {holder, source}).v0;
    if (gt_game_isInstanceOf(game, object, x) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, holder, word(game, source));
    return 1u;
}

} // namespace

GT_FUNCTION(0x089F0E60u, func_089F0E60, Word, (Game &game, u32 holder, u32 source)) {
    return test_then_act(game, holder, source, 0x089F0C2Cu);
}

GT_FUNCTION(0x089F7D44u, func_089F7D44, Word, (Game &game, u32 holder, u32 source)) {
    return test_then_act(game, holder, source, 0x089F789Cu);
}

GT_FUNCTION(0x08A01220u, func_08A01220, Word, (Game &game, u32 holder, u32 source)) {
    return test_then_act(game, holder, source, 0x08A003C0u);
}

GT_FUNCTION(0x08A03C14u, func_08A03C14, Word, (Game &game, u32 holder, u32 source)) {
    return test_then_act(game, holder, source, 0x08A03A84u);
}

GT_FUNCTION(0x08A0BD6Cu, func_08A0BD6C, Word, (Game &game, u32 holder, u32 source)) {
    return test_then_act(game, holder, source, 0x08A0B9F4u);
}

GT_FUNCTION(0x08A144F8u, func_08A144F8, Word, (Game &game, u32 holder, u32 source)) {
    return test_then_act(game, holder, source, 0x08A141E8u);
}

GT_FUNCTION(0x08A216E0u, func_08A216E0, Word, (Game &game, u32 holder, u32 source)) {
    return test_then_act(game, holder, source, 0x08A214D4u);
}

GT_FUNCTION(0x08A23D0Cu, func_08A23D0C, Word, (Game &game, u32 holder, u32 source)) {
    return test_then_act(game, holder, source, 0x08A2397Cu);
}

GT_FUNCTION(0x08A2D1C0u, func_08A2D1C0, Word, (Game &game, u32 holder, u32 source)) {
    return test_then_act(game, holder, source, 0x08A2D114u);
}

GT_FUNCTION(0x08A35374u, func_08A35374, Word, (Game &game, u32 holder, u32 source)) {
    return test_then_act(game, holder, source, 0x08A34D40u);
}

GT_FUNCTION(0x08A36F04u, func_08A36F04, Word, (Game &game, u32 holder, u32 source)) {
    return test_then_act(game, holder, source, 0x08A36D38u);
}

GT_FUNCTION(0x08A377FCu, func_08A377FC, Word, (Game &game, u32 holder, u32 source)) {
    return test_then_act(game, holder, source, 0x08A3762Cu);
}

GT_FUNCTION(0x08A37F20u, func_08A37F20, Word, (Game &game, u32 holder, u32 source)) {
    return test_then_act(game, holder, source, 0x08A37D18u);
}

} // namespace gt::game
