// Structured rewrites of functions from 08808F2C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C98.hpp"
#include "gt/globals/08CBA.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08808F2C {

using namespace gt::game::structured;

namespace {

// Drops one reference to the reference-counted string whose characters start at `text`; the shared empty one is left alone.
static void release_string_501(Runtime &rt, AllegrexContext &ctx, u32 text, u32 allocator_slot) {
    const u32 header = text - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, allocator_slot});
    }
}

} // namespace

} // namespace st_08808F2C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08808F2C;

// Fills the holder at `destination` from a four-entry descriptor array: looks up a node by the first object's name and the
// second entry, selects its child list by the third, collects the children (after an optional callback at t0) that the
// fourth entry's +0x9C method yields, attaches them to a holder (+0xA0, when the flag byte flag_word is 0) and a sink (+0x88),
// and returns destination.
GT_FUNCTION(0x08808F2Cu, load_map_and_array_from_xml, Void, (Game &game, u32 destination, s32 count, Ptr<Object_08808F2C_2> array, u32 flag_word, u32 callback)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x90u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_20, 0x20u);
    GT_LOCAL(Object_08808690_1, local_24, 0x24u);
    GT_LOCAL(u32, local_28, 0x28u);
    GT_LOCAL(u32, local_2C, 0x2Cu);
    GT_LOCAL(Object_08A5BAD8, local_30, 0x30u);
    GT_LOCAL(Object_08A5BAD8, local_34, 0x34u);
    GT_LOCAL(u32, local_38, 0x38u);
    GT_LOCAL(u32, local_40, 0x40u);
    GT_LOCAL(u32, local_44, 0x44u);
    GT_LOCAL(u32, local_48, 0x48u);
    GT_LOCAL(u32[3], local_4C, 0x4Cu);
    local_4C[1] = destination;
    local_4C[2] = flag;
    if (count < 4) {
        Holder_copy_2(game, destination, &g_empty_holder);
        return;
    }
    const u32 first = array->f0;
    if (first == 0u) gt_core_null_object_check(game);
    call_virtual(game, first, 0xCu, {address_of(local_24), first});
    get_xml_file_text(game, address_of(local_28), &local_24);
    const u32 text = local_24.text;
    if (text - 0xCu != &g_empty_string_sentinel) {
        if (signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) {
            String_free_block(game, text - 0xCu);
        }
    }
    Holder_copy_3(game, address_of(local_2C), address_of(array->holder));
    const u32 owner = local_28;
    if (owner == 0u) gt_core_null_object_check(game);
    call_virtual(game, owner, 0x70u, {address_of(local_20), owner, address_of(local_2C)});
    mDomNodeList_holder_from(game, &local_30.core, address_of(local_20));
    gt_core_holder_destroy(game, &local_20);
    if (local_30.core == 0u) {
        const u32 name_owner = local_2C;
        if (name_owner == 0u) gt_core_null_object_check(game);
        call_virtual(game, name_owner, 0xCu, {address_of(local_48), name_owner});
        Holder_copy_2(game, local_4C[1], &g_empty_holder);
        release_string_501(game.rt, game.ctx, local_48, frame.at(2u));
        gt_core_holder_destroy(game, &local_30.core);
        gt_core_holder_destroy(game, &local_2C);
        gt_core_holder_destroy(game, &local_28);
        return;
    }
    get_item_or_default(game, address_of(local_34), local_30.core, 0u);
    Holder_copy_3(game, address_of(local_38), array + 8u);
    const u32 selector = local_34.core;
    if (selector == 0u) gt_core_null_object_check(game);
    call_virtual(game, selector, 0x70u, {address_of(local_18), selector, address_of(local_38)});
    mDomNodeList_holder_from(game, &local_1C, address_of(local_18));
    gt_core_holder_reset(game, &local_30, local_1C);
    gt_core_holder_destroy(game, &local_1C);
    gt_core_holder_destroy(game, &local_18);
    if (local_30.core == 0u) {
        const u32 name_owner = local_38;
        if (name_owner == 0u) gt_core_null_object_check(game);
        call_virtual(game, name_owner, 0xCu, {address_of(local_48), name_owner});
        Holder_copy_2(game, local_4C[1], &g_empty_holder);
        release_string_501(game.rt, game.ctx, local_48, frame.at(1u));
        gt_core_holder_destroy(game, &local_38);
        gt_core_holder_destroy(game, &local_34.core);
        gt_core_holder_destroy(game, &local_30.core);
        gt_core_holder_destroy(game, &local_2C);
        gt_core_holder_destroy(game, &local_28);
        return;
    }
    GT_LOCAL(u32, list_node, 0x3Cu);
    const u32 total = func_08A40BF8(game, local_30.core);
    Holder_copy_3(game, address_of(list_node), array + 0xCu);
    hMap_new_object(game, &local_40);
    ArrayObject_make(game, &local_44, total);
    u32 attached = 0u;
    if (signed_of(total) > 0) {
        for (u32 index = 0u; index != total; ++index) {
            const Ptr<Object_08A40BF8> source = local_30.core;
            if (source == 0u) gt_core_null_object_check(game);
            get_item_or_default(game, address_of(local_14), source, index);
            gt_core_holder_reset(game, &local_34, local_14);
            gt_core_holder_destroy(game, &local_14);
            const Ptr<mDomNode> entry = local_34.core;
            if (entry == 0u) gt_core_null_object_check(game);
            build_attribute_map(game, pointer_cast<Object_08A419E0>(&local_48), entry);
            const u32 child_source = local_48;
            if (child_source == 0u) gt_core_null_object_check(game);
            call_virtual(game, child_source, 0x9Cu, {address_of(local_4C[0]), child_source, address_of(list_node)});
            u32 child = local_4C[0];
            if (child != 0u) {
                if (callback != 0u) {
                    call_virtual(game, child, 0xCu, {address_of(local_C), child});
                    call_address(game, callback, {address_of(local_10), address_of(local_C)});
                    gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(&local_4C[0]), local_10);
                    gt_core_holder_destroy(game, &local_10);
                    release_string_501(game.rt, game.ctx, local_C, frame.at(0u));
                    child = local_4C[0];
                }
                if (child != 0u) {
                    if (local_4C[2] == 0u) {
                        const u32 holder = local_40;
                        if (holder == 0u) gt_core_null_object_check(game);
                        call_virtual(game, holder, 0xA0u, {holder, address_of(local_4C[0]), address_of(local_48)});
                    }
                    const u32 sink = local_44;
                    if (sink == 0u) gt_core_null_object_check(game);
                    call_virtual(game, sink, 0x88u, {sink, attached, address_of(local_4C[0])});
                    ++attached;
                }
            }
            gt_core_holder_destroy(game, &local_4C[0]);
            gt_core_holder_destroy(game, &local_48);
        }
    }
    const Ptr<Object_08808F2C_sink> sink = local_44;
    if (sink == 0u) gt_core_null_object_check(game);
    Holder_make_empty(game, address_of(local_4));
    const Ptr<Object_08808F2C_vector> vector = address_of(sink->f14);
    const u32 begin = sink->f14.f0;
    const u32 size = static_cast<u32>(signed_of(vector->end - begin) >> 2);
    if (attached < size) {
        erase_holder_range(game, pointer_cast<Object_089E8408_current>(vector), begin + attached * 4u, sink->f14.end);
    } else {
        fill_insert_holder_copies(game, pointer_cast<Object_089E8408_current>(vector), sink->f14.end, attached - size, &local_4);
    }
    gt_core_holder_destroy(game, &local_4);
    if (local_4C[2] != 0u) {
        Holder_copy_3(game, local_4C[1], &local_44);
    } else {
        create_object_for_owner(game, address_of(local_8), address_of(local_40), address_of(local_44));
        Holder_copy_3(game, local_4C[1], &local_8);
        gt_core_holder_destroy(game, &local_8);
    }
    gt_core_holder_destroy(game, &local_44);
    gt_core_holder_destroy(game, &local_40);
    gt_core_holder_destroy(game, &list_node);
    gt_core_holder_destroy(game, &local_38);
    gt_core_holder_destroy(game, &local_34.core);
    gt_core_holder_destroy(game, &local_30.core);
    gt_core_holder_destroy(game, &local_2C);
    gt_core_holder_destroy(game, &local_28);
}

