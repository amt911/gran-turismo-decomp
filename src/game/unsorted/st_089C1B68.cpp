// Structured rewrites of functions from 089C1B68 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CC9.hpp"
#include "gt/globals/08CCA.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/0883.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089C1B68 {

using namespace gt::game::structured;

namespace {

// Destroys the elements of the {begin, end, capacity end} array at `array`, then frees its storage.
static void release_array_350(Runtime &rt, AllegrexContext &ctx, u32 array, u32 destroy_range, u32 scratch,
                              bool word_elements) {
    call(rt, ctx, destroy_range, {word(rt, array), word(rt, array + 4u), scratch});
    const u32 begin = word(rt, array);
    u32 bytes = word(rt, array + 8u) - begin;
    if (word_elements) bytes &= ~3u;
    give(ctx, begin);
    if (begin != 0u) call(rt, ctx, 0x08A5BC54u, {begin, bytes, 4u});
}

// The part 0x089CB164, 0x089CB2B4 and 0x089CB3F4 share: sets the two vtables, releases the four arrays and runs the
// base destructor. `scratch` is four bytes of the caller's stack, one for each array.
static void destroy_four_arrays_350(Runtime &rt, AllegrexContext &ctx, u32 object, u32 scratch) {
    put(rt, object, methods_of_mMBox);
    put(rt, object + 0x38u, methods_08CCA230);
    give(ctx, methods_08CCA230);
    release_array_350(rt, ctx, object + 0x150u, 0x08C01F00u, scratch + 3u, false);
    release_array_350(rt, ctx, object + 0x144u, 0x08C01F00u, scratch + 2u, false);
    release_array_350(rt, ctx, object + 0x138u, 0x08BEEA84u, scratch + 1u, true);
    release_array_350(rt, ctx, object + 0x12Cu, 0x08BEEA84u, scratch, true);
    call(rt, ctx, 0x08A0DD40u, {object});
}

} // namespace

} // namespace st_089C1B68
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089C1B68;

// The body of 0x089C6CB0 and 0x089C6DA4, which differ only in which flag byte of the settings object they handle.
static u32 access_setting_flag_350(Game &game, u32 destination, u32 context, u32 mode, u32 value_holder, u32 flag_offset) {
    GT_FRAME(0x20u);
    if (mode == 0u) {
        GT_LOCAL(u32, settings_holder, 4u);
        GT_LOCAL(u32, boxed, 8u);
        mManager_holder_from(game, &settings_holder, context);
        const u32 settings = settings_holder;
        if (settings == 0u) gt_core_null_object_check(game);
        adhoc_new_bool_object(game, address_of(boxed), u8_at(game, settings + flag_offset));
        if (destination != address_of(boxed)) gt_core_holder_reset(game, destination, boxed);
        gt_core_holder_destroy(game, &boxed);
        return gt_core_holder_destroy(game, &settings_holder);
    }
    if (mode != 1u) {
        return 1u;
    }
    GT_LOCAL(u32, settings_holder, 0u);
    mManager_holder_from(game, &settings_holder, context);
    const u32 settings = settings_holder;
    if (settings == 0u) gt_core_null_object_check(game);
    const u32 value = word(game, value_holder);
    if (value == 0u) gt_core_null_object_check(game);
    const u32 flag = call_virtual(game, value, 0x30u, {value}).v0;
    put8(game, settings + flag_offset, flag);
    return gt_core_holder_destroy(game, &settings_holder);
}

