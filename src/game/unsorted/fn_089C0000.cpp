// Functions from 089C0000 on, in address order.
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CA5.hpp"
#include "gt/globals/08CA6.hpp"
#include "gt/globals/08CCA.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFC.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// 0x089C0538 (a0 = the output string, a1 = source object, a2 = a count, a3 = pointer to the held object): with a positive
// count the held object's virtual +0x3C is stored as a flag byte at +0x260 of the object 0x089BEE4C looks up (asserted
// non-null); with a count of at most 0 that flag goes the other way round into the output through 0x08A85B1C. v0 = the last
// release.
GT_FUNCTION(0x089C0538u, MMovieFace_appendExt, Word, (Game &game, u32 out, u32 source, u32 count, Ptr<Object_089C0538_3> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (static_cast<s32>(count) > 0) {
        const Ptr<Object_089C0538_object> object = holder->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 flag = call_pointer(game, object->f0->f3C, {object}).v0 != 0u ? 1u : 0u;
        GT_LOCAL(u32, local, 8u);
        mMovieFace_holder_from(game, address_of(local), source);
        const Ptr<Object_089C0538_looked_up> looked_up = local;
        if (looked_up == 0u) gt_core_null_object_check(game);
        looked_up->f260 = flag;
        return gt_core_holder_destroy(game, &local);
    }
    mMovieFace_holder_from(game, address_of(local_0), source);
    const Ptr<Object_089C0538_looked_up_v2> looked_up = local_0;
    if (looked_up == 0u) gt_core_null_object_check(game);
    const u32 flag = looked_up->f260;
    GT_LOCAL(u32, text, 4u);
    adhoc_new_integer_object(game, address_of(text), flag != 0u ? 1u : 0u);
    // The asm's `lw $a1, 4($sp)` sits in the delay slot of the `beq`, so a1 holds word(text) on both paths.
    const u32 text_word = text;
    if (out != address_of(text)) gt_core_holder_reset(game, out, text_word);
    gt_core_holder_destroy(game, &text);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x089C062Cu, func_089C062C, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_movie_face_map_root;
    StringTree_erase_subtree(game, &g_movie_face_property_map, argument_value);
}

GT_FUNCTION(0x089C067Cu, func_089C067C, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = get_movie_face_property_map(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

// Registers the movie-face script handlers on the object and sets its current handle.
// The object is the registration owner; the frame holds the temporary string and slot buffer.
GT_FUNCTION(0x089C09ACu, mMovieFace_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0880FA20_table> table = object->method_table;
    const u32 slot_target = table->registration_method;
    String_from_text(game, frame.at(4u), text_08CA5EB4, frame.at(1u));
    call_pointer(game, slot_target, {object, frame.at(4u)});
    const u32 data = word(game, frame.at(4u));
    const u32 representation = data - 0xCu;
    if (representation != &g_empty_string_sentinel) {
        const u32 remaining = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(remaining) <= 0) String_free_block(game, representation);
    }
    const Ptr<Object_08808D54> handle = mImageFace_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, handle);
    register_method_by_symbol(game, object, &g_method_symbol, 0x089BFEB0u);
    register_named_method(game, object, text_08CA5F24, 0x089BE834u);
    register_named_method(game, object, text_08CA5F30, 0x089BE83Cu);
    register_named_method(game, object, text_08CA5F3C, 0x089BE844u);
    register_named_method(game, object, text_08CA5F44, 0x089BE84Cu);
    register_named_method(game, object, text_08CA5F50, 0x089BE854u);
    register_named_method(game, object, text_08CA5F5C, 0x089BE85Cu);
    register_named_method(game, object, text_08CA5F68, 0x089BE864u);
    register_attribute(game, object, text_08CA5F74, 0x089C0EA8u, 0x089C1368u);
    register_native_method(game, object, text_08CA5F80, 0x089C121Cu);
    register_native_method(game, object, text_08CA5F8C, 0x089C0DA8u);
    register_native_method(game, object, text_08CA5F9C, 0x089BEE8Cu);
    register_native_method(game, object, text_08CA5FA8, 0x089BFCA8u);
    register_native_method(game, object, text_08CA5FB4, 0x089C151Cu);
    register_native_method(game, object, text_08CA5FBC, 0x089C11D0u);
    register_native_method(game, object, text_08CA5FC4, 0x089BFEF0u);
    register_native_method(game, object, text_08CA5FD0, 0x089BFF7Cu);
    register_native_method(game, object, text_08CA5FDC, 0x089C0008u);
    register_native_method(game, object, text_08CA5FEC, 0x089C0094u);
    register_native_method(game, object, text_08CA5FF8, 0x089BF400u);
    register_native_method(game, object, text_08CA6000, 0x089C0160u);
    register_native_method(game, object, text_08CA6008, 0x089C01E8u);
    register_attribute(game, object, text_08CA6010, 0x089C0270u, 0x089C0270u);
    register_attribute(game, object, text_08CA6014, 0x089C0360u, 0x089C0360u);
    register_attribute(game, object, text_08CA6020, 0x089C0450u, 0x089C0450u);
    register_native_method(game, object, text_08CA602C, 0x089BF634u);
    register_native_method(game, object, text_08CA603C, 0x089BF978u);
    register_native_method(game, object, text_08CA604C, 0x089BF86Cu);
    register_native_method(game, object, text_08CA6054, 0x089BF92Cu);
    register_native_method(game, object, text_08CA6060, 0x089BFA78u);
    register_native_method(game, object, text_08CA6070, 0x089BF78Cu);
    register_native_method(game, object, text_08CA6080, 0x089C0538u);
    return register_attribute(game, object, text_08CA608C, 0x08BFFCB0u, 0x08BFFBCCu);
}

// With two or more arguments: reads a name and a value from them and applies it.
GT_FUNCTION(0x089C0DA8u, MMovieFace_setFrameHook, Void, (Game &game, u32, u32 owner, s32 count, Ptr<Object_089C0DA8_3> values)) {
    if (count < 2) return;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    mMovieFace_holder_from(game, address_of(local_4), owner);
    const Ptr<Object_089C0DA8_source> source = values->source;
    if (source == 0u) gt_core_null_object_check(game);
    u32 table = source->table;
    call_pointer(game, Ptr<Object_089C0DA8_table>(table)->fC, {frame.at(8u), source});
    const Ptr<Object_089BE874> target = local_4;
    if (target == 0u) gt_core_null_object_check(game);
    const Ptr<Object_089C0DA8_number> number = values->number;
    if (number == 0u) gt_core_null_object_check(game);
    table = number->table;
    const u32 result = call_pointer(game, Ptr<Object_089C0DA8_table_v2>(table)->f3C, {number}).v0;
    func_089BE874(game, target, result, word(game, frame.at(8u)));
    const u32 text = word(game, frame.at(8u));
    const u32 header = text - 0xCu;
    if (header != &g_empty_string_sentinel) {
        if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0)
            String_free_block(game, header);
    }
    gt_core_holder_destroy(game, &local_4);
}

