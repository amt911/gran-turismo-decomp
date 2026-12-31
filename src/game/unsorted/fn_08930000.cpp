// Functions from 08930000 on, in address order.
#include "gt/globals/08CA1.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08CF2.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/types/0883.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08930074u, find_value_by_slot, DoubleWord, (Game &game, u32 self, Ptr<Object_08838DA8_1> second)) {
    u32 result;
    {
        GT_FRAME(0x10u);
        result = SpecDB_instance(game);
    }
    return find_value_in_slot(game, result, second, self);
}

// 0x089300B0: a pair getter: v0 = raw, v1 = 0x22.
GT_FUNCTION(0x089300B0u, SpecDB_course_code_32_to_64, DoubleWord, (Game &, u32 raw)) {
    return pair(raw, 0x22u);
}

GT_FUNCTION(0x089300CCu, find_database_name_index, Word, (Game &game, u32 self, Ptr<Object_08838DA8_1> extra)) {
    u32 found;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_089366EC> first = SpecDB_instance(game);
        found = func_089366EC(game, first, self);
    }
    return find_sorted_name_index(game, found, extra);
}

GT_FUNCTION(0x08930110u, find_value_in_slot_38, DoubleWord, (Game &game, Ptr<Object_08838DA8_1> self)) {
    u32 found;
    {
        GT_FRAME(0x10u);
        found = SpecDB_instance(game);
    }
    return find_value_in_slot(game, found, self, 0x26u);
}

GT_FUNCTION(0x08930140u, find_value_in_slot_zero, DoubleWord, (Game &game, Ptr<Object_08838DA8_1> self)) {
    u32 found;
    {
        GT_FRAME(0x10u);
        found = SpecDB_instance(game);
    }
    return find_value_in_slot(game, found, self, 0u);
}

GT_FUNCTION(0x089301B8u, func_089301B8, Word, (Game &game, Ptr<Object_08838DA8_1> first)) {
    (void)first;
    return find_database_name_index(game, 0u, first);
}

GT_FUNCTION(0x089301C4u, find_name_index_in_first_table, Word, (Game &game, u32 code_low, u32 code_high)) {
    GT_FRAME(0x90u);
    GT_LOCAL(Object_08838DA8_1, local_0, 0u);
    const u32 found = copy_string_by_ids(game, code_low, code_high, pointer_cast<u8>(&local_0), 128u);
    return found != 0u ? find_database_name_index(game, 0u, &local_0) : 0xFFFFFFFFu;
}

// find_name_index_in_table_34 / find_name_index_in_first_table(a, b) -> find_database_name_index(34 / 0, buffer) for the 128-byte buffer
// copy_string_by_ids(a, b, buffer, 128) fills, or -1 when it fails.
GT_FUNCTION(0x08930204u, find_name_index_in_table_34, Word, (Game &game, u32 code_low, u32 code_high)) {
    GT_FRAME(0x90u);
    GT_LOCAL(Object_08838DA8_1, local_0, 0u);
    const u32 found = copy_string_by_ids(game, code_low, code_high, pointer_cast<u8>(&local_0), 128u);
    return found != 0u ? find_database_name_index(game, 34u, &local_0) : 0xFFFFFFFFu;
}

// count_entries_for_database_id(id_low, id_high): (s0, s1) = (v0, v1) of query_database_by_id(); the tail jump count_entries_for_ids(SpecDB_instance(), id_high, s0, s1).
GT_FUNCTION(0x08930290u, count_entries_for_database_id, Word, (Game &game, u32 id_low, u32 id_high)) {
    GT_FRAME(0x10u);
    const u64 both = query_database_by_id(game, id_low, id_high);
    const u32 low = static_cast<u32>(both);  // the callee reads the caller's id_low / id_high
    const u32 high = static_cast<u32>(both >> 32);
    const Ptr<Object_0893665C> owner = SpecDB_instance(game);
    return count_entries_for_ids(game, owner, id_high, low, high);
}

GT_FUNCTION(0x089302D0u, func_089302D0, Word, (Game &game, Ptr<Object_089302D0> self)) {
    return self->f8;
}

// 0x089302D8 (self = object): v0 = 0x089302D0(self) (the word at +8) rounded toward zero to a multiple of 4 — the asm's
// addiu 3 / slti 0 / movn pair, then an arithmetic shift; v1 keeps the biased value.
GT_FUNCTION(0x089302D8u, get_word_divided_by_four, Word, (Game &game, Ptr<Object_089302D0> self)) {
    GT_FRAME(0x10u);
    const s32 value = static_cast<s32>(func_089302D0(game, self));
    const s32 biased = value < 0 ? static_cast<s32>(static_cast<u32>(value) + 3u) : value;
    return static_cast<u32>(biased >> 2);
}

// find_race_code(key): find_value_in_slot(SpecDB_instance(), key, 35) (tail call).
GT_FUNCTION(0x08930308u, find_race_code, DoubleWord, (Game &game, Ptr<Object_08838DA8_1> key)) {
    u32 registry;
    {
        GT_FRAME(0x10u);
        registry = SpecDB_instance(game);
    }
    return find_value_in_slot(game, registry, key, 35u);
}

// get_car_entry_count(a0, a1): a 0x190-byte stack object is built by func_0893600C(sp); when dispatch_by_lookup_key(sp, a1, a0, a1') answers non-zero, v0 = func_0893273C(sp); either way func_08932448(sp) tears it down and v0 is the saved answer (0 when dispatch_by_lookup_key answered zero).
// Branches the routes do not take (checked against the asm by hand): dispatch_by_lookup_key answering zero (the saved answer 0).
GT_FUNCTION(0x08930458u, get_car_entry_count, Word, (Game &game, u32 first, u32 second)) {
    GT_FRAME(0x190u);
    GT_LOCAL(Object_0892C9F0, local_0, 0u);
    func_0893600C(game, &local_0);
    const u32 found = dispatch_by_lookup_key(game, address_of(local_0), second, first, second);
    u32 result = 0u;
    if (found != 0u) result = func_0893273C(game, pointer_cast<Object_0893273C>(&local_0));
    func_08932448(game);
    return result;
}

GT_FUNCTION(0x089304C0u, SpecDB_extract_table_number, Word, (Game &, u32, u32 second)) {
    return second;
}

GT_FUNCTION(0x089304C8u, SpecDB_extract_id, Word, (Game &, u32 first)) {
    return first;
}

// 0x089306BC: copy_course_record(key_low, key_high, sp) fills the frame's first word; v0 = that word.
GT_FUNCTION(0x089306BCu, get_course_record_word, Word, (Game &game, u32 key_low, u32 key_high)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    copy_course_record(game, key_low, key_high, &local_0);
    return local_0;
}