// Copy of the object at a1 into the one at a0: base part, two 16-byte vectors, a float, +0xC4 and four flag bytes;
// +0xB0 is zeroed and +0xD0 reset to {0, 0, -1, -1}. A null source stops after the base copy.
GT_FUNCTION(0x089C1B68u, mMoveActor_copy_from, Word, (Game &game, Ptr<mMoveActor> object, Ptr<Object_08835168_1> source)) {
    GT_FRAME(0x30u);
    mActor_copy_from(game, pointer_cast<mActor>(object), source);
    if (source == 0u) {
        return source + 0x80u;
    }
    object->target_object = 0u;
    for (u32 offset = 0x80u; offset <= 0x90u; offset += 0x10u) {
        const Ptr<Object_089C1B68_to> to = object + offset;
        const Ptr<Object_089C1B68_from> from = source + offset;
        if (to == from) continue;
        const u32 last = from->fC;
        const u32 first = from->f0;
        const u32 second = from->f4;
        const u32 third = from->f8;
        to->fC = last;
        to->f4 = second;
        to->f8 = third;
        to->f0 = first;
    }
    bits(object->factor) = source->fA0;

    object->rectangle.w = 0.0f;
    object->rectangle.y = 0.0f;
    object->rectangle.z = 0.0f;
    object->rectangle.x = 0.0f;

    const u32 flag_cb = source->fCB;
    const u32 field_c4 = source->fC4;
    const u32 flag_c8 = source->fC8;
    const u32 flag_c9 = source->fC9;
    const u32 flag_ca = source->fCA;
    object->current_amount = 1.0f;
    bits(object->ratio) = field_c4;
    object->use_offset = flag_c8;
    object->repeat = flag_c9;
    object->linear = flag_ca;
    object->flip = flag_cb;

    object->fD0.w = -1.0f;
    object->fD0.x = 0.0f;
    object->fD0.y = 0.0f;
    object->fD0.z = -1.0f;
    return flag_c8;
}

// Allocates a 0x2C-byte block, constructs it from a1, a2, f12 and f13, and hands it to the holder at a0.
GT_FUNCTION(0x089C3B74u, create_motion_event, Word, (Game &game, u32 holder, u32 first, u32 second, float first_float, float second_float)) {
    GT_FRAME(0x40u);
    const Ptr<Object_08965984> block = allocate_memory(game, 0x2Cu, 4u);
    mMotionEvent_construct(game, block, first, second, first_float, second_float);
    put(game, frame.at(0u), block);
    return func_08965854(game, holder, frame.at(0u));
}

// Script accessor of the settings flag byte at +0x44: mode (a2) 0 boxes it into the holder at a0, mode 1 sets it
// from the value object held at a3. Other modes return 1.
GT_FUNCTION(0x089C6CB0u, mManager_merge_mode, Word, (Game &game, u32 destination, u32 context, u32 mode, u32 value_holder)) {
    return access_setting_flag_350(game, destination, context, mode, value_holder, 0x44u);
}

// Script accessor of the settings flag byte at +0x45: mode (a2) 0 boxes it into the holder at a0, mode 1 sets it
// from the value object held at a3. Other modes return 1.
GT_FUNCTION(0x089C6DA4u, mManager_link_mode, Word, (Game &game, u32 destination, u32 context, u32 mode, u32 value_holder)) {
    return access_setting_flag_350(game, destination, context, mode, value_holder, 0x45u);
}

// Replaces the node at object+0x2C with a new one holding two empty tree headers; the old node, if any, is first
// passed in a 0xC-byte record to 0x08B5C078 with object+0x30.
GT_FUNCTION(0x089C843Cu, push_tree_pair, Void, (Game &game, Ptr<Object_089C4FD4> object)) {
    GT_FRAME(0x10u);
    if (object->node != 0u) {
        const Ptr<Object_089C843C_record> record = allocate_memory(game, 0xCu, 4u);
        if (record + 8u != 0u) {
            const Ptr<Object_0896BF44> old_node = object->node;
            record->old_node = old_node;
        }
        ListNode_hook(game, pointer_cast<Object_089613A8>(record), address_of(object->f30));
    }
    const Ptr<Object_0896BF44> node = static_cast<u32>(operator_new(game, 0x30u));
    const Ptr<Object_08B5F174> first_header = address_of(node->string_tree);
    const Ptr<Object_0896BF44> second_tree = node + 0x18u;
    const Ptr<Object_08B5F174> second_header = node + 0x1Cu;
    node->string_tree.entry.f0 = 0u;
    node->string_tree.rightmost.f0 = first_header;
    node->string_tree.node_colour = 0u;
    node->string_tree.parent.root = 0u;
    node->string_tree.leftmost.leftmost = first_header;
    second_tree->string_tree.rightmost.f0 = second_header;
    second_tree->string_tree.node_colour = 0u;
    second_tree->string_tree.entry.f0 = 0u;
    second_tree->string_tree.parent.root = 0u;
    second_tree->string_tree.leftmost.leftmost = second_header;
    object->node = node;
}