// 0x089C0EA8 (a0 = output, a1 passed through to the first calls unchanged, a3 unused): a temporary at sp+0xC comes from
// 0x089BEE4C, 0x089BFE58 builds sp+4 from it, 0x08A6D2D4 builds sp+8 from that, which is assigned to a0 when a0 is not
// sp+8; both temporaries are destroyed. a1 at the last release is sp+4 when a0 was sp+8, else the word at sp+8; at the
// final release it is -1 when the head was the constant, else sp. v0, v1 and f0 are the last destroy's.
GT_FUNCTION(0x089C0EA8u, mMovieFace_movie_name, Word, (Game &game, u32 out, u32 owner)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    mMovieFace_holder_from(game, address_of(local_C), owner);
    const Ptr<Object_089BFE58_1> object = local_C;
    if (object == 0u) gt_core_null_object_check(game);
    get_movie_name(game, frame.at(4u), object);
    StringObject_make(game, &local_8, frame.at(4u));
    u32 release_arg = frame.at(4u);
    if (out != address_of(local_8)) {
        release_arg = local_8;
        gt_core_holder_reset(game, out, release_arg);
    }
    gt_core_holder_destroy(game, &local_8);
    const u32 temporary = word(game, frame.at(4u));
    const u32 head = temporary - 0xCu;
    if (head != &g_empty_string_sentinel) {
        const u32 remaining = exchange_and_add(game, temporary - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(remaining) <= 0) String_free_block(game, head);
    }
    return gt_core_holder_destroy(game, &local_C);
}

GT_FUNCTION(0x089C10A8u, register_global_list_names_for_game, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_movie_face_property_map(game);
    }
    register_global_list_names(game, object);
}

// 0x089C10C8 (a0 = object): under the lock at a0+0x2B0, 0x089C15FC builds sp+8 from the constant 0x08CF6ED8, which is
// assigned to a0+0x264 when different; 0x08B85EB8 / 0x08B855E0 put the value 0x08C8CAE8 into a0+0x230 (the temporary
// at sp+4 drops its count at sp+1) and the lock is released. v0 = the unlock's.
GT_FUNCTION(0x089C10C8u, unload_movie, Void, (Game &game, Ptr<Object_089BE884> self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    gt_libc_page_heap_heap_lock(game, self + 0x2B0u);
    func_089C15FC(game, &local_8, &g_empty_holder);
    if (self + 0x264u != address_of(local_8)) gt_core_holder_reset(game, self + 0x264u, local_8);
    gt_core_holder_destroy(game, &local_8);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&local_4), table_unload_movie_text, frame.at(1u));
    String_assign(game, address_of(self->movie_data.f4), &local_4);
    const u32 temporary = local_4;
    const u32 head = temporary - 0xCu;
    // asm: addiu $a1,$zero,-1 sits before the beq, so $a1 = -1 on both paths out of it
    if (head != &g_empty_string_sentinel) {
        const u32 remaining = exchange_and_add(game, temporary - 4u, 0xFFFFFFFFu);
        // asm: addu $a1,$sp,$zero is the delay slot of the bgtz, so it runs on both outcomes
        if (static_cast<s32>(remaining) <= 0) String_free_block(game, head);
    }
    gt_libc_page_heap_heap_unlock(game, self + 0x2B0u);
}

