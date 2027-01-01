// Functions from 08ADC000 on, in address order.
#include "gt/globals/08C90.hpp"
#include "gt/globals/08C91.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/08AD.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// Looks the name up through get_live_record; a found object's word at +0x14 plus the argument, unless either is zero.
GT_FUNCTION(0x08ADC17Cu, get_data_pointer_at_offset, Word, (Game &game, u32 self, u32 arg, u32, u32, u32, u32, u32, u32)) {
    u32 result = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08ADC17C_found> found = get_live_record(game, self, text_08C90E98);
        if (found != 0u) {
            const u32 value = found->f14;
            if (value != 0u && arg != 0u) result = value + arg;
        }
    }
    return result;
}

// try_add_record_reference(x) -> whether the record get_live_record(x, 0) was idle (signed byte +0x10 clear); then one
// more at its +0x198, inside call_enter_hook / call_leave_hook.
GT_FUNCTION(0x08ADC1CCu, try_add_record_reference, Word, (Game &game, u32 x)) {
    GT_FRAME(0x10u);
    (void)call_enter_hook(game);
    const Ptr<Object_08ADC1CC_record> record = get_live_record(game, x, 0u);
    u32 result = 0u;
    if (record != 0u && record->f10 == 0u) {
        record->f198 += 1u;
        result = 1u;
    }
    (void)call_leave_hook(game);
    return result;
}

// release_record_reference(x): one less at +0x198 of record get_live_record(x, 0), inside call_enter_hook / call_leave_hook.
GT_FUNCTION(0x08ADC230u, release_record_reference, Word, (Game &game, u32 x)) {
    GT_FRAME(0x10u);
    (void)call_enter_hook(game);
    const Ptr<Object_08ADC230_record> record = get_live_record(game, x, 0u);
    if (record != 0u) record->reference_count -= 1u;
    return call_leave_hook(game);
}

// Looks the name `key` up in the sorted table of `owner` (8-byte entries, binary search); returns 1 when it was found and known.
// Types 3-6 store 0 / 0x10 / 0x11 / 0x12 in out_type and the halfword +0 in out_index; types 1-2 store the type in out_type,
// the low 12 bits of the halfword +2 in out_index and the halfword +0 in out_value. A null or empty key returns 0 at once.
GT_FUNCTION(0x08ADC4E0u, lookup_sorted_table_entry, Word, (Game &game, u32 owner, Ptr<u8> key, Ptr<u32> out_type, u32 out_index, u32 out_value)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    local_4 = out_index;
    local_8 = out_value;
    local_0 = owner;
    local_C = 0u;  // the answer
    if (key == 0u || *key == 0u) return 0u;
    const auto finish = [&]() {
        release_record_reference(game, local_0);
        return static_cast<u32>(local_C);
    };
    if (try_add_record_reference(game, owner) == 0u) return finish();
    const Ptr<Object_08ADC4E0_block> block = get_live_record(game, local_0, text_08C90EEC);
    if (block == 0u || block->entries == 0u) return finish();
    if (out_type != 0u) *out_type = 0xFFFFFFFFu;
    // The two other outputs live in the frame, where the callees may change them: read them again at every use.
    if (local_4 != 0u) put(game, local_4, 0u);
    if (local_8 != 0u) put(game, local_8, 0u);
    s32 high = signed_of(block->entry_count - 1u);
    if (high < 0) return finish();
    s32 low = 0;
    u32 middle = 0u;
    Ptr<Object_08ADC4E0_entry_field> entry_field = 0u;
    for (;;) {
        middle = static_cast<u32>(low) + static_cast<u32>(signed_of(static_cast<u32>(high) - static_cast<u32>(low)) >> 1);
        entry_field = address_of(block->entries->entries[middle + 1u]);
        const s32 order = signed_of(gt_libc_strcmp(game, block->string_base + entry_field->name_offset, key));
        if (order > 0) {
            high = signed_of(middle - 1u);
        } else {
            low = signed_of(middle + 1u);
            if (order == 0) break;
        }
        if (high < low) return finish();
    }
    Ptr<Object_08ADC4E0_entry_field> field = entry_field;
    u32 kind = field->kind >> 28;
    if (kind == 0u) {
        bool found = false;
        if (static_cast<s32>(middle) > 0) {
            const Ptr<Object_08ADC4E0_entry_field> previous = address_of(block->entries->entries[middle]);
            if (gt_libc_strcmp(game, block->string_base + previous->name_offset, key) == 0u) {
                field = previous;
                kind = field->kind >> 28;
                found = true;
            }
        }
        if (!found) {
            if (!(static_cast<s32>(middle) < signed_of(block->entry_count - 1u))) return finish();
            field = address_of(block->entries->entries[middle + 2u]);
            if (gt_libc_strcmp(game, block->string_base + field->name_offset, key) != 0u) return finish();
            kind = field->kind >> 28;
        }
    }
    if (kind >= 7u) return finish();
    if (kind == 1u || kind == 2u) {
        if (out_type != 0u) *out_type = kind == 1u ? 1u : 2u;
        if (local_4 != 0u) put(game, local_4, static_cast<u32>(s16_at(game, field + 2u)) & 0xFFFu);
        if (local_8 != 0u) put(game, local_8, u16_at(game, field));
        local_C = 1u;
    } else if (kind >= 3u && kind <= 6u) {
        if (out_type != 0u) *out_type = kind == 3u ? 0u : 0xCu + kind;
        if (local_4 != 0u) put(game, local_4, u16_at(game, field));
        local_C = 1u;
    }
    return finish();
}

