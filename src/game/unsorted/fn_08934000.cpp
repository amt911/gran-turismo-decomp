// Functions from 08934000 on, in address order.
#include "gt/globals/08C8B.hpp"
#include "gt/globals/08CA1.hpp"
#include "gt/globals/08CA2.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08CF2.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Twelve checks on the object in a0, called in order with the object: answers 1 only when every one answers nonzero;
// the first 0 ends the sequence and answers 0.
GT_FUNCTION(0x08934238u, run_twelve_object_checks, Void, (Game &game, Ptr<Object_0892C9F0> object)) {
    GT_FRAME(0x10u);
    static constexpr u32 checks[] = {0x089338C4u, 0x089339D4u, 0x08933A64u, 0x08933B0Cu, 0x08933BB4u, 0x08933C5Cu,
                                     0x08933EB0u, 0x08933FB8u, 0x08934090u, 0x089324DCu, 0x08934120u, 0x089341A0u};
    for (const u32 check : checks) {
        if (call_address(game, check, {object}).v0 == 0u) {
            break;
        }
    }
}

namespace {

// Where each kind of part keeps its number of 64 bits (0: nowhere).
struct Case {
    std::uint16_t first;
    std::uint16_t second;
};
constexpr Case kCases[32] = {
    {0, 0},       {0x18, 0x1C}, {0x20, 0x24}, {0x48, 0x4C}, {0xD8, 0xDC}, {0xE0, 0xE4}, {0x28, 0x2C}, {0x78, 0x7C},
    {0x70, 0x74}, {0x68, 0x6C}, {0x38, 0x3C}, {0x40, 0x44}, {0x30, 0x34}, {0xA0, 0xA4}, {0xA8, 0xAC}, {0x80, 0x84},
    {0x88, 0x8C}, {0x90, 0x94}, {0x98, 0x9C}, {0xD0, 0xD4}, {0xC8, 0xCC}, {0xB8, 0xBC}, {0xB0, 0xB4}, {0xC0, 0xC4},
    {0x50, 0x54}, {0x58, 0x5C}, {0x60, 0x64}, {0xF0, 0xF4}, {0x100, 0x104}, {0xE8, 0xEC}, {0xF8, 0xFC}, {0, 0}};

} // namespace

// set_setup_value_by_kind(self, selector, low, high): the kind k = func_0893656C(SpecDB_instance(self), selector, low, high) picks one case of a
// 32-entry table (0 and kinds of 32 and above do nothing): most store the (low, high) pair into two adjacent words of self
// (case 1 at +0x18, 2 at +0x20, 3 at +0x48, ... 28 at +0x100; offsets below), several then tail jump to an update function
// with self (cases 2, 3, 4, 5, 7, 10, 14, 24, 27 and 11 after load_halfwords_and_colors(self)); case 31 sets the byte self->+0x15E.
GT_FUNCTION(0x089348D0u, set_setup_value_by_kind, Void, (Game &game, Ptr<Object_0892C9F0> self, u32 selector, u32 low, u32 high)) {
    GT_FRAME(0x10u);
    const u32 handle = SpecDB_instance(game);
    const u32 kind = func_0893656C(game, handle, selector, low, high);
    if (kind >= 0x20u || kind == 0u) return;
    if (kind == 31u) {
        put8(game, self + 0x15Eu, 1u);
        return;
    }
    const Case &entry = kCases[kind];
    put(game, self + entry.first, low);
    put(game, self + entry.second, high);
    switch (kind) {
    case 2u: frame.close(); load_two_converted_bytes(game, self); return;
    case 3u: frame.close(); load_many_color_fields(game, self); return;
    case 4u: frame.close(); load_four_converted_bytes(game, self); return;
    case 5u: frame.close(); load_one_converted_byte(game, self); return;
    case 7u: frame.close(); load_two_looked_up_values(game, self); return;
    case 10u: frame.close(); load_single_looked_up_value(game, self); return;
    case 11u: load_halfwords_and_colors(game, self); frame.close(); load_gear_ratios(game, self); return;
    case 14u: frame.close(); unpack_record_bytes(game, self); return;
    case 24u: frame.close(); load_six_color_bytes(game, self); return;
    case 27u: frame.close(); load_record_sixth_byte(game, self); return;
    default: return;
    }
}

// Leaves without number (all ones) the part of that kind.
GT_FUNCTION(0x08934BB0u, clear_setup_value_by_kind, Void, (Game &game, Ptr<Object_0892C9F0> self, u32 kind)) {
    const u32 index = kind & 0xFFFFu;
    if (index == 0u || index >= 31u) return;
    put(game, self + kCases[index].first, 0xFFFFFFFFu);
    put(game, self + kCases[index].second, 0xFFFFFFFFu);
}

// 0x08935044 (a0 = object): 0x08934F78(*object, *(object + 4)); then copies the table at 0x08CF2968's words +0xC0..+0xCC into
// object +0x58..+0x64; tail call 0x0893388C(word +0xC8, word +0xCC, table).
GT_FUNCTION(0x08935044u, copy_record_and_table_words, Void, (Game &game, Ptr<Object_08935044> self)) {
    u32 table;
    u32 first;
    u32 second;
    {
        GT_FRAME(0x10u);
        create_linked_record_copy(game, self->f0, self->key_high);
        table = g_session_object->block;
        const u32 answer = Ptr<Object_08935044_table>(table)->fC0;
        const u32 value = Ptr<Object_08935044_table>(table)->fC4;
        self->f58 = answer;
        self->f5C = value;
        first = Ptr<Object_08935044_table>(table)->fC8;
        second = Ptr<Object_08935044_table>(table)->fCC;
        self->f60 = first;
        self->f64 = second;
    }
    func_0893388C(game);
}