// mMovieFace_unload_movie_after_base(this): mWidget_clear_node_and_member(this), then unload_movie(this) (tail call).
GT_FUNCTION(0x089C11A8u, mMovieFace_unload_movie_after_base, Void, (Game &game, Ptr<Object_089BE884> self)) {
    {
        GT_FRAME(0x10u);
        (void)mWidget_clear_node_and_member(game, pointer_cast<Object_089675A0>(self));
    }
    unload_movie(game, self);
}

// --- 0x089C11D0: MMovieFace::unload (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x089C11D0u, MMovieFace_unload, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    mMovieFace_holder_from(game, address_of(holder), source);
                                    const Ptr<Object_089BE884> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    unload_movie(game, object + 0u);
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

// 0x216 (0x089C1368, a3 = pointer to a source): a temporary at sp+8 comes from 0x089BEE4C, the source's virtual +0xC
// fills sp+4 with an object of its own, 0x089C12F4 turns that into the target, the head at sp+4 drops its count and the
// temporary at sp+8 is destroyed. v0 = the last destroy's.
GT_FUNCTION(0x089C1368u, set_movie_name_from_source, Word, (Game &game, u32, u32 owner, u32, Ptr<Object_089C1368_3> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    mMovieFace_holder_from(game, address_of(local_8), owner);
    const Ptr<Object_089C12F4> first = local_8;
    if (first == 0u) gt_core_null_object_check(game);
    const Ptr<Object_089C1368_object> object = source->f0;  // read after the first assert, as the original does
    if (object == 0u) gt_core_null_object_check(game);
    call_pointer(game, object->method_table->fC, {address_of(local_4), object});
    set_movie_name(game, first, &local_4);
    // The release is written out: owner (-1 set before the branch, sp from the `bgtz` delay slot) is still live at the
    // final destroy on the two paths that skip the free.
    const u32 data = local_4;
    const u32 storage = data - 0xCu;
    if (storage == &g_empty_string_sentinel) {
        return gt_core_holder_destroy(game, &local_8);
    } else if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) > 0) {
        return gt_core_holder_destroy(game, &local_8);
    } else {
        String_free_block(game, storage);
        return gt_core_holder_destroy(game, &local_8);
    }
}

// 0x089C1440 (a0 = object, a2 = a value): under the lock at a0+0x2B0, 0x08B85EB8 / 0x08B855E0 put the value into
// a0+0x230 (the temporary at sp+8 drops its count at sp+1), 0x089C5680 builds sp+4 from a0+0x22C, which is assigned to
// a0+0x264 when different, and the lock is released. v0 = the unlock's.
GT_FUNCTION(0x089C1440u, set_source_name, Void, (Game &game, Ptr<Object_089C1440> self, u32, u32 value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    gt_libc_page_heap_heap_lock(game, self + 0x2B0u);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&local_8), value, frame.at(1u));
    String_assign(game, address_of(self->source_name), &local_8);
    const u32 temporary = local_8;
    const u32 head = temporary - 0xCu;
    if (head != &g_empty_string_sentinel) {
        const u32 remaining = exchange_and_add(game, temporary - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(remaining) <= 0) String_free_block(game, head);
    }
    build_and_report_held_value(game, address_of(local_4), self + 0x22Cu);
    if (self + 0x264u != address_of(local_4)) gt_core_holder_reset(game, self + 0x264u, local_4);
    gt_core_holder_destroy(game, &local_4);
    gt_libc_page_heap_heap_unlock(game, self + 0x2B0u);
}

GT_FUNCTION(0x089C15F4u, func_089C15F4, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy_2(game, target, source);
}

GT_FUNCTION(0x089C15FCu, func_089C15FC, Void, (Game &game, Ptr<u32> target, u32 source)) {
    gt_core_holder_copy_2(game, pointer_cast<Object_08A5BAB8>(target), source);
}

GT_FUNCTION(0x089C1604u, func_089C1604, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy(game, target, source);
}

GT_FUNCTION(0x089C160Cu, func_089C160C, Void, (Game &game, u32 target, u32 source)) {
    gt_core_holder_copy(game, target, source);
}

GT_FUNCTION(0x089C1614u, Class_08CCEFF8_construct, Void, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x10u);
    Class_08CD2318_construct(game, pointer_cast<Object_08A5B828>(self));
    *self = methods_08CCEFF8;
}

