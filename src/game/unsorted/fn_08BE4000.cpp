// Functions from 08BE4000 on, in address order.
#include "gt/globals/08C8B.hpp"
#include "gt/globals/08CA2.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08CC7.hpp"
#include "gt/globals/08CC8.hpp"
#include "gt/globals/08CC9.hpp"
#include "gt/globals/08CCA.hpp"
#include "gt/globals/08CCB.hpp"
#include "gt/globals/08CCC.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x08BE4008 (a0 = object): empties the two node lists at +4 and +8 — each walked through 0x08B64654 for as long as the
// node's word at +8 is non-zero — then hands +0xC to 0x08B3457C (a tail call). The `beql` at 08BE4030 runs its delay
// slot (`a0 = word(self+8)`) only when it is taken, so the word is not read on the walk path.
GT_FUNCTION(0x08BE4008u, delete_all_block_nodes, Void, (Game &game, Ptr<Object_08BE3F0C> self)) {
    const Ptr<Object_08ACD7F4_1> inner = address_of(self->lock);
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, inner);
    Ptr<Object_08BE3F0C_head> node = self->free_head;
    if (node == 0u) {
        node = self->f8;
    } else {
        for (;;) {
            const Ptr<Object_08BE3F0C_head> next = node->next;
            operator_delete(game, node);
            node = next;
            if (next == 0u) break;
        }
        node = self->f8;
    }
    self->free_head = 0u;
    if (node != 0u) {
        for (;;) {
            const Ptr<Object_08BE3F0C_head> next = node->next;
            operator_delete(game, node);
            node = next;
            if (next == 0u) break;
        }
    }
    self->f8 = 0u;
    frame.close();
    gt_libc_page_heap_heap_unlock(game, inner);
}

GT_FUNCTION(0x08BE4084u, destroy_block_nodes_and_mutex, Word, (Game &game, Ptr<Object_08BE3F0C> self)) {
    {
        GT_FRAME(0x10u);
        delete_all_block_nodes(game, self);
    }
    return LightMutex_delete_mutex(game, self + 12u);
}

