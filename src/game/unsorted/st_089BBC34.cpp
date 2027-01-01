// Structured rewrites of functions from 089BBC34 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CF6.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Command handler (a0 = destination holder, a1 = source for 0x089BB3A8, a2 = mode, a3 = object). Mode 0 copies into the destination
// the holder that 0x08A76AAC builds from the owner's word at +0x4C; mode 1 hands two 0x089BB3A8 results to 0x089BA420. Else returns 1.
GT_FUNCTION(0x089BBC34u, handle_holder_command, Word, (Game &game, u32 destination, u32 source, u32 mode, u32 object)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    if (mode == 0u) {
        mNode_holder_from(game, address_of(local_8), source);
        const Ptr<Object_089BBC34_owner> owner = local_8;
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 field_4c = owner->f4C;
        local_C = field_4c;
        Holder_copy_2(game, address_of(local_10), address_of(local_C));
        const u32 built = local_10;
        if (destination != address_of(local_10)) gt_core_holder_reset(game, destination, built);
        gt_core_holder_destroy(game, &local_10);
        return gt_core_holder_destroy(game, &local_8);
    }
    if (mode != 1u) return 1u;
    mNode_holder_from(game, address_of(local_4), source);
    const Ptr<Object_089BA420> target = local_4;
    if (target == 0u) gt_core_null_object_check(game);
    mNode_holder_from(game, address_of(local_0), object);
    const Ptr<Object_089BA420_1> value = local_0;
    pass_values_to_other(game, target, value);
    gt_core_holder_destroy(game, &local_0);
    return gt_core_holder_destroy(game, &local_4);
}

// When a2 is 1: takes the object 0x089BB3A8 gives for a1, asks the record at *a3 (virtual +0x5C) for a value and passes it to
// 0x089BD694 on that object. Any other a2 returns 1.
GT_FUNCTION(0x089BD844u, MNode_unloadExternalNode, Word, (Game &game, u32, u32 source, u32 mode, Ptr<Object_089BD844_3> record_ref)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    if (mode != 1u) return 1u;
    mNode_holder_from(game, address_of(local_4), source);
    const Ptr<Object_089BD694> object = local_4;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 record = record_ref->record;
    if (record == 0u) gt_core_null_object_check(game);
    call_virtual(game, record, 0x5Cu, {address_of(local_0), record});
    unload_external_node(game, object, address_of(local_0));
    Symbol_release(game, &local_0);
    return gt_core_holder_destroy(game, &local_4);
}

// Looks up the key (a2) for the object (a0) into the holder at a1. The key in D_08CF6F10 builds the holder directly; otherwise
// the lookups are tried in turn until *a1 is set, the last one being virtual +0x10C of the object's member at +0x3C.
GT_FUNCTION(0x089BDD18u, mNode_find_value_by_key, Word, (Game &game, Ptr<Object_089B3448> self, Ptr<Object_089BD8EC_1> out, Ptr<u32> key)) {
    u32 result = 0u;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const u32 special_key = g_mnode_key;
    if (*key == special_key) {
        const Ptr<Object_089B3448> built = get_linked_or_self(game, self);
        local_0 = built;
        func_08A7C0E0(game, &local_4, address_of(local_0));
        build_named_value_wrapper(game, address_of(local_8), key, address_of(local_4));
        const u32 copied = local_8;
        if (out != address_of(local_8)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), copied);
        gt_core_holder_destroy(game, &local_8);
        return gt_core_holder_destroy(game, &local_4);
    }
    const u32 hook = self->hook;
    if (hook != 0u) {
        load_external_node(game, pointer_cast<Object_08968668>(self), out, key);
        const u32 found = out->found;
        result = found;
        if (found != 0u) return result;
        func_08A7D708(game, self, out, key);
    } else {
        func_08A7D708(game, self, out, key);
    }
    const u32 found = out->found;
    result = found;
    if (found != 0u) return result;
    const Ptr<Object_089B3448> member = self->link;
    if (member == 0u) return result;
    const u32 field_4 = member->f4;
    if (field_4 == 0u) return field_4;
    call_virtual(game, member, 0x10Cu, {member, out, key});
    return store_cache_entry_locked(game, pointer_cast<Object_08808D54>(self), key, out);
}