// 0x089C1644: 0x08A5B828(a0) then the vtable 0x08CCEFF8 at +0.
GT_FUNCTION(0x089C1644u, Class_08CCEFF8_construct_2, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x10u);
    Class_08CD2318_construct(game, pointer_cast<Object_08A5B828>(self));
    *self = methods_08CCEFF8;
    return methods_08CCEFF8;
}

GT_FUNCTION(0x089C1674u, Class_08CCEFF8_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    {
        GT_FRAME(0x10u);
        {
            *self = methods_08CCEFF8;
            func_08A5BB5C(game, self);
        }
    }
    free_memory(game, self);
}

GT_FUNCTION(0x089C16B0u, func_089C16B0, Word, (Game &game, u32 target)) {
    return gt_core_holder_copy_2(game, target, &g_empty_holder);
}

GT_FUNCTION(0x089C16BCu, func_089C16BC, Word, (Game &game, u32 target)) {
    return gt_core_holder_copy_2(game, target, &g_empty_holder);
}

GT_FUNCTION(0x089C16C8u, func_089C16C8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCEFF8;
    return func_08A5BB5C(game, self);
}

GT_FUNCTION(0x089C16D8u, Class_08CCEFF8_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCEFF8;
    return func_08A5BB5C(game, self);
}

GT_FUNCTION(0x089C16E8u, mMoveActor_the_class, Word, (Game &game)) {
    return g_move_actor_class;
}

GT_FUNCTION(0x089C16F4u, mMoveActor_holder_class, Word, (Game &game)) {
    return mMoveActor_the_class(game);
}

GT_FUNCTION(0x089C16FCu, mMoveActor_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_move_actor_class = result;
    return result;
}

GT_FUNCTION(0x089C1720u, mMoveActor_forget_class, Word, (Game &game)) {
    g_move_actor_class = 0u;
    return ((data_move_actor_class_id) & 0xFFFF0000u);
}

// func_0883515C with other constants:
GT_FUNCTION(0x089C174Cu, func_089C174C, Void, (Game &game, Ptr<mMoveActor> self, u32 flag)) {
    self->use_offset = static_cast<u8>(flag ^ 0x1u);
}

GT_FUNCTION(0x089C1758u, func_089C1758, Word, (Game &game, Ptr<mMoveActor> self, u32 style)) {
    return mActor_set_style(game, pointer_cast<Object_08A0FEC8>(self), style);
}

// Clears +0x78 when flag 0x200 is set, then continues in the shared routine.
GT_FUNCTION(0x089C1760u, func_089C1760, Word, (Game &game, Ptr<mMoveActor> self)) {
    const u32 flag = self->flags & 0x200u;
    if (flag != 0u) self->target_object = 0u;
    return mActor_release_references(game, pointer_cast<Object_08A105B8>(self));
}