GT_FUNCTION(0x08BE41B0u, Class_08CC6928_destroy_and_free, Void, (Game &game, Ptr<Object_08BE41B0> self)) {
    self->method_table = methods_08CC6928;
    {
        GT_FRAME(0x10u);
        func_08BAEF88(game, pointer_cast<Object_08B8E338>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BE41E4u, Class_08CC6928_destroy, Word, (Game &game, Ptr<Object_08BE41B0> self)) {
    self->method_table = methods_08CC6928;
    return func_08BAEF88(game, pointer_cast<Object_08B8E338>(self));
}

GT_FUNCTION(0x08BE41F4u, Class_08CC6940_destroy_and_free, Void, (Game &game, Ptr<Object_08BE41F4> self)) {
    self->method_table = methods_08CC6940;
    {
        GT_FRAME(0x10u);
        func_08BAEF88(game, pointer_cast<Object_08B8E338>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BE4228u, Class_08CC6940_destroy, Word, (Game &game, Ptr<Object_08BE41F4> self)) {
    self->method_table = methods_08CC6940;
    return func_08BAEF88(game, pointer_cast<Object_08B8E338>(self));
}

GT_FUNCTION(0x08BE4238u, Class_08CC6958_destroy_and_free, Void, (Game &game, Ptr<Object_08BE3BC0> self)) {
    self->method_table = methods_08CC6958;
    {
        GT_FRAME(0x10u);
        func_08BAEF88(game, pointer_cast<Object_08B8E338>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BE426Cu, Class_08CC6958_destroy, Word, (Game &game, Ptr<Object_08BE3BC0> self)) {
    self->method_table = methods_08CC6958;
    return func_08BAEF88(game, pointer_cast<Object_08B8E338>(self));
}

GT_FUNCTION(0x08BE427Cu, clear_node_list, Void, (Game &game, Ptr<Object_08BE427C> sentinel)) {
    constexpr u32 kEmptyText = data_shared_empty_cell;
    GT_FRAME(0x60u);

    Ptr<Object_08BE427C> node = sentinel->next;
    if (node == sentinel) return;
    for (;;) {
        const Ptr<Object_08BE427C> next = node->next;

        // Destroy the node's elements.
        Ptr<Object_08BE427C_element> element = pointer_cast<Object_08BE427C_element>(node->element.head);
        Ptr<Object_08BE427C_element> previous = 0u;
        while (element != 0u) {
            const Ptr<Object_08BE427C_element> following = element->next;
            put(game, frame.at(4u), element);
            put(game, frame.at(8u), previous);
            (void)unlink_list_node(game, address_of(node->element), frame.at(4u));
            call_pointer(game, element->method_table->f4, {element});
            previous = element;
            element = following;
        }
        // Drop the owner's use count; the last user makes the owner run its virtual slot 0xC.
        const Ptr<Object_08BE427C_owner> owner = node->owner;
        if (owner != 0u) {
            const u32 before = owner->before;
            owner->before = before - 1u;
            // a1 still holds the use count the ll read (1) when the owner's virtual runs.
            if (before == 1u) (void)call_pointer(game, owner->method_table->fC, {owner, before});
        }
        const u32 text = node->text;
        const u32 rep = text - 0xCu;
        if (rep != kEmptyText) {
            const s32 count = static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
            if (count <= 0) (void)free_memory_3(game, rep);
        }
        (void)gt_libc_free(game, node);
        if (next == sentinel) return;
        node = next;
    }
}

// copy_and_add_ref(dest, src): dest = src (two words); the second is a counted object whose count (+4) is incremented; v0 = that word, or 1 after the
// increment.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null counted object (nothing incremented, v0 = 0).
GT_FUNCTION(0x08BE43B0u, copy_and_add_ref, Void, (Game &game, Ptr<Object_08BE43B0> to, Ptr<Object_08BE43B0_1> from)) {
    to->f0 = from->f0;
    const Ptr<Object_08BE43B0_counted> counted = from->counted;
    to->f4 = counted;
    if (counted == 0u) return;
    counted->f4 += 1u;
}

// Class_08CC6940_delete_child(this): nothing when this[3] is null; else destroy_shared_object(child), then operator delete (tail call).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null child (returns with v0 untouched).
GT_FUNCTION(0x08BE4458u, Class_08CC6940_delete_child, Void, (Game &game, Ptr<Object_08BE41F4> self)) {
    const Ptr<Object_08962918> child = self->child;
    if (child == 0u) return;
    {
        GT_FRAME(0x10u);
        destroy_shared_object(game, child);
    }
    operator_delete(game, child);
}

GT_FUNCTION(0x08BE4C0Cu, mWidgetEvent_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE4C18u, mWidgetEvent_object_size, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BE4C20u, func_08BE4C20, Void, (Game &)) {
}

GT_FUNCTION(0x08BE4C28u, mWidgetEvent_get_class, Word, (Game &game, Ptr<Object_08965984> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mWidgetEvent_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE4C44u, mActivateEvent_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE4C50u, mActivateEvent_object_size, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BE4C58u, mActivateEvent_get_class, Word, (Game &game, Ptr<mActivateEvent> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mActivateEvent_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE4C74u, func_08BE4C74, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BE4C7Cu, func_08BE4C7C, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE4C88u, func_08BE4C88, Word, (Game &)) {
    return 28u;
}

// Calls the function pointer at +0x14 with (a1, 0, 0).
GT_FUNCTION(0x08BE4C90u, func_08BE4C90, Word, (Game &game, Ptr<Object_08BE4C7C> self, u32 a1)) {
    const u32 method = self->method;
    return call_address(game, method, {a1, 0u, 0u}).v0;
}

GT_FUNCTION(0x08BE4CA4u, func_08BE4CA4, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE4CB0u, func_08BE4CB0, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08BE4CB8u, mAdjustment_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE4CC4u, mAdjustment_object_size, Word, (Game &)) {
    return 32u;
}

GT_FUNCTION(0x08BE4CCCu, mAdjustment_get_class, Word, (Game &game, Ptr<mAdjustment> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mAdjustment_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE4CE8u, mButtonEvent_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE4CF4u, mButtonEvent_object_size, Word, (Game &)) {
    return 52u;
}

GT_FUNCTION(0x08BE4CFCu, mButtonEvent_get_class, Word, (Game &game, Ptr<mButtonEvent> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mButtonEvent_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE4D18u, mButtonPressEvent_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE4D24u, mButtonPressEvent_object_size, Word, (Game &)) {
    return 52u;
}

GT_FUNCTION(0x08BE4D2Cu, mButtonPressEvent_get_class, Word, (Game &game, Ptr<mButtonPressEvent> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mButtonPressEvent_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE4D48u, mButtonReleaseEvent_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE4D54u, mButtonReleaseEvent_object_size, Word, (Game &)) {
    return 52u;
}

GT_FUNCTION(0x08BE4D5Cu, mButtonReleaseEvent_get_class, Word, (Game &game, Ptr<mButtonReleaseEvent> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mButtonReleaseEvent_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE4D78u, mCancelEvent_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE4D84u, mCancelEvent_object_size, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BE4D8Cu, mCancelEvent_get_class, Word, (Game &game, Ptr<mCancelEvent> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mCancelEvent_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE4DA8u, mColorInterpolator_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE4DB4u, mColorInterpolator_object_size, Word, (Game &)) {
    return 184u;
}

GT_FUNCTION(0x08BE4DBCu, mColorInterpolator_get_class, Word, (Game &game, Ptr<mColorInterpolator> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mColorInterpolator_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE4DD8u, mCompositeActor_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE4DE4u, mCompositeActor_object_size, Word, (Game &)) {
    return 156u;
}

GT_FUNCTION(0x08BE4DECu, func_08BE4DEC, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08BE4DF4u, func_08BE4DF4, Word, (Game &game, Ptr<mCompositeActor> self)) {
    return self->f98;
}

GT_FUNCTION(0x08BE4DFCu, func_08BE4DFC, Word, (Game &game, Ptr<mCompositeActor> self, Ptr<Object_08809BB0_1> flag, Ptr<Object_08808D54> object, Ptr<Object_08808D54> extra)) {
    return attach_child_before(game, address_of(self->child_list), flag, object, extra);
}

GT_FUNCTION(0x08BE4E04u, func_08BE4E04, Word, (Game &game, Ptr<mCompositeActor> self, Ptr<Object_08809BB0_1> flag, Ptr<Object_08808D54> object)) {
    return retain_handle_object_and_grandparent(game, address_of(self->child_list), flag, object);
}

GT_FUNCTION(0x08BE4E0Cu, func_08BE4E0C, Word, (Game &game, Ptr<mCompositeActor> self, Ptr<Object_08809BB0_1> flag, Ptr<Object_08808D54> object)) {
    return func_089B8EDC(game, address_of(self->child_list), flag, object);
}

GT_FUNCTION(0x08BE4E14u, func_08BE4E14, Word, (Game &game, Ptr<mCompositeActor> self, Ptr<Object_08809BB0_1> flag, Ptr<Object_08808D54> object, Ptr<Object_08808D54> extra)) {
    return replace_child(game, address_of(self->child_list), flag, object, extra);
}

GT_FUNCTION(0x08BE4E1Cu, func_08BE4E1C, Void, (Game &game, Ptr<mCompositeActor> self, Ptr<Object_08809BB0_1> a1)) {
    process_list_nodes(game, address_of(self->child_list), a1);
}

GT_FUNCTION(0x08BE4E24u, mCompositeActor_get_class, Word, (Game &game, Ptr<mCompositeActor> self)) {
    const u32 value = self->type_id;
    if (value == 0u) return mCompositeActor_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE4E40u, mCrossingEvent_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE4E4Cu, mCrossingEvent_object_size, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BE4E54u, mCrossingEvent_get_class, Word, (Game &game, Ptr<mCrossingEvent> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mCrossingEvent_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE4E70u, mEnterEvent_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE4E7Cu, mEnterEvent_object_size, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BE4E84u, mEnterEvent_get_class, Word, (Game &game, Ptr<mEnterEvent> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mEnterEvent_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE4EA0u, mExternalNode_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE4EACu, mExternalNode_object_size, Word, (Game &)) {
    return 108u;
}

GT_FUNCTION(0x08BE4EB4u, mExternalNode_get_class, Word, (Game &game, Ptr<Object_08808D54> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mExternalNode_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE4ED0u, mFBox_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE4EDCu, mFBox_object_size, Word, (Game &)) {
    return 288u;
}

GT_FUNCTION(0x08BE4EE4u, mFBox_get_class, Word, (Game &game, Ptr<mFBox> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mFBox_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE4F00u, mFaceColorInterpolator_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE4F0Cu, mFaceColorInterpolator_object_size, Word, (Game &)) {
    return 184u;
}

GT_FUNCTION(0x08BE4F14u, mFaceColorInterpolator_get_class, Word, (Game &game, Ptr<mFaceColorInterpolator> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mFaceColorInterpolator_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE4F30u, mFadeActor_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE4F3Cu, mFadeActor_object_size, Word, (Game &)) {
    return 160u;
}

// func_08835150 with other constants:
GT_FUNCTION(0x08BE4F44u, func_08BE4F44, Word, (Game &game, Ptr<mFadeActor> self)) {
    return self->reversing ^ 0x1u;
}

GT_FUNCTION(0x08BE4F50u, mFadeActor_get_class, Word, (Game &game, Ptr<mFadeActor> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mFadeActor_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE4F6Cu, mFocusEnterEvent_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE4F78u, mFocusEnterEvent_object_size, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BE4F80u, mFocusEnterEvent_get_class, Word, (Game &game, Ptr<mFocusEnterEvent> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mFocusEnterEvent_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE4F9Cu, mFocusLeaveEvent_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE4FA8u, mFocusLeaveEvent_object_size, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BE4FB0u, mFocusLeaveEvent_get_class, Word, (Game &game, Ptr<mFocusLeaveEvent> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mFocusLeaveEvent_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE4FCCu, mFrameImageFace_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE4FD8u, mFrameImageFace_object_size, Word, (Game &)) {
    return 640u;
}

GT_FUNCTION(0x08BE4FE0u, mFrameImageFace_get_class, Word, (Game &game, Ptr<Object_089E1C90> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mFrameImageFace_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE4FFCu, mDBox_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE5008u, mDBox_object_size, Word, (Game &)) {
    return 320u;
}

GT_FUNCTION(0x08BE5010u, mDBox_get_class, Word, (Game &game, Ptr<mDBox> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mDBox_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE502Cu, mHBox_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE5038u, mHBox_object_size, Word, (Game &)) {
    return 320u;
}

GT_FUNCTION(0x08BE5040u, mHBox_get_class, Word, (Game &game, Ptr<mHBox> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mHBox_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE505Cu, mScrollbar_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE5068u, mScrollbar_object_size, Word, (Game &)) {
    return 336u;
}

GT_FUNCTION(0x08BE5070u, mScrollbar_get_class, Word, (Game &game, Ptr<mScrollbar> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mScrollbar_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE508Cu, mHScrollbar_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE5098u, mHScrollbar_object_size, Word, (Game &)) {
    return 336u;
}

GT_FUNCTION(0x08BE50A0u, mHScrollbar_get_class, Word, (Game &game, Ptr<mHScrollbar> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mHScrollbar_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE50BCu, mScrollable_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE50C8u, mScrollable_object_size, Word, (Game &)) {
    return 288u;
}

GT_FUNCTION(0x08BE50D0u, mScrollable_get_class, Word, (Game &game, Ptr<mScrollable> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mScrollable_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE50ECu, mScrollArea_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE50F8u, mScrollArea_object_size, Word, (Game &)) {
    return 304u;
}

GT_FUNCTION(0x08BE5100u, mScrollArea_get_class, Word, (Game &game, Ptr<mScrollArea> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mScrollArea_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE511Cu, mIconBox_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE5128u, mIconBox_object_size, Word, (Game &)) {
    return 496u;
}

GT_FUNCTION(0x08BE5130u, func_08BE5130, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08BE5138u, mIconBox_get_class, Word, (Game &game, Ptr<mIconBox> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mIconBox_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE5154u, mKeyEvent_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE5160u, mKeyEvent_object_size, Word, (Game &)) {
    return 60u;
}

GT_FUNCTION(0x08BE5168u, mKeyEvent_get_class, Word, (Game &game, Ptr<mKeyEvent> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mKeyEvent_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE5184u, mKeyPressEvent_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE5190u, mKeyPressEvent_object_size, Word, (Game &)) {
    return 64u;
}

GT_FUNCTION(0x08BE5198u, mKeyPressEvent_get_class, Word, (Game &game, Ptr<mKeyPressEvent> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mKeyPressEvent_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE51B4u, mKeyReleaseEvent_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE51C0u, mKeyReleaseEvent_object_size, Word, (Game &)) {
    return 60u;
}

GT_FUNCTION(0x08BE51C8u, mKeyReleaseEvent_get_class, Word, (Game &game, Ptr<mKeyReleaseEvent> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mKeyReleaseEvent_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE51E4u, mLeaveEvent_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE51F0u, mLeaveEvent_object_size, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BE51F8u, mLeaveEvent_get_class, Word, (Game &game, Ptr<mLeaveEvent> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mLeaveEvent_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE5214u, mScrollRange_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE5220u, mScrollRange_object_size, Word, (Game &)) {
    return 304u;
}

GT_FUNCTION(0x08BE5228u, mScrollRange_get_class, Word, (Game &game, Ptr<mScrollRange> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mScrollRange_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE5244u, mListBox_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE5250u, mListBox_object_size, Word, (Game &)) {
    return 464u;
}

GT_FUNCTION(0x08BE5258u, func_08BE5258, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08BE5260u, mListBox_get_class, Word, (Game &game, Ptr<Object_0896E9F4_1> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mListBox_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE527Cu, mMBox_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE5288u, mMBox_object_size, Word, (Game &)) {
    return 368u;
}

GT_FUNCTION(0x08BE5290u, mMBox_get_class, Word, (Game &game, Ptr<Object_08966DA4> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mMBox_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE52ACu, mMotionEvent_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE52B8u, mMotionEvent_object_size, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BE52C0u, mMotionEvent_get_class, Word, (Game &game, Ptr<mMotionEvent> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mMotionEvent_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE52DCu, mMoveActor_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE52E8u, mMoveActor_object_size, Word, (Game &)) {
    return 224u;
}

GT_FUNCTION(0x08BE52F0u, func_08BE52F0, Word, (Game &game, Ptr<mMoveActor> self)) {
    return self->use_offset ^ 0x1u;
}

GT_FUNCTION(0x08BE52FCu, mMoveActor_get_class, Word, (Game &game, Ptr<mMoveActor> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mMoveActor_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE5318u, mMovieFace_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE5324u, mMovieFace_object_size, Word, (Game &)) {
    return 736u;
}

GT_FUNCTION(0x08BE532Cu, mMovieFace_get_class, Word, (Game &game, Ptr<Object_089BE884> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mMovieFace_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE5348u, mNodeGroup_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE5354u, mNodeGroup_object_size, Word, (Game &)) {
    return 128u;
}

GT_FUNCTION(0x08BE535Cu, func_08BE535C, Word, (Game &game, Ptr<mNodeGroup> self, Ptr<Object_08809BB0_1> flag, Ptr<Object_08808D54> object, Ptr<Object_08808D54> extra)) {
    return attach_child_before(game, address_of(self->child_list), flag, object, extra);
}

GT_FUNCTION(0x08BE5364u, func_08BE5364, Word, (Game &game, Ptr<mNodeGroup> self, Ptr<Object_08809BB0_1> flag, Ptr<Object_08808D54> object)) {
    return retain_handle_object_and_grandparent(game, address_of(self->child_list), flag, object);
}

GT_FUNCTION(0x08BE536Cu, func_08BE536C, Word, (Game &game, Ptr<mNodeGroup> self, Ptr<Object_08809BB0_1> flag, Ptr<Object_08808D54> object)) {
    return func_089B8EDC(game, address_of(self->child_list), flag, object);
}

GT_FUNCTION(0x08BE5374u, func_08BE5374, Word, (Game &game, Ptr<mNodeGroup> self, Ptr<Object_08809BB0_1> flag, Ptr<Object_08808D54> object, Ptr<Object_08808D54> extra)) {
    return replace_child(game, address_of(self->child_list), flag, object, extra);
}

GT_FUNCTION(0x08BE537Cu, func_08BE537C, Void, (Game &game, Ptr<mNodeGroup> self, Ptr<Object_08809BB0_1> a1)) {
    process_list_nodes(game, address_of(self->child_list), a1);
}

GT_FUNCTION(0x08BE5384u, mNodeGroup_get_class, Word, (Game &game, Ptr<mNodeGroup> self)) {
    const u32 value = self->type_id;
    if (value == 0u) return mNodeGroup_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE53A0u, mVBox_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE53ACu, mVBox_object_size, Word, (Game &)) {
    return 320u;
}

GT_FUNCTION(0x08BE53B4u, mVBox_get_class, Word, (Game &game, Ptr<mVBox> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mVBox_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE53D0u, mOptionMenu_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE53DCu, mOptionMenu_object_size, Word, (Game &)) {
    return 384u;
}

GT_FUNCTION(0x08BE53E4u, mOptionMenu_get_class, Word, (Game &game, Ptr<Object_0896F9DC> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mOptionMenu_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE5400u, mParallelActor_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE540Cu, mParallelActor_object_size, Word, (Game &)) {
    return 160u;
}

GT_FUNCTION(0x08BE5414u, mParallelActor_get_class, Word, (Game &game, Ptr<Object_089B5008> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mParallelActor_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE5430u, mProgress_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE543Cu, mProgress_object_size, Word, (Game &)) {
    return 216u;
}

GT_FUNCTION(0x08BE5444u, mProgress_get_class, Word, (Game &game, Ptr<mProgress> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mProgress_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE5460u, mProgressFace_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE546Cu, mProgressFace_object_size, Word, (Game &)) {
    return 576u;
}

GT_FUNCTION(0x08BE5474u, mProgressFace_get_class, Word, (Game &game, Ptr<Object_08968ED8> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mProgressFace_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE5490u, mScalarInterpolator_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE549Cu, mScalarInterpolator_object_size, Word, (Game &)) {
    return 184u;
}

GT_FUNCTION(0x08BE54A4u, mScalarInterpolator_get_class, Word, (Game &game, Ptr<mScalarInterpolator> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mScalarInterpolator_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE54C0u, mScaleBar_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE54CCu, mScaleBar_object_size, Word, (Game &)) {
    return 368u;
}

GT_FUNCTION(0x08BE54D4u, mScaleBar_get_class, Word, (Game &game, Ptr<mScaleBar> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mScaleBar_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE54F0u, hVariable_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE54FCu, hVariable_object_size, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08BE5504u, func_08BE5504, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08BE550Cu, hVariable_get_class, Word, (Game &game, Ptr<hVariable> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return hVariable_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE5528u, hThread_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE5534u, hThread_object_size, Word, (Game &)) {
    return 92u;
}

GT_FUNCTION(0x08BE553Cu, hThread_get_class, Word, (Game &game, Ptr<hThread> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return hThread_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE5558u, mScriptWatcher_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE5564u, mScriptWatcher_object_size, Word, (Game &)) {
    return 72u;
}

GT_FUNCTION(0x08BE556Cu, mScriptWatcher_get_class, Word, (Game &game, Ptr<mScriptWatcher> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mScriptWatcher_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE5588u, mScrollBox_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE5594u, mScrollBox_object_size, Word, (Game &)) {
    return 320u;
}

GT_FUNCTION(0x08BE559Cu, mScrollBox_get_class, Word, (Game &game, Ptr<mScrollBox> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mScrollBox_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE55B8u, mScrollClip_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE55C4u, mScrollClip_object_size, Word, (Game &)) {
    return 400u;
}

GT_FUNCTION(0x08BE55CCu, mScrollClip_get_class, Word, (Game &game, Ptr<Object_089699D8> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mScrollClip_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE55E8u, mScrolledWindow_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE55F4u, mScrolledWindow_object_size, Word, (Game &)) {
    return 320u;
}

GT_FUNCTION(0x08BE55FCu, mScrolledWindow_get_class, Word, (Game &game, Ptr<Object_08965BE0> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mScrolledWindow_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE5618u, mSequenceActor_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE5624u, mSequenceActor_object_size, Word, (Game &)) {
    return 164u;
}

GT_FUNCTION(0x08BE562Cu, mSequenceActor_get_class, Word, (Game &game, Ptr<mSequenceActor> self)) {
    const u32 value = self->type_id;
    if (value == 0u) return mSequenceActor_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE5648u, mStream_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE5654u, mStream_object_size, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BE565Cu, mStream_get_class, Word, (Game &game, Ptr<mStream> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mStream_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE5678u, mSyncTimer_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE5684u, mSyncTimer_object_size, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08BE568Cu, mSyncTimer_get_class, Word, (Game &game, Ptr<mSyncTimer> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mSyncTimer_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE56A8u, mPipe_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE56B4u, mPipe_object_size, Word, (Game &)) {
    return 332u;
}

GT_FUNCTION(0x08BE56BCu, mPipe_get_class, Word, (Game &game, Ptr<Object_08A398F4> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mPipe_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE56D8u, mTextBoxFace_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE56E4u, mTextBoxFace_object_size, Word, (Game &)) {
    return 1232u;
}

GT_FUNCTION(0x08BE56ECu, mTextBoxFace_get_class, Word, (Game &game, Ptr<mTextBoxFace> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mTextBoxFace_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE5708u, mToolTipFace_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE5714u, mToolTipFace_object_size, Word, (Game &)) {
    return 576u;
}

GT_FUNCTION(0x08BE5760u, func_08BE5760, Float, (Game &game, Ptr<mToolTipFace> self)) {
    return self->members.left_vector.storage_end;
}

// func_08B88710 with other constants:
GT_FUNCTION(0x08BE5768u, func_08BE5768, Word, (Game &game, Ptr<mToolTipFace> object, float value)) {
    const Ptr<Object_08BE571C_member> member = object + 0x100u;
    member->f10 = 0xFFFFFFFFu;
    member->fC = value;
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BE577Cu, mToolTipFace_get_class, Word, (Game &game, Ptr<mToolTipFace> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mToolTipFace_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE5798u, mVScrollbar_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE57A4u, mVScrollbar_object_size, Word, (Game &)) {
    return 336u;
}

GT_FUNCTION(0x08BE57ACu, mVScrollbar_get_class, Word, (Game &game, Ptr<mVScrollbar> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mVScrollbar_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE57C8u, mVectorInterpolator_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE57D4u, mVectorInterpolator_object_size, Word, (Game &)) {
    return 184u;
}

GT_FUNCTION(0x08BE57DCu, mVectorInterpolator_get_class, Word, (Game &game, Ptr<mVectorInterpolator> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mVectorInterpolator_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE57F8u, mRenderContextPSP_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE5804u, mRenderContextPSP_object_size, Word, (Game &)) {
    return 608u;
}

GT_FUNCTION(0x08BE580Cu, mRenderContextPSP_get_class, Word, (Game &game, Ptr<Object_08809BB0_1> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mRenderContextPSP_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE5828u, mUpdateContextPSP_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE5834u, mUpdateContextPSP_object_size, Word, (Game &)) {
    return 1232u;
}

GT_FUNCTION(0x08BE583Cu, mUpdateContextPSP_get_class, Word, (Game &game, Ptr<Object_089771F4> self)) {
    const u32 value = self->fC;
    if (value == 0u) return mUpdateContextPSP_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE5858u, hCompiler_empty_text, Word, (Game &)) {
    return data_empty_text_12;
}

GT_FUNCTION(0x08BE5864u, hCompiler_object_size, Word, (Game &)) {
    return 124u;
}

GT_FUNCTION(0x08BE586Cu, hCompiler_get_class, Word, (Game &game, Ptr<Object_08A8BFFC> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return hCompiler_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE5888u, func_08BE5888, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x20u;
}

GT_FUNCTION(0x08BE58B0u, func_08BE58B0, Word, (Game &game, Ptr<mFaceColorInterpolator> self, u32 index)) {
    return self->records.begin + (index << 6);
}

// destroy_48_byte_elements / destroy_64_byte_elements / destroy_96_byte_elements(first, last): the virtual call vtable[0](element) on each element of [first, last), strides 0x30 / 0x40 / 0x60.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): every range the routes pass is empty (returns at once, v0 untouched): the loop (vtable[0](element) with the vtable loaded in
// the branch-likely's delay slot, the element advancing by the stride, back while it differs from last) is checked against the asm only.
GT_FUNCTION(0x08BE58F0u, destroy_48_byte_elements, Void, (Game &game, Ptr<Object_08BE58F0> element, u32 last, u32 a2)) {
    if (element == last) return;
    GT_FRAME(0x10u);
    do {
        const Ptr<Object_08BE58F0> current = element;
        const u32 function = current->method_table->f0;
        ++element;
        call_pointer(game, function, {current, last, a2});
    } while (last != element);
}

GT_FUNCTION(0x08BE593Cu, destroy_40_byte_elements, Void, (Game &game, Ptr<Object_089A0774> element, u32 last, u32 a2)) {
    if (element == last) return;
    GT_FRAME(0x10u);
    do {
        const Ptr<Object_089A0774> current = element;
        const u32 function = current->method_table->f0;
        ++element;
        call_pointer(game, function, {current, last, a2});
    } while (last != element);
}

GT_FUNCTION(0x08BE5988u, destroy_64_byte_elements, Void, (Game &game, u32 element, u32 last, u32 a2)) {
    if (element == last) return;
    GT_FRAME(0x10u);
    do {
        const Ptr<Object_08BE5988> current = element;
        const u32 function = current->f0->f0;
        element += 0x40u;
        call_pointer(game, function, {current, last, a2});
    } while (last != element);
}

GT_FUNCTION(0x08BE59D4u, destroy_96_byte_elements, Void, (Game &game, u32 element, u32 last, u32 a2)) {
    if (element == last) return;
    GT_FRAME(0x10u);
    do {
        const Ptr<Object_08BE59D4> current = element;
        const u32 function = current->f0->f0;
        element += 0x60u;
        call_pointer(game, function, {current, last, a2});
    } while (last != element);
}

GT_FUNCTION(0x08BE5A50u, func_08BE5A50, Word, (Game &game, Ptr<mFaceColorInterpolator> self, u32 index)) {
    return self->records.begin + (index << 6);
}

// 0x08BE5A78 (a0 = a vector {begin, end, ...}, a1 = the destination, a2 = the source): removes the elements of 0x30 bytes
// between the source and the destination — the count is ((end - source) >> 4) * 0xAAAAAAAB (the low word of the product,
// exact because the distance is a multiple of 0x30) — moves them up with a word-by-word copy of offsets 4..0x2C, calls
// 0x08BE58F0(destination advanced by 0x30 per element, old end, frame) and lowers the vector's end by
// (source - destination) with its low 4 bits cleared. v0 = the destination.
GT_FUNCTION(0x08BE5A78u, erase_48byte_element_range, Void, (Game &game, Ptr<Object_08BE5A78> vector, Ptr<Object_08BE5A78_1> destination, u32 source)) {
    GT_FRAME(0x20u);
    const u32 words = static_cast<u32>(static_cast<s32>(vector->end - source) >> 4);
    const u32 elements = words * 0xAAAAAAABu;
    // a0 walks the destination inside the loop and is the pointer 0x08BE58F0 is given afterwards; with a count <= 0 it stays
    // at the destination, as the `blez` delay slot leaves it.
    Ptr<Object_08BE5A78_1> destination_end = destination;
    if (static_cast<s32>(elements) > 0) {
        for (s32 i = 0; i < static_cast<s32>(elements); ++i) {
            const u32 from = source + static_cast<u32>(i) * 0x30u;
            const u32 to = destination + static_cast<u32>(i) * 0x30u;
            for (u32 offset = 4u; offset <= 0x2Cu; offset += 4u) put(game, to + offset, word(game, from + offset));
            destination_end = to + 0x30u;
        }
    }
    destroy_48_byte_elements(game, pointer_cast<Object_08BE58F0>(destination_end), vector->end, frame.at(0u));
    const u32 removed = (source - destination) & 0xFFFFFFF0u;
    vector->end = vector->end - removed;
}

// func_XXXXXXXX (destroy range): see destroy_range.
GT_FUNCTION(0x08BE5B74u, destroy_face_color_interpolator_elements, Void, (Game &game, Ptr<Object_08BE5B74> element, u32 last, u32 a2)) {
    if (element == last) return;
    GT_FRAME(0x10u);
    do {
        const Ptr<Object_08BE5B74> current = element;
        const u32 function = current->f0->f0;
        ++element;
        call_pointer(game, function, {current, last, a2});
    } while (last != element);
}

GT_FUNCTION(0x08BE5BC0u, destroy_vector_interpolator_elements, Void, (Game &game, Ptr<Object_08BE5BC0> element, u32 last, u32 a2)) {
    if (element == last) return;
    GT_FRAME(0x10u);
    do {
        const Ptr<Object_08BE5BC0> current = element;
        const u32 function = current->f0->f0;
        ++element;
        call_pointer(game, function, {current, last, a2});
    } while (last != element);
}

// destroy_scalar_interpolator_elements & co. (first, last): vtable[0](element) on each element of [first, last), the elements `stride` bytes apart (40 / 48).
GT_FUNCTION(0x08BE5C0Cu, destroy_scalar_interpolator_elements, Void, (Game &game, Ptr<Object_08BE5C0C> element, u32 last, u32 a2)) {
    if (element == last) return;
    GT_FRAME(0x10u);
    do {
        const Ptr<Object_08BE5C0C> current = element;
        const u32 function = current->f0->f0;
        ++element;
        call_pointer(game, function, {current, last, a2});
    } while (last != element);
}

GT_FUNCTION(0x08BE5C58u, destroy_color_interpolator_elements, Void, (Game &game, Ptr<Object_08BE5C58> element, u32 last, u32 a2)) {
    if (element == last) return;
    GT_FRAME(0x10u);
    do {
        const Ptr<Object_08BE5C58> current = element;
        const u32 function = current->f0->f0;
        ++element;
        call_pointer(game, function, {current, last, a2});
    } while (last != element);
}

GT_FUNCTION(0x08BE5CA4u, func_08BE5CA4, Word, (Game &game, Ptr<mTextBoxFace> self, float value)) {
    const Ptr<Object_08BE5CA4_member> member = address_of(self->member);
    member->f10 = 0xFFFFFFFFu;
    member->fC = value;
    return 0xFFFFFFFFu;
}

// 0x08BE5DC0 (a0 = container, a1 = destination, a2 = source): copes `count` 0x28-byte records from a2 into a1, where
// count = (*(a0+4) - a2) / 0x28, then finishes the tail with 0x08BE593C; v0 = a1.
GT_FUNCTION(0x08BE5DC0u, erase_40byte_record_range, Void, (Game &game, Ptr<Object_08BE5A78> self, Ptr<Object_089A0774> destination, Ptr<Object_08BE5DC0_2> source)) {
    GT_FRAME(0x20u);
    const u32 sp = frame.at(0u);
    const s32 difference = static_cast<s32>(self->end - source);
    const s32 count = static_cast<s32>(static_cast<u32>(difference >> 3) * 0xCCCCCCCDu);
    Ptr<Object_089A0774> out = destination;
    if (count > 0) {
        Ptr<Object_08BE5DC0_2> in = source;
        s32 index = 0;
        do {
            out->f4[0u] = in->f4[0u];
            out->f4[1u] = in->f4[1u];
            out->fC = in->fC;
            out->f10 = in->f10;
            out->f14 = in->f14;
            out->f18 = in->f18;
            out->f1C = in->f1C;
            out->f20 = in->f20;
            out->f24 = in->f24;
            ++index;
            ++in;
            ++out;
        } while (index != count);
    }
    destroy_40_byte_elements(game, out, self->end, sp);
    const u32 delta = (source - destination) & ~7u;
    self->end = self->end - delta;
}

GT_FUNCTION(0x08BE5F80u, func_08BE5F80, Float, (Game &game, Ptr<mTextBoxFace> self)) {
    return self->member.fC;
}

// func_XXXXXXXX (call slot with flag): see call_slot_with_flag.
GT_FUNCTION(0x08BE5F88u, Class_08CCD5D8_call_slot_with_flag, Word, (Game &game, Ptr<Object_08BE4C7C> self, u32, u32 argument)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)Holder_make_empty(game, address_of(local_0));
    (void)call_pointer(game, self->callback, {address_of(local_0), 1u, argument});
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08BE5FD8u, Class_08CCD598_call_slot_with_flag, Word, (Game &game, Ptr<Object_08BE4CA4> self, u32, u32 argument)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)Holder_make_empty(game, address_of(local_0));
    (void)call_pointer(game, self->method, {address_of(local_0), 1u, argument});
    return gt_core_holder_destroy(game, &local_0);
}

// fill_32byte_vec4_records(dest, count, source): `count` times (a non-null dest) copy_vec4_over_default_2(dest, source) and then dest[+16] = source[+16], dest advancing by 32;
// v0 = the word read from source + 16 last.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): count 0 (nothing changes), a null dest (skipped, dest still advances).
GT_FUNCTION(0x08BE6028u, fill_32byte_vec4_records, Void, (Game &game, Ptr<Object_08BE6028> p, u32 count, Ptr<Object_08BE6028_2> source)) {
    GT_FRAME(0x20u);
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (p != 0u) {
            (void)copy_vec4_over_default_2(game, p, source);
            const u32 answer = source->f10;
            p->entries[0u].f10 = answer;
        }
        ++p;
    } while (count != done);
}

// register_named_method_object(target, text, a2, a3): a holder on the frame (Symbol_from_text), a 0x1C-byte object from allocate_memory(0x1C, 4) built by Class_08CD3990_construct(object, &holder) gets the vtable D_08CCD5D8,
// object[5] = a2 and object[6] = a3; the holder is destroyed (Symbol_release), the object goes into a smart pointer (func_08A5D414(&p, &object)), call_method_with_resolved_value(target, &p) takes it and
// gt_core_holder_destroy(&p) ends.
GT_FUNCTION(0x08BE6098u, register_named_method_object, Void, (Game &game, Ptr<Object_08808D54> target, u32 text, u32 third, u32 fourth)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A69B3C, holder, 8u);
    GT_LOCAL(Object_08A7C5C8_1, pointer, 4u);
    GT_LOCAL(u32, slot, 0u);
    Symbol_from_text(game, &holder, text);
    const Ptr<Object_08BE4C7C> object = allocate_memory(game, 0x1Cu, 4u);
    Class_08CD3990_construct(game, address_of(object->method_table), address_of(holder));
    object->method_table = methods_08CCD5D8;
    object->method = third;
    object->callback = fourth;
    Symbol_release(game, &holder.symbol);
    slot = object;
    func_08A5D414(game, &pointer.value_holder, address_of(slot));
    call_method_with_resolved_value(game, target, &pointer);
    gt_core_holder_destroy(game, &pointer.value_holder);
}

GT_FUNCTION(0x08BE6154u, register_method, Void, (Game &game, Ptr<Object_08808D54> target, u32 text, u32, u32 extra)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A7C5C8_1, local_4, 4u);
    GT_LOCAL(Object_08A69B3C, local_8, 8u);
    Symbol_from_text(game, &local_8, text);
    const Ptr<Object_08BE4CA4> object = allocate_memory(game, 24u, 4u);
    Class_08CD3990_construct(game, address_of(object->method_table), address_of(local_8));
    object->method_table = methods_08CCD598;
    object->method = extra;
    Symbol_release(game, &local_8.symbol);
    local_0 = object;
    func_08A5D414(game, &local_4.value_holder, address_of(local_0));
    call_method_with_resolved_value(game, target, &local_4);
    gt_core_holder_destroy(game, &local_4.value_holder);
}

// Element count of the vector at +0xA8 (40-byte elements).
GT_FUNCTION(0x08BE63ACu, mScalarInterpolator_get_element_count, Word, (Game &game, Ptr<mScalarInterpolator> self)) {
    const Ptr<Object_08BE58C0_result> begin = pointer_cast<Object_08BE58C0_result>(self->records.begin);
    const u32 end = self->records.end;
    const u32 units = static_cast<u32>(static_cast<s32>(end - begin) >> 3);
    return units * 0xCCCCCCCDu;
}

// Element count of the vector at +0xA8 (48-byte elements).
GT_FUNCTION(0x08BE63D0u, mVectorInterpolator_get_element_count, Word, (Game &game, Ptr<mVectorInterpolator> self)) {
    const Ptr<Object_08BE5A78_1> begin = pointer_cast<Object_08BE5A78_1>(self->elements.begin);
    const u32 end = self->elements.end;
    const u32 units = static_cast<u32>(static_cast<s32>(end - begin) >> 4);
    return units * 0xAAAAAAABu;
}

// Element count of the vector at +0xA8 (96-byte elements).
GT_FUNCTION(0x08BE63F4u, mColorInterpolator_get_element_count, Word, (Game &game, Ptr<mColorInterpolator> self)) {
    const Ptr<Object_08BE7730> begin = self->elements.begin;
    const Ptr<Object_08BE7730> end = pointer_cast<Object_08BE7730>(self->elements.end);
    const u32 units = static_cast<u32>(static_cast<s32>(end - begin) >> 5);
    return units * 0xAAAAAAABu;
}

// Number of 64-byte elements between +0xA8 and +0xAC.
GT_FUNCTION(0x08BE6418u, func_08BE6418, Word, (Game &game, Ptr<mFaceColorInterpolator> self)) {
    const Ptr<Object_08BE834C> begin = pointer_cast<Object_08BE834C>(self->records.begin);
    const Ptr<Object_08BE834C> end = pointer_cast<Object_08BE834C>(self->records.end);
    return static_cast<u32>(static_cast<s32>(end - begin) >> 6);
}

// 0x08BE642C (a0 = first, a1 = last, a2 = destination): copies 0x30-byte records from first to last into the
// destination (a null destination skips the copy but still advances) and returns the advanced destination.
GT_FUNCTION(0x08BE642Cu, func_08BE642C, Void, (Game &game, Ptr<Object_08BE642C> first, Ptr<Object_08BE5F04_1> last, Ptr<Object_08BE642C_2> destination)) {
    if (first == last) {
        return;
    }
    u32 source = first;
    Ptr<Object_08BE642C_field> field = address_of(first->f2C);
    do {
        source += 0x30u;
        if (destination != 0u) {
            destination->f4 = word(game, field - 0x28u);
            destination->f8 = word(game, field - 0x24u);
            destination->fC = float_at(game, field - 0x20u);
            destination->f10 = float_at(game, field - 0x1Cu);
            destination->f14 = float_at(game, field - 0x18u);
            destination->f18 = float_at(game, field - 0x14u);
            destination->f1C = float_at(game, field - 0x10u);
            destination->f0 = methods_08CCDE00;
            destination->f20 = float_at(game, field - 0xCu);
            destination->f24 = float_at(game, field - 8u);
            destination->f28 = float_at(game, field - 4u);
            destination->f2C = field->f0;
        }
        ++field;
        ++destination;
    } while (last != source);
}

//REG HOT116(0x08BDFB84u, insert_record_copies_2, Word);
// fill_insert_records(vector, position, count, value): the libstdc++ vector<48-byte element>::insert(position, count, value) for an element
// {vtable word +0 (0x08CCDE00), words +4 / +8, floats +0xC..+0x2C}. Nothing when count == 0. With room: the value is copied to a frame
// element (frame +0xC, vtable word + 11 words); the elements after the position move up by count (func_08BE642C for the tail,
// then the 11 words backwards) or, when fewer follow, construct_copies_n_2 / func_08BE65E0; fill_48_byte_records fills; the frame element's vtable
// word is rewritten and it is destroyed (func_089D6684). Full: size + max(size, count) elements (maximum 0x05555555,
// throw_length_error(0x08CA2338) beyond; gt_libc_memalign(0x10, bytes) allocates), copy_48_byte_range_returning_end / construct_copies_n / copy_48_byte_range_returning_end build the
// new range, destroy_vector_interpolator_elements destroys the old one, gt_libc_free frees it and begin / end / capacity are updated.
GT_FUNCTION(0x08BE6708u, fill_insert_records, Void, (Game &game, Ptr<Object_08BE5A78> vector, Ptr<Object_08BE5F04> position, u32 count, Ptr<Object_08BE654C_2> value)) {
    GT_FRAME(0x80u);
    GT_LOCAL(u32, local_40, 0x40u);
    constexpr u32 kVtable = methods_08CCDE00;
    local_40 = count;
    if (count == 0u) return;
    const Ptr<Object_08BE5F04_1> end = pointer_cast<Object_08BE5F04_1>(vector->end);
    const u32 room = static_cast<u32>(signed_of(vector->capacity - end) >> 4) * 0xAAAAAAABu;
    if (!(room < count)) {
        const u32 before = static_cast<u32>(signed_of(end - position) >> 4);
        const u32 after = before * 0xAAAAAAABu;
        const u32 temp = frame.at(0xCu);
        for (u32 offset = 4u; offset <= 0x2Cu; offset += 4u) put(game, temp + offset, word(game, value + offset));
        put(game, temp, kVtable);
        if (count < after) {
            const u32 bytes = count * 48u;
            func_08BE642C(game, end - bytes, end, pointer_cast<Object_08BE642C_2>(end));
            const Ptr<Object_08BE6708_source> source_end = end - bytes;
            const u32 middle = static_cast<u32>(signed_of(source_end - position) >> 4) * 0xAAAAAAABu;
            vector->end = vector->end + bytes;
            if (signed_of(middle) > 0) {
                u32 source = source_end;
                u32 destination = end;
                for (u32 index = 0u; index != middle; ++index) {
                    source -= 0x30u;
                    destination -= 0x30u;
                    u32 words[11];
                    for (u32 k = 0u; k < 11u; ++k) words[k] = Ptr<Object_08BE6708_source>(source)->f4[k];
                    for (u32 k = 0u; k < 11u; ++k) Ptr<Object_08BE5F04_1>(destination)->f4[k] = words[k];
                }
            }
            fill_48_byte_records(game, position, position + bytes, temp);
        } else {
            construct_copies_n_2(game, end, count - after, temp);
            const Ptr<Object_08BE5F04_1> new_end = vector->end + (count - after) * 48u;
            vector->end = pointer_cast<Object_08BECEAC_2>(new_end);
            func_08BE65E0(game, position, end, pointer_cast<Object_08BE65E0_2>(new_end));
            vector->end = vector->end + (before << 4);
            fill_48_byte_records(game, position, end, temp);
        }
        put(game, temp, kVtable);
        func_089D6684(game, temp);
        return;
    }
    const Ptr<Object_0897434C> begin = pointer_cast<Object_0897434C>(vector->begin);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 4) * 0xAAAAAAABu;
    put(game, frame.at(8u), size);
    if (0x05555555u - size < count) throw_length_error(game, text_08CA2338);
    const u32 grow = size < count ? count : size;
    const u32 total = size + grow;
    u32 bytes = 0xFFFFFFF0u;
    if (!(total < size)) bytes = total * 48u;
    const Ptr<Object_0897434C> block = static_cast<u32>(gt_libc_memalign(game, 0x10u, bytes));
    const Ptr<Object_0897434C> front = copy_48_byte_range_returning_end(game, vector->begin, position, block);
    construct_copies_n(game, front, count, value);
    const Ptr<Object_08BE5F04_1> back = copy_48_byte_range_returning_end(game, position, vector->end, front + count * 48u);
    destroy_vector_interpolator_elements(game, pointer_cast<Object_08BE5BC0>(vector->begin), vector->end, frame.at(0u));
    const Ptr<Object_0897434C> old_block = pointer_cast<Object_0897434C>(vector->begin);
    if (old_block != 0u) gt_libc_free(game, old_block);
    vector->capacity = block + bytes;
    vector->end = pointer_cast<Object_08BECEAC_2>(back);
    vector->begin = pointer_cast<Object_089A0774>(block);
}

GT_FUNCTION(0x08BE6CC4u, func_08BE6CC4, Void, (Game &game, u32 source, Ptr<Object_08BE5EA0_1> end, u32 out)) {
    constexpr u32 kRecord = 0x28u;
    constexpr u32 kVtable = methods_08CCE6E0;
    if (source == end) {
        return;
    }
    for (;;) {
        if (out != 0u) {
            const u32 word_4 = word(game, source + 0x4u);
            const u32 word_8 = word(game, source + 0x8u);
            const u32 words_c_to_1c[5] = {word(game, source + 0xCu), word(game, source + 0x10u), word(game, source + 0x14u),
                                          word(game, source + 0x18u), word(game, source + 0x1Cu)};
            put(game, out + 0x4u, word_4);
            put(game, out + 0x8u, word_8);
            for (u32 i = 0u; i < 5u; ++i) put(game, out + 0xCu + 4u * i, words_c_to_1c[i]);
            const u32 tail_24 = word(game, source + 0x24u);
            const u32 tail_20 = word(game, source + 0x20u);
            put(game, out, kVtable);
            put(game, out + 0x20u, tail_20);
            put(game, out + 0x24u, tail_24);
        }
        source += kRecord;
        out += kRecord;
        if (source == end) break;
    }
}

//REG HOT116(0x08BE6708u, fill_insert_records, Word);
// fill_insert_elements(vector, position, count, value): the libstdc++ vector<40-byte element>::insert(position, count, value) for an element
// {vtable word +0 (0x08CCE6E0), words +4 / +8, five floats +0xC..+0x1C, words +0x20 / +0x24}. Nothing when count == 0. With room: the
// value is copied to a frame element (frame +0xC); the elements after the position move up by count (func_08BE6B5C for the
// tail, then word / float copies backwards, without the vtable word) or, when fewer follow, construct_40byte_record_copies / func_08BE6CC4;
// fill_40_byte_records fills; the frame element's vtable word is rewritten and it is destroyed (func_089D6684). Full: size + max(size,
// count) elements (maximum 0x06666666, throw_length_error(0x08CA2338) beyond; allocate_memory allocates), copy_40_byte_range_returning_end / fill_40_byte_record_copies /
// copy_40_byte_range_returning_end build the new range, destroy_scalar_interpolator_elements destroys the old one, free_memory frees it and begin / end / capacity are
// updated.
GT_FUNCTION(0x08BE6DB8u, fill_insert_elements, Void, (Game &game, Ptr<Object_08BE5A78> vector, Ptr<Object_08BE5DC0_2> position, u32 count, Ptr<Object_089D76A8> value)) {
    GT_FRAME(0x80u);
    GT_LOCAL(u32, local_40, 0x40u);
    constexpr u32 kVtable = methods_08CCE6E0;
    local_40 = count;
    if (count == 0u) return;
    const Ptr<Object_08BE5EA0_1> end = pointer_cast<Object_08BE5EA0_1>(vector->end);
    const u32 room = static_cast<u32>(signed_of(vector->capacity - end) >> 3) * 0xCCCCCCCDu;
    if (!(room < count)) {
        const u32 before = static_cast<u32>(signed_of(end - position) >> 3);
        const u32 after = before * 0xCCCCCCCDu;
        const u32 temp = frame.at(0xCu);
        put(game, temp + 4u, value->element[0u].f4[0u]);
        put(game, temp + 8u, value->element[0u].f4[1u]);
        for (u32 offset = 0xCu; offset <= 0x24u; offset += 4u) put(game, temp + offset, word(game, value + offset));
        put(game, temp, kVtable);
        if (count < after) {
            const u32 bytes = count * 40u;
            func_08BE6B5C(game, end - bytes, end, pointer_cast<Object_08BE6B5C_2>(end));
            const Ptr<Object_08BE6DB8_source> source_end = end - bytes;
            const u32 middle = static_cast<u32>(signed_of(source_end - position) >> 3) * 0xCCCCCCCDu;
            vector->end = vector->end + bytes;
            if (signed_of(middle) > 0) {
                u32 source = source_end;
                u32 destination = end;
                for (u32 index = 0u; index != middle; ++index) {
                    source -= 0x28u;
                    destination -= 0x28u;
                    u32 words[9];
                    for (u32 k = 0u; k < 9u; ++k) words[k] = Ptr<Object_08BE6DB8_source>(source)->f4[k];
                    for (u32 k = 0u; k < 9u; ++k) Ptr<Object_08BE5EA0_1>(destination)->f4[k] = words[k];
                }
            }
            fill_40_byte_records(game, position, position + bytes, temp);
        } else {
            construct_40byte_record_copies(game, pointer_cast<Object_08BE6D44>(end), count - after, temp);
            const Ptr<Object_08BE5EA0_1> new_end = vector->end + (count - after) * 40u;
            vector->end = pointer_cast<Object_08BECEAC_2>(new_end);
            func_08BE6CC4(game, position, end, new_end);
            vector->end = vector->end + (before << 3);
            fill_40_byte_records(game, position, end, temp);
        }
        put(game, temp, kVtable);
        func_089D6684(game, temp);
        return;
    }
    const Ptr<Object_08BE6BD4_2> begin = pointer_cast<Object_08BE6BD4_2>(vector->begin);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 3) * 0xCCCCCCCDu;
    put(game, frame.at(8u), size);
    if (0x06666666u - size < count) throw_length_error(game, text_08CA2338);
    const u32 grow = size < count ? count : size;
    const u32 total = size + grow;
    u32 bytes = 0xFFFFFFF0u;
    if (!(total < size)) bytes = total * 40u;
    const Ptr<Object_08BE6BD4_2> block = allocate_memory(game, bytes, 4u);
    const Ptr<Object_08BE6BD4_2> front = copy_40_byte_range_returning_end(game, pointer_cast<Object_08BE5DC0_2>(vector->begin), position, block);
    fill_40_byte_record_copies(game, front, count, value);
    const Ptr<Object_08BE5EA0_1> back = copy_40_byte_range_returning_end(game, position, vector->end, front + count * 40u);
    destroy_scalar_interpolator_elements(game, pointer_cast<Object_08BE5C0C>(vector->begin), vector->end, frame.at(0u));
    const Ptr<Object_08BE6BD4_2> old_block = pointer_cast<Object_08BE6BD4_2>(vector->begin);
    if (old_block != 0u) free_memory(game, old_block);
    vector->capacity = block + bytes;
    vector->end = pointer_cast<Object_08BECEAC_2>(back);
    vector->begin = pointer_cast<Object_089A0774>(block);
}

GT_FUNCTION(0x08BE71FCu, Class_08CCD5D8_destroy, Word, (Game &game, Ptr<Object_08BE4C7C> self)) {
    self->method_table = methods_08CCD5D8;
    return func_08A72654(game, address_of(self->method_table));
}

GT_FUNCTION(0x08BE720Cu, Class_08CCD5D8_destroy_and_free, Void, (Game &game, Ptr<Object_08BE4C7C> self)) {
    self->method_table = methods_08CCD5D8;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A72654u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BE7248u, Class_08CCD598_destroy, Word, (Game &game, Ptr<Object_08BE4CA4> self)) {
    self->method_table = methods_08CCD598;
    return func_08A72654(game, address_of(self->method_table));
}

GT_FUNCTION(0x08BE7258u, Class_08CCD598_destroy_and_free, Void, (Game &game, Ptr<Object_08BE4CA4> self)) {
    self->method_table = methods_08CCD598;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A72654u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BE7294u, mButtonEvent_destroy, Word, (Game &game, Ptr<mButtonEvent> self)) {
    self->method_table = methods_of_mButtonEvent;
    return mWidgetEvent_destroy_2(game, pointer_cast<Object_08965984>(self));
}

GT_FUNCTION(0x08BE72A4u, mButtonEvent_destroy_and_free, Void, (Game &game, Ptr<mButtonEvent> self)) {
    self->method_table = methods_of_mButtonEvent;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08965A3Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BE731Cu, mCrossingEvent_destroy, Word, (Game &game, Ptr<mCrossingEvent> self)) {
    self->method_table = methods_of_mCrossingEvent;
    return mWidgetEvent_destroy_2(game, pointer_cast<Object_08965984>(self));
}

GT_FUNCTION(0x08BE732Cu, mCrossingEvent_destroy_and_free, Void, (Game &game, Ptr<mCrossingEvent> self)) {
    self->method_table = methods_of_mCrossingEvent;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08965A3Cu, {self});
    }
    free_memory(game, self);
}

// Thunk: adjusts this by -0x38.
GT_FUNCTION(0x08BE7368u, mFadeActor_destroy_from_part, Word, (Game &game, u32 self)) {
    return mFadeActor_destroy(game, self - 0x38u);
}

// Destructor: leaves the base's tables and destroys the base.
GT_FUNCTION(0x08BE7370u, mFadeActor_destroy, Word, (Game &game, Ptr<mFadeActor> self)) {
    self->secondary_method_table = methods_08CC800C;
    self->method_table = pointer_cast<Object_089F6270_table>(methods_of_mFadeActor);
    return mActor_destroy_2(game, pointer_cast<mActor>(self));
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BE738Cu, mFadeActor_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mFadeActor_destroy_and_free(game, self - 0x38u);
}

// Thunk (this - 0x38) of a destructor: vtables, base destructor, then release of 0xA0 bytes.
GT_FUNCTION(0x08BE7394u, mFadeActor_destroy_and_free, Void, (Game &game, Ptr<mFadeActor> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = pointer_cast<Object_089F6270_table>(methods_of_mFadeActor);
        self->secondary_method_table = methods_08CC800C;
        mActor_destroy_2(game, pointer_cast<mActor>(self));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BE7420u, mKeyEvent_destroy_and_free, Void, (Game &game, Ptr<mKeyEvent> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mKeyEvent;
        const u32 member = self->f24;
        if (member != 0u) gt_core_object_release_weak(game, member);
        mWidgetEvent_destroy_2(game, pointer_cast<Object_08965984>(self));
    }
    free_memory(game, self);
}

// mKeyReleaseEvent_destroy_and_free(this): vtable 0x08CC9628, the weak release of this[9] when set (gt_core_object_release_weak), mWidgetEvent_destroy_2(this), the free of 60 bytes.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): this[9] == 0 (no weak release).
GT_FUNCTION(0x08BE7474u, mKeyReleaseEvent_destroy_and_free, Void, (Game &game, Ptr<mKeyReleaseEvent> self)) {
    const u32 held = self->f24;
    self->method_table = methods_of_mKeyEvent;
    {
        GT_FRAME(0x10u);
        if (held != 0u) (void)gt_core_object_release_weak(game, held);
        (void)mWidgetEvent_destroy_2(game, pointer_cast<Object_08965984>(self));
    }
    free_memory(game, self);
}

// mLeaveEvent_destroy_and_free(this): vtable 0x08CC75A8, mWidgetEvent_destroy_2(this), the free of 36 bytes.
GT_FUNCTION(0x08BE74C8u, mLeaveEvent_destroy_and_free, Void, (Game &game, Ptr<mLeaveEvent> self)) {
    self->method_table = methods_of_mCrossingEvent;
    {
        GT_FRAME(0x10u);
        (void)mWidgetEvent_destroy_2(game, pointer_cast<Object_08965984>(self));
    }
    free_memory(game, self);
}

// Thunk: adjusts this by -0x38.
GT_FUNCTION(0x08BE7504u, mMoveActor_destroy_from_part, Word, (Game &game, u32 self)) {
    return mMoveActor_destroy(game, self - 0x38u);
}

// Destructor: leaves the base's tables and destroys the base.
GT_FUNCTION(0x08BE750Cu, mMoveActor_destroy, Word, (Game &game, Ptr<mMoveActor> self)) {
    self->secondary_method_table = methods_08CCA54C;
    self->method_table = methods_of_mMoveActor;
    return mActor_destroy_2(game, pointer_cast<mActor>(self));
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BE7528u, mMoveActor_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mMoveActor_destroy_and_free(game, self - 0x38u);
}

// mFadeActor_destroy_and_free_from_part with other constants:
GT_FUNCTION(0x08BE7530u, mMoveActor_destroy_and_free, Void, (Game &game, Ptr<mMoveActor> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mMoveActor;
        self->secondary_method_table = methods_08CCA54C;
        mActor_destroy_2(game, pointer_cast<mActor>(self));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BE7578u, mProgress_destroy, Word, (Game &game, Ptr<mProgress> self)) {
    self->method_table = methods_of_mProgress;
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08BE7588u, mProgress_destroy_and_free, Void, (Game &game, Ptr<mProgress> self)) {
    self->method_table = methods_of_mProgress;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BE76E4u, mStream_destroy, Word, (Game &game, Ptr<mStream> self)) {
    self->method_table = methods_of_mStream;
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08BE76F4u, mStream_destroy_and_free, Void, (Game &game, Ptr<mStream> self)) {
    self->method_table = methods_of_mStream;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    free_memory(game, self);
}

// Copies the 0x20-byte record of `source` (words +4/+8, floats +0xC..+0x1C) into each 0x40-byte slot from `dest_begin` up to `dest_end`, then calls
// assign_element_vector_and_word on each half of the slot (+0x20 and +0x30 against the record's +0x20 and +0x30).
GT_FUNCTION(0x08BE7828u, fill_64byte_record_slots, Void, (Game &game, Ptr<Object_08BE7828> dest_begin, Ptr<Object_08BE7828_1> dest_end, Ptr<Object_08BE7828_2> source)) {
    GT_FRAME(0x20u);
    if (dest_end == dest_begin) return;
    u32 slot = dest_begin;
    do {
        const u32 word_4 = source->f4;
        const u32 word_8 = source->f8;
        const float value_c = source->fC;
        const float value_10 = source->f10;
        const float value_14 = source->f14;
        const float value_18 = source->f18;
        const float value_1c = source->f1C;
        put(game, slot + 4u, word_4);
        put(game, slot + 8u, word_8);
        put_float(game, slot + 0xCu, value_c);
        put_float(game, slot + 0x10u, value_10);
        put_float(game, slot + 0x14u, value_14);
        put_float(game, slot + 0x18u, value_18);
        put_float(game, slot + 0x1Cu, value_1c);
        assign_element_vector_and_word(game, slot + 0x20u, address_of(source->f20));
        assign_element_vector_and_word(game, slot + 0x30u, address_of(source->f30));
        slot += 0x40u;
    } while (dest_end != slot);
}

// 0x08BE78E8 (a0 = dst, a1 = count, a2 = source element): each destination element is 0x60 bytes. Non-null elements get the
// source's two words and five floats, the vtable 0x08CCFF88, then two 0x0896418C copies (at +0x20 and +0x40) with the words
// at +0x30 and +0x50 copied from the source.
GT_FUNCTION(0x08BE78E8u, construct_element_copies_3, Void, (Game &game, Ptr<Object_08BE78E8> dst, u32 count, Ptr<Object_08BE78E8_2> src)) {
    if (count == 0u) {
        return;
    }
    GT_FRAME(0x30u);
    const u32 vtable = methods_08CCFF88;
    u32 i = 0;
    do {
        const Ptr<Object_08BE78E8> element = dst;
        i += 1u;
        if (element != 0u) {
            element->f4 = src->f4;
            element->f8 = src->f8;
            element->fC = src->fC;
            element->f10 = src->f10;
            element->f14 = src->f14;
            element->f18 = src->f18;
            element->f1C = src->f1C;
            element->f0 = vtable;
            copy_vec4_over_default_2(game, element + 0x20u, src + 0x20u);
            element->f30 = src->f30;
            copy_vec4_over_default_2(game, element + 0x40u, src + 0x40u);
            element->f50 = src->f50;
        }
        ++dst;
    } while (i != count);
}

// 0x08BE7BDC (a0 = source records, a1 = their end, a2 = destination records, 0x60 bytes each): as 0x08BE79E4 (copy_record per record, null
// destinations skipped), but the source cursor lags one record behind the loop's own cursor. Returns the destination cursor after the last record.
GT_FUNCTION(0x08BE7BDCu, copy_lagging_60byte_record_range, Word, (Game &game, Ptr<Object_08BE7730> begin, u32 end, Ptr<Object_089D76A8> to)) {
    GT_FRAME(0x30u);
    if (begin != end) {
        Ptr<Object_08BE7730> from = begin;
        Ptr<Object_08BE7730> cursor = begin;
        do {
            ++cursor;
            if (to != 0u) {
                              u32 header[7];  // words +4 and +8, then the five floats +0xC..+0x1C, all read before the first write
                              for (unsigned i = 0; i < 7; ++i) header[i] = from->f4[i];
                              for (unsigned i = 0; i < 7; ++i) to->element[0u].f4[i] = header[i];
                              to->element[0u].f0 = methods_08CCFF88;
                              copy_vec4_over_default_2(game, to + 0x20u, from + 0x20u);
                              to->element[0u].f30 = from->f30;
                              copy_vec4_over_default_2(game, to + 0x40u, from + 0x40u);
                              const u32 last = from->last;
                              to->element[0u].f50 = last;
                          }
            from = cursor;
            ++to;
        } while (cursor != end);
    }
    return to;
}

// insert_60byte_element_copies(vector, position, count, value): the libstdc++ vector::insert(position, count, value) for 0x60-byte
// elements {constant word +0, words +4 / +8, five floats +0xC..+0x1C, a copyable sub-object at +0x20 (copied by
// copy_vec4_over_default_2 / assigned by Vector4_assign, then its word at +0x30), another at +0x40 (word at +0x50)}. Nothing for count 0.
// The value is first copied to a frame element (frame +0x10, constant 0x08CCFF88); with room (capacity - end >= count) the
// last `count` elements are moved up (move_last_60byte_records_up) and the middle ones assigned backwards, assign_60byte_record_range fills; with
// fewer than count after the position construct_element_copies_3 fills the overflow, move_60byte_tail moves the tail and assign_60byte_record_range
// fills the rest. Without room a block of size + max(size, count) elements (throw_length_error(0x08CA2338) beyond 0x02AAAAAA;
// allocate_memory allocates) takes the prefix (copy_lagging_60byte_record_range), the new elements (construct_60byte_new_elements) and the suffix
// (copy_lagging_60byte_record_range); the old range is destroyed (destroy_color_interpolator_elements), freed (free_memory) and begin / end / capacity updated.
// The frame element ends with func_089D6684(frame +0x10).
GT_FUNCTION(0x08BE7DCCu, insert_60byte_element_copies, Void, (Game &game, Ptr<Object_08BE6244> vector, Ptr<Object_08BE7730> position, u32 count, Ptr<Object_08BE7AE0_2> value)) {
    GT_FRAME(0xB0u);
    put(game, frame.at(0x70u), count);
    if (count == 0u) return;
    constexpr u32 kInverse = 0xAAAAAAABu;
    constexpr u32 kConstant = methods_08CCFF88;
    const u32 temp = frame.at(0x10u);
    const Ptr<Object_08BE7730_1> end_in = vector->end;
    const u32 room = static_cast<u32>(signed_of(vector->capacity - end_in) >> 5) * kInverse;
    if (!(room < count)) {
        const u32 word4 = value->f4;
        const u32 word8 = value->f8;
        u32 floats[5];
        for (u32 index = 0u; index < 5u; ++index) floats[index] = value->fC[index];
        const Ptr<Object_08BE7DCC_first> first = address_of(value->f20);
        const Ptr<Object_08BE7DCC_second> second = address_of(value->f40);
        put(game, frame.at(0x14u), word4);
        put(game, frame.at(0x18u), word8);
        for (u32 index = 0u; index < 5u; ++index) put(game, frame.at(0x1Cu) + index * 4u, floats[index]);
        put(game, temp, kConstant);
        copy_vec4_over_default_2(game, frame.at(0x30u), first);
        put(game, frame.at(0x40u), first->f10);
        copy_vec4_over_default_2(game, frame.at(0x50u), second);
        const Ptr<Object_08BE7730_1> end = vector->end;
        put(game, frame.at(0x60u), second->f10);
        const u32 after_raw = static_cast<u32>(signed_of(end - position) >> 5);
        const u32 after = after_raw * kInverse;
        u32 destination = end;
        if (count < after) {
            const u32 bytes = count * 0x60u;
            move_last_60byte_records_up(game, end - bytes, end, end);
            const Ptr<Object_08BE7DCC_from> source_end = end - bytes;
            const u32 middle = static_cast<u32>(signed_of(source_end - position) >> 5) * kInverse;
            vector->end = vector->end + bytes;
            Ptr<Object_08BE7DCC_from> source = source_end;
            if (signed_of(middle) > 0) {
                for (u32 index = 0u; index != middle; ++index) {
                    const Ptr<Object_08BE7DCC_from> from = source - 0x60u;
                    const u32 word4_in = from->f4;
                    const u32 word8_in = from->f8;
                    u32 moved[5];
                    for (u32 k = 0u; k < 5u; ++k) moved[k] = from->fC[k];
                    destination -= 0x60u;
                    const Ptr<Object_08BE7DCC_sub_to> sub_to = destination + 0x20u;
                    const Ptr<Object_08BE7DCC_sub_from> sub_from = address_of(from->f20);
                    put(game, destination + 4u, word4_in);
                    source = from;
                    put(game, destination + 8u, word8_in);
                    for (u32 k = 0u; k < 5u; ++k) put(game, destination + 0xCu + k * 4u, moved[k]);
                    if (sub_to != sub_from) {
                        Vector4_assign(game, sub_to, sub_from);
                        sub_to->f10 = sub_from->f10;
                    }
                    const Ptr<Object_08BE7DCC_sub2_from> sub2_from = address_of(from->f40);
                    const Ptr<Object_08BE7DCC_sub2_to> sub2_to = destination + 0x40u;
                    if (sub2_to != sub2_from) {
                        Vector4_assign(game, sub2_to, sub2_from);
                        sub2_to->f10 = sub2_from->f10;
                    }
                }
            }
            assign_60byte_record_range(game, position, position + count * 0x60u, temp);
        } else {
            construct_element_copies_3(game, pointer_cast<Object_08BE78E8>(end), count - after, temp);
            const Ptr<Object_08BE7730_1> new_end = vector->end + (count - after) * 0x60u;
            vector->end = new_end;
            move_60byte_tail(game, position, end, new_end);
            vector->end = vector->end + (after_raw << 5);
            assign_60byte_record_range(game, position, end, temp);
        }
        put(game, temp, kConstant);
        func_089D6684(game, temp);
        return;
    }
    const Ptr<Object_08BE7730> begin = vector->begin;
    const u32 size = static_cast<u32>(signed_of(end_in - begin) >> 5) * kInverse;
    put(game, frame.at(8u), size);
    if (0x02AAAAAAu - size < count) throw_length_error(game, text_08CA2338);
    const u32 larger = size < count ? count : size;
    const u32 total = size + larger;
    u32 bytes = 0xFFFFFFC0u;
    if (!(total < size)) bytes = total * 0x60u;
    const Ptr<Object_08BE7730> block = allocate_memory(game, bytes, 4u);
    const Ptr<Object_089D76A8> front = copy_lagging_60byte_record_range(game, vector->begin, position, pointer_cast<Object_089D76A8>(block));
    construct_60byte_new_elements(game, front, word(game, frame.at(0x70u)), value);
    const Ptr<Object_08BE7730_1> back = copy_lagging_60byte_record_range(game, position, vector->end, front + word(game, frame.at(0x70u)) * 0x60u);
    destroy_color_interpolator_elements(game, pointer_cast<Object_08BE5C58>(vector->begin), vector->end, frame.at(0u));
    const Ptr<Object_08BE7730> old_begin = vector->begin;
    if (old_begin != 0u) free_memory(game, old_begin);
    vector->capacity = block + bytes;
    vector->end = back;
    vector->begin = block;
}

} // namespace gt::game
