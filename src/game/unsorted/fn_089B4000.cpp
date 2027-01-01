// Functions from 089B4000 on, in address order.
#include "gt/globals/08CA5.hpp"
#include "gt/globals/08CBB.hpp"
#include "gt/globals/08CCA.hpp"
#include "gt/globals/08CCB.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFC.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// 0x089B4008 (a0 = the object): the vtables 0x08CBB320 at *this and 0x08CBB578 at +0x38, 0x08B48804(this + 0x120),
// 0x08A5B9EC(this + 0x11C), the block at +0x118 released, then 0x08A0298C(this).
GT_FUNCTION(0x089B4008u, mProject_destroy_2, Word, (Game &game, Ptr<Object_089B3448> self)) {
    GT_FRAME(0x20u);
    self->method_table = pointer_cast<Object_089B3448_0>(methods_of_mProject);
    self->second_method_table = methods_08CBB578;
    func_08B48804(game, self + 0x120u);
    gt_core_holder_destroy(game, self + 0x11Cu);
    {
        const u32 block = self->string;
        const u32 inner = block - 0xCu;
        if (inner != &g_empty_string_sentinel) {
            const u32 reference = exchange_and_add(game, block - 4u, 0xFFFFFFFFu);
            if (static_cast<s32>(reference) <= 0) String_free_block(game, inner);
        }
    }
    return mComposite_destroy_2(game, pointer_cast<mComposite>(self));
}

GT_FUNCTION(0x089B4108u, mProject_new_object, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<Object_089B3448> object = allocate_memory(game, 0x130u, 0x4u);
    mProject_construct(game, object);
    put(game, frame.at(0u), object);
    func_08A013D0(game, out, frame.at(0u));
}

GT_FUNCTION(0x089B4158u, mProject_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mProject_new_object(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x089B4198u, mProject_new_object_2, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const u32 block = frame.at(0u);
    const Ptr<Object_089B3448> object = allocate_memory(game, 0x130u, 4u);
    mProject_construct(game, object);
    put(game, block, object);
    return func_08A013D0(game, out, block);
}

// 0x089B41E8 (a0 = this): 0x08A02B98(this), vtable 0x08CBB320, the second table at +0x38 = 0x08CBB578, +0x118 =
// 0x08D74FDC, the member at +0x11C built by 0x08A03794(self + 0x11C, 0x08CF6ED8), +0x120 by 0x08B487AC, then bit 3 of the
// word at +0x60 is set. v0 = that word.
GT_FUNCTION(0x089B41E8u, mProject_construct_2, Word, (Game &game, Ptr<Object_089B3448> self)) {
    GT_FRAME(0x10u);
    mComposite_construct_2(game, pointer_cast<mComposite>(self));
    self->method_table = pointer_cast<Object_089B3448_0>(methods_of_mProject);
    self->second_method_table = methods_08CBB578;
    self->string = &g_empty_string_table;
    func_08A03794(game, self + 0x11Cu, &g_empty_holder);
    func_08B487AC(game, self + 0x120u);
    const u32 flags = self->flags | 8u;
    self->flags = flags;
    return flags;
}

GT_FUNCTION(0x089B437Cu, func_089B437C, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_project_property_map(game);
    }
    func_089B4258(game, object);
}

// 0x089B44E4
GT_FUNCTION(0x089B44E4u, load_localized_sibling_file, Void, (Game &game, Ptr<Object_089B3448> self)) {
    GT_FRAME(0xA0u);
    GT_LOCAL(u32, text, 4u);
    const u32 buffer = frame.at(0x8u);
    get_string_member(game, address_of(text), self);
    u32 rep = text;
    if (word(game, rep - 0xCu) != 0u) {
        const u32 slash = find_last_char_2(game, &text, 0x2Fu, 0xFFFFFFFFu);
        if (slash != 0xFFFFFFFFu) {
            const u32 length = word(game, text - 0xCu);
            if (length < slash) throw_out_of_range(game, text_08CA56E8);
            mutate_string_gap(game, pointer_cast<Object_08B8634C>(&text), slash, length - slash, 0u);
        }
        const u32 formatted = get_language_code(game, g_language_setting->language_index);
        gt_libc_snprintf(game, buffer, 0x80u, text_08CA56FC, static_cast<u32>(text), formatted);
        load_file_into_buffer_2(game, self + 0x120u, buffer, 0u, 0xFFFFFFFFu);
        rep = text;
    }
    const u32 header = rep - 0xCu;
    if (header != &g_empty_string_sentinel && static_cast<s32>(exchange_and_add(game, rep - 4u, 0xFFFFFFFFu)) <= 0)
        String_free_block(game, header);
}

// 0x088FDD68: f0 = the byte-swapped word at +8 of get_current_table_word's answer (wsbw).
GT_FUNCTION(0x089B45ECu, mProject_init_and_load_localized_file, Void, (Game &game, Ptr<Object_089B3448> self)) {
    {
        GT_FRAME(0x10u);
        mNode_set_low_flags_to_one(game, pointer_cast<mNode>(self));
    }
    load_localized_sibling_file(game, self);
}

// Forwarders: func_089B47EC(this) -> String_assign(this + 0x118); mProject_init_and_load_localized_file(this):
// mNode_set_low_flags_to_one(this), then load_localized_sibling_file(this); get_string_member(this, x) -> this, after
// String_copy(this, x + 0x118); func_088C4D20(this) -> func_088C4BA4(this, 0).
GT_FUNCTION(0x089B47ECu, func_089B47EC, Void, (Game &game, Ptr<Object_089B47EC> self, Ptr<u32> a1)) {
    String_assign(game, address_of(self->string), a1);
}

GT_FUNCTION(0x089B47F4u, mProgressFace_the_class, Word, (Game &game)) {
    return g_progress_face_class;
}