GT_FUNCTION(0x08935AA4u, load_setup_by_looked_up_id, Word, (Game &game, Ptr<Object_0892C9F0> self, Ptr<Object_08838DA8_1> argument_value)) {
    GT_FRAME(0x10u);
    const Ptr<Object_089364AC> first = SpecDB_instance(game);
    const u64 answer = find_value_in_slot(game, first, argument_value, 0x26u);
    const u32 g = static_cast<u32>(answer);
    const u32 g_second = static_cast<u32>(answer >> 32);
    if (g == 0xFFFFFFFFu && g_second == 0xFFFFFFFFu) {
        return 0u;
    }
    return load_setup_from_car_id(game, self, 0xFFFFFFFFu, g, g_second);
}

// dispatch_by_lookup_key(this, _, a, b) -> load_setup_from_car_id / load_setup_from_table_key(this, ., a, b) by whether func_0893656C(SpecDB_instance(), ., a, b) is 38.
GT_FUNCTION(0x08935B10u, dispatch_by_lookup_key, Word, (Game &game, u32 self, u32 a1, u32 a, u32 b)) {
    GT_FRAME(0x10u);
    const u32 registry = SpecDB_instance(game);
    const u32 key = func_0893656C(game, registry, a1, a, b);
    return call_address(game, key == 38u ? 0x08935640u : 0x08935098u, {self, a1, a, b}).v0;
}

GT_FUNCTION(0x08935C24u, func_08935C24, Word, (Game &game, u32 target, Ptr<Object_08838DA8_1> a1)) {
    return find_key_and_dispatch(game, target, a1);
}

// get_engine_sound_id(this) -> the first word load_record_by_key(SpecDB_instance(this), ., +0x30, +0x34, out) writes.
GT_FUNCTION(0x08935C2Cu, get_engine_sound_id, Word, (Game &game, Ptr<Object_08935C2C> self)) {
    GT_FRAME(0x90u);
    const Ptr<Object_089364AC> first = SpecDB_instance(game);
    (void)load_record_by_key(game, first, 0u, self->key_low, self->key_high, frame.at(0x0u));
    return word(game, frame.at(0x0u));
}

// is_record_flag_set_2(this) -> the flag byte +0x9 of the record keyed by +0xA8 (64-bit, load_record_by_key), 0 when
// the key is unset (-1).
GT_FUNCTION(0x08935C68u, is_record_flag_set_2, Word, (Game &game, Ptr<Object_0892C9F0> self)) {
    if (word(game, self + 168u) == 0xFFFFFFFFu && word(game, self + 172u) == 0xFFFFFFFFu) return 0u;
    GT_FRAME(0x30u);
    const Ptr<Object_089364AC> table = SpecDB_instance(game);
    (void)load_record_by_key(game, table, 0u, word(game, self + 168u), word(game, self + 172u), frame.at(0u));
    return u8_at(game, frame.at(9u)) != 0u ? 1u : 0u;
}

// get_record_byte_with_flag(this) -> the record's (keyed by +0xC8, 64-bit, load_record_by_key) byte +0x6, plus 4 when
// is_record_flag_set_2 holds; 0 for an unset key.
GT_FUNCTION(0x08935CCCu, get_record_byte_with_flag, Word, (Game &game, Ptr<Object_0892C9F0> self)) {
    GT_FRAME(0x20u);
    u32 value = 0u;
    if (!(word(game, self + 200u) == 0xFFFFFFFFu && word(game, self + 204u) == 0xFFFFFFFFu)) {
        const Ptr<Object_089364AC> table = SpecDB_instance(game);
        (void)load_record_by_key(game, table, 0u, word(game, self + 200u), word(game, self + 204u), frame.at(0u));
        value = u8_at(game, frame.at(6u));
    }
    if (is_record_flag_set_2(game, self) != 0u) value += 4u;
    return value;
}

// The first index, below the count func_0893273C gives, whose entry (read_entry_at_position writes it into the frame) has a word at +0x10 that,
// masked with `mask`, equals `wanted`; 0xFFFFFFFF when there is none.
GT_FUNCTION(0x08935E38u, find_entry_by_masked_value, Word, (Game &game, u32 object, u32 mask, u32 wanted)) {
    u32 found = 0xFFFFFFFFu;
    {
        GT_FRAME(0x40u);
        const s32 count = static_cast<s32>(func_0893273C(game, object));
        for (u32 i = 0; count > 0 && i < static_cast<u32>(count); ++i) {
            read_entry_at_position(game, object, i, frame.at(0));
            if ((word(game, frame.at(0x10u)) & mask) == wanted) {
                found = i;
                break;
            }
        }
    }
    return found;
}