// 0x089306DC (index = index, flag_word = flag; v0 = 1): the table at 0x08CF297C holds, per index (4 bytes), an object created on first use: 0x08B62344(0x64) is handed to
// 0x08938554, stored, and 0x089363FC gives the name source (+0xC); with the name 0x08CDDE38[index] a text buffer (sizes of both 0x08B35F60 lengths + 0x23,
// 16-aligned, on the stack) is formatted with 0x08B3767C(buffer, length + 5, 0x08CA1F20, name, other) and passed to 0x08938BEC(object, buffer). With a flag
// byte of 1 and the table at 0x08CF296C empty for the index, a second object (0x08B62344(0xC) made by 0x08937E04) is stored there, the buffer formatted with
// 0x08CA1F2C and passed to 0x08937EBC(object, buffer).
GT_FUNCTION(0x089306DCu, load_databases_for_index, Word, (Game &game, u32 index, u32 flag_word)) {
    const u32 slot_offset = index << 2;
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x40u);
    const Ptr<Object_089306DC_primary> primary = slot_offset + &g_ring_slot_table;
    if (primary->database != 0u) return 0x1u;
    u32 object = static_cast<u32>(operator_new(game, 0x64u));
    Class_08CC67E8_construct_2(game, object);
    primary->database = object;
    const u32 source = SpecDB_instance(game);
    const u32 name = word(game, slot_offset + data_database_name_table);
    const u32 other = source + 0xCu;
    const u32 answer = gt_libc_strlen(game, other);
    object = answer;
    const u32 answer_2 = gt_libc_strlen(game, name);
    const u32 length = object + answer_2;
    Frame buffer_frame(game, with_bit_field(length + 0x23u, 0u, 0u, 4u));
    const u32 buffer = buffer_frame.at(0u);
    gt_libc_snprintf(game, buffer, length + 5u, text_08CA1F20, other, name);
    load_gtdb_record(game, primary->database, buffer);
    const Ptr<Object_089306DC_secondary> secondary = slot_offset + table_ring_slots;
    if (flag != 1u || secondary->database != 0u) {
        return 1u;
    }
    const Ptr<Object_08937DE8> created = static_cast<u32>(operator_new(game, 0xCu));
    Class_08CC67D8_construct_2(game, created);
    secondary->database = created;
    gt_libc_snprintf(game, buffer, length + 5u, text_08CA1F2C, other, name);
    load_gtid_record(game, secondary->database, buffer);
    return 1u;
}

// 0x08B14708: 0x08B144F0(a0) with the caller's own a0; v0 = its result.
// 0x08930844: 0x089306DC(1, 0); v0 = its result.
GT_FUNCTION(0x08930844u, load_databases_for_index_one, Word, (Game &game)) {
    GT_FRAME(0x10u);
    return load_databases_for_index(game, 1u, 0u);
}

// 0x08930864: load_databases_for_index(0, 0) runs under a 0x10 frame; v0 = 1 when it answered non-zero (`sltu v0, zero, v0`).
GT_FUNCTION(0x08930864u, load_databases_for_index_zero, Void, (Game &game)) {
    {
        GT_FRAME(0x10u);
        load_databases_for_index(game, 0u, 0u);
    }
}

GT_FUNCTION(0x08930908u, func_08930908, Void, (Game &game)) {
    destroy_ring_slot_objects(game, 1u);
}

GT_FUNCTION(0x08930910u, func_08930910, Word, (Game &game)) {
    return destroy_ring_slot_objects(game, 0u);
}

// copy_car_short_name(a, b, char *out, n): when get_record_three_words finds the entry, its name (get_string_by_index of the
// table's +0x1F0 and the entry's +0x8) is copied to out (libc_strncpy, at most n).
GT_FUNCTION(0x08930A9Cu, copy_car_short_name, Word, (Game &game, u32 self, u32 key_high, Ptr<u8> out, u32 n)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08930A28_2, local_0, 0u);
    const u32 result = get_record_three_words(game, self, key_high, &local_0);
    if (result == 0u) return result;
    const Ptr<Object_08930A9C_table> table = SpecDB_instance(game);
    const Ptr<u8> name = get_string_by_index(game, table->string_table, local_0.short_name_index);
    return libc_strncpy(game, out, name, n);
}

// 0x08930C0C (a0 = a first key part, a1 = a second key part): 0x089364AC(0x089363FC(), a0, 0) looks the pair up; when both
// its words are -1 the lookup is retried with 0x26 and a pair that is still -1 becomes a null answer; otherwise
// 0x08930B60(first, second, a1) answers the result.
GT_FUNCTION(0x08930C0Cu, find_and_load_car_record, Word, (Game &game, Ptr<Object_08838DA8_1> self, Ptr<Object_0880D054_2> mode)) {
    GT_FRAME(0x10u);
    for (u32 attempt = 0; attempt < 2u; ++attempt) {
        const Ptr<Object_089364AC> handle = SpecDB_instance(game);
        const u64 both = find_value_in_slot(game, handle, self, attempt == 0u ? 0u : 0x26u);
        const u32 first = static_cast<u32>(both);
        const u32 second = static_cast<u32>(both >> 32);
        if (first != 0xFFFFFFFFu || second != 0xFFFFFFFFu) {
            return load_car_record(game, first, second, mode);
        }
    }
    return 0u;
}

GT_FUNCTION(0x08930CA8u, copy_found_car_record, Word, (Game &game, Ptr<Object_08838DA8_1> self, u32 dest)) {
    GT_FRAME(0x30u);
    const u32 sp = frame.at(0u);
    const u32 ok = find_and_load_car_record(game, self, sp);
    if (ok != 0u) {
        for (u32 off = 0u; off < 0x20u; off += 4u) put(game, dest + off, word(game, sp + off));
    }
    return ok != 0u ? 1u : 0u;
}

// 0x08930DB8: copy_car_record(key_low, key_high, sp) fills the frame; v0 = the signed half at sp + 0x10.
GT_FUNCTION(0x08930DB8u, get_car_record_signed_half, Word, (Game &game, u32 key_low, u32 key_high)) {
    GT_FRAME(0x30u);
    copy_car_record(game, key_low, key_high, frame.at(0u));
    return static_cast<u32>(s16_at(game, frame.at(0x10u)));
}

GT_FUNCTION(0x08930E28u, SpecDB_get_car_year, Word, (Game &game, u32 pair, u32 car_high)) {
    GT_FRAME(0x30u);
    copy_car_record(game, pair, car_high, frame.at(0));
    return static_cast<u32>(static_cast<s16>((u16_at(game, frame.at(0xC)))));
}

GT_FUNCTION(0x08930E48u, SpecDB_get_car_country, Word, (Game &game, u32 car, u32 car_high)) {
    GT_FRAME(0x30u);
    copy_car_record(game, car, car_high, frame.at(0));
    return u8_at(game, frame.at(0x12));
}

GT_FUNCTION(0x08930E68u, get_car_record_byte_pair_2, Void, (Game &game, Ptr<Object_08838DA8_1> self, Ptr<Object_0883B6D4_2> first, Ptr<Object_0883B6D4_3> second)) {
    GT_FRAME(0x30u);
    if (find_and_load_car_record(game, self, frame.at(0u)) == 0u) return;
    const u32 a = u8_at(game, frame.at(19u));
    const u32 b = u8_at(game, frame.at(20u));
    first->f0 = a;
    second->f0 = b;
}

// get_car_record_byte_pair(a, b, p, q) / get_car_record_byte_pair_2(a, p, q) -> 1 and *p, *q = the bytes +0x13 / +0x14 of the record
// load_car_record / find_and_load_car_record fills, when it returns non-zero; else 0.
GT_FUNCTION(0x08930EBCu, get_car_record_byte_pair, Word, (Game &game, u32 key_low, u32 key_high, Ptr<Object_0883B6D4_2> first, Ptr<Object_0883B6D4_3> second)) {
    GT_FRAME(0x30u);
    if (load_car_record(game, key_low, key_high, frame.at(0u)) == 0u) return 0u;
    const u32 a = u8_at(game, frame.at(19u));
    const u32 b = u8_at(game, frame.at(20u));
    first->f0 = a;
    second->f0 = b;
    return 1u;
}