// Whether the chosen count of an entry is positive.
GT_FUNCTION(0x08ADC868u, has_entries_of_kind, Word, (Game &game, u32 self, s32 which, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADC868_found> found = get_live_record(game, self, text_08C90F14);
    u32 result = 0u;
    if (found != 0u) {
        if (which == 1) {
            result = 0 < static_cast<s32>(found->f20) ? 1u : 0u;
        } else if (which == 2) {
            result = 0 < static_cast<s32>(found->f38) ? 1u : 0u;
        } else if (which == 0) {
            result = 0 < static_cast<s32>(found->f30) ? 1u : 0u;
        }
    }
    return result;
}

// collect_type_fourteen_entries(a, b) -> collect_entries_by_type(a, b, 14, the table at 0x08C90F1C).
GT_FUNCTION(0x08ADC988u, collect_type_fourteen_entries, Word, (Game &game, u32 self, Ptr<u32> output)) {
    GT_FRAME(0x10u);
    return collect_entries_by_type(game, self, output, 14u, text_08C90F1C);
}

GT_FUNCTION(0x08ADCA00u, query_record_entry_flag, Word, (Game &game, u32 self, s32 index, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADCA00_r> r = get_live_record(game, self, text_08C90F44);
    u32 ret = 0u;
    if (r != 0u) {
        const Ptr<Object_08ADCA00_entry> table = r->table;
        if (table != 0u && index >= 0) {
            const s32 limit = static_cast<s32>(r->count - 1u);  // addiu wraps
            if (!(limit < index)) {
                const Ptr<Object_08ADCA00_entry> entry = table + static_cast<u32>(index) * 56u;
                ret = (~entry->f2C) >> 31;
            }
        }
    }
    return ret;
}

// 0x08ADCA78 (value = lookup object, a1 = signed index, a2 = output): 0x08ADB278(value, 0x08C90F50) answers an object whose
// +0x24 is the table (0x38-byte entries) and +0x30 the count; a null object, empty table, negative index or index past
// count - 1 answers 0. With a null output the answer is 1; otherwise the entry (+8) is copied into nine words: two
// signed bytes from +0x10 / +0x11, the word +0x14, the two spans +0x2C - +0x24 (the first one -1 when +0x2C is
// negative, and then +0xC from +0x28 instead of +0x30), +0x18, +0x1C, +0x38, and +0x34 scaled by the signed byte
// +0x11 unless +0x10 is 4 or 6.
GT_FUNCTION(0x08ADCA78u, get_slot_parameters, Word, (Game &game, u32 value, u32 index, Ptr<Object_08ADCA78_2> out, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADCA78_found> found = get_live_record(game, value, text_08C90F50);
    if (found == 0u) {
        return 0u;
    }
    const Ptr<Object_08ADCA78_entry> table = found->table;
    if (table == 0u || static_cast<s32>(index) < 0) {
        return 0u;
    }
    if (static_cast<s32>(found->count - 1u) < static_cast<s32>(index)) {
        return 0u;
    }
    const Ptr<Object_08ADCA78_entry> entry = table + static_cast<u32>(index) * 0x38u;
    if (out == 0u) {
        return 1u;
    }
    const Ptr<Object_08ADCA78_at_> at = address_of(entry->slot_parameters);
    const s32 kind = at->kind;
    out->f0 = static_cast<u32>(kind);
    out->f4 = static_cast<u32>(at->f9);
    out->f8 = at->fC;
    const s32 span = static_cast<s32>(at->span);
    if (span < 0) {
        out->f10 = 0xFFFFFFFFu;
        out->length = at->end - at->start;
    } else {
        out->f10 = static_cast<u32>(span) - at->start;
        out->length = at->f28 - at->start;
    }
    out->f14 = at->f10;
    out->f18 = at->f14;
    out->f1C = at->f30;
    u32 scaled = at->f2C;
    if (kind != 4 && kind != 6) {
        // `mult` / `mflo`: the low 32 bits of the signed product, without C++ signed-overflow UB.
        const auto product = static_cast<s64>(static_cast<s32>(scaled)) * at->f9;
        scaled = static_cast<u32>(static_cast<u64>(product) & 0xFFFFFFFFu);
    }
    out->f20 = scaled;
    return 1u;
}

// The word at +4 of the record an indexed entry points to; the count for a negative index, else 0.
GT_FUNCTION(0x08ADCB94u, get_group_entry_count, Word, (Game &game, u32 self, s32 index, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADBFE0_object> object = get_live_record(game, self, text_08C90F5C);
    u32 result = 0u;
    if (object != 0u) {
        const Ptr<Object_08ADBFE0_table> entries = object->table;
        if (entries != 0u) {
            const s32 count = static_cast<s32>(object->entry_count);
            if (index < count) {
                if (index < 0) {
                    result = static_cast<u32>(count);
                } else {
                    const u32 offset = entries->offsets[index];
                    if (offset != 0u) result = word(game, object->base_offset + offset + 0x4u);
                }
            }
        }
    }
    return result;
}

// 0x08ADCC14: flag lookup: obj = find(value, key); two tables inside it are indexed by a1 then a2; returns the low bit of the
// final entry, or 0 when any index or entry is out of range.
GT_FUNCTION(0x08ADCC14u, get_table_cell_low_bit, Word, (Game &game, u32 value, s32 index1, s32 index2, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADBFE0_object> obj = get_live_record(game, value, text_08C90F68);
    u32 result = 0u;
    do {
        if (obj == 0u) break;
        const Ptr<Object_08ADBFE0_table> table = obj->table;
        if (table == 0u) break;
        if (index1 < 0) break;
        if (static_cast<s32>(obj->entry_count) - 1 < index1) break;
        const u32 entry1 = table->offsets[index1];
        if (entry1 == 0u) break;
        const u32 base = obj->base_offset;
        if (index2 < 0) break;
        const Ptr<Object_08ADCC14_cell> cell = base + entry1;
        if (static_cast<s32>(cell->count) - 1 < index2) break;
        const u32 entry2 = cell->entries[index2];
        if (entry2 != 0u) result = word(game, base + entry2) & 1u;
    } while (false);
    return result;
}

// Sets the halfword at +0x12 when the value is in -1..31, else reports it.
GT_FUNCTION(0x08ADCCD4u, set_record_halfword, Void, (Game &game, u32 self, u32 value, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADCCD4_object> object = get_live_record(game, self, text_08C90F74);
    const bool valid = value + 1u < 0x21u;
    if (object == 0u) return;
    if (valid) {
        object->record_halfword = static_cast<u16>(value);
        return;
    }
    if ((g_log_flags->flags & 1u) == 0u) return;
    log_formatted_message(game, g_logger->log_handle, text_08C90D44, 0x5CEu, text_08C90F80, value);
}

GT_FUNCTION(0x08ADCD54u, get_record_halfword_2, Word, (Game &game, u32 id)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADCD54_found> found = get_live_record(game, id, text_08C90F9C);
    s32 value = -1;
    if (found != 0u) value = static_cast<s16>(found->record_halfword);
    return static_cast<u32>(value);
}

// 0x08ADCD84 (container = index, a1 = table index): the table at 0x08ADB278(container, 0x08C90FA8); v0 = the word at +8 of entry
// `a1` (8 bytes each) of its +0x28 array, when the array exists and 0 <= a1 <= count-1 (signed), else 0.
GT_FUNCTION(0x08ADCD84u, get_row_cell_count, Word, (Game &game, u32 container, u32 index, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADCD84_table> table = get_live_record(game, container, text_08C90FA8);
    u32 value = 0u;
    if (table != 0u) {
        const Ptr<Object_08ADCD84_entries> entries = table->entries;
        if (entries != 0u && static_cast<s32>(index) >= 0) {
            const u32 last = table->f30 - 1u;
            if (!(static_cast<s32>(last) < static_cast<s32>(index))) value = entries->rows[index].f0;
        }
    }
    return value;
}

// 0x08ADCDE8 (value = self, a1 = row, a2 = column, a3 = three-word out or 0): a name lookup (a1 = 0x08C90FBC); the
// lookup's +0x28 is the row table (8-byte rows, +8 = cell count, +0xC = byte offset), its +0x14 the cell base and the
// cells 12 bytes each. v0 = 1 when a cell was copied out, else 0; a null out still answers 1.
GT_FUNCTION(0x08ADCDE8u, get_row_cell, Word, (Game &game, u32 value, s32 row, s32 column, Ptr<Object_08ADCDE8_3> out, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADCDE8_found> found = get_live_record(game, value, text_08C90FBC);
    u32 answer = 0u;
    if (found != 0u) {
        const Ptr<Object_08ADCDE8_table> table = found->table;
        if (table != 0u && row >= 0 && !(static_cast<s32>(found->row_count - 1u) < row)) {
            if (column >= 0) {
                if (!(static_cast<s32>(table->rows[row].f0 - 1u) < column)) {
                    const u32 base = found->f14;
                    const Ptr<Object_08ADCDE8_cell> cell = base + table->rows[row].f4 + static_cast<u32>(column) * 12u;
                    if (out != 0u) {
                        out->address = base + cell->offset;
                        out->f4 = cell->f4;
                        out->f8 = cell->f8;
                    }
                    answer = 1u;
                }
            }
        }
    }
    return answer;
}

GT_FUNCTION(0x08ADD2ACu, func_08ADD2AC, Void, (Game &game, Ptr<Object_08ADD2AC> self)) {
    for (const u32 offset : {0x10u, 0u, 4u, 8u, 0xCu}) put(game, self + offset, 0u);
}

// 0x08ADD41C
GT_FUNCTION(0x08ADD41Cu, find_matches_in_all_entries, Void, (Game &game, Ptr<Object_08ADD2C4_1> self)) {
    GT_FRAME(0x30u);
    constexpr u32 kTable = &g_pending_match_table;
    const Ptr<Object_08ADD2AC> lock = address_of(self->lock);
    func_08ADD2AC(game, lock);
    const Ptr<u8> name = self->name;
    if (name == 0u) return;
    const u32 answer = static_cast<u32>(static_cast<s8>(*name));
    if (answer == 0u) return;
    Frame list(game, (((word(game, kTable + 8u) << 2) + 0xFu) & ~0xFu));
    const u32 count = copy_chain_to_array(game, list.at(0x0u));
    if (static_cast<s32>(count) <= 0) return;
    u32 cursor = list.at(0x0u);
    for (u32 left = count; left != 0u; --left, cursor += 4u) {
        const Ptr<Object_08ADD2C4_1> entry = word(game, cursor);
        const Ptr<Object_08ADD41C_answer_2> answer_2 = entry->answer;
        if (answer_2 != 0u) {
            const u32 added = find_entries_by_name_2(game, lock, entry, self->name);
            put(game, kTable + 0x40u, word(game, kTable + 0x40u) + added);
        }
    }
}

// 0x08ADD504
GT_FUNCTION(0x08ADD504u, find_matches_for_all_entries, Void, (Game &game)) {
    GT_FRAME(0x30u);
    constexpr u32 kTable = &g_pending_match_table;
    constexpr u32 kLock = &g_find_matches_lock;
    func_08ADD2AC(game, kLock);
    const u32 capacity = word(game, kTable + 8u);
    put(game, kTable + 0x40u, 0u);
    put(game, kTable + 0x44u, 0u);
    Frame list(game, (((capacity << 2) + 0xFu) & ~0xFu));
    const u32 count = copy_chain_to_array(game, list.at(0x0u));
    if (static_cast<s32>(count) <= 0) return;
    u32 cursor = list.at(0x0u);
    for (u32 left = count; left != 0u; --left, cursor += 4u) {
        const Ptr<Object_08ADD2C4_1> entry = word(game, cursor);
        find_matches_in_all_entries(game, entry);
        const Ptr<Object_08ADD41C_answer_2> answer = entry->answer;
        if (answer != 0u) {
            const u32 added = find_entries_by_name_2(game, kLock, entry, table_entry_default_text);
            put(game, kTable + 0x44u, word(game, kTable + 0x44u) + added);
        }
    }
}

// process_pending_matches(this): a pending this (+0x70) is flushed first (find_matches_for_all_entries, counted at 0x08D40670);
// then find_matches_in_all_entries(this) while that count is positive and set_and_log_state(1) when either queue
// (0x08D40668 / 0x08D4066C) has work.
GT_FUNCTION(0x08ADD5E0u, process_pending_matches, Void, (Game &game, Ptr<Object_08ADD2C4_1> self)) {
    constexpr u32 kState = &g_pending_match_table;
    GT_FRAME(0x10u);
    if (self->answer != 0u) {
        (void)find_matches_for_all_entries(game);
        put(game, kState + 72u, word(game, kState + 72u) + 1u);
    }
    if (static_cast<s32>(word(game, kState + 72u)) > 0) (void)find_matches_in_all_entries(game, self);
    if (static_cast<s32>(word(game, kState + 64u)) > 0 || static_cast<s32>(word(game, kState + 68u)) > 0)
        set_and_log_state(game, 1u);
}

// 0x08ADD800 (a0 key, a1 value): a byte from a table of ids, found by string. A key >= 0 with a non-empty per-record
// table (the count at 0x08D4062C + 0x40, i.e. 0x08D40668) looks the id up in 0x08ADB278's record; the record's list at
// +0x78 is searched by 0x08ADD6FC(record + 0x78, value, &out0, &out1) whose first word is the byte offset and whose
// second word is -1 when nothing matched. With no record, or with no match, the same search runs on the shared table
// 0x08D40628's list at +0x2C when its count (+0x44) is positive. A match returns the byte at offset + out0; otherwise
// the byte 0x80 when out1 is negative, else out1 itself.
GT_FUNCTION(0x08ADD800u, find_byte_value_by_name, Word, (Game &game, u32 key, Ptr<u8> value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<Object_08ADD800_table> table = &g_pending_match_table;
    local_4 = 0xFFFFFFFFu;
    u32 offset = 0u;
    bool found = false;
    if (static_cast<s32>(key) >= 0 && static_cast<s32>(table->name_count) > 0) {
        const Ptr<Object_08ADD800_record> record = get_live_record(game, key, 0u);
        if (record != 0u) {
            offset = find_table_entry_by_name(game, address_of(record->name_table), value, &local_0, &local_4);
            found = offset != 0u;
        }
    }
    if (!found && static_cast<s32>(table->fallback_count) > 0) {
        offset = find_table_entry_by_name(game, address_of(table->name_table), value, &local_0, &local_4);
        found = offset != 0u;
    }
    u32 result;
    if (found) {
        result = u8_at(game, offset + local_0);
    } else {
        const u32 fallback = local_4;
        result = static_cast<s32>(fallback) < 0 ? 0x80u : fallback;
    }
    return result;
}

// Looks name up in table table_id (get_live_record) and copies its text into the string at output: a name in [word +0x3C, word +0x4C)
// is used as is, others are strcmp'd against the word +0x40 entries. Copies name+strlen+1 if word +0x44, then word +0x48.
GT_FUNCTION(0x08ADD8D8u, decode_named_entry_strings, Void, (Game &game, u32 table_id, Ptr<u8> name, Ptr<u32> output)) {
    GT_FRAME(0x20u);
    const u32 guard = (table_id >> 31u) | (name < 1u ? 1u : 0u);
    *output = 0u;
    if (guard != 0u) return;
    const Ptr<Object_08ADC4E0_block> table = get_live_record(game, table_id, 0u);
    if (table == 0u) return;
    if (table->entries == 0u) return;
    const s32 name_number = signed_of(name);
    // Names from the first count up to the second one are used as they are; the others are searched.
    const bool direct = name_number >= s32_at(game, table + 0x3Cu) && name_number < table->name_number_limit;
    if (!direct) {
        s32 count = signed_of(table->entry_count);
        s32 index = 0;
        bool matched = false;
        while (!matched && index < count) {
            const Ptr<Object_08ADC8DC_entries> entries = table->entries;
            const u32 text = entries->entries[index + 1u].name_offset;
            const Ptr<u8> candidate = text != 0u ? table->string_base + text : table_entry_default_text.address;
            const u32 compared = gt_libc_strcmp(game, candidate, name);
            count = signed_of(table->entry_count);
            if (compared == 0u) {
                name = candidate;
                matched = true;
            } else {
                ++index;
            }
        }
        if (index >= count) return;
    }
    if (table->f44 != 0u) {
        u32 end = name;
        while (*Ptr<u8>{end} != 0u) ++end;
        decode_string_into_table(game, output, end + 1u);
    }
    const Ptr<u8> alternative = table->f48;
    if (alternative == 0u) return;
    decode_string_into_table(game, output, alternative);
}

// The looked-up value when its flag bit is set, else a default string.
GT_FUNCTION(0x08ADDA2Cu, get_entry_string_or_default, Word, (Game &game, u32 table_id, Ptr<u8> name, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32[2], local_0, 0u);
    decode_named_entry_strings(game, table_id, name, &local_0[0]);
    const u32 flag = local_0[0] & 1u;
    const u32 value = local_0[1];
    return flag != 0u ? value : table_entry_default_text.address;
}

// 0x08ADDA60: 0x08ADD8D8(table_id, name, out) fills out; returns (out[0] & 2) ? out[8] : -1.
GT_FUNCTION(0x08ADDA60u, get_entry_value_or_negative_one, Word, (Game &game, u32 table_id, Ptr<u8> name, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x30u);
    const u32 out = frame.at(0u);
    decode_named_entry_strings(game, table_id, name, out);
    const u32 flags = word(game, out);
    const u32 value = word(game, out + 8u);
    return (flags & 2u) != 0u ? value : 0xFFFFFFFFu;
}

// 0x08ADDA90: 0x08ADD8D8(table_id, name, out) fills out; returns (out[0] & 0x20) ? out[0x18] : 0.
GT_FUNCTION(0x08ADDA90u, get_entry_value_or_zero, Word, (Game &game, u32 table_id, Ptr<u8> name, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x30u);
    const u32 out = frame.at(0u);
    decode_named_entry_strings(game, table_id, name, out);
    const u32 flags = word(game, out);
    const u32 value = word(game, out + 0x18u);
    return (flags & 0x20u) != 0u ? value : 0u;
}

// 0x08ADDABC (tagged_record = tagged record): v0 = 0x08ADB314(tagged_record)'s word +8, -1 when the tag does not match.
GT_FUNCTION(0x08ADDABCu, get_sgxd_data_offset, Word, (Game &game, Ptr<u32> tagged_record)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADDABC_found> found = check_sgxd_tag(game, tagged_record);
    u32 value = 0xFFFFFFFFu;
    if (found != 0u) value = found->sgxd_data_offset;
    return value;
}

// 0x08ADDAE8 (tagged_record = tagged record): v0 = 0x08ADB314(tagged_record)'s word +0xC with bit 31 cleared, -1 when the tag does not match.
GT_FUNCTION(0x08ADDAE8u, get_sgxd_data_size, Word, (Game &game, Ptr<u32> tagged_record)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADDAE8_found> found = check_sgxd_tag(game, tagged_record);
    u32 value = 0xFFFFFFFFu;
    if (found != 0u) value = found->sgxd_data_size & 0x7FFFFFFFu;
    return value;
}

// get_sgxd_data_pointer(this) -> this + the offset at +0x8 of record check_sgxd_tag(this) when its +0xC is
// negative, else 0.
GT_FUNCTION(0x08ADDB18u, get_sgxd_data_pointer, Word, (Game &game, Ptr<u32> self)) {
    u32 record;
    {
        GT_FRAME(0x10u);
        record = check_sgxd_tag(game, self);
    }
    Ptr<u8> result = 0u;
    if (record != 0u && static_cast<s32>(Ptr<Object_08ADDB18_record>(record)->fC) < 0) result = self + Ptr<Object_08ADDB18_record>(record)->f8;
    return result;
}

GT_FUNCTION(0x08ADDB60u, func_08ADDB60, Word, (Game &game)) {
    return g_entry_count;
}

GT_FUNCTION(0x08ADDB6Cu, func_08ADDB6C, Word, (Game &game)) {
    GT_FRAME(0x10u);
    call_enter_hook(game);
    const u32 result = collect_node_values(game, pointer_cast<Object_08AD8C5C>(&g_release_record_list), 0u);
    call_leave_hook(game);
    return result;
}

// Two calls (the second's result is dropped); v0 is the first call's result, the one made with 0x08D40634 as a0.
GT_FUNCTION(0x08ADDBA8u, collect_list_values_2, Word, (Game &game, Ptr<u32> self)) {
    u32 result;
    {
        GT_FRAME(0x10u);
        call_enter_hook(game);
        result = collect_node_values(game, pointer_cast<Object_08AD8C5C>(&g_listed_record_list), self);
        call_leave_hook(game);
    }
    return result;
}

// apply_pending_changes(): for each live record from the list at 0x08D4067C (+0x4 next, live when +0x8 is
// non-negative): merge its pending fields (copy_common_masked_fields), fold the pending float and flags, inside
// call_enter_hook / call_leave_hook.
GT_FUNCTION(0x08ADE1C8u, apply_pending_changes, Void, (Game &game)) {
    GT_FRAME(0x10u);
    (void)call_enter_hook(game);
    Ptr<Object_08ADE1C8_next> record = g_record_chain_head;
    if (static_cast<s32>(record->is_valid) < 0) record = 0u;
    while (record != 0u) {
        (void)copy_common_masked_fields(game, address_of(record->f56), address_of(record->f3C));
        const float sum = record->fF8 + record->fF4;
        record->f8C = static_cast<u8>(record->f8C | record->pending_flags);
        record->f8D = record->f8B;
        record->fF8 = sum;
        record->f3C = 0u;
        record->pending_flags = 0u;
        record->fF4 = 0.0f;
        Ptr<Object_08ADE1C8_next> next = record->next;
        if (static_cast<s32>(next->is_valid) < 0) next = 0u;
        record = next;
    }
    call_leave_hook(game);
}

// 0x08ADE2B4: walks the list from the root word at 0x08D4067C (a node is kept while its +8 word is non-negative; links at +4). A node
// whose byte at +0x8B has bit 1 clear is stored at a0 (advancing 4 bytes), unless a1 is zero and its signed byte at +0xE9 is positive.
// Returns the number stored.
GT_FUNCTION(0x08ADE2B4u, collect_unflagged_nodes, Word, (Game &game, Ptr<u32> out, u32 wanted)) {
    const Ptr<Object_08ADE2B4_link> root = g_record_chain_head;
    Ptr<Object_08ADE2B4_link> node = static_cast<s32>(root->f8) < 0 ? nullptr : root;
    u32 count = 0u;
    while (node != 0u) {
        if ((node->flags & 2u) == 0u) {
            bool store = true;
            if (wanted == 0u && static_cast<s32>(static_cast<u32>(static_cast<s32>(static_cast<s8>(node->fE9)))) > 0) store = false;
            if (store) {
                *out = node;
                count += 1u;
                ++out;
            }
        }
        const Ptr<Object_08ADE2B4_link> link = node->f4;
        node = static_cast<s32>(link->f8) < 0 ? nullptr : link;
    }
    return count;
}

// post_slot_descriptor_request(a, b, c) -> create_pool_object(0, a, b, 0, c, 0) when get_slot_descriptor(a, b, 0) finds the entry;
// else -2, reported through log_formatted_message (source 0x08C90FE4, line 1107) when bit 0 of 0x08CDFB3C is set.
GT_FUNCTION(0x08ADF258u, post_slot_descriptor_request, Word, (Game &game, u32 a, u32 b, u32 c)) {
    GT_FRAME(0x10u);
    if (get_slot_descriptor(game, a, b, 0u) != 0u) {
        return create_pool_object(game, 0u, a, b, 0u, c, 0u);
    }
    if ((g_log_flags->flags & 1u) != 0u)
        (void)log_formatted_message(game, g_logger->log_handle, text_08C90FE4, 1107u, text_08C91080, a, b);
    return 0xFFFFFFFEu;
}

// Posts a request for slot 1..16 of a device; -4 for a slot out of range.
GT_FUNCTION(0x08ADF304u, post_device_slot_request, Word, (Game &game, u32 device, u32 slot, u32 data, u32 size)) {
    GT_FRAME(0x10u);
    const u32 packed = (device << 16) | slot;
    if (slot - 1u < 0x10u) {
        return create_pool_object(game, 0x3u, 0xFFFFFFFFu, packed, data, size, text_08C91098);
    }
    if ((g_log_flags->flags & 1u) != 0u)
        log_formatted_message(game, g_logger->log_handle, text_08C90FE4, 0x460u, text_08C910A8, slot);
    return 0xFFFFFFFCu;
}

// post_table_entry_request(a, b, c, d) -> create_pool_object(2, a, b, c, d, 0) when get_nested_table_entry(a, b, c, d) finds the entry;
// else -2, reported through log_formatted_message (source 0x08C90FE4, line 1148) when bit 0 of 0x08CDFB3C is set.
GT_FUNCTION(0x08ADF460u, post_table_entry_request, Word, (Game &game, u32 a, u32 b, u32 c, u32 d)) {
    GT_FRAME(0x20u);
    if (get_nested_table_entry(game, a, b, c) != 0u) {
        return create_pool_object(game, 2u, a, b, c, d, 0u);
    }
    if ((g_log_flags->flags & 1u) != 0u)
        (void)log_formatted_message(game, g_logger->log_handle, text_08C90FE4, 1148u, text_08C910E8, a, b, c);
    return 0xFFFFFFFEu;
}

// Forwards three arguments with a fixed id and name.
GT_FUNCTION(0x08ADF518u, post_type_four_request, Word, (Game &game, u32 key, u32 fourth, u32 flags, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    return create_pool_object(game, 0x4u, 0xFFFFFFFFu, key, fourth, flags, text_08C91108);
}

// 0x08ADF83C (a0, f12): found = 0x08ADDD88(a0, 0x08C91130, f12); when it is non-null, 0x08ADF670(found, 0, f12);
// v0 = the second call's result, or 0 when the lookup found nothing. f20 holds f12 across the first call.
GT_FUNCTION(0x08ADF83Cu, fade_out_active_slot, Word, (Game &game, u32 self, u32, u32, u32, u32, u32, u32, u32, float argument_value)) {
    Ptr<Object_08ADDF88> result = 0u;
    {
        GT_FRAME(0x20u);
        const Ptr<Object_08ADDF88> found = get_active_slot(game, self, text_08C91130);
        result = found;
        if (found != 0u) {
            result = stop_with_optional_fade(game, found, 0u, argument_value);
        }
    }
    return result;
}

GT_FUNCTION(0x08ADF880u, stop_matching_entries, Void, (Game &game, u32 object, u32 argument_value, float scale)) {
    GT_FRAME(0x30u);
    {
        call_enter_hook(game);
    }
    const u32 scratch_bytes = (g_entry_capacity * 4u + 0xFu) & ~0xFu;
    Frame scratch(game, scratch_bytes);
    const u32 result = collect_matching_nodes(game, scratch.at(0u), object, 1u);
    {
        call_leave_hook(game);
    }
    stop_listed_entries(game, scratch.at(0u), result, argument_value, scale);
}

// Clears the pointer word at 0x08CFFCB0 and passes its old value on, if it was set.
// f12 = 0.0 for the callee.
GT_FUNCTION(0x08ADF910u, stop_matching_entries_immediately, Void, (Game &game, u32 object, u32 a1)) {
    GT_FRAME(0x10u);
    stop_matching_entries(game, object, a1, 0.0f);
}

GT_FUNCTION(0x08ADF930u, stop_matching_entries_with_value, Void, (Game &game, u32 object, float scale)) {
    GT_FRAME(0x10u);
    stop_matching_entries(game, object, 0u, scale);
}

GT_FUNCTION(0x08ADF94Cu, stop_entries_by_name, Void, (Game &game, Ptr<s8> object, u32 argument_value, float scale)) {
    GT_FRAME(0x30u);
    {
        call_enter_hook(game);
    }
    const u32 scratch_bytes = (g_entry_capacity * 4u + 0xFu) & ~0xFu;
    Frame scratch(game, scratch_bytes);
    const u32 result = collect_nodes_matching_name(game, scratch.at(0u), object, 1u);
    {
        call_leave_hook(game);
    }
    stop_listed_entries(game, scratch.at(0u), result, argument_value, scale);
}

GT_FUNCTION(0x08ADF9DCu, stop_named_entries_immediately, Void, (Game &game, Ptr<s8> object, u32 a1)) {
    const float zero = 0.0f;
    {
                          GT_FRAME(0x10u);
                          {
                              stop_entries_by_name(game, object, a1, zero);
                          }
                      }
}

GT_FUNCTION(0x08ADF9FCu, stop_named_entries_with_value, Void, (Game &game, Ptr<s8> object, float scale)) {
    GT_FRAME(0x10u);
    stop_entries_by_name(game, object, 0u, scale);
}

GT_FUNCTION(0x08ADFACCu, stop_matching_entries_2, Void, (Game &game, u32 object, u32 argument_value, float scale)) {
    GT_FRAME(0x30u);
    {
        call_enter_hook(game);
    }
    const u32 scratch_bytes = (g_entry_capacity * 4u + 0xFu) & ~0xFu;
    Frame scratch(game, scratch_bytes);
    const u32 result = collect_matching_nodes_2(game, scratch.at(0u), object, 1u);
    {
        call_leave_hook(game);
    }
    stop_listed_entries(game, scratch.at(0u), result, argument_value, scale);
}

GT_FUNCTION(0x08ADFB5Cu, stop_matching_entries_immediately_2, Void, (Game &game, u32 object, u32 a1)) {
    const float zero = 0.0f;
    {
                          GT_FRAME(0x10u);
                          {
                              stop_matching_entries_2(game, object, a1, zero);
                          }
                      }
}

GT_FUNCTION(0x08ADFB7Cu, stop_zero_key_entries, Void, (Game &game, u32 object, float scale)) {
    GT_FRAME(0x10u);
    stop_matching_entries_2(game, object, 0u, scale);
}

GT_FUNCTION(0x08ADFC20u, stop_unflagged_entries_immediately, Void, (Game &game, u32 value)) {
    const float zero = 0.0f;
    {
                          GT_FRAME(0x10u);
                          {
                              stop_unflagged_entries(game, value, zero);
                          }
                      }
}

GT_FUNCTION(0x08ADFC5Cu, func_08ADFC5C, Word, (Game &, u32 index)) {
    return index << 5;
}

// 0x08ADFC64 (index = the object): get_available_entry(index, 0x08C9113C) answers a record; a null one leaves v0 = 0. When bit 3
// of its byte at +0x8B is clear: call_enter_hook, bit 3 set in the bytes at +0x8A and +0x8B, call_leave_hook. Then
// call_enter_hook, bit 3 set in the word at +0xC, call_leave_hook.
GT_FUNCTION(0x08ADFC64u, set_record_flag_bits, Word, (Game &game, u32 index, u32, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADDF88> record = get_available_entry(game, index, text_08C9113C);
    if (record == 0u) return record;
    const Ptr<Object_08ADF670_bits> flags = record + 0x8Au;
    if ((flags->node_flags & 8u) == 0u) {
        call_enter_hook(game);
        flags->record_flags |= 8u;
        flags->node_flags |= 8u;
        call_leave_hook(game);
    }
    call_enter_hook(game);
    record->flags |= 8u;
    return call_leave_hook(game);
}

} // namespace gt::game
