// Functions that share the helpers of this file.
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// The shared shape (asm: 0x08974...-0x08974828 pattern, identical in all 30). Arguments are read once at entry.
u32 guarded_pair(Game &game, u32 holder, u32 source, u32 pre) {
    GT_FRAME(0x10u);
    const u32 object = word(game, source);
    if (object == 0u) {
        return 0u;
    } else {
        // pre(holder, source) first; its result is the second argument of 0x08A76F20(object, result).
        const u32 prepared = call_address(game, pre, {holder, source}).v0;
        const u32 ok = gt_game_isInstanceOf(game, object, prepared);
        if (ok == 0u) {
            return 0u;
        } else {
            // The delay slot of this call loads *source (source is still the entry value in the asm).
            gt_core_holder_reset(game, holder, word(game, source));
            return 1u;
        }
    }
}

} // namespace

// 0x089747C0: pre = 0x089742B0.
// 0x08977EE8: pre = 0x08977258.
GT_FUNCTION(0x08977EE8u, mUpdateContext_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return guarded_pair(game, holder, source, 0x08977258u);
}

// 0x0897DA38: pre = 0x0897D6CC.
GT_FUNCTION(0x0897DA38u, mTransform_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return guarded_pair(game, holder, source, 0x0897D6CCu);
}

// 0x0898E058: pre = 0x0898D81C.
GT_FUNCTION(0x0898E058u, mTextBoxFace_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return guarded_pair(game, holder, source, 0x0898D81Cu);
}

// 0x089938BC: pre = 0x08993240.
GT_FUNCTION(0x089938BCu, mScrollbar_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return guarded_pair(game, holder, source, 0x08993240u);
}

// 0x089945F4: pre = 0x08994494.
GT_FUNCTION(0x089945F4u, mScrollable_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return guarded_pair(game, holder, source, 0x08994494u);
}

// 0x08996438: pre = 0x08995C78.
// 0x08999904: pre = 0x08999680.
GT_FUNCTION(0x08999904u, mScrollBox_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return guarded_pair(game, holder, source, 0x08999680u);
}

// 0x0899C3E8: pre = 0x0899C24C.
GT_FUNCTION(0x0899C3E8u, mScriptEvent_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return guarded_pair(game, holder, source, 0x0899C24Cu);
}

// 0x0899DF68: pre = 0x0899D00C.
// 0x089A0BD0: pre = 0x089A06D8.
// 0x089A2898: pre = 0x089A24F0.
GT_FUNCTION(0x089A2898u, mSBox_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return guarded_pair(game, holder, source, 0x089A24F0u);
}

// 0x089A31E0: pre = 0x089A2B5C.
GT_FUNCTION(0x089A31E0u, mRootWindow_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return guarded_pair(game, holder, source, 0x089A2B5Cu);
}

// 0x089A6BB4: pre = 0x089A692C.
GT_FUNCTION(0x089A6BB4u, mRootTransition_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return guarded_pair(game, holder, source, 0x089A692Cu);
}

// 0x089AB66C: pre = 0x089A88F4.
GT_FUNCTION(0x089AB66Cu, mRenderContext_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return guarded_pair(game, holder, source, 0x089A88F4u);
}

// 0x089B4C04: pre = 0x089B4800.
// 0x089B53E0: pre = 0x089B4FD0.
GT_FUNCTION(0x089B53E0u, mParallelActor_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return guarded_pair(game, holder, source, 0x089B4FD0u);
}

// 0x089B608C: pre = 0x089B57F0.
// 0x089B9548: pre = 0x089B92B0.
// 0x089BB290: pre = 0x089BA3E8.
GT_FUNCTION(0x089BB290u, mNode_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return guarded_pair(game, holder, source, 0x089BA3E8u);
}

// 0x089BED34: pre = 0x089BE7FC.
GT_FUNCTION(0x089BED34u, mMovieFace_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return guarded_pair(game, holder, source, 0x089BE7FCu);
}

// 0x089C2120: pre = 0x089C16F4.
// 0x089C58D0: pre = 0x089C413C.
GT_FUNCTION(0x089C58D0u, mUpdateContextPSP_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return guarded_pair(game, holder, source, 0x089C413Cu);
}

// 0x089CAC88: pre = 0x089CA6CC.
// 0x089CD4F4: pre = 0x089CC8D4.
GT_FUNCTION(0x089CD4F4u, mListBox_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return guarded_pair(game, holder, source, 0x089CC8D4u);
}

// 0x089D5CDC: pre = 0x089D5B6C.
// 0x089D89E8: pre = 0x089D8380.
// 0x089DB29C: pre = 0x089DA8BC.
GT_FUNCTION(0x089DB29Cu, mImageShape_take_if_class, Word, (Game &game, u32 holder, u32 source)) {
    return guarded_pair(game, holder, source, 0x089DA8BCu);
}

} // namespace gt::game
