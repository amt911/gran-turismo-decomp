// Functions that share the helpers of this file.
#include "gt/globals/08CBD.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC0.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// Family 1 (a0 = the output string, a1 = pointer to the input; `type_of` = the function asked for the type first).
u32 convert_string(Game &game, u32 output, u32 input, u32 type_of) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local, 0u);
    u32 done = 1u;  // s3
    const u32 text = word(game, input);
    u32 value = 0u;  // what the output is assigned from, a1 of the assignment
    if (text != 0u) {
        const u32 type = call_address(game, type_of, {output, 0u}).v0;
        const u32 converted = gt_game_isInstanceOf(game, text, type);
        if (converted == 0u) {
            done = 0u;
            Holder_make_empty(game, address_of(local));
            const u32 result = local;
            if (result != 0u) {
                done = 1u;
                gt_core_holder_reset(game, output, result);
            }
            gt_core_holder_destroy(game, &local);
            return done;
        }
        value = word(game, input);
    }
    gt_core_holder_reset(game, output, value);
    return done;
}

// Family 2 (a0 = this): see the file header.
u32 release_member_then_tail(Game &game, u32 self, u32 vtable, u32 offset, u32 tail_target) {
    {
        GT_FRAME(0x10u);
        put(game, self, vtable);
        const u32 member = word(game, self + offset + 4u);
        if (member != 0u) {
            const u32 function = word(game, word(game, member));
            call_pointer(game, function, {member, word(game, self + offset)});
            put(game, self + offset + 4u, 0u);
            put(game, self + offset, 0u);
        }
    }
    return call_address(game, tail_target, {self}).v0;
}

// Family 2 (a0 = this): see the file header.
void release_member_then_tail_void(Game &game, u32 self, u32 vtable, u32 offset, u32 tail_target) {
    {
        GT_FRAME(0x10u);
        put(game, self, vtable);
        const u32 member = word(game, self + offset + 4u);
        if (member != 0u) {
            const u32 function = word(game, word(game, member));
            call_pointer(game, function, {member, word(game, self + offset)});
            put(game, self + offset + 4u, 0u);
            put(game, self + offset, 0u);
        }
    }
    call_address(game, tail_target, {self});
}

} // namespace

GT_FUNCTION(0x0880D7B0u, mPaintingBooth_take_or_empty, Word, (Game &game, u32 output, u32 input)) {
    return convert_string(game, output, input, 0x0880D668u);
}

GT_FUNCTION(0x08818430u, mCalendar_destroy_2, Word, (Game &game, u32 self)) {
    return release_member_then_tail(game, self, methods_of_mCalendar, 0x14u, 0x08A780B0u);
}

GT_FUNCTION(0x0881C2B8u, mCarCollection_destroy_2, Word, (Game &game, u32 self)) {
    return release_member_then_tail(game, self, methods_of_mCarCollection, 0x14u, 0x08A780B0u);
}

GT_FUNCTION(0x0883903Cu, mRaceSpec_destroy_2, Word, (Game &game, u32 self)) {
    return release_member_then_tail(game, self, methods_of_mRaceSpec, 0x14u, 0x08A780B0u);
}

GT_FUNCTION(0x088419A0u, mReplayInfo_destroy_2, Word, (Game &game, u32 self)) {
    return release_member_then_tail(game, self, methods_of_mReplayInfo, 0x14u, 0x08A780B0u);
}

GT_FUNCTION(0x08843AA0u, mRaceBuildParameter_destroy_2, Word, (Game &game, u32 self)) {
    return release_member_then_tail(game, self, methods_of_mRaceBuildParameter, 0x14u, 0x08A780B0u);
}

GT_FUNCTION(0x08844B58u, mGadgetCondition_destroy_2, Word, (Game &game, u32 self)) {
    return release_member_then_tail(game, self, methods_of_mGadgetCondition, 0x14u, 0x08A780B0u);
}

GT_FUNCTION(0x08847A08u, mRaceParameter_destroy_2, Word, (Game &game, u32 self)) {
    return release_member_then_tail(game, self, methods_of_mRaceParameter, 0x14u, 0x08A780B0u);
}

GT_FUNCTION(0x0884DBE4u, mCarDriverParameter_destroy_2, Word, (Game &game, u32 self)) {
    return release_member_then_tail(game, self, methods_of_mCarDriverParameter, 0x14u, 0x08A780B0u);
}

