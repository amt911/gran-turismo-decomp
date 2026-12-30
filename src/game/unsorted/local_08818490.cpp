// Functions that share the helpers of this file.
#include "gt/globals/08CBD.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// release_and_destroy(this, ...) with the member's vtable and base destructor: *this = vtable; when the holder at
// this + 0x14 has an object (+4), its first virtual runs with (object, this->+0x14), then the object and
// +0x14 are cleared; then the base destructor (tail call).
u32 release_and_destroy(Game &game, u32 self, u32 vtable, u32 destroy) {
    const u32 holder = self + 0x14u;
    put(game, self, vtable);
    const u32 object = word(game, holder + 4u);
    if (object != 0u) {
        GT_FRAME(0x10u);
        const u32 table = word(game, object);
        call_pointer(game, word(game, table), {object, word(game, self + 0x14u)});
        put(game, holder + 4u, 0u);
        put(game, self + 0x14u, 0u);
    }
    return call_address(game, destroy, {self}).v0;
}

} // namespace

GT_FUNCTION(0x08818490u, mCalendar_destroy, Word, (Game &game, Ptr<mCalendar> self)) {
    return release_and_destroy(game, self, methods_of_mCalendar, 0x08A780B0u);
}

GT_FUNCTION(0x0881C318u, mCarCollection_destroy, Word, (Game &game, u32 self)) {
    return release_and_destroy(game, self, methods_of_mCarCollection, 0x08A780B0u);
}

GT_FUNCTION(0x0883909Cu, mRaceSpec_destroy, Word, (Game &game, Ptr<mRaceSpec> self)) {
    return release_and_destroy(game, self, methods_of_mRaceSpec, 0x08A780B0u);
}

GT_FUNCTION(0x08841A00u, mReplayInfo_destroy, Word, (Game &game, Ptr<mReplayInfo> self)) {
    return release_and_destroy(game, self, methods_of_mReplayInfo, 0x08A780B0u);
}

GT_FUNCTION(0x08843B00u, mRaceBuildParameter_destroy, Word, (Game &game, Ptr<mRaceBuildParameter> self)) {
    return release_and_destroy(game, self, methods_of_mRaceBuildParameter, 0x08A780B0u);
}

GT_FUNCTION(0x08844BB8u, mGadgetCondition_destroy, Word, (Game &game, Ptr<mGadgetCondition> self)) {
    return release_and_destroy(game, self, methods_of_mGadgetCondition, 0x08A780B0u);
}

GT_FUNCTION(0x08845AD8u, mGameCondition_destroy, Word, (Game &game, Ptr<mGameCondition> self)) {
    return release_and_destroy(game, self, methods_of_mGameCondition, 0x08A780B0u);
}

GT_FUNCTION(0x08847A68u, mRaceParameter_destroy, Word, (Game &game, Ptr<mRaceParameter> self)) {
    return release_and_destroy(game, self, methods_of_mRaceParameter, 0x08A780B0u);
}

GT_FUNCTION(0x0884DC44u, mCarDriverParameter_destroy, Word, (Game &game, Ptr<mCarDriverParameter> self)) {
    return release_and_destroy(game, self, methods_of_mCarDriverParameter, 0x08A780B0u);
}

GT_FUNCTION(0x08854DE4u, mCarParameter_destroy, Word, (Game &game, Ptr<Object_0881B068> self)) {
    return release_and_destroy(game, self, methods_of_mCarParameter, 0x08A780B0u);
}

GT_FUNCTION(0x088589F4u, mCarObject_destroy, Word, (Game &game, Ptr<mCarObject> self)) {
    return release_and_destroy(game, self, methods_of_mCarObject, 0x08A780B0u);
}

GT_FUNCTION(0x08A1B650u, mVoucher_destroy, Word, (Game &game, Ptr<mVoucher> self)) {
    return release_and_destroy(game, self, methods_of_mVoucher, 0x08A780B0u);
}

GT_FUNCTION(0x08A1C4FCu, mUsbPspCommPSP_destroy, Word, (Game &game, Ptr<mUsbPspCommPSP> self)) {
    return release_and_destroy(game, self, methods_of_mUsbPspCommPSP, 0x08A780B0u);
}

GT_FUNCTION(0x08A1D658u, mSaveDataUtilPSP_destroy, Word, (Game &game, Ptr<mSaveDataUtilPSP> self)) {
    return release_and_destroy(game, self, methods_of_mSaveDataUtilPSP, 0x08A780B0u);
}

GT_FUNCTION(0x08A2D540u, mPDINetworkUserId_destroy, Word, (Game &game, Ptr<mPDINetworkUserId> self)) {
    return release_and_destroy(game, self, methods_of_mPDINetworkUserId, 0x08A780B0u);
}

GT_FUNCTION(0x08A319B8u, mHttp3_destroy, Word, (Game &game, Ptr<mHttp3> self)) {
    return release_and_destroy(game, self, methods_of_mHttp3, 0x08A780B0u);
}

GT_FUNCTION(0x08A378C8u, mRecorder_destroy, Word, (Game &game, Ptr<mRecorder> self)) {
    return release_and_destroy(game, self, methods_of_mRecorder, 0x08A780B0u);
}

} // namespace gt::game