// When a2 is 1: takes the object 0x089BB3A8 gives for a1, asks the record at *a3 (virtual +0x5C) for a value and passes it with a
// fresh 0x08A5D438 holder to 0x089BD8EC. Any other a2 returns 1.
GT_FUNCTION(0x089BDE34u, MNode_loadExternalNode, Word, (Game &game, u32, u32 source, u32 mode, Ptr<Object_089BDE34_3> record_ref)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_089BD8EC_1, local_8, 8u);
    if (mode != 1u) return 1u;
    func_08A5D438(game, &local_8.found);
    mNode_holder_from(game, address_of(local_4), source);
    const Ptr<Object_08968668> object = local_4;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 record = record_ref->record;
    if (record == 0u) gt_core_null_object_check(game);
    call_virtual(game, record, 0x5Cu, {address_of(local_0), record});
    load_external_node(game, object, &local_8, &local_0);
    Symbol_release(game, &local_0);
    gt_core_holder_destroy(game, &local_4);
    return gt_core_holder_destroy(game, &local_8.found);
}

// Fits the object's picture (scale at +0x234 and +0x22C) into the screen: writes the x, y, width and height floats to a1, a2,
// a3 and t0. A 0x780 wide screen at least 0x438 high uses a fixed placement; otherwise the picture is scaled and centred.
GT_FUNCTION(0x089BEA78u, fit_picture_to_screen, Void, (Game &game, Ptr<Object_089BE884> object, Ptr<float> out_x, Ptr<float> out_y, Ptr<float> out_width, Ptr<float> out_height)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    const u32 display = word(game, object + 0x264u);
    local_0 = 0u;
    local_4 = 0u;
    if (display == 0u) gt_core_null_object_check(game);
    call_virtual(game, display, 0x74u, {display, address_of(local_0), address_of(local_4)});
    get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(object), 0u, 0u, &local_8, &local_C);
    const float x_scale = static_cast<float>(signed_of(object->movie_data.f8));
    const float y_scale = static_cast<float>(signed_of(func_08A197F0(game, address_of(object->movie_data))));
    const u32 width = local_0;
    if (width == 0x780u) {
        const bool low_screen = s32_at(game, address_of(local_4)) < 0x438;
        if (!low_screen) {
            const float height = y_scale * 1088.0f / 1080.0f;
            *out_y = 0.0f;
            *out_x = 0.0f;
            *out_width = x_scale;
            *out_height = height;
            return;
        }
    }
    const float screen_height = local_C;
    const float screen_width = local_8;
    const float by_height = screen_height / y_scale;
    const float by_width = screen_width / x_scale;
    const float ratio = by_height < by_width ? by_height : by_width;
    const float height = psp_mul(ratio, y_scale);
    *out_width = psp_mul(ratio, x_scale);
    *out_height = height;
    *out_x = (screen_width - *out_width) * 0.5f;
    *out_y = (screen_height - *out_height) * 0.5f;
}

// When a2 > 0: passes the float that virtual +0x54 of the object at *a3 returns to 0x089BF5D0 on the object 0x089BEE4C gives for a1.
GT_FUNCTION(0x089BF634u, MMovieFace_setAudioFadeOut, Void, (Game &game, u32, u32 source, s32 count, Ptr<Object_089BF634_3> object_ref)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (count <= 0) return;
    mMovieFace_holder_from(game, address_of(local_0), source);
    const Ptr<Object_089BF5D0> owner = local_0;
    if (owner == 0u) gt_core_null_object_check(game);
    const Ptr<Object_089BF634_object> object = object_ref->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 method = object->method_table->f54;
    low_word_before(game, method);
    const float value = call_pointer(game, method, {object}).f0;
    set_audio_fade_out(game, owner, value);
    gt_core_holder_destroy(game, &local_0);
}

