// Structured rewrites of functions from 08A09530 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB9.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A09530 {

using namespace gt::game::structured;

namespace {

// Drops one reference of the reference-counted text whose characters start at `text`; the shared empty text is left alone.
static void release_text_083(Runtime &rt, AllegrexContext &ctx, u32 text, u32 spare) {
    const u32 header = text - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, spare});
}

// Builds a {tag, empty text, -1, target} record at `record`, hands it to virtual +8 of `stream`, then releases the record's text.
static void read_record_083(Runtime &rt, AllegrexContext &ctx, u32 stream, u32 record, u32 spare, u32 tag, u32 target, u32 third,
                            u32 fourth) {
    put(rt, record + 4u, &g_empty_string_table);
    put(rt, record + 8u, 0xFFFFFFFFu);
    put(rt, record, tag);
    put(rt, record + 0xCu, target);
    call_virtual(rt, ctx, stream, 8u, {stream, record, third, fourth});
    const u32 text = word(rt, record + 4u);
    put(rt, record, methods_08CCD990);
    release_text_083(rt, ctx, text, spare);
}

} // namespace

} // namespace st_08A09530
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A09530;

// Under the lock at 0x08CF61B0: tells the member at `member_offset` about (key, object), then, if the field at `field_offset` is set,
// stores a handle to the object in the entry 0x08A98C1C gives and passes that entry on with the key.
static u32 publish_object_083(Game &game, u32 object, u32 key, u32 member_offset, u32 field_offset) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(Object_08A5BAD8, local_24, 0x24u);
    const u32 lock = &g_m_actor_effect_mutex;
    gt_libc_page_heap_heap_lock(game, lock);
    if (word(game, object + member_offset) != 0u) {
        const u32 pair = frame.at(0x20u);
        const u32 pair_end = frame.at(0x28u);
        for (u32 slot = pair; slot != pair_end; slot += 4u) Holder_make_empty(game, slot);

        GT_LOCAL(u32, key_handle, 0x18u);
        local_14 = key;
        Holder_copy_2(game, address_of(key_handle), address_of(local_14));
        if (pair != address_of(key_handle)) gt_core_holder_reset(game, pair, key_handle);
        gt_core_holder_destroy(game, &key_handle);

        GT_LOCAL(u32, object_handle, 0x10u);
        local_C = object;
        Holder_copy_2(game, address_of(object_handle), address_of(local_C));
        if (address_of(local_24) != address_of(object_handle)) {
            gt_core_holder_reset(game, &local_24, object_handle);
        }
        gt_core_holder_destroy(game, &object_handle);

        GT_LOCAL(u32, result, 0x1Cu);
        Holder_make_empty(game, address_of(result));
        const u32 member = word(game, object + member_offset);
        if (member == 0u) gt_core_null_object_check(game);
        call_virtual(game, member, 0xCCu, {member, address_of(result), 2u, pair});
        gt_core_holder_destroy(game, &result);
        for (u32 slot = pair_end; slot != pair;) {
            slot -= 4u;
            gt_core_holder_destroy(game, slot);
        }
    }
    if (word(game, object + field_offset) != 0u) {
        GT_LOCAL(u32, entry_handle, 0x1Cu);
        GT_LOCAL(u32, object_handle, 8u);
        ArrayObject_make(game, &entry_handle, 1u);
        const u32 destination = word(game, entry_handle + 0x14u);
        local_4 = object;
        Holder_copy_2(game, address_of(object_handle), address_of(local_4));
        if (destination != address_of(object_handle)) gt_core_holder_reset(game, destination, object_handle);
        gt_core_holder_destroy(game, &object_handle);
        add_new_script_event_2(game, address_of(local_0), key, object, object + field_offset, address_of(entry_handle));
        func_089A9324(game, key, &local_0);
        gt_core_holder_destroy(game, &local_0);
        gt_core_holder_destroy(game, &entry_handle);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

// Stores `enabled` in bit 5 of the flags at self+0x1A0; when set and the vector at self+0x100 is empty, resizes it to one
// 16-byte element per cell of the grid (bounds at +0xE8..+0xF8, step 4) and initialises each element from self+0x10C.
GT_FUNCTION(0x08A09530u, set_color_grid_enabled, Void, (Game &game, Ptr<mImageFace> self, u32 enabled_word)) {
    const u32 enabled = enabled_word & 0xFFu;
    GT_FRAME(0x30u);
    const u32 flags = with_bit_field(self->grid_flags, enabled, 5u, 1u);
    self->grid_flags = flags;
    if ((flags & 0x20u) == 0u) {
        return;
    }
    const Ptr<Object_089E8408_current> elements = self + 0x100u;
    const Ptr<Object_089F9B34> old_begin = elements->f0[0u];
    const Ptr<Object_08BF0C9C_1> old_end = elements->f0[1u];
    if (old_begin != old_end) {
        return;
    }
    const u32 max_x = self->grid_max_x;
    const u32 max_y = self->grid_max_y;
    const u32 min_x = self->grid_min_x;
    const u32 min_y = self->grid_min_y;
    const s32 columns = (signed_of(max_x - min_x) >> 2) + 1;
    const s32 rows = (signed_of(max_y - min_y) >> 2) + 1;
    const s32 count = signed_of(static_cast<u32>(columns) * static_cast<u32>(rows));
    const u32 element = frame.at(0u);
    construct_with_default_record_2(game, element);
    const Ptr<Object_08BF0C9C_1> end = elements->f0[1u];
    const Ptr<Object_089F9B34> begin = elements->f0[0u];
    const s32 size = signed_of(end - begin) >> 4;
    if (static_cast<u32>(count) < static_cast<u32>(size)) {
        erase_16_byte_range(game, elements, begin + static_cast<u32>(count) * 16u, pointer_cast<Object_089F7BD4_1>(end));
    } else {
        fill_insert_16_byte_elements(game, elements, end, static_cast<u32>(count - size), element);
    }
    destroy_range_and_free(game, element);
    for (s32 i = 0; i < count; ++i) {
        assign_element_vector_and_word(game, elements->f0[0u] + static_cast<u32>(i) * 16u, address_of(self->face_color));
    }
}

// Has `stream` (a1) fill the member at self+0x130, then calls 0x08A075E4 on self (a0).
GT_FUNCTION(0x08A0A4ECu, mColorFace_load_MColorFace_emission_color, Word, (Game &game, Ptr<Object_08A075E4> self, Ptr<u32> stream)) {
    GT_FRAME(0x30u);
    read_record_083(game.rt, game.ctx, stream, frame.at(4u), frame.at(0u), methods_08CCE190, self + 0x130u, self + 0x130u, *stream);
    return update_value_is_one_flag(game, self);
}

// Has `stream` (a1) fill the member at self+0x180, then calls 0x08A0761C on self (a0).
GT_FUNCTION(0x08A0A5A0u, read_second_value, Word, (Game &game, Ptr<Object_08A0761C> self, Ptr<u32> stream)) {
    GT_FRAME(0x30u);
    read_record_083(game.rt, game.ctx, stream, frame.at(4u), frame.at(0u), methods_08CCE190, self + 0x180u, self + 0x180u, *stream);
    return update_both_values_one_flag(game, self);
}

// Passes the result of 0x0896422C for `color` to 0x08B2A034, which gets the three output pointers.
GT_FUNCTION(0x08A0AD9Cu, convert_color_to_hsv, Void, (Game &game, u32 color, Ptr<float> hue_out, Ptr<float> saturation_out, Ptr<float> value_out)) {
    const Ptr<float> hue = hue_out;
    const Ptr<float> saturation = saturation_out;
    const Ptr<float> value = value_out;
    u32 converted = 0u;
    {
        GT_FRAME(0x10u);
        converted = pack_color(game, color);
    }
    convert_packed_color_to_hsv(game, converted, hue, saturation, value);
}

// When mode (a2) is 2, reads a target object from args (a3), stores a value in its +0x1C and replaces the weak
// reference in its +0x20.
GT_FUNCTION(0x08A0BC44u, initialize_from_arguments, Word, (Game &game, u32, u32 source, u32 mode, Ptr<Object_08A0BC44_3> args)) {
    GT_FRAME(0x30u);
    if (mode != 2u) {
        return 2u;
    }
    GT_LOCAL(u32, target_handle, 0u);
    GT_LOCAL(u32, value_handle, 4u);
    GT_LOCAL(u32, object_handle, 8u);
    mCancelEvent_holder_from(game, address_of(target_handle), source);
    mRenderContext_holder_from(game, &value_handle, pointer_cast<Object_089AB2C4_1>(args));
    mWidget_holder_from(game, address_of(object_handle), address_of(args->widget_holder));
    u32 target = target_handle;
    if (target == 0u) gt_core_null_object_check(game);
    Ptr<Object_08A0BC44_target>(target)->f1C = value_handle;
    target = target_handle;
    if (target == 0u) gt_core_null_object_check(game);
    const u32 object = object_handle;
    if (object != 0u) gt_core_object_retain_weak(game, object);
    const u32 previous = Ptr<Object_08A0BC44_target_v2>(target)->f20;
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    Ptr<Object_08A0BC44_target_v2>(target)->f20 = object;
    gt_core_holder_destroy(game, &object_handle);
    gt_core_holder_destroy(game, &value_handle);
    return gt_core_holder_destroy(game, &target_handle);
}

// Destructor of the object in a0: releases the weak owner (+0x74) and the holders at +0x70..+0x64, runs the base
// destructor 0x089BBAC8 and frees the 0x78-byte block.
GT_FUNCTION(0x08A102D8u, mActor_destroy_and_free, Void, (Game &game, Ptr<mActor> self)) {
    {
        GT_FRAME(0x10u);
        const u32 owner = word(game, self + 0x74u);
        self->method_table = methods_of_mActor;
        self->second_method_table = methods_08CB92DC;
        if (owner != 0u) gt_core_object_release_weak(game, owner);
        gt_core_holder_destroy(game, self + 0x70u);
        gt_core_holder_destroy(game, self + 0x6Cu);
        gt_core_holder_destroy(game, self + 0x68u);
        gt_core_holder_destroy(game, address_of(self->core_holder));
        mNode_destroy_2(game, pointer_cast<mNode>(self));
    }
    free_memory(game, self);
}

// (out, source, mode, args). Mode 0: puts a bool object made from bit 19 of the source object's +0x60 into the holder `out`.
// Mode 1: asks args[0] (virtual +0x30) and calls virtual +0x1B4 (yes) or +0x1B0 (no) of the source object.
GT_FUNCTION(0x08A10468u, mActor_pause, Word, (Game &game, u32 out, Ptr<Object_08969500_3> source, u32 mode, Ptr<Object_08A10468_3> args)) {
    GT_FRAME(0x20u);
    if (mode == 0u) {
        GT_LOCAL(u32, holder, 8u);
        mActor_holder_from_2(game, address_of(holder), source);
        const Ptr<Object_08A10468_object> object = holder;
        if (object == 0u) gt_core_null_object_check(game);
        GT_LOCAL(u32, result, 0xCu);
        adhoc_new_bool_object(game, address_of(result), bit_field(object->flags, 19u, 1u));
        if (out != address_of(result)) gt_core_holder_reset(game, out, result);
        gt_core_holder_destroy(game, &result);
        return gt_core_holder_destroy(game, &holder);
    }
    if (mode != 1u) {
        return 1u;
    }
    const u32 asked = args->pause_request;
    if (asked == 0u) gt_core_null_object_check(game);
    const bool yes = call_virtual(game, asked, 0x30u, {asked}).v0 != 0u;
    const u32 holder = frame.at(yes ? 4u : 0u);
    mActor_holder_from_2(game, holder, source);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, yes ? 0x1B4u : 0x1B0u, {object});
    return gt_core_holder_destroy(game, holder);
}

// (object, key): under the lock, notifies the member at +0x6C and, when +0x64 is set, records the object for the key.
GT_FUNCTION(0x08A10820u, func_08A10820, Void, (Game &game, Ptr<Object_089B5008> object, Ptr<Object_08809BB0_1> key)) {
    publish_object_083(game, object, key, 0x6Cu, 0x64u);
}

// (object, key): under the lock, notifies the member at +0x70 and, when +0x68 is set, records the object for the key.
GT_FUNCTION(0x08A10A88u, func_08A10A88, Word, (Game &game, Ptr<Object_08A10A88> object, Ptr<Object_08809BB0_1> key)) {
    return publish_object_083(game, object, key, 0x70u, 0x68u);
}

} // namespace gt::game