GT_FUNCTION(0x08931044u, get_table_entry_count, Word, (Game &game, u32 self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_089366EC> first = SpecDB_instance(game);
    const Ptr<Object_08931044_found> found = func_089366EC(game, first, self);
    u32 result = 0xFFFFFFFFu;
    if (found != 0u) {
        const Ptr<Object_08931044_answer> answer = found->f4;
        result = answer->entry_count;
    }
    return result;
}

GT_FUNCTION(0x08931088u, func_08931088, Word, (Game &game)) {
    return get_table_entry_count(game, 0x23u);
}

GT_FUNCTION(0x08931098u, func_08931098, Word, (Game &game)) {
    return get_table_entry_count(game, 0x22u);
}

// copy_table_string(0, index, buffer, size); its result is returned.
GT_FUNCTION(0x0893119Cu, func_0893119C, Word, (Game &game, u32 index, u32 buffer, u32 size)) {
    return copy_table_string(game, 0u, index, buffer, size);
}

GT_FUNCTION(0x089311CCu, get_instance_member_address, Word, (Game &game)) {
    u32 answer = 0u;
    {
        GT_FRAME(0x10u);
        answer = SpecDB_instance(game);
    }
    return answer + 0xCu;
}

// copy_car_name(self, code_high, sink = a2, tail = a3): get_record_three_words(self, code_high, sp + 0); when it answers zero v0 = 0. Otherwise self = SpecDB_instance()[0x1F0] and the word at sp + 0 go to get_string_by_index, whose answer is handed on as libc_strncpy(sink, answer, tail); v0 is that call's.
// Branches the routes do not take (checked against the asm by hand): get_record_three_words answering zero (v0 = 0).
GT_FUNCTION(0x089311ECu, copy_car_name, Word, (Game &game, u32 self, u32 code_high, Ptr<u8> sink, u32 tail)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08930A28_2, local_0, 0u);
    const u32 found = get_record_three_words(game, self, code_high, &local_0);
    if (found == 0u) return found;
    const Ptr<Object_089311EC_owner> owner = SpecDB_instance(game);
    const Ptr<u8> answer = get_string_by_index(game, owner->string_table, local_0.name_index);
    return libc_strncpy(game, sink, answer, tail);
}

// get_database_string_for_key(a, b) -> get_database_string(*out) when the object SpecDB_instance() holds has an entry for the key
// func_08936578(SpecDB_instance(), a, b) at index 34 (load_resource_from_indexed_table fills *out), else 0.
GT_FUNCTION(0x089312DCu, get_database_string_for_key, Word, (Game &game, u32 a, u32 b)) {
    GT_FRAME(0x30u);
    const u32 first = SpecDB_instance(game);
    const u32 key = func_08936578(game, first, b, a, b);
    const Ptr<Object_089364AC> second = SpecDB_instance(game);
    if (load_resource_from_indexed_table(game, second, key, 34u, frame.at(0u)) != 0u)
        return get_database_string(game, word(game, frame.at(0u)));
    return 0u;
}

// 0x08931350: two text-reader calls, then a lookup on the result; 0 when the lookup finds nothing, else the value
// at the object's +0x1EC through the last call.
GT_FUNCTION(0x08931350u, get_record_string_for_key, Word, (Game &game, u32 self, u32 key)) {
    GT_FRAME(0x30u);
    const u32 reader = SpecDB_instance(game);
    const u32 entry = func_08936578(game, reader, key, self, key);
    const Ptr<Object_089364AC> owner = SpecDB_instance(game);
    const u32 record = frame.at(0u);
    const u32 found = load_resource_from_indexed_table(game, owner, entry, 0x22u, record);
    u32 result = 0u;
    if (found != 0u) {
        const Ptr<Object_08931350_r5> holder = SpecDB_instance(game);
        const Ptr<Object_08937B28> object = holder->string_table;
        const u32 index = word(game, record + 4u);
        result = get_string_by_index(game, object, index);
    }
    return result;
}

GT_FUNCTION(0x0893168Cu, func_0893168C, Void, (Game &game, Ptr<Object_08838DA8> self)) {
    self->entries = 0u;
}

GT_FUNCTION(0x08931694u, func_08931694, Word, (Game &game, Ptr<Object_08931694> self)) {
    const Ptr<Object_08931694_inner> inner = self->inner;
    return inner->f8A;
}

GT_FUNCTION(0x089316A0u, func_089316A0, Word, (Game &game, Ptr<Object_089316A0> self)) {
    const Ptr<Object_089316A0_inner> inner = self->inner;
    return inner->f8B;
}

GT_FUNCTION(0x089316ACu, func_089316AC, Word, (Game &game, Ptr<Object_089316AC> self)) {
    const Ptr<Object_089316AC_inner> inner = self->inner;
    return inner->f8C;
}

GT_FUNCTION(0x089316B8u, func_089316B8, Word, (Game &game, Ptr<Object_089316B8> self)) {
    const Ptr<Object_089316B8_inner> inner = self->inner;
    return inner->f8D;
}

GT_FUNCTION(0x089316C4u, func_089316C4, Word, (Game &game, Ptr<Object_089316C4> self)) {
    const Ptr<Object_089316C4_inner> inner = self->f4;
    return inner->f8E;
}

GT_FUNCTION(0x089316D0u, func_089316D0, Word, (Game &game, Ptr<Object_089316D0> block)) {
    const Ptr<Object_089316D0_kept_v1> inner = block->inner;
    return u16_at(game, inner + 0x58u);
}

GT_FUNCTION(0x089316DCu, func_089316DC, Word, (Game &game, Ptr<Object_089316DC> self)) {
    const u32 value = self->f4;
    return u8_at(game, value + 147u);
}

GT_FUNCTION(0x089316E8u, func_089316E8, Word, (Game &game, Ptr<Object_089316E8> self)) {
    const Ptr<Object_089316E8_inner> inner = self->f4;
    return inner->f8F;
}

GT_FUNCTION(0x089316F4u, func_089316F4, Word, (Game &game, Ptr<Object_089316D0> block)) {
    const Ptr<Object_089316D0_kept_v1> inner = block->inner;
    return u8_at(game, inner + 144u);
}

GT_FUNCTION(0x08931700u, func_08931700, Word, (Game &game, Ptr<Object_08931700> self)) {
    const Ptr<Object_08931700_inner> inner = self->f4;
    return inner->f91;
}

GT_FUNCTION(0x0893170Cu, func_0893170C, Word, (Game &game, Ptr<Object_089316D0> block)) {
    const Ptr<Object_089316D0_kept_v1> inner = block->inner;
    return u8_at(game, inner + 146u);
}

GT_FUNCTION(0x08931718u, func_08931718, Word, (Game &game, Ptr<Object_089316D0> block)) {
    const Ptr<Object_089316D0_kept_v1> inner = block->inner;
    return u8_at(game, inner + 148u);
}

GT_FUNCTION(0x08931724u, func_08931724, Word, (Game &game, Ptr<Object_08931724> self)) {
    const u32 value = self->f4;
    return u8_at(game, value + 149u);
}

GT_FUNCTION(0x08931730u, func_08931730, Word, (Game &game, Ptr<Object_08931730> self)) {
    const u32 value = self->f4;
    return u8_at(game, value + 150u);
}