// get_selected_color_rgb(this): v0 = 0; when the signed byte this[0x10] is not -1, tail call get_entry_sixth_word(this, that byte).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): the byte -1 (returns v0 = 0, no tail call).
GT_FUNCTION(0x08935F64u, get_selected_color_rgb, Word, (Game &game, Ptr<Object_08935F44> self)) {
    const u32 value = static_cast<u32>(self->f10);
    if (value == 0xFFFFFFFFu) return 0u;
    return get_entry_sixth_word(game, self, value);
}

// 0x08935F88 (a0 = object, a1): the byte +0x10, sign-extended; -1 clears it and passes 0. 0x08935D44(a0, byte, sp)
// fills the word at sp, which is v0.
GT_FUNCTION(0x08935F88u, get_current_entry_first_word_2, DoubleWord, (Game &game, Ptr<Object_08935F88> self)) {
    GT_FRAME(0x30u);
    const s32 extended = self->f10;
    u32 argument_value = static_cast<u32>(extended);
    if (extended == -1) {
        self->f10 = 0u;
        argument_value = 0u;
    }
    read_entry_at_position(game, pointer_cast<Object_08932730>(self), argument_value, frame.at(0u));
    return pair(word(game, frame.at(0u)), 0u);
}

GT_FUNCTION(0x08936004u, func_08936004, Word, (Game &game, Ptr<Object_0892C9F0> self)) {
    return reset_car_setup(game, self);
}

GT_FUNCTION(0x0893600Cu, func_0893600C, Void, (Game &game, Ptr<Object_0892C9F0> self)) {
    reset_car_setup(game, self);
}

GT_FUNCTION(0x08936014u, func_08936014, Word, (Game &game, u32 dst, u32 src)) {
    return copy_record_bytes(game, dst, src);
}

GT_FUNCTION(0x0893601Cu, func_0893601C, Word, (Game &game, u32 dst, u32 src)) {
    return copy_record_bytes(game, dst, src);
}

GT_FUNCTION(0x08936024u, func_08936024, Word, (Game &game, u32 self, u32 first, u32 second, u32 third)) {
    return dispatch_by_lookup_key(game, self, first, second, third);
}

GT_FUNCTION(0x0893602Cu, func_0893602C, Word, (Game &game, u32 self, u32 first, u32 second, u32 third)) {
    return dispatch_by_lookup_key(game, self, first, second, third);
}

GT_FUNCTION(0x08936034u, func_08936034, Word, (Game &game, u32 target, Ptr<Object_08838DA8_1> a1)) {
    return find_key_and_dispatch(game, target, a1);
}

// load_selected_model_record(x, record *out) -> whether the record keyed by get_selected_model_code(x) (looked up as kind 41 by
// find_value_in_slot) exists and was read (load_record_by_key).
GT_FUNCTION(0x089361A8u, load_selected_model_record, Void, (Game &game, Ptr<Object_0892C9F0> object, Ptr<Object_0880D054_2> out)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08838DA8_1> key = get_selected_model_code(game, object);
    const u64 id = find_value_in_slot(game, SpecDB_instance(game), key, 41u);
    if (static_cast<u32>(id) == 0xFFFFFFFFu && static_cast<u32>(id >> 32) == 0xFFFFFFFFu) return;
    load_record_by_key(game, SpecDB_instance(game), 0u, static_cast<u32>(id), static_cast<u32>(id >> 32), out) != 0u ? 1u : 0u;
}

// func_XXXXXXXX (record call): see record_call.
GT_FUNCTION(0x0893628Cu, get_record_sixth_string, Word, (Game &game, Ptr<Object_0893628C> self)) {
    GT_FRAME(0x90u);
    const Ptr<Object_089364AC> registry = SpecDB_instance(game);
    const u32 key_low = self->key_low;
    const u32 key_high = self->key_high;
    (void)load_record_by_key(game, registry, 0u, key_low, key_high, frame.at(0u));
    const Ptr<Object_0893628C_second> second = SpecDB_instance(game);
    const Ptr<Object_08937B28> handle = second->f1EC;
    return get_string_by_index(game, handle, word(game, frame.at(0x00000014u)));
}

GT_FUNCTION(0x089362D8u, get_record_seventh_string, Word, (Game &game, Ptr<Object_089362D8> self)) {
    GT_FRAME(0x90u);
    const Ptr<Object_089364AC> registry = SpecDB_instance(game);
    const u32 key_low = self->key_low;
    const u32 key_high = self->key_high;
    (void)load_record_by_key(game, registry, 0u, key_low, key_high, frame.at(0u));
    const Ptr<Object_089362D8_second> second = SpecDB_instance(game);
    const Ptr<Object_08937B28> handle = second->string_table;
    return get_string_by_index(game, handle, word(game, frame.at(0x00000018u)));
}

GT_FUNCTION(0x08936324u, get_displacement_text, Word, (Game &game, Ptr<Object_08936324> self)) {
    GT_FRAME(0x90u);
    const Ptr<Object_089364AC> registry = SpecDB_instance(game);
    const u32 key_low = self->key_low;
    const u32 key_high = self->f34;
    (void)load_record_by_key(game, registry, 0u, key_low, key_high, frame.at(0u));
    const Ptr<Object_08936324_second> second = SpecDB_instance(game);
    const Ptr<Object_08937B28> handle = second->string_table;
    return get_string_by_index(game, handle, word(game, frame.at(0x00000004u)));
}

GT_FUNCTION(0x089363FCu, SpecDB_instance, Word, (Game &game)) {
    return g_specdb_instance;
}