GT_FUNCTION(0x089C1778u, mMoveActor_call_member, Word, (Game &game, Ptr<mMoveActor> self, Ptr<Object_089C1778_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->f8;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_089C1778_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->offset;
        const Ptr<Object_089C1778_slot> slot = object->f0 + offset;
        method = slot->method;
        low_word_before(game, slot);
    } else {
        method = pointer->offset;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

// Static initialiser of one translation unit: a table, a root object and eight named entries under it.
// Does nothing unless `initialise` is 1 and `priority` is 0xFFFF.
GT_FUNCTION(0x089C17B4u, mMoveActor_enlist_class, Word, (Game &game, u32 initialise, u32 priority)) {
    if (initialise != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    GT_FRAME(0x50u);
    ClassRecord_enlist(game, &g_move_actor_class_record, text_08CA60E4, 0xE0u, 0x089C16FCu, 0x089C2FA0u, 0x089C1720u);
    func_0897D534(game, &g_move_actor_class_info, text_08CA60E4, 0x089C30D0u, 0x089C2CE8u);
    const auto entry = [&](Ptr<Object_08BFFDC0> object, u32 name, Ptr<Object_089C17B4_source_entry> source, u32 slot) {
        const u32 second = source->f4;
        const u32 first = source->f0;
        put(game, frame.at(slot), first);
        put(game, frame.at(slot + 4u), second);
        return init_mmoveactor_global_node(game, object, name, frame.at(slot));
    };
    entry(&g_move_actor_entry_7, text_08CA60F0, pointer_cast<Object_089C17B4_source_entry>(method_08C8CB54), 0x38u);
    entry(&g_move_actor_entry_6, text_08CA60F8, pointer_cast<Object_089C17B4_source_entry>(method_08C8CB4C), 0x30u);
    entry(&g_move_actor_entry_5, text_08CA6104, pointer_cast<Object_089C17B4_source_entry>(method_08C8CB44), 0x28u);
    entry(&g_move_actor_entry_4, text_08CA6114, pointer_cast<Object_089C17B4_source_entry>(method_08C8CB3C), 0x20u);
    entry(&g_move_actor_entry_3, text_08CA611C, pointer_cast<Object_089C17B4_source_entry>(method_08C8CB34), 0x18u);
    entry(&g_move_actor_entry_2, text_08CA6120, pointer_cast<Object_089C17B4_source_entry>(method_08C8CB2C), 0x10u);
    entry(&g_move_actor_entry_1, text_08CA6128, pointer_cast<Object_089C17B4_source_entry>(method_08C8CB24), 0x8u);
    return entry(&g_move_actor_entry_0, text_08CA6130, pointer_cast<Object_089C17B4_source_entry>(method_08C8CB1C), 0x0u);
}

// Copies the 4-float vector at `source` into self+0x90 unless `source` already points there, then stores `factor` at self+0xA0.
GT_FUNCTION(0x089C19E8u, set_vector_and_factor, Void, (Game &game, Ptr<mMoveActor> self, Ptr<Vector4> source, float factor)) {
    const Ptr<Object_089C1A1C_1> destination = address_of(self->scaled_box);
    if (destination != source) {
        const float x = source->x;
        const float w = source->w;
        const float y = source->y;
        const float z = source->z;
        bits(self->scaled_box.x) = bits_of(x);
        bits(destination->w) = bits_of(w);
        bits(destination->y) = bits_of(y);
        bits(destination->z) = bits_of(z);
    }
    bits(self->factor) = bits_of(factor);
}

// 0x089C1A1C (a0 = the object, a1 = a source box, f12 = a value): the object's word +0xCC is cleared; unless a1 is the object's box at +0xB0
// its four floats (0, 4, 8, 0xC) are copied there (the 0xC one first, the 0 one last). f12 goes to +0xC0, a four-word box at sp takes (0, 0, -1,
// -1) — the float with bits 0xBF800000 — and unless the object's box at +0xD0 is that sp box, the box gets -1 at +0xC, +0xD0 is cleared and
// +4 and +8 get 0 and -1.
GT_FUNCTION(0x089C1A1Cu, set_box_and_reset_state, Word, (Game &game, Ptr<mMoveActor> object, Ptr<Object_089C1A1C_1> source, float amount)) {
    GT_FRAME(0x10u);
    const Ptr<Vector4> rectangle = address_of(object->rectangle);
    const float empty = std::bit_cast<float>(0xBF800000u);
    object->fCC = 0.0f;
    if (rectangle != source) {
        const float w = source->w;
        const float x = source->x;
        const float y = source->y;
        const float z = source->z;
        rectangle->w = w;
        rectangle->y = y;
        rectangle->z = z;
        rectangle->x = x;
    }
    object->current_amount = amount;
    const u32 scratch = frame.at(0u);
    put(game, scratch, 0u);
    put(game, scratch + 0x4u, 0u);
    put_float(game, scratch + 0x8u, empty);
    put_float(game, scratch + 0xCu, empty);
    const Ptr<Vector4> default_box = address_of(object->fD0);
    if (default_box != scratch) {
        default_box->w = empty;
        object->fD0.x = 0.0f;
        default_box->y = 0.0f;
        default_box->z = empty;
    }
    // the asm's v0 still holds object + 0xB0
    return rectangle;
}

// 0x089C1C94: constructor 0x08A0FDD8, the 0x08CCA380 vtable, the 0x08CCA54C member at +0x38, four zeroed 0x10-byte
// blocks at +0x80/+0x90/+0xB0/+0xD0, the 1.0f / 0.3f / -1.0f fields and the byte at +0xCB; v0 = 1.
GT_FUNCTION(0x089C1C94u, mMoveActor_construct_2, Word, (Game &game, Ptr<mMoveActor> self)) {
    GT_FRAME(0x10u);
    mActor_construct(game, pointer_cast<mActor>(self));
    self->method_table = methods_of_mMoveActor;
    self->secondary_method_table = methods_08CCA54C;
    self->target_object = 0u;
    self->fD0.x = 0.0f;
    self->base_box.x = 0.0f;
    self->base_box.y = 0.0f;
    self->base_box.z = 0.0f;
    self->base_box.w = 0.0f;
    self->scaled_box.x = 0.0f;
    self->scaled_box.y = 0.0f;
    self->scaled_box.z = 0.0f;
    self->scaled_box.w = 0.0f;
    self->factor = 1.0f;
    self->rectangle.x = 0.0f;
    self->rectangle.y = 0.0f;
    self->rectangle.z = 0.0f;
    self->rectangle.w = 0.0f;
    self->current_amount = 1.0f;
    self->ratio = std::bit_cast<float>(0x3E99999Au);
    self->flip = 1u;
    self->use_offset = 0u;
    self->repeat = 0u;
    self->linear = 0u;
    self->fCC = 0.0f;
    self->fD0.w = -1.0f;
    self->fD0.y = 0.0f;
    self->fD0.z = -1.0f;
    return 1u;
}

GT_FUNCTION(0x089C1D64u, mMoveActor_construct, Void, (Game &game, Ptr<mMoveActor> self)) {
    GT_FRAME(0x10u);
    mActor_construct(game, pointer_cast<mActor>(self));
    self->method_table = methods_of_mMoveActor;
    self->secondary_method_table = methods_08CCA54C;
    self->target_object = 0u;
    const Ptr<Object_089C1A1C_1> block0 = address_of(self->base_box);
    const Ptr<Object_089C1A1C_1> block1 = address_of(self->scaled_box);
    const Ptr<Vector4> block2 = address_of(self->rectangle);
    const Ptr<Vector4> block3 = address_of(self->fD0);
    block0->x = 0.0f;
    block0->w = 0.0f;
    block0->y = 0.0f;
    block0->z = 0.0f;
    block1->x = 0.0f;
    block1->w = 0.0f;
    block1->y = 0.0f;
    block1->z = 0.0f;
    block2->x = 0.0f;
    block2->w = 0.0f;
    block2->y = 0.0f;
    block2->z = 0.0f;
    block3->x = 0.0f;
    self->fCC = 0.0f;
    block3->y = 0.0f;
    self->factor = 1.0f;
    self->current_amount = 1.0f;
    self->ratio = std::bit_cast<float>(0x3E99999Au);
    self->use_offset = 0u;
    self->repeat = 0u;
    self->linear = 0u;
    self->flip = 1u;
    block3->w = -1.0f;
    block3->z = -1.0f;
}

// moves `value` by factor * strength, and puts it on `target` when that is no farther than the size of the step
GT_FUNCTION(0x089C1FDCu, step_value_toward_target, Void, (Game &game, Ptr<float> value, Ptr<float> target, float factor, float strength)) {
    const float start = *value;
    const float goal = *target;
    const bool arrived = start == goal;
    const float step = hot::psp_mul(factor, strength);
    if (arrived) return;
    const float moved = start + step;
    const float step_size = std::bit_cast<float>(bits_of(step) & 0x7FFFFFFFu);
    bits(*value) = bits_of(moved);
    const float end = *target;
    const float distance = std::bit_cast<float>(bits_of(end - moved) & 0x7FFFFFFFu);
    if (distance <= step_size) bits(*value) = bits_of(end);
}

// --- 0x089C2278: MMoveActor::resetGeometry (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x089C2278u, MMoveActor_resetGeometry, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    mMoveActor_holder_from(game, address_of(holder), source);
                                    const Ptr<mMoveActor> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    reset_geometry(game, object + 0u);
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

// --- 0x089C22C4: MMoveActor::doFlip (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x089C22C4u, MMoveActor_doFlip, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
                                    GT_LOCAL(u32, holder, 0u);
                                    mMoveActor_holder_from(game, address_of(holder), source);
                                    const Ptr<Object_089D83F4> object = holder;
                                    if (object == 0u) gt_core_null_object_check(game);
                                    mActor_flip(game, object + 0u);
                                    return gt_core_holder_destroy(game, &holder);
                                }
}

GT_FUNCTION(0x089C2310u, mMoveActor_holder_from_2, Word, (Game &game, u32 self, u32 name)) {
    {
        GT_FRAME(0x10u);
        func_08A0FD20(game, self, &g_empty_holder);
    }
    return mMoveActor_take_or_empty(game, self, name);
}

GT_FUNCTION(0x089C2350u, func_089C2350, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0FD30(game, target, source);
}

GT_FUNCTION(0x089C2358u, func_089C2358, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0FD30(game, target, source);
}

GT_FUNCTION(0x089C2360u, func_089C2360, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0FD20(game, target, source);
}

GT_FUNCTION(0x089C2368u, func_089C2368, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0FD20(game, target, source);
}

// With three or more arguments, builds a widget, reads its position and scale and shows it.
GT_FUNCTION(0x089C2370u, set_up_from_arguments, Void, (Game &game, u32, u32 source, s32 count, Ptr<Object_089C2370_3> arguments)) {
    GT_FRAME(0x50u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    GT_LOCAL(Vector4, local_10, 0x10u);
    if (count < 3) return;
    GT_LOCAL(u32, holder, 0u);
    mMoveActor_holder_from(game, address_of(holder), source);
    GT_LOCAL(u32, text, 4u);
    mWidget_holder_from(game, address_of(text), address_of(arguments->widget_holder));
    u32 name = text;
    if (name == 0u) gt_core_null_object_check(game);
    get_rectangle_by_mode(game, name, 0u, 0u, &local_8, &local_C);
    float scale = 1.0f;
    u32 widget = holder;
    if (count >= 4) {
        const Ptr<Object_089C2370_object> object = arguments->fC;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_089C2370_table> table = object->f0;
        const float answer = call_pointer(game, table->f54, {object}).f0;
        scale = answer;
        widget = holder;
    }
    if (widget == 0u) gt_core_null_object_check(game);
    set_object_and_get_rectangle(game, widget, text);
    u32 object = arguments->f4;
    if (object == 0u) gt_core_null_object_check(game);
    u32 table = Ptr<Object_089C2370_object_v2>(object)->f0;
    const float answer_2 = call_pointer(game, Ptr<Object_089C2370_table_v2>(table)->f54, {object}).f0;
    object = arguments->f8;
    if (object == 0u) gt_core_null_object_check(game);
    table = Ptr<Object_089C2370_object_v3>(object)->f0;
    const float answer_3 = call_pointer(game, Ptr<Object_089C2370_table_v3>(table)->f54, {object}).f0;
    local_10.y = answer_3;
    const float height = local_C;
    const float width = local_8;
    widget = holder;
    local_10.x = answer_2;
    local_10.z = width;
    local_10.w = height;
    if (widget == 0u) gt_core_null_object_check(game);
    set_vector_and_factor(game, widget, &local_10, scale);
    widget = holder;
    if (widget == 0u) gt_core_null_object_check(game);
    func_089C1AD4(game, widget);
    widget = holder;
    if (widget == 0u) gt_core_null_object_check(game);
    table = Ptr<Object_089C2370_widget>(widget)->f0;
    call_pointer(game, Ptr<Object_089C2370_table_v4>(table)->f1A8, {widget, 1u});
    gt_core_holder_destroy(game, &text);
    gt_core_holder_destroy(game, &holder);
}

GT_FUNCTION(0x089C29E8u, mMoveActor_new_object, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const u32 block = frame.at(0u);
    const Ptr<mMoveActor> object = allocate_memory(game, 0xE0u, 4u);
    mMoveActor_construct(game, object);
    put(game, block, object);
    return func_08A0FD20(game, out, block);
}

GT_FUNCTION(0x089C2A38u, mMoveActor_new_object_2, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<mMoveActor> object = allocate_memory(game, 0xE0u, 0x4u);
    mMoveActor_construct(game, object);
    put(game, frame.at(0u), object);
    func_08A0FD20(game, out, frame.at(0u));
}

GT_FUNCTION(0x089C2A88u, mMoveActor_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mMoveActor_new_object_2(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x089C2C98u, func_089C2C98, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_move_actor_map_root;
    StringTree_erase_subtree(game, &g_move_actor_property_map, argument_value);
}

GT_FUNCTION(0x089C2CE8u, func_089C2CE8, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = get_move_actor_property_map(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

// Script registration of `object`: calls its virtual method at +0x108 with a temporary name string, stores a weak reference to
// the handle from mActor_the_class at +0x38, then registers the members, methods and tables of the class.
GT_FUNCTION(0x089C2D2Cu, mMoveActor_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32[2], local_8, 8u);
    GT_LOCAL(u32[2], local_10, 0x10u);
    GT_LOCAL(u32[2], local_18, 0x18u);
    GT_LOCAL(u32[2], local_20, 0x20u);
    GT_LOCAL(u32[2], local_28, 0x28u);
    GT_LOCAL(u32[2], local_30, 0x30u);
    GT_LOCAL(u32[2], local_38, 0x38u);
    const u32 name = frame.at(4u);
    const u32 method = object->method_table->registration_method;
    String_from_text(game, name, text_08CA6164, frame.at(1u));
    call_address(game, method, {object, name});
    const u32 data = word(game, name);
    const u32 representation = data - 0xCu;
    if (representation != &g_empty_string_sentinel) {
        const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
        if (remaining <= 0) String_free_block(game, representation);
    }
    const Ptr<Object_08808D54> handle = mActor_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, handle);
    register_method_by_symbol(game, object, &g_method_symbol, 0x089C2A88u);
    register_value_member_with_pair(game, object, table_member_registrations, 0x089C2370u);
    register_native_method(game, object, text_08CA61BC, 0x089C22C4u);
    register_native_method(game, object, text_08CA61C4, 0x089C2278u);
    register_attribute(game, object, text_08CA61D4, 0x089C2AC8u, 0x089C2AC8u);
    register_attribute(game, object, text_08CA61E4, 0x089C2BB0u, 0x089C2BB0u);
    put(game, frame.at(0x40u), method_08C8CBC4[0u]);
    put(game, frame.at(0x44u), g_08C8CBC8);
    local_38[0] = method_08C8CBBC[0u];
    local_38[1] = g_08C8CBC0;
    register_void_member_3(game, object, text_08CA6114, frame.at(0x40u), address_of(local_38[0]));
    local_30[0] = method_08C8CBB4[0u];
    local_30[1] = g_08C8CBB8;
    local_28[0] = method_08C8CBAC[0u];
    local_28[1] = g_08C8CBB0;
    register_member_3(game, object, text_08CA6120, address_of(local_30[0]), address_of(local_28[0]));
    local_20[0] = method_08C8CBA4[0u];
    local_20[1] = g_08C8CBA8;
    local_18[0] = method_08C8CB9C[0u];
    local_18[1] = g_08C8CBA0;
    register_member_3(game, object, text_08CA6128, address_of(local_20[0]), address_of(local_18[0]));
    local_10[0] = method_08C8CB94[0u];
    local_10[1] = g_08C8CB98;
    local_8[0] = method_08C8CB8C[0u];
    local_8[1] = g_08C8CB90;
    return register_member_3(game, object, text_08CA6130, address_of(local_10[0]), address_of(local_8[0]));
}

GT_FUNCTION(0x089C30D0u, func_089C30D0, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_move_actor_property_map(game);
    }
    func_089C2FAC(game, object);
}

GT_FUNCTION(0x089C35F0u, mMotionEvent_the_class, Word, (Game &game)) {
    return g_motion_event_class;
}

GT_FUNCTION(0x089C35FCu, mMotionEvent_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_motion_event_class = result;
    return result;
}

GT_FUNCTION(0x089C3620u, mMotionEvent_forget_class, Word, (Game &game)) {
    g_motion_event_class = 0u;
    return ((data_motion_event_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x089C362Cu, mMotionEvent_holder_class, Word, (Game &game)) {
    return mMotionEvent_the_class(game);
}

GT_FUNCTION(0x089C3754u, mMotionEvent_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_motion_event_class_record, text_08CA6240, 0x2Cu, 0x089C35FCu, 0x089C38B0u, 0x089C3620u);
    }
    return 0xFFFFu;
}

// Opens a widget: runs its virtual hook with a name, swaps its resource and registers two handlers.
GT_FUNCTION(0x089C37B0u, mMotionEvent_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0880FA20_table> table = self->method_table;
    const u32 hook = table->registration_method;
    String_from_text(game, frame.at(4u), text_08CA62A0, frame.at(1u));
    call_address(game, hook, {self, frame.at(4u)});
    const u32 text = word(game, frame.at(4u));
    const u32 header = text - 0xCu;
    if (header != &g_empty_string_sentinel) {
        if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0)
            String_free_block(game, header);
    }
    const Ptr<Object_08808D54> resource = mWidgetEvent_the_class(game);
    if (resource != 0u) gt_core_object_retain_weak(game, resource);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, resource);
    register_attribute_with_one_handler(game, self, table_motion_event_attribute_0, 0x089C3AF4u, 0u);
    return register_attribute_with_one_handler(game, self, table_motion_event_attribute_1, 0x089C3A14u, 0u);
}

