// Structured rewrites of functions from 089B139C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CCA.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089B139C {

using namespace gt::game::structured;

namespace {

// Takes the vector {begin, end, capacity} at `vector` (leaving it empty), runs 0x08BF8B48 on its elements and frees its block.
// The three words are kept at `copy` on the stack across the call; `scratch` is the stack byte 0x08BF8B48 is given.
static void empty_vector_569(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 copy, u32 scratch) {
    const u32 begin = word(rt, vector);
    const u32 end = word(rt, vector + 4u);
    const u32 capacity = word(rt, vector + 8u);
    put(rt, vector, 0u);
    put(rt, vector + 4u, 0u);
    put(rt, vector + 8u, 0u);
    put(rt, copy, begin);
    put(rt, copy + 8u, capacity);
    put(rt, copy + 4u, end);
    give(ctx, begin);
    call(rt, ctx, 0x08BF8B48u, {begin, end, scratch, capacity});
    const u32 block = word(rt, copy);
    const s32 size = signed_of(word(rt, copy + 8u) - block);
    give(ctx, block);
    if (block != 0u) call(rt, ctx, 0x08A5BC54u, {block, static_cast<u32>(size >> 2) * 4u, 4u});
}

} // namespace

} // namespace st_089B139C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089B139C;

// Teardown of `self`: tells the object at +0xBC (virtual +0x164), then empties and frees the vectors at +0x18, +0x24 and +0x30.
GT_FUNCTION(0x089B139Cu, mRenderContext_clear_and_free_lists, Void, (Game &game, Ptr<mRenderContext> self)) {
    GT_FRAME(0x40u);
    const u32 object = self->fBC;
    if (object != 0u) call_virtual(game, object, 0x164u, {object, self});
    empty_vector_569(game.rt, game.ctx, self + 0x18u, frame.at(0x1Cu), frame.at(2u));
    empty_vector_569(game.rt, game.ctx, self + 0x24u, frame.at(0x10u), frame.at(1u));
    empty_vector_569(game.rt, game.ctx, self + 0x30u, frame.at(4u), frame.at(0u));
}

// Resets `self`: runs 0x089B17AC on it, then six member resets, each with a zero argument (the last one as a tail call).
GT_FUNCTION(0x089B17B8u, clear_widget_references, Void, (Game &game, Ptr<Object_08809BB0_1> self)) {
    {
        GT_FRAME(0x10u);
        func_089B17AC(game, self);
        replace_held_object_2(game, self, 0u);
        set_topmost_focused_widget(game, self, 0u);
        replace_flagged_weak_object(game, self, 0u);
        set_locked_weak_reference(game, self, 0u);
        set_widget_focus_locked(game, self, 0u);
    }
    set_grabbed_widget(game, self, 0u);
}

// Refreshes the float at object+0x234 from the handle at +0x22C (0 without one; +0x230 picks the getter), then passes it on
// with 1.0 to 0x08968F20 and, as two rows, to 0x089E0550; finishes with 0x089E0620(object, a1).
GT_FUNCTION(0x089B48E0u, mProgressFace_update_progress_geometry, Word, (Game &game, Ptr<Object_08968ED8> object, Ptr<Object_08809BB0_1> option)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08968F20_1, local_0, 0u);
    GT_LOCAL(Object_089E0550_2, local_8, 8u);
    GT_LOCAL(Object_089E0550_2, local_10, 0x10u);
    const u32 handle = object->core_handle;
    if (handle == 0u) {
        object->f234 = 0.0f;
    } else {
        const u32 flag = u8_at(game, object + 0x230u);
        low_word_before(game, flag);
        const float fetched = call_address(game, flag != 0u ? 0x08A38BE0u : 0x08A38C1Cu, {handle}).f0;
        object->f234 = fetched;
    }
    local_0.scale_x = bits_of(object->f234);
    local_0.f4 = bits_of(1.0f);
    mWidget_set_scale(game, object, &local_0);
    const float value = object->f234;
    local_10.first_coordinate = value;
    local_8.first_coordinate = value;
    local_10.second_coordinate = 1.0f;
    bits(local_8.second_coordinate) = 0u;
    set_corner_coords(game, pointer_cast<mImageFace>(object), 1u, &local_8);
    set_corner_coords(game, pointer_cast<mImageFace>(object), 2u, &local_10);
    return mImageFace_update_pending_textures(game, object, option);
}

// Sets the smart pointer at self+0x22C from `record` (a1): builds a temporary one (from 0x08CF6ED8 when the record's first
// word is 0), stores it in the member and destroys the temporary.
GT_FUNCTION(0x089B49ACu, mProgressFace_set_progress, Word, (Game &game, u32 self, Ptr<Object_089B49AC_1> record)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temporary, 0u);
    const u32 member = self + 0x22Cu;
    const u32 first_word = record->f0;
    if (first_word == 0u) func_08A39198(game, &temporary, &g_empty_holder);
    else mProgress_holder_from_2(game, &temporary, record);
    if (member != address_of(temporary)) gt_core_holder_reset(game, member, temporary);
    return gt_core_holder_destroy(game, &temporary);
}