GT_FUNCTION(0x08854D84u, mCarParameter_destroy_2, Word, (Game &game, u32 self)) {
    return release_member_then_tail(game, self, methods_of_mCarParameter, 0x14u, 0x08A780B0u);
}

GT_FUNCTION(0x08858994u, mCarObject_destroy_2, Word, (Game &game, u32 self)) {
    return release_member_then_tail(game, self, methods_of_mCarObject, 0x14u, 0x08A780B0u);
}

// mCalendar_destroy_2 with other constants:
GT_FUNCTION(0x08869C6Cu, Class_08CBF680_destroy_and_free, Void, (Game &game, Ptr<Object_08869C6C> self)) {
    release_member_then_tail_void(game, self, methods_08CBF680, 0x4u, 0x08B64654u);
}

GT_FUNCTION(0x0887E490u, func_0887E490, Word, (Game &game, u32 self)) {
    return release_member_then_tail(game, self, methods_08CC1020, 0x70u, 0x0886A858u);
}

GT_FUNCTION(0x0887E5D0u, func_0887E5D0, Word, (Game &game, u32 self)) {
    return release_member_then_tail(game, self, methods_08CC0FE8, 0x70u, 0x0886A858u);
}

GT_FUNCTION(0x0887E820u, release_member_then_tail_2, Word, (Game &game, u32 self)) {
    return release_member_then_tail(game, self, methods_08CC1090, 0x70u, 0x0886A858u);
}

GT_FUNCTION(0x08976938u, mVScrollbar_take_or_empty, Word, (Game &game, u32 output, u32 input)) {
    return convert_string(game, output, input, 0x089767B8u);
}

GT_FUNCTION(0x089918F4u, mSyncTimer_take_or_empty, Word, (Game &game, Ptr<u32> output, u32 input)) {
    return convert_string(game, output, input, 0x089915FCu);
}

GT_FUNCTION(0x08991CA0u, mSequenceActor_take_or_empty, Word, (Game &game, u32 output, u32 input)) {
    return convert_string(game, output, input, 0x08991AD8u);
}

GT_FUNCTION(0x089A276Cu, mSBox_take_or_empty, Word, (Game &game, u32 output, u32 input)) {
    return convert_string(game, output, input, 0x089A24F0u);
}

GT_FUNCTION(0x089B4AD8u, mProgressFace_take_or_empty, Word, (Game &game, u32 output, u32 input)) {
    return convert_string(game, output, input, 0x089B4800u);
}

GT_FUNCTION(0x089B544Cu, mParallelActor_take_or_empty, Word, (Game &game, u32 output, u32 input)) {
    return convert_string(game, output, input, 0x089B4FD0u);
}

GT_FUNCTION(0x089C593Cu, mUpdateContextPSP_take_or_empty, Word, (Game &game, u32 output, u32 input)) {
    return convert_string(game, output, input, 0x089C413Cu);
}

GT_FUNCTION(0x089CACF4u, mMBox_take_or_empty, Word, (Game &game, u32 output, u32 input)) {
    return convert_string(game, output, input, 0x089CA6CCu);
}

GT_FUNCTION(0x089D4EACu, mLeaveEvent_take_or_empty, Word, (Game &game, u32 output, u32 input)) {
    return convert_string(game, output, input, 0x089D4CDCu);
}

GT_FUNCTION(0x089D5184u, mKeyReleaseEvent_take_or_empty, Word, (Game &game, u32 output, u32 input)) {
    return convert_string(game, output, input, 0x089D5034u);
}

GT_FUNCTION(0x089D8A8Cu, mInterpolator_take_or_empty, Word, (Game &game, u32 output, u32 input)) {
    return convert_string(game, output, input, 0x089D8380u);
}

GT_FUNCTION(0x089ED64Cu, mHBox_take_or_empty, Word, (Game &game, u32 output, u32 input)) {
    return convert_string(game, output, input, 0x089ED4CCu);
}

GT_FUNCTION(0x089FC524u, mFBox_take_or_empty, Word, (Game &game, u32 output, u32 input)) {
    return convert_string(game, output, input, 0x089FB8E0u);
}

GT_FUNCTION(0x089FE18Cu, mEnterEvent_take_or_empty, Word, (Game &game, u32 output, u32 input)) {
    return convert_string(game, output, input, 0x089FDFBCu);
}

GT_FUNCTION(0x089FEFDCu, mCrossingEvent_take_or_empty, Word, (Game &game, u32 output, u32 input)) {
    return convert_string(game, output, input, 0x089FEE38u);
}