// Builds into `self` (a holder) the selection of a child list through the 0x08808640 callback and flag 1; the result goes
// through a local holder: moved into self unless self is that local, which is destroyed afterwards.
GT_FUNCTION(0x088094DCu, adhoc_init_0049D4_loadCarArray, Word, (Game &game, u32 self, u32 count, Ptr<Object_08808F2C_2> array)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local, 0u);
    load_map_and_array_from_xml(game, address_of(local), count, array, 1u, 0x08808640u);
    if (self != address_of(local)) gt_core_holder_reset(game, self, local);
    return gt_core_holder_destroy(game, &local);
}

// Builds into `self` (a holder) the selection of a child list through the 0x088085B8 callback and flag 0; the result goes
// through a local holder: moved into self unless self is that local, which is destroyed afterwards.
GT_FUNCTION(0x08809528u, adhoc_init_0049D4_loadCourseMap, Word, (Game &game, u32 self, u32 count, Ptr<Object_08808F2C_2> array)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local, 0u);
    load_map_and_array_from_xml(game, address_of(local), count, array, 0u, 0x088085B8u);
    if (self != address_of(local)) gt_core_holder_reset(game, self, local);
    return gt_core_holder_destroy(game, &local);
}

// Allocates a 0xF0-byte block (4-aligned) on `self`, runs 0x0880A574 on it and hands it in a local holder to
// 0x08969190(self, &holder); returns that call's result.
GT_FUNCTION(0x0880A7C4u, mRenderControlFace_new_object, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    const Ptr<mRenderControlFace> block = allocate_memory(game, 0xF0u, 4u);
    mRenderControlFace_construct(game, block);
    put(game, frame.at(0u), block);
    return Holder_copy_7(game, self, frame.at(0u));
}