// Forwards to the virtual function at slot +0x19C of the object.
GT_FUNCTION(0x089B5088u, func_089B5088, Word, (Game &game, Ptr<Object_089B5008> object)) {
    const Ptr<Object_089B5088_vtable> vtable = object->method_table;
    low_word_before(game, vtable);
    return call_address(game, vtable->f19C, {object}).v0;
}

// Walks the object chain of `self` (+0x124, then +0xF4, then 0x08968A38), numbering the objects without flag 0x1000 at +0xE0.
// Returns the first number that reaches `limit` (a1), or -1 when the chain ends first.
GT_FUNCTION(0x089B5BD8u, find_unflagged_index_from, Word, (Game &game, Ptr<Object_0896F9DC> self, s32 limit)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08808D54> head = self->child_list;
    if (head != 0u) {
        Ptr<Object_08808D54> object = head->child_list.fC;
        s32 index = 0;
        while (object != 0u) {
            const u32 flag = object->state_flags & 0x1000u;
            if (flag == 0u) {
                if (index >= limit) {
                    return static_cast<u32>(index);
                }
                ++index;
            }
            object = func_08968A38(game, object);
        }
    }
    return 0xFFFFFFFFu;
}

// The position of `target` (a1) among the objects of `self`'s chain without flag 0x1000 at +0xE0 (the walk of 0x089B5BD8).
// If it is not found, the position of the last counted one; -1 when the chain is empty.
GT_FUNCTION(0x089B5CD4u, get_unflagged_child_index, Word, (Game &game, Ptr<Object_0896F9DC> self, u32 target)) {
    GT_FRAME(0x10u);
    s32 index = -1;
    const Ptr<Object_08808D54> head = self->child_list;
    if (head != 0u) {
        Ptr<Object_08808D54> object = head->child_list.fC;
        while (object != 0u) {
            const u32 flag = object->state_flags & 0x1000u;
            if (flag == 0u) {
                ++index;
                if (object == target) break;
            }
            object = func_08968A38(game, object);
        }
    }
    return static_cast<u32>(index);
}

// Asks 0x089B5D48(menu, limit) for a value and hands it, by address, to 0x08969188(object, ...); 0x08CF6ED8 stands in when it is 0.
// Returns the object (a0).
GT_FUNCTION(0x089B5DB4u, get_child_holder_at, Void, (Game &game, Ptr<u32> object, Ptr<Object_0896F9DC> menu, u32 limit)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08808D54> found = get_unflagged_child_at(game, menu, limit);
    if (found != 0u) {
        put(game, frame.at(0u), found);
        func_08969188(game, object, frame.at(0u));
    } else {
        func_08969188(game, object, &g_empty_holder);
    }
}

// Destructor: sets the vtables at +0 and +0x38, destroys the smart pointers at +0x134, +0x130 and +0x12C, then the base
// destructor 0x089A29E4.
GT_FUNCTION(0x089B7124u, mOptionMenu_destroy_2, Word, (Game &game, Ptr<Object_0896F9DC> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mOptionMenu;
        self->secondary_method_table = methods_08CCAE6C;
        gt_core_holder_destroy(game, self + 0x134u);
        gt_core_holder_destroy(game, self + 0x130u);
        gt_core_holder_destroy(game, address_of(self->holder));
    }
    return mSBox_destroy_2(game, pointer_cast<mSBox>(self));
}

// Constructor: the base 0x089BB804, the vtables at +0 and +0x38, then 0x089B883C(self + 0x64, self).
GT_FUNCTION(0x089B92E8u, mNodeGroup_construct_2, Word, (Game &game, Ptr<mNodeGroup> self)) {
    {
        GT_FRAME(0x10u);
        mNode_construct(game, pointer_cast<mNode>(self));
        self->method_table = methods_of_mNodeGroup;
        self->secondary_method_table = methods_08CCA978;
    }
    return Class_08CCEF10_construct_2(game, address_of(self->child_list), pointer_cast<Object_08808D54>(self));
}

// Constructor (same code as 0x089B92E8): the base 0x089BB804, the vtables at +0 and +0x38, then 0x089B883C(self + 0x64, self).
GT_FUNCTION(0x089B932Cu, mNodeGroup_construct, Void, (Game &game, Ptr<mNodeGroup> self)) {
    {
        GT_FRAME(0x10u);
        mNode_construct(game, pointer_cast<mNode>(self));
        self->method_table = methods_of_mNodeGroup;
        self->secondary_method_table = methods_08CCA978;
    }
    Class_08CCEF10_construct_2(game, address_of(self->child_list), pointer_cast<Object_08808D54>(self));
}

} // namespace gt::game