GT_FUNCTION(0x0893173Cu, func_0893173C, Word, (Game &game, Ptr<Object_0893173C> self)) {
    const u32 value = self->f4;
    return u8_at(game, value + 151u);
}

GT_FUNCTION(0x08931748u, func_08931748, Word, (Game &game, Ptr<Object_08931748> self)) {
    const u32 value = self->f4;
    return u8_at(game, value + 152u);
}

GT_FUNCTION(0x08931754u, func_08931754, Word, (Game &game, Ptr<Object_08931754> self)) {
    const u32 value = self->f4;
    return u8_at(game, value + 153u);
}

GT_FUNCTION(0x08931760u, func_08931760, Word, (Game &game, Ptr<Object_08931760> self)) {
    const u32 value = self->f4;
    return u8_at(game, value + 154u);
}

GT_FUNCTION(0x0893176Cu, func_0893176C, Word, (Game &game, Ptr<Object_0893176C> self)) {
    const u32 value = self->f4;
    return u8_at(game, value + 155u);
}

GT_FUNCTION(0x08931778u, func_08931778, Word, (Game &game, Ptr<Object_08931778> self)) {
    const u32 value = self->f4;
    return u8_at(game, value + 156u);
}

GT_FUNCTION(0x08931784u, func_08931784, Word, (Game &game, Ptr<Object_08931784> block)) {
    const u32 value = block->f4;
    return u8_at(game, value + 90u);
}

GT_FUNCTION(0x08931790u, func_08931790, Word, (Game &game, Ptr<Object_089316D0> self)) {
    const Ptr<Object_089316D0_kept_v1> inner = self->inner;
    return u8_at(game, inner + 91u);
}

GT_FUNCTION(0x0893179Cu, func_0893179C, Word, (Game &game, Ptr<Object_0893179C> self)) {
    const u32 value = self->f4;
    return u8_at(game, value + 96u);
}

GT_FUNCTION(0x089317A8u, func_089317A8, Word, (Game &game, Ptr<Object_089317A8> self)) {
    const u32 value = self->f4;
    return u8_at(game, value + 98u);
}

GT_FUNCTION(0x089317B4u, func_089317B4, Word, (Game &game, Ptr<Object_089317B4> self)) {
    const Ptr<Object_089317B4_inner> inner = self->f4;
    return inner->f63;
}

GT_FUNCTION(0x089317C0u, func_089317C0, Word, (Game &game, Ptr<Object_089317C0> self)) {
    const Ptr<Object_089317C0_inner> inner = self->f4;
    return inner->f64;
}

GT_FUNCTION(0x089317CCu, func_089317CC, Word, (Game &game, Ptr<Object_089317CC> self)) {
    const u32 value = self->f4;
    return u8_at(game, value + 101u);
}

GT_FUNCTION(0x089317D8u, func_089317D8, Word, (Game &game, Ptr<Object_089317D8> self)) {
    const Ptr<Object_089317D8_inner> inner = self->f4;
    return inner->f66;
}

GT_FUNCTION(0x089317E4u, func_089317E4, Word, (Game &game, Ptr<Object_089317E4> self)) {
    const Ptr<Object_089317E4_inner> inner = self->f4;
    return inner->f67;
}

GT_FUNCTION(0x089317F0u, func_089317F0, Word, (Game &game, Ptr<Object_089317F0> self)) {
    const Ptr<Object_089317F0_inner> inner = self->f4;
    return inner->f68;
}

GT_FUNCTION(0x089317FCu, func_089317FC, Word, (Game &game, Ptr<Object_089317FC> self)) {
    const Ptr<Object_089317FC_inner> inner = self->f4;
    return inner->f69;
}

GT_FUNCTION(0x08931808u, func_08931808, Word, (Game &game, Ptr<Object_08931808> self)) {
    const Ptr<Object_08931808_inner> inner = self->f4;
    return inner->f6A;
}

GT_FUNCTION(0x08931814u, func_08931814, Word, (Game &game, Ptr<Object_08931814> self)) {
    const Ptr<Object_08931814_inner> inner = self->f4;
    return inner->f6B;
}

GT_FUNCTION(0x08931820u, func_08931820, Word, (Game &game, Ptr<Object_08931820> self)) {
    const u32 value = self->f4;
    return u8_at(game, value + 108u);
}

GT_FUNCTION(0x0893182Cu, func_0893182C, Word, (Game &game, Ptr<Object_0893182C> self)) {
    const u32 value = self->f4;
    return u8_at(game, value + 109u);
}

GT_FUNCTION(0x08931838u, func_08931838, Word, (Game &game, Ptr<Object_08931838> self)) {
    const u32 value = self->f4;
    return u8_at(game, value + 110u);
}

GT_FUNCTION(0x08931844u, func_08931844, Word, (Game &game, Ptr<Object_08931844> self)) {
    const u32 value = self->f4;
    return u8_at(game, value + 112u);
}

GT_FUNCTION(0x08931850u, func_08931850, Word, (Game &game, Ptr<Object_08931850> self)) {
    const u32 value = self->f4;
    return u8_at(game, value + 113u);
}

GT_FUNCTION(0x0893185Cu, func_0893185C, Word, (Game &game, Ptr<Object_0893185C> self)) {
    const u32 value = self->f4;
    return u8_at(game, value + 111u);
}

// 100 times the halfword at +0x36 of the object at +4.
GT_FUNCTION(0x08931868u, get_halfword_times_hundred, Word, (Game &game, Ptr<Object_08931868> self)) {
    const Ptr<Object_08931868_object> object = self->f4;
    const u32 index = static_cast<u32>(object->f36);
    const u32 twenty = (index << 2) + (index << 4);
    return twenty + (twenty << 2);
}

GT_FUNCTION(0x08931888u, func_08931888, Word, (Game &game, Ptr<Object_08931888> self)) {
    const Ptr<Object_08931888_inner> inner = self->f4;
    return inner->f5C;
}

GT_FUNCTION(0x08931894u, func_08931894, Word, (Game &game, Ptr<Object_08931894> self)) {
    const Ptr<Object_08931894_inner> inner = self->f4;
    return inner->f5D;
}

GT_FUNCTION(0x089318A0u, func_089318A0, Word, (Game &game, Ptr<Object_089318A0> self)) {
    const Ptr<Object_089318A0_inner> inner = self->f4;
    return inner->f5F;
}

GT_FUNCTION(0x089318ACu, func_089318AC, Word, (Game &game, Ptr<Object_089318AC> self)) {
    const Ptr<Object_089318AC_inner> inner = self->f4;
    return inner->f60;
}

GT_FUNCTION(0x089318B8u, func_089318B8, Word, (Game &game, Ptr<Object_089318B8> self)) {
    const u32 value = self->f4;
    return u8_at(game, value + 97u);
}

// Field 0x88u of the object at +0x4.
GT_FUNCTION(0x089318F4u, func_089318F4, Word, (Game &game, Ptr<Object_089318F4> self)) {
    const Ptr<Object_089318F4_object> object = self->f4;
    return static_cast<u32>(object->f88);
}

