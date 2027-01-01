// Functions that share the helpers of this file.
#include "gt/globals/08C9C.hpp"
#include "gt/globals/08CA6.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 release_string(Game &game, u32 slot, u32 empty, u32 release, u32 frame_base) {
    u32 result = 0u;
    const u32 text = word(game, slot);
    const u32 rep = text - 0xCu;
    if (rep == empty) {
        return empty;  // the original compares the rep with v0 = the empty rep, which a Word caller returns (synthetic cases)
    }
    if (signed_of((result = exchange_and_add(game, text - 4u, 0xFFFFFFFFu))) > 0) return result;
    return call_address(game, release, {rep, frame_base}).v0;
}

// The shared body of MSpecDB_getCarCatalogPsRpm / MSpecDB_getCarCatalogTqRpm (target, count, args): nothing when count <= 0. A frame record
// (func_0893600C; ended by func_08932448) is filled by dispatch_by_lookup_key(record, .., get_code_from_value(args) as 64 bits); its name
// `getter`(record) becomes the text: the 4 bytes at 0x08C9C45C when the name is 0x08C9C460, otherwise the name formatted
// by gt_libc_snprintf into a 0x80-byte buffer with 0x08C9C478, or with 0x08C9C470 and UnitSystem_get_unit_of_rpm(0x08D6950C) when count is
// 1 or args->+4's virtual slot 0x3C is nonzero (gt_core_null_object_check(0x08C9BD48) for a null object); StringObject_make(temp,
// &string) of it builds a value object that goes to target.
void record_name(Game &game, u32 target, u32 count, u32 args, u32 getter) {
    if (signed_of(count) <= 0) return;
    GT_FRAME(0x230u);
    GT_LOCAL(Object_0892C9F0, record, 0x90u);
    const u32 buffer = frame.at(0xCu);
    func_0893600C(game, &record);
    const u64 both = get_code_from_value(game, args);
    const u32 low = static_cast<u32>(both);
    dispatch_by_lookup_key(game, address_of(record), count, low, static_cast<u32>(both >> 32));
    const u32 name = call_address(game, getter, {address_of(record)}).v0;
    if (gt_libc_strcmp(game, name, &g_car_catalog_ps_text) == 0u) {
        for (u32 offset = 0u; offset < 4u; ++offset) put8(game, buffer + offset, table_car_spec_defaults[offset]);
    } else {
        bool numbered = count == 1u;
        if (!numbered) {
            const u32 object = word(game, args + 4u);
            if (object == 0u) gt_core_null_object_check(game);
            numbered = call_virtual(game, object, 0x3Cu, {object}).v0 != 0u;
        }
        if (numbered) {
            const u32 number = UnitSystem_get_unit_of_rpm(game, pointer_cast<Object_08B48C30>(&g_unit_system));
            gt_libc_snprintf(game, buffer, 0x80u, text_08C9C470, name, number);
        } else {
            gt_libc_snprintf(game, buffer, 0x80u, text_08C9C478, name);
        }
    }
    GT_LOCAL(Object_08B85EB8, text, 4u);
    GT_LOCAL(u32, temporary, 8u);
    String_from_text(game, &text, buffer, frame.at(1u));
    StringObject_make(game, &temporary, pointer_cast<u32>(&text));
    {
        if (target != address_of(temporary)) gt_core_holder_reset(game, target, temporary);
        gt_core_holder_destroy(game, &temporary);
    }
    release_string(game, address_of(text), &g_empty_string_sentinel, 0x08B8542Cu, frame.at(0u));
    func_08932448(game);
}

} // namespace

// MSpecDB_getCarCatalogPsRpm(target, count, args): record_name with get_record_sixth_string.
GT_FUNCTION(0x0883C988u, MSpecDB_getCarCatalogPsRpm, Void, (Game &game, u32 target, u32 count, u32 args)) {
    record_name(game, target, count, args, 0x0893628Cu);
}

// MSpecDB_getCarCatalogTqRpm(target, count, args): record_name with get_record_seventh_string.
GT_FUNCTION(0x0883CCC8u, MSpecDB_getCarCatalogTqRpm, Void, (Game &game, u32 target, u32 count, u32 args)) {
    record_name(game, target, count, args, 0x089362D8u);
}

