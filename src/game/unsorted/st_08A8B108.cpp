// Structured rewrites of functions from 08A8B108 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB1.hpp"
#include "gt/globals/08CB2.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A8B108 {

using namespace gt::game::structured;

namespace {

// Takes the word at node + 0x14 as an entry, clears its byte +0x20 while 0x08A8FA4C(self, key_slot, entry +0x14) runs, then
// puts the byte back.
static void notify_entry_598(Runtime &rt, AllegrexContext &ctx, u32 self, u32 node, u32 key_slot) {
    u32 entry = word(rt, node + 0x14u);
    const u32 first_entry = entry;
    if (entry == 0u) {
        call(rt, ctx, guest::null_object_check, {text_08CB1D60});
        entry = word(rt, node + 0x14u);
    }
    const u32 saved = u8_at(rt, first_entry + 0x20u);
    if (entry == 0u) call(rt, ctx, guest::null_object_check, {text_08CB1D60});
    put8(rt, entry + 0x20u, 0u);
    entry = word(rt, node + 0x14u);
    if (entry == 0u) call(rt, ctx, guest::null_object_check, {text_08CB1D60});
    call(rt, ctx, 0x08A8FA4Cu, {self, key_slot, word(rt, entry + 0x14u)});
    entry = word(rt, node + 0x14u);
    if (entry == 0u) call(rt, ctx, guest::null_object_check, {text_08CB1D60});
    put8(rt, entry + 0x20u, saved);
}

// Frees the word buffer {begin, used end, capacity end}: 0x08C2AE8C gets its used range, then 0x08A5BC54 gets the block.
static void drop_word_buffer_598(Runtime &rt, AllegrexContext &ctx, u32 buffer, u32 range_slot) {
    call(rt, ctx, 0x08C2AE8Cu, {word(rt, buffer), word(rt, buffer + 4u), range_slot});
    const u32 begin = word(rt, buffer);
    const s32 words = signed_of(word(rt, buffer + 8u) - begin) >> 2;
    give(ctx, begin);
    if (begin != 0u) call(rt, ctx, 0x08A5BC54u, {begin, static_cast<u32>(words) * 4u, 4u});
}

} // namespace

} // namespace st_08A8B108
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A8B108;

