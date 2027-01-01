// Structured rewrites of functions from 089A43E8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA4.hpp"
#include "gt/globals/08CBA.hpp"
#include "gt/globals/08CF3.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089A43E8 {

using namespace gt::game::structured;

namespace {

// Drops one reference of the string whose characters are at `data` (header 0xC bytes before, count at data - 4) unless it is the shared empty one.
static void release_string_065(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    give(ctx, &g_empty_string_sentinel);
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// One step of the owner's sub-state (+0x1C) on the child at `child_offset`: starts it (virtual +0x1B0) once, then
// tells whether the sub-state is 1 and the child (if any) has flag 0x40000 of +0x60 clear.
static bool child_done_065(Runtime &rt, AllegrexContext &ctx, u32 owner, u32 child_offset) {
    if (word(rt, owner + 0x1Cu) == 0u) {
        const u32 child = word(rt, owner + child_offset);
        put(rt, owner + 0x1Cu, 1u);
        if (child != 0u) call_virtual(rt, ctx, child, 0x1B0u, {child});
    }
    if (word(rt, owner + 0x1Cu) != 1u) return false;
    const u32 child = word(rt, owner + child_offset);
    return child == 0u || (word(rt, child + 0x60u) & 0x40000u) == 0u;
}

} // namespace

} // namespace st_089A43E8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089A43E8;

// Returns the word at `offset` of the object in a0, read while holding the lock at 0x08CF4994.
static u32 locked_field_065(Game &game, u32 object, u32 offset) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, data_root_transition_lock);
    const u32 value = word(game, object + offset);
    gt_libc_page_heap_heap_unlock(game, data_root_transition_lock);
    return value;
}

// When a2 > 0: asks the item held at *a3 (virtual +0xC) for a string, looks it up with the object 0x089A354C gives,
// wraps the answer in a new bool object and stores that in the holder a0.
GT_FUNCTION(0x089A43E8u, MRootWindow_existGpbBinary, Void, (Game &game, u32 owner, Ptr<Object_0880B184_2> receiver, u32 count, Ptr<Object_089A43E8_3> holder)) {
    GT_FRAME(0x30u);
    if (signed_of(count) <= 0) return;
    GT_LOCAL(Object_089A32C4_1, text, 4u);
    GT_LOCAL(u32, source, 8u);
    GT_LOCAL(u32, result, 0xCu);
    mRootWindow_holder_from(game, address_of(source), receiver);
    const Ptr<Object_0880BEB0_1> unit = source;
    if (unit == 0u) gt_core_null_object_check(game);
    const u32 item = holder->item;
    if (item == 0u) gt_core_null_object_check(game);
    call_virtual(game, item, 0xCu, {address_of(text), item});
    const u32 found = has_key_locally_or_shared(game, unit, &text);
    adhoc_new_bool_object(game, address_of(result), found);
    const u32 object = result;
    if (owner != address_of(result)) gt_core_holder_reset(game, owner, object);
    gt_core_holder_destroy(game, &result);
    release_string_065(game.rt, game.ctx, text.string_rep, frame.at(0x0u));
    gt_core_holder_destroy(game, &source);
}

// When a2 > 0: takes a string from the first argument object (*a3, virtual +0xC), looks it up in the unit made from a1,
// and stores in the holder a0 an object built from the result (0x08A44D9C) or, when there is none, from 0x08CF6ED8.
GT_FUNCTION(0x089A44F0u, MRootWindow_getGpbBinary, Void, (Game &game, u32 out, Ptr<Object_0880B184_2> source, u32 count, Ptr<Object_089A44F0_3> arguments)) {
    GT_FRAME(0x40u);
    if (signed_of(count) <= 0) return;
    const u32 object = arguments->f0;
    if (object == 0u) gt_core_null_object_check(game);
    GT_LOCAL(u32, text, 0x10u);
    call_virtual(game, object, 0xCu, {address_of(text), object});
    GT_LOCAL(u32, unit_holder, 0xCu);
    mRootWindow_holder_from(game, address_of(unit_holder), source);
    const Ptr<Object_0880BEB0_1> unit = unit_holder;
    if (unit == 0u) gt_core_null_object_check(game);
    GT_LOCAL(u8, kind, 1u);
    GT_LOCAL(u32, detail, 0x14u);
    const Ptr<Object_0880D054_2> found = lookup_unit_entry_by_key(game, unit, &text, &kind, &detail);
    gt_core_holder_destroy(game, &unit_holder);
    const u32 detail_value = detail;
    u32 made;
    if (found == 0u) {
        made = frame.at(0x8u);
        func_08A44960(game, made, &g_empty_holder);
    } else {
        made = frame.at(0x4u);
        create_blob_holder_2(game, made, found, detail_value, kind);
    }
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    gt_core_holder_destroy(game, made);
    release_string_065(game.rt, game.ctx, text, frame.at(0x0u));
}