// 0x08931910 (a0 = object): a0 = 0x089363FC(a0), then a tail call of 0x089365F8 with the words at +8 and +0xC as a2 / a3.
GT_FUNCTION(0x08931910u, get_second_id_string, Word, (Game &game, Ptr<Object_08931910> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_089364AC> first = SpecDB_instance(game);
    frame.close();
    return find_string_by_ids(game, first, 0u, self->second_id_low, self->second_id_high);
}

// 0x08931940: the same with the words at +0x10 and +0x14.
GT_FUNCTION(0x08931940u, get_third_id_string, Word, (Game &game, Ptr<Object_08931940> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_089364AC> first = SpecDB_instance(game);
    frame.close();
    return find_string_by_ids(game, first, 0u, self->third_id_low, self->f14);
}

GT_FUNCTION(0x08931970u, func_08931970, DoubleWord, (Game &game, Ptr<Object_089316D0> self)) {
    return pair(self->f10, self->f14);
}

// Returns 100 times the halfword at +0x16 of the entry at word(self+4) + 2*key, or 0 when key is not below 16 (signed).
GT_FUNCTION(0x08931990u, get_prize_by_index, Word, (Game &game, Ptr<Object_08931990> self, u32 key)) {
    if (static_cast<s32>(key) >= 0x10) return 0u;
    const u32 entry = self->f4 + (key << 1);
    return u16_at(game, entry + 0x16u) * 100u;
}

// A time record (minutes, seconds, milliseconds) as milliseconds.
GT_FUNCTION(0x089319C8u, get_first_time_in_milliseconds, Word, (Game &game, Ptr<Object_089319C8> self)) {
    const Ptr<Object_089319C8_record> record = self->f4;
    const u32 seconds = record->seconds;
    const u32 minutes = record->minutes;
    const u32 millis = record->millis;
    return seconds * 1000u + minutes * 0xEA60u + millis;
}

// get_first_time_in_milliseconds with other constants:
GT_FUNCTION(0x08931A04u, get_second_time_in_milliseconds, Word, (Game &game, Ptr<Object_08931A04> self)) {
    const Ptr<Object_08931A04_record> record = self->f4;
    const u32 seconds = record->f75;
    const u32 minutes = record->minutes;
    const u32 millis = record->millis;
    return seconds * 1000u + minutes * 0xEA60u + millis;
}

GT_FUNCTION(0x08931A40u, get_third_time_in_milliseconds, Word, (Game &game, Ptr<Object_08931A40> self)) {
    const Ptr<Object_08931A40_record> record = self->f4;
    const u32 seconds = record->seconds;
    const u32 minutes = record->minutes;
    const u32 millis = record->millis;
    return seconds * 1000u + minutes * 0xEA60u + millis;
}

GT_FUNCTION(0x08931B20u, release_held_member, Void, (Game &game, Ptr<Object_08838DA8> value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08838DA8> self = value;
        const Ptr<Object_08936748_result> member = self->entries;
        if (member != 0u) {
            func_08937B04(game, member);
            self->entries = 0u;
        }
    }
}

GT_FUNCTION(0x08931BFCu, Class_08CC67A8_destroy_and_free, Void, (Game &game, Ptr<Object_08838DA8> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CC67A8;
        release_held_member(game, self);
        func_08937B04(game, self->block);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08931C38u, Class_08CC67A8_destroy, Void, (Game &game, Ptr<Object_08838DA8> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CC67A8;
        release_held_member(game, self);
    }
    func_08937B04(game, self->block);
}

GT_FUNCTION(0x08931D04u, set_ids_by_name, Word, (Game &game, Ptr<Object_08838DA8> self, Ptr<Object_08838DA8_1> argument_value)) {
    GT_FRAME(0x10u);
    const Ptr<Object_089364AC> first = SpecDB_instance(game);
    const u64 answer = find_value_in_slot(game, first, argument_value, 0x22u);
    const u32 g = static_cast<u32>(answer);
    const u32 g_second = static_cast<u32>(answer >> 32);
    if (g == 0xFFFFFFFFu && g_second == 0xFFFFFFFFu) {
        return 0u;
    }
    return set_ids_if_key_exists(game, self, 0xFFFFFFFFu, g, g_second);
}

GT_FUNCTION(0x08931EC0u, construct_from_name, Word, (Game &game, Ptr<Object_08838DA8> self, Ptr<Object_08838DA8_1> argument_value)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CC67A8;
        func_0893168C(game, self);
    }
    return apply_id_found_by_name(game, self, argument_value);
}

GT_FUNCTION(0x08931F04u, construct_from_name_2, Word, (Game &game, Ptr<Object_08838DA8> self, Ptr<Object_08838DA8_1> argument_value)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CC67A8;
        func_0893168C(game, self);
    }
    return apply_id_found_by_name(game, self, argument_value);
}

GT_FUNCTION(0x0893205Cu, get_file_data_first_word, Word, (Game &game, Ptr<Object_08838DA8> self)) {
    const u32 a1 = later_argument(game, 1);
    GT_FRAME(0x10u);
    const Ptr<Object_08936748_result> cached = self->entries;
    if (cached != 0u) {
        return word(game, cached);
    }
    u32 result = 0xFFFFFFFFu;
    if (load_and_hold_file_data(game, self, a1, self->f8, self->fC) != 0u)
        result = word(game, self->entries);
    return result;
}

// 0x0893215C: the two words from 0x08932100 go to 0x08935640; then the value from 0x089320A4, less one unless all its bits
// are set, goes to 0x08932748. Returns what the 0x08935640 call returned.
GT_FUNCTION(0x0893215Cu, load_setup_with_color, Word, (Game &game, Ptr<Object_08838DA8> self, u32 index, Ptr<Object_0892C9F0> object)) {
    GT_FRAME(0x20u);
    const u64 id = get_entry_first_pair(game, self, index);
    const u32 result = load_setup_from_car_id(game, object, index, static_cast<u32>(id), static_cast<u32>(id >> 32));
    const u64 entry = get_entry_second_pair(game, self, index);
    const u32 previous = (static_cast<u32>(entry) == 0xFFFFFFFFu && static_cast<u32>(entry >> 32) == 0xFFFFFFFFu) ? 0xFFFFFFFFu
                                                                                                                   : static_cast<u32>(entry) - 1u;
    set_color_index(game, object, previous);
    return result;
}

GT_FUNCTION(0x089322BCu, func_089322BC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x089322C4u, func_089322C4, Void, (Game &)) {
}

// reset_car_setup(record): resets a car-setup record — the 64-bit slots +0x0..+0x104 (but +0x10) to -1,
// +0x10 = 0xFF, levels +0x15C.. (1, 100, 5, 1 / 100 / 5), the 22 bytes +0x168.. and +0x164 / +0x166 cleared.
GT_FUNCTION(0x089322CCu, reset_car_setup, Word, (Game &game, Ptr<Object_0892C9F0> self)) {
    put8(game, self + 16u, 0xFFu);
    for (u32 at = 0u; at <= 260u; at += 4u) {
        if (at == 16u || at == 20u) continue;
        put(game, self + at, 0xFFFFFFFFu);
    }
    put8(game, self + 348u, 1u);
    put8(game, self + 352u, 100u);
    put8(game, self + 354u, 5u);
    put8(game, self + 355u, 1u);
    put16(game, self + 342u, 0u);
    put16(game, self + 344u, 100u);
    put16(game, self + 346u, 0u);
    for (const u32 at : {349u, 350u, 351u}) put8(game, self + at, 0u);
    put8(game, self + 353u, 5u);
    for (u32 i = 0u; i < 22u; ++i) put8(game, self + 360u + i, 0u);
    put16(game, self + 358u, 0u);
    put16(game, self + 356u, 0u);
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08932440u, func_08932440, Void, (Game &)) {
}

GT_FUNCTION(0x08932448u, func_08932448, Void, (Game &)) {
}

// copy_record_bytes(dst, src) -> dst, after copying 384 bytes.
GT_FUNCTION(0x08932450u, copy_record_bytes, Word, (Game &game, u32 dst, u32 src)) {
    for (u32 offset = 0u; offset < 384u; offset += 4u) put(game, dst + offset, word(game, src + offset));
    return dst;
}

GT_FUNCTION(0x08932494u, is_record_equal, Word, (Game &game, Ptr<Object_08838DA8_1> block, Ptr<Object_08838DA8_1> other_block)) {
    GT_FRAME(0x10u);
    {
        const u32 result = gt_libc_memcmp(game, block, other_block, 0x180u);
        return result == 0u ? 1u : 0u;
    }
}

// func_089324DC(this) -> 1, clearing the bytes at +0x154 and +0x153; func_08B1D5B0(this, x): +0x8 = x,
// +0x0 = 6.
GT_FUNCTION(0x089324DCu, func_089324DC, Word, (Game &game, Ptr<Object_089324DC> self)) {
    self->f154 = 0u;
    self->f153 = 0u;
    return 1u;
}

// func_089324EC(-, x, low, high) -> x clamped to [low, high] (signed).
GT_FUNCTION(0x089324ECu, func_089324EC, Word, (Game &, Ptr<Object_0892C9F0>, u32 value, u32 minimum, u32 maximum)) {
    const auto x = static_cast<s32>(value);
    const auto low = static_cast<s32>(minimum);
    const auto high = static_cast<s32>(maximum);
    return static_cast<u32>(std::min(std::max(x, low), high));
}

// 0x08932528: the same with the words at +0 and +4.
GT_FUNCTION(0x08932528u, get_first_id_string, Word, (Game &game, Ptr<Object_08932528> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_089364AC> first = SpecDB_instance(game);
    frame.close();
    return find_string_by_ids(game, first, 0u, self->first_id_low, self->first_id_high);
}

// func_08932558(pair) -> the 64-bit value at pair; CarParameter::car_code(holder) -> that of row (signed byte
// at +0x8 of *holder) in the rows of 384 bytes at +0x38.
GT_FUNCTION(0x08932558u, func_08932558, DoubleWord, (Game &game, Ptr<Object_0892C9F0> self)) {
    return pair(self->primary_record[0u].f0, word(game, self + 0x4u));
}

// func_08BA4C44 with other constants:
GT_FUNCTION(0x08932564u, func_08932564, DoubleWord, (Game &game, Ptr<Object_08932564> self)) {
    return pair(self->f8, self->fC);
}

GT_FUNCTION(0x08932598u, is_cvt, Word, (Game &game, Ptr<Object_08932598> self)) {
    GT_FRAME(0x40u);
    const Ptr<Object_089364AC> object = SpecDB_instance(game);
    load_record_by_key(game, object, 0u, self->key_low, self->key_high, frame.at(0u));
    const u32 kind = (u8_at(game, frame.at(0x23u)) - 1u) & 0xFFu;
    return kind < 2u ? 1u : 0u;
}

GT_FUNCTION(0x089325E0u, is_automatic_only, Word, (Game &game, Ptr<Object_089325E0> self)) {
    GT_FRAME(0x40u);
    {
        const Ptr<Object_089364AC> registry = SpecDB_instance(game);
        const u32 key_a = self->key_a;
        const u32 key_b = self->key_b;
        (void)load_record_by_key(game, registry, 0u, key_a, key_b, frame.at(0u));
    }
    const u32 kind = u8_at(game, frame.at(35u));
    return (kind == 1u || kind == 3u || kind == 4u) ? 1u : 0u;
}

// 0x08932688 (a0 = object): first = 0x089363FC(a0); 0x08936584(first, a1, word +0x40, word +0x44) with t0 = the frame slot;
// v0 = 1 when the slot's byte at +0x23 is 1, 3, 4 or 7, else 0.
GT_FUNCTION(0x08932688u, is_transmission_kind_1_3_4_7, Word, (Game &game, Ptr<Object_08932688> self)) {
    GT_FRAME(0x40u);
    const u32 slot = frame.at(0u);
    const Ptr<Object_089364AC> first = SpecDB_instance(game);
    const u32 key_low = self->key_low;
    const u32 key_high = self->key_high;
    load_record_by_key(game, first, 0u, key_low, key_high, slot);
    const u32 kind = u8_at(game, slot + 0x23u);
    return (kind == 1u || kind == 3u || kind == 4u || kind == 7u) ? 1u : 0u;
}

// Forwarders: func_08932730(pair) -> query_database_by_id(pair[0], pair[1]); func_089F0AFC(this) ->
// release_decoded_buffer(this + 0xC); func_08A94CE8(key) -> Holder_copy(key, the table at 0x08CF6ED8).
GT_FUNCTION(0x08932730u, func_08932730, DoubleWord, (Game &game, Ptr<Object_08932730> self)) {
    return query_database_by_id(game, self->database_id_low, self->database_id_high);
}

GT_FUNCTION(0x0893273Cu, func_0893273C, Word, (Game &game, Ptr<Object_0893273C> self)) {
    return count_entries_for_database_id(game, self->database_id_low, self->f4);
}

// set_color_index(this, n) -> whether n is under func_0893273C's limit (then stored as the byte +0x10).
GT_FUNCTION(0x08932748u, set_color_index, Word, (Game &game, Ptr<Object_0892C9F0> self, u32 n)) {
    u32 limit;
    {
        GT_FRAME(0x10u);
        limit = func_0893273C(game, pointer_cast<Object_0893273C>(self));
    }
    if (!(static_cast<s32>(n) < static_cast<s32>(limit))) return 0u;
    put8(game, self + 16u, static_cast<u8>(static_cast<u8>(n)));
    return 1u;
}

GT_FUNCTION(0x08932798u, func_08932798, Word, (Game &)) {
    return 1u;
}

// 0x089327A0 (a0 = object, a1): the signed byte +0x10, when it is not -1, goes to 0x08932798(a0, byte, a1) whose answer
// is v0; a -1 byte answers 0.
GT_FUNCTION(0x089327A0u, query_selected_index, Word, (Game &game, Ptr<Object_089327A0> self, u32 second)) {
    GT_FRAME(0x10u);
    const s32 selector = self->selector;
    ;  // v1 = -1, as the asm sets it before the test
    u32 value = 0u;
    if (selector != -1) value = func_08932798(game);
    return value;
}

GT_FUNCTION(0x08932890u, get_drivetrain_type, Word, (Game &game, Ptr<Object_08932890> self)) {
    GT_FRAME(0x30u);
    {
        u32 key_a = self->key_a;
        u32 key_b = self->key_b;
        const Ptr<Object_089364AC> registry = SpecDB_instance(game);
        (void)load_record_by_key(game, registry, 0u, key_a, key_b, frame.at(0u));
    }
    return u8_at(game, frame.at(16u));
}

GT_FUNCTION(0x08932944u, is_drivetrain_flag_set, Word, (Game &game, Ptr<Object_08932944> self)) {
    GT_FRAME(0x30u);
    {
        u32 key_a = self->key_a;
        u32 key_b = self->key_b;
        const Ptr<Object_089364AC> registry = SpecDB_instance(game);
        (void)load_record_by_key(game, registry, 0u, key_a, key_b, frame.at(0u));
    }
    return u8_at(game, frame.at(15u)) == 1u ? 1u : 0u;
}

// func_XXXXXXXX (query truncate): see query_truncate.
GT_FUNCTION(0x08932988u, get_catalog_power, Word, (Game &game, Ptr<Object_08932988> self)) {
    GT_FRAME(0x90u);
    const Ptr<Object_089364AC> handle = SpecDB_instance(game);
    (void)load_record_by_key(game, handle, 0u, self->key_low, self->f34, frame.at(0u));
    const float value = static_cast<float>(static_cast<s32>(u16_at(game, frame.at(0x0000001Eu))));
    const float answer = UnitSystem_get_power_for_display(game, pointer_cast<Object_08B48C30>(&g_unit_system), value);
    const u32 truncated = truncated_word(answer);
    return truncated;
}

GT_FUNCTION(0x089329E0u, get_catalog_torque, Word, (Game &game, Ptr<Object_089329E0> self)) {
    GT_FRAME(0x90u);
    const Ptr<Object_089364AC> handle = SpecDB_instance(game);
    (void)load_record_by_key(game, handle, 0u, self->key_low, self->key_high, frame.at(0u));
    const float value = static_cast<float>(static_cast<s32>(u16_at(game, frame.at(0x00000020u))));
    const float answer = UnitSystem_get_torque_for_display(game, &g_unit_system, value);
    const u32 truncated = truncated_word(answer);
    return truncated;
}

// query rows
GT_FUNCTION(0x08932A38u, get_record_fifth_halfword, Word, (Game &game, Ptr<Object_08932A38> self)) {
    GT_FRAME(0x30u);
    const Ptr<Object_089364AC> registry = SpecDB_instance(game);
    (void)load_record_by_key(game, registry, 0u, self->key_low, self->f2C, frame.at(0u));
    return u16_at(game, frame.at(0x00000008u));
}

GT_FUNCTION(0x08932A74u, get_record_sixth_halfword, Word, (Game &game, Ptr<Object_08932A74> self)) {
    GT_FRAME(0x30u);
    const Ptr<Object_089364AC> registry = SpecDB_instance(game);
    (void)load_record_by_key(game, registry, 0u, self->key_low, self->key_high, frame.at(0u));
    return u16_at(game, frame.at(0x0000000Au));
}

GT_FUNCTION(0x08932AB0u, get_other_record_fifth_halfword, Word, (Game &game, Ptr<Object_08932AB0> self)) {
    GT_FRAME(0x30u);
    const Ptr<Object_089364AC> registry = SpecDB_instance(game);
    (void)load_record_by_key(game, registry, 0u, self->key_low, self->f7C, frame.at(0u));
    return u16_at(game, frame.at(0x00000008u));
}

// Queries of the record load_record_by_key fills from a key {a, b} stored in the object: get_keyed_record_halfword (key +0x28, the half
// +0xC), is_drivetrain_flag_set (key +0x38, whether the byte +0xF is 1), get_drivetrain_type (key +0x38, the byte +0x10), is_automatic_only
// (key +0x40, whether the byte +0x23 is 1, 3 or 4).
GT_FUNCTION(0x08932AECu, get_keyed_record_halfword, Word, (Game &game, Ptr<Object_08932AEC> self)) {
    GT_FRAME(0x30u);
    {
        const Ptr<Object_089364AC> registry = SpecDB_instance(game);
        const u32 a1 = later_argument(game, 1);
        (void)load_record_by_key(game, registry, a1, self->key_low, self->key_high, frame.at(0u));
    }
    return u16_at(game, frame.at(12u));
}

// 0x08932BFC (a0 = the object): unless its keys at +0xC8 and +0xCC are both -1, calls 0x089363FC(-1) for an object and then
// 0x08936584 on it with the keys and a scratch word at sp+0; returns the byte the callee left at sp+6. Otherwise returns -1.
GT_FUNCTION(0x08932BFCu, get_record_seventh_byte, Word, (Game &game, Ptr<Object_0892C9F0> self)) {
    GT_FRAME(0x20u);
    u32 result = 0xFFFFFFFFu;
    const u32 key = word(game, self + 0xC8u);
    if (key != 0xFFFFFFFFu || word(game, self + 0xCCu) != key) {
        const Ptr<Object_089364AC> object = SpecDB_instance(game);
        load_record_by_key(game, object, 0u, word(game, self + 0xC8u), word(game, self + 0xCCu), frame.at(0u));
        result = u8_at(game, frame.at(6u));
    }
    return result;
}

// 0x08932CE0 (a0 = the object): the same as 0x08932BFC with the keys at +0x40 and +0x44 and the returned byte at sp+0x22 (frame 0x40).
GT_FUNCTION(0x08932CE0u, get_record_byte_thirty_four, Word, (Game &game, Ptr<Object_0892C9F0> self)) {
    GT_FRAME(0x40u);
    u32 result = 0xFFFFFFFFu;
    const u32 key = word(game, self + 0x40u);
    if (key != 0xFFFFFFFFu || word(game, self + 0x44u) != key) {
        const Ptr<Object_089364AC> object = SpecDB_instance(game);
        load_record_by_key(game, object, 0u, word(game, self + 0x40u), word(game, self + 0x44u), frame.at(0u));
        result = u8_at(game, frame.at(0x22u));
    }
    return result;
}

GT_FUNCTION(0x08932D40u, get_front_tire_category, Word, (Game &game, Ptr<Object_0892C9F0> self)) {
    const u32 low = word(game, self + 88u);
    const u32 high = word(game, self + 92u);
    if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) {
        return 0xFFFFFFFFu;
    }
    GT_FRAME(0x50u);
    const Ptr<Object_089364AC> store = SpecDB_instance(game);
    (void)load_record_by_key(game, store, 0u, word(game, self + 88u), word(game, self + 92u), frame.at(0u));
    return u8_at(game, frame.at(58u));
}

// get_rear_tire_category / get_front_tire_category(this) -> byte +0x38 / +0x3A of the record keyed by +0x60 / +0x58, or -1 for an
// unset key.
GT_FUNCTION(0x08932DA0u, get_rear_tire_category, Word, (Game &game, Ptr<Object_0892C9F0> self)) {
    const u32 low = word(game, self + 96u);
    const u32 high = word(game, self + 100u);
    if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) {
        return 0xFFFFFFFFu;
    }
    GT_FRAME(0x50u);
    const Ptr<Object_089364AC> store = SpecDB_instance(game);
    (void)load_record_by_key(game, store, 0u, word(game, self + 96u), word(game, self + 100u), frame.at(0u));
    return u8_at(game, frame.at(56u));
}