GT_FUNCTION(0x08936408u, func_08936408, Word, (Game &)) {
    return 2817u;
}

// Constants: func_08936410 -> 0x08CA21A8, func_08936408 -> 2817.
GT_FUNCTION(0x08936410u, func_08936410, Word, (Game &)) {
    return text_08CA21A8;
}

GT_FUNCTION(0x08936498u, func_08936498, Word, (Game &game, u32, u32 index)) {
    return (g_expected_index ^ index) == 0u ? 1u : 0u;
}

// find_value_in_slot(this, _, i) -> the 64-bit (binary_search_table_value_by_name(slot i at +0x8C), i), or (-1, -1) when the slot
// is empty or that gives -1.
GT_FUNCTION(0x089364ACu, find_value_in_slot, DoubleWord, (Game &game, Ptr<Object_089364AC> self, Ptr<Object_08838DA8_1> key, u32 i)) {
    const Ptr<Object_08937DE8> slot = self->first_table[i];
    u32 low = 0xFFFFFFFFu;
    u32 high = 0xFFFFFFFFu;
    if (slot != 0u) {
        GT_FRAME(0x10u);
        const u32 r = binary_search_table_value_by_name(game, slot, key);
        if (r != 0xFFFFFFFFu) {
            low = r;
            high = i;
        }
    }
    return pair(low, high);
}

// Forwarders: func_0893656C(-, -, a, b) -> SpecDB_extract_table_number(a, b); Class_08CD3038_read_two_words(this, x): func_08AA6404 on
// (x, this + 8) and (x, this + 12); mColorFace_set_face_color(this): assign_element_vector_and_word(this + 0x10C), then
// update_all_levels_full_flag(this); func_08A004D0(this): mWidget_clear_node_and_member(this), then func_089B8BA0(this + 0xE8);
// mWidget_set_packing(this, b): mWidget_set_packable(this, b & 0xFF), then mWidget_set_pack_children(this, b & 0xFF).
GT_FUNCTION(0x0893656Cu, func_0893656C, Word, (Game &game, u32, u32, u32 key_low, u32 key_high)) {
    return SpecDB_extract_table_number(game, key_low, key_high);
}

GT_FUNCTION(0x08936578u, func_08936578, Word, (Game &game, u32, u32, u32 id_low, u32)) {
    return SpecDB_extract_id(game, id_low);
}

// find_string_by_ids(this, a, b, c): find_string_in_table(this, func_08936578(this, a, b, c), func_0893656C(this, a, b, c)) (tail call);
// has_key_for_ids(...): the same with has_key_in_table and a result.
GT_FUNCTION(0x089365F8u, find_string_by_ids, Word, (Game &game, Ptr<Object_089364AC> self, u32 a, u32 b, u32 c)) {
    u32 from_656C;
    u32 from_6578;
    {
        GT_FRAME(0x20u);
        from_656C = func_0893656C(game, self, a, b, c);
        from_6578 = func_08936578(game, self, a, b, c);
    }
    return find_string_in_table(game, self, from_6578, from_656C);
}

// Looks up the index and the key of the request; the handler of that index answers for the key. With no handler the answer is -1.
GT_FUNCTION(0x0893665Cu, count_entries_for_ids, Word, (Game &game, Ptr<Object_0893665C> self, u32 context, u32 id_low, u32 id_high)) {
    u32 handler;
    u32 key;
    {
        GT_FRAME(0x20u);
        const u32 index = func_0893656C(game, self, context, id_low, id_high);
        key = func_08936578(game, self, context, id_low, id_high);
        handler = self->handlers[index];
        if (handler == 0u) return 0xFFFFFFFFu;
    }
    return count_entries_with_key(game, handler, key);
}

// Word tables: func_089366EC(this, i) (+0x8C), func_089775B8 / func_089775C8(this, i[, value]) (read /
// write +0x15C).
GT_FUNCTION(0x089366ECu, func_089366EC, Word, (Game &game, Ptr<Object_089366EC> self, u32 index)) {
    return self->f8C[index];
}

GT_FUNCTION(0x089366FCu, get_selected_table_entry, Word, (Game &game, Ptr<Object_089366FC> self)) {
    const u32 value = (self->table_mode_index << 2) + table_mode_names;
    return word(game, value);
}

// 0x08936718 (self = object): v0 = 1 when 0x08B35FD8(0x089366FC(self), 0x08CA1F44) is 0, else 0 (sltiu against 1).
GT_FUNCTION(0x08936718u, is_selected_entry_match, Word, (Game &game, Ptr<Object_089366FC> self)) {
    GT_FRAME(0x10u);
    const Ptr<u8> first = get_selected_table_entry(game, self);
    const u32 answer = gt_libc_strcmp(game, first, text_08CA1F44);
    return answer < 1u ? 1u : 0u;
}

GT_FUNCTION(0x089368DCu, has_key_for_ids, Word, (Game &game, Ptr<Object_089364AC> self, u32 context, u32 id_low, u32 id_high)) {
    GT_FRAME(0x20u);
    const u32 index = func_0893656C(game, self, context, id_low, id_high);
    const u32 key = func_08936578(game, self, context, id_low, id_high);
    return has_key_in_table(game, self, key, index);
}

