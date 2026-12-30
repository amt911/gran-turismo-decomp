// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// Frame 0x10: object = *source; 0 gives 0. t = finder(holder..a3); check(object, t) == 0 gives 0. Else apply(holder, *source, a2, a3) and the answer is 1.
u32 finder_check_apply(Game &game, u32 holder, u32 source, u32 finder) {
    GT_FRAME(0x10u);
    const u32 object = word(game, source);
    if (object == 0u) {
        low_word_before(game, 0u); return 0u;
    }
    const u32 t = call_address(game, finder, {holder, source}).v0;
    if (gt_game_isInstanceOf(game, object, t) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, holder, word(game, source));
    return 1u;
}

} // namespace

GT_FUNCTION(0x08841934u, mReplayInfo_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return finder_check_apply(game, holder, source, 0x08841774u);
}

GT_FUNCTION(0x08845A0Cu, mGameCondition_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return finder_check_apply(game, holder, source, 0x08845790u);
}

GT_FUNCTION(0x089C2120u, mMoveActor_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return finder_check_apply(game, holder, source, 0x089C16F4u);
}

GT_FUNCTION(0x089D89E8u, mInterpolator_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return finder_check_apply(game, holder, source, 0x089D8380u);
}

GT_FUNCTION(0x089E5A44u, mIconBox_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return finder_check_apply(game, holder, source, 0x089E4D54u);
}

GT_FUNCTION(0x089F6A7Cu, mFadeActor_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return finder_check_apply(game, holder, source, 0x089F60F0u);
}

GT_FUNCTION(0x08A1C1F8u, mUsbPspCommPSP_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return finder_check_apply(game, holder, source, 0x08A1C0BCu);
}

GT_FUNCTION(0x08A221A4u, mSoundContext_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return finder_check_apply(game, holder, source, 0x08A21E34u);
}

GT_FUNCTION(0x08A2A364u, mGameObjectManager_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return finder_check_apply(game, holder, source, 0x08A2A14Cu);
}

GT_FUNCTION(0x08A56ABCu, stRecord_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return finder_check_apply(game, holder, source, 0x08A561A0u);
}

GT_FUNCTION(0x08A5F9C0u, hUInt_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return finder_check_apply(game, holder, source, 0x08A5F380u);
}

GT_FUNCTION(0x08A699A0u, hSymbol_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return finder_check_apply(game, holder, source, 0x08A69590u);
}

GT_FUNCTION(0x08A80A34u, hMethodObject_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return finder_check_apply(game, holder, source, 0x08A803D4u);
}

GT_FUNCTION(0x08A87208u, hFunctionObject_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return finder_check_apply(game, holder, source, 0x08A86D8Cu);
}

GT_FUNCTION(0x08A8A34Cu, hElementVariable_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return finder_check_apply(game, holder, source, 0x08A8A178u);
}

GT_FUNCTION(0x08A9BA28u, hAny_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return finder_check_apply(game, holder, source, 0x08A9B7A4u);
}

} // namespace gt::game