// Asks the helper held at *holder (virtual slot 0x58) for an answer, builds a temporary from `other` and that answer with
// 0x08A8B098, copies it into `out` and releases the temporary. Returns out.
GT_FUNCTION(0x08A8B108u, hDouble_converted, Word, (Game &game, Ptr<hDouble> out, u32, Ptr<Object_08A8B108_2> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A8B108_helper> helper = holder->helper;
    if (helper == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A8B108_table> table = helper->f0;
    const u32 method = table->method;
    low_word_before(game, table);
    const GuestResult both = call_address(game, method, {helper, method});
    const u32 answer = both.v0;
    construct_double_holder_in_place(game, &local_0, 0u, answer, both.v1);
    Holder_copy_3(game, out, &local_0);
    gt_core_holder_destroy(game, &local_0);
    return out;
}

// Follows the link at +0x30 twice from `object` and returns the number of words between the pointers at +0x1C and +0x20.
GT_FUNCTION(0x08A8C688u, count_words_in_grandparent_range, Void, (Game &game, Ptr<Object_08A8C688> object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A8C688_parent> parent = object->f30;
    if (parent == 0u) gt_core_null_object_check(game);
    const u32 grandparent = parent->grandparent;
    if (grandparent == 0u) gt_core_null_object_check(game);
}

// Builds a temporary from `source` (0x08A75BDC), hands it to 0x08A8DAB4(self, temporary, 1) and destroys it.
GT_FUNCTION(0x08A8DB4Cu, append_single_path_element, Void, (Game &game, Ptr<Object_08A192D4_1> self, Ptr<Object_08A6A23C_1> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A75BDC, local_0, 0u);
    make_single_element_vector(game, &local_0, source);
    append_and_resolve_path(game, self, address_of(local_0), 1u);
    destroy_symbol_vector(game, pointer_cast<u32>(&local_0));
}

// Calls 0x08A8D308(self, base, base + 0x20, third, fourth) and returns self.
GT_FUNCTION(0x08A8DB94u, find_or_create_own_child, Void, (Game &game, Ptr<u32> self, Ptr<Object_08A192D4_1> base, Ptr<u32> third, u32 fourth)) {
    GT_FRAME(0x10u);
    find_or_create_child_entry(game, self, base, address_of(base->path), third, fourth);
}

// Allocates a 0x24-byte record with key byte `key`, copying two fields from the record at self + 0x50, appends it to the
// pointer list at self + 0x44 (growing it with 0x08C2ABE4 when full) and makes it the new self + 0x50.
GT_FUNCTION(0x08A8E0E8u, push_new_record, Void, (Game &game, Ptr<Object_08A8E0E8> self, u32 key_word)) {
    const u32 key = key_word & 0xFFu;
    GT_FRAME(0x20u);
    const Ptr<Object_08A8E0E8_record> record = static_cast<u32>(operator_new(game, 0x24u));
    const Ptr<Object_08A8E0E8_last> source = self->last;
    const u32 node = record + 4u;
    record->key = key;
    const Ptr<Object_08C2ABE4> list = address_of(self->list);
    const u32 field_1c = source->f1C;
    const u32 field_18 = source->f18;
    record->f21 = 0u;
    record->f1C = field_1c;
    record->f10 = node;
    record->f18 = field_18;
    record->f14 = 0u;
    record->f4 = 0u;
    record->f8 = 0u;
    record->fC = node;
    const Ptr<Object_08C2C09C_1> end = list->end;
    const u32 capacity = list->capacity;
    put(game, frame.at(0u), record);
    if (end == capacity) {
        insert_into_word_vector(game, list, end, frame.at(0u));
    } else if (end == 0u) {
        list->end = 4u;
    } else {
        end->record = record;
        list->end = list->end + 4u;
    }
    const Ptr<Object_08A8E0E8_last> last = word(game, list->end - 4u);
    self->last = last;
}

// Looks up `key` in self's table and applies `value` to the item found: removes-and-notifies the matching entry, or every
// entry when value is the word at 0x08CF6FA0. `quiet` suppresses 0x08A8FA4C; `reference` names the key string unless it
// holds the marker at 0x08CF6FDC.
GT_FUNCTION(0x08A90034u, remove_matching_entries, Void, (Game &game, Ptr<Object_08A192D4_1> self, u32 quiet_word, u32 key, Ptr<u32> value, Ptr<u32> reference)) {
    const u32 quiet = quiet_word & 0xFFu;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, name_slot, 0u);
    GT_LOCAL(u32, held_slot, 4u);
    GT_LOCAL(u32, item_slot, 8u);
    const u32 marker = g_empty_symbol;
    const Ptr<u32> chosen = *reference != marker ? reference : value;
    Symbol_copy(game, &name_slot, chosen);
    resolve_symbol_path(game, pointer_cast<Object_08A8CE2C>(&held_slot), self, key);
    const u32 held = held_slot;
    if (held == 0u) {
        const Ptr<Object_08A8EF38_control> settings = self->control;
        if (settings->enabled != 0u) {
        } else {
            const Ptr<Object_0881B068> text = *value;
            if (text != g_all_marker_symbol && quiet == 0u) record_key_change(game, self, &name_slot, 8u);
        }
    } else {
        call_virtual(game, held, 0x18u, {address_of(item_slot), held});
        const Ptr<Object_08A90034_item> item = item_slot;
        if (item != 0u) {
            const u32 all_marker = g_all_marker_symbol;
            if (*value != all_marker) {
                const Ptr<Object_08A90034_found> found = func_08C2B010(game, address_of(item->f24), pointer_cast<Object_08C2B010_1>(value));
                const u32 current = item_slot;
                if (current == 0u) gt_core_null_object_check(game);
                if (current + 0x28u == found) {
                    const Ptr<Object_08A8EF38_control> settings = self->control;
                    if (settings->enabled == 0u && quiet == 0u) record_key_change(game, self, &name_slot, 8u);
                } else {
                    const Ptr<Object_08A8FA4C_entry_tree> owner = pointer_cast<Object_08A8FA4C_entry_tree>(self->path.f0);
                    if (owner == 0u) gt_core_null_object_check(game);
                    insert_key_value(game, owner, &name_slot, address_of(found->f14));
                    if (quiet == 0u) notify_entry_598(game.rt, game.ctx, self, found, address_of(name_slot));
                }
            } else {
                const u32 end = item + 0x28u;
                for (Ptr<Object_08A90034_node> node = pointer_cast<Object_08A90034_node>(item->f24.end_node.f8); node != end; node = tree_increment(game, pointer_cast<Object_08B5F100>(node))) {
                    const Ptr<Object_08A8FA4C_entry_tree> owner = pointer_cast<Object_08A8FA4C_entry_tree>(self->path.f0);
                    if (owner == 0u) gt_core_null_object_check(game);
                    const Ptr<u32> node_key = address_of(node->key);
                    insert_key_value(game, owner, node_key, node + 0x14u);
                    if (quiet == 0u) notify_entry_598(game.rt, game.ctx, self, node, node_key);
                }
            }
        }
        gt_core_holder_destroy(game, &item_slot);
    }
    gt_core_holder_destroy(game, &held_slot);
    Symbol_release(game, &name_slot);
}

// Forwards to 0x08A90034 with `quiet` set: (self, key, value, reference) become (self, 1, key, value, reference).
GT_FUNCTION(0x08A9032Cu, func_08A9032C, Void, (Game &game, Ptr<Object_08A192D4_1> self, u32 key, u32 value, u32 reference)) {
    remove_matching_entries(game, self, 1u, key, value, reference);
}

// Destructor of a container: sets its vtable, releases the members at +0x30, +0x24, +0x18 (word buffers) and +0x14, then
// runs the base destructor 0x08A780B0.
GT_FUNCTION(0x08A90A3Cu, hCode_destroy, Word, (Game &game, Ptr<hCode> object)) {
    GT_FRAME(0x20u);
    object->method_table = methods_of_hCode;
    reset_code_and_release_owner(game, object);
    gt_core_holder_destroy(game, address_of(object->holder));
    drop_word_buffer_598(game.rt, game.ctx, object + 0x24u, frame.at(1u));
    drop_word_buffer_598(game.rt, game.ctx, object + 0x18u, frame.at(0u));
    const u32 handle = object->weak_reference;
    if (handle != 0u) gt_core_object_release_weak(game, handle);
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(object));
}

// Stores the second, fourth, fifth and sixth arguments at +0..+0xC of `self`, clears +0x10 and continues in 0x08A920E0.
GT_FUNCTION(0x08A920FCu, func_08A920FC, Word, (Game &game, Ptr<Object_08A920E0> self, u32 value_0, u32, u32 value_4, u32 value_8, u32 value_c)) {
    self->f0 = value_0;
    self->f4 = value_4;
    self->f8 = value_8;
    self->fC = value_c;
    self->f10 = 0u;
    return push_class_record_global_list(game, self);
}

// Stores the second, fourth, fifth and sixth arguments at +0..+0xC of `self`, clears +0x10 and continues in 0x08A920E0.
GT_FUNCTION(0x08A92114u, ClassRecord_enlist, Word, (Game &game, Ptr<Object_08A920E0> self, u32 value_0, u32, u32 value_4, u32 value_8, u32 value_c)) {
    self->f0 = value_0;
    self->f4 = value_4;
    self->f8 = value_8;
    self->fC = value_c;
    self->f10 = 0u;
    return push_class_record_global_list(game, self);
}

// Returns the word at +0x30 of the object linked at +0x30 from the one at object + 4.
GT_FUNCTION(0x08A934C4u, get_linked_object_member, Word, (Game &game, Ptr<Object_08A934C4> object)) {
    u32 member;
    {
        GT_FRAME(0x10u);
        member = object->f4->f30;
        if (member == 0u) gt_core_null_object_check(game);
    }
    return Ptr<Object_08A934C4_member>(member)->f30;
}

// Fills `self` (a string-like object) from the member +0x28 of the object linked through holder; when the result is empty
// (length at data - 0xC is 0), 0x08B8A4C0 assigns the 9 characters at 0x08CB2074. Returns self.
GT_FUNCTION(0x08A93500u, get_string_or_default_2, Void, (Game &game, Ptr<u32> self, Ptr<Object_08A93500_1> holder)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A93500_object> object = holder->object_holder->f30;
    if (object == 0u) gt_core_null_object_check(game);
    String_copy(game, pointer_cast<Object_08B88F44>(self), address_of(object->string_value));
    if (word(game, *self - 0xCu) == 0u) assign_chars(game, pointer_cast<u32>(self), text_08CB2074, 9u);
}

} // namespace gt::game