GT_FUNCTION(0x089B4800u, mProgressFace_holder_class, Word, (Game &game)) {
    return mProgressFace_the_class(game);
}

GT_FUNCTION(0x089B4808u, mProgressFace_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_progress_face_class = result;
    return result;
}

GT_FUNCTION(0x089B482Cu, mProgressFace_forget_class, Word, (Game &game)) {
    g_progress_face_class = 0u;
    return ((data_progress_face_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x089B4838u, mProgressFace_final_width, Void, (Game &)) {
}

GT_FUNCTION(0x089B4840u, mProgressFace_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_progress_face_class_record, text_08CA5748, 0x240u, 0x089B4808u, 0x089B4FB8u, 0x089B482Cu);
    }
    return 0xFFFFu;
}

// Initialises the base, clears +0x234 and passes a {0, 0.5} pair to 0x08968ED8.
GT_FUNCTION(0x089B489Cu, mProgressFace_set_owner_and_reset_progress, Word, (Game &game, Ptr<Object_08968ED8> self, u32 a1)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08968ED8_1, local_0, 0u);
    mImageFace_set_owner_value_and_mark_dirty(game, pointer_cast<mImageFace>(self), a1);
    self->f234 = 0.0f;
    local_0.center_y = bits_of(0.5f);
    local_0.center_x = 0u;
    return mWidget_set_center(game, self, &local_0);
}

GT_FUNCTION(0x089B4A10u, func_089B4A10, Word, (Game &game, u32 target, u32 source)) {
    return func_089E118C(game, target, source);
}

GT_FUNCTION(0x089B4A18u, func_089B4A18, Word, (Game &game, u32 target, u32 source)) {
    return func_089E118C(game, target, source);
}

GT_FUNCTION(0x089B4A20u, func_089B4A20, Word, (Game &game, u32 target, u32 source)) {
    return func_089E119C(game, target, source);
}

GT_FUNCTION(0x089B4A28u, func_089B4A28, Word, (Game &game, u32 target, u32 source)) {
    return func_089E119C(game, target, source);
}

// mProgressFace_construct with other constants:
GT_FUNCTION(0x089B4A30u, mProgressFace_construct_2, Word, (Game &game, Ptr<Object_08968ED8> self)) {
    GT_FRAME(0x10u);
    mImageFace_construct_2(game, pointer_cast<mImageFace>(self));
    self->method_table = methods_of_mProgressFace;
    self->secondary_method_table = methods_08CCB3D4;
    const u32 result = func_08A39198(game, address_of(self->core_handle), &g_empty_holder);
    self->f234 = 0.0f;
    put8(game, self + 0x230u, 0u);
    return result;
}

GT_FUNCTION(0x089B4A84u, mProgressFace_construct, Void, (Game &game, Ptr<Object_08968ED8> self)) {
    GT_FRAME(0x10u);
    mImageFace_construct_2(game, pointer_cast<mImageFace>(self));
    self->method_table = methods_of_mProgressFace;
    self->secondary_method_table = methods_08CCB3D4;
    func_08A39198(game, address_of(self->core_handle), &g_empty_holder);
    self->f234 = 0.0f;
    put8(game, self + 0x230u, 0u);
}

GT_FUNCTION(0x089B4B84u, mProgressFace_holder_from, Word, (Game &game, u32 self, u32 name)) {
    {
        GT_FRAME(0x10u);
        func_089E119C(game, self, &g_empty_holder);
    }
    return mProgressFace_take_or_empty(game, self, name);
}

GT_FUNCTION(0x089B4BC4u, mProgressFace_holder_from_2, Word, (Game &game, u32 self, u32 name)) {
    {
        GT_FRAME(0x10u);
        func_089E119C(game, self, &g_empty_holder);
    }
    return mProgressFace_take_or_empty(game, self, name);
}

GT_FUNCTION(0x089B4C70u, mProgressFace_new_object, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const u32 block = frame.at(0u);
    const Ptr<Object_08968ED8> object = allocate_memory(game, 0x240u, 4u);
    mProgressFace_construct(game, object);
    put(game, block, object);
    return func_089E119C(game, out, block);
}

GT_FUNCTION(0x089B4CC0u, mProgressFace_new_object_2, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08968ED8> object = allocate_memory(game, 0x240u, 0x4u);
    mProgressFace_construct(game, object);
    put(game, frame.at(0u), object);
    func_089E119C(game, out, frame.at(0u));
}