GT_FUNCTION(0x08A036E0u, mComponent_take_or_empty, Word, (Game &game, u32 output, u32 input)) {
    return convert_string(game, output, input, 0x08A03568u);
}

GT_FUNCTION(0x08A0C1ECu, mButtonReleaseEvent_take_or_empty, Word, (Game &game, u32 output, u32 input)) {
    return convert_string(game, output, input, 0x08A0C09Cu);
}

GT_FUNCTION(0x08A0C648u, mButtonPressEvent_take_or_empty, Word, (Game &game, u32 output, u32 input)) {
    return convert_string(game, output, input, 0x08A0C4F8u);
}

GT_FUNCTION(0x08A1B5F0u, mVoucher_destroy_2, Word, (Game &game, u32 self)) {
    return release_member_then_tail(game, self, methods_of_mVoucher, 0x14u, 0x08A780B0u);
}

GT_FUNCTION(0x08A1D5F8u, mSaveDataUtilPSP_destroy_2, Word, (Game &game, u32 self)) {
    return release_member_then_tail(game, self, methods_of_mSaveDataUtilPSP, 0x14u, 0x08A780B0u);
}

GT_FUNCTION(0x08A2A238u, mGameObjectManager_take_or_empty, Word, (Game &game, Ptr<u32> output, u32 input)) {
    return convert_string(game, output, input, 0x08A2A14Cu);
}

GT_FUNCTION(0x08A2D4E0u, mPDINetworkUserId_destroy_2, Word, (Game &game, u32 self)) {
    return release_member_then_tail(game, self, methods_of_mPDINetworkUserId, 0x14u, 0x08A780B0u);
}

GT_FUNCTION(0x08A3171Cu, mHttp3_take_or_empty, Word, (Game &game, Ptr<u32> output, u32 input)) {
    return convert_string(game, output, input, 0x08A315FCu);
}

GT_FUNCTION(0x08A31958u, mHttp3_destroy_2, Word, (Game &game, u32 self)) {
    return release_member_then_tail(game, self, methods_of_mHttp3, 0x14u, 0x08A780B0u);
}

GT_FUNCTION(0x08A376D0u, mRecorder_take_or_empty, Word, (Game &game, Ptr<u32> output, u32 input)) {
    return convert_string(game, output, input, 0x08A3762Cu);
}

GT_FUNCTION(0x08A37868u, mRecorder_destroy_2, Word, (Game &game, u32 self)) {
    return release_member_then_tail(game, self, methods_of_mRecorder, 0x14u, 0x08A780B0u);
}

GT_FUNCTION(0x08A43DFCu, mCipher_take_or_empty, Word, (Game &game, Ptr<u32> output, u32 input)) {
    return convert_string(game, output, input, 0x08A43C9Cu);
}

GT_FUNCTION(0x08A51D94u, stULong_take_or_empty, Word, (Game &game, u32 output, u32 input)) {
    return convert_string(game, output, input, 0x08A51C94u);
}

GT_FUNCTION(0x08A5926Cu, stLong_take_or_empty, Word, (Game &game, u32 output, u32 input)) {
    return convert_string(game, output, input, 0x08A5916Cu);
}

GT_FUNCTION(0x08A7AF84u, hModuleVariable_take_or_empty, Word, (Game &game, u32 output, u32 input)) {
    return convert_string(game, output, input, 0x08A7AD98u);
}

GT_FUNCTION(0x08A84644u, hLocalVariable_take_or_empty, Word, (Game &game, u32 output, u32 input)) {
    return convert_string(game, output, input, 0x08A844D0u);
}

GT_FUNCTION(0x08AABBE0u, stUShort_take_or_empty, Word, (Game &game, u32 output, u32 input)) {
    return convert_string(game, output, input, 0x08AABAE0u);
}

GT_FUNCTION(0x08AAC0A8u, stUByte_take_or_empty, Word, (Game &game, u32 output, u32 input)) {
    return convert_string(game, output, input, 0x08AABFA8u);
}

GT_FUNCTION(0x08AAF588u, hVoid_take_or_empty, Word, (Game &game, Ptr<u32> output, u32 input)) {
    return convert_string(game, output, input, 0x08AAF4BCu);
}

GT_FUNCTION(0x08AB4C40u, hNumeric_take_or_empty, Word, (Game &game, Ptr<u32> output, u32 input)) {
    return convert_string(game, output, input, 0x08AB4A50u);
}

} // namespace gt::game