// Under the lock at a0 + 0x2B0, stores a1 and a2 at +8 and +0xC of the block at a0 + 0x22C.
GT_FUNCTION(0x089BF6C0u, set_video_size, Void, (Game &game, Ptr<Object_089BF6C0> self, u32 first_value, u32 second_value)) {
    const u32 lock = self + 0x2B0u;
    const Ptr<Object_089BF6C0_block> block = address_of(self->video_size_block);
    {
        GT_FRAME(0x20u);
        gt_libc_page_heap_heap_lock(game, lock);
        block->fC = second_value;
        block->first_size = first_value;
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// When a2 > 0: passes what virtual +0x40 of the object at *a3 returns to 0x089BF71C on the object 0x089BEE4C gives for a1.
GT_FUNCTION(0x089BF78Cu, MMovieFace_setVideoRange, Void, (Game &game, u32, u32 source, s32 count, Ptr<Object_089BF78C_3> object_ref)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (count <= 0) return;
    mMovieFace_holder_from(game, address_of(local_0), source);
    const Ptr<Object_089BF71C> owner = local_0;
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 object = object_ref->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_virtual(game, object, 0x40u, {object}).v0;
    set_video_range(game, owner, value);
    gt_core_holder_destroy(game, &local_0);
}

// When a2 > 0: builds a value from a3 (0x08A94DA0) and passes it to 0x089BF818 on the object 0x089BEE4C gives for a1.
GT_FUNCTION(0x089BF86Cu, MMovieFace_setKey, Void, (Game &game, u32, u32 source, s32 count, u32 extra)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_089BF818_1, local_4, 4u);
    if (count <= 0) return;
    hByteData_holder_from(game, pointer_cast<u32>(&local_4), extra);
    mMovieFace_holder_from(game, address_of(local_0), source);
    const Ptr<Object_089BF818> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    set_key_locked(game, object, &local_4);
    gt_core_holder_destroy(game, &local_0);
    gt_core_holder_destroy(game, pointer_cast<u32>(&local_4));
}

// When a2 > 0: builds a holder from a3 (0x08A85940) and passes what 0x08A855E8 reads from it to 0x089BEA14 on the object
// 0x089BEE4C gives for a1.
GT_FUNCTION(0x089BFA78u, MMovieFace_setAudioIndex, Void, (Game &game, u32, u32 source, s32 count, u32 extra)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    if (count <= 0) return;
    convert_to_integer_2(game, &local_4, extra);
    mMovieFace_holder_from(game, address_of(local_0), source);
    const Ptr<Object_089BEA14> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881B068> held = local_4;
    if (held == 0u) gt_core_null_object_check(game);
    const u32 value = func_08A855E8(game, held);
    set_audio_index(game, object, value);
    gt_core_holder_destroy(game, &local_0);
    gt_core_holder_destroy(game, &local_4);
}

// When a2 > 0: takes the objects 0x089BEE4C gives for a1 and a3, and passes what 0x089BF170 returns for the second one to
// 0x089BFC50 on the first.
GT_FUNCTION(0x089BFCA8u, MMovieFace_refOther, Void, (Game &game, u32, u32 first_source, s32 count, u32 second_source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    if (count <= 0) return;
    mMovieFace_holder_from(game, address_of(local_0), first_source);
    mMovieFace_holder_from(game, address_of(local_4), second_source);
    const u32 first = local_0;
    if (first == 0u) gt_core_null_object_check(game);
    const Ptr<Object_089BF170> second = local_4;
    if (second == 0u) gt_core_null_object_check(game);
    const Ptr<Object_089BFC50_1> value = get_held_object_slot(game, second);
    set_movie_face_held_object(game, first, value);
    gt_core_holder_destroy(game, &local_4);
    gt_core_holder_destroy(game, &local_0);
}

} // namespace gt::game
