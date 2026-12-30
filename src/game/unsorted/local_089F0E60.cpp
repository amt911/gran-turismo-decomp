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

GT_FUNCTION(0x089F0E60u, mFunctionEvent_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return test_then_act(game, holder, source, 0x089F0C2Cu);
}

GT_FUNCTION(0x089F7D44u, mFaceColorInterpolator_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return test_then_act(game, holder, source, 0x089F789Cu);
}

GT_FUNCTION(0x08A01220u, mComposite_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return test_then_act(game, holder, source, 0x08A003C0u);
}

GT_FUNCTION(0x08A03C14u, mColorObject_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return test_then_act(game, holder, source, 0x08A03A84u);
}

GT_FUNCTION(0x08A0BD6Cu, mCancelEvent_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return test_then_act(game, holder, source, 0x08A0B9F4u);
}

GT_FUNCTION(0x08A144F8u, mMenuGameObjectManager_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return test_then_act(game, holder, source, 0x08A141E8u);
}

GT_FUNCTION(0x08A216E0u, mSoundEffect_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return test_then_act(game, holder, source, 0x08A214D4u);
}

GT_FUNCTION(0x08A23D0Cu, mEngineSound_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return test_then_act(game, holder, source, 0x08A2397Cu);
}

GT_FUNCTION(0x08A2D1C0u, mPDINetworkUserId_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return test_then_act(game, holder, source, 0x08A2D114u);
}

GT_FUNCTION(0x08A35374u, mSound_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return test_then_act(game, holder, source, 0x08A34D40u);
}

GT_FUNCTION(0x08A36F04u, mRText_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return test_then_act(game, holder, source, 0x08A36D38u);
}

GT_FUNCTION(0x08A377FCu, mRecorder_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return test_then_act(game, holder, source, 0x08A3762Cu);
}

GT_FUNCTION(0x08A37F20u, mRandom_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return test_then_act(game, holder, source, 0x08A37D18u);
}

} // namespace gt::game
