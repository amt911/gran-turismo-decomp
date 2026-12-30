// Functions that share the helpers of this file.
#include "gt/functions/0883.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 find_check_apply(Game &game, u32 self, u32 slot, u32 find) {
    GT_FRAME(0x10u);
    const u32 object = word(game, slot);
    if (object == 0u) {
        low_word_before(game, 0u); return 0u;
    }
    const u32 found = call_address(game, find, {self, slot}).v0;
    if (gt_game_isInstanceOf(game, object, found) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, self, word(game, slot));
    return 1u;
}

} // namespace

GT_FUNCTION(0x088353E0u, mRaceFadeActor_take_if_class, Word, (Game &game, u32 self, u32 slot)) {
    return find_check_apply(game, self, slot, 0x088350ACu);
}

GT_FUNCTION(0x0884D4E4u, mCarDriverParameter_take_if_class, Word, (Game &game, u32 self, u32 slot)) {
    return find_check_apply(game, self, slot, 0x0884D3D0u);
}

GT_FUNCTION(0x089A0BD0u, mScalarInterpolator_take_if_class, Word, (Game &game, u32 self, u32 slot)) {
    return find_check_apply(game, self, slot, 0x089A06D8u);
}

GT_FUNCTION(0x089B4C04u, mProgressFace_take_if_class, Word, (Game &game, u32 self, u32 slot)) {
    return find_check_apply(game, self, slot, 0x089B4800u);
}

GT_FUNCTION(0x089B9548u, mNodeGroup_take_if_class, Word, (Game &game, u32 self, u32 slot)) {
    return find_check_apply(game, self, slot, 0x089B92B0u);
}

GT_FUNCTION(0x089CAC88u, mMBox_take_if_class, Word, (Game &game, u32 self, u32 slot)) {
    return find_check_apply(game, self, slot, 0x089CA6CCu);
}

GT_FUNCTION(0x089D5CDCu, mKeyEvent_take_if_class, Word, (Game &game, u32 self, u32 slot)) {
    return find_check_apply(game, self, slot, 0x089D5B6Cu);
}

GT_FUNCTION(0x089F23A0u, mFrameImageFace_take_if_class, Word, (Game &game, u32 self, u32 slot)) {
    return find_check_apply(game, self, slot, 0x089F1724u);
}

GT_FUNCTION(0x089FF434u, mCompositeActor_take_if_class, Word, (Game &game, u32 self, u32 slot)) {
    return find_check_apply(game, self, slot, 0x089FF134u);
}

GT_FUNCTION(0x08A0D6B8u, mBox_take_if_class, Word, (Game &game, u32 self, u32 slot)) {
    return find_check_apply(game, self, slot, 0x08A0CF8Cu);
}

GT_FUNCTION(0x08A0FC08u, mActor_take_if_class, Word, (Game &game, u32 self, u32 slot)) {
    return find_check_apply(game, self, slot, 0x08A0F048u);
}

GT_FUNCTION(0x08A1D58Cu, mSaveDataUtilPSP_take_if_class, Word, (Game &game, u32 self, u32 slot)) {
    return find_check_apply(game, self, slot, 0x08A1CADCu);
}

GT_FUNCTION(0x08A20B90u, mStreamPlayer_take_if_class, Word, (Game &game, u32 self, u32 slot)) {
    return find_check_apply(game, self, slot, 0x08A20820u);
}

GT_FUNCTION(0x08A2E5F4u, mPDINetwork_take_if_class, Word, (Game &game, u32 self, u32 slot)) {
    return find_check_apply(game, self, slot, 0x08A2DDACu);
}

GT_FUNCTION(0x08A334CCu, mTime_take_if_class, Word, (Game &game, u32 self, u32 slot)) {
    return find_check_apply(game, self, slot, 0x08A330D8u);
}

GT_FUNCTION(0x08A5DE0Cu, hULong_take_if_class, Word, (Game &game, u32 self, u32 slot)) {
    return find_check_apply(game, self, slot, 0x08A5D718u);
}

GT_FUNCTION(0x08A70DB0u, hStreamReader_take_if_class, Word, (Game &game, u32 self, u32 slot)) {
    return find_check_apply(game, self, slot, 0x08A70C50u);
}

GT_FUNCTION(0x08A8AEF0u, hDouble_take_if_class, Word, (Game &game, u32 self, u32 slot)) {
    return find_check_apply(game, self, slot, 0x08A8A800u);
}

GT_FUNCTION(0x08A9855Cu, hArray_take_if_class, Word, (Game &game, u32 self, u32 slot)) {
    return find_check_apply(game, self, slot, 0x08A9833Cu);
}

} // namespace gt::game