// Sets the mode of `self` to the one named `name` (0 if none of the nine matches) and, when it changes, gives every shown
// widget and the title the text built from the object's prefix, the item's name and the mode's name.
GT_FUNCTION(0x08936A00u, set_mode_by_name, Word, (Game &game, Ptr<Object_08936A00> self, Ptr<u8> name)) {
    constexpr u32 kModeNames = table_mode_names;
    constexpr u32 kItemNames = table_item_names;
    constexpr u32 kPageItems = data_page_items;  // signed bytes, ended by 0x2C
    GT_FRAME(0x130u);

    u32 mode = 0u;
    for (u32 i = 0u; i != 9u; ++i) {
        if (gt_libc_strcmp(game, name, word(game, kModeNames + i * 4u)) == 0u) {
            mode = i;
            break;
        }
    }
    if (mode == self->mode) {
        return 0x08CE0000u;  // the high half of the tables' address, loaded in the branch's delay slot
    }
    self->mode = mode;

    GT_LOCAL(u8, text, 0u);
    const u32 prefix = self + 0xCu;
    const auto compose = [&](u32 item, u32 suffix) {
        libc_strcpy(game, address_of(text), prefix);
        append_c_string_at_end(game, &text, word(game, kItemNames + item * 4u));
        append_c_string_at_end(game, &text, word(game, kModeNames + self->mode * 4u));
        append_c_string_at_end(game, &text, suffix);
    };

    for (u32 item = 0u; item != 0x2Cu; ++item) {
        if (func_08936498(game, self, item) != 0u) {
            compose(item, text_08CA21C8);
            const Ptr<Object_089382B0> widget = self->item_widgets[item];
            load_gtdb_file(game, widget, address_of(text), widget->f4, widget->records);
        }
    }
    for (u32 cursor = kPageItems;; ++cursor) {
        const s32 item = *Ptr<s8>{cursor};
        if (item == 0x2C) break;
        const u32 index = static_cast<u32>(item);
        if (func_08936498(game, self, index) != 0u) {
            compose(index, text_08CA21D0);
            const Ptr<Object_08937F60> widget = self->widgets[index];
            load_gtid_file(game, widget, address_of(text), widget->f4, widget->f8);
        }
    }
    libc_strcpy(game, address_of(text), prefix);
    append_c_string_at_end(game, &text, word(game, kModeNames + self->mode * 4u));
    append_c_string_at_end(game, &text, text_08CA21D8);
    const Ptr<Object_08936A00_title> title = self->title;
    return load_gtst_file(game, pointer_cast<Object_08937CA0>(title), address_of(text), title->f4, title->f8);
}

// 0x08936C58 (a0 = object): s0 keeps a0 across the callee, whose answer becomes the tail call's second argument.
GT_FUNCTION(0x08936C58u, set_mode_by_key, Word, (Game &game, Ptr<Object_08936A00> self, u32 key)) {
    u32 first;
    {
        GT_FRAME(0x10u);
        first = find_table_value_with_fallback(game, self, key);
    }
    return set_mode_by_name(game, self, first);
}

