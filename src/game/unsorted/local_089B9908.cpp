// Functions that share the helpers of this file.
#include "gt/globals/08CBC.hpp"
#include "gt/globals/08CCA.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08CD9.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Sets the vtables of self, calls Class_08CCEF10_destroy on its member at +0x64, and tail-calls mNode_destroy_2(self).
GT_FUNCTION(0x089B9908u, mNodeGroup_destroy_2, Word, (Game &game, Ptr<mNodeGroup> self)) {
    self->method_table = methods_of_mNodeGroup;
    self->secondary_method_table = methods_08CCA978;
    GT_FRAME(0x10u);
    Class_08CCEF10_destroy(game, address_of(self->child_list));
    frame.close();
    return mNode_destroy_2(game, pointer_cast<mNode>(self));
}

// Destroys the panel at self: sets its vtables, destroys six holders, releases three strings, and calls the base destructor.
// Returns what mColorFace_destroy_2 leaves in v0.
GT_FUNCTION(0x089E2430u, mImageFace_destroy_2, Word, (Game &game, Ptr<mImageFace> self)) {
    self->method_table = pointer_cast<Object_08966878_0>(methods_of_mImageFace);
    self->secondary_method_table = methods_08CBC71C;
    GT_FRAME(0x20u);
    for (const u32 member : {544u, 540u, 536u, 532u, 528u, 524u}) gt_core_holder_destroy(game, self + member);
    const u32 data428 = self->shadow_path;
    if (data428 - 12u != &g_empty_string_sentinel && static_cast<s32>(exchange_and_add(game, data428 - 4u, 0xFFFFFFFFu)) <= 0)
        String_free_block(game, data428 - 12u);
    const u32 data424 = self->emission_path;
    if (data424 - 12u != &g_empty_string_sentinel && static_cast<s32>(exchange_and_add(game, data424 - 4u, 0xFFFFFFFFu)) <= 0)
        String_free_block(game, data424 - 12u);
    const u32 data420 = self->image_path;
    if (data420 - 12u != &g_empty_string_sentinel && static_cast<s32>(exchange_and_add(game, data420 - 4u, 0xFFFFFFFFu)) <= 0)
        String_free_block(game, data420 - 12u);
    return mColorFace_destroy_2(game, pointer_cast<Object_089E1F4C>(self));
}

// Sets the vtables of self, tears down its members in order, and tail-calls destroy_base_object_and_members(self).
GT_FUNCTION(0x08B11D20u, destroy_named_object_members, Void, (Game &game, Ptr<Object_08B0CE24> self)) {
    self->method_table = methods_08CD7D60;
    put(game, self + 0xA0u, methods_08CD7E40);
    GT_FRAME(0x10u);
    func_08B2B910(game, self + 0x280u);
    LightMutex_delete_mutex(game, self + 0x1E0u);
    LightMutex_delete_mutex(game, self + 0x1B8u);
    func_08B0CEB4(game, self + 0xA0u);
    frame.close();
    destroy_base_object_and_members(game, pointer_cast<Object_08B11830>(self));
}

// Sets the vtables of self, calls func_08B1FD74 on its member at +0xA0, and tail-calls destroy_base_object_and_members(self).
GT_FUNCTION(0x08B17C78u, func_08B17C78, Void, (Game &game, Ptr<Object_08B179F0> self)) {
    self->method_table = methods_08CD91C8;
    self->record_link.method_table = methods_08CD7C98;
    GT_FRAME(0x10u);
    func_08B1FD74(game, address_of(self->record_link));
    frame.close();
    destroy_base_object_and_members(game, pointer_cast<Object_08B11830>(self));
}

// Sets the vtables of self, calls func_08B1FD74 on its member at +0x2C, and tail-calls LightMutex_delete_mutex(self + 4).
GT_FUNCTION(0x08B22AACu, destroy_member_and_light_mutex, Word, (Game &game, Ptr<Object_08B21AAC> self)) {
    self->method_table = methods_08CD9588;
    self->light_mutex.channel.waiters = pointer_cast<Object_08B34748_answer>(methods_08CD95A0);
    GT_FRAME(0x10u);
    func_08B1FD74(game, self + 0x2Cu);
    frame.close();
    return LightMutex_delete_mutex(game, self + 0x4u);
}

} // namespace gt::game