// Resets `out` with the empty string and tail-calls 0x0880AC18(out, source).
GT_FUNCTION(0x0880AD24u, mSpectatorDisplayFace_holder_from_2, Void, (Game &game, u32 out, u32 source)) {
    {
        GT_FRAME(0x10u);
        Holder_copy_7(game, out, &g_empty_holder);
    }
    mSpectatorDisplayFace_take_or_empty(game, out, source);
}

// Destroys the object at `self`: stores the vtables 0x08CBA3A0 and 0x08CBA5D8, releases the member at +0xEC through its
// first virtual with the pointer at +0xE8, clears both words and tail-calls 0x0896BC0C(self).
GT_FUNCTION(0x0880AEC4u, mSpectatorDisplayFace_destroy, Word, (Game &game, Ptr<mSpectatorDisplayFace> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mSpectatorDisplayFace;
        self->second_method_table = methods_08CBA5D8;
        const Ptr<u32> helper = self->inner_object.method_table;
        if (helper != 0u) {
            call_virtual(game, helper, 0u, {helper, self->inner_object.f0});
            self->inner_object.method_table = 0u;
            self->inner_object.f0 = 0u;
        }
    }
    return mWidget_destroy_2(game, pointer_cast<mWidget>(self));
}

// Frees the object at `self`: stores the vtables 0x08CBA3A0 and 0x08CBA5D8, releases the member at +0xEC through its
// first virtual with the pointer at +0xE8, clears both words, calls 0x0896BC0C(self) and tail-calls
// 0x08A5BC54(self, 0xF0, 4).
GT_FUNCTION(0x0880AF30u, mSpectatorDisplayFace_destroy_and_free, Void, (Game &game, Ptr<mSpectatorDisplayFace> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mSpectatorDisplayFace;
        self->second_method_table = methods_08CBA5D8;
        const Ptr<u32> helper = self->inner_object.method_table;
        if (helper != 0u) {
            call_virtual(game, helper, 0u, {helper, self->inner_object.f0});
            self->inner_object.method_table = 0u;
            self->inner_object.f0 = 0u;
        }
        mWidget_destroy_2(game, pointer_cast<mWidget>(self));
    }
    free_memory(game, self);
}

// Registers the service setup for mode a0: 1 runs 0x08B88BA0 then tail-calls 0x08A92114 with six arguments, 0 tail-calls
// 0x08B88C48, and when a1 is not 0xFFFF (or a0 is neither 0 nor 1) returns 0xFFFF or 1.
GT_FUNCTION(0x0880B678u, mSceneFace_enlist_class, Word, (Game &game, u32 mode, u32 flag)) {
    u32 tail = 0u;
    {
        GT_FRAME(0x10u);
        if (mode == 1u) {
            if (flag != 0xFFFFu) return 0xFFFFu;
            Class_08CBCD30_construct(game, &g_scene_face_class_record, text_08C98420, 0u);
            tail = 0x08A92114u;
        } else if (mode == 0u) {
            if (flag != 0xFFFFu) return 0xFFFFu;
            tail = 0x08B88C48u;
        } else {
            return 1u;
        }
    }
    if (tail == 0x08A92114u) return call_address(game, tail, {data_scene_face_enlist_record, text_08C98430, 0xF0u, 0x0880B648u, 0x0880C578u, 0x0880B66Cu}).v0;
    else return call_address(game, tail, {&g_scene_face_class_record, 0xFFFFu}).v0;
}

} // namespace gt::game
