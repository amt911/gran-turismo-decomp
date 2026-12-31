// Structured rewrites of functions from 0898D3DC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA3.hpp"
#include "gt/globals/08CBC.hpp"
#include "gt/globals/08CC8.hpp"
#include "gt/globals/08CC9.hpp"
#include "gt/globals/08CCC.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/0882.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Constructor of an object (a0 = self): runs the base constructor, installs the vtables and embedded members, and
// finishes with the 0x0896A9C4 initialiser given a {256.0, 24.0} float pair in the frame.
GT_FUNCTION(0x0898D3DCu, mTextFace_construct_2, Void, (Game &game, Ptr<Object_08969B48> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    mWidget_construct_2(game, pointer_cast<mWidget>(self));
    self->method_table = methods_of_mTextFace;
    self->f38.method_table = pointer_cast<Object_0897D5D0_0>(methods_08CBC26C);
    Class_08CCE158_construct_2(game, self + 0xF0u);
    create_string_holder(game, address_of(self->name_string));
    self->text = &g_empty_string_table;
    self->f1E4 = 0u;
    put8(game, self + 0x1E8u, 0u);
    put8(game, self + 0x1E9u, 0u);
    put8(game, self + 0x1EAu, 0u);
    put8(game, self + 0x1EBu, 0u);
    put(game, self + 0x1ECu, 0u);
    self->timer = 0.0f;
    local_4 = 256.0f;
    local_0 = 24.0f;
    set_bounds_2(game, pointer_cast<Object_08808D54>(self), 0u, 0u, &local_4, &local_0);
}

// Looks up an object through the frame's smart pointer (0x0898E170), copies the two floats at object+0x170 into
// object+0x1EC, then destroys the pointer; the missing object is reported to 0x08A5BB7C.
GT_FUNCTION(0x0898E210u, MTextBoxFace_resetScale, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mTextBoxFace_holder_from(game, address_of(local_0), source);
    const Ptr<Object_0898E210_object> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0898E210_base> base = address_of(object->f130);
    const u32 first = base->f40;
    const u32 second = base->f44;
    base->fBC = first;
    base->fC0 = second;
    return gt_core_holder_destroy(game, &local_0);
}

// When a2 > 0, looks up an object through the frame's smart pointer (0x0898E170), hands it with a3 to 0x0898E268
// (reporting a null one to 0x08A5BB7C) and destroys the pointer.
GT_FUNCTION(0x0898E2F4u, assign_text_from_source, Void, (Game &game, u32, u32 source, u32 count, u32 extra)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (static_cast<s32>(count) <= 0) return;
    mTextBoxFace_holder_from(game, address_of(local_0), source);
    const u32 object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    assign_string_or_default(game, object, extra);
    gt_core_holder_destroy(game, &local_0);
}

// Constructor of an object (a0 = self): builds the callback list in the frame, allocates a 0x38-byte object and
// attaches it to self, then registers five (name, callback) pairs on self's holder; returns self.
GT_FUNCTION(0x08991490u, construct_and_register_methods, Void, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    Symbol_from_text(game, &local_0, text_08CA3F0C);
    const Ptr<hModule> object = allocate_memory(game, 0x38u, 4u);
    hModule_construct(game, object, &local_0.symbol);
    put(game, frame.at(0x4u), object);
    Holder_copy(game, self, frame.at(0x4u));
    Symbol_release(game, &local_0.symbol);
    struct Pair {
        u32 name;
        u32 callback;
    };
    static constexpr Pair pairs[] = {{text_08CA3F20, 0x08A11E08u}, {text_08CA3F28, 0x08A11E10u},
                                     {text_08CA3F2C, 0x08A11E18u}, {text_08CA3F34, 0x08A11E20u},
                                     {text_08CA3F44, 0x08A11E28u}};
    for (const Pair &pair : pairs) {
        const Ptr<Object_08A8220C> holder = *self;
        if (holder == 0u) gt_core_null_object_check(game);
        register_named_method(game, pointer_cast<Object_08808D54>(holder), pair.name, pair.callback);
    }
}

// Constructor (a0 = self): calls 0x089FF16C, sets the vtables 0x08CCC310 at +0 and 0x08CCC4F0 at +0x38, clears
// +0x9C and +0xA0.
GT_FUNCTION(0x08991B10u, mSequenceActor_construct_2, Word, (Game &game, Ptr<mSequenceActor> self)) {
    GT_FRAME(0x10u);
    mCompositeActor_construct(game, pointer_cast<mCompositeActor>(self));
    self->method_table = methods_of_mSequenceActor;
    self->secondary_method_table = methods_08CCC4F0;
    self->current_index = 0u;
    self->current_child = 0u;
    return methods_of_mSequenceActor;
}

// Constructor (a0 = self): calls 0x089FF16C, sets the vtables 0x08CCC310 at +0 and 0x08CCC4F0 at +0x38, clears
// +0x9C and +0xA0.
GT_FUNCTION(0x08991B54u, mSequenceActor_construct, Void, (Game &game, Ptr<mSequenceActor> self)) {
    GT_FRAME(0x10u);
    mCompositeActor_construct(game, pointer_cast<mCompositeActor>(self));
    self->method_table = methods_of_mSequenceActor;
    self->secondary_method_table = methods_08CCC4F0;
    self->current_index = 0u;
    self->current_child = 0u;
}

// Destructor (a0 = self): sets the vtables 0x08CCC098 / 0x08CCC2F0, releases the weak references at +0x130 and
// +0x12C when set, then tail-calls 0x08A0DD40.
GT_FUNCTION(0x0899315Cu, mScrolledWindow_destroy, Word, (Game &game, Ptr<Object_08965BE0> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = pointer_cast<Object_08965BE0_0>(methods_of_mScrolledWindow);
        self->second_method_table = methods_08CCC2F0;
        const u32 first = self->first_weak_ref;
        if (first != 0u) gt_core_object_release_weak(game, first);
        const u32 second = self->second_weak_ref;
        if (second != 0u) gt_core_object_release_weak(game, second);
    }
    return mBox_destroy_2(game, pointer_cast<mBox>(self));
}

// Under the heap lock, returns the node at self+0x144 when it is set and its word at +4 is nonzero, else 0.
GT_FUNCTION(0x08993668u, get_valid_node, Word, (Game &game, Ptr<Object_08966DA4> self)) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, &g_scrollbar_node_mutex);
    const Ptr<Object_08993668_result> node = pointer_cast<Object_08993668_result>(self->column_flags.begin);
    Ptr<Object_08993668_result> result = 0u;
    if (node != 0u && node->is_valid != 0u) result = node;
    gt_libc_page_heap_heap_unlock(game, &g_scrollbar_node_mutex);
    return result;
}

