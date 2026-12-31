// Functions from 08B88000 on, in address order.
#include "gt/globals/08C87.hpp"
#include "gt/globals/08C98.hpp"
#include "gt/globals/08C99.hpp"
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CBA.hpp"
#include "gt/globals/08CBB.hpp"
#include "gt/globals/08CBC.hpp"
#include "gt/globals/08CBD.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/0882.hpp"
#include "gt/types/0883.hpp"
#include "gt/types/0884.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/08A2.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08B88008u, mRenderControlFace_object_size, Word, (Game &)) {
    return 240u;
}

GT_FUNCTION(0x08B88010u, mRenderControlFace_get_class, Word, (Game &game, Ptr<mRenderControlFace> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mRenderControlFace_the_class(game);
    return value;
}

GT_FUNCTION(0x08B8802Cu, mSceneFace_empty_text, Word, (Game &)) {
    return data_empty_text_4;
}

GT_FUNCTION(0x08B88038u, mSceneFace_object_size, Word, (Game &)) {
    return 240u;
}

GT_FUNCTION(0x08B88040u, mSceneFace_get_class, Word, (Game &game, Ptr<mSceneFace> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mSceneFace_the_class(game);
    return value;
}

GT_FUNCTION(0x08B8805Cu, mSpectatorDisplayFace_empty_text, Word, (Game &)) {
    return data_empty_text_4;
}

GT_FUNCTION(0x08B88068u, mSpectatorDisplayFace_object_size, Word, (Game &)) {
    return 240u;
}

GT_FUNCTION(0x08B88070u, mSpectatorDisplayFace_get_class, Word, (Game &game, Ptr<mSpectatorDisplayFace> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mSpectatorDisplayFace_the_class(game);
    return value;
}

GT_FUNCTION(0x08B8808Cu, mFunctionEvent_empty_text, Word, (Game &)) {
    return data_empty_text_5;
}

GT_FUNCTION(0x08B88098u, mFunctionEvent_object_size, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08B880A0u, mFunctionEvent_get_class, Word, (Game &game, Ptr<mFunctionEvent> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mFunctionEvent_the_class(game);
    return value;
}

GT_FUNCTION(0x08B880BCu, mWatcher_empty_text, Word, (Game &)) {
    return data_empty_text_5;
}

GT_FUNCTION(0x08B880C8u, mWatcher_object_size, Word, (Game &)) {
    return 40u;
}

GT_FUNCTION(0x08B880D0u, mWatcher_get_class, Word, (Game &game, Ptr<mWatcher> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mWatcher_the_class(game);
    return value;
}

GT_FUNCTION(0x08B880ECu, mBox_empty_text, Word, (Game &)) {
    return data_empty_text_5;
}

GT_FUNCTION(0x08B880F8u, mBox_object_size, Word, (Game &)) {
    return 288u;
}

GT_FUNCTION(0x08B88100u, func_08B88100, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B88108u, mBox_get_class, Word, (Game &game, Ptr<mBox> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mBox_the_class(game);
    return value;
}

GT_FUNCTION(0x08B88124u, mSBox_empty_text, Word, (Game &)) {
    return data_empty_text_5;
}

GT_FUNCTION(0x08B88130u, mSBox_object_size, Word, (Game &)) {
    return 288u;
}

GT_FUNCTION(0x08B88138u, mSBox_get_class, Word, (Game &game, Ptr<mSBox> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mSBox_the_class(game);
    return value;
}

GT_FUNCTION(0x08B88154u, mRootWindow_empty_text, Word, (Game &)) {
    return data_empty_text_5;
}

GT_FUNCTION(0x08B88160u, mRootWindow_object_size, Word, (Game &)) {
    return 400u;
}

GT_FUNCTION(0x08B88168u, func_08B88168, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B88170u, mRootWindow_get_class, Word, (Game &game, Ptr<Object_08968668> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mRootWindow_the_class(game);
    return value;
}

GT_FUNCTION(0x08B8818Cu, mRootTransition_empty_text, Word, (Game &)) {
    return data_empty_text_5;
}

GT_FUNCTION(0x08B88198u, mRootTransition_object_size, Word, (Game &)) {
    return 60u;
}

GT_FUNCTION(0x08B881A0u, mRootTransition_get_class, Word, (Game &game, Ptr<mRootTransition> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mRootTransition_the_class(game);
    return value;
}

GT_FUNCTION(0x08B881BCu, mComponent_empty_text, Word, (Game &)) {
    return data_empty_text_5;
}

GT_FUNCTION(0x08B881C8u, mComponent_object_size, Word, (Game &)) {
    return 288u;
}

GT_FUNCTION(0x08B881D0u, mComponent_get_class, Word, (Game &game, Ptr<mComponent> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mComponent_the_class(game);
    return value;
}

GT_FUNCTION(0x08B881ECu, mProject_empty_text, Word, (Game &)) {
    return data_empty_text_5;
}

GT_FUNCTION(0x08B881F8u, mProject_object_size, Word, (Game &)) {
    return 304u;
}

GT_FUNCTION(0x08B88200u, func_08B88200, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B88208u, mProject_get_class, Word, (Game &game, Ptr<Object_089B3448> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mProject_the_class(game);
    return value;
}

GT_FUNCTION(0x08B88224u, mRenderContext_empty_text, Word, (Game &)) {
    return data_empty_text_5;
}

GT_FUNCTION(0x08B88230u, mRenderContext_object_size, Word, (Game &)) {
    return 384u;
}

GT_FUNCTION(0x08B88238u, func_08B88238, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B88240u, mRenderContext_get_class, Word, (Game &game, Ptr<Object_089A8CA8> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mRenderContext_the_class(game);
    return value;
}

GT_FUNCTION(0x08B8825Cu, mUpdateContext_empty_text, Word, (Game &)) {
    return data_empty_text_5;
}

GT_FUNCTION(0x08B88268u, mUpdateContext_object_size, Word, (Game &)) {
    return 528u;
}

GT_FUNCTION(0x08B88270u, func_08B88270, Void, (Game &)) {
}

GT_FUNCTION(0x08B88278u, mUpdateContext_get_class, Word, (Game &game, Ptr<mUpdateContext> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mUpdateContext_the_class(game);
    return value;
}

GT_FUNCTION(0x08B88294u, mManager_empty_text, Word, (Game &)) {
    return data_empty_text_5;
}

GT_FUNCTION(0x08B882A0u, mManager_object_size, Word, (Game &)) {
    return 128u;
}

GT_FUNCTION(0x08B882A8u, func_08B882A8, Void, (Game &)) {
}

GT_FUNCTION(0x08B882B0u, mManager_get_class, Word, (Game &game, Ptr<mManager> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mManager_the_class(game);
    return value;
}

GT_FUNCTION(0x08B882CCu, mMusic_empty_text, Word, (Game &)) {
    return data_empty_text_5;
}

GT_FUNCTION(0x08B882D8u, mMusic_object_size, Word, (Game &)) {
    return 56u;
}

GT_FUNCTION(0x08B882E0u, mMusic_get_class, Word, (Game &game, Ptr<mMusic> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mMusic_the_class(game);
    return value;
}

// mRootTransition_destroy_and_free(object): a deleting destructor. The vtable D_08CBAF98 goes into object[0]; the members at +0x34, +0x30, +0x2C, +0x28, +0x24, +0x20 and +0x14 are destroyed by gt_core_holder_destroy,
// SlotObject_destroy(object) follows and the tail call is free_memory(object, 0x3C, 4) (the free).
GT_FUNCTION(0x08B882FCu, mRootTransition_destroy_and_free, Void, (Game &game, Ptr<mRootTransition> object)) {
    {
        GT_FRAME(0x10u);
        object->method_table = methods_of_mRootTransition;
        for (const u32 offset : {0x34u, 0x30u, 0x2Cu, 0x28u, 0x24u, 0x20u, 0x14u}) (void)gt_core_holder_destroy(game, object + offset);
        SlotObject_destroy(game, pointer_cast<Object_0881C378>(object));
    }
    free_memory(game, object);
}

GT_FUNCTION(0x08B883DCu, mGameObjectManager_empty_text, Word, (Game &)) {
    return data_empty_text_6;
}

GT_FUNCTION(0x08B883E8u, mGameObjectManager_object_size, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08B883F0u, mGameObjectManager_get_class, Word, (Game &game, Ptr<mGameObjectManager> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mGameObjectManager_the_class(game);
    return value;
}

GT_FUNCTION(0x08B8840Cu, mOrganizer_empty_text, Word, (Game &)) {
    return data_empty_text_6;
}

GT_FUNCTION(0x08B88418u, mOrganizer_object_size, Word, (Game &)) {
    return 32u;
}

GT_FUNCTION(0x08B88420u, mOrganizer_get_class, Word, (Game &game, Ptr<mOrganizer> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mOrganizer_the_class(game);
    return value;
}

GT_FUNCTION(0x08B8843Cu, func_08B8843C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBBCE8;
    return methods_08CBBCE8;
}

GT_FUNCTION(0x08B8844Cu, func_08B8844C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBBCE8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B8845Cu, func_08B8845C, Void, (Game &game, Ptr<u32>, u32 ptr)) {
    operator_delete(game, ptr);
}

GT_FUNCTION(0x08B884DCu, func_08B884DC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBBCE8;
    return methods_08CBBCE8;
}

GT_FUNCTION(0x08B884ECu, func_08B884EC, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBBCE8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B884FCu, mRenderControl_destroy_from_part, Word, (Game &game, u32 self)) {
    return mRenderControl_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08B88504u, mRenderControl_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mRenderControl_destroy_and_free(game, self + 0xFFFFFFC8u);
}

// func_XXXXXXXX (new_holder): see new_holder.
GT_FUNCTION(0x08B8850Cu, register_method_by_symbol, Word, (Game &game, Ptr<Object_08808D54> target, u32 source, u32 extra)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A7C5C8_1, local_4, 4u);
    const Ptr<Object_089382B0_1> object = allocate_memory(game, 24u, 4u);
    (void)Class_08CD42B8_construct(game, address_of(object->method_table), source);
    object->method_table = methods_08CD4658;
    object->callback = extra;
    local_0 = object;
    (void)func_08A5D414(game, &local_4.value_holder, address_of(local_0));
    (void)call_method_with_resolved_value(game, target, &local_4);
    return gt_core_holder_destroy(game, &local_4.value_holder);
}

GT_FUNCTION(0x08B885A0u, mRenderControlFace_destroy_from_part, Word, (Game &game, u32 self)) {
    return mRenderControlFace_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08B885A8u, mRenderControlFace_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mRenderControlFace_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08B885B0u, hLong_empty_text, Word, (Game &)) {
    return data_empty_text_7;
}

GT_FUNCTION(0x08B885BCu, hLong_object_size, Word, (Game &)) {
    return 32u;
}

GT_FUNCTION(0x08B885C4u, hLong_is_simple_value, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B885CCu, hLong_number_rank, Word, (Game &)) {
    return 6u;
}

GT_FUNCTION(0x08B885D4u, func_08B885D4, Word, (Game &game)) {
    return g_named_entry_kind_11;
}

GT_FUNCTION(0x08B885E0u, hLong_has_bytes, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B885E8u, hLong_byte_count, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08B885F0u, hLong_get_class, Word, (Game &game, Ptr<hLong> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return hLong_the_class(game);
    return value;
}

GT_FUNCTION(0x08B8860Cu, mColorObject_empty_text, Word, (Game &)) {
    return data_empty_text_7;
}

GT_FUNCTION(0x08B88618u, mColorObject_object_size, Word, (Game &)) {
    return 64u;
}

GT_FUNCTION(0x08B88620u, mColorObject_has_elements, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B88628u, mColorObject_length, Word, (Game &)) {
    return 4u;
}

GT_FUNCTION(0x08B88630u, mColorObject_resize, Void, (Game &)) {
}

GT_FUNCTION(0x08B88638u, mColorObject_get_class, Word, (Game &game, Ptr<mColorObject> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mColorObject_the_class(game);
    return value;
}

GT_FUNCTION(0x08B88654u, hFloat_empty_text, Word, (Game &)) {
    return data_empty_text_7;
}

GT_FUNCTION(0x08B88660u, hFloat_object_size, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08B88668u, hFloat_is_simple_value, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B88670u, hFloat_number_rank, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08B88678u, func_08B88678, Word, (Game &game)) {
    return g_named_entry_kind_10;
}

GT_FUNCTION(0x08B88684u, hFloat_has_bytes, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B8868Cu, hFloat_byte_count, Word, (Game &)) {
    return 4u;
}

GT_FUNCTION(0x08B88694u, hFloat_get_class, Word, (Game &game, Ptr<hFloat> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return hFloat_the_class(game);
    return value;
}

GT_FUNCTION(0x08B886B0u, mTextFace_empty_text, Word, (Game &)) {
    return data_empty_text_7;
}

GT_FUNCTION(0x08B886BCu, mTextFace_object_size, Word, (Game &)) {
    return 512u;
}

GT_FUNCTION(0x08B88708u, func_08B88708, Float, (Game &game, Ptr<Object_08969B48> self)) {
    return self->f38.left_vector.storage_end;
}

// Sets the pair at +0x10C: the float and a -1 index.
GT_FUNCTION(0x08B88710u, func_08B88710, Word, (Game &game, Ptr<Object_08969B48> object, float value)) {
    const Ptr<Object_08B886C4_member> member = object + 0x100u;
    member->f10 = 0xFFFFFFFFu;
    member->fC = value;
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B88724u, mTextFace_get_class, Word, (Game &game, Ptr<Object_08969B48> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mTextFace_the_class(game);
    return value;
}

GT_FUNCTION(0x08B88740u, mColorFace_empty_text, Word, (Game &)) {
    return data_empty_text_7;
}

GT_FUNCTION(0x08B8874Cu, mColorFace_object_size, Word, (Game &)) {
    return 432u;
}

GT_FUNCTION(0x08B88754u, mColorFace_get_class, Word, (Game &game, Ptr<Object_089E1F4C> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mColorFace_the_class(game);
    return value;
}

GT_FUNCTION(0x08B88770u, mImageFace_empty_text, Word, (Game &)) {
    return data_empty_text_7;
}

GT_FUNCTION(0x08B8877Cu, mImageFace_object_size, Word, (Game &)) {
    return 560u;
}

GT_FUNCTION(0x08B88784u, mImageFace_get_class, Word, (Game &game, Ptr<mImageFace> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mImageFace_the_class(game);
    return value;
}

GT_FUNCTION(0x08B887A0u, mImageShape_empty_text, Word, (Game &)) {
    return data_empty_text_7;
}

GT_FUNCTION(0x08B887ACu, mImageShape_object_size, Word, (Game &)) {
    return 448u;
}

GT_FUNCTION(0x08B887B4u, mImageShape_get_class, Word, (Game &game, Ptr<mImageShape> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mImageShape_the_class(game);
    return value;
}

GT_FUNCTION(0x08B887D0u, mNodeEvent_empty_text, Word, (Game &)) {
    return data_empty_text_7;
}

GT_FUNCTION(0x08B887DCu, mNodeEvent_object_size, Word, (Game &)) {
    return 32u;
}

// mNodeEvent_is_query_nonzero(o) -> whether the virtual +0x114 answers nonzero.
GT_FUNCTION(0x08B887E4u, mNodeEvent_is_query_nonzero, Word, (Game &game, Ptr<Object_08B887E4> o)) {
    GT_FRAME(0x10u);
    return call_pointer(game, o->method_table->f114, {o}).v0 != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08B8880Cu, mNodeEvent_get_class, Word, (Game &game, Ptr<mNodeEvent> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mNodeEvent_the_class(game);
    return value;
}

GT_FUNCTION(0x08B88828u, mScriptEvent_empty_text, Word, (Game &)) {
    return data_empty_text_7;
}

GT_FUNCTION(0x08B88834u, mScriptEvent_object_size, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08B8883Cu, mScriptEvent_get_class, Word, (Game &game, Ptr<mScriptEvent> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mScriptEvent_the_class(game);
    return value;
}

// The object at +0x20 when it has something at +4, else null.
GT_FUNCTION(0x08B88858u, mScriptEvent_get_object_if_filled, Word, (Game &game, Ptr<mScriptEvent> self)) {
    const Ptr<Object_08B88858_result> object = self->f20;
    Ptr<Object_08B88858_result> result = 0u;
    if (object != 0u && object->is_filled != 0u) result = object;
    return result;
}

GT_FUNCTION(0x08B8887Cu, func_08B8887C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBCBE8;
    return methods_08CBCBE8;
}

GT_FUNCTION(0x08B8888Cu, func_08B8888C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBCBE8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B8889Cu, func_08B8889C, Void, (Game &game, Ptr<u32>, u32 ptr)) {
    operator_delete(game, ptr);
}

GT_FUNCTION(0x08B888A4u, hLong_assign_object, Word, (Game &game, Ptr<hLong> self, u32 value)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), value);
    Holder_copy_2(game, self, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08B888D4u, hFloat_assign_object, Word, (Game &game, Ptr<hFloat> self, u32 value)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), value);
    Holder_copy_2(game, self, frame.at(0u));
    return self;
}

// 0x08B88904
GT_FUNCTION(0x08B88904u, func_08B88904, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (s8_at(game, &g_spectator_display_face_is_ready) == 0 && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_spectator_display_face_is_ready))) != 0u) {
        g_spectator_display_face_methods = methods_08CBCBD0;
        cxa_guard_release(game, &g_spectator_display_face_is_ready);
    }
    return &g_spectator_display_face_methods;
}

GT_FUNCTION(0x08B88A28u, func_08B88A28, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBCBE8;
    return methods_08CBCBE8;
}

GT_FUNCTION(0x08B88A38u, func_08B88A38, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBCBE8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B88A48u, mSpectatorDisplayFace_destroy_from_part, Word, (Game &game, u32 self)) {
    return mSpectatorDisplayFace_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08B88A50u, mSpectatorDisplayFace_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mSpectatorDisplayFace_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08B88A58u, hBool_empty_text, Word, (Game &)) {
    return data_empty_text_20;
}

GT_FUNCTION(0x08B88A64u, hBool_object_size, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08B88A6Cu, hBool_is_simple_value, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B88A74u, func_08B88A74, Word, (Game &game)) {
    return g_08CDF800;
}

GT_FUNCTION(0x08B88A80u, hBool_assign_object, Word, (Game &game, Ptr<hBool> self, u32 value)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), value);
    Holder_copy_2(game, self, frame.at(0u));
    return self;
}

// 0x08B88AB0: the object's vtable slot 0x30 gives a flag at +0x14 (1 when non-zero).
GT_FUNCTION(0x08B88AB0u, hBool_assign_value_2, Word, (Game &game, Ptr<hBool> self, Ptr<Object_08B88AB0_1> holder)) {
    GT_FRAME(0x10u);
    const u32 object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 result = call_virtual(game, object, 0x30u, {object}).v0;
    const u32 flag = result != 0u ? 1u : 0u;
    self->f14 = flag;
    return flag;
}

GT_FUNCTION(0x08B88B08u, hBool_has_bytes, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B88B10u, hBool_byte_count, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B88B18u, hBool_get_class, Word, (Game &game, Ptr<hBool> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return hBool_the_class(game);
    return value;
}

GT_FUNCTION(0x08B88B34u, Class_08CBCDC0_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBCDC0;
    return methods_08CBCDC0;
}

GT_FUNCTION(0x08B88B44u, Class_08CBCDC0_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBCDC0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B88B54u, func_08B88B54, Word, (Game &game, Ptr<Object_08B88B54> self)) {
    self->method_table = methods_08CBCD78;
    return func_08B1E11C(game, pointer_cast<Object_08B1E11C>(self));
}

// Clears flag_word to a byte, calls 0x08B1E334 on the object (a0, kept in s0), sets its vtable to 0x08CBCD78 and the word at +0x14
// to 0, then tail-jumps to 0x08B1E1C0 with a0 = the object.
GT_FUNCTION(0x08B88B64u, Class_08CBCD78_construct, Void, (Game &game, Ptr<Object_08B88B54> self, u32 second, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    {
        GT_FRAME(0x10u);
        Class_08CD9370_construct_4(game, pointer_cast<Object_08B1E11C>(self), second, flag);
        self->method_table = methods_08CBCD78;
        self->f14 = 0u;
    }
    apply_item_if_enabled(game, self);
}

// func_XXXXXXXX (construct with a base): see construct_with_base.
GT_FUNCTION(0x08B88BA0u, Class_08CBCD30_construct, Void, (Game &game, Ptr<Object_08B88BA0> self, u32 text_08C98420, u32 extra)) {
    GT_FRAME(0x10u);
    (void)Class_08CBCD78_construct(game, pointer_cast<Object_08B88B54>(self), text_08C98420, 1u);
    self->f18 = extra;
    self->method_table = methods_08CBCD30;
}

GT_FUNCTION(0x08B88BE4u, Class_08CBCD78_destroy, Word, (Game &game, Ptr<Object_08B88B54> self)) {
    self->method_table = methods_08CBCD78;
    return func_08B1E11C(game, pointer_cast<Object_08B1E11C>(self));
}

GT_FUNCTION(0x08B88BF4u, Class_08CBCD78_destroy_and_free, Void, (Game &game, Ptr<Object_08B88B54> self)) {
    self->method_table = methods_08CBCD78;
    {
        GT_FRAME(0x10u);
        func_08B1E11C(game, pointer_cast<Object_08B1E11C>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08B88C28u, func_08B88C28, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBCDA8;
    return methods_08CBCDA8;
}

GT_FUNCTION(0x08B88C38u, func_08B88C38, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBCDA8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B88C48u, Class_08CBCD30_destroy, Word, (Game &game, Ptr<Object_08B88BA0> self)) {
    self->method_table = methods_08CBCD30;
    return func_08B88B54(game, pointer_cast<Object_08B88B54>(self));
}

GT_FUNCTION(0x08B88C58u, Class_08CBCD30_destroy_and_free, Void, (Game &game, Ptr<Object_08B88BA0> self)) {
    self->method_table = methods_08CBCD30;
    {
        GT_FRAME(0x10u);
        func_08B88B54(game, pointer_cast<Object_08B88B54>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08B88C8Cu, func_08B88C8C, Void, (Game &game, Ptr<Object_08B88C8C> self, u32 value)) {
    self->f14 = value;
}

GT_FUNCTION(0x08B88C94u, Class_08CBCD60_construct, Void, (Game &game, Ptr<u32> self, u32 value)) {
    GT_FRAME(0x10u);
    Class_08CD9360_construct_2(game, pointer_cast<Object_08B1E0C0>(self), value);
    *self = methods_08CBCD60;
}

GT_FUNCTION(0x08B88CC4u, func_08B88CC4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBCD60;
    return func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
}

GT_FUNCTION(0x08B88D68u, Class_08CBCD60_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBCD60;
    return func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
}

GT_FUNCTION(0x08B88D78u, Class_08CBCD60_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBCD60;
    {
        GT_FRAME(0x10u);
        func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08B88DACu, Class_08CBCD48_destroy, Word, (Game &game, Ptr<Object_08B88DAC> self)) {
    self->method_table = methods_08CBCD48;
    return func_08B88CC4(game, address_of(self->method_table));
}

GT_FUNCTION(0x08B88DBCu, Class_08CBCD48_destroy_and_free, Void, (Game &game, Ptr<Object_08B88DAC> self)) {
    self->method_table = methods_08CBCD48;
    {
        GT_FRAME(0x10u);
        func_08B88CC4(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08B88DF0u, func_08B88DF0, Word, (Game &game, Ptr<Object_08B88DAC> self)) {
    return self->f10;
}

GT_FUNCTION(0x08B88DF8u, func_08B88DF8, Void, (Game &game, Ptr<Object_08B88DAC> self, u32 value)) {
    self->f10 = value;
}

GT_FUNCTION(0x08B88E00u, func_08B88E00, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B88E08u, func_08B88E08, Void, (Game &)) {
}

GT_FUNCTION(0x08B88E10u, Class_08CBCD78_create_object_from_field, Word, (Game &game, Ptr<Object_08B88B54> self)) {
    GT_FRAME(0x10u);
    {
        const u32 source = self->source;
        const u32 object = static_cast<u32>(operator_new(game, 0x14u));
        Class_08CBCD48_construct(game, object, source, 0u);
        return object;
    }
}

// 0x08B88E58
GT_FUNCTION(0x08B88E58u, func_08B88E58, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_scene_face_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_scene_face_is_ready)) != 0u) {
        g_scene_face_methods = methods_08CBCD90;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_scene_face_is_ready));
    }
    return &g_scene_face_methods;
}

GT_FUNCTION(0x08B88ED0u, func_08B88ED0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBCDA8;
    return methods_08CBCDA8;
}

GT_FUNCTION(0x08B88EE0u, func_08B88EE0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBCDA8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B88EF0u, mSceneFace_destroy_from_part, Word, (Game &game, u32 self)) {
    return mSceneFace_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08B88EF8u, mSceneFace_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mSceneFace_destroy_and_free(game, self + 0xFFFFFFC8u);
}

// String_copy(out, p): out = the string *p shared (copy on write): a representation with a negative count (word +8 of
// data - 12) is copied by assign_substring; the empty string is taken as it is; any other gets its count (data - 4) incremented.
// Branches the routes do not take (checked against the asm by hand): a negative count (assign_substring copies), the empty representation (taken as it
// is).
GT_FUNCTION(0x08B88F44u, String_copy, Word, (Game &game, Ptr<Object_08B88F44> out, Ptr<u32> source)) {
    Ptr<Object_08838DA8_1> result = 0u;
    Ptr<Object_08838DA8_1> answer = 0u;
    constexpr u32 kEmptyStringRep = &g_empty_string_sentinel;
    const Ptr<Object_08838DA8_1> data = *source;
    const Ptr<Object_08B854DC> rep = data - 12u;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (static_cast<s32>(rep->reference_count) < 0) {
        answer = assign_substring(game, rep, address_of(local_0), 0u); result = answer;
    } else {
        if (rep != kEmptyStringRep) (void)func_08B6085C(game, data - 4u, 1u);
        answer = data; result = answer;
    }
    out->answer = answer;
    return result;
}

GT_FUNCTION(0x08B88FB8u, mSceneFace_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mSceneFace_new_object(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// String_leak_hard(p): marks the string *p unshareable: unless it is the empty string, a positive count (word -4 of the data) first has the string
// copied by mutate_string_gap(p, 0, 0, 0), then the count is set to -1. v0 = -1, or 0x08D74FD0 (the empty representation's address) for the empty string.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): the empty string, a positive count (the copy call).
GT_FUNCTION(0x08B88FF8u, String_leak_hard, Void, (Game &game, Ptr<u32> p)) {
    Ptr<Object_0897783C_object> data = *p;
    if (data - 12u == &g_empty_string_sentinel) return;
    if (static_cast<s32>(word(game, data - 4u)) > 0) {
        GT_FRAME(0x10u);
        (void)mutate_string_gap(game, pointer_cast<Object_08B8634C>(p), 0u, 0u, 0u);
        data = *p;
    }
    put(game, data - 4u, 0xFFFFFFFFu);
}

// concatenate_strings(a0, source, a2): String_copy(a0, source); append_byte_string_in_place(a0, a2). v0 = a0.
GT_FUNCTION(0x08B89124u, concatenate_strings, Void, (Game &game, u32 self, Ptr<u32> source, Ptr<u32> third)) {
    GT_FRAME(0x10u);
    (void)String_copy(game, self, source);
    (void)append_byte_string_in_place(game, self, pointer_cast<Object_08B89054_1>(third));
}

GT_FUNCTION(0x08B89164u, mPaintingBooth_destroy_from_part, Word, (Game &game, u32 self)) {
    return mPaintingBooth_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08B8916Cu, mPaintingBooth_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mPaintingBooth_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08B89174u, mInterpolator_empty_text, Word, (Game &)) {
    return data_empty_text_21;
}

GT_FUNCTION(0x08B89180u, mInterpolator_object_size, Word, (Game &)) {
    return 168u;
}

GT_FUNCTION(0x08B89188u, func_08B89188, Word, (Game &game, Ptr<Object_08B89188> self)) {
    return self->f8C;
}

GT_FUNCTION(0x08B89190u, mInterpolator_get_class, Word, (Game &game, Ptr<mInterpolator> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mInterpolator_the_class(game);
    return value;
}

GT_FUNCTION(0x08B891ACu, func_08B891AC, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x20u;
}

GT_FUNCTION(0x08B891BCu, func_08B891BC, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x10u;
}

GT_FUNCTION(0x08B891CCu, func_08B891CC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBD000;
    return methods_08CBD000;
}

GT_FUNCTION(0x08B891DCu, func_08B891DC, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBD000;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B892A0u, func_08B892A0, Void, (Game &, Ptr<Object_08B892A0> cursor, Ptr<Object_08B892A0_1> last)) {
    while (cursor != last) ++cursor;
}

// 0x08B892B0
GT_FUNCTION(0x08B892B0u, func_08B892B0, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_race_display_face_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_race_display_face_is_ready)) != 0u) {
        g_race_display_face_methods = methods_08CBCFE8;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_race_display_face_is_ready));
    }
    return &g_race_display_face_methods;
}

GT_FUNCTION(0x08B89328u, func_08B89328, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x10u;
}

GT_FUNCTION(0x08B896B4u, func_08B896B4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBD000;
    return methods_08CBD000;
}

GT_FUNCTION(0x08B896C4u, func_08B896C4, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBD000;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B896D4u, mRaceDisplayFace_destroy_from_part, Word, (Game &game, u32 self)) {
    return mRaceDisplayFace_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08B896DCu, mRaceDisplayFace_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mRaceDisplayFace_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08B897A4u, mCarDriverParameter_empty_text, Word, (Game &)) {
    return data_empty_text_8;
}

GT_FUNCTION(0x08B897B0u, mCarDriverParameter_object_size, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08B897B8u, mCarDriverParameter_get_class, Word, (Game &game, Ptr<mCarDriverParameter> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mCarDriverParameter_the_class(game);
    return value;
}

GT_FUNCTION(0x08B897D4u, mCarObject_empty_text, Word, (Game &)) {
    return data_empty_text_8;
}

GT_FUNCTION(0x08B897E0u, mCarObject_object_size, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08B897E8u, mCarObject_get_class, Word, (Game &game, Ptr<mCarObject> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mCarObject_the_class(game);
    return value;
}

GT_FUNCTION(0x08B89804u, mCarParameter_empty_text, Word, (Game &)) {
    return data_empty_text_8;
}

GT_FUNCTION(0x08B89810u, mCarParameter_object_size, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08B89818u, mCarParameter_get_class, Word, (Game &game, Ptr<Object_0881B068> self)) {
    const u32 value = self->interface_objects[0u].fC;
    if (value == 0u) return mCarParameter_the_class(game);
    return value;
}

GT_FUNCTION(0x08B89834u, mCarThin_empty_text, Word, (Game &)) {
    return data_empty_text_8;
}

GT_FUNCTION(0x08B89840u, mCarThin_object_size, Word, (Game &)) {
    return 40u;
}

GT_FUNCTION(0x08B89848u, mCarThin_get_class, Word, (Game &game, Ptr<mCarThin> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mCarThin_the_class(game);
    return value;
}

GT_FUNCTION(0x08B89864u, mRaceOperator_empty_text, Word, (Game &)) {
    return data_empty_text_8;
}

GT_FUNCTION(0x08B89870u, mRaceOperator_object_size, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08B89878u, mRaceOperator_get_class, Word, (Game &game, Ptr<mRaceOperator> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mRaceOperator_the_class(game);
    return value;
}

GT_FUNCTION(0x08B89894u, mRaceParameter_empty_text, Word, (Game &)) {
    return data_empty_text_8;
}

GT_FUNCTION(0x08B898A0u, mRaceParameter_object_size, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08B898A8u, mRaceParameter_get_class, Word, (Game &game, Ptr<mRaceParameter> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mRaceParameter_the_class(game);
    return value;
}

GT_FUNCTION(0x08B898C4u, mGameCondition_empty_text, Word, (Game &)) {
    return data_empty_text_8;
}

GT_FUNCTION(0x08B898D0u, mGameCondition_object_size, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08B898D8u, mGameCondition_get_class, Word, (Game &game, Ptr<mGameCondition> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mGameCondition_the_class(game);
    return value;
}

GT_FUNCTION(0x08B898F4u, mGadgetCondition_empty_text, Word, (Game &)) {
    return data_empty_text_8;
}

GT_FUNCTION(0x08B89900u, mGadgetCondition_object_size, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08B89908u, mGadgetCondition_get_class, Word, (Game &game, Ptr<mGadgetCondition> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mGadgetCondition_the_class(game);
    return value;
}

GT_FUNCTION(0x08B89924u, mRaceBuildParameter_empty_text, Word, (Game &)) {
    return data_empty_text_8;
}

GT_FUNCTION(0x08B89930u, mRaceBuildParameter_object_size, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08B89938u, mRaceBuildParameter_get_class, Word, (Game &game, Ptr<mRaceBuildParameter> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mRaceBuildParameter_the_class(game);
    return value;
}

GT_FUNCTION(0x08B89954u, mReplayInfo_empty_text, Word, (Game &)) {
    return data_empty_text_8;
}

GT_FUNCTION(0x08B89960u, mReplayInfo_object_size, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08B89968u, mReplayInfo_get_class, Word, (Game &game, Ptr<mReplayInfo> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mReplayInfo_the_class(game);
    return value;
}

GT_FUNCTION(0x08B89984u, mRaceSpec_empty_text, Word, (Game &)) {
    return data_empty_text_8;
}

GT_FUNCTION(0x08B89990u, mRaceSpec_object_size, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08B89998u, mRaceSpec_get_class, Word, (Game &game, Ptr<mRaceSpec> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mRaceSpec_the_class(game);
    return value;
}

GT_FUNCTION(0x08B899B4u, mController_empty_text, Word, (Game &)) {
    return data_empty_text_8;
}

GT_FUNCTION(0x08B899C0u, mController_object_size, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08B899C8u, mController_get_class, Word, (Game &game, Ptr<mController> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mController_the_class(game);
    return value;
}

GT_FUNCTION(0x08B899E4u, mRaceSound_empty_text, Word, (Game &)) {
    return data_empty_text_8;
}

GT_FUNCTION(0x08B899F0u, mRaceSound_object_size, Word, (Game &)) {
    return 192u;
}

GT_FUNCTION(0x08B899F8u, mRaceSound_get_class, Word, (Game &game, Ptr<mRaceSound> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mRaceSound_the_class(game);
    return value;
}

GT_FUNCTION(0x08B89A14u, mRaceFadeActor_empty_text, Word, (Game &)) {
    return data_empty_text_8;
}

GT_FUNCTION(0x08B89A20u, mRaceFadeActor_object_size, Word, (Game &)) {
    return 136u;
}

GT_FUNCTION(0x08B89A28u, mRaceFadeActor_get_class, Word, (Game &game, Ptr<mRaceFadeActor> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mRaceFadeActor_the_class(game);
    return value;
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08B89A44u, mRaceFadeActor_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mRaceFadeActor_destroy_and_free(game, self - 0x38u);
}

// Thunk (this - 0x38) of a destructor: vtables, members, base, then release of 0x88 bytes.
GT_FUNCTION(0x08B89A4Cu, mRaceFadeActor_destroy_and_free, Void, (Game &game, Ptr<mRaceFadeActor> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mRaceFadeActor;
        self->second_method_table = methods_08CBDFB4;
        gt_core_holder_destroy(game, address_of(self->source));
        mActor_destroy_2(game, pointer_cast<mActor>(self));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08B89AA0u, mCarThin_destroy, Word, (Game &game, Ptr<mCarThin> self)) {
    self->method_table = methods_of_mCarThin;
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08B89AB0u, mCarThin_destroy_and_free, Void, (Game &game, Ptr<mCarThin> self)) {
    self->method_table = methods_of_mCarThin;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    free_memory(game, self);
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08B89AECu, mRaceFadeActor_destroy_from_part, Void, (Game &game, u32 self)) {
    mRaceFadeActor_destroy(game, self - 0x38u);
}

// Thunk destructor (this - 0x38): sets the vtables, releases the member at +0x7C and goes on to 0x08A101F8.
GT_FUNCTION(0x08B89AF4u, mRaceFadeActor_destroy, Void, (Game &game, Ptr<mRaceFadeActor> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mRaceFadeActor;
        self->second_method_table = methods_08CBDFB4;
        gt_core_holder_destroy(game, address_of(self->source));
    }
    mActor_destroy_2(game, pointer_cast<mActor>(self));
}

GT_FUNCTION(0x08B89B38u, hUInt_empty_text, Word, (Game &)) {
    return table_08C87DF8;
}

GT_FUNCTION(0x08B89B44u, hUInt_object_size, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08B89B4Cu, hUInt_is_simple_value, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B89B54u, hUInt_number_rank, Word, (Game &)) {
    return 5u;
}

GT_FUNCTION(0x08B89B5Cu, func_08B89B5C, Word, (Game &game)) {
    return g_08CDF7E4;
}

GT_FUNCTION(0x08B89B68u, hUInt_has_bytes, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B89B70u, hUInt_byte_count, Word, (Game &)) {
    return 4u;
}

GT_FUNCTION(0x08B89B78u, hUInt_get_class, Word, (Game &game, Ptr<hUInt> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return hUInt_the_class(game);
    return value;
}

GT_FUNCTION(0x08B89B94u, hByteData_empty_text, Word, (Game &)) {
    return table_08C87DF8;
}

GT_FUNCTION(0x08B89BA0u, hByteData_object_size, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08B89BA8u, hByteData_has_items, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B89C2Cu, hByteData_has_elements, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B89C34u, hByteData_resize, Word, (Game &game, Ptr<hByteData> self, u32 a1)) {
    return hByteData_set_size(game, self, a1);
}

GT_FUNCTION(0x08B89C3Cu, hByteData_has_bytes, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B89C44u, hByteData_byte_count, Word, (Game &game, Ptr<hByteData> self)) {
    return self->size;
}

GT_FUNCTION(0x08B89C4Cu, func_08B89C4C, Word, (Game &game)) {
    return g_named_entry_kind_0f;
}

GT_FUNCTION(0x08B89C58u, hByteData_construct_3, Word, (Game &game, Ptr<hByteData> self, u32 value)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), value);
    Holder_copy_2(game, self, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08B89C88u, hByteData_get_class, Word, (Game &game, Ptr<hByteData> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return hByteData_the_class(game);
    return value;
}

GT_FUNCTION(0x08B89CA4u, mCalendar_empty_text, Word, (Game &)) {
    return table_08C87DF8;
}

GT_FUNCTION(0x08B89CB0u, mCalendar_object_size, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08B89CB8u, mCalendar_get_class, Word, (Game &game, Ptr<mCalendar> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mCalendar_the_class(game);
    return value;
}

// Class_08CBE300_construct(object): the vtable D_08CBE300 and three zero words: object[0] = vtable, [3] = 0, [1] = 0, [2] = 0 (that order). v0 = the vtable.
GT_FUNCTION(0x08B89CD4u, Class_08CBE300_construct, Void, (Game &game, Ptr<Object_08B89CD4> object)) {
    object->method_table = methods_08CBE300;
    object->fC = 0u;
    object->f4 = 0u;
    object->f8 = 0u;
}

// 0x08B89CF0: stores the vtable 0x08CBE300 at *this; v0 = it.
GT_FUNCTION(0x08B89CF0u, Class_08CBE300_destroy, Word, (Game &game, Ptr<Object_08B89CD4> self)) {
    self->method_table = methods_08CBE300;
    return methods_08CBE300;
}

GT_FUNCTION(0x08B89D00u, Class_08CBE300_destroy_and_free, Void, (Game &game, Ptr<Object_08B89CD4> self)) {
    self->method_table = methods_08CBE300;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B89D10u, func_08B89D10, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE328;
    return methods_08CBE328;
}

GT_FUNCTION(0x08B89D20u, func_08B89D20, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE328;
    operator_delete(game, self);
}

// Deletes a non-null object: destroys it and its member at +4, then frees it.
GT_FUNCTION(0x08B89D30u, Class_08CBE310_destroy_and_free, Void, (Game &game, Ptr<u32>, Ptr<Object_08B89D30_1> object)) {
    {
        GT_FRAME(0x10u);
        if (object == 0u) return;
        func_08817988(game, pointer_cast<Object_08817988>(object));
        Class_08CBE300_destroy(game, address_of(object->f4));
    }
    operator_delete(game, object);
}

GT_FUNCTION(0x08B89D7Cu, hUInt_assign_object, Word, (Game &game, Ptr<hUInt> self, u32 value)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), value);
    Holder_copy_2(game, self, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08B89DFCu, hByteData_length, Word, (Game &game, Ptr<hByteData> self)) {
    return self->size;
}

// 0x08B89E04
GT_FUNCTION(0x08B89E04u, func_08B89E04, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_calendar_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_calendar_is_ready)) != 0u) {
        g_calendar_methods = methods_08CBE310;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_calendar_is_ready));
    }
    return &g_calendar_methods;
}

// 0x08B89E7C (a0 = result object, a1 = argument whose word 0 holds the callee table, holder = holder whose word 0 is the object):
// the object's virtual at 0x4C with (object), then entry 0x84 of the a1 word's table with (result, argument, first result);
// v0 = the result object.
GT_FUNCTION(0x08B89E7Cu, hByteData_get_item, Word, (Game &game, Ptr<hByteData> out, Ptr<Object_08B89E7C_1> argument_value, Ptr<Object_08B89E7C_2> holder)) {
    const Ptr<Object_08B89E7C_callee> callee = argument_value->callee;
    const Ptr<Object_08B89E7C_object> object = holder->f0;
    GT_FRAME(0x20u);
    const u32 entry = callee->entry;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08B89E7C_table> table = object->f0;
    const u32 first = call_pointer(game, table->f4C, {object}).v0;
    call_pointer(game, entry, {out, argument_value, first});
    return out;
}

GT_FUNCTION(0x08B89F50u, func_08B89F50, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE328;
    return methods_08CBE328;
}

GT_FUNCTION(0x08B89F60u, func_08B89F60, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE328;
    operator_delete(game, self);
}

// register_value_member with a copy on the stack of the pair of words at 0x08C87E04
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): none (straight line).
GT_FUNCTION(0x08B8A004u, register_value_member_with_pair, Word, (Game &game, Ptr<Object_08808D54> owner, u32 name, u32 value)) {
    GT_FRAME(0x20u);
    const u32 pair_second = g_08C87E08;
    const u32 pair_first = method_08C87E04[0u];
    put(game, frame.at(0u), pair_first);
    put(game, frame.at(4u), pair_second);
    return register_value_member(game, owner, name, frame.at(0u), value);
}

// insert_into_holder_vector(vector, position, value): the libstdc++ vector::_M_insert_aux for 4-byte value objects (copied by
// Holder_copy_3, assigned by gt_core_holder_reset, destroyed by gt_core_holder_destroy): with room, the last element is copy-constructed one
// past the end, the others move up by assignment (from the back) and *position = a frame copy of value; full, a block of
// twice the size (one element at least; throw_length_error(0x08C98DA4) at the maximum) from allocate_memory gets the halves
// around a copy of value (copy_construct_u32_holders), the old range is destroyed (destroy_vector_holder_range) and freed (free_memory).
GT_FUNCTION(0x08B8A03Cu, insert_into_holder_vector, Word, (Game &game, Ptr<Object_08B8A03C> vector, Ptr<Object_08B859C4_1> position, Ptr<u32> value)) {
    GT_FRAME(0x30u);
    Ptr<Object_08B859C4_1> end = vector->end;
    if (end != vector->capacity) {
        if (end != 0u) {
            Holder_copy_3(game, end, end - 4u);
            end = vector->end;
        }
        vector->end = end + 4u;
        GT_LOCAL(u32, copy, 4u);
        Holder_copy_3(game, address_of(copy), value);
        const Ptr<Object_08B859C4_1> top = vector->end;
        u32 from = top - 8u;
        const s32 count = signed_of(from - position) >> 2;
        u32 to = top - 4u;
        for (s32 index = 0; index < count; ++index) {
            to -= 4u;
            from -= 4u;
            if (to != from) gt_core_holder_reset(game, to, *Ptr<u32>{from});
        }
        if (position != address_of(copy)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(position), copy);
        return gt_core_holder_destroy(game, &copy);
    }
    const u32 count = static_cast<u32>(signed_of(end - vector->begin) >> 2);
    if (count == 0x3FFFFFFFu) throw_length_error(game, text_08C98DA4);
    u32 bytes;
    if (count == 0u) bytes = 4u;
    else bytes = count * 2u < count ? 0xFFFFFFFCu : (count * 2u) << 2;
    const Ptr<u32> block = allocate_memory(game, bytes, 4u);
    const Ptr<Object_08B8A03C_middle> middle = copy_construct_u32_holders(game, vector->begin, position, block);
    if (middle != 0u) Holder_copy_3(game, middle, value);
    const Ptr<Object_08B859C4_1> finish = copy_construct_u32_holders(game, position, vector->end, address_of(middle->holder));
    destroy_vector_holder_range(game, vector->begin, vector->end, frame.at(0u));
    const Ptr<u32> begin = vector->begin;
    if (begin != 0u) free_memory(game, begin);
    vector->capacity = block + bytes;
    vector->end = finish;
    vector->begin = block;    return block + bytes;
}

GT_FUNCTION(0x08B8A1FCu, mBlob_empty_text, Word, (Game &)) {
    return data_empty_text_9;
}

GT_FUNCTION(0x08B8A208u, mBlob_object_size, Word, (Game &)) {
    return 32u;
}

GT_FUNCTION(0x08B8A210u, mBlob_has_bytes, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B8A218u, func_08B8A218, Word, (Game &game)) {
    return g_named_entry_kind_0f;
}

GT_FUNCTION(0x08B8A224u, mBlob_construct_4, Word, (Game &game, Ptr<mBlob> self, u32 value)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), value);
    Holder_copy_2(game, self, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08B8A254u, mBlob_get_class, Word, (Game &game, Ptr<mBlob> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mBlob_the_class(game);
    return value;
}

GT_FUNCTION(0x08B8A270u, mCarCollection_empty_text, Word, (Game &)) {
    return data_empty_text_9;
}

GT_FUNCTION(0x08B8A27Cu, mCarCollection_object_size, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08B8A284u, mCarCollection_get_class, Word, (Game &game, Ptr<mCarCollection> self)) {
    const u32 value = self->fC;
    if (value == 0u) return mCarCollection_the_class(game);
    return value;
}

GT_FUNCTION(0x08B8A2A0u, func_08B8A2A0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE578;
    return methods_08CBE578;
}

GT_FUNCTION(0x08B8A2B0u, func_08B8A2B0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE578;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B8A3BCu, func_08B8A3BC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE578;
    return methods_08CBE578;
}

GT_FUNCTION(0x08B8A3CCu, func_08B8A3CC, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE578;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B8A3DCu, mPDINetwork_empty_text, Word, (Game &)) {
    return data_empty_text_10;
}

GT_FUNCTION(0x08B8A3E8u, mPDINetwork_object_size, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08B8A3F0u, mPDINetwork_get_class, Word, (Game &game, Ptr<mPDINetwork> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mPDINetwork_the_class(game);
    return value;
}

GT_FUNCTION(0x08B8A40Cu, mPDINetworkUserId_empty_text, Word, (Game &)) {
    return data_empty_text_10;
}

GT_FUNCTION(0x08B8A418u, mPDINetworkUserId_object_size, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08B8A420u, mPDINetworkUserId_get_class, Word, (Game &game, Ptr<mPDINetworkUserId> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mPDINetworkUserId_the_class(game);
    return value;
}

// assign_chars(self, text, count) -> self: the libstdc++ copy-on-write string assign(text, count). Over the maximum size
// throw_length_error(0x08C99400) reports the length error. When text lies outside the buffer or the rep is shared, a tail
// jump to replace_string_range(self, 0, length, text, count) (the general replace); otherwise in place: count bytes moved from
// text (one inline; gt_libc_memcpy when they cannot overlap, gt_libc_memmove when they can; nothing when text is the start),
// then the rep's count and length are set and the terminator byte at 0x08CB7430 written.
GT_FUNCTION(0x08B8A4C0u, assign_chars, Void, (Game &game, Ptr<u32> self, Ptr<u8> text, u32 count)) {
    GT_FRAME(0x10u);
    if (0x3FFFFFFCu < count) throw_length_error(game, text_08C99400);
    const Ptr<Object_0880D054_2> data = *self;
    const u32 length = word(game, data - 0xCu);
    if (text < data || data + length < text || signed_of(word(game, data - 4u)) > 0) {
        { frame.close();
          replace_string_range(game, self, 0u, word(game, data - 0xCu), text, count); return; }
    }
    const u32 offset = text - data;
    if (!(offset < count)) {
        if (count == 1u) data->buffer[0u] = *text;
        else gt_libc_memcpy(game, data, text, count);
    } else if (offset != 0u) {
        if (count == 1u) data->buffer[0u] = *text;
        else gt_libc_memmove(game, address_of(data->buffer[0u]), text, count);
    }
    const Ptr<Object_0880D054_2> current = *self;
    put(game, current - 4u, 0u);
    put(game, current - 0xCu, count);
    current->buffer[count] = g_narrow_string_terminator;
}

GT_FUNCTION(0x08B8A5E0u, Class_08CBE7C8_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE7C8;
    return methods_08CBE7C8;
}

GT_FUNCTION(0x08B8A5F0u, Class_08CBE7C8_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE7C8;
    operator_delete(game, self);
}

// Calls the function pointer at +4 with the other two arguments.
GT_FUNCTION(0x08B8A600u, Class_08CBE7B0_call_function_pointer, Word, (Game &game, Ptr<Object_08B8A600> self, u32 first, u32 second)) {
    const u32 function = self->function_pointer;
    GT_FRAME(0x10u);
    return call_pointer(game, function, {first, second}).v0;
}

GT_FUNCTION(0x08B8A644u, func_08B8A644, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x2u;
}

// copy_halfwords(first, last, dest) -> dest after: copies each halfword of [first, last) to dest (a null dest only advancing).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null dest (the copy is skipped, dest still advances in the loop branch's delay slot).
GT_FUNCTION(0x08B8A654u, copy_halfwords, Word, (Game &game, Ptr<u16> source, u32 last, Ptr<u16> destination)) {
    if (source != last) {
        do {
            if (destination != 0u) *destination = static_cast<u16>(*source);
            ++source;
            ++destination;
        } while (source != last);
    }
    return destination;
}

// Compares the u16 ranges [a0, a1) and [a2, a3) lexicographically: v0 = 1 when the first is smaller (a shorter prefix counts as
// smaller), 0 when it is equal or larger.
GT_FUNCTION(0x08B8A72Cu, is_lexicographically_less, Word, (Game &game, Ptr<u16> first, u32 first_end, Ptr<u16> second, u32 second_end)) {
    u32 result = 0u;
    if (first == first_end) {
        result = second == second_end ? 0u : 1u;
    } else if (second == second_end) {
        result = 0u;
    } else {
        for (;;) {
            const u32 a = *first;
            const u32 b = *second;
            if (a < b) {
                result = 1u;
                break;
            }
            if (b < a) {
                result = 0u;
                break;
            }
            ++first;
            ++second;
            if (first == first_end) {
                result = second == second_end ? 0u : 1u;
                break;
            }
            if (second == second_end) {
                result = 0u;
                break;
            }
        }
    }
    return result;
}

GT_FUNCTION(0x08B8A7C0u, func_08B8A7C0, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x2u;
}

GT_FUNCTION(0x08B8A9A0u, func_08B8A9A0, Word, (Game &game, Ptr<Object_08B8A624> self)) {
    self->method_table = methods_08CBE7C8;
    return methods_08CBE7C8;
}

GT_FUNCTION(0x08B8A9B0u, func_08B8A9B0, Void, (Game &game, Ptr<Object_08B8A624> self)) {
    self->method_table = methods_08CBE7C8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B8A9C0u, func_08B8A9C0, Word, (Game &game, Ptr<Object_08B8A600> self)) {
    self->method_table = methods_08CBE7C8;
    return methods_08CBE7C8;
}

GT_FUNCTION(0x08B8A9D0u, func_08B8A9D0, Void, (Game &game, Ptr<Object_08B8A600> self)) {
    self->method_table = methods_08CBE7C8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B8B0BCu, insertion_sort_by_halfword_vector, Void, (Game &game, Ptr<Object_08B8B0BC> first, u32 last)) {
    constexpr u32 kElement = 0x18u;
    GT_FRAME(0x80u);
    if (first == last) return;
    Ptr<Object_08B8AFE8> current = address_of(first->current_entry);
    if (current == last) return;
    do {
        // The value: the element's two words and a copy of its vector (frame + 0x28: begin, end, capacity).
        put(game, frame.at(0x20u), current->f0);
        put(game, frame.at(0x24u), current->f4);
        put(game, frame.at(0x2Cu), 0u);
        put(game, frame.at(0x28u), 0u);
        put(game, frame.at(0x30u), 0u);
        const u32 bytes = (current->range.end - current->range.begin) & ~1u;
        const u32 block = allocate_memory(game, bytes, 4u);
        put(game, frame.at(0x28u), block);
        put(game, frame.at(0x2Cu), block);
        put(game, frame.at(0x30u), block + bytes);
        const u32 block_end = copy_halfwords(game, pointer_cast<u16>(current->range.begin), current->range.end, block);
        put(game, frame.at(0x2Cu), block_end);
        const u32 below = is_lexicographically_less(game, word(game, frame.at(0x28u)), block_end, pointer_cast<u16>(first->key.begin), first->key.end);
        Ptr<Object_08B8AFE8> next = current + kElement;
        if (below != 0u) {
            // Smaller than the first element: slide [first, current) up by one, the value takes the first slot.
            const s32 count = static_cast<s32>(static_cast<u32>(static_cast<s32>(current - first) >> 3) * 0xAAAAAAABu);
            u32 destination = current;
            for (s32 done = 0; done < count; ++done) {
                const Ptr<Object_08B8B0BC_source> source = destination - kElement;
                put(game, destination, source->f0);
                put(game, destination + 4u, source->f4);
                if (destination + 8u != source + 8u) (void)assign_halfword_vector(game, destination + 8u, address_of(source->halfword_vector));
                destination -= kElement;
            }
            first->f0 = word(game, frame.at(0x20u));
            first->f4 = word(game, frame.at(0x24u));
            if (first + 8u != frame.at(0x28u)) (void)assign_halfword_vector(game, address_of(first->key), frame.at(0x28u));
        } else {
            // A second copy of the value at frame + 8, then the unguarded linear insert against it.
            put(game, frame.at(8u), word(game, frame.at(0x20u)));
            put(game, frame.at(0xCu), word(game, frame.at(0x24u)));
            put(game, frame.at(0x10u), 0u);
            put(game, frame.at(0x14u), 0u);
            put(game, frame.at(0x18u), 0u);
            const u32 copy_bytes = (word(game, frame.at(0x2Cu)) - word(game, frame.at(0x28u))) & ~1u;
            const u32 copy_block = allocate_memory(game, copy_bytes, 4u);
            const u32 copy_capacity = copy_block + copy_bytes;
            put(game, frame.at(0x18u), copy_capacity);
            put(game, frame.at(0x10u), copy_block);
            put(game, frame.at(0x14u), copy_block);
            const u32 copy_end = copy_halfwords(game, word(game, frame.at(0x28u)), word(game, frame.at(0x2Cu)), copy_block);
            put(game, frame.at(0x14u), copy_end);
            insert_record_unguarded_2(game, current, frame.at(8u));
            func_08B8A644(game, word(game, frame.at(0x10u)), word(game, frame.at(0x14u)));
            const u32 begin = word(game, frame.at(0x10u));
            if (begin != 0u) (void)free_memory(game, begin);
        }
        // The value's block is released.
        func_08B8A644(game, word(game, frame.at(0x28u)), word(game, frame.at(0x2Cu)));
        const u32 value_begin = word(game, frame.at(0x28u));
        if (value_begin != 0u) (void)free_memory(game, value_begin);
        current = next;
    } while (current != last);
}

// std::__push_heap over 24-byte elements: base is the element array, hole the index to fill, top the top index and value
// the element to place. Moves parents down while the parent compares less than value, then puts value in the hole; the
// final vector assignment is a tail call when the addresses differ.
GT_FUNCTION(0x08B8B630u, push_heap_record, Void, (Game &game, Ptr<Object_08B8B630> base, u32 hole, u32 top, Ptr<Object_08B8B630_3> value)) {
    GT_FRAME(0x30u);
    s32 parent = static_cast<s32>(hole - 1u) / 2;
    const auto slot = [&](u32 index) { return base + index * 24u; };
    Ptr<Object_088219F8> tail_destination = 0u;
    Ptr<Object_088219F8> tail_source = 0u;
    bool tail = false;
    const auto assign_vector = [&](Ptr<Object_088219F8> destination, Ptr<Object_088219F8> source) {
        if (destination != source) assign_halfword_vector(game, destination, source);
    };
    const auto place_value = [&]() -> bool {
        const u32 first = value->f0;
        const u32 second = value->f4;
        put(game, slot(hole), first);
        put(game, slot(hole) + 4u, second);
        tail_destination = slot(hole) + 8u;
        tail_source = address_of(value->tail_source);
        return tail_destination != tail_source;
    };
    bool done = false;
    if (static_cast<s32>(top) >= static_cast<s32>(hole)) {
        tail = place_value();
        done = true;
    }
    while (!done) {
        const Ptr<Object_08B8B630> parent_slot = slot(static_cast<u32>(parent));
        const bool parent_less = is_lexicographically_less(game, pointer_cast<u16>(parent_slot->key.begin), parent_slot->key.end, pointer_cast<u16>(value->tail_source.begin), value->tail_source.end) != 0u;
        if (!parent_less) {
            tail = place_value();
            break;
        }
        const u32 parent_first = parent_slot->f0;
        const u32 parent_second = parent_slot->f4;
        put(game, slot(hole), parent_first);
        put(game, slot(hole) + 4u, parent_second);
        assign_vector(slot(hole) + 8u, address_of(parent_slot->key));
        hole = static_cast<u32>(parent);
        if (static_cast<s32>(top) >= static_cast<s32>(hole)) {
            tail = place_value();
            break;
        }
        parent = static_cast<s32>(hole - 1u) / 2;
    }
    if (tail) {
        frame.close();
        assign_halfword_vector(game, tail_destination, tail_source);
    }
}

// 0x08B8B7B4: the sift-down of a heap of 24-byte records
// ---------------------------------------------------------------------------------------------------------------------------------------------------
// The records are 24 bytes: two words at +0 / +4 and a three-word vector at +8 (begin, end, capacity end); the comparator
// 0x08B8A72C reads the [begin, end) words of two of them. a1 is the hole the value must reach, a2 the count (the end index), a3
// the value (a record: its two words and its vector). The caller (0x08B8BC08) copies the value to a temporary and passes its
// address.
//
// The loop: while 2 * hole + 2 < count (signed `slt`), the two children are 2 * hole + 1 (left) and 2 * hole + 2 (right); when
// 0x08B8A72C(right, left) answers 0 the right child goes into the hole, else the left one: the chosen record's two words are
// copied and its vector move-assigned (0x08B8AD88) unless the destination tail is the source tail; the hole becomes that child.
// When the loop stops because the child index equals count, a lone left child (count - 1) is moved up the same way.
// Then the value a3 becomes a temporary record on the frame (its words copied, its vector copied with 0x08A5BC20 +
// 0x08B8A654 into sp + 0x10..0x18), pushed by 0x08B8B630(first, hole, a1, &temporary, capacity end), destroyed (0x08B8A644) and
// its storage freed (0x08A5BC54(begin, bytes, 4)).
// v0: the last call's, or - when nothing was allocated - the `sra` of (capacity end - begin) by one that the asm leaves in v0.
GT_FUNCTION(0x08B8B7B4u, adjust_heap_by_halfword_vector, Void, (Game &game, Ptr<Object_08B8B630> first, u32 start, s32 count, Ptr<Object_08B8B7B4_3> value)) {
    GT_FRAME(0x60u);
    u32 hole = start;          // s5
    u32 position = start;      // s2: the hole index, and inside the loop body the chosen record's tail address
    u32 child = 2u * start + 2u;
    while (signed_of(child) < count) {
        const u32 left_index = child - 1u;
        const Ptr<Object_08B8B630> left = first + 24u * left_index;    // s1
        const Ptr<Object_08B8B630> right = first + 24u * child;        // s0
        // The four argument loads sit before the jal (a3 in its delay slot); the comparator gets right first.
        const bool left_chosen = is_lexicographically_less(game, pointer_cast<u16>(right->key.begin), right->key.end, pointer_cast<u16>(left->key.begin), left->key.end) != 0u;
        const Ptr<Object_08B8B630> chosen = left_chosen ? left : right;
        const Ptr<Object_088219F8> chosen_tail = address_of(chosen->key);
        const Ptr<Object_08B8B630> destination = first + 24u * hole;
        destination->f0 = chosen->f0;
        destination->f4 = chosen->f4;
        if (destination + 8u != chosen_tail) (void)assign_halfword_vector(game, address_of(destination->key), chosen_tail);
        position = left_chosen ? left_index : child;
        hole = position;
        child = 2u * hole + 2u;
    }
    if (count == signed_of(child)) {  // a lone left child: the loop's child index reached count exactly
        const u32 single = child - 1u;
        const Ptr<Object_08B8B630> source = first + 24u * single;
        const Ptr<Object_08B8B630> destination = first + 24u * position;
        destination->f0 = source->f0;
        destination->f4 = source->f4;
        if (destination + 8u != source + 8u) (void)assign_halfword_vector(game, address_of(destination->key), address_of(source->key));
        position = single;
    }
    const u32 record = frame.at(8u);           // sp + 8: the temporary record, its vector at +8 (sp + 0x10)
    const Ptr<Object_08B8B7B4_source_tail> source_tail = address_of(value->f8);
    const u32 bytes = (source_tail->f4 - source_tail->f0) & ~1u;
    put(game, record + 0x10u, 0u);               // the `sw zero, 0x18(sp)` before the allocation
    put(game, record + 4u, value->f4);
    put(game, record, value->f0);
    put(game, record + 8u, 0u);
    put(game, record + 0xCu, 0u);
    const u32 storage = allocate_memory(game, bytes, 4u);
    const u32 capacity_end = storage + bytes;
    put(game, record + 0x10u, capacity_end);
    put(game, record + 8u, storage);
    put(game, record + 0xCu, storage);
    const u32 filled = copy_halfwords(game, value->f8.f0, source_tail->f4, storage);
    put(game, record + 0xCu, filled);            // the delay slot of the push below
    push_heap_record(game, first, position, start, record);
    func_08B8A644(game, word(game, record + 8u), word(game, record + 0xCu));
    const u32 base = word(game, record + 8u);
    if (base != 0u) {
        free_memory(game, base);
    } else {
          // the `sra v0, v0, 1` the asm leaves in v0 when nothing is freed
    }
}

// The destructor of an array of elements of 24 bytes each, from `begin` up to `end`, walked from the last element down. The number of elements left is the
// byte length divided by 24 (a shift by 3, then the 0xAAAAAAAB product that divides by 3), and the walk stops when fewer than 2 are left. For each
// other element it keeps a copy of the element (its pair at words 0/4 and its array of 16-bit values, in a fresh 0x08A5BC20 block), gives it the pair of
// the first element, destroys its array with 0x08B8AD88 (with the array of the first element), runs 0x08B8B7B4 from the first element with a second copy,
// and releases both blocks with 0x08B8A644 / 0x08A5BC54.
GT_FUNCTION(0x08B8B9E8u, sort_heap_by_halfword_vector, Void, (Game &game, Ptr<Object_08B8B33C_1> begin, Ptr<Object_08B8B9E8_1> end)) {
    GT_FRAME(0x70u);
    u32 bytes_left = end - begin;
    const Ptr<Object_088219F8> first_array = address_of(begin->name);
    const Ptr<Object_08B8B33C_1> first_element = begin;
    u32 bytes_below = bytes_left - 0x18u;
    u32 pair_slot = end - 0x18u;
    u32 current = end;
    constexpr u32 kInverseOf3 = 0xAAAAAAABu;
    for (;;) {
        current -= 0x18u;
        const Ptr<Object_088219F8> array = address_of(Ptr<Object_08B8B9E8_1>(current)->f8);
        const u32 count_left = (static_cast<u32>(static_cast<s64>(static_cast<s32>(static_cast<u32>(static_cast<s32>(bytes_left) >> (3u & 31u)))) *
                               static_cast<s64>(static_cast<s32>(kInverseOf3))));
        if (static_cast<s32>(count_left) < 2) break;
        bytes_left -= 0x18u;
        const u32 pair_first = Ptr<Object_08B8B9E8_s3>(pair_slot)->f0;
        const u32 pair_second = Ptr<Object_08B8B9E8_s3>(pair_slot)->f4;
        put(game, frame.at(0x30u), 0u);
        put(game, frame.at(0x24u), pair_second);
        put(game, frame.at(0x20u), pair_first);
        const u32 data_begin = Ptr<Object_08B8B9E8_1>(current)->f8.begin;
        const Ptr<u8> data_end = array->end;
        put(game, frame.at(0x2Cu), 0u);
        const u32 size = (data_end - data_begin) & ~1u;
        put(game, frame.at(0x28u), 0u);
        const u32 block = allocate_memory(game, size, 4u);
        put(game, frame.at(0x28u), block);
        put(game, frame.at(0x2Cu), block);
        put(game, frame.at(0x30u), block + size);
        const u32 block_end = copy_halfwords(game, pointer_cast<u16>(Ptr<Object_08B8B9E8_1>(current)->f8.begin), array->end, block);
        const u32 first_pair_first = first_element->low_value;
        const u32 first_pair_second = first_element->high_value;
        Ptr<Object_08B8B9E8_s3>(pair_slot)->f0 = first_pair_first;
        Ptr<Object_08B8B9E8_s3>(pair_slot)->f4 = first_pair_second;
        pair_slot -= 0x18u;
        put(game, frame.at(0x2Cu), block_end);
        if (array != first_array) assign_halfword_vector(game, array, first_array);
        const u32 count_below = (static_cast<u32>(static_cast<s64>(static_cast<s32>(static_cast<u32>(static_cast<s32>(bytes_below) >> (3u & 31u)))) *
                                static_cast<s64>(static_cast<s32>(kInverseOf3))));
        const u32 kept_begin = word(game, frame.at(0x28u));
        const u32 kept_end = word(game, frame.at(0x2Cu));
        const u32 kept_second = word(game, frame.at(0x24u));
        const u32 kept_first = word(game, frame.at(0x20u));
        const u32 kept_size = (kept_end - kept_begin) & ~1u;
        put(game, frame.at(0xCu), kept_second);
        bytes_below -= 0x18u;
        put(game, frame.at(8u), kept_first);
        put(game, frame.at(0x10u), 0u);
        put(game, frame.at(0x14u), 0u);
        put(game, frame.at(0x18u), 0u);
        const u32 copy_block = allocate_memory(game, kept_size, 4u);
        put(game, frame.at(0x18u), copy_block + kept_size);
        put(game, frame.at(0x10u), copy_block);
        put(game, frame.at(0x14u), copy_block);
        const u32 copy_block_end = copy_halfwords(game, word(game, frame.at(0x28u)), word(game, frame.at(0x2Cu)), copy_block);
        put(game, frame.at(0x14u), copy_block_end);
        // The end stays `copy_block_end` (saved above): 0x08B8B7B4 answers nothing the original keeps.
        adjust_heap_by_halfword_vector(game, pointer_cast<Object_08B8B630>(first_element), 0u, count_below, frame.at(8u));
        func_08B8A644(game, word(game, frame.at(0x10u)), word(game, frame.at(0x14u)));
        const u32 copy_to_free = word(game, frame.at(0x10u));
        if (copy_to_free != 0u) free_memory(game, copy_to_free);
        const u32 kept_data = word(game, frame.at(0x28u));
        func_08B8A644(game, kept_data, word(game, frame.at(0x2Cu)));
        const u32 kept_to_free = word(game, frame.at(0x28u));
        if (kept_to_free != 0u) free_memory(game, kept_to_free);
    }
}

// Introsort over 24-byte elements {word, word, vector at +8} compared by vectors (0x08B8A72C), [first, last) with depth limit.
// Fewer than 17 elements returns; at depth 0 falls back to heap sort; otherwise copies the median of first/middle/last, partitions
// with 0x08B8B4A4, frees the copy, recurses on the upper part and loops on the lower one.
GT_FUNCTION(0x08B8BF44u, introsort_records_by_string, Void, (Game &game, Ptr<Object_08B8B33C_1> first, Ptr<Object_08B8B4A4_1> last, u32 limit)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_20, 0x20u);
    GT_LOCAL(u32, local_24, 0x24u);
    GT_LOCAL(u32, local_28, 0x28u);
    const auto count_between = [](Ptr<Object_08B8B4A4_1> high, Ptr<Object_08B8B33C_1> low) {
        return static_cast<u32>(signed_of(high - low) >> 3) * 0xAAAAAAABu;
    };
    u32 count = count_between(last, first);
    local_24 = limit;  // the original keeps the limit in this slot for the loop
    local_20 = first;
    if (signed_of(count) < 17) return;
    if (local_24 == 0u) {
        partial_sort_records_2(game, first, last, last);
        return;
    }
    local_28 = first + 8u;  // first element's vector, kept in this slot
    const auto less = [&](Ptr<u16> left, u32 left_end, Ptr<u16> right, u32 right_end) {
        return is_lexicographically_less(game, left, left_end, right, right_end) != 0u;
    };
    const auto first_end = [&]() { return word(game, local_28 + 4u); };
    u32 depth = limit;
    u32 iterations = 0u;
    for (;;) {
        const u32 half = static_cast<u32>(signed_of(count + (count >> 31)) >> 1);
        const Ptr<Object_08B8B33C_1> middle = first + half * 24u;
        const Ptr<Object_08B8B33C_1> tail = last - 0x18u;
        const auto middle_less_tail = [&]() {
            return less(pointer_cast<u16>(middle->name.begin), middle->name.end, pointer_cast<u16>(tail->name.begin), tail->name.end);
        };
        const auto first_less_tail = [&]() {
            return less(pointer_cast<u16>(first->name.begin), first_end(), pointer_cast<u16>(tail->name.begin), tail->name.end);
        };
        --depth;
        u32 pivot;
        if (less(pointer_cast<u16>(first->name.begin), first_end(), pointer_cast<u16>(middle->name.begin), middle->name.end)) {
            if (middle_less_tail()) pivot = middle;
            else if (first_less_tail()) pivot = tail;
            else pivot = first;
        } else {
            if (first_less_tail()) pivot = first;
            else if (middle_less_tail()) pivot = tail;
            else pivot = middle;
        }
        const u32 pivot_copy = frame.at(8u);
        const u32 pivot_high = Ptr<Object_08B8B33C_1>(pivot)->high_value;
        const u32 pivot_low = Ptr<Object_08B8B33C_1>(pivot)->low_value;
        put(game, pivot_copy + 4u, pivot_high);
        put(game, pivot_copy, pivot_low);
        const u32 bytes = (Ptr<Object_08B8B33C_1>(pivot)->name.end - Ptr<Object_08B8B33C_1>(pivot)->name.begin) & ~1u;
        put(game, frame.at(0x14u), 0u);
        put(game, frame.at(0x10u), 0u);
        put(game, frame.at(0x18u), 0u);
        const u32 block = allocate_memory(game, bytes, 4u);
        const u32 capacity = block + bytes;
        put(game, frame.at(0x10u), block);
        put(game, frame.at(0x14u), block);
        const Ptr<u16> source_begin = pointer_cast<u16>(Ptr<Object_08B8B33C_1>(pivot)->name.begin);
        const u32 source_end = Ptr<Object_08B8B33C_1>(pivot)->name.end;
        put(game, frame.at(0x18u), capacity);
        const u32 end = copy_halfwords(game, source_begin, source_end, block);
        put(game, frame.at(0x14u), end);
        const Ptr<Object_08B8B4A4_1> split = partition_records(game, pointer_cast<Object_08B8B4A4>(first), last, pivot_copy);
        func_08B8A644(game, word(game, frame.at(0x10u)), word(game, frame.at(0x14u)));
        const u32 begin = word(game, frame.at(0x10u));
        if (begin != 0u) free_memory(game, begin);
        introsort_records_by_string(game, pointer_cast<Object_08B8B33C_1>(split), last, depth);
        count = count_between(split, word(game, frame.at(0x20u)));
        last = split;
        if (signed_of(count) < 17) break;
        const u32 stop_at = word(game, frame.at(0x24u));
        ++iterations;
        if (stop_at == iterations) {
            partial_sort_records_2(game, first, last, last);
            break;
        }
    }
}

} // namespace gt::game