// parse_named_float_values(self): a tokenizer over a string at frame +0x14 (Tokenizer_start) gives a name (Tokenizer_next_word) and then float
// tokens (func_08B77BF4 to double, double_to_float to float) collected in a frame vector<float> (inline, or insert_word_into_growing_vector
// when full). When the tokenizer counted at least 2 tokens, store_float_values_by_path(func_0886AFA8(self->+0) + 4, count, floats,
// name) takes them. The vector is destroyed (func_08B9A574) and freed (gt_libc_free), and the string released.
GT_FUNCTION(0x08877B68u, parse_named_float_values, Void, (Game &game, Ptr<Object_08877B68> self, u32 text)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_088755E4_2, tokens, 0x14u);
    const u32 floats = frame.at(8u);
    GT_LOCAL(Object_08B9A5C4_2, scratch, 4u);
    Tokenizer_start(game, pointer_cast<Object_08AB85F0>(&tokens), text);
    const Ptr<s8> name = Tokenizer_next_word(game, &tokens);
    put(game, floats, 0u);
    put(game, floats + 4u, 0u);
    put(game, floats + 8u, 0u);
    for (;;) {
        const Ptr<u8> token = Tokenizer_next_word(game, &tokens);
        if (token == 0u || static_cast<u32>(static_cast<s32>(static_cast<s8>(*token))) == 0u) break;
        const u64 both = func_08B77BF4(game, token);
        const u32 low = static_cast<u32>(both);
        const float answer = double_to_float(game, low, static_cast<u32>(both >> 32));
        scratch.float_bits = bits_of(answer);
        const Ptr<float> end = word(game, floats + 4u);
        if (end == word(game, floats + 8u)) {
            insert_word_into_growing_vector(game, floats, pointer_cast<Object_08B9A5C4_1>(end), &scratch);
            continue;
        }
        u32 next = 4u;
        if (end != 0u) {
            *end = answer;
            next = word(game, floats + 4u) + 4u;
        }
        put(game, floats + 4u, next);
    }
    if (!(signed_of(tokens.count) < 2)) {
        const Ptr<Object_08877B68_owner> owner = func_0886AFA8(game, self->owner_id);
        const Ptr<float> begin = word(game, floats);
        const u32 count = static_cast<u32>(signed_of(word(game, floats + 4u) - begin) >> 2);
        store_float_values_by_path(game, address_of(owner->float_values), count, begin, name);
    }
    func_08B9A574(game, word(game, floats), word(game, floats + 4u));
    if (word(game, floats) != 0u) gt_libc_free(game, word(game, floats));
    release_string(game, address_of(tokens), data_shared_empty_cell, 0x08B93554u, frame.at(0u));
}

// set_text_and_restart_timer(self, text): under the lock at 0x08CF4100 the string self->+0x1E4 + 8 is replaced by text (cleared through
// a swap with an empty temporary, swap_strings, when text is empty; otherwise assigned by assign_chars(.., text,
// strlen)), comparing old and new (gt_libc_memcmp over the shorter length, then the length difference); reset_timer(self)
// runs after the unlock when they differ. The old copy (String_copy) is released.
GT_FUNCTION(0x0897F1D8u, set_text_and_restart_timer, Void, (Game &game, Ptr<mToolTipFace> self, Ptr<Object_0897F1D8_1> holder)) {
    constexpr u32 kLockWord = &g_tooltip_text_mutex;
    constexpr u32 kEmpty = &g_empty_string_sentinel;
    GT_FRAME(0x40u);
    const u32 old = frame.at(8u);
    gt_libc_page_heap_heap_lock(game, kLockWord);
    String_copy(game, old, self->text_node + 8u);
    const Ptr<u8> text = holder->text_data;
    if (word(game, text - 0xCu) == 0u) {
        const u32 empty = frame.at(4u);
        put(game, empty, kEmpty + 0xCu);
        swap_strings(game, empty, self->text_node + 8u);
        release_string(game, empty, kEmpty, 0x08B8542Cu, frame.at(1u));
    } else {
        const Ptr<u32> target = self->text_node + 8u;
        const u32 length = gt_libc_strlen(game, text);
        assign_chars(game, target, text, length);
    }
    const Ptr<Object_08838DA8_1> current = word(game, self->text_node + 8u);
    const Ptr<Object_08838DA8_1> previous = word(game, old);
    const u32 new_length = word(game, current - 0xCu);
    const u32 old_length = word(game, previous - 0xCu);
    put(game, frame.at(0xCu), new_length);
    put(game, frame.at(0x10u), old_length);
    const u32 shorter = old_length < new_length ? old_length : new_length;
    const u32 compared = gt_libc_memcmp(game, current, previous, shorter);
    const u32 differs = compared != 0u ? compared : new_length - old_length;
    release_string(game, old, kEmpty, 0x08B8542Cu, frame.at(0u));
    gt_libc_page_heap_heap_unlock(game, kLockWord);
    if (differs != 0u) reset_timer(game, self);
}