// Destructor (a0 = self): sets the vtables 0x08CC89D0 / 0x08CC8C28, releases the weak reference at +0x144 when set,
// then tail-calls 0x08A0DD40.
GT_FUNCTION(0x08993F1Cu, mScrollbar_destroy, Word, (Game &game, Ptr<mScrollbar> self)) {
    {
        GT_FRAME(0x10u);
        const u32 member = self->f144;
        self->method_table = methods_of_mScrollbar;
        self->second_method_table = methods_08CC8C28;
        if (member != 0u) gt_core_object_release_weak(game, member);
    }
    return mBox_destroy_2(game, pointer_cast<mBox>(self));
}

// Constructor (a0 = self): calls 0x08A02B98, sets the vtable word 0x08CC8EC0 at +0 and 0x08CC9118 at +0x38, then
// runs 0x08A0EB5C on self+0x118 and tail-calls it on self+0x11C, both with 0x08CF6ED8.
GT_FUNCTION(0x08994660u, mScrollable_construct, Void, (Game &game, Ptr<mScrollable> self)) {
    {
        GT_FRAME(0x10u);
        mComposite_construct_2(game, pointer_cast<mComposite>(self));
        self->method_table = methods_of_mScrollable;
        self->second_method_table = methods_08CC9118;
        func_08A0EB5C(game, address_of(self->holder), &g_empty_holder);
    }
    func_08A0EB5C(game, self + 0x11Cu, &g_empty_holder);
}

} // namespace gt::game