// When *a2 is set and the map at a0 + 0x16C passes the 0x08BF63A8 check: finds the string key a1 (inserting a default
// record if missing) and assigns *a2 to the holder at +0x14 of the record.
GT_FUNCTION(0x089A54A0u, assign_value_by_key, Word, (Game &game, Ptr<Object_089A4250> self, Ptr<u32> key, Ptr<Object_089A54A0_2> output)) {
    GT_FRAME(0x40u);
    const u32 wanted = output->key;
    if (wanted == 0u) {
        return wanted;
    }
    const Ptr<Object_0896BF44> map = address_of(self->map);
    const u32 first = find_holder_map_entry(game, map, key);
    const u32 end = self + 0x170u;
    if (first != end) return first;
    Ptr<Object_08B5F174> record = find_holder_map_lower_bound(game, map, key);
    Ptr<Object_08B5F174> result = record;
    bool insert = record == end;
    if (!insert) {
        const Ptr<Object_08838DA8_1> text = *key;
        const u32 length = word(game, text - 0xCu);
        const Ptr<Object_08838DA8_1> record_text = record->entry.f0;
        const u32 record_length = word(game, record_text - 0xCu);
        const u32 shorter = record_length < length ? record_length : length;
        s32 order = signed_of(length - record_length);
        const Ptr<Object_08B5F174> compared = gt_libc_memcmp(game, text, record->entry.f0, shorter); result = compared;
        if (compared != 0u) order = signed_of(compared);
        insert = order < 0;
    }
    if (insert) {
        GT_LOCAL(Object_08A5BAB8, fallback, 4u);
        const u32 entry = frame.at(0x10u);  // {key string, holder}
        GT_LOCAL(u32, built, 0x14u);
        gt_core_holder_copy_2(game, &fallback, &g_empty_holder);
        String_copy(game, entry, key);
        func_089FE2F0(game, address_of(built), &fallback.core_holder);
        record = insert_holder_map_hinted(game, map, record, entry);
        gt_core_holder_destroy(game, &built);
        release_string_065(game.rt, game.ctx, word(game, entry), frame.at(0x0u));
        result = gt_core_holder_destroy(game, &fallback.core_holder);
    }
    const Ptr<u32> target = record + 0x14u;
    if (output != target) return gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(target), output->key);
    return result;
}

// Empties the tree at self + 0x16C: destroys the nodes from the root and resets the header.
GT_FUNCTION(0x089A56E0u, clear_tree_3, Void, (Game &game, Ptr<Object_08968668> self)) {
    const Ptr<Object_08BF7980> tree = address_of(self->tree);
    const u32 header = self + 0x170u;
    GT_FRAME(0x10u);
    destroy_holder_tree(game, tree, tree->root);
    tree->f10 = header;
    tree->f14 = 0u;
    tree->header = header;
    tree->root = 0u;
}