// remove_entry_by_key_parts(self, key, value): under the lock 0x08CF4E98, formats "key / get_language_code(0x08D69524) / value" with the
// pattern 0x08CA6664 and walks the string-keyed tree self+0x48 for the first node whose key contains it
// (find_last_substring(key, text, -1, length) != -1). That node's value object gets func_089F0AFC, and the node is unlinked
// (unlink_tree_node_and_rebalance), its value and key released, freed (free_memory(node, 0x18, 4)) and the count self+0x5C lowered.
GT_FUNCTION(0x089C9024u, remove_entry_by_key_parts, Void, (Game &game, Ptr<Object_0881B068> self, Ptr<u32> key, Ptr<u32> value)) {
    GT_FRAME(0xB0u);
    const Ptr<Object_089C9024_tree> tree = self + 0x48u;
    const u32 header = self + 0x4Cu;
    GT_LOCAL(Object_08838DA8_1, text, 8u);
    GT_LOCAL(Object_08C008DC, name, 4u);
    gt_libc_page_heap_heap_lock(game, &g_entries_mutex);
    const u32 stamp = get_language_code(game, g_language_setting->language_index);
    gt_libc_snprintf(game, address_of(text), 0x80u, text_08CA6664, u32(*key), stamp, u32(*value));
    for (Ptr<Object_08B5F174> node = tree->fC; node != header;) {
        String_copy(game, pointer_cast<Object_08B88F44>(&name), node + 0x10u);
        const u32 length = gt_libc_strlen(game, address_of(text));
        if (find_last_substring(game, &name, &text, 0xFFFFFFFFu, length) == 0xFFFFFFFFu) {
            node = tree_increment(game, pointer_cast<Object_08B5F100>(node));
            release_string(game, address_of(name), &g_empty_string_sentinel, 0x08B8542Cu, frame.at(1u));
            continue;
        }
        release_string(game, address_of(name), &g_empty_string_sentinel, 0x08B8542Cu, frame.at(1u));
        func_089F09EC(game, address_of(name), node + 0x14u);
        const Ptr<Object_089F0AF4> object = name.f0;
        if (object == 0u) gt_core_null_object_check(game);
        func_089F0AFC(game, object);
        const Ptr<Object_089C9024_removed> removed = unlink_tree_node_and_rebalance(game, node, header);
        gt_core_holder_destroy(game, address_of(removed->holder));
        release_string(game, removed + 0x10u, &g_empty_string_sentinel, 0x08B8542Cu, frame.at(0u));
        free_memory(game, removed);
        tree->f14 -= 1u;
        gt_core_holder_destroy(game, &name.f0);
        break;
    }
    gt_libc_page_heap_heap_unlock(game, &g_entries_mutex);
}

// mGraphFace_type with other constants:
GT_FUNCTION(0x089EF570u, mGraphFace_action_type, Void, (Game &game, u32 target, u32 second, u32 count, Ptr<Object_089EF570_3> args)) {
    GT_FRAME(0x40u);
    if (signed_of(count) > 0) {
        const Ptr<Object_089EF570_object> object = args->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 text = frame.at(0x14u);
        GT_LOCAL(u32, source, 0x10u);
        const u32 value = object->action_type;
        const u32 answer = word(game, value + 0xCu);
        call_pointer(game, answer, {text, object});
        mGraphFace_holder_from(game, address_of(source), second);
        const Ptr<Object_089EF570_record> record = source;
        if (record == 0u) gt_core_null_object_check(game);
        record->f230 = get_value_or_default(game, pointer_cast<Object_08B209C4>(&g_m_graph_face_action_type_map), word(game, text), 0xFFFFFFFFu);
        gt_core_holder_destroy(game, &source);
        release_string(game, text, &g_empty_string_sentinel, 0x08B8542Cu, frame.at(1u));
        return;
    }
    GT_LOCAL(u32, source, 4u);
    mGraphFace_holder_from(game, address_of(source), second);
    const Ptr<Object_089EF570_record_v2> record = source;
    if (record == 0u) gt_core_null_object_check(game);
    const u32 name = find_value_by_numeric_key(game, pointer_cast<Object_08B20968>(&g_m_graph_face_action_type_map), record->f230);
    GT_LOCAL(Object_08B85EB8, text, 8u);
    GT_LOCAL(u32, temporary, 0xCu);
    String_from_text(game, &text, name, frame.at(2u));
    StringObject_make(game, &temporary, pointer_cast<u32>(&text));
    {
        if (target != address_of(temporary)) gt_core_holder_reset(game, target, temporary);
        gt_core_holder_destroy(game, &temporary);
    }
    release_string(game, address_of(text), &g_empty_string_sentinel, 0x08B8542Cu, frame.at(0u));
    gt_core_holder_destroy(game, &source);
}

