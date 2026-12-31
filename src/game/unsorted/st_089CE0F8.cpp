// Structured rewrites of functions from 089CE0F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA6.hpp"
#include "gt/globals/08CBC.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Count of the object's entries from 0x089CDFC4, plus one when its word at +0x188 is set.
GT_FUNCTION(0x089CE0F8u, count_entries_with_extra, Word, (Game &game, Ptr<Object_0896E9F4_1> object)) {
    GT_FRAME(0x10u);
    const u32 extra = object->style.f98 != 0u ? 1u : 0u;
    const u32 count = count_current_vector_elements(game, object);
    return extra + count;
}

// The entry count (0x089CE0F8) of the object, read under the lock at 0x08CF5134.
GT_FUNCTION(0x089CE124u, count_entries_locked, Word, (Game &game, Ptr<Object_0896E9F4_1> object)) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, &g_m_list_box_selection_mutex);
    const u32 count = count_entries_with_extra(game, object);
    gt_libc_page_heap_heap_unlock(game, &g_m_list_box_selection_mutex);
    return count;
}

// Turns (object, index) into a valid entry index or -1. With bit 2 of the flags at +0x14C the index wraps around the
// count; otherwise it must be inside the list.
GT_FUNCTION(0x089CE170u, normalize_entry_index, Word, (Game &game, Ptr<Object_0896E9F4_1> object, s32 index)) {
    GT_FRAME(0x10u);
    const s32 count = signed_of(count_current_vector_elements(game, object));
    if (count <= 0) {
        return 0xFFFFFFFFu;
    }
    if ((object->style.f5C & 4u) != 0u) {
        s32 wrapped = remainder(index, count);
        if (wrapped < 0) wrapped += count;
        return static_cast<u32>(wrapped);
    }
    if (index >= 0 && index < signed_of(count_entries_with_extra(game, object))) {
        return static_cast<u32>(index);
    }
    return 0xFFFFFFFFu;
}

// Only in mode 3 (third argument): builds three temporary holders from the argument block (fourth argument) and passes
// their values, with the result of the block object's virtual +0x3C, to 0x089CF330.
GT_FUNCTION(0x089CF6D4u, MListBox_setItemWidget, Word, (Game &game, u32, u32 source, u32 mode, Ptr<Object_089CF6D4_3> block)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    if (mode != 3u) {
        return 3u;
    }
    GT_LOCAL(u32, first, 8u);
    GT_LOCAL(u32, second, 0xCu);
    GT_LOCAL(u32, third, 0x10u);
    mListBox_holder_from(game, address_of(first), source);
    local_4 = block->f4;
    func_089AB244(game, &second, address_of(local_4));
    local_0 = block->f8;
    func_08969188(game, &third, address_of(local_0));
    const Ptr<Object_0896E9F4_1> value = first;
    if (value == 0u) gt_core_null_object_check(game);
    const u32 object = block->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 result = call_virtual(game, object, 0x3Cu, {object}).v0;
    set_item_widget_2(game, value, result, second, &third);
    gt_core_holder_destroy(game, &third);
    gt_core_holder_destroy(game, &second);
    return gt_core_holder_destroy(game, &first);
}

// Steps the object's current index (+0x198) forward by up to `steps` usable entries and moves to the result with
// 0x089CE914. Answers 1 when it moved, 0 otherwise.
GT_FUNCTION(0x089CFAB8u, advance_current_index_2, Word, (Game &game, Ptr<Object_0896E9F4_1> object, s32 steps)) {
    GT_FRAME(0x20u);
    u32 index = object->style.fA8;
    if (steps <= 0) {
        return 0u;
    }
    s32 taken = 0;
    while (true) {
        const u32 wraps = object->style.f5C & 4u;
        ++index;
        if (wraps == 0u) {
            const u32 count = count_entries_locked(game, object);
            if (index == count) {
                if ((object->style.f5C & 2u) == 0u) {
                    // Stop on the last entry.
                    index = count_entries_locked(game, object) - 1u;
                    break;
                }
                index = 0u;
            }
            if (index == object->style.fA8) {
                return 0u;
            }
        }
        if (get_record_flag_bit20_locked(game, object, index) != 0u && get_record_flag_bit17_locked(game, object, index) == 0u) continue;
        ++taken;
        if (taken == steps) break;
    }
    if (index == object->style.fA8) {
        return 0u;
    }
    mListBox_set_focus_index(game, object, index);
    return 1u;
}