// The byte at +0x15E, or -1 when it is zero.
GT_FUNCTION(0x089335E0u, func_089335E0, Word, (Game &game, Ptr<Object_089335E0> self)) {
    const u32 value = self->f15E;
    return value != 0u ? value : 0xFFFFFFFFu;
}

// Checks the fifteen (first, second) word pairs at +0x18, +0x20, +0x28, +0x30, +0x38, +0x40, +0x48, +0x50,
// +0x58, +0x60, +0x68, +0x78, +0xA8, +0xD8 and +0xE0 of the object through has_key_for_ids, passing on the caller's a1;
// the first false answer gives 0, all fifteen true give 1.
GT_FUNCTION(0x089335F0u, are_all_id_pairs_valid, Word, (Game &game, u32 object)) {
    GT_FRAME(0x10u);
    const u32 caller = later_argument(game, 1);
    static constexpr u32 kOffsets[] = {0x18u, 0x20u, 0x28u, 0x30u, 0x38u, 0x40u, 0x48u, 0x50u,
                                       0x58u, 0x60u, 0x68u, 0x78u, 0xA8u, 0xD8u, 0xE0u};
    u32 answer = 1u;
    for (const u32 offset : kOffsets) {
        const u32 first = word(game, object + offset);
        const u32 second = word(game, object + offset + 4u);
        const Ptr<Object_089364AC> table = SpecDB_instance(game);
        if (has_key_for_ids(game, table, caller, first, second) == 0u) {
            answer = 0u;
            break;
        }
    }
    return answer;
}