GT_FUNCTION(0x089C38BCu, mMotionEvent_take_if_class, Word, (Game &game, u32 out, Ptr<Object_089C38BC_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mMotionEvent_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x089C3928u, mMotionEvent_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_089C3928_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = mMotionEvent_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x089C39D4u, mMotionEvent_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_08965854(game, out, &g_empty_holder);  // a holder that holds nothing
    mMotionEvent_take_or_empty(game, out, source);
}

// 0x089C3A94: call 0x08965854(a0, 0x08CF6ED8); tail 0x089C3928(a0, a1).
GT_FUNCTION(0x089C3A94u, mMotionEvent_holder_from_2, Word, (Game &game, u32 self, u32 other)) {
    {
        GT_FRAME(0x10u);
        func_08965854(game, self, &g_empty_holder);
    }
    return mMotionEvent_take_or_empty(game, self, other);
}

GT_FUNCTION(0x089C3AD4u, func_089C3AD4, Word, (Game &game, u32 target, u32 source)) {
    return func_08965844(game, target, source);
}

GT_FUNCTION(0x089C3ADCu, func_089C3ADC, Word, (Game &game, u32 target, u32 source)) {
    return func_08965844(game, target, source);
}

GT_FUNCTION(0x089C3AE4u, func_089C3AE4, Word, (Game &game, u32 target, u32 source)) {
    return func_08965854(game, target, source);
}

GT_FUNCTION(0x089C3AECu, func_089C3AEC, Word, (Game &game, u32 target, u32 source)) {
    return func_08965854(game, target, source);
}

GT_FUNCTION(0x089C3C94u, func_089C3C94, Word, (Game &game, Ptr<mMotionEvent> self)) {
    self->method_table = methods_of_mMotionEvent;
    return mWidgetEvent_destroy_2(game, pointer_cast<Object_08965984>(self));
}

GT_FUNCTION(0x089C3CA4u, mMotionEvent_destroy, Word, (Game &game, Ptr<mMotionEvent> self)) {
    self->method_table = methods_of_mMotionEvent;
    return mWidgetEvent_destroy_2(game, pointer_cast<Object_08965984>(self));
}

GT_FUNCTION(0x089C3CB4u, mMotionEvent_destroy_and_free, Void, (Game &game, Ptr<mMotionEvent> self)) {
    self->method_table = methods_of_mMotionEvent;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08965A3Cu, {self});
    }
    free_memory(game, self);
}

} // namespace gt::game