// 0x08936C84(self): constructor. Stores the vtable 0x08CC67B8 at +0, runs Class_08CC67F8_construct_2 on self + 0x1F4 and self + 0x2D0,
// sets +8 = -1 and +4 = 0, zeroes the 0x2C words at +0x8C and at +0x13C, zeroes +0x1EC and +0x1F0, and copies the two
// words at 0x08CA21E4 to self + 0x10 (self + 0xC first). v0 = self + 0xC.
GT_FUNCTION(0x08936C84u, Class_08CC67B8_construct, Word, (Game &game, Ptr<Object_089364AC> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CC67B8;
    Class_08CC67F8_construct_2(game, address_of(self->f1F4));
    Class_08CC67F8_construct_2(game, self + 0x2D0u);
    self->index = 0xFFFFFFFFu;
    self->previous_value = 0u;
    for (u32 index = 0u; index != 0x2Cu; ++index) {
        self->first_table[index] = 0u;
        self->second_table[index] = 0u;
    }
    self->first_extra = 0u;
    self->second_extra = 0u;
    self->fC = g_initial_object->f0;
    self->f10 = g_08CA21E8;
    return self + 0xCu;
}

// 0x08936D20 (a0 = an object): vtable 0x08CC67B8, its two sub-objects at +0x1F4 and +0x2D0 initialised (0x08938EAC), -1 at
// +8, 0 at +4, both 0x2C-entry words at +0x8C and +0x13C cleared, +0x1EC and +0x1F0 cleared, and the 8 bytes at 0x08CA21E4
// copied to +0xC; v0 is the object + 0xC.
GT_FUNCTION(0x08936D20u, Class_08CC67B8_construct_2, Void, (Game &game, Ptr<Object_089364AC> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CC67B8;
    Class_08CC67F8_construct_2(game, address_of(self->f1F4));
    Class_08CC67F8_construct_2(game, self + 0x2D0u);
    self->index = 0xFFFFFFFFu;
    self->previous_value = 0u;
    for (u32 entry = 0; entry < 0x2Cu; ++entry) {
        self->first_table[entry] = 0u;
        self->second_table[entry] = 0u;
    }
    self->first_extra = 0u;
    self->second_extra = 0u;
    const Ptr<Object_08936D20_initial> initial = &g_initial_object;
    self->fC = initial->f0;
    self->f10 = initial->f4;
}

// create_instance_2(): the global 0x08CF298C = a new 940-byte object (operator_new) constructed by Class_08CC67B8_construct_2.
GT_FUNCTION(0x08936DBCu, create_instance_2, Void, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_089364AC> object = static_cast<u32>(operator_new(game, 940u));
    (void)Class_08CC67B8_construct_2(game, object);
    g_specdb_instance = object;
}

// 0x220 (0x08936DF4, a0 = object): stores the vtable 0x08CC67B8 and runs the virtual +4 of the 44 pointers at +0x8C and
// at +0x13C (four bytes apart, the first one before the count), then of +0x1EC and +0x1F0; 0x08938FCC runs on +0x2D0
// and the work goes on in it with +0x1F4.
GT_FUNCTION(0x08936DF4u, destroy_specdb_tables, Word, (Game &game, Ptr<Object_089364AC> self)) {
    const Ptr<Object_08938E50> lock = self + 0x2D0u;
    {
        GT_FRAME(0x20u);
        self->method_table = methods_08CC67B8;
        u32 cursor = self;
        for (u32 index = 0; index != 0x2Cu; ++index) {
            const Ptr<Object_08936DF4_first> first = word(game, cursor + 0x8Cu);
            if (first != 0u) call_pointer(game, first->f0->f4, {first});
            const Ptr<Object_08936DF4_second> second = word(game, cursor + 0x13Cu);
            cursor += 4u;
            if (second != 0u) call_pointer(game, second->f0->f4, {second});
        }
        const Ptr<Object_08937B28> first = self->first_extra;
        if (first != 0u) call_pointer(game, first->method_table->f4, {first});
        const Ptr<Object_08937B28> second = self->second_extra;
        if (second != 0u) call_pointer(game, second->method_table->f4, {second});
        Class_08CC67F8_destroy(game, lock);
    }
    return Class_08CC67F8_destroy(game, address_of(self->f1F4));
}

// 0x08936ED0 (a0 = object): stores the vtable 0x08CC67B8 and runs the virtual +4 of the 44 pointers at +0x8C and +0x13C
// (four bytes apart), then of +0x1EC and +0x1F0; 0x08938FCC runs on +0x2D0 and the work goes on in 0x08938FCC(+0x1F4).
GT_FUNCTION(0x08936ED0u, Class_08CC67B8_destroy, Word, (Game &game, Ptr<Object_089364AC> self)) {
    {
        GT_FRAME(0x20u);
        self->method_table = methods_08CC67B8;
        u32 cursor = self;
        for (u32 i = 0; i < 0x2Cu; ++i) {
            const Ptr<Object_08936ED0_first> first = word(game, cursor + 0x8Cu);
            if (first != 0u) call_pointer(game, first->f0->f4, {first});
            const Ptr<Object_08936ED0_second> second = word(game, cursor + 0x13Cu);
            cursor += 4u;
            if (second != 0u) call_pointer(game, second->f0->f4, {second});
        }
        const Ptr<Object_08937B28> first = self->first_extra;
        if (first != 0u) call_pointer(game, first->method_table->f4, {first});
        const Ptr<Object_08937B28> second = self->second_extra;
        if (second != 0u) call_pointer(game, second->method_table->f4, {second});
        Class_08CC67F8_destroy(game, self + 0x2D0u);
    }
    return Class_08CC67F8_destroy(game, address_of(self->f1F4));
}

// 0x08936FAC (a0 = object): installs the vtable 0x08CC67B8, destroys the 0x2C-slot arrays at +0x8C and +0x13C and
// the two at +0x1EC / +0x1F0, tears down +0x2D0 and +0x1F4, then tail-calls 0x08B64654(this).
GT_FUNCTION(0x08936FACu, Class_08CC67B8_destroy_and_free, Void, (Game &game, Ptr<Object_089364AC> self)) {
    {
        GT_FRAME(0x20u);
        self->method_table = methods_08CC67B8;
        for (u32 i = 0; i < 0x2Cu; ++i) {
            const Ptr<Object_08936FAC_first> first = self->first_table[i];
            if (first != 0u) call_pointer(game, first->method_table->f4, {first});
            const Ptr<Object_08936FAC_second> second = self->second_table[i];
            if (second != 0u) call_pointer(game, second->f0->f4, {second});
        }
        const Ptr<Object_08937B28> extra1 = self->first_extra;
        if (extra1 != 0u) call_pointer(game, extra1->method_table->f4, {extra1});
        const Ptr<Object_08937B28> extra2 = self->second_extra;
        if (extra2 != 0u) call_pointer(game, extra2->method_table->f4, {extra2});
        Class_08CC67F8_destroy(game, self + 0x2D0u);
        Class_08CC67F8_destroy(game, address_of(self->f1F4));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08937090u, func_08937090, Word, (Game &game, u32 self, u32 src)) {
    return libc_strcpy(game, self + 0xCu, src);
}

GT_FUNCTION(0x0893769Cu, load_indexed_database, Word, (Game &game, Ptr<Object_089364AC> self, u32 index)) {
    constexpr u32 kSeparator = text_08CA21C8;
    GT_FRAME(0x120u);
    GT_LOCAL(u8, text, 0u);

    libc_strcpy(game, address_of(text), self + 0xCu);
    append_c_string_at_end(game, &text, table_item_names[index]);
    const Ptr<Object_089382B0> record = static_cast<u32>(operator_new(game, 0x64u));
    Class_08CC67E8_construct_2(game, record);
    self->second_table[index] = record;
    if (func_08936498(game, self, index) != 0u) {
        const Ptr<Object_08938B0C_3> first = find_largest_file_size(game, self, address_of(text), kSeparator);
        const Ptr<Object_08938AA4_1> second = func_08937AFC(game, 0x10u, first);
        append_c_string_at_end(game, &text, table_mode_names[self->index]);
        append_c_string_at_end(game, &text, kSeparator);
        return load_gtdb_file(game, self->second_table[index], address_of(text), second, first);
    } else {
        append_c_string_at_end(game, &text, kSeparator);
        return load_gtdb_record(game, self->second_table[index], address_of(text));
    }
}

// ---- 0x089378D4 ----
// 0x0893641C(a0, key, a2) answers (a name/key-table lookup: it reads *(a2) and compares a0/key with two globals),
// 0x08936944(this, that) stores the class index it finds at this + 8, then 0x089377C4(this, a2) finishes.
// tools.arg_reads: 0x0893641C's a3 is written (a3 = 0) on the only path that reaches its first a3 read, so not passing
// it is harmless.
GT_FUNCTION(0x089378D4u, set_display_text_by_key, Void, (Game &game, Ptr<Object_089364AC> self, u32 key, u32 last)) {
    GT_FRAME(0x10u);
    const Ptr<u8> found = find_table_value_with_fallback(game, self, key);
    set_index_by_name(game, self, found);
    frame.close();
    build_display_text(game, self, last);
}

// is_named_flag_set(const char *name, mask) -> whether the bit the table 0x08C8B364 ({name, bit} pairs, ended by a
// null name) gives for name (gt_libc_strcmp == 0) is set in mask; false for an unknown name.
GT_FUNCTION(0x08937A60u, is_named_flag_set, Word, (Game &game, Ptr<u8> name, u32 mask)) {
    GT_FRAME(0x20u);
    for (Ptr<Object_08937A60_entry> entry = &g_named_flag_entries; entry->name_id != 0u; ++entry) {
        if (gt_libc_strcmp(game, entry->name_id, name) == 0u) {
            return ((1u << (entry->bit_index & 31u)) & mask) != 0u ? 1u : 0u;
        }
    }
    return 0u;
}

GT_FUNCTION(0x08937AF4u, func_08937AF4, Word, (Game &game, u32 size)) {
    return static_cast<u32>(gt_libc_malloc(game, size));
}

GT_FUNCTION(0x08937AFCu, func_08937AFC, Word, (Game &game, u32 align, u32 size)) {
    return static_cast<u32>(gt_libc_memalign(game, align, size));
}

GT_FUNCTION(0x08937B04u, func_08937B04, Void, (Game &game, u32 ptr)) {
    gt_libc_free(game, ptr);
}

GT_FUNCTION(0x08937B0Cu, has_gtst_magic, Word, (Game &game, Ptr<Object_08937B0C> self)) {
    const Ptr<u32> object = self->f4;
    return (*object + 0xABACABB9u) == 0u ? 1u : 0u;
}

// Class_08CC67C8_construct_2 with other constants:
GT_FUNCTION(0x08937B28u, Class_08CC67C8_construct, Word, (Game &game, Ptr<Object_08937B28> self)) {
    self->f8 = 0xFFFFFFFFu;
    self->method_table = pointer_cast<Object_08937B28_0>(methods_08CC67C8);
    self->string_table = 0u;
    return methods_08CC67C8;
}

GT_FUNCTION(0x08937B44u, Class_08CC67C8_construct_2, Void, (Game &game, Ptr<Object_08937B28> self)) {
    self->f8 = 0xFFFFFFFFu;
    self->method_table = pointer_cast<Object_08937B28_0>(methods_08CC67C8);
    self->string_table = 0u;
}

// Class_08CC67C8_destroy with other constants:
GT_FUNCTION(0x08937B60u, func_08937B60, Void, (Game &game, Ptr<Object_08937B28> self)) {
    const Ptr<Object_08937B60_member> member = self->string_table;
    self->method_table = pointer_cast<Object_08937B28_0>(methods_08CC67C8);
    if (member != 0u) func_08938E48(game, member);
}

// Sets the vtable and destroys the member at +4, if any.
GT_FUNCTION(0x08937B8Cu, Class_08CC67C8_destroy, Void, (Game &game, Ptr<Object_08937B28> self)) {
    const Ptr<Object_08937B60_member> member = self->string_table;
    self->method_table = pointer_cast<Object_08937B28_0>(methods_08CC67C8);
    if (member != 0u) func_08938E48(game, member);
}

GT_FUNCTION(0x08937BFCu, load_gtst_record, Word, (Game &game, Ptr<Object_08937B28> self, u32 attribute)) {
    GT_FRAME(0x90u);
    request_file_record(game, frame.at(0x40), attribute);
    for (u32 i = 0; i < 0x3Cu; i += 4u) put(game, frame.at(i), word(game, frame.at(0x40) + i));
    const u32 field8 = word(game, frame.at(0x10));
    const Ptr<Object_08937B60_member> field4 = word(game, frame.at(0x20));
    self->f8 = field8;
    self->string_table = field4;  // sw in the jal's delay slot: the callee reads a0+4 first
    const u32 result = has_gtst_magic(game, pointer_cast<Object_08937B0C>(self));
    return (result != 0u) ? field8 : 0xFFFFFFFFu;  // movn v1, s0, v0
}

// 0x08937CA0 (a0 = the answer, attribute-a3 = the descriptor, t0 is forced to 1): build_file_record_with_empty_ranges(sp + 0x40, attribute, a2, a3, 1)
// fills a 0x3C-byte record that is copied down to sp (0x30 bytes in 0x10-byte steps, then three words); a2 lands
// at +4 and a3 at +8 of the answer; has_gtst_magic(answer, the copied word at sp + 0x34) runs and a non-zero answer
// makes v0 = a3, else -1 (the original's `movn`).
GT_FUNCTION(0x08937CA0u, load_gtst_file, Word, (Game &game, Ptr<Object_08937CA0> self, u32 attribute, u32 second, u32 third)) {
    GT_FRAME(0xA0u);
    build_file_record_with_empty_ranges(game, frame.at(0x40u), attribute, second, third, 1u);
    // The original copies from $s0 (sp + 0x40) up to $a3 (sp + 0x70) down to sp in 0x10-byte steps, then the three
    // words at sp + 0x70.
    u32 from = frame.at(0x40u);
    const u32 from_end = frame.at(0x70u);
    u32 at = frame.at(0u);
    while (from != from_end) {
        const u32 w0 = word(game, from);
        const u32 w1 = word(game, from + 4u);
        const u32 w2 = word(game, from + 8u);
        const u32 w3 = word(game, from + 0xCu);
        put(game, at, w0);
        put(game, at + 4u, w1);
        put(game, at + 8u, w2);
        put(game, at + 0xCu, w3);
        from += 0x10u;
        at += 0x10u;
    }
    put(game, at, word(game, from));
    put(game, at + 4u, word(game, from + 4u));
    put(game, at + 8u, word(game, from + 8u));
    // The original loads the record's word +4 (its $attribute) before it stores the answer's +4 and +8 below, so read it first:
    // the answer may alias the frame.
    self->f4 = second;
    self->f8 = third;
    const u32 answer = has_gtst_magic(game, pointer_cast<Object_08937B0C>(self));
    return answer != 0u ? third : 0xFFFFFFFFu;
}

// Half-word of the indexed entry in the blob after the pointer table, or 0.
GT_FUNCTION(0x08937D58u, get_string_length, Word, (Game &game, Ptr<Object_08937D58> self, u32 index)) {
    const Ptr<Object_08937D58_blob> blob = self->blob;
    const u32 count = blob->string_count;
    u32 result = 0u;
    if (index < count) {
        const u32 offset = (count << 2) + blob->f10[index];
        result = u16_at(game, blob + offset + 0x10u);
    }
    return result;
}

GT_FUNCTION(0x08937DCCu, has_gtid_magic, Word, (Game &game, Ptr<Object_08937DCC> self)) {
    const Ptr<u32> object = self->gtid_magic;
    return (*object + 0xBBB6ABB9u) == 0u ? 1u : 0u;
}

GT_FUNCTION(0x08937DE8u, Class_08CC67D8_construct, Word, (Game &game, Ptr<Object_08937DE8> self)) {
    self->f8 = 0xFFFFFFFFu;
    self->method_table = methods_08CC67D8;
    self->name_table = 0u;
    return methods_08CC67D8;
}

GT_FUNCTION(0x08937E04u, Class_08CC67D8_construct_2, Void, (Game &game, Ptr<Object_08937DE8> self)) {
    self->f8 = 0xFFFFFFFFu;
    self->method_table = methods_08CC67D8;
    self->name_table = 0u;
}

GT_FUNCTION(0x08937E20u, func_08937E20, Void, (Game &game, Ptr<Object_08937DE8> self)) {
    const Ptr<Object_08937E20_member> member = self->name_table;
    self->method_table = methods_08CC67D8;
    if (member != 0u) func_08938E48(game, member);
}

// Class_08CC67C8_destroy with other constants:
GT_FUNCTION(0x08937E4Cu, Class_08CC67D8_destroy, Void, (Game &game, Ptr<Object_08937DE8> self)) {
    const Ptr<Object_08937E20_member> member = self->name_table;
    self->method_table = methods_08CC67D8;
    if (member != 0u) func_08938E48(game, member);
}

GT_FUNCTION(0x08937EBCu, load_gtid_record, Word, (Game &game, Ptr<Object_08937DE8> self, u32 buffer)) {
    GT_FRAME(0x90u);
    request_file_record(game, frame.at(0x40), buffer);
    for (u32 i = 0; i < 0x3Cu; i += 4u) put(game, frame.at(i), word(game, frame.at(0x40) + i));
    const u32 field8 = word(game, frame.at(0x10));
    const Ptr<Object_08937E20_member> field4 = word(game, frame.at(0x20));
    self->f8 = field8;
    self->name_table = field4;  // sw in the jal's delay slot: the callee reads a0+4 first
    const u32 result = has_gtid_magic(game, pointer_cast<Object_08937DCC>(self));
    return (result != 0u) ? field8 : 0xFFFFFFFFu;  // movn v1, s0, v0
}

} // namespace gt::game