// Constructor of the object in a0: base init, vtables, flags at +0x138, an empty list at +0x13C and two empty trees
// at +0x154 and +0x16C.
GT_FUNCTION(0x089A5BCCu, mRootWindow_construct, Void, (Game &game, Ptr<Object_08968668> object)) {
    GT_FRAME(0x20u);
    construct_box_base(game, pointer_cast<mBox>(object));
    object->method_table = pointer_cast<Object_089BC2CC_table>(methods_of_mRootWindow);
    object->secondary_method_table = methods_08CBAF78;
    object->mode = 0u;
    object->focus_flags = 0u;
    String_from_text(game, object + 0x128u, text_08CA4F10, frame.at(0x0u));

    const u32 empty_text = &g_empty_string_table;
    u32 flags = word(game, object + 0x138u);
    flags = with_bit_field(flags, 0u, 0u, 4u) | 0x10u;
    flags = with_bit_field(flags, 0u, 5u, 2u);
    put(game, object + 0x138u, flags);
    object->f130 = empty_text;
    const Ptr<Object_08BF5ADC> list = address_of(object->focus_list);
    object->playback_name = empty_text;
    put(game, object + 0x134u, 0u);
    const u32 option = g_global_flag;
    list->next = list;
    flags = with_bit_field(flags, option, 7u, 1u) | 0x100u;
    flags = with_bit_field(flags, 0u, 9u, 1u);
    put(game, object + 0x138u, flags);
    list->f4 = list;
    object->focused_widget = 0u;
    object->tooltip_face = 0u;
    object->f14C = 0u;
    func_089F09DC(game, address_of(object->held_handle), &g_empty_holder);

    const Ptr<Object_08BF738C> first_tree = object + 0x154u;
    const Ptr<Object_08BF7980> second_tree = address_of(object->tree);
    const u32 first_header = object + 0x158u;
    const u32 second_header = object + 0x170u;
    first_tree->f14 = 0u;
    first_tree->f10 = first_header;
    first_tree->f4 = 0u;
    first_tree->root = 0u;
    first_tree->header = first_header;
    second_tree->f10 = second_header;
    second_tree->f4 = 0u;
    second_tree->f14 = 0u;
    second_tree->root = 0u;
    second_tree->header = second_header;
    const u32 state = object->state_flags | 1u;
    object->state_flags = state;
    mWidget_set_packing(game, pointer_cast<Object_08808D54>(object), 0u);
    const u32 options = object->flags | 8u;
    object->flags = options;
}

// Returns the word at +0x18 of the object in a0, read under the lock at 0x08CF4994.
GT_FUNCTION(0x089A6EA4u, get_first_state, Word, (Game &game, u32 object)) {
    return locked_field_065(game, object, 0x18u);
}

// Returns the word at +0x1C of the object in a0, read under the lock at 0x08CF4994.
GT_FUNCTION(0x089A6F38u, get_second_state, Word, (Game &game, u32 object)) {
    return locked_field_065(game, object, 0x1Cu);
}

// Returns the word at +0x14 of the object in a0, read under the lock at 0x08CF4994.
GT_FUNCTION(0x089A70D4u, get_root_transition_held_value, Word, (Game &game, u32 object)) {
    return locked_field_065(game, object, 0x14u);
}

// Under the lock, advances the state (+0x18) of the owner a0 when the child being waited on (+0x20, then +0x24) is
// done, mirrors it to +0x38 and, unless it reached 3, calls 0x089A8978(a1, the object 0x089A717C gave).
GT_FUNCTION(0x089A7414u, advance_transition_state, Void, (Game &game, Ptr<mRootTransition> owner, Ptr<Object_08809BB0_1> context)) {
    {
        GT_FRAME(0x20u);
        const Ptr<Object_08808D54> object = mRootTransition_root_window(game, owner);
        if (object == 0u) return;
        gt_libc_page_heap_heap_lock(game, data_root_transition_lock);
        u32 state = owner->first_state;
        if (state == 0u) {
            if (child_done_065(game.rt, game.ctx, owner, 0x20u)) {
                state = 1u;
                owner->first_state = state;
                owner->second_state = 0u;
            } else {
                state = owner->first_state;
            }
        } else if (state == 2u) {
            if (child_done_065(game.rt, game.ctx, owner, 0x24u)) {
                state = 3u;
                owner->second_state = 2u;
                owner->first_state = state;
            } else {
                state = owner->first_state;
            }
        }
        owner->current_state = state;
        if (state != 3u) func_089A8978(game, context, object);
    }
    gt_libc_page_heap_heap_unlock(game, data_root_transition_lock);
}

} // namespace gt::game