GT_FUNCTION(0x089B4D10u, mProgressFace_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mProgressFace_new_object_2(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// ---- 0x089B4D50 ----
// Two vtable words (0x08CCB198 at +0 and, in the call's delay slot, 0x08CCB3D4 at +0x38); the holder at +0x22C is
// released, then 0x089E2430(this).
GT_FUNCTION(0x089B4D50u, mProgressFace_destroy_2, Word, (Game &game, Ptr<Object_08968ED8> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_of_mProgressFace;
    self->secondary_method_table = methods_08CCB3D4;
    gt_core_holder_destroy(game, address_of(self->core_handle));
    frame.close();
    return mImageFace_destroy_2(game, pointer_cast<mImageFace>(self));
}

// ---- 0x089B4D94: vtable 0x08CCB198, +0x38 = 0x08CCB3D4; 0x08A5B9EC(this + 0x22C); tail 0x089E2430(this). ----
GT_FUNCTION(0x089B4D94u, mProgressFace_destroy, Word, (Game &game, Ptr<Object_08968ED8> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mProgressFace;
        self->secondary_method_table = methods_08CCB3D4;
        gt_core_holder_destroy(game, address_of(self->core_handle));
    }
    return mImageFace_destroy_2(game, pointer_cast<mImageFace>(self));
}

// mProgressFace_destroy_and_free(this): vtables +0x0 = 0x08CCB198, +0x38 = 0x08CCB3D4, the holder +0x22C released (gt_core_holder_destroy),
// mImageFace_destroy_2(this), then free_memory(this, 576, 4) (tail call).
GT_FUNCTION(0x089B4DD8u, mProgressFace_destroy_and_free, Void, (Game &game, Ptr<Object_08968ED8> self)) {
    self->method_table = methods_of_mProgressFace;
    self->secondary_method_table = methods_08CCB3D4;
    {
        GT_FRAME(0x10u);
        (void)gt_core_holder_destroy(game, address_of(self->core_handle));
        (void)mImageFace_destroy_2(game, pointer_cast<mImageFace>(self));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x089B4FC4u, mParallelActor_the_class, Word, (Game &game)) {
    return g_parallel_actor_class;
}

GT_FUNCTION(0x089B4FD0u, mParallelActor_holder_class, Word, (Game &game)) {
    return mParallelActor_the_class(game);
}

GT_FUNCTION(0x089B4FD8u, mParallelActor_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_parallel_actor_class = result;
    return result;
}

GT_FUNCTION(0x089B4FFCu, mParallelActor_forget_class, Word, (Game &game)) {
    g_parallel_actor_class = 0u;
    return ((data_parallel_actor_class_id) & 0xFFFF0000u);
}

// 0x089B5008 (a0 = this, a1 kept for the callee): 0x089FF16C(this, a1); then v0 = the vtable 0x08CCAE88 stored
// at +0, v1 = 0x08CCB068 stored at +0x38, and the word at +0x9C is cleared.
GT_FUNCTION(0x089B5008u, mParallelActor_construct_2, Word, (Game &game, Ptr<Object_089B5008> self)) {
    GT_FRAME(0x10u);
    mCompositeActor_construct(game, pointer_cast<mCompositeActor>(self));
    self->method_table = pointer_cast<Object_089B5088_vtable>(methods_of_mParallelActor);
    self->second_method_table = methods_08CCB068;
    self->try_count = 0u;
    return methods_of_mParallelActor;
}

GT_FUNCTION(0x089B5048u, mParallelActor_construct, Void, (Game &game, Ptr<Object_089B5008> self)) {
    GT_FRAME(0x10u);
    mCompositeActor_construct(game, pointer_cast<mCompositeActor>(self));
    const u32 value = methods_08CCB068;
    self->method_table = pointer_cast<Object_089B5088_vtable>(methods_of_mParallelActor);
    self->second_method_table = value;
    self->try_count = 0u;
}

// mParallelActor_clear_bit_19_with_children with other constants:
GT_FUNCTION(0x089B5098u, mParallelActor_call_on_self_and_children, Void, (Game &game, Ptr<Object_089B5008> object)) {
    {
        GT_FRAME(0x10u);
        (void)mActor_set_flag_clear_lower_flag(game, pointer_cast<Object_08A10A88>(object));
    }
    {
        GT_FRAME(0x10u);
        for (Ptr<Object_089B5098_child> child = object->first_child; child != 0u; child = child->next)
            call_slot(game, child, 0x1B8u, {child});
    }
}

GT_FUNCTION(0x089B50E4u, mParallelActor_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_parallel_actor_class_record, text_08CA5850, 0xA0u, 0x089B4FD8u, 0x089B57D8u, 0x089B4FFCu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x089B5140u, mParallelActor_set_bit_19_with_children, Void, (Game &game, Ptr<Object_089B5008> self)) {
    {
        GT_FRAME(0x10u);
        (void)mActor_set_flag_bit_19(game, self);
    }
    {
        GT_FRAME(0x10u);
        for (Ptr<Object_089B5098_child> child = self->first_child; child != 0u; child = child->next)
            call_slot(game, child, 0x1B4u, {child});
    }
}

GT_FUNCTION(0x089B518Cu, mParallelActor_clear_bit_19_with_children, Void, (Game &game, Ptr<Object_089B5008> self)) {
    {
        GT_FRAME(0x10u);
        (void)mActor_clear_flag_bit_19(game, self);
    }
    {
        GT_FRAME(0x10u);
        for (Ptr<Object_089B5098_child> child = self->first_child; child != 0u; child = child->next)
            call_slot(game, child, 0x1B0u, {child});
    }
}

GT_FUNCTION(0x089B51D8u, mParallelActor_notify_children_and_latch_value, Word, (Game &game, Ptr<Object_089B5008> self)) {
    GT_FRAME(0x10u);
    for (Ptr<Object_089B5098_child> object = self->first_child; object != 0u; object = object->next)
        call_pointer(game, object->method_table->f1A0, {object});
    const u32 result = self->limit;
    self->try_count = result;
    return result;
}

GT_FUNCTION(0x089B522Cu, mParallelActor_clear_children_state, Void, (Game &game, Ptr<Object_089B5008> self)) {
    {
        GT_FRAME(0x10u);
        for (Ptr<Object_089B5098_child> child = self->first_child; child != 0u; child = child->next)
            call_slot(game, child, 0x19Cu, {child});
    }
    self->try_count = 0u;
}

// mParallelActor_advance(this, x) -> 1 unless this is gated (+0x60 bit 18): then each child (+0x84, next +0x54) is
// asked (virtual +0x1AC(x), virtual +0x1B8 when it agrees); when all agreed and the retry count (+0x9C, of
// +0x94) has room, dispatch_children_by_flag(this) and 0; 0 when one refused, 1 when out of retries.
GT_FUNCTION(0x089B530Cu, mParallelActor_advance, Word, (Game &game, Ptr<Object_089B5008> self, u32 x)) {
    if ((self->flags & 0x40000u) == 0u) {
        return 1u;
    }
    GT_FRAME(0x20u);
    bool all = true;
    for (Ptr<Object_089B5098_child> child = self->first_child; child != 0u; child = child->next) {
        if (call_pointer(game, child->method_table->f1AC, {child, x}).v0 == 0u) all = false;
        else (void)call_slot(game, child, 0x1B8u, {child});
    }
    if (!all) {
        return 0u;
    }
    if (const u32 limit = self->limit; limit != 0u) {
        const u32 tries = self->try_count + 1u;
        self->try_count = tries;
        if (!(tries < limit)) {
            return 1u;
        }
    }
    (void)dispatch_children_by_flag(game, self);
    return 0u;
}

GT_FUNCTION(0x089B54F8u, func_089B54F8, Word, (Game &game, u32 target, u32 source)) {
    return func_089FFC94(game, target, source);
}

GT_FUNCTION(0x089B5500u, func_089B5500, Word, (Game &game, u32 target, u32 source)) {
    return func_089FFC94(game, target, source);
}

GT_FUNCTION(0x089B5508u, func_089B5508, Word, (Game &game, u32 target, u32 source)) {
    return func_089FFC84(game, target, source);
}

GT_FUNCTION(0x089B5510u, func_089B5510, Word, (Game &game, u32 target, u32 source)) {
    return func_089FFC84(game, target, source);
}

GT_FUNCTION(0x089B5518u, mParallelActor_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_089FFC94(game, out, &g_empty_holder);  // a holder that holds nothing
    mParallelActor_take_or_empty(game, out, source);
}

GT_FUNCTION(0x089B5558u, mParallelActor_holder_from_2, Word, (Game &game, u32 self, u32 name)) {
    {
        GT_FRAME(0x10u);
        func_089FFC94(game, self, &g_empty_holder);
    }
    return mParallelActor_take_or_empty(game, self, name);
}

// Allocates 0xA0 bytes (4 aligned), passes the block to the second call and stores the first result at sp+0 for the third.
GT_FUNCTION(0x089B5598u, mParallelActor_new_object, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_089B5008> first = allocate_memory(game, 0xA0u, 4u);
    mParallelActor_construct(game, first);
    put(game, frame.at(0u), first);
    return func_089FFC94(game, self, frame.at(0u));
}

GT_FUNCTION(0x089B55E8u, mParallelActor_new_object_2, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<Object_089B5008> object = allocate_memory(game, 0xA0u, 0x4u);
    mParallelActor_construct(game, object);
    put(game, frame.at(0u), object);
    func_089FFC94(game, out, frame.at(0u));
}

GT_FUNCTION(0x089B5638u, mParallelActor_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mParallelActor_new_object_2(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// Constructor step: installs both vtables, then jumps to the base step.
GT_FUNCTION(0x089B5678u, mParallelActor_destroy_2, Word, (Game &game, Ptr<Object_089B5008> self)) {
    self->second_method_table = methods_08CCB068;
    self->method_table = pointer_cast<Object_089B5088_vtable>(methods_of_mParallelActor);
    return mCompositeActor_destroy_2(game, pointer_cast<mCompositeActor>(self));
}

GT_FUNCTION(0x089B5694u, mParallelActor_destroy, Word, (Game &game, Ptr<Object_089B5008> self)) {
    self->second_method_table = methods_08CCB068;
    self->method_table = pointer_cast<Object_089B5088_vtable>(methods_of_mParallelActor);
    return mCompositeActor_destroy_2(game, pointer_cast<mCompositeActor>(self));
}

GT_FUNCTION(0x089B56B0u, mParallelActor_destroy_and_free, Void, (Game &game, Ptr<Object_089B5008> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = pointer_cast<Object_089B5088_vtable>(methods_of_mParallelActor);
        self->second_method_table = methods_08CCB068;
        mCompositeActor_destroy_2(game, pointer_cast<mCompositeActor>(self));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x089B57E4u, mOptionMenu_the_class, Word, (Game &game)) {
    return g_option_menu_class;
}

GT_FUNCTION(0x089B57F0u, mOptionMenu_holder_class, Word, (Game &game)) {
    return mOptionMenu_the_class(game);
}

GT_FUNCTION(0x089B57F8u, mOptionMenu_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_option_menu_class = result;
    return result;
}

GT_FUNCTION(0x089B581Cu, mOptionMenu_forget_class, Word, (Game &game)) {
    g_option_menu_class = 0u;
    return ((data_option_menu_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x089B5828u, func_089B5828, Word, (Game &game, Ptr<Object_089B5828> self)) {
    return func_08B2080C(game, address_of(self->f138));
}

// Per-frame update: advances the fade value, then animates and draws the marker rectangle.
GT_FUNCTION(0x089B5830u, mOptionMenu_update_fade_and_marker, Void, (Game &game, Ptr<Object_0896F9DC> self, u32 a1)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    GT_LOCAL(float, local_10, 0x10u);
    GT_LOCAL(float, local_14, 0x14u);
    GT_LOCAL(float, local_18, 0x18u);
    GT_LOCAL(float, local_1C, 0x1Cu);
    mComposite_update_flag_and_invoke_locked_virtual(game, pointer_cast<Object_089660A0>(self), a1);
    if (u8_at(game, self + 0x158u) != 0u) {
        const Ptr<Object_08808D54> fader = self->fader;
        if (fader != 0u) {
            float value = mWidget_get_opacity(game, fader);
            if (value < 1.0f) {
                value = value + std::bit_cast<float>(0x3DCCCCCDu);
                if (1.0f <= value) value = 1.0f;
                mWidget_set_opacity(game, self->fader, value);
            }
        }
    }
    if (self->child_list == 0u || u8_at(game, self + 0x158u) == 0u || u8_at(game, self + 0x159u) == 0u) {
        return;
    }
    const float target = self->target_level;
    const Ptr<Object_08B29034> motion = address_of(self->motion);
    blend_value_toward_target(game, motion, target, std::bit_cast<float>(0x3ECCCCCDu));
    const Ptr<Object_08808D54> fader = self->fader;
    local_0 = motion->z_position;
    set_rectangle_from_screen_coords(game, fader, 0u, &local_0, 0u, 0u);
    if (self->f128 == 0u) {
        return;
    }
    get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(self->child_list), &local_0, &local_4, &local_8, &local_C);
    const float bottom = local_C + 8.0f;
    const float left = local_0 - 4.0f;
    const float top = local_4 - 4.0f;
    const float right = local_8 + 8.0f;
    const u32 marker = self->f128;
    local_1C = left;
    local_18 = top;
    local_14 = right;
    local_10 = bottom;
    set_bounds_2(game, marker, &local_1C, &local_18, &local_14, &local_10);
}

GT_FUNCTION(0x089B5994u, mOptionMenu_call_member, Word, (Game &game, Ptr<Object_0896F9DC> self, Ptr<Object_089B5994_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->packed;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_089B5994_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->offset;
        const Ptr<Object_089B5994_slot> slot = object->slots + offset;
        method = slot->method;
        low_word_before(game, slot);
    } else {
        method = pointer->offset;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

// Copy step: base part, then the block at +0x138 and the byte at +0x15A.
GT_FUNCTION(0x089B59D0u, mOptionMenu_copy_from, Void, (Game &game, Ptr<Object_0896F9DC> self, Ptr<Object_089B59D0_1> source)) {
    GT_FRAME(0x10u);
    mBox_copy_from(game, self, pointer_cast<Object_0896E9F4_1>(source));
    if (source == 0u) return;
    const Ptr<Object_089B59D0_from> from = address_of(source->f138);
    const Ptr<Object_08B2068C> to = self + 0x138u;
    const u32 second = from->f4;
    const u32 flag_b = from->flag_b;
    const u32 third = from->f8;
    const u32 first = source->f138.f0;
    const u32 flag_a = from->flag_a;
    to->out_of_range = static_cast<u8>(flag_b);
    to->position = second;
    to->end = third;
    to->flag_a = static_cast<u8>(flag_a);
    put(game, self + 0x138u, first);
    const u32 last = source->last;
    put8(game, self + 0x15Au, static_cast<u8>(last));
}

// 0x089B5B3C (a0 = an owner, a1 = a limit): counts down from (0x08A008BC of the list at +0x124) - 1 over the owner's chain
// (first node at +0xF8, next by 0x08965BCC), skipping nodes whose +0xE0 flags hold 0x1000, and answers the position of the
// first remaining node at a position <= a1 for which 0x089660E8 answers 0; -1 when none or when there is no owner.
GT_FUNCTION(0x089B5B3Cu, find_child_position_at_or_before, Word, (Game &game, Ptr<Object_0896F9DC> self, s32 limit)) {
    GT_FRAME(0x10u);
    s32 position = -1;
    if (self->child_list != 0u) {
        position = static_cast<s32>(count_unflagged_children(game, self->child_list)) - 1;
        Ptr<Object_08808D54> node = self->child_list->child_list.f10;
        bool found = false;
        while (node != 0u) {
            if ((node->state_flags & 0x1000u) == 0u) {
                if (!(limit < position) && mWidget_get_insensitive(game, node) == 0u) {
                    found = true;
                    break;
                }
                --position;
            }
            node = func_08965BCC(game, node);
        }
        if (!found) position = -1;
    }
    return static_cast<u32>(position);
}

// 0x089B5D48 (a0 = the object, a1 = a limit): follows the object's chain from the word at +0x124 then +0xF4. For each object whose word
// +0xE0 lacks bit 0x1000 the count (from 0) is checked against the limit: at the limit it stops, otherwise it counts and calls
// 0x08968A38(object), whose non-zero result is the next object. Returns the last object (0 when the chain is empty).
GT_FUNCTION(0x089B5D48u, get_unflagged_child_at, Word, (Game &game, Ptr<Object_0896F9DC> self, u32 limit)) {
    GT_FRAME(0x10u);
    Ptr<Object_08808D54> object = 0u;
    const Ptr<Object_08808D54> head = self->child_list;
    if (head != 0u) object = head->child_list.fC;
    u32 count = 0u;
    while (object != 0u) {
        if ((object->state_flags & 0x1000u) == 0u) {
            const bool at_limit = count == limit;
            ++count;
            if (at_limit) break;
        }
        object = func_08968A38(game, object);
    }
    return object;
}

GT_FUNCTION(0x089B5E10u, func_089B5E10, Word, (Game &game, Ptr<Object_0896F9DC> self)) {
    return get_unflagged_child_at(game, self, word(game, self + 0x138u));
}

GT_FUNCTION(0x089B5E18u, get_current_item, Void, (Game &game, Ptr<u32> out, Ptr<Object_0896F9DC> menu)) {
    GT_FRAME(0x20u);
    const u32 slot = frame.at(0x0u);
    const u32 found = func_089B5E10(game, menu);
    u32 argument_value = &g_empty_holder;
    if (found != 0u) {
        put(game, slot, found);
        argument_value = slot;
    }
    func_08969188(game, out, argument_value);
}

GT_FUNCTION(0x089B60F8u, mOptionMenu_take_or_empty, Void, (Game &game, u32 out, Ptr<Object_089B60F8_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return;
    }
    const u32 type = mOptionMenu_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->f0);
        return;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
    }
    gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x089B61A4u, func_089B61A4, Word, (Game &game, u32 target, u32 source)) {
    return func_089A274C(game, target, source);
}

GT_FUNCTION(0x089B61ACu, func_089B61AC, Word, (Game &game, u32 target, u32 source)) {
    return func_089A274C(game, target, source);
}

GT_FUNCTION(0x089B61B4u, func_089B61B4, Word, (Game &game, u32 target, u32 source)) {
    return func_089A275C(game, target, source);
}

GT_FUNCTION(0x089B61BCu, func_089B61BC, Word, (Game &game, u32 target, u32 source)) {
    return func_089A275C(game, target, source);
}

GT_FUNCTION(0x089B61C4u, mOptionMenu_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_089A274C(game, out, &g_empty_holder);  // a holder that holds nothing
    mOptionMenu_take_or_empty(game, out, source);
}

GT_FUNCTION(0x089B6204u, mOptionMenu_holder_from_2, Void, (Game &game, u32 out, u32 source)) {
    func_089A274C(game, out, &g_empty_holder);  // a holder that holds nothing
    mOptionMenu_take_or_empty(game, out, source);
}

// 0x089B67AC (size 0x180): mOptionMenu_construct, then func_089A274C(this, &block).
GT_FUNCTION(0x089B67ACu, mOptionMenu_new_object, Word, (Game &game, u32 container)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0896F9DC> object = allocate_memory(game, 0x180u, 4u);
    mOptionMenu_construct(game, object);
    put(game, frame.at(0u), object);
    return func_089A274C(game, container, frame.at(0u));
}

GT_FUNCTION(0x089B67FCu, mOptionMenu_new_object_2, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0896F9DC> object = allocate_memory(game, 0x180u, 0x4u);
    mOptionMenu_construct(game, object);
    put(game, frame.at(0u), object);
    func_089A274C(game, out, frame.at(0u));
}

GT_FUNCTION(0x089B6B2Cu, mOptionMenu_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mOptionMenu_new_object_2(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// Int values (int_value_from): mOptionMenu_index (+0x138 of mOptionMenu_holder_from_2's object).
GT_FUNCTION(0x089B6B6Cu, mOptionMenu_index, Void, (Game &game, u32 out, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    (void)mOptionMenu_holder_from_2(game, address_of(local_0), source);
    const Ptr<Object_089B6B6C_object> object = local_0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    (void)adhoc_new_integer_object(game, address_of(local_4), object->f138);
    if (out != address_of(local_4)) (void)gt_core_holder_reset(game, out, local_4);
    (void)gt_core_holder_destroy(game, &local_4);
    gt_core_holder_destroy(game, &local_0);
}

// mOptionMenu_copy_selected_item(out, _, mode, holder): the flag byte +0x15A of the object mOptionMenu_holder_from_2 gives — read as an
// int value (mode 0) or set from the held object's virtual +0x3C (mode 1).
GT_FUNCTION(0x089B6BECu, mOptionMenu_copy_selected_item, Void, (Game &game, u32 out, u32 owner, u32 mode, Ptr<Object_089B6BEC_3> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    if (mode == 0u) {
        (void)mOptionMenu_holder_from_2(game, address_of(local_4), owner);
        const Ptr<Object_089B6BEC_object> object = local_4;
        if (object == 0u) (void)gt_core_null_object_check(game);
        (void)adhoc_new_integer_object(game, address_of(local_8), object->f15A != 0u ? 1u : 0u);
        if (out != address_of(local_8)) (void)gt_core_holder_reset(game, out, local_8);
        (void)gt_core_holder_destroy(game, &local_8);
        gt_core_holder_destroy(game, &local_4);
    } else if (mode == 1u) {
        (void)mOptionMenu_holder_from_2(game, address_of(local_0), owner);
        const Ptr<Object_089B6BEC_object_v2> object = local_0;
        if (object == 0u) (void)gt_core_null_object_check(game);
        const Ptr<Object_089B6BEC_source> source = holder->source;
        if (source == 0u) (void)gt_core_null_object_check(game);
        const u32 value = call_pointer(game, source->method_table->f3C, {source}).v0;
        object->f15A = value != 0u ? 1u : 0u;
        gt_core_holder_destroy(game, &local_0);
    }
}

// mOptionMenu_reset_selection_and_tree(this, x): resets the selection values +0x12C..+0x134 to null, set_selected_object(x, 0), clears
// +0x158 / +0x159 and +0x120..+0x128, then the focus style 0x08CA59BC (Symbol_from_text / lookup_named_value_by_key into a
// local) goes to the virtual +0x234 when set, and mComposite_reset_tree_and_values(this, x).
GT_FUNCTION(0x089B6FB0u, mOptionMenu_reset_selection_and_tree, Void, (Game &game, Ptr<Object_0896F9DC> self, Ptr<Object_08809BB0_1> x)) {
    constexpr u32 kNullValue = &g_empty_holder;
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_10, 0x10u);
    for (const auto [member, slot] : {std::pair{300u, 12u}, std::pair{304u, 8u}, std::pair{308u, 4u}}) {
        (void)Holder_copy_2(game, frame.at(slot), kNullValue);
        if (self + member != frame.at(slot)) (void)gt_core_holder_reset(game, self + member, word(game, frame.at(slot)));
        (void)gt_core_holder_destroy(game, frame.at(slot));
    }
    (void)set_selected_object(game, x, 0u);
    put8(game, self + 345u, 0u);
    put8(game, self + 344u, 0u);
    for (const u32 at : {288u, 292u, 296u}) put(game, self + at, 0u);
    (void)func_08969160(game, &local_10);
    (void)Symbol_from_text(game, frame.at(0u), text_08CA59BC);
    (void)lookup_named_value_by_key(game, pointer_cast<Object_08A7BFD0>(self), address_of(local_10), frame.at(0u));
    (void)Symbol_release(game, frame.at(0u));
    if (const u32 style = local_10; style != 0u)
        (void)call_slot(game, self, 564u, {self, x, style});
    (void)mComposite_reset_tree_and_values(game, pointer_cast<Object_08A02244>(self), x);
    gt_core_holder_destroy(game, &local_10);
}

// 0x089B7178 (a0 = this): the vtable word at +0, its second vtable word at +0x38, the three members +0x134, +0x130
// and +0x12C destroyed, then the base destructor in a tail call.
GT_FUNCTION(0x089B7178u, mOptionMenu_destroy, Word, (Game &game, Ptr<Object_0896F9DC> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_of_mOptionMenu;
    self->secondary_method_table = methods_08CCAE6C;
    gt_core_holder_destroy(game, self + 0x134u);
    gt_core_holder_destroy(game, self + 0x130u);
    gt_core_holder_destroy(game, address_of(self->holder));
    frame.close();
    return mSBox_destroy_2(game, pointer_cast<mSBox>(self));
}

GT_FUNCTION(0x089B71CCu, mOptionMenu_destroy_and_free, Void, (Game &game, Ptr<Object_0896F9DC> self)) {
    self->method_table = methods_of_mOptionMenu;
    self->secondary_method_table = methods_08CCAE6C;
    {
        GT_FRAME(0x10u);
        for (const u32 member : {0x134u, 0x130u, 0x12Cu}) (void)gt_core_holder_destroy(game, self + member);
        mSBox_destroy_2(game, pointer_cast<mSBox>(self));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x089B72E4u, func_089B72E4, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_option_menu_map_root;
    StringTree_erase_subtree(game, &g_option_menu_property_map, argument_value);
}

GT_FUNCTION(0x089B7334u, func_089B7334, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = get_option_menu_property_map(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

// Places an object (a0) and its followers from the track position, clamping the height between two limits.
GT_FUNCTION(0x089B7574u, open_popup_list, Void, (Game &game, Ptr<Object_0896F9DC> self, Ptr<Object_08809BB0_1> view)) {
    GT_FRAME(0x80u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(Object_08A5BAD8, local_10, 0x10u);
    GT_LOCAL(float, local_14, 0x14u);
    GT_LOCAL(float, local_18, 0x18u);
    GT_LOCAL(float, local_1C, 0x1Cu);
    GT_LOCAL(float, local_20, 0x20u);
    GT_LOCAL(float, local_24, 0x24u);
    GT_LOCAL(float, local_28, 0x28u);
    GT_LOCAL(float, local_2C, 0x2Cu);
    GT_LOCAL(float, local_30, 0x30u);
    GT_LOCAL(float, local_34, 0x34u);
    GT_LOCAL(float, local_38, 0x38u);
    GT_LOCAL(float, local_3C, 0x3Cu);
    GT_LOCAL(float, local_40, 0x40u);
    get_shared_instance(game, address_of(local_8));
    const Ptr<Object_08A34DA8> name = local_8;
    if (name == 0u) gt_core_null_object_check(game);
    func_08A34DA8(game, name, text_08CA5918);
    gt_core_holder_destroy(game, &local_8);

    if ((self->flags & 4u) != 0u && self->holder != 0u) {
        Holder_make_empty(game, address_of(local_C));
        Holder_make_empty(game, address_of(local_10));
        local_0 = view;
        Holder_copy_2(game, address_of(local_4), address_of(local_0));
        gt_core_holder_reset(game, &local_10, local_4);
        gt_core_holder_destroy(game, &local_4);
        const Ptr<Object_089B7574_listener> listener = self->holder;
        if (listener == 0u) gt_core_null_object_check(game);
        const Ptr<Object_089B7574_methods> methods = listener->method_table;
        call_pointer(game, methods->fCC, {listener, address_of(local_C), 1u, address_of(local_10)});
        gt_core_holder_destroy(game, &local_10.core);
        gt_core_holder_destroy(game, &local_C);
    }

    get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(self), 0u, 0u, &local_18, 0u);
    const float old_height = local_18;
    const float height = lay_out_children_in_sequence(game, self);
    const Ptr<Object_08808D54> first_follower = self->child_list;
    put_float(game, self + 0x154u, height);
    local_18 = height;
    local_14 = old_height;
    set_bounds_2(game, first_follower, 0u, 0u, &local_14, &local_18);
    reapply_current_size(game, self->child_list);
    local_14 = old_height;
    set_bounds_2(game, self->fader, 0u, 0u, &local_14, 0u);

    const u32 target = func_089B5E10(game, self);
    if (target != 0u) {
        const u32 course = resolve_cached_live_target(game, pointer_cast<Object_089BD4DC>(self));
        get_screen_box(game, course, &local_24, &local_28, &local_2C, &local_30);
        const float range = local_30;
        const float base = local_28;
        const float upper = (base + range) + range / -20.0f;
        const float lower = range / 20.0f + base;
        self->upper_bound = upper;
        put_float(game, self + 0x160u, lower);
        get_rectangle_by_mode(game, target, 0u, &local_38, 0u, 0u);
        const float negated = -local_38;
        const Ptr<Object_08808D54> follower = self->fader;
        local_38 = negated;
        set_bounds_2(game, follower, 0u, &local_38, 0u, 0u);
        get_screen_box(game, pointer_cast<Object_08965BE0>(self->fader), &local_14, &local_18, &local_1C, &local_20);

        float span = local_30;
        const float current = float_at(game, self + 0x154u);
        span = span + hot::psp_mul(span / 20.0f, -2.0f);
        if (span < current) {
            const float level = local_18;
            self->motion.f4 = 0u;
            self->motion.z_position = level;
            self->target_level = level;
            put8(game, self + 0x159u, 1u);
            self->motion.f0 = 0u;
        } else {
            const float minimum = float_at(game, self + 0x160u);
            float level = local_18;
            const float top = current + level;
            if (level < minimum) {
                level = minimum;
                local_18 = minimum;
            } else {
                const float maximum = self->upper_bound;
                if (maximum < top) {
                    level = level - (top - maximum);
                    local_18 = level;
                }
            }
            const Ptr<Object_08808D54> camera = self->fader;
            local_34 = local_14;
            local_38 = level;
            set_rectangle_from_screen_coords(game, camera, &local_34, &local_38, 0u, 0u);
        }

        if (self->f128 != 0u) {
            get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(self->child_list), &local_14, &local_18, &local_1C, &local_20);
            const float angle = local_1C;
            const u32 marker = self->f128;
            GuestResult value = call_address(game, 0x08B70F28u, {}, {angle});
            value = call_address(game, 0x08B71328u, {value.v0, value.v1, 0u, 0x40200000u});
            value = call_address(game, 0x08B712B0u, {value.v0, value.v1, 0u, 0x403C0000u});
            const float converted = double_to_float(game, value.v0, value.v1);
            const float shifted = local_20 + 8.0f;
            local_38 = converted;
            local_34 = shifted;
            bits(local_40) = 0u;
            bits(local_3C) = 0u;
            set_bounds_2(game, marker, &local_40, &local_3C, &local_38, &local_34);
        }
    }

    const u32 stamp = word(game, self + 0x138u);
    const Ptr<Object_08808D54> camera = self->fader;
    put8(game, self + 0x158u, 1u);
    put(game, self + 0x15Cu, stamp);
    mWidget_set_opacity(game, camera, 0.0f);
    set_selected_object(game, view, pointer_cast<Object_089AB114_1>(self->fader));
    func_089C4558(game, 1u);
    focus_current_item(game, self, view);
}

GT_FUNCTION(0x089B796Cu, open_popup_list_if_closed, Void, (Game &game, Ptr<Object_0896F9DC> self, Ptr<Object_08809BB0_1> view)) {
    const u32 answer = u8_at(game, self + 0x158u);
    if (answer != 0u) return;
    open_popup_list(game, self, view);
}

// Takes a handle for (object, value) from 0x089B5E10 (zero ends it). With byte +0x15A of the object set,
// builds and configures a child item, hands it to the object's virtuals +0x234/+0x230, releases temporaries
// and ends with 0x089B5C4C(object, handle).
GT_FUNCTION(0x089B7A08u, build_labelled_option_item, Void, (Game &game, Ptr<Object_0896F9DC> object, u32 value)) {
    VisibleRegisters visible(game);
    GT_FRAME(0x50u);
    GT_LOCAL(float, local_18, 0x18u);
    GT_LOCAL(float, local_1C, 0x1Cu);
    const Saved saved(game, frame, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {20u, 0x30u},
                                    {21u, 0x34u}, {22u, 0x38u}, {23u, 0x3Cu}, {30u, 0x40u}, {31u, 0x44u}});
    visible.set(3u, object);
    visible.set(6u, value);
    const Ptr<Object_08808D54> handle = func_089B5E10(game, object);
    visible.set(4u, handle);
    if (handle == 0u) return;

    if (u8_at(game, object + 0x15Au) != 0u) {
        const u32 text = frame.at(4u);
        GT_LOCAL(Object_0880B184_2, item, 8u);
        GT_LOCAL(Object_08A69B3C, name, 0xCu);
        GT_LOCAL(u32, holder, 0x10u);
        GT_LOCAL(u32, child_slot, 0x14u);
        visible.set(7u, address_of(holder));
        visible.set(1u, address_of(name));
        visible.set(5u, 0x08CA0000u);
        func_08969160(game, &holder);
        Symbol_from_text(game, &name, text_08CA59BC);
        lookup_named_value_by_key(game, pointer_cast<Object_08A7BFD0>(object), address_of(holder), address_of(name));
        visible.set(0u, address_of(item));
        Symbol_release(game, &name.symbol);
        visible.set(8u, address_of(child_slot));
        clone_object(game, pointer_cast<Object_08A77444>(&item), pointer_cast<Object_08A77444_1>(handle));
        mWidget_holder_from(game, address_of(child_slot), &item);
        gt_core_holder_destroy(game, &item.f0);

        const Ptr<Object_089B7A08_labelled> labelled = child_slot;
        visible.set(2u, labelled);
        if (labelled == 0u) gt_core_null_object_check(game);
        const Ptr<Object_089B7A08_label_table> label_table = labelled->f0;
        const u32 set_text = label_table->f108;
        visible.set(0u, text);
        visible.set(1u, set_text);
        low_word_before(game, label_table);
        String_from_text(game, text, text_08CA59BC, frame.at(1u));
        call_address(game, set_text, {labelled, text});

        const u32 characters = word(game, text);
        const u32 block = characters - 0xCu;
        visible.set(0u, block);
        low_word_before(game, &g_empty_string_sentinel);
        if (block != &g_empty_string_sentinel) {
            if (signed_of(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, block);
        }

        auto child_of_slot = [&]() -> u32 {
            const u32 child = child_slot;
            visible.set(0u, child);
            if (child == 0u) gt_core_null_object_check(game);
            return child;
        };

        Ptr<Object_08808D54> child = child_of_slot();
        bits(local_1C) = 0u;
        bits(local_18) = 0u;
        set_bounds_2(game, child, &local_1C, &local_18, 0u, 0u);
        child = child_of_slot();
        mWidget_set_active(game, child, 0u);
        child = child_of_slot();
        const u32 flags = with_bit_field(child->state_flags, 0u, 17u, 1u);
        child->state_flags = flags;
        low_word_before(game, flags);
        child = child_of_slot();
        mWidget_set_packing(game, child, 1u);
        child = child_of_slot();
        mWidget_set_pack_fill_x(game, child, 1u);

        const u32 pending = holder;
        if (pending != 0u) call_virtual(game, object, 0x234u, {object, value, pending});
        call_slot(game, object, 0x230u, {object, value, child_slot, object->fader});
        reset_flagged_sizes_recursive(game, child_slot);
        gt_core_holder_destroy(game, &child_slot);
        gt_core_holder_destroy(game, &holder);
    }
    set_children_low_flags(game, object, handle);
}

} // namespace gt::game