// Only in mode 1 (third argument): makes a bool object from 0x089CFC00(value, the holder object's virtual +0x3C) and
// stores it in the target holder (first argument). The fourth argument is the holder.
GT_FUNCTION(0x089D1118u, MListBox_getItemVisible, Word, (Game &game, u32 target, u32 receiver, u32 mode, Ptr<Object_089D1118_3> holder)) {
    GT_FRAME(0x30u);
    if (mode != 1u) {
        return 1u;
    }
    GT_LOCAL(u32, temporary, 0u);
    GT_LOCAL(u32, source, 4u);
    mListBox_holder_from(game, address_of(source), receiver);
    const Ptr<Object_0896E9F4_1> value = source;
    if (value == 0u) gt_core_null_object_check(game);
    const u32 object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 result = call_virtual(game, object, 0x3Cu, {object}).v0;
    const u32 flag = get_record_flag_bit0_locked(game, value, result);
    adhoc_new_bool_object(game, address_of(temporary), flag);
    if (target != address_of(temporary)) gt_core_holder_reset(game, target, temporary);
    gt_core_holder_destroy(game, &temporary);
    return gt_core_holder_destroy(game, &source);
}

// Mode (third argument) 0: formats the current value with 0x089CC8DC into the destination holder (first argument).
// Mode 1: builds a string from the text (fourth argument) and hands it to 0x089D2EA8 with the current value.
GT_FUNCTION(0x089D2EC4u, mListBox_update_notify, Word, (Game &game, u32 destination, u32 target_handle, u32 mode, Ptr<u32> text)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, built, 0u);
    GT_LOCAL(u32, source, 4u);
    GT_LOCAL(Object_089D2EA8_1, string, 8u);
    if (mode == 0u) {
        mListBox_holder_from(game, address_of(source), target_handle);
        const Ptr<Object_089CC8DC_1> value = source;
        if (value == 0u) gt_core_null_object_check(game);
        get_update_notify(game, address_of(built), value);
        if (destination != address_of(built)) gt_core_holder_reset(game, destination, built);
        gt_core_holder_destroy(game, &built);
        return gt_core_holder_destroy(game, &source);
    }
    if (mode != 1u) return 1u;
    mListBox_holder_from(game, address_of(source), target_handle);
    Holder_copy_3(game, address_of(string), text);
    const u32 value = source;
    if (value == 0u) gt_core_null_object_check(game);
    set_update_notify(game, value, &string);
    gt_core_holder_destroy(game, &string.holder);
    return gt_core_holder_destroy(game, &source);
}

// Mode (third argument) 0: formats the current value with 0x089CC908 into the destination holder (first argument).
// Mode 1: builds a string from the text (fourth argument) and hands it to 0x089D2FB0 with the current value.
GT_FUNCTION(0x089D2FCCu, mListBox_visible_notify, Word, (Game &game, u32 destination, u32 target_handle, u32 mode, Ptr<u32> text)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, built, 0u);
    GT_LOCAL(u32, source, 4u);
    GT_LOCAL(Object_089D2FB0_1, string, 8u);
    if (mode == 0u) {
        mListBox_holder_from(game, address_of(source), target_handle);
        const Ptr<Object_089CC908_1> value = source;
        if (value == 0u) gt_core_null_object_check(game);
        get_visible_notify(game, address_of(built), value);
        if (destination != address_of(built)) gt_core_holder_reset(game, destination, built);
        gt_core_holder_destroy(game, &built);
        return gt_core_holder_destroy(game, &source);
    }
    if (mode != 1u) return 1u;
    mListBox_holder_from(game, address_of(source), target_handle);
    Holder_copy_3(game, address_of(string), text);
    const u32 value = source;
    if (value == 0u) gt_core_null_object_check(game);
    set_visible_notify(game, value, &string);
    gt_core_holder_destroy(game, &string.f0);
    return gt_core_holder_destroy(game, &source);
}