// mGraphFace_type(target, a1, count, args): a script property of the record r, the word of the value object mGraphFace_holder_from
// fills (gt_core_null_object_check(0x08CA7EB4) when 0; destroyed after): with count > 0, r->+0x22C = get_value_or_default(0x08CF5874, the
// string args->+0's virtual slot 0xC fills, -1) (gt_core_null_object_check(0x08CA7E0C) first for a null object; the string is
// released after); otherwise StringObject_make(temp, &string of find_value_by_numeric_key(0x08CF5874, r->+0x22C)) builds a value object
// that goes to target.
GT_FUNCTION(0x089EF70Cu, mGraphFace_type, Void, (Game &game, u32 target, u32 second, u32 count, Ptr<Object_089EF70C_3> args)) {
    GT_FRAME(0x40u);
    if (signed_of(count) > 0) {
        const Ptr<Object_089EF70C_object> object = args->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 text = frame.at(0x14u);
        GT_LOCAL(u32, source, 0x10u);
        const u32 value = object->type;
        const u32 answer = word(game, value + 0xCu);
        call_pointer(game, answer, {text, object});
        mGraphFace_holder_from(game, address_of(source), second);
        const Ptr<Object_089EF70C_record> record = source;
        if (record == 0u) gt_core_null_object_check(game);
        record->f22C = get_value_or_default(game, pointer_cast<Object_08B209C4>(&g_m_graph_face_type_map), word(game, text), 0xFFFFFFFFu);
        gt_core_holder_destroy(game, &source);
        release_string(game, text, &g_empty_string_sentinel, 0x08B8542Cu, frame.at(1u));
        return;
    }
    GT_LOCAL(u32, source, 4u);
    mGraphFace_holder_from(game, address_of(source), second);
    const Ptr<Object_089EF70C_record_v2> record = source;
    if (record == 0u) gt_core_null_object_check(game);
    const u32 name = find_value_by_numeric_key(game, pointer_cast<Object_08B20968>(&g_m_graph_face_type_map), record->f22C);
    GT_LOCAL(Object_08B85EB8, text, 8u);
    GT_LOCAL(u32, temporary, 0xCu);
    String_from_text(game, &text, name, frame.at(2u));
    StringObject_make(game, &temporary, pointer_cast<u32>(&text));
    {
        if (target != address_of(temporary)) gt_core_holder_reset(game, target, temporary);
        gt_core_holder_destroy(game, &temporary);
    }
    release_string(game, address_of(text), &g_empty_string_sentinel, 0x08B8542Cu, frame.at(0u));
    gt_core_holder_destroy(game, &source);
}

// mutate_string_gap(self, position, removed, inserted): the libstdc++ copy-on-write string _M_mutate: the gap at position
// changes from `removed` to `inserted` bytes. When the new length exceeds the capacity or the rep is shared, a new rep
// (func_08B8543C(length, capacity, frame)) gets the head and the tail copied (one byte inline, else gt_libc_memcpy), the old
// rep is released and replaces it; otherwise the tail moves in place (one byte inline, else gt_libc_memmove). The rep's
// count becomes 0, its length the new one, and a terminator is written.
GT_FUNCTION(0x08B8634Cu, mutate_string_gap, Word, (Game &game, Ptr<Object_08B8634C> self, u32 position, u32 removed, u32 inserted)) {
    GT_FRAME(0x30u);
    Ptr<u8> data = self->f0;
    const u32 length = word(game, data - 0xCu);
    const u32 capacity = word(game, data - 8u);
    const u32 total = length + inserted - removed;
    const u32 tail = length - position - removed;
    const auto copy = [&](Ptr<u8> to, Ptr<u8> from, u32 bytes, u32 mover) {
        if (bytes == 1u) *to = *from;
        else call_address(game, mover, {to, from, bytes});
    };
    if (capacity < total || signed_of(word(game, data - 4u)) > 0) {
        const Ptr<Object_08B8634C_rep> rep = func_08B8543C(game, total, capacity);
        const Ptr<u8> fresh = address_of(rep->fC);
        if (position != 0u) copy(fresh, self->f0, position, 0x08B79A88u);
        if (tail != 0u) copy(fresh + position + inserted, self->f0 + position + removed, tail, 0x08B79A88u);
        release_string(game, self, &g_empty_string_sentinel, 0x08B8542Cu, frame.at(0u));
        self->f0 = fresh;
        data = fresh;
    } else if (tail != 0u && inserted != removed) {
        copy(data + position + inserted, data + position + removed, tail, 0x08B79BACu);
        data = self->f0;
    }
    put(game, data - 4u, 0u);
    put(game, data - 0xCu, total);
    data[total] = 0u;
    return data + total;
}

} // namespace gt::game
