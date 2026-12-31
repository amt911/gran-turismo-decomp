// Structured rewrites of functions from 08A89EB0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8F.hpp"
#include "gt/globals/08CB1.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A89EB0 {

using namespace gt::game::structured;

namespace {

// Drops one reference of a game string: `chars` is its text, the control block sits 12 bytes before. The shared empty string
// is left alone; `scratch` is the stack byte the deallocation is given.
static void release_string_100(Runtime &rt, AllegrexContext &ctx, u32 chars, u32 scratch) {
    const u32 rep = chars - 0xCu;
    if (rep == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {chars - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {rep, scratch});
}

} // namespace

} // namespace st_08A89EB0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A89EB0;

// Builds a 0x18-byte object from `source` and hands a pointer to the block (not the constructor's result) to 0x08A76AB4.
GT_FUNCTION(0x08A89EB0u, hException_new_object_for_2, Word, (Game &game, Ptr<u32> self, u32 source)) {
    GT_FRAME(0x20u);
    const Ptr<hException> block = allocate_memory(game, 0x18u, 4u);
    hException_construct(game, block, source);
    put(game, frame.at(0u), block);
    return Holder_copy(game, self, frame.at(0u));
}

// Sets up the object: queries its name (virtual +0x108), takes a new weak reference at +0x38, registers its handlers and then
// runs 0x08C2A9E8 on each 12-byte entry of a constant table until the entry whose name is the terminator.
GT_FUNCTION(0x08A8BD64u, hDouble_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x120u);
    const u32 name_slot = frame.at(4u);
    const Ptr<Object_0880FA20_table> table = self->method_table;
    const u32 query = table->registration_method;
    String_from_text(game, name_slot, text_08CB1C58, frame.at(1u));
    call_address(game, query, {self, name_slot});

    const u32 chars = word(game, name_slot);
    release_string_100(game.rt, game.ctx, chars, frame.at(0u));

    const Ptr<Object_08808D54> created = hObject_the_class(game);
    if (created != 0u) gt_core_object_retain_weak(game, created);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, created);

    register_method_by_symbol(game, self, &g_method_symbol, 0x08A8BD1Cu);
    register_value_member_with_pair(game, self, table_member_registrations, 0x08A8AF5Cu);
    register_attribute(game, self, text_08CB1C60, 0x08A8A9C8u, 0x08A8A9C8u);

    for (u32 offset = 0u; offset < 0xF0u; offset += 4u) {
        put(game, frame.at(8u + offset), word(game, data_hdouble_member_entries + offset));
    }
    u32 entry = frame.at(8u);
    Ptr<u32> entry_name = word(game, entry);
    while (*entry_name != g_empty_symbol) {
        create_node_with_method_pair_3(game, self, entry_name, entry + 4u);
        entry += 0xCu;
        entry_name = word(game, entry);
    }
    return g_empty_symbol;
}

