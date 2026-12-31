// Functions that share the helpers of this file.
#include "gt/globals/08C98.hpp"
#include "gt/globals/08CA2.hpp"
#include "gt/globals/08CA4.hpp"
#include "gt/globals/08CA5.hpp"
#include "gt/globals/08CA6.hpp"
#include "gt/globals/08CA7.hpp"
#include "gt/globals/08CA8.hpp"
#include "gt/globals/08CA9.hpp"
#include "gt/globals/08CAB.hpp"
#include "gt/globals/08CAC.hpp"
#include "gt/globals/08CAF.hpp"
#include "gt/globals/08CB1.hpp"
#include "gt/globals/08CB3.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Reloads the object member at +0x38 of `self`: builds the member's name as a string and hands it to the virtual method +0x108,
// drops the string, takes the new object from `getter` (weak reference), releases the old one and registers `callback`.
u32 named_member_refresh(Game &game, u32 self, u32 name, u32 (*getter)(Game &), u32 callback) {
    GT_FRAME(0x20u);
    const u32 string = frame.at(4u);
    const u32 method = word(game, word(game, self) + 0x108u);
    String_from_text(game, string, name, frame.at(1u));
    call_address(game, method, {self, string});
    const u32 chars = word(game, string);
    const u32 rep = chars - 12u;
    if (rep != &g_empty_string_sentinel) {  // not the shared empty string
        const u32 old_count = exchange_and_add(game, chars - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(old_count) <= 0) String_free_block(game, rep);
    }
    const u32 object = getter(game);
    if (object != 0u) gt_core_object_retain_weak(game, object);
    const u32 old_object = word(game, self + 0x38u);
    if (old_object != 0u) gt_core_object_release_weak(game, old_object);
    put(game, self + 0x38u, object);
    return register_method_by_symbol(game, self, &g_method_symbol, callback);
}

} // namespace

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x0880A924u, mRenderControlFace_register_members, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, text_08C982DC, mWidget_the_class, 0x0880A864u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x0880DA5Cu, mPaintingBooth_register_members, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, text_08C98650, mWidget_the_class, 0x0880D99Cu);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x08976BE4u, mVScrollbar_register_members, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, text_08CA2EBC, mScrollbar_the_class, 0x08976B24u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x08977108u, mVBox_register_members, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, text_08CA2F28, mDBox_the_class, 0x08977048u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x089921F0u, mSequenceActor_register_members, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, text_08CA4030, mCompositeActor_the_class, 0x08992130u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x08992E7Cu, mScrolledWindow_register_members, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, text_08CA40A8, mBox_the_class, 0x08993068u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x089A2A64u, mSBox_register_members, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, text_08CA4BD4, mBox_the_class, 0x089A29A4u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x089B56F8u, mParallelActor_register_members, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, text_08CA58AC, mCompositeActor_the_class, 0x089B5638u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x089CAEA0u, mMBox_register_members, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, text_08CA674C, mBox_the_class, 0x089CBB98u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x089D52D0u, mKeyReleaseEvent_register_members, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, text_08CA6D34, mKeyEvent_the_class, 0x089D53BCu);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x089ED3D4u, mHScrollbar_register_members, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, text_08CA7D54, mScrollbar_the_class, 0x089ED314u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x089ED8F8u, mHBox_register_members, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, text_08CA7DC0, mDBox_the_class, 0x089ED838u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x089FC7D0u, mFBox_register_members, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, text_08CA870C, mBox_the_class, 0x089FC710u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x08A0398Cu, mComponent_register_members, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, text_08CA8CF8, mComposite_the_class, 0x08A038CCu);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x08A0C338u, mButtonReleaseEvent_register_members, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, text_08CA9358, mButtonEvent_the_class, 0x08A0C424u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x08A0C794u, mButtonPressEvent_register_members, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, text_08CA93D8, mButtonEvent_the_class, 0x08A0C880u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x08A2A50Cu, mGameObjectManager_register_members, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, text_08CABC1C, hObject_the_class, 0x08A2A470u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x08A31FD8u, mNetworkPlatform_register_members, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, text_08CACB40, hObject_the_class, 0x08A32224u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x08A51FD0u, stULong_register_members, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, text_08CAF428, stType_the_class, 0x08A520BCu);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x08A52494u, stUInt_register_members, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, text_08CAF4A0, stType_the_class, 0x08A52580u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x08A55BB8u, stShort_register_members, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, text_08CAF740, stType_the_class, 0x08A55CA4u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x08A594A8u, stLong_register_members, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, text_08CAF980, stType_the_class, 0x08A59594u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x08A5996Cu, stInt_register_members, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, text_08CAF9F8, stType_the_class, 0x08A59A58u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x08A59E34u, stFloat_register_members, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, text_08CAFA70, stType_the_class, 0x08A59F20u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x08A5A2FCu, stByte_register_members, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, text_08CAFAE8, stType_the_class, 0x08A5A3E8u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x08A8E554u, hCompiler_register_members, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, text_08CB1D84, hObject_the_class, 0x08A8C6E4u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x08AABE14u, stUShort_register_members, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, text_08CB322C, stType_the_class, 0x08AABF00u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x08AAC2DCu, stUByte_register_members, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, text_08CB32A8, stType_the_class, 0x08AAC3C8u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x08AAC7A8u, stBool_register_members, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, text_08CB3320, stType_the_class, 0x08AAC894u);
}

} // namespace gt::game