// Sets up the object (first argument): sends it a formatted text through virtual +0x108, keeps a weak reference to the
// handle of 0x08965418 at +0x38 and registers its handlers.
GT_FUNCTION(0x089D64B8u, mKeyEvent_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x20u);
    const u32 text = frame.at(0x4u);
    const u32 method = object->method_table->registration_method;
    String_from_text(game, text, text_08CA6E2C, frame.at(0x1u));
    call_pointer(game, method, {object, text});
    const u32 data = word(game, text);
    const u32 header = data - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const s32 references = signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
        if (references <= 0) String_free_block(game, header);
    }
    const Ptr<Object_08808D54> handle = mWidgetEvent_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> old = word(game, object + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, object + 0x38u, handle);
    register_value_member_with_pair(game, object, table_member_registrations, 0x089D5E94u);
    register_attribute_with_one_handler(game, object, text_08CA6E38, 0x089D60F4u, 0u);
    register_attribute(game, object, text_08CA6E44, 0x089D6190u, 0x089D6190u);
    register_attribute(game, object, text_08CA6E4C, 0x089D6284u, 0x089D6284u);
    return register_attribute_with_one_handler(game, object, text_08CA6E54, 0x089D6070u, 0u);
}

// Destructor of the object: sets its vtables, drops the reference of the string at +0x78 (unless it is the shared empty
// one) and runs the base destructor 0x08A101F8.
GT_FUNCTION(0x089D8CB0u, mInterpolator_destroy, Word, (Game &game, Ptr<mInterpolator> object)) {
    GT_FRAME(0x20u);
    const u32 data = object->attribute_name;
    object->method_table = methods_of_mInterpolator;
    const u32 header = data - 0xCu;
    object->method_table_2 = methods_08CBCFCC;
    if (header != &g_empty_string_sentinel) {
        const s32 references = signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
        if (references <= 0) String_free_block(game, header);
    }
    return mActor_destroy_2(game, pointer_cast<mActor>(object));
}

// Value (+8) of the item at `index` (virtual +0x1D0). With the byte at +0x8C set the index counts from the end
// (virtual +0x1C8 is the count) and the answer is whether the value is zero.
GT_FUNCTION(0x089DA370u, get_part_side, Word, (Game &game, Ptr<Object_089D83F4> object, Ptr<Object_089DA370_1> index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_089D842C_table> table = object->method_table;
    const u32 reversed = object->delay_flag;
    const u32 getter = table->lookup_method;
    if (reversed != 0u) {
        const u32 count = call_pointer(game, table->part_lookup_method, {object, index}).v0;
        index = count - index - 1u;
    }
    const Ptr<Object_089DA370_item> item = call_address(game, getter, {object, index}).v0;
    const u32 value = item->side;
    if (object->delay_flag != 0u) {
        return value == 0u ? 1u : 0u;
    } else {
        return value;
    }
}

// Under the lock at 0x08CF5428, rebuilds the holder at +0x13C from the text at +0x134 when forced (second argument) or
// still empty, then sets the word at +0x1B8.
GT_FUNCTION(0x089DB454u, reload_image_from_name, Word, (Game &game, Ptr<mImageShape> object, u32 force_word)) {
    const u32 force = force_word & 0xFFu;
    GT_FRAME(0x30u);
    gt_libc_page_heap_heap_lock(game, &g_m_image_shape_image_mutex);
    if (force != 0u || object->image_id == 0u) {
        const u32 text = object->image_path;
        const u32 length = word(game, text - 0xCu);
        const Ptr<u32> target = object + 0x13Cu;
        if (length != 0u) {
            GT_LOCAL(u32, built, 4u);
            const Ptr<Object_089A41A8> made = resolve_cached_live_target(game, pointer_cast<Object_089BD4DC>(object));
            const u32 flags = word(game, object + 0x140u);
            get_or_create_value_object(game, &built, made, address_of(object->image_path), bit_field(flags, 2u, 1u), bit_field(flags, 1u, 1u), flags & 1u);
            if (target != address_of(built)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(target), built);
            gt_core_holder_destroy(game, &built);
        } else {
            GT_LOCAL(u32, empty, 0u);
            func_089E4C14(game, &empty, &g_empty_holder);
            if (target != address_of(empty)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(target), empty);
            gt_core_holder_destroy(game, &empty);
        }
    }
    object->reload_flag = 1u;
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, &g_m_image_shape_image_mutex));
}

} // namespace gt::game