// Takes the next stamp of the object's list (+0x50). If the second node in the chain at +0x30 is older than it, that node's
// +0x14 gets the current stamp. Marks the list at +0x20 and returns the stamp taken.
GT_FUNCTION(0x08A8C424u, take_next_stamp, Word, (Game &game, Ptr<Object_08A192D4_1> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08C2B064> list = self->list;
    const u32 stamp = list->tree_header.entry.f8;
    list->tree_header.entry.f8 = stamp + 1u;

    Ptr<Object_08A8C384_first> node = self->first_node;
    const s32 newest = signed_of(self->list->tree_header.entry.f8);
    if (node == 0u) gt_core_null_object_check(game);
    node = node->next;
    if (node == 0u) gt_core_null_object_check(game);
    if (signed_of(node->stamp) < newest) {
        Ptr<Object_08A8C384_first> child = self->first_node;
        if (child == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08C2B064> owner = self->list;
        child = child->next;
        const u32 current = owner->tree_header.entry.f8;
        if (child == 0u) gt_core_null_object_check(game);
        child->stamp = current;
    }
    put8(game, self->list + 0x20u, 1u);
    return stamp;
}

// When the source slot holds an object: copies its text (+0x10) into self+0x74 and, if the text changed, builds a string from
// it and applies it (0x08A8C628). Then copies the object's +0x14 into self+0x78.
GT_FUNCTION(0x08A8DCB8u, update_text_from_source_object, Void, (Game &game, Ptr<Object_08A8C628> self, Ptr<Object_08A8DCB8_1> source_slot)) {
    GT_FRAME(0x40u);
    const Ptr<Object_08A8DCB8_object> present = source_slot->present;
    if (present == 0u) {
        return;
    }
    const Ptr<u32> text = address_of(self->text);
    const u32 old_copy = frame.at(0xCu);
    String_copy(game, old_copy, text);
    Ptr<Object_08A8DCB8_object> object = source_slot->present;
    if (object == 0u) gt_core_null_object_check(game);
    String_assign(game, text, address_of(object->text));

    const Ptr<Object_08838DA8_1> new_chars = *text;
    const Ptr<Object_08838DA8_1> old_chars = word(game, old_copy);
    const u32 new_length = word(game, new_chars - 0xCu);
    put(game, frame.at(0x10u), new_length);
    const u32 old_length = word(game, old_chars - 0xCu);
    const Ptr<Object_08A8DCB8_shorter> shorter = old_length < new_length ? frame.at(0x14u) : frame.at(0x10u);
    put(game, frame.at(0x14u), old_length);
    const u32 order = gt_libc_memcmp(game, new_chars, old_chars, shorter->length);

    if (order != 0u || new_length != old_length) {
        GT_LOCAL(u32, made_slot, 4u);
        GT_LOCAL(u32, string_slot, 8u);
        acquire_initialized_instance(game, address_of(made_slot));
        const Ptr<Object_08A9BE00> made = made_slot;
        if (made == 0u) gt_core_null_object_check(game);
        build_relative_path(game, address_of(string_slot), made, address_of(*text));
        const Ptr<Object_08A61800> converted = func_08A67270(game, address_of(string_slot));
        register_and_append_entry(game, self, converted);
        release_string_100(game.rt, game.ctx, string_slot, frame.at(1u));
        gt_core_holder_destroy(game, &made_slot);
    }

    object = source_slot->present;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 chars = word(game, old_copy);
    const u32 field_14 = object->f14;
    self->f78 = field_14;
    release_string_100(game.rt, game.ctx, chars, frame.at(0u));
}

// Puts `entry` at `index` of the pointer table held by self+0x30, first disposing of the entry that was there (the new one's
// virtual +8 gets the old one's kind, then the old one's virtual +0xC).
GT_FUNCTION(0x08A90644u, replace_table_entry, Void, (Game &game, Ptr<Object_08A90644> self, u32 index, Ptr<Object_08A6167C> entry)) {
    GT_FRAME(0x20u);
    Ptr<Object_08A90644_owner> owner = self->owner;
    if (owner == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A90644_old> old = pointer_cast<Object_08A90644_old>(owner->f1C[index].entry);
    if (old != 0u) {
        call_virtual(game, entry, 8u, {entry, old->f4 >> 8});
        call_virtual(game, old, 0xCu, {old});
    }
    owner = self->owner;
    if (owner == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A90644_slot> slot = index * 4u + owner->f1C;
    slot->entry = entry;
}

// Writes a description of `object` through a text stream (with its member at +0x14, or a fixed text when there is none) into
// the string `result`, and returns `result`.
GT_FUNCTION(0x08A91F88u, Class_08CD43D8_build_description_text, Word, (Game &game, Ptr<Object_08A91914> result, Ptr<Object_08A91F88_1> object)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, stream, 8u);
    GT_LOCAL(u32, part, 4u);
    func_08AAB5DC(game, &stream);
    append_c_string_3(game, address_of(stream), text_08CB1EF4);
    const u32 name = func_08A5D454(game, pointer_cast<Object_08A5D454>(object));
    const u32 chain = append_c_string_3(game, address_of(stream), name);
    append_c_string_3(game, chain, table_build_description_chain_text);

    const u32 member = object->member;
    if (member == 0u) {
        append_c_string_3(game, address_of(stream), text_08CB1F08);
    } else {
        call_virtual(game, member, 0xCu, {address_of(part), member});
        append_text_3(game, address_of(stream), address_of(part));
        release_string_100(game.rt, game.ctx, part, frame.at(1u));
    }
    append_c_string_3(game, address_of(stream), table_build_description_local_stream);
    const Ptr<u32> built = func_08AAB540(game, &stream);
    String_copy(game, pointer_cast<Object_08B88F44>(result), built);
    release_string_100(game.rt, game.ctx, stream, frame.at(0u));
    return result;
}

// Builds a 0x28-byte object from `source` and hands a pointer to the block (not the constructor's result) to 0x08A71E10.
GT_FUNCTION(0x08A940BCu, hByteStream_new_object_for, Word, (Game &game, u32 self, u32 source)) {
    GT_FRAME(0x20u);
    const Ptr<hByteStream> block = allocate_memory(game, 0x28u, 4u);
    // The allocator leaves 0 in the third argument register.
    hByteStream_construct(game, block, source);
    put(game, frame.at(0u), block);
    return func_08A71E10(game, self, frame.at(0u));
}

// Wraps `value` in a temporary holder, passes it with `third` to 0x08AA8168 on `self`, releases it and returns `self`.
GT_FUNCTION(0x08A94FECu, hByteData_unpack, Word, (Game &game, Ptr<u32> self, u32 value, Ptr<Object_08A94FEC_2> third)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08AA8168_2, holder, 4u);
    local_0 = value;
    Holder_copy_2(game, address_of(holder), address_of(local_0));
    parse_text_into_list(game, self, third, &holder);
    gt_core_holder_destroy(game, &holder.holder);
    return self;
}

// Stores in `destination` a new boolean object: whether self and the other object have the same size (virtual +0xD8) and the
// same bytes (virtual +0xDC).
GT_FUNCTION(0x08A95378u, store_is_data_equal, Word, (Game &game, u32 self, u32 destination, u32 a2, Ptr<Object_08A95378_3> other_slot)) {
    GT_FRAME(0x30u);
    const u32 own_size = call_virtual(game, self, 0xD8u, {self, destination, a2}).v0;
    u32 other = other_slot->f0;
    if (other == 0u) gt_core_null_object_check(game);
    const u32 other_size = call_virtual(game, other, 0xD8u, {other}).v0;

    u32 result;
    if (own_size != other_size) {
        result = frame.at(0u);
        adhoc_new_bool_object(game, result, 0u);
    } else {
        const Ptr<Object_08838DA8_1> own_data = call_virtual(game, self, 0xDCu, {self, 0u}).v0;
        other = other_slot->f0;
        if (other == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08838DA8_1> other_data = call_virtual(game, other, 0xDCu, {other, 0u}).v0;
        const u32 size = call_virtual(game, self, 0xD8u, {self}).v0;
        const u32 order = gt_libc_memcmp(game, own_data, other_data, size);
        result = frame.at(4u);
        adhoc_new_bool_object(game, result, order == 0u ? 1u : 0u);
    }
    if (destination != result) gt_core_holder_reset(game, destination, word(game, result));
    return gt_core_holder_destroy(game, result);
}

} // namespace gt::game