// Deleting destructor of the object at a0: releases its four arrays and base, then frees its 0x170 bytes.
GT_FUNCTION(0x089CB164u, mMBox_destroy_and_free, Void, (Game &game, Ptr<Object_08966DA4> object)) {
    GT_FRAME(0x30u);
    destroy_four_arrays_350(game.rt, game.ctx, object, frame.at(0u));
    free_memory(game, object);
}

// Static initialiser / finaliser of the global at 0x08CF4F40: a0 is 1 to construct or 0 to destroy, a1 the
// priority, which must be 0xFFFF.
GT_FUNCTION(0x089CBF78u, init_or_destroy_mutex, Word, (Game &game, u32 phase, u32 priority)) {
    if (priority != 0xFFFFu) return 0xFFFFu;
    if (phase == 1u) {
        return LightMutex_create(game, &g_string_mutex);
    } else if (phase == 0u) {
        return LightMutex_delete_mutex(game, &g_string_mutex);
    }
    return 0xFFFFu;
}

// Returns what 0x0896EFAC answers for (object, a1, record) if non-zero. Otherwise tries the key at record+0x28;
// if handled, copies object+0x198 to +0x1A8 and returns 1, else 0.
GT_FUNCTION(0x089CD2C8u, mListBox_handle_item_key_event, Word, (Game &game, Ptr<Object_0896E9F4_1> object, u32 event, Ptr<Object_089CD2C8_2> record)) {
    GT_FRAME(0x10u);
    const u32 answer = mWidget_dispatch_top_bit_event(game, pointer_cast<mWidget>(object), event, record);
    if (answer != 0u) {
        return answer;
    }
    const u32 key = record->key;
    u32 handled = is_previous_item_key(game, object, key);
    if (handled == 0u) handled = is_next_item_key(game, object, key);
    if (handled == 0u) {
        return answer;
    }
    object->style.fB8 = object->style.fA8;
    return 1u;
}

// Builds the object at a0 from the resource named by 0x08C8CCC4 and bit 6 of the flags at a1+0x14C; without that
// resource only the vtable is set. Returns the object.
GT_FUNCTION(0x089CD884u, construct_name_from_flag, Void, (Game &game, Ptr<u32> object, Ptr<Object_089CD884_1> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B20920, name, 4u);
    set_entries_and_count_2(game, &name, data_magnify_type_names);
    const u32 resource = find_value_by_numeric_key(game, pointer_cast<Object_08B20968>(&name), bit_field(source->flags, 6u, 1u));
    if (resource != 0u) {
        String_from_text(game, pointer_cast<Object_08B85EB8>(object), resource, frame.at(0u));
    } else {
        *object = pointer_cast<u32>(&g_empty_string_table);
    }
}

// Runs 0x089CDFC4 on a0 while holding the mutex at 0x08CF5134, and returns its result.
GT_FUNCTION(0x089CDFF0u, count_elements_locked, Word, (Game &game, Ptr<Object_0896E9F4_1> object)) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, &g_m_list_box_selection_mutex);
    const u32 result = count_current_vector_elements(game, object);
    gt_libc_page_heap_heap_unlock(game, &g_m_list_box_selection_mutex);
    return result;
}

} // namespace gt::game