// 0x0893389C: v0 = the word at +0xC0 and v1 = the word at +0xC4 of the object the global pointer 0x08CF2968 holds.
GT_FUNCTION(0x0893389Cu, func_0893389C, DoubleWord, (Game &game)) {
    constexpr u32 kSession = &g_session_object;
    const Ptr<Object_0893389C_session> session = word(game, kSession);
    return pair(session->fC0, session->fC4);
}

// 0x089338B0: the same pair, at +0xC8 and +0xCC.
GT_FUNCTION(0x089338B0u, func_089338B0, DoubleWord, (Game &game)) {
    constexpr u32 kSession = &g_session_object;
    const Ptr<Object_089338B0_session> session = word(game, kSession);
    return pair(session->fC8, session->fCC);
}

// load_many_color_fields(self): the two keys are self[0x48] and self[0x4C]; has_key_for_ids(SpecDB_instance(), keys) answers 0 -> 0 and nothing else. Otherwise
// load_record_by_key(SpecDB_instance(), keys, sp) builds a record at sp and func_089324EC(self, a, b, c) (a byte-returning conversion) maps byte triples of it to
// the colour bytes self[0x131] / [0x132] / [0x13A]-[0x147] (the result of each call is stored before the next one);
// plain copies: self[0x138] = sp[0x35], [0x139] = sp[0x38], [0x13C] = sp[0x46], [0x13D] = sp[0x47], halfwords self[0x164] = sp[0x12] and self[0x166] =
// sp[0x18]; with sp[0x7D] == 0 the halfword triples at sp[0..4] and sp[6..0xA] give self[0x134] and self[0x136]; with sp[0x7B] == 0 two more byte triples
// (sp[0x40..] and sp[0x43..]) give self[0x13A] / self[0x13B]. Returns 1.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots
// included): `if (usable == 0u) {`; `if (record_byte(0x7Du) == 0u) {`; `if (record_byte(0x7Bu) == 0u) {`
GT_FUNCTION(0x08933C5Cu, load_many_color_fields, Word, (Game &game, Ptr<Object_0892C9F0> self)) {
    GT_FRAME(0xC0u);
    const u32 first_key = word(game, self + 0x48u);
    const u32 second_key = word(game, self + 0x4Cu);
    const Ptr<Object_089364AC> configuration = SpecDB_instance(game);
    const u32 usable = has_key_for_ids(game, configuration, 0u, first_key, second_key);
    if (usable == 0u) {
        return 0u;
    }
    const Ptr<Object_089364AC> builder = SpecDB_instance(game);
    load_record_by_key(game, builder, 0u, first_key, second_key, frame.at(0u));
    const auto record_byte = [&](u32 offset) { return u8_at(game, frame.at(offset)); };
    const auto convert = [&](u32 one, u32 two, u32 three) { return func_089324EC(game, self, one, two, three); };
    const u32 copy_139 = record_byte(0x38u);
    const u32 copy_138 = record_byte(0x35u);
    put8(game, self + 0x139u, copy_139);
    put8(game, self + 0x138u, copy_138);
    u32 result = convert(record_byte(0x1Bu), record_byte(0x1Du), record_byte(0x1Cu));
    put8(game, self + 0x131u, result);
    result = convert(record_byte(0x1Eu), record_byte(0x20u), record_byte(0x1Fu));
    const u32 copy_13d = record_byte(0x47u);
    const u32 copy_13c = record_byte(0x46u);
    const u32 shared_54 = record_byte(0x54u);
    const u32 byte_57 = record_byte(0x57u);
    put8(game, self + 0x13Du, copy_13d);
    put8(game, self + 0x13Cu, copy_13c);
    put8(game, self + 0x132u, result);
    result = convert(1u, byte_57, shared_54);
    put8(game, self + 0x13Eu, result);
    result = convert(1u, record_byte(0x5Au), shared_54);
    put8(game, self + 0x13Fu, result);
    const u32 shared_5b = record_byte(0x5Bu);
    result = convert(1u, record_byte(0x5Eu), shared_5b);
    put8(game, self + 0x140u, result);
    result = convert(1u, record_byte(0x61u), shared_5b);
    const u32 half_12 = u16_at(game, frame.at(0x12u));
    const u32 shared_62 = record_byte(0x62u);
    put16(game, self + 0x164u, half_12);
    put8(game, self + 0x141u, result);
    result = convert(1u, record_byte(0x65u), shared_62);
    put8(game, self + 0x142u, result);
    result = convert(1u, record_byte(0x68u), shared_62);
    const u32 shared_69 = record_byte(0x69u);
    put8(game, self + 0x143u, result);
    result = convert(1u, record_byte(0x6Cu), shared_69);
    put8(game, self + 0x144u, result);
    result = convert(1u, record_byte(0x6Fu), shared_69);
    put8(game, self + 0x145u, result);
    result = convert(1u, record_byte(0x75u), record_byte(0x72u));
    put8(game, self + 0x146u, result);
    result = convert(1u, record_byte(0x79u), record_byte(0x76u));
    put8(game, self + 0x147u, result);
    const u32 half_18 = u16_at(game, frame.at(0x18u));
    put16(game, self + 0x166u, half_18);
    if (record_byte(0x7Du) == 0u) {
        result = convert(static_cast<u32>(static_cast<s32>(static_cast<s16>((u16_at(game, frame.at(0u)))))),
                         static_cast<u32>(static_cast<s32>(static_cast<s16>((u16_at(game, frame.at(4u)))))),
                         static_cast<u32>(static_cast<s32>(static_cast<s16>((u16_at(game, frame.at(2u)))))));
        const u32 first_colour = result;
        const u32 one = static_cast<u32>(static_cast<s32>(static_cast<s16>((u16_at(game, frame.at(6u))))));
        const u32 two = static_cast<u32>(static_cast<s32>(static_cast<s16>((u16_at(game, frame.at(0xAu))))));
        const u32 three = static_cast<u32>(static_cast<s32>(static_cast<s16>((u16_at(game, frame.at(8u))))));
        put16(game, self + 0x134u, first_colour);
        result = func_089324EC(game, self, one, two, three);
        put16(game, self + 0x136u, result);
    }
    if (record_byte(0x7Bu) == 0u) {
        result = convert(record_byte(0x40u), record_byte(0x42u), record_byte(0x41u));
        const u32 one = record_byte(0x43u);
        const u32 two = record_byte(0x45u);
        const u32 three = record_byte(0x44u);
        put8(game, self + 0x13Au, result);
        result = func_089324EC(game, self, one, two, three);
        put8(game, self + 0x13Bu, result);
    }
    return 1u;
}

} // namespace gt::game
