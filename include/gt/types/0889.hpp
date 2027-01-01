// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08890068_record, 0x20) {
    GT_STRUCT_BEGIN(Object_08890068_record, 0x20)
    GT_MEMBER(u32, entry_count, 0x10);
};

GT_STRUCT(Object_088902EC_found, 0x8) {
    GT_STRUCT_BEGIN(Object_088902EC_found, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08890330_items, 0x10) {
    GT_STRUCT_BEGIN(Object_08890330_items, 0x10)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08890330_record, 0x18) {
    GT_STRUCT_BEGIN(Object_08890330_record, 0x18)
    GT_MEMBER(u32, items, 0x14);
};

GT_STRUCT(Object_08890418_owner, 0xb8) {
    GT_STRUCT_BEGIN(Object_08890418_owner, 0xb8)
    GT_MEMBER(u32, fB4, 0xb4);
};

GT_STRUCT(Object_08890448_owner, 0xb0) {
    GT_STRUCT_BEGIN(Object_08890448_owner, 0xb0)
    GT_MEMBER(u32, fAC, 0xac);
};

GT_STRUCT(Object_08890478_object, 0xa4) {
    GT_STRUCT_BEGIN(Object_08890478_object, 0xa4)
    GT_MEMBER(u32, fA0, 0xa0);
};

GT_STRUCT(Object_088904A8_entry, 0x20) {
    GT_STRUCT_BEGIN(Object_088904A8_entry, 0x20)
    GT_MEMBER(u32, entry_count, 0x10);
};

GT_STRUCT(Object_08890554_record, 0x20) {
    GT_STRUCT_BEGIN(Object_08890554_record, 0x20)
    GT_MEMBER(u32, entry_count, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_0889095C_record, 0xe0) {
    GT_STRUCT_BEGIN(Object_0889095C_record, 0xe0)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, table, 0xdc);
};

GT_STRUCT(Object_088909BC_record, 0xe0) {
    GT_STRUCT_BEGIN(Object_088909BC_record, 0xe0)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, table, 0xdc);
};

GT_STRUCT(Object_088909BC_result, 0x20) {
    GT_STRUCT_BEGIN(Object_088909BC_result, 0x20)
    GT_MEMBER(u32, key, 0x0);
};

GT_STRUCT(Object_08890A1C_a2v, 0x20) {
    GT_STRUCT_BEGIN(Object_08890A1C_a2v, 0x20)
    GT_MEMBER(u32, offset, 0x14);
};

GT_STRUCT(Object_08890A1C_r, 0xe0) {
    GT_STRUCT_BEGIN(Object_08890A1C_r, 0xe0)
    GT_MEMBER(u32, first_marker, 0x4);
    GT_MEMBER(u32, table, 0xdc);
};

GT_STRUCT(Object_08890AC0_record, 0xf0) {
    GT_STRUCT_BEGIN(Object_08890AC0_record, 0xf0)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, table, 0xec);
};

GT_STRUCT(Object_08890B20_address, 0x4) {
    GT_STRUCT_BEGIN(Object_08890B20_address, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08890B44_record, 0xf8) {
    GT_STRUCT_BEGIN(Object_08890B44_record, 0xf8)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, table, 0xf4);
};

GT_STRUCT(Object_08890BC8_first, 0xc) {
    GT_STRUCT_BEGIN(Object_08890BC8_first, 0xc)
    GT_MEMBER(u32, extra, 0x8);
};

GT_STRUCT(Object_08890BC8_second, 0x8) {
    GT_STRUCT_BEGIN(Object_08890BC8_second, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08890C5C_answer, 0x8) {
    GT_STRUCT_BEGIN(Object_08890C5C_answer, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08890C5C_first, 0xc) {
    GT_STRUCT_BEGIN(Object_08890C5C_first, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08890CC8_entry, 0x14) {
    GT_STRUCT_BEGIN(Object_08890CC8_entry, 0x14)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, seventh_word, 0x10);
};

GT_STRUCT(Object_08890CC8_table, 0xec) {
    GT_STRUCT_BEGIN(Object_08890CC8_table, 0xec)
    GT_MEMBER(u32, entry_count, 0xe8);
};

GT_STRUCT(Object_08890D80_destination, 0xc0) {
    GT_STRUCT_BEGIN(Object_08890D80_destination, 0xc0)
    GT_MEMBER(u32, f7C, 0x7c);
    GT_MEMBER(u32[16], f80, 0x80);
};

GT_STRUCT(Object_08890D80_header, 0x10) {
    GT_STRUCT_BEGIN(Object_08890D80_header, 0x10)
    GT_MEMBER(u32, stored_destination, 0xc);
};

GT_STRUCT(Object_08890D80_record, 0xc0) {
    GT_STRUCT_BEGIN(Object_08890D80_record, 0xc0)
    GT_MEMBER(u32, f7C, 0x7c);
    GT_MEMBER(u32[16], f80, 0x80);
};

GT_STRUCT(Object_08890D80_structure, 0xe4) {
    GT_STRUCT_BEGIN(Object_08890D80_structure, 0xe4)
    GT_MEMBER(u32, stamp_high, 0x18);
    GT_MEMBER(u32, stamp_low, 0x1c);
    GT_MEMBER(u32, option_flag, 0x64);
    GT_MEMBER(u32, f6C, 0x6c);
    GT_MEMBER(u16[4], f70, 0x70);
    GT_MEMBER(u32[4], first_reversed, 0x78);
    GT_MEMBER(u32[4], second_reversed, 0x88);
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08890E8C_record, 0x80) {
    GT_STRUCT_BEGIN(Object_08890E8C_record, 0x80)
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(u32, f7C, 0x7c);
};

GT_STRUCT(Object_08890FA4_first, 0xc) {
    GT_STRUCT_BEGIN(Object_08890FA4_first, 0xc)
    GT_MEMBER(u32, extra, 0x8);
};

GT_STRUCT(Object_08890FA4_second, 0x8) {
    GT_STRUCT_BEGIN(Object_08890FA4_second, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08891014, 0x78) {
    GT_STRUCT_BEGIN(Object_08891014, 0x78)
    GT_MEMBER(Ptr<Object_08892468>, head, 0x0);
    GT_MEMBER(Ptr<Object_08865F04_2>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08865F04_2>, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(Ptr<Object_0889605C>, stream, 0x24);
    GT_MEMBER(Ptr<Object_0889605C>, second_stream, 0x28);
    GT_MEMBER(u32[3], buffers, 0x2c);
    GT_MEMBER(u32[3], sizes, 0x38);
    GT_MEMBER(u32[3], entries, 0x44);
    GT_MEMBER(u32[2], slot_values, 0x50);
    GT_MEMBER(u32, limit, 0x58);
    GT_MEMBER(u32[2], slot_limits, 0x5c);
    GT_MEMBER(u8, f68, 0x68);
    GT_MEMBER(u8, f69, 0x69);
    GT_MEMBER(u8, f6A, 0x6a);
    GT_MEMBER(u8, f6B, 0x6b);
    GT_MEMBER(u8, f6C, 0x6c);
    GT_MEMBER(u32, pending_index, 0x70);
    GT_MEMBER(u32, current_index, 0x74);
};

GT_STRUCT(Object_08891278, 0x18) {
    GT_STRUCT_BEGIN(Object_08891278, 0x18)
    GT_MEMBER(Ptr<Object_08865F04_2>, f4, 0x4);
    GT_MEMBER(Ptr<Object_08891080_2>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08865F04_2>, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(Ptr<Object_0888E77C_4>, f14, 0x14);
};

GT_STRUCT(Object_08891080, 0xa0) {
    GT_STRUCT_BEGIN(Object_08891080, 0xa0)
    GT_MEMBER(Object_08891278, f14, 0x14);
    GT_MEMBER(Ptr<Object_08865F04_2>, f8C, 0x8c);
    GT_MEMBER(Ptr<Object_08891080_2>, f90, 0x90);
    GT_MEMBER(Ptr<Object_08865F04_2>, f94, 0x94);
    GT_MEMBER(u32, f98, 0x98);
    GT_MEMBER(Ptr<Object_0888E77C_4>, f9C, 0x9c);
};

GT_STRUCT(Object_08891080_2, 0x64) {
    GT_STRUCT_BEGIN(Object_08891080_2, 0x64)
    GT_MEMBER(Ptr<Object_0887B1F4_table_v2>, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_088A1324_array>, entries, 0x8);
    GT_MEMBER(Ptr<u8>, slot_flags, 0xc);
    GT_MEMBER(Ptr<s16>, slot_map, 0x10);
    GT_MEMBER(u32, slot_count, 0x14);
    GT_MEMBER(u8, is_initialized, 0x18);
    GT_MEMBER(u32, used_count, 0x1c);
    GT_MEMBER(Ptr<u32>, word_array, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(Ptr<Object_0889D8A0>, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, hook, 0x34);
    GT_MEMBER(u32, hook_context, 0x38);
    GT_MEMBER(Ptr<Object_088A11F8>, record_map, 0x3c);
    GT_MEMBER(u8, has_built, 0x40);
    GT_MEMBER(Ptr<Object_088AF0B0>, source_object, 0x44);
    GT_MEMBER(u32, f48, 0x48);
    GT_MEMBER(Ptr<Object_088A6068_1>, records, 0x4c);
    GT_MEMBER(Ptr<Object_088AF0F8>, observer, 0x50);
    GT_MEMBER(Ptr<World>, world, 0x54);
    GT_MEMBER(Object_088A34BC_member_slot, member_slot, 0x58);
    GT_MEMBER(Ptr<Object_088A3710_1>, slot_entries, 0x60);
};

GT_STRUCT(Object_08891098, 0x4) {
    GT_STRUCT_BEGIN(Object_08891098, 0x4)
    GT_MEMBER(u32, replay_header, 0x0);
};

GT_STRUCT(Object_088910C0, 0x94) {
    GT_STRUCT_BEGIN(Object_088910C0, 0x94)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
    GT_MEMBER(Object_0888F53C, replay_buffer, 0x8);
    GT_MEMBER(u8, f11, 0x11);
    GT_MEMBER(Ptr<Object_088A13F4>, target, 0x90);
};

GT_STRUCT(Object_088910E4, 0xa4) {
    GT_STRUCT_BEGIN(Object_088910E4, 0xa4)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_0888F53C, replay_buffer, 0x8);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(Object_08891014, replay_stream, 0x14);
    GT_MEMBER(Ptr<Object_08865F04_2>, f8C, 0x8c);
    GT_MEMBER(u32, f90, 0x90);
    GT_MEMBER(Ptr<Object_08865F04_2>, f94, 0x94);
    GT_MEMBER(u32, f98, 0x98);
    GT_MEMBER(u32, f9C, 0x9c);
    GT_MEMBER(u8, is_recording, 0xa0);
};

GT_STRUCT(Object_0889111C, 0x10) {
    GT_STRUCT_BEGIN(Object_0889111C, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_0888F53C, record_table_data, 0x8);
};

GT_STRUCT(Object_08891140, 0xb0) {
    GT_STRUCT_BEGIN(Object_08891140, 0xb0)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_0888F53C, f8, 0x8);
    GT_MEMBER(u32, pending_first, 0xa4);
    GT_MEMBER(u32, pending_second, 0xa8);
    GT_MEMBER(u8, pending_flag, 0xac);
};

GT_STRUCT(Object_08891184, 0x10) {
    GT_STRUCT_BEGIN(Object_08891184, 0x10)
    GT_MEMBER(Object_0888F53C, file_pointers, 0x8);
};

GT_STRUCT(Object_08891194, 0x78) {
    GT_STRUCT_BEGIN(Object_08891194, 0x78)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32[3], f2C, 0x2c);
    GT_MEMBER(u32[3], f38, 0x38);
    GT_MEMBER(u32[3], f44, 0x44);
    GT_MEMBER(u32[3], f50, 0x50);
    GT_MEMBER(u32[3], f5C, 0x5c);
    GT_MEMBER(u8[3], f68, 0x68);
    GT_MEMBER(u8, f6B, 0x6b);
    GT_MEMBER(u8, f6C, 0x6c);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(u32, f74, 0x74);
};

GT_STRUCT(Object_088912D4, 0x78) {
    GT_STRUCT_BEGIN(Object_088912D4, 0x78)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32[3], f2C, 0x2c);
    GT_MEMBER(u32[3], f38, 0x38);
    GT_MEMBER(u32[3], f44, 0x44);
    GT_MEMBER(u32[3], f50, 0x50);
    GT_MEMBER(u32[3], f5C, 0x5c);
    GT_MEMBER(u8[3], f68, 0x68);
    GT_MEMBER(u8, f6B, 0x6b);
    GT_MEMBER(u8, f6C, 0x6c);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(u32, f74, 0x74);
};

GT_STRUCT(Object_088913B8, 0x50) {
    GT_STRUCT_BEGIN(Object_088913B8, 0x50)
    GT_MEMBER(u32[3], owned_objects, 0x44);
};

GT_STRUCT(Object_088914A0, 0x78) {
    GT_STRUCT_BEGIN(Object_088914A0, 0x78)
    GT_MEMBER(u32[12], f44, 0x44);
    GT_MEMBER(u32, f74, 0x74);
};

GT_STRUCT(Object_088914B4, 0x4) {
    GT_STRUCT_BEGIN(Object_088914B4, 0x4)
    GT_MEMBER(Ptr<Object_08891080>, member, 0x0);
};

GT_STRUCT(Object_08891574, 0x4) {
    GT_STRUCT_BEGIN(Object_08891574, 0x4)
    GT_MEMBER(Ptr<Object_08891574_object>, ghost_object, 0x0);
};

GT_STRUCT(Object_08891574_object, 0x90) {
    GT_STRUCT_BEGIN(Object_08891574_object, 0x90)
    GT_MEMBER(Object_08891014, f14, 0x14);
    GT_MEMBER(Ptr<Object_088DA7E8>, f8C, 0x8c);
};

GT_STRUCT(Object_088915C8, 0x4) {
    GT_STRUCT_BEGIN(Object_088915C8, 0x4)
    GT_MEMBER(Ptr<Object_088915C8_0>, f0, 0x0);
};

GT_STRUCT(Object_088915C8_0, 0x0) {
    GT_STRUCT_BEGIN(Object_088915C8_0, 0x0)
};

GT_STRUCT(Object_088915F8, 0x4) {
    GT_STRUCT_BEGIN(Object_088915F8, 0x4)
    GT_MEMBER(Ptr<Object_08891184>, f0, 0x0);
};

GT_STRUCT(Object_08891608, 0x4) {
    GT_STRUCT_BEGIN(Object_08891608, 0x4)
    GT_MEMBER(Ptr<Object_08891098>, replay_header, 0x0);
};

GT_STRUCT(Object_08891650, 0xb0) {
    GT_STRUCT_BEGIN(Object_08891650, 0xb0)
    GT_MEMBER(Ptr<Object_0880D054_2>, buffer, 0x0);
    GT_MEMBER(u32, size, 0x4);
    GT_MEMBER(Object_0888F53C, replay_buffer, 0x8);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8, f11, 0x11);
    GT_MEMBER(Object_08891014, owned_objects, 0x14);
    GT_MEMBER(u32, f8C, 0x8c);
    GT_MEMBER(u32, f94, 0x94);
    GT_MEMBER(u32, f98, 0x98);
    GT_MEMBER(u32, f9C, 0x9c);
    GT_MEMBER(Ptr<Object_0880D054_2>, pending_buffer, 0xa4);
    GT_MEMBER(u32, queued, 0xa8);
    GT_MEMBER(u8, fAD, 0xad);
};

GT_STRUCT(Object_088917B4, 0xb0) {
    GT_STRUCT_BEGIN(Object_088917B4, 0xb0)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_0888F53C, f8, 0x8);
    GT_MEMBER(u32, pending_first, 0xa4);
    GT_MEMBER(u32, pending_second, 0xa8);
    GT_MEMBER(u8, pending_flag, 0xac);
};

GT_STRUCT(Object_08891854_record, 0x80) {
    GT_STRUCT_BEGIN(Object_08891854_record, 0x80)
    GT_MEMBER(u32, flags, 0x7c);
};

GT_STRUCT(Object_08891854_stream, 0x10) {
    GT_STRUCT_BEGIN(Object_08891854_stream, 0x10)
    GT_MEMBER(u32, record, 0xc);
};

GT_STRUCT(Object_08891BF0, 0x4) {
    GT_STRUCT_BEGIN(Object_08891BF0, 0x4)
    GT_MEMBER(Ptr<Object_08891650>, split_buffer_mode, 0x0);
};

GT_STRUCT(Object_08891C5C_info, 0x19a) {
    GT_STRUCT_BEGIN(Object_08891C5C_info, 0x19a)
    GT_MEMBER(u8, f199, 0x199);
};

GT_STRUCT(Object_08891D60_link, 0x19a) {
    GT_STRUCT_BEGIN(Object_08891D60_link, 0x19a)
    GT_MEMBER(u8, f199, 0x199);
};

GT_STRUCT(Object_088920A0_object, 0x10) {
    GT_STRUCT_BEGIN(Object_088920A0_object, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08892114_answer, 0x10) {
    GT_STRUCT_BEGIN(Object_08892114_answer, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08892140_entry, 0x20) {
    GT_STRUCT_BEGIN(Object_08892140_entry, 0x20)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08892140_table, 0xe0) {
    GT_STRUCT_BEGIN(Object_08892140_table, 0xe0)
    GT_MEMBER(u32, entry_count, 0xd8);
    GT_MEMBER(u32, entry_offset, 0xdc);
};

GT_STRUCT(Object_088921E0_1, 0xe0) {
    GT_STRUCT_BEGIN(Object_088921E0_1, 0xe0)
    GT_MEMBER(u32, entry_count, 0xd8);
    GT_MEMBER(u32, entry_offset, 0xdc);
};

GT_STRUCT(Object_088921E0_entry, 0x18) {
    GT_STRUCT_BEGIN(Object_088921E0_entry, 0x18)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, item_count, 0x10);
    GT_MEMBER(u32, items, 0x14);
};

GT_STRUCT(Object_088921E0_header, 0xe8) {
    GT_STRUCT_BEGIN(Object_088921E0_header, 0xe8)
    GT_MEMBER(u32, f68, 0x68);
    GT_MEMBER(u32, fE4, 0xe4);
};

GT_STRUCT(Object_088921E0_items, 0x10) {
    GT_STRUCT_BEGIN(Object_088921E0_items, 0x10)
    GT_MEMBER(u32, item_word, 0x0);
};

GT_STRUCT(Object_088921E0_object, 0x90) {
    GT_STRUCT_BEGIN(Object_088921E0_object, 0x90)
    GT_MEMBER(Ptr<Object_08865F04_2>, slot_record_buffer, 0x8c);
};

GT_STRUCT(Object_088921E0_record, 0x10) {
    GT_STRUCT_BEGIN(Object_088921E0_record, 0x10)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0889245C, 0x4) {
    GT_STRUCT_BEGIN(Object_0889245C, 0x4)
    GT_MEMBER(u32, entry_object, 0x0);
};

GT_STRUCT(Object_08892468, 0x4) {
    GT_STRUCT_BEGIN(Object_08892468, 0x4)
    GT_MEMBER(u32, entry_object, 0x0);
};

GT_STRUCT(Object_088928FC_entry, 0x20) {
    GT_STRUCT_BEGIN(Object_088928FC_entry, 0x20)
    GT_MEMBER(u32, context, 0x0);
};

GT_STRUCT(Object_08892990, 0x8) {
    GT_STRUCT_BEGIN(Object_08892990, 0x8)
    GT_MEMBER(Ptr<Object_08892990_result>, f0, 0x0);
    GT_MEMBER(u32, holder, 0x4);
};

GT_STRUCT(Object_08892990_result, 0xb0) {
    GT_STRUCT_BEGIN(Object_08892990_result, 0xb0)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_0888F3CC, f8, 0x8);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8, f11, 0x11);
    GT_MEMBER(Object_08891194, f14, 0x14);
    GT_MEMBER(u8, fA0, 0xa0);
    GT_MEMBER(u32, fA4, 0xa4);
    GT_MEMBER(u32, fA8, 0xa8);
    GT_MEMBER(u8, fAC, 0xac);
    GT_MEMBER(u8, fAD, 0xad);
};

GT_STRUCT(Object_08892A7C_object, 0xb0) {
    GT_STRUCT_BEGIN(Object_08892A7C_object, 0xb0)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_0888F3CC, f8, 0x8);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8, f11, 0x11);
    GT_MEMBER(Object_08891194, entry_record, 0x14);
    GT_MEMBER(u8, fA0, 0xa0);
    GT_MEMBER(u32, fA4, 0xa4);
    GT_MEMBER(u32, fA8, 0xa8);
    GT_MEMBER(u8, fAC, 0xac);
    GT_MEMBER(u8, fAD, 0xad);
};

GT_STRUCT(Object_08892B68, 0x22b0) {
    GT_STRUCT_BEGIN(Object_08892B68, 0x22b0)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u32, f22A8, 0x22a8);
    GT_MEMBER(u32, f22AC, 0x22ac);
};

GT_STRUCT(Object_08892BA4, 0x26d0) {
    GT_STRUCT_BEGIN(Object_08892BA4, 0x26d0)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u32, f22A8, 0x22a8);
    GT_MEMBER(u32, f22AC, 0x22ac);
};

GT_STRUCT(Object_08892BE0_518, 0x8) {
    GT_STRUCT_BEGIN(Object_08892BE0_518, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08892BE0_538, 0x8) {
    GT_STRUCT_BEGIN(Object_08892BE0_538, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08892BE0_578, 0x4) {
    GT_STRUCT_BEGIN(Object_08892BE0_578, 0x4)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_08892BE0_588, 0x80) {
    GT_STRUCT_BEGIN(Object_08892BE0_588, 0x80)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_08892BE0_2288, 0x8) {
    GT_STRUCT_BEGIN(Object_08892BE0_2288, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08892BE0, 0x26cc) {
    GT_STRUCT_BEGIN(Object_08892BE0, 0x26cc)
    GT_MEMBER(u8[4], f0, 0x0);
    GT_MEMBER(u16, entry_count, 0x4);
    GT_MEMBER(u16, f6, 0x6);
    GT_MEMBER(u16, fA, 0xa);
    GT_MEMBER(u8, race_type, 0xc);
    GT_MEMBER(u8, start_type, 0xd);
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(u8, online_on, 0xf);
    GT_MEMBER(u8, enabled, 0x10);
    GT_MEMBER(u8, is_type_two, 0x11);
    GT_MEMBER(u8, lucky_slot_id, 0x12);
    GT_MEMBER(u32, flags, 0x14);
    GT_MEMBER(u32[4], f18, 0x18);
    GT_MEMBER(u32[4], f28, 0x28);
    GT_MEMBER(u32[4], markers, 0x38);
    GT_MEMBER(u32[4], f48, 0x48);
    GT_MEMBER(u32, f58, 0x58);
    GT_MEMBER(u16, f368, 0x368);
    GT_MEMBER(u16[4], f4E8, 0x4e8);
    GT_MEMBER(u16[4], f4F0, 0x4f0);
    GT_MEMBER(u16[4], f4F8, 0x4f8);
    GT_MEMBER(u16[4], f500, 0x500);
    GT_MEMBER(u16[4], f508, 0x508);
    GT_MEMBER(u16[4], f510, 0x510);
    GT_MEMBER(Object_08892BE0_518[4], f518, 0x518);
    GT_MEMBER(Object_08892BE0_538[4], f538, 0x538);
    GT_MEMBER(u16[4], f558, 0x558);
    GT_MEMBER(u16[4], f560, 0x560);
    GT_MEMBER(u32[4], f568, 0x568);
    GT_MEMBER(Object_08892BE0_578[4], short_names, 0x578);
    GT_MEMBER(Object_08892BE0_588[58], names, 0x588);
    GT_MEMBER(Object_08892BE0_2288[4], f2288, 0x2288);
    GT_MEMBER(u32, pair_low, 0x22a8);
    GT_MEMBER(u32, pair_high, 0x22ac);
    GT_MEMBER(u8, measured, 0x22b0);
    GT_MEMBER(u32, f263C, 0x263c);
    GT_MEMBER(u8, f26A4, 0x26a4);
    GT_MEMBER(float, f26C4, 0x26c4);
    GT_MEMBER(u8, is_valid, 0x26c8);
};

GT_STRUCT(Object_08892C28_names_8, 0x40) {
    GT_STRUCT_BEGIN(Object_08892C28_names_8, 0x40)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08892C28_names_108, 0x40) {
    GT_STRUCT_BEGIN(Object_08892C28_names_108, 0x40)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08892C28_names_208, 0x40) {
    GT_STRUCT_BEGIN(Object_08892C28_names_208, 0x40)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08892C28_names, 0x248) {
    GT_STRUCT_BEGIN(Object_08892C28_names, 0x248)
    GT_MEMBER(Object_08892C28_names_8[4], f8, 0x8);
    GT_MEMBER(Object_08892C28_names_108[4], f108, 0x108);
    GT_MEMBER(Object_08892C28_names_208[1], f208, 0x208);
};

GT_STRUCT(Object_08892C28, 0x78c) {
    GT_STRUCT_BEGIN(Object_08892C28, 0x78c)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(s16, f4, 0x4);
    GT_MEMBER(s16, f6, 0x6);
    GT_MEMBER(u32[4], f18, 0x18);
    GT_MEMBER(u32[4], f28, 0x28);
    GT_MEMBER(u32[4], f38, 0x38);
    GT_MEMBER(u32[2], f48, 0x48);
    GT_MEMBER(Object_08892C28_names, f50, 0x50);
    GT_MEMBER(s16, f558, 0x558);
    GT_MEMBER(s16[3], f55A, 0x55a);
    GT_MEMBER(s16, f560, 0x560);
    GT_MEMBER(s16[275], f562, 0x562);
    GT_MEMBER(u8[1], f788, 0x788);
};

GT_STRUCT(Object_08892F74, 0x2678) {
    GT_STRUCT_BEGIN(Object_08892F74, 0x2678)
    GT_MEMBER(float[12], slot_voice_weights, 0x22c4);
    GT_MEMBER(u32[212], slot_payloads, 0x22f4);
    GT_MEMBER(float[6], f2644, 0x2644);
    GT_MEMBER(float[6], f265C, 0x265c);
    GT_MEMBER(float[1], f2674, 0x2674);
};

GT_STRUCT(Object_08893054, 0x8464) {
    GT_STRUCT_BEGIN(Object_08893054, 0x8464)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(Object_08ACD7F4_1, mutex, 0x4);
    GT_MEMBER(Object_08892BA4[3], fFD8, 0xfd8);
    GT_MEMBER(u8, f8448, 0x8448);
    GT_MEMBER(u32, f8460, 0x8460);
};

GT_STRUCT(Object_08893160_41C, 0x3e8) {
    GT_STRUCT_BEGIN(Object_08893160_41C, 0x3e8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08893160, 0xfe1c) {
    GT_STRUCT_BEGIN(Object_08893160, 0xfe1c)
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(Object_08893160_41C[64], f41C, 0x41c);
};

GT_STRUCT(Object_088931A0, 0x845c) {
    GT_STRUCT_BEGIN(Object_088931A0, 0x845c)
    GT_MEMBER(u32, f8450, 0x8450);
    GT_MEMBER(u32, f8454, 0x8454);
    GT_MEMBER(u32, f8458, 0x8458);
};

GT_STRUCT(Object_08893230, 0x0) {
    GT_STRUCT_BEGIN(Object_08893230, 0x0)
};

GT_STRUCT(Object_08893244, 0x38) {
    GT_STRUCT_BEGIN(Object_08893244, 0x38)
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_08893250, 0x4) {
    GT_STRUCT_BEGIN(Object_08893250, 0x4)
    GT_MEMBER(u8, f3, 0x3);
};

GT_STRUCT(Object_08893258, 0x4) {
    GT_STRUCT_BEGIN(Object_08893258, 0x4)
    GT_MEMBER(u8, f3, 0x3);
};

GT_STRUCT(Object_08893280_41C, 0x8) {
    GT_STRUCT_BEGIN(Object_08893280_41C, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08893280, 0x424) {
    GT_STRUCT_BEGIN(Object_08893280, 0x424)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08893280_41C[1], f41C, 0x41c);
};

GT_STRUCT(Object_088932A0_at_count, 0x4) {
    GT_STRUCT_BEGIN(Object_088932A0_at_count, 0x4)
    GT_MEMBER(u32, count, 0x0);
};

GT_STRUCT(Object_088932A0, 0x8464) {
    GT_STRUCT_BEGIN(Object_088932A0, 0x8464)
    GT_MEMBER(s8, first_index, 0x1);
    GT_MEMBER(s8, second_index, 0x2);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, callback, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u8, active_flag, 0x8448);
    GT_MEMBER(float, left_time, 0x844c);
    GT_MEMBER(float, elapsed_time, 0x8450);
    GT_MEMBER(float, time_value, 0x8454);
    GT_MEMBER(float, start_time, 0x8458);
    GT_MEMBER(float, end_time, 0x845c);
    GT_MEMBER(Object_088932A0_at_count, count, 0x8460);
};

GT_STRUCT(Object_0889349C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0889349C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088934C4, 0x2c) {
    GT_STRUCT_BEGIN(Object_088934C4, 0x2c)
    GT_MEMBER(s8, first_index, 0x0);
    GT_MEMBER(s8, second_index, 0x2);
    GT_MEMBER(s8, plane_count, 0x3);
    GT_MEMBER(Object_08B34584, mutex, 0x4);
};

GT_STRUCT(Object_08893638, 0x4) {
    GT_STRUCT_BEGIN(Object_08893638, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0889365C, 0x1c40) {
    GT_STRUCT_BEGIN(Object_0889365C, 0x1c40)
    GT_MEMBER(Ptr<Object_088931A0>, row_records, 0x0);
    GT_MEMBER(Object_0888A9B8, f8, 0x8);
};

GT_STRUCT(Object_0889366C, 0x4) {
    GT_STRUCT_BEGIN(Object_0889366C, 0x4)
    GT_MEMBER(Ptr<Object_08893244>, f0, 0x0);
};

GT_STRUCT(Object_08893674, 0x4) {
    GT_STRUCT_BEGIN(Object_08893674, 0x4)
    GT_MEMBER(Ptr<Object_08893250>, f0, 0x0);
};

GT_STRUCT(Object_0889367C, 0x4) {
    GT_STRUCT_BEGIN(Object_0889367C, 0x4)
    GT_MEMBER(Ptr<Object_08893258>, f0, 0x0);
};

GT_STRUCT(Object_08893684, 0x4) {
    GT_STRUCT_BEGIN(Object_08893684, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088936A4, 0x4) {
    GT_STRUCT_BEGIN(Object_088936A4, 0x4)
    GT_MEMBER(Ptr<Object_088932A0>, f0, 0x0);
};

GT_STRUCT(Object_088936D4, 0x4) {
    GT_STRUCT_BEGIN(Object_088936D4, 0x4)
    GT_MEMBER(Ptr<Object_088934C4>, buffers, 0x0);
};

GT_STRUCT(Object_088936E4, 0x4) {
    GT_STRUCT_BEGIN(Object_088936E4, 0x4)
    GT_MEMBER(Ptr<Object_088936E4_0>, f0, 0x0);
};

GT_STRUCT(Object_088936E4_0, 0x0) {
    GT_STRUCT_BEGIN(Object_088936E4_0, 0x0)
};

GT_STRUCT(Object_088936F8, 0x4) {
    GT_STRUCT_BEGIN(Object_088936F8, 0x4)
    GT_MEMBER(Ptr<s8>, display_record_block, 0x0);
};

GT_STRUCT(Object_08893730, 0x4) {
    GT_STRUCT_BEGIN(Object_08893730, 0x4)
    GT_MEMBER(Ptr<Object_08893730_base>, widget_record_base, 0x0);
};

GT_STRUCT(Object_08893730_base, 0x2) {
    GT_STRUCT_BEGIN(Object_08893730_base, 0x2)
    GT_MEMBER(s8, row, 0x1);
};

GT_STRUCT(Object_08893730_result, 0x13b) {
    GT_STRUCT_BEGIN(Object_08893730_result, 0x13b)
    GT_MEMBER(u8, f13A, 0x13a);
};

GT_STRUCT(Object_08893884, 0x8464) {
    GT_STRUCT_BEGIN(Object_08893884, 0x8464)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(Object_08ACD7F4_1, light_mutex, 0x4);
    GT_MEMBER(Object_08892BA4[3], fFD8, 0xfd8);
    GT_MEMBER(u8, f8448, 0x8448);
    GT_MEMBER(u32, f8460, 0x8460);
};

GT_STRUCT(Object_08893990, 0x8) {
    GT_STRUCT_BEGIN(Object_08893990, 0x8)
    GT_MEMBER(Ptr<Object_08893054>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08893990_slot>, f4, 0x4);
};

GT_STRUCT(Object_08893990_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08893990_slot, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08893AC8, 0x14c) {
    GT_STRUCT_BEGIN(Object_08893AC8, 0x14c)
    GT_MEMBER(u8[2], f0, 0x0);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u16, fC, 0xc);
    GT_MEMBER(u16, fE, 0xe);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u16, f14, 0x14);
    GT_MEMBER(u32, f120, 0x120);
    GT_MEMBER(u8, f124, 0x124);
    GT_MEMBER(u8, f138, 0x138);
    GT_MEMBER(u8, f139, 0x139);
};

GT_STRUCT(Object_08893BAC, 0x4) {
    GT_STRUCT_BEGIN(Object_08893BAC, 0x4)
    GT_MEMBER(Ptr<Object_08893BAC_result>, f0, 0x0);
};

GT_STRUCT(Object_08893BAC_result, 0xc) {
    GT_STRUCT_BEGIN(Object_08893BAC_result, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<u8>, buffer, 0x8);
};

GT_STRUCT(Object_08893C40_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08893C40_1, 0x4)
    GT_MEMBER(Ptr<Object_08893C40_from>, f0, 0x0);
};

GT_STRUCT(Object_08893C40_from, 0xc) {
    GT_STRUCT_BEGIN(Object_08893C40_from, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<u8>, f8, 0x8);
};

GT_STRUCT(Object_08893C40_target, 0xc) {
    GT_STRUCT_BEGIN(Object_08893C40_target, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, count, 0x4);
    GT_MEMBER(Ptr<Object_0880D054_2>, f8, 0x8);
};

GT_STRUCT(Object_08893C78, 0x4) {
    GT_STRUCT_BEGIN(Object_08893C78, 0x4)
    GT_MEMBER(Ptr<Object_08893C78_result>, f0, 0x0);
};

GT_STRUCT(Object_08893C78_result, 0xc) {
    GT_STRUCT_BEGIN(Object_08893C78_result, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, payload, 0x8);
};

GT_STRUCT(Object_08893CC0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08893CC0_object, 0x4)
    GT_MEMBER(Ptr<u32>, method_table, 0x0);
};

GT_STRUCT(Object_08893D08, 0x4) {
    GT_STRUCT_BEGIN(Object_08893D08, 0x4)
    GT_MEMBER(Ptr<Object_08893D08_0>, f0, 0x0);
};

GT_STRUCT(Object_08893D08_0, 0x8) {
    GT_STRUCT_BEGIN(Object_08893D08_0, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08893D20, 0x4) {
    GT_STRUCT_BEGIN(Object_08893D20, 0x4)
    GT_MEMBER(Ptr<Object_08893D20_0>, f0, 0x0);
};

GT_STRUCT(Object_08893D20_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08893D20_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08893D2C, 0x4) {
    GT_STRUCT_BEGIN(Object_08893D2C, 0x4)
    GT_MEMBER(Ptr<Object_08893D2C_0>, f0, 0x0);
};

GT_STRUCT(Object_08893D2C_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08893D2C_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08893D38, 0x4) {
    GT_STRUCT_BEGIN(Object_08893D38, 0x4)
    GT_MEMBER(Ptr<Object_08893D38_inner>, f0, 0x0);
};

GT_STRUCT(Object_08893D38_inner, 0xc) {
    GT_STRUCT_BEGIN(Object_08893D38_inner, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08893D4C, 0x4) {
    GT_STRUCT_BEGIN(Object_08893D4C, 0x4)
    GT_MEMBER(Ptr<Object_08893D4C_owner>, owner, 0x0);
};

GT_STRUCT(Object_08893D4C_entry, 0x20) {
    GT_STRUCT_BEGIN(Object_08893D4C_entry, 0x20)
    GT_MEMBER(u32[7], f0, 0x0);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08893D4C_owner, 0xc) {
    GT_STRUCT_BEGIN(Object_08893D4C_owner, 0xc)
    GT_MEMBER(u32, count, 0x4);
    GT_MEMBER(Ptr<Object_08893D4C_entry>, f8, 0x8);
};

GT_STRUCT(Object_08893DBC, 0x4) {
    GT_STRUCT_BEGIN(Object_08893DBC, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08893DD0, 0x4) {
    GT_STRUCT_BEGIN(Object_08893DD0, 0x4)
    GT_MEMBER(Ptr<Object_08893DD0_container>, container, 0x0);
};

GT_STRUCT(Object_08893DD0_result, 0x20) {
    GT_STRUCT_BEGIN(Object_08893DD0_result, 0x20)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_08893DD0_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08893DD0_1, 0x24)
    GT_MEMBER(u32, count, 0x0);
    GT_MEMBER(Object_08893DD0_result, rows, 0x4);
};

GT_STRUCT(Object_08893DD0_container, 0xc) {
    GT_STRUCT_BEGIN(Object_08893DD0_container, 0xc)
    GT_MEMBER(u32, count, 0x4);
    GT_MEMBER(Ptr<u8>, f8, 0x8);
};

GT_STRUCT(Object_08893E30_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08893E30_1, 0x8)
    GT_MEMBER(u32, count, 0x0);
    GT_MEMBER(u8, elements, 0x4);
};

GT_STRUCT(Object_08893E30_record, 0xc) {
    GT_STRUCT_BEGIN(Object_08893E30_record, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, count, 0x4);
    GT_MEMBER(Ptr<Object_0880D054_2>, f8, 0x8);
};

GT_STRUCT(Object_08893E90, 0x8) {
    GT_STRUCT_BEGIN(Object_08893E90, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08893E90_object>, f4, 0x4);
};

GT_STRUCT(Object_08893E90_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08893E90_object, 0x4)
    GT_MEMBER(Ptr<Object_08893E90_table>, f0, 0x0);
};

GT_STRUCT(Object_08893E90_table, 0x4) {
    GT_STRUCT_BEGIN(Object_08893E90_table, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08893ED8, 0x8) {
    GT_STRUCT_BEGIN(Object_08893ED8, 0x8)
    GT_MEMBER(Ptr<Object_08893ED8_block>, f0, 0x0);
    GT_MEMBER(Ptr<u32>, f4, 0x4);
};

GT_STRUCT(Object_08893ED8_block, 0xc) {
    GT_STRUCT_BEGIN(Object_08893ED8_block, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08894028_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08894028_object, 0x4)
    GT_MEMBER(Ptr<u32>, method_table, 0x0);
};

GT_STRUCT(Object_0889406C, 0x4) {
    GT_STRUCT_BEGIN(Object_0889406C, 0x4)
    GT_MEMBER(Ptr<Object_0889406C_result>, f0, 0x0);
};

GT_STRUCT(Object_0889406C_result, 0x24) {
    GT_STRUCT_BEGIN(Object_0889406C_result, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08894098_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08894098_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088940E4, 0x4) {
    GT_STRUCT_BEGIN(Object_088940E4, 0x4)
    GT_MEMBER(Ptr<Object_088940E4_result>, f0, 0x0);
};

GT_STRUCT(Object_088940E4_result, 0x4) {
    GT_STRUCT_BEGIN(Object_088940E4_result, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088940EC_result, 0x24) {
    GT_STRUCT_BEGIN(Object_088940EC_result, 0x24)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08894100, 0x4) {
    GT_STRUCT_BEGIN(Object_08894100, 0x4)
    GT_MEMBER(Ptr<Object_08894100_0>, f0, 0x0);
};

GT_STRUCT(Object_08894100_result, 0x10) {
    GT_STRUCT_BEGIN(Object_08894100_result, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32[3], f4, 0x4);
};

GT_STRUCT(Object_08894100_0, 0x14) {
    GT_STRUCT_BEGIN(Object_08894100_0, 0x14)
    GT_MEMBER(Object_08894100_result, f4, 0x4);
};

GT_STRUCT(Object_0889410C, 0x4) {
    GT_STRUCT_BEGIN(Object_0889410C, 0x4)
    GT_MEMBER(Ptr<Object_0889410C_0>, f0, 0x0);
};

GT_STRUCT(Object_0889410C_0, 0x0) {
    GT_STRUCT_BEGIN(Object_0889410C_0, 0x0)
};

GT_STRUCT(Object_08894118, 0x4) {
    GT_STRUCT_BEGIN(Object_08894118, 0x4)
    GT_MEMBER(Ptr<Object_08894118_result>, f0, 0x0);
};

GT_STRUCT(Object_08894118_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08894118_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08894118_result, 0x14) {
    GT_STRUCT_BEGIN(Object_08894118_result, 0x14)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08894140, 0x4) {
    GT_STRUCT_BEGIN(Object_08894140, 0x4)
    GT_MEMBER(Ptr<Object_08894140_0>, f0, 0x0);
};

GT_STRUCT(Object_08894140_result, 0x8) {
    GT_STRUCT_BEGIN(Object_08894140_result, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08894140_0, 0x1c) {
    GT_STRUCT_BEGIN(Object_08894140_0, 0x1c)
    GT_MEMBER(Object_08894140_result, f14, 0x14);
};

GT_STRUCT(Object_0889414C, 0x4) {
    GT_STRUCT_BEGIN(Object_0889414C, 0x4)
    GT_MEMBER(Ptr<Object_0889414C_0>, f0, 0x0);
};

GT_STRUCT(Object_0889414C_0, 0x0) {
    GT_STRUCT_BEGIN(Object_0889414C_0, 0x0)
};

GT_STRUCT(Object_08894158, 0x4) {
    GT_STRUCT_BEGIN(Object_08894158, 0x4)
    GT_MEMBER(Ptr<Object_08894158_target>, f0, 0x0);
};

GT_STRUCT(Object_08894158_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08894158_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08894158_target, 0x1c) {
    GT_STRUCT_BEGIN(Object_08894158_target, 0x1c)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08894170, 0x4) {
    GT_STRUCT_BEGIN(Object_08894170, 0x4)
    GT_MEMBER(Ptr<Object_08894170_0>, f0, 0x0);
};

GT_STRUCT(Object_08894170_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08894170_result, 0x4)
    GT_MEMBER(u32[1], f0, 0x0);
};

GT_STRUCT(Object_08894170_0, 0x20) {
    GT_STRUCT_BEGIN(Object_08894170_0, 0x20)
    GT_MEMBER(Object_08894170_result, f1C, 0x1c);
};

GT_STRUCT(Object_0889417C, 0x4) {
    GT_STRUCT_BEGIN(Object_0889417C, 0x4)
    GT_MEMBER(Ptr<Object_0889417C_0>, f0, 0x0);
};

GT_STRUCT(Object_0889417C_0, 0x0) {
    GT_STRUCT_BEGIN(Object_0889417C_0, 0x0)
};

GT_STRUCT(Object_08894188, 0x4) {
    GT_STRUCT_BEGIN(Object_08894188, 0x4)
    GT_MEMBER(Ptr<Object_08894188_target>, f0, 0x0);
};

GT_STRUCT(Object_08894188_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08894188_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08894188_target, 0x24) {
    GT_STRUCT_BEGIN(Object_08894188_target, 0x24)
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_088941A0, 0x4) {
    GT_STRUCT_BEGIN(Object_088941A0, 0x4)
    GT_MEMBER(Ptr<Object_088941A0_from>, source, 0x0);
};

GT_STRUCT(Object_088941A0_from_0, 0x10) {
    GT_STRUCT_BEGIN(Object_088941A0_from_0, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088941A0_from, 0x20) {
    GT_STRUCT_BEGIN(Object_088941A0_from, 0x20)
    GT_MEMBER(Object_088941A0_from_0[2], f0, 0x0);
};

GT_STRUCT(Object_08894264_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08894264_1, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08894328, 0x8) {
    GT_STRUCT_BEGIN(Object_08894328, 0x8)
    GT_MEMBER(u32, handle, 0x0);
    GT_MEMBER(Ptr<Object_08894328_inner>, inner, 0x4);
};

GT_STRUCT(Object_08894328_inner, 0x4) {
    GT_STRUCT_BEGIN(Object_08894328_inner, 0x4)
    GT_MEMBER(Ptr<Object_08894328_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08894328_vtable, 0x4) {
    GT_STRUCT_BEGIN(Object_08894328_vtable, 0x4)
    GT_MEMBER(u32, call_target, 0x0);
};

GT_STRUCT(Object_0889436C, 0x8) {
    GT_STRUCT_BEGIN(Object_0889436C, 0x8)
    GT_MEMBER(Ptr<Object_0889436C_copy>, node, 0x0);
    GT_MEMBER(u32, condition_handle, 0x4);
};

GT_STRUCT(Object_0889436C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0889436C_1, 0x4)
    GT_MEMBER(Ptr<Object_0889436C_src>, source, 0x0);
};

GT_STRUCT(Object_0889436C_copy, 0x24) {
    GT_STRUCT_BEGIN(Object_0889436C_copy, 0x24)
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_0889436C_src, 0x24) {
    GT_STRUCT_BEGIN(Object_0889436C_src, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_088944DC, 0x8) {
    GT_STRUCT_BEGIN(Object_088944DC, 0x8)
    GT_MEMBER(Ptr<Object_088944DC_obj>, f0, 0x0);
    GT_MEMBER(u32, condition_handle, 0x4);
};

GT_STRUCT(Object_088944DC_obj, 0x20) {
    GT_STRUCT_BEGIN(Object_088944DC_obj, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08894574, 0x8) {
    GT_STRUCT_BEGIN(Object_08894574, 0x8)
    GT_MEMBER(Ptr<Object_08894574_block>, block, 0x0);
    GT_MEMBER(u32, method_table, 0x4);
};

GT_STRUCT(Object_08894574_block, 0x24) {
    GT_STRUCT_BEGIN(Object_08894574_block, 0x24)
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08894574_source, 0x24) {
    GT_STRUCT_BEGIN(Object_08894574_source, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_0889464C, 0x58) {
    GT_STRUCT_BEGIN(Object_0889464C, 0x58)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, count, 0x54);
};

GT_STRUCT(Object_08894708_1, 0xe) {
    GT_STRUCT_BEGIN(Object_08894708_1, 0xe)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u16, f8, 0x8);
    GT_MEMBER(u16, fA, 0xa);
    GT_MEMBER(u16, fC, 0xc);
};

GT_STRUCT(Object_088947F8, 0x5c) {
    GT_STRUCT_BEGIN(Object_088947F8, 0x5c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_088947F8_1>, target_object, 0x54);
    GT_MEMBER(u32, f58, 0x58);
};

GT_STRUCT(Object_088947F8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088947F8_1, 0x4)
    GT_MEMBER(Ptr<Object_088947F8_1_0>, f0, 0x0);
};

GT_STRUCT(Object_088947F8_1_0, 0x50) {
    GT_STRUCT_BEGIN(Object_088947F8_1_0, 0x50)
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_08894B60, 0x24) {
    GT_STRUCT_BEGIN(Object_08894B60, 0x24)
    GT_MEMBER(u32, seventh_word, 0x18);
    GT_MEMBER(u8, buffer, 0x20);
};

GT_STRUCT(Object_08894B70, 0x38) {
    GT_STRUCT_BEGIN(Object_08894B70, 0x38)
    GT_MEMBER(Ptr<Object_08894B60>, header, 0x0);
    GT_MEMBER(u32, capacity, 0x4);
    GT_MEMBER(u32, record_count, 0x8);
    GT_MEMBER(u32, buffer_offset, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, mode, 0x14);
    GT_MEMBER(u8, is_done, 0x18);
    GT_MEMBER(Ptr<Object_08894E24_sub>, f1C, 0x1c);
    GT_MEMBER(Ptr<u32>, f20, 0x20);
    GT_MEMBER(u32, repeat_count, 0x24);
    GT_MEMBER(Object_08B1C920, bit_stream, 0x28);
};

GT_STRUCT(Object_08894E1C, 0x18) {
    GT_STRUCT_BEGIN(Object_08894E1C, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08894E24_first, 0x18) {
    GT_STRUCT_BEGIN(Object_08894E24_first, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08894E24_sub, 0x44) {
    GT_STRUCT_BEGIN(Object_08894E24_sub, 0x44)
    GT_MEMBER(s16, input, 0x4);
    GT_MEMBER(Object_0892B440, input_state, 0x20);
    GT_MEMBER(u32, f40, 0x40);
};

GT_STRUCT(Object_08894EC4_header, 0x20) {
    GT_STRUCT_BEGIN(Object_08894EC4_header, 0x20)
    GT_MEMBER(u32, magic, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08895074_object, 0x1c) {
    GT_STRUCT_BEGIN(Object_08895074_object, 0x1c)
    GT_MEMBER(u32, seventh_word, 0x18);
};

GT_STRUCT(Object_08895098_object, 0x10) {
    GT_STRUCT_BEGIN(Object_08895098_object, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088950BC_object, 0xc) {
    GT_STRUCT_BEGIN(Object_088950BC_object, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088950E0_answer, 0x10) {
    GT_STRUCT_BEGIN(Object_088950E0_answer, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088951FC_header, 0x10) {
    GT_STRUCT_BEGIN(Object_088951FC_header, 0x10)
    GT_MEMBER(u32, room, 0x8);
    GT_MEMBER(u32, record_count, 0xc);
};

GT_STRUCT(Object_08895580_p, 0x8) {
    GT_STRUCT_BEGIN(Object_08895580_p, 0x8)
    GT_MEMBER(u32, magic, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088955D4_1, 0x6) {
    GT_STRUCT_BEGIN(Object_088955D4_1, 0x6)
    GT_MEMBER(u8[3], input_bytes, 0x0);
    GT_MEMBER(s8, count, 0x3);
    GT_MEMBER(s16, position, 0x4);
};

GT_STRUCT(Object_088955D4_changes, 0x0) {
    GT_STRUCT_BEGIN(Object_088955D4_changes, 0x0)
};

GT_STRUCT(Object_08895C9C, 0x38) {
    GT_STRUCT_BEGIN(Object_08895C9C, 0x38)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(Ptr<Object_08895C9C_block>, block, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(Object_08B1C920, f28, 0x28);
};

GT_STRUCT(Object_08895C9C_block, 0x44) {
    GT_STRUCT_BEGIN(Object_08895C9C_block, 0x44)
    GT_MEMBER(Object_0892B440, input_state, 0x20);
    GT_MEMBER(u32, f40, 0x40);
};

GT_STRUCT(Object_0889717C, 0x4) {
    GT_STRUCT_BEGIN(Object_0889717C, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08895E74, 0x110) {
    GT_STRUCT_BEGIN(Object_08895E74, 0x110)
    GT_MEMBER(Ptr<Object_08895E74_0>, method_table, 0x0);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, fB, 0xb);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(Object_0889717C, second_set, 0x20);
    GT_MEMBER(u32, f58, 0x58);
    GT_MEMBER(u32, f5C, 0x5c);
    GT_MEMBER(Ptr<Object_08895E74_1>, f60, 0x60);
    GT_MEMBER(u32, word_id, 0x68);
    GT_MEMBER(Ptr<Object_08895E74_2>, f6C, 0x6c);
    GT_MEMBER(Object_08894B70, record_stream, 0x70);
    GT_MEMBER(u8, is_flagged, 0xa8);
    GT_MEMBER(u8, is_suspended, 0xa9);
    GT_MEMBER(u32, fAC, 0xac);
    GT_MEMBER(u32, fB0, 0xb0);
    GT_MEMBER(Object_08894B70, dispatch_stream, 0xb4);
    GT_MEMBER(u32, state, 0xec);
    GT_MEMBER(u8, fF0, 0xf0);
    GT_MEMBER(u8, fF1, 0xf1);
    GT_MEMBER(u32, counter, 0xf4);
    GT_MEMBER(u8, is_ready, 0xf8);
    GT_MEMBER(u32, fFC, 0xfc);
    GT_MEMBER(Object_08838DA8_1, f100, 0x100);
};

GT_STRUCT(Object_08895E74_0, 0x28) {
    GT_STRUCT_BEGIN(Object_08895E74_0, 0x28)
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08895E74_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08895E74_1, 0x4)
    GT_MEMBER(Ptr<Object_08895E74_1_0>, f0, 0x0);
};

GT_STRUCT(Object_08895E74_1_0, 0xc8) {
    GT_STRUCT_BEGIN(Object_08895E74_1_0, 0xc8)
    GT_MEMBER(u32, fC4, 0xc4);
};

GT_STRUCT(Object_08895E74_2_60, 0x4) {
    GT_STRUCT_BEGIN(Object_08895E74_2_60, 0x4)
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_08896040, 0xac) {
    GT_STRUCT_BEGIN(Object_08896040, 0xac)
    GT_MEMBER(Object_08894B70, mnpl_buffer, 0x70);
    GT_MEMBER(u8, is_attached, 0xa8);
};

GT_STRUCT(Object_0889604C, 0xac) {
    GT_STRUCT_BEGIN(Object_0889604C, 0xac)
    GT_MEMBER(Object_08894B70, mnpl_buffer, 0x70);
    GT_MEMBER(u8, is_attached, 0xa8);
};

GT_STRUCT(Object_0889605C, 0xf8) {
    GT_STRUCT_BEGIN(Object_0889605C, 0xf8)
    GT_MEMBER(Object_08894B70, source_buffer, 0xb4);
    GT_MEMBER(u32, state, 0xec);
    GT_MEMBER(u8, fF0, 0xf0);
    GT_MEMBER(u8, fF1, 0xf1);
    GT_MEMBER(u32, fF4, 0xf4);
};

GT_STRUCT(Object_08896350_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08896350_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08896AA0_first, 0x4) {
    GT_STRUCT_BEGIN(Object_08896AA0_first, 0x4)
    GT_MEMBER(Ptr<Object_08896AA0_first_0>, callback, 0x0);
};

GT_STRUCT(Object_08896AA0_first_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08896AA0_first_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08896AA0_second, 0x4) {
    GT_STRUCT_BEGIN(Object_08896AA0_second, 0x4)
    GT_MEMBER(Ptr<Object_08896AA0_second_0>, callback, 0x0);
};

GT_STRUCT(Object_08896AA0_second_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08896AA0_second_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08896B40_block1, 0x8) {
    GT_STRUCT_BEGIN(Object_08896B40_block1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08896B40_holder2>, holder2, 0x4);
};

GT_STRUCT(Object_08896B40_block2, 0x8) {
    GT_STRUCT_BEGIN(Object_08896B40_block2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08896B40_holder1>, holder1, 0x4);
};

GT_STRUCT(Object_08896B40_holder1, 0x4) {
    GT_STRUCT_BEGIN(Object_08896B40_holder1, 0x4)
    GT_MEMBER(Ptr<u32>, callback, 0x0);
};

GT_STRUCT(Object_08896B40_holder2, 0x4) {
    GT_STRUCT_BEGIN(Object_08896B40_holder2, 0x4)
    GT_MEMBER(Ptr<u32>, callback, 0x0);
};

GT_STRUCT(Object_08896C88, 0x8) {
    GT_STRUCT_BEGIN(Object_08896C88, 0x8)
    GT_MEMBER(u32[1], f4, 0x4);
};

GT_STRUCT(Object_08896EE8, 0x4) {
    GT_STRUCT_BEGIN(Object_08896EE8, 0x4)
    GT_MEMBER(Ptr<Object_08896EE8_inner>, inner, 0x0);
};

GT_STRUCT(Object_08896EE8_inner, 0xa0) {
    GT_STRUCT_BEGIN(Object_08896EE8_inner, 0xa0)
    GT_MEMBER(u32, f9C, 0x9c);
};

GT_STRUCT(Object_08896EFC_source, 0xb8) {
    GT_STRUCT_BEGIN(Object_08896EFC_source, 0xb8)
    GT_MEMBER(u32[11], tail, 0x8c);
};

GT_STRUCT(Object_08896EFC_target, 0xb8) {
    GT_STRUCT_BEGIN(Object_08896EFC_target, 0xb8)
    GT_MEMBER(u32[10], tail, 0x8c);
    GT_MEMBER(u32, tail_last, 0xb4);
};

GT_STRUCT(Object_08896FB0, 0x4) {
    GT_STRUCT_BEGIN(Object_08896FB0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08896FDC, 0x4) {
    GT_STRUCT_BEGIN(Object_08896FDC, 0x4)
    GT_MEMBER(u32, assist_tcs, 0x0);
};

GT_STRUCT(Object_08897030, 0x4) {
    GT_STRUCT_BEGIN(Object_08897030, 0x4)
    GT_MEMBER(u32, steering_assist_type, 0x0);
};

GT_STRUCT(Object_0889703C, 0x4) {
    GT_STRUCT_BEGIN(Object_0889703C, 0x4)
    GT_MEMBER(Ptr<Object_0889703C_result>, f0, 0x0);
};

GT_STRUCT(Object_0889703C_result, 0x91) {
    GT_STRUCT_BEGIN(Object_0889703C_result, 0x91)
    GT_MEMBER(u8, steering_assist_type, 0x90);
};

GT_STRUCT(Object_08897060, 0x4) {
    GT_STRUCT_BEGIN(Object_08897060, 0x4)
    GT_MEMBER(u32, assist_4was, 0x0);
};

GT_STRUCT(Object_08897070, 0x4) {
    GT_STRUCT_BEGIN(Object_08897070, 0x4)
    GT_MEMBER(Ptr<Object_08897070_result>, f0, 0x0);
};

GT_STRUCT(Object_08897070_result, 0x98) {
    GT_STRUCT_BEGIN(Object_08897070_result, 0x98)
    GT_MEMBER(u8, assist_4was, 0x97);
};

GT_STRUCT(Object_0889707C, 0x4) {
    GT_STRUCT_BEGIN(Object_0889707C, 0x4)
    GT_MEMBER(u32, active_brake_level, 0x0);
};

GT_STRUCT(Object_08897088, 0x4) {
    GT_STRUCT_BEGIN(Object_08897088, 0x4)
    GT_MEMBER(Ptr<Object_08897088_result>, f0, 0x0);
};

GT_STRUCT(Object_08897088_result, 0x94) {
    GT_STRUCT_BEGIN(Object_08897088_result, 0x94)
    GT_MEMBER(u8, active_brake_level, 0x93);
};

GT_STRUCT(Object_08897094, 0x4) {
    GT_STRUCT_BEGIN(Object_08897094, 0x4)
    GT_MEMBER(u32, rta_unadjustable, 0x0);
};

GT_STRUCT(Object_088970A0, 0x4) {
    GT_STRUCT_BEGIN(Object_088970A0, 0x4)
    GT_MEMBER(Ptr<Object_088970A0_0>, inner, 0x0);
};

GT_STRUCT(Object_088970A0_block, 0xe) {
    GT_STRUCT_BEGIN(Object_088970A0_block, 0xe)
    GT_MEMBER(u8, flags, 0xd);
};

GT_STRUCT(Object_088970A0_0, 0x9a) {
    GT_STRUCT_BEGIN(Object_088970A0_0, 0x9a)
    GT_MEMBER(Object_088970A0_block, f8C, 0x8c);
};

GT_STRUCT(Object_088970B8, 0x4) {
    GT_STRUCT_BEGIN(Object_088970B8, 0x4)
    GT_MEMBER(u32, academy_flag, 0x0);
};

GT_STRUCT(Object_088970C8, 0x4) {
    GT_STRUCT_BEGIN(Object_088970C8, 0x4)
    GT_MEMBER(Ptr<Object_088970C8_result>, f0, 0x0);
};

GT_STRUCT(Object_088970C8_result, 0x96) {
    GT_STRUCT_BEGIN(Object_088970C8_result, 0x96)
    GT_MEMBER(u8, academy_flag, 0x95);
};

GT_STRUCT(Object_088970D4_0, 0x0) {
    GT_STRUCT_BEGIN(Object_088970D4_0, 0x0)
};

GT_STRUCT(Object_088970EC, 0x4) {
    GT_STRUCT_BEGIN(Object_088970EC, 0x4)
    GT_MEMBER(Ptr<Object_088970EC_target>, target, 0x0);
};

GT_STRUCT(Object_08897190_cell, 0x8) {
    GT_STRUCT_BEGIN(Object_08897190_cell, 0x8)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, f7, 0x7);
};

GT_STRUCT(Object_088970EC_target, 0xb0) {
    GT_STRUCT_BEGIN(Object_088970EC_target, 0xb0)
    GT_MEMBER(Object_08897190_cell, cell, 0xa8);
};

GT_STRUCT(Object_08897118, 0x4) {
    GT_STRUCT_BEGIN(Object_08897118, 0x4)
    GT_MEMBER(Ptr<Object_08897118_object>, f0, 0x0);
};

GT_STRUCT(Object_08897118_object, 0xb2) {
    GT_STRUCT_BEGIN(Object_08897118_object, 0xb2)
    GT_MEMBER(s8, default_model_identity, 0xb0);
    GT_MEMBER(s8, special_model_identity, 0xb1);
};

GT_STRUCT(Object_088984E4_2, 0x8) {
    GT_STRUCT_BEGIN(Object_088984E4_2, 0x8)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, f7, 0x7);
};

GT_STRUCT(Object_08897130_result, 0xb4) {
    GT_STRUCT_BEGIN(Object_08897130_result, 0xb4)
    GT_MEMBER(u32, f80, 0x80);
    GT_MEMBER(u32, f84, 0x84);
    GT_MEMBER(u32, f88, 0x88);
    GT_MEMBER(u32, fA4, 0xa4);
    GT_MEMBER(Object_088984E4_2, fA8, 0xa8);
    GT_MEMBER(u8, fB0, 0xb0);
    GT_MEMBER(u8, special_model_identity, 0xb1);
};

GT_STRUCT(Object_0889716C, 0x4) {
    GT_STRUCT_BEGIN(Object_0889716C, 0x4)
    GT_MEMBER(Ptr<Object_0889716C_inner>, inner, 0x0);
};

GT_STRUCT(Object_0889716C_inner, 0xb3) {
    GT_STRUCT_BEGIN(Object_0889716C_inner, 0xb3)
    GT_MEMBER(s8, fB2, 0xb2);
};

GT_STRUCT(Object_0889722C, 0x4) {
    GT_STRUCT_BEGIN(Object_0889722C, 0x4)
    GT_MEMBER(Ptr<Object_0889722C_base>, base_object, 0x0);
};

GT_STRUCT(Object_0889722C_record, 0x8) {
    GT_STRUCT_BEGIN(Object_0889722C_record, 0x8)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, f7, 0x7);
};

GT_STRUCT(Object_0889722C_base, 0xb0) {
    GT_STRUCT_BEGIN(Object_0889722C_base, 0xb0)
    GT_MEMBER(Object_0889722C_record, record, 0xa8);
};

GT_STRUCT(Object_088972BC_block, 0xb8) {
    GT_STRUCT_BEGIN(Object_088972BC_block, 0xb8)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u32, f80, 0x80);
    GT_MEMBER(u32, f84, 0x84);
    GT_MEMBER(u32, f88, 0x88);
    GT_MEMBER(u8, f8C, 0x8c);
    GT_MEMBER(u32, f9C, 0x9c);
    GT_MEMBER(u32, fA0, 0xa0);
    GT_MEMBER(u32, fA4, 0xa4);
    GT_MEMBER(u32, fA8, 0xa8);
    GT_MEMBER(u32, fAC, 0xac);
    GT_MEMBER(u8, fB0, 0xb0);
    GT_MEMBER(u8, fB7, 0xb7);
};

GT_STRUCT(Object_08897470_dest, 0xb8) {
    GT_STRUCT_BEGIN(Object_08897470_dest, 0xb8)
    GT_MEMBER(Object_08838DA8_1, f0, 0x0);
    GT_MEMBER(u32, f80, 0x80);
    GT_MEMBER(u32, f84, 0x84);
    GT_MEMBER(u32, f88, 0x88);
    GT_MEMBER(Object_08838DA8_1, f8C, 0x8c);
    GT_MEMBER(u32, f9C, 0x9c);
    GT_MEMBER(Object_08838DA8_1, fA0, 0xa0);
    GT_MEMBER(u8, fB0, 0xb0);
    GT_MEMBER(u8, fB1, 0xb1);
    GT_MEMBER(u32, fB4, 0xb4);
};

GT_STRUCT(Object_08897584, 0x4) {
    GT_STRUCT_BEGIN(Object_08897584, 0x4)
    GT_MEMBER(Ptr<Object_08897584_object>, f0, 0x0);
};

GT_STRUCT(Object_08897584_object, 0xb0) {
    GT_STRUCT_BEGIN(Object_08897584_object, 0xb0)
    GT_MEMBER(u32, f9C, 0x9c);
    GT_MEMBER(u32, fA8, 0xa8);
    GT_MEMBER(u32, fAC, 0xac);
};

GT_STRUCT(Object_088975D0, 0x4) {
    GT_STRUCT_BEGIN(Object_088975D0, 0x4)
    GT_MEMBER(Ptr<u8>, source, 0x0);
};

GT_STRUCT(Object_088975D0_1, 0xb8) {
    GT_STRUCT_BEGIN(Object_088975D0_1, 0xb8)
    GT_MEMBER(u8[184], f0, 0x0);
};

GT_STRUCT(Object_088977E4, 0x4) {
    GT_STRUCT_BEGIN(Object_088977E4, 0x4)
    GT_MEMBER(Ptr<Object_08897470_dest>, f0, 0x0);
};

GT_STRUCT(Object_088977E4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088977E4_1, 0x4)
    GT_MEMBER(Ptr<Object_088977E4_1_0>, f0, 0x0);
};

GT_STRUCT(Object_088977E4_1_0, 0xb4) {
    GT_STRUCT_BEGIN(Object_088977E4_1_0, 0xb4)
    GT_MEMBER(Object_08838DA8_1, f0, 0x0);
    GT_MEMBER(Object_08838DA8_1, f8C, 0x8c);
    GT_MEMBER(u32, f9C, 0x9c);
    GT_MEMBER(Object_08838DA8_1, fA0, 0xa0);
    GT_MEMBER(u8, fB0, 0xb0);
    GT_MEMBER(u8, fB1, 0xb1);
};

GT_STRUCT(Object_088978B4_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088978B4_object, 0x4)
    GT_MEMBER(Ptr<u32>, method_table, 0x0);
};

GT_STRUCT(Object_088978F8, 0x8) {
    GT_STRUCT_BEGIN(Object_088978F8, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_088978F8_inner>, inner, 0x4);
};

GT_STRUCT(Object_088978F8_inner, 0x4) {
    GT_STRUCT_BEGIN(Object_088978F8_inner, 0x4)
    GT_MEMBER(Ptr<Object_088978F8_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_088978F8_vtable, 0x4) {
    GT_STRUCT_BEGIN(Object_088978F8_vtable, 0x4)
    GT_MEMBER(u32, method_pointer, 0x0);
};

GT_STRUCT(Object_0889793C_block, 0xb8) {
    GT_STRUCT_BEGIN(Object_0889793C_block, 0xb8)
    GT_MEMBER(u8[140], f0, 0x0);
    GT_MEMBER(u8, settings, 0x8c);
    GT_MEMBER(u32, fA4, 0xa4);
    GT_MEMBER(u32, fA8, 0xa8);
    GT_MEMBER(u32, fAC, 0xac);
    GT_MEMBER(u8, fB7, 0xb7);
};

GT_STRUCT(Object_088979C8, 0x2c) {
    GT_STRUCT_BEGIN(Object_088979C8, 0x2c)
    GT_MEMBER(Ptr<Object_088979C8_copy_dst>, f0, 0x0);
    GT_MEMBER(u32, slot, 0x4);
    GT_MEMBER(Object_08896D94, record, 0x8);
};

GT_STRUCT(Object_088979C8_1, 0x2c) {
    GT_STRUCT_BEGIN(Object_088979C8_1, 0x2c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08896E38_1, source_record, 0x8);
};

GT_STRUCT(Object_088979C8_copy_dst, 0xb4) {
    GT_STRUCT_BEGIN(Object_088979C8_copy_dst, 0xb4)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f8C, 0x8c);
    GT_MEMBER(u32, f9C, 0x9c);
    GT_MEMBER(u32, fA0, 0xa0);
    GT_MEMBER(u32, fA4, 0xa4);
    GT_MEMBER(u32, fA8, 0xa8);
    GT_MEMBER(u32, fAC, 0xac);
    GT_MEMBER(u8[1], fB0, 0xb0);
};

GT_STRUCT(Object_08897C94, 0x2c) {
    GT_STRUCT_BEGIN(Object_08897C94, 0x2c)
    GT_MEMBER(Ptr<Object_08897C94_object>, f0, 0x0);
    GT_MEMBER(u32, record_object, 0x4);
    GT_MEMBER(Object_08896D94, record, 0x8);
};

GT_STRUCT(Object_08897C94_object, 0xb0) {
    GT_STRUCT_BEGIN(Object_08897C94_object, 0xb0)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f8C, 0x8c);
    GT_MEMBER(u32, f9C, 0x9c);
    GT_MEMBER(u32, fA0, 0xa0);
    GT_MEMBER(u32, fA4, 0xa4);
    GT_MEMBER(u32, fA8, 0xa8);
    GT_MEMBER(u32, fAC, 0xac);
};

GT_STRUCT(Object_08897F60_1, 0xb8) {
    GT_STRUCT_BEGIN(Object_08897F60_1, 0xb8)
    GT_MEMBER(u8[184], record, 0x0);
};

GT_STRUCT(Object_08898110_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08898110_1, 0x4)
    GT_MEMBER(Ptr<Object_088977E4_1_0>, f0, 0x0);
};

GT_STRUCT(Object_088981E0, 0x50) {
    GT_STRUCT_BEGIN(Object_088981E0, 0x50)
    GT_MEMBER(Object_088661B8_5, f20, 0x20);
};

GT_STRUCT(Object_088981FC, 0x24) {
    GT_STRUCT_BEGIN(Object_088981FC, 0x24)
    GT_MEMBER(Object_088977E4, matcher, 0x20);
};

GT_STRUCT(Object_08898254, 0x24) {
    GT_STRUCT_BEGIN(Object_08898254, 0x24)
    GT_MEMBER(Object_08896FB8, member, 0x20);
};

GT_STRUCT(Object_08898254_answer, 0x0) {
    GT_STRUCT_BEGIN(Object_08898254_answer, 0x0)
};

GT_STRUCT(Object_08898274, 0x0) {
    GT_STRUCT_BEGIN(Object_08898274, 0x0)
};

GT_STRUCT(Object_088982A8, 0x24) {
    GT_STRUCT_BEGIN(Object_088982A8, 0x24)
    GT_MEMBER(Object_08896FB8, f20, 0x20);
};

GT_STRUCT(Object_088983DC_table, 0x34) {
    GT_STRUCT_BEGIN(Object_088983DC_table, 0x34)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_088983DC_table_v2, 0xc) {
    GT_STRUCT_BEGIN(Object_088983DC_table_v2, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088984CC_result, 0x24) {
    GT_STRUCT_BEGIN(Object_088984CC_result, 0x24)
    GT_MEMBER(Ptr<Object_0888F558_table>, f0, 0x0);
    GT_MEMBER(Object_088975D0, f20, 0x20);
};

GT_STRUCT(Object_088984E4, 0x8) {
    GT_STRUCT_BEGIN(Object_088984E4, 0x8)
    GT_MEMBER(Ptr<Object_08898570_vtable>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_088B16E0>, member, 0x4);
};

GT_STRUCT(Object_088984E4_base, 0x4) {
    GT_STRUCT_BEGIN(Object_088984E4_base, 0x4)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
};

GT_STRUCT(Object_08898570_base, 0x50) {
    GT_STRUCT_BEGIN(Object_08898570_base, 0x50)
    GT_MEMBER(Object_088661B8_5, driver_parameter, 0x20);
};

GT_STRUCT(Object_08898570_vtable, 0x38) {
    GT_STRUCT_BEGIN(Object_08898570_vtable, 0x38)
    GT_MEMBER(u32, slot_driver_setter, 0x14);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, first_child_forwarder, 0x28);
    GT_MEMBER(u32, second_child_forwarder, 0x2c);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_08898648, 0x34) {
    GT_STRUCT_BEGIN(Object_08898648, 0x34)
    GT_MEMBER(Ptr<Object_08898648_result>, attached, 0x30);
};

GT_STRUCT(Object_08898648_result, 0xc) {
    GT_STRUCT_BEGIN(Object_08898648_result, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0889867C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_0889867C_1, 0x8)
    GT_MEMBER(Ptr<Object_0889867C_1_0>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_088C541C>, array, 0x4);
};

GT_STRUCT(Object_0889867C_1_0, 0x1c) {
    GT_STRUCT_BEGIN(Object_0889867C_1_0, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_088988B4, 0x44) {
    GT_STRUCT_BEGIN(Object_088988B4, 0x44)
    GT_MEMBER(u32, f40, 0x40);
};

GT_STRUCT(Object_088988B4_1, 0x10) {
    GT_STRUCT_BEGIN(Object_088988B4_1, 0x10)
    GT_MEMBER(Object_088F9420_1, f10, 0x10);
};

GT_STRUCT(Object_08898918_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08898918_2, 0x4)
    GT_MEMBER(Ptr<Object_08898918_item>, item, 0x0);
};

GT_STRUCT(Object_08898918_item, 0x8) {
    GT_STRUCT_BEGIN(Object_08898918_item, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08898918_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08898918_object, 0x4)
    GT_MEMBER(Ptr<Object_08898918_table>, table, 0x0);
};

GT_STRUCT(Object_08898918_table, 0x14) {
    GT_STRUCT_BEGIN(Object_08898918_table, 0x14)
    GT_MEMBER(u32, method, 0x10);
};

GT_STRUCT(Object_08898AB4_result, 0x50) {
    GT_STRUCT_BEGIN(Object_08898AB4_result, 0x50)
    GT_MEMBER(Object_0885C1D0_3, handler, 0x20);
};

GT_STRUCT(Object_08898C10_entry, 0x50) {
    GT_STRUCT_BEGIN(Object_08898C10_entry, 0x50)
    GT_MEMBER(Object_0885C1D0_3, handler, 0x20);
};

GT_STRUCT(Object_08898D30_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08898D30_1, 0x10)
    GT_MEMBER(u32[4], f0, 0x0);
    GT_MEMBER(Object_088F93EC_1, f10, 0x10);
};

GT_STRUCT(Object_08898E64, 0x54) {
    GT_STRUCT_BEGIN(Object_08898E64, 0x54)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(Object_08866510_4, f20, 0x20);
    GT_MEMBER(u8, f50, 0x50);
};

GT_STRUCT(Object_08898F78, 0x50) {
    GT_STRUCT_BEGIN(Object_08898F78, 0x50)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08866510_4, f20, 0x20);
};

GT_STRUCT(Object_08898FF8, 0x10) {
    GT_STRUCT_BEGIN(Object_08898FF8, 0x10)
    GT_MEMBER(Ptr<Object_088983DC_table>, method_table, 0x0);
    GT_MEMBER(u32, fill_callback, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08865F04_2>, slot_list, 0xc);
};

GT_STRUCT(Object_08898FF8_entry, 0xc) {
    GT_STRUCT_BEGIN(Object_08898FF8_entry, 0xc)
    GT_MEMBER(Ptr<Object_08898FF8_entry_0>, method_table, 0x0);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08898FF8_entry_0, 0x78) {
    GT_STRUCT_BEGIN(Object_08898FF8_entry_0, 0x78)
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f60, 0x60);
    GT_MEMBER(u32, f74, 0x74);
};

GT_STRUCT(Object_08899094_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08899094_entry, 0x4)
    GT_MEMBER(Ptr<Object_08899094_entry_0>, method_table, 0x0);
};

GT_STRUCT(Object_08899094_entry_0, 0x68) {
    GT_STRUCT_BEGIN(Object_08899094_entry_0, 0x68)
    GT_MEMBER(u32, f64, 0x64);
};

GT_STRUCT(Object_0889914C_3, 0x8) {
    GT_STRUCT_BEGIN(Object_0889914C_3, 0x8)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
};

GT_STRUCT(Object_0889914C_point, 0x1c) {
    GT_STRUCT_BEGIN(Object_0889914C_point, 0x1c)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(float, distance, 0x18);
};

GT_STRUCT(Object_088993A0_picked, 0xa) {
    GT_STRUCT_BEGIN(Object_088993A0_picked, 0xa)
    GT_MEMBER(u8, is_flagged, 0x9);
};

GT_STRUCT(Object_088993E4_picked, 0x14) {
    GT_STRUCT_BEGIN(Object_088993E4_picked, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08899410_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08899410_object, 0x4)
    GT_MEMBER(Ptr<Object_08899410_table>, table, 0x0);
};

GT_STRUCT(Object_08899410_table, 0x14) {
    GT_STRUCT_BEGIN(Object_08899410_table, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_088994F8_2, 0x6) {
    GT_STRUCT_BEGIN(Object_088994F8_2, 0x6)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u16, f4, 0x4);
};

GT_STRUCT(Object_08899564_r, 0x4) {
    GT_STRUCT_BEGIN(Object_08899564_r, 0x4)
    GT_MEMBER(Ptr<Object_08899564_r_0>, method_table, 0x0);
};

GT_STRUCT(Object_08899564_r_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08899564_r_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088995CC_answer, 0x10) {
    GT_STRUCT_BEGIN(Object_088995CC_answer, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088995CC_r, 0x4) {
    GT_STRUCT_BEGIN(Object_088995CC_r, 0x4)
    GT_MEMBER(Ptr<Object_088995CC_answer>, f0, 0x0);
};

GT_STRUCT(Object_08899680, 0x4) {
    GT_STRUCT_BEGIN(Object_08899680, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08899680_1, 0x78) {
    GT_STRUCT_BEGIN(Object_08899680_1, 0x78)
    GT_MEMBER(u32, f74, 0x74);
};

GT_STRUCT(Object_0889968C_1, 0xb08) {
    GT_STRUCT_BEGIN(Object_0889968C_1, 0xb08)
    GT_MEMBER(u32, holder, 0xb04);
};

GT_STRUCT(Object_0889973C, 0xb88) {
    GT_STRUCT_BEGIN(Object_0889973C, 0xb88)
    GT_MEMBER(u32, fB84, 0xb84);
};

GT_STRUCT(Object_0889973C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0889973C_1, 0x4)
    GT_MEMBER(Ptr<Object_08AF284C_object>, f0, 0x0);
};

GT_STRUCT(Object_08899AB0_1, 0xa8) {
    GT_STRUCT_BEGIN(Object_08899AB0_1, 0xa8)
    GT_MEMBER(u16, byte_count, 0x10);
    GT_MEMBER(u16, f12, 0x12);
    GT_MEMBER(u16, entry_count, 0x28);
    GT_MEMBER(Ptr<Object_08899AB0_1_30>, entry_list, 0x30);
    GT_MEMBER(u32, tree_root, 0x34);
    GT_MEMBER(Ptr<u32>, fA4, 0xa4);
};

GT_STRUCT(Object_08899AB0_1_30, 0x60) {
    GT_STRUCT_BEGIN(Object_08899AB0_1_30, 0x60)
    GT_MEMBER(Object_088FE5B4_entry[1], f0, 0x0);
};

GT_STRUCT(Object_08899B20, 0x8) {
    GT_STRUCT_BEGIN(Object_08899B20, 0x8)
    GT_MEMBER(Ptr<Object_08899B20_owner>, owner, 0x4);
};

GT_STRUCT(Object_08899B20_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08899B20_object, 0x4)
    GT_MEMBER(Ptr<Object_08899B20_table>, table, 0x0);
};

GT_STRUCT(Object_08899B20_owner, 0xb08) {
    GT_STRUCT_BEGIN(Object_08899B20_owner, 0xb08)
    GT_MEMBER(Ptr<Object_08899B20_object>, fB04, 0xb04);
};

GT_STRUCT(Object_08899B20_table, 0x14) {
    GT_STRUCT_BEGIN(Object_08899B20_table, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08899D58, 0x8) {
    GT_STRUCT_BEGIN(Object_08899D58, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_0889973C>, widget, 0x4);
};

GT_STRUCT(Object_08899D60, 0x4) {
    GT_STRUCT_BEGIN(Object_08899D60, 0x4)
    GT_MEMBER(Ptr<Object_0889A100>, f0, 0x0);
};

GT_STRUCT(Object_08899D60_answer, 0x14) {
    GT_STRUCT_BEGIN(Object_08899D60_answer, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08899D84_0, 0x54) {
    GT_STRUCT_BEGIN(Object_08899D84_0, 0x54)
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, f44, 0x44);
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_08899D84_child, 0x4) {
    GT_STRUCT_BEGIN(Object_08899D84_child, 0x4)
    GT_MEMBER(Ptr<Object_08899D84_table>, table, 0x0);
};

GT_STRUCT(Object_08899D84_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08899D84_table, 0xc)
    GT_MEMBER(u32, rotate_x_method, 0x8);
};

GT_STRUCT(Object_08899E50_1, 0xb08) {
    GT_STRUCT_BEGIN(Object_08899E50_1, 0xb08)
    GT_MEMBER(Ptr<Object_08899E50_holder>, holder, 0xb04);
};

GT_STRUCT(Object_08899E50_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_08899E50_holder, 0x4)
    GT_MEMBER(Ptr<Object_08899E50_table>, table, 0x0);
};

GT_STRUCT(Object_08899E50_table, 0x68) {
    GT_STRUCT_BEGIN(Object_08899E50_table, 0x68)
    GT_MEMBER(u32, get_float_method, 0x64);
};

GT_STRUCT(Object_08899E88_1, 0xb08) {
    GT_STRUCT_BEGIN(Object_08899E88_1, 0xb08)
    GT_MEMBER(Ptr<Object_08899E88_object>, fB04, 0xb04);
};

GT_STRUCT(Object_08899E88_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08899E88_object, 0x4)
    GT_MEMBER(Ptr<Object_08899E88_table>, table, 0x0);
};

GT_STRUCT(Object_08899E88_table, 0x6c) {
    GT_STRUCT_BEGIN(Object_08899E88_table, 0x6c)
    GT_MEMBER(u32, get_float_method, 0x68);
};

GT_STRUCT(Object_08899EC8_1, 0xb08) {
    GT_STRUCT_BEGIN(Object_08899EC8_1, 0xb08)
    GT_MEMBER(Ptr<Object_08899EC8_object>, fB04, 0xb04);
};

GT_STRUCT(Object_08899EC8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08899EC8_object, 0x4)
    GT_MEMBER(Ptr<Object_08899EC8_table>, table, 0x0);
};

GT_STRUCT(Object_08899EC8_table, 0x80) {
    GT_STRUCT_BEGIN(Object_08899EC8_table, 0x80)
    GT_MEMBER(u32, get_float_method, 0x7c);
};

GT_STRUCT(Object_08899F00_1, 0xb08) {
    GT_STRUCT_BEGIN(Object_08899F00_1, 0xb08)
    GT_MEMBER(Ptr<Object_08899F00_object>, fB04, 0xb04);
};

GT_STRUCT(Object_08899F00_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08899F00_object, 0x4)
    GT_MEMBER(Ptr<Object_08899F00_table>, table, 0x0);
};

GT_STRUCT(Object_08899F00_table, 0x94) {
    GT_STRUCT_BEGIN(Object_08899F00_table, 0x94)
    GT_MEMBER(u32, get_float_method, 0x90);
};

GT_STRUCT(Object_08899F38_1, 0xb08) {
    GT_STRUCT_BEGIN(Object_08899F38_1, 0xb08)
    GT_MEMBER(Ptr<Object_08899F38_object>, fB04, 0xb04);
};

GT_STRUCT(Object_08899F38_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08899F38_object, 0x4)
    GT_MEMBER(Ptr<Object_08899F38_table>, table, 0x0);
};

GT_STRUCT(Object_08899F38_table, 0x60) {
    GT_STRUCT_BEGIN(Object_08899F38_table, 0x60)
    GT_MEMBER(u32, get_float_method, 0x5c);
};

GT_STRUCT(Object_08899F70_1, 0xb08) {
    GT_STRUCT_BEGIN(Object_08899F70_1, 0xb08)
    GT_MEMBER(Ptr<Object_08899F70_object>, fB04, 0xb04);
};

GT_STRUCT(Object_08899F70_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08899F70_object, 0x4)
    GT_MEMBER(Ptr<Object_08899F70_table>, table, 0x0);
};

GT_STRUCT(Object_08899F70_table, 0x64) {
    GT_STRUCT_BEGIN(Object_08899F70_table, 0x64)
    GT_MEMBER(u32, get_float_method, 0x60);
};

GT_STRUCT(Object_08899FA8_1, 0xb08) {
    GT_STRUCT_BEGIN(Object_08899FA8_1, 0xb08)
    GT_MEMBER(Ptr<Object_08899FA8_object>, fB04, 0xb04);
};

GT_STRUCT(Object_08899FA8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08899FA8_object, 0x4)
    GT_MEMBER(Ptr<Object_08899FA8_object_0>, table, 0x0);
};

GT_STRUCT(Object_08899FA8_object_0, 0xa0) {
    GT_STRUCT_BEGIN(Object_08899FA8_object_0, 0xa0)
    GT_MEMBER(u32, f9C, 0x9c);
};

GT_STRUCT(Object_08899FE4_1, 0xb08) {
    GT_STRUCT_BEGIN(Object_08899FE4_1, 0xb08)
    GT_MEMBER(Ptr<Object_08899FE4_object>, fB04, 0xb04);
};

GT_STRUCT(Object_08899FE4_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08899FE4_object, 0x4)
    GT_MEMBER(Ptr<Object_08899FE4_table>, table, 0x0);
};

GT_STRUCT(Object_08899FE4_table, 0x6c) {
    GT_STRUCT_BEGIN(Object_08899FE4_table, 0x6c)
    GT_MEMBER(u32, get_float_method, 0x68);
};

GT_STRUCT(Object_0889A01C_1, 0xb08) {
    GT_STRUCT_BEGIN(Object_0889A01C_1, 0xb08)
    GT_MEMBER(Ptr<Object_0889A01C_object>, fB04, 0xb04);
};

GT_STRUCT(Object_0889A01C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0889A01C_object, 0x4)
    GT_MEMBER(Ptr<Object_0889A01C_table>, table, 0x0);
};

GT_STRUCT(Object_0889A01C_table, 0x70) {
    GT_STRUCT_BEGIN(Object_0889A01C_table, 0x70)
    GT_MEMBER(u32, method, 0x6c);
};

GT_STRUCT(Object_0889A054_1, 0xb08) {
    GT_STRUCT_BEGIN(Object_0889A054_1, 0xb08)
    GT_MEMBER(u32, holder, 0xb04);
};

GT_STRUCT(Object_0889A090, 0x34) {
    GT_STRUCT_BEGIN(Object_0889A090, 0x34)
    GT_MEMBER(u32, entries, 0x30);
};

GT_STRUCT(Object_0889A090_entry, 0x30) {
    GT_STRUCT_BEGIN(Object_0889A090_entry, 0x30)
    GT_MEMBER(u16, flags, 0x2e);
};

GT_STRUCT(Object_0889A0F4, 0x4) {
    GT_STRUCT_BEGIN(Object_0889A0F4, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0889A0F4_1, 0xb04) {
    GT_STRUCT_BEGIN(Object_0889A0F4_1, 0xb04)
    GT_MEMBER(u32, fB00, 0xb00);
};

GT_STRUCT(Object_0889A100_40, 0x10) {
    GT_STRUCT_BEGIN(Object_0889A100_40, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0889A100, 0xb24) {
    GT_STRUCT_BEGIN(Object_0889A100, 0xb24)
    GT_MEMBER(Ptr<Object_0889A100_link>, link, 0x20);
    GT_MEMBER(Ptr<Object_0889B4A8_holder>, holder, 0x30);
    GT_MEMBER(Object_0889A100_40[2], entries, 0x40);
    GT_MEMBER(Ptr<Object_088853F0_1>, node, 0x68);
    GT_MEMBER(u8, f70, 0x70);
    GT_MEMBER(Object_08BAC46C, list, 0x8e0);
    GT_MEMBER(Object_08AF6474_2, bytecode, 0xb0c);
};

GT_STRUCT(Object_0889A100_head, 0x9c) {
    GT_STRUCT_BEGIN(Object_0889A100_head, 0x9c)
    GT_MEMBER(Ptr<Object_0890153C>, inherited, 0x48);
    GT_MEMBER(Ptr<Object_08AF7FF8_1>, child, 0x68);
    GT_MEMBER(u16, wanted_count, 0x98);
};

GT_STRUCT(Object_0889A100_link, 0xc) {
    GT_STRUCT_BEGIN(Object_0889A100_link, 0xc)
    GT_MEMBER(Ptr<Object_0889A100_head>, owner, 0x8);
};

GT_STRUCT(Object_0889A19C, 0xb0c) {
    GT_STRUCT_BEGIN(Object_0889A19C, 0xb0c)
    GT_MEMBER(Ptr<Object_0889A19C_leading>, leading, 0x20);
    GT_MEMBER(u8, f8EC, 0x8ec);
    GT_MEMBER(u8, fB08, 0xb08);
    GT_MEMBER(u8, small_on_screen_flag, 0xb09);
};

GT_STRUCT(Object_0889A19C_block, 0x4) {
    GT_STRUCT_BEGIN(Object_0889A19C_block, 0x4)
    GT_MEMBER(float, scale, 0x0);
};

GT_STRUCT(Object_0889A19C_deep, 0x34) {
    GT_STRUCT_BEGIN(Object_0889A19C_deep, 0x34)
    GT_MEMBER(u16, f10, 0x10);
    GT_MEMBER(Ptr<Object_0889A19C_block>, block, 0x30);
};

GT_STRUCT(Object_0889A19C_leading, 0xc) {
    GT_STRUCT_BEGIN(Object_0889A19C_leading, 0xc)
    GT_MEMBER(Ptr<Object_0889A19C_deep>, holder, 0x8);
};

GT_STRUCT(Object_0889A2A4, 0xb08) {
    GT_STRUCT_BEGIN(Object_0889A2A4, 0xb08)
    GT_MEMBER(Ptr<Object_0889A2A4_holder>, holder, 0xb04);
};

GT_STRUCT(Object_0889A2A4_answer, 0x4) {
    GT_STRUCT_BEGIN(Object_0889A2A4_answer, 0x4)
    GT_MEMBER(Ptr<Object_0889A2A4_answer_0>, table, 0x0);
};

GT_STRUCT(Object_0889A2A4_answer_0, 0x28) {
    GT_STRUCT_BEGIN(Object_0889A2A4_answer_0, 0x28)
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_0889A2A4_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_0889A2A4_holder, 0x4)
    GT_MEMBER(Ptr<Object_0889A2A4_holder_0>, table, 0x0);
};

GT_STRUCT(Object_0889A2A4_holder_0, 0x44) {
    GT_STRUCT_BEGIN(Object_0889A2A4_holder_0, 0x44)
    GT_MEMBER(u32, f40, 0x40);
};

GT_STRUCT(Object_0889A2A4_object, 0x6c) {
    GT_STRUCT_BEGIN(Object_0889A2A4_object, 0x6c)
    GT_MEMBER(Ptr<Object_08AF7FF8_1>, state, 0x68);
};

GT_STRUCT(Object_0889A2A4_row_base_D8, 0xd4) {
    GT_STRUCT_BEGIN(Object_0889A2A4_row_base_D8, 0xd4)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_0889A2A4_row_base, 0x280) {
    GT_STRUCT_BEGIN(Object_0889A2A4_row_base, 0x280)
    GT_MEMBER(Object_0889A2A4_row_base_D8[2], row_data, 0xd8);
};

GT_STRUCT(Object_0889A3C0, 0xb20) {
    GT_STRUCT_BEGIN(Object_0889A3C0, 0xb20)
    GT_MEMBER(Ptr<Object_0889A3C0_owner>, owner, 0x30);
    GT_MEMBER(Ptr<Object_0889A3C0_source>, source, 0xb04);
    GT_MEMBER(u32, layer, 0xb1c);
};

GT_STRUCT(Object_0889A3C0_item, 0x4) {
    GT_STRUCT_BEGIN(Object_0889A3C0_item, 0x4)
    GT_MEMBER(Ptr<Object_0889A3C0_item_0>, table, 0x0);
};

GT_STRUCT(Object_0889A3C0_item_0, 0x28) {
    GT_STRUCT_BEGIN(Object_0889A3C0_item_0, 0x28)
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_0889A3C0_owner, 0x6c) {
    GT_STRUCT_BEGIN(Object_0889A3C0_owner, 0x6c)
    GT_MEMBER(Ptr<Object_08AF7FF8_1>, model, 0x68);
};

GT_STRUCT(Object_0889A3C0_source, 0x4) {
    GT_STRUCT_BEGIN(Object_0889A3C0_source, 0x4)
    GT_MEMBER(Ptr<Object_0889A3C0_source_0>, table, 0x0);
};

GT_STRUCT(Object_0889A3C0_source_0, 0x44) {
    GT_STRUCT_BEGIN(Object_0889A3C0_source_0, 0x44)
    GT_MEMBER(u32, f40, 0x40);
};

GT_STRUCT(Object_0889A57C, 0xc) {
    GT_STRUCT_BEGIN(Object_0889A57C, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(float, morph_value, 0x8);
};

GT_STRUCT(Object_0889A5BC_inner, 0x6c) {
    GT_STRUCT_BEGIN(Object_0889A5BC_inner, 0x6c)
    GT_MEMBER(u32, f48, 0x48);
    GT_MEMBER(Ptr<Object_08AF7FF8_1>, target, 0x68);
};

GT_STRUCT(Object_0889A5BC_nested, 0xc) {
    GT_STRUCT_BEGIN(Object_0889A5BC_nested, 0xc)
    GT_MEMBER(Ptr<Object_0889A5BC_inner>, inner, 0x8);
};

GT_STRUCT(Object_0889A5BC_placed_high, 0x8) {
    GT_STRUCT_BEGIN(Object_0889A5BC_placed_high, 0x8)
    GT_MEMBER(Ptr<float>, low, 0x0);
    GT_MEMBER(Ptr<float>, high, 0x4);
};

GT_STRUCT(Object_0889AD18_e, 0xd4) {
    GT_STRUCT_BEGIN(Object_0889AD18_e, 0xd4)
    GT_MEMBER(u32, state, 0xcc);
    GT_MEMBER(u8, fD1, 0xd1);
    GT_MEMBER(u8, lit, 0xd2);
};

GT_STRUCT(Object_0889AD18_o, 0x14) {
    GT_STRUCT_BEGIN(Object_0889AD18_o, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_0889AD18_r, 0xd9) {
    GT_STRUCT_BEGIN(Object_0889AD18_r, 0xd9)
    GT_MEMBER(u8, fD8, 0xd8);
};

GT_STRUCT(Object_0889AD18_s, 0x58) {
    GT_STRUCT_BEGIN(Object_0889AD18_s, 0x58)
    GT_MEMBER(u32, entry_index, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f28, 0x28);
    GT_MEMBER(float, x_angle, 0x4c);
    GT_MEMBER(float, y_angle, 0x50);
    GT_MEMBER(u8, found, 0x54);
};

GT_STRUCT(Object_0889B0B0, 0x40) {
    GT_STRUCT_BEGIN(Object_0889B0B0, 0x40)
    GT_MEMBER(Vector3, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Vector3, f10, 0x10);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(Vector3, third_vector, 0x20);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(float, origin_x, 0x30);
    GT_MEMBER(float, origin_y, 0x34);
    GT_MEMBER(float, origin_z, 0x38);
    GT_MEMBER(float, f3C, 0x3c);
};

GT_STRUCT(Object_0889B394_slot_v2, 0x1ae) {
    GT_STRUCT_BEGIN(Object_0889B394_slot_v2, 0x1ae)
};

GT_STRUCT(Object_0889B1FC, 0x4e0) {
    GT_STRUCT_BEGIN(Object_0889B1FC, 0x4e0)
    GT_MEMBER(Ptr<Object_0889B394_source>, source, 0x58);
    GT_MEMBER(Object_0889B394_slot_v2, f70, 0x70);
    GT_MEMBER(Object_0889B0B0, f4A0, 0x4a0);
};

GT_STRUCT(Object_0889B394_handle, 0x50) {
    GT_STRUCT_BEGIN(Object_0889B394_handle, 0x50)
    GT_MEMBER(u32, f48, 0x48);
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_0889B394_slot, 0xd4) {
    GT_STRUCT_BEGIN(Object_0889B394_slot, 0xd4)
    GT_MEMBER(u32, fCC, 0xcc);
    GT_MEMBER(u8, fD0, 0xd0);
    GT_MEMBER(u8, fD1, 0xd1);
};

GT_STRUCT(Object_0889B394_slot_v2_DA, 0xd4) {
    GT_STRUCT_BEGIN(Object_0889B394_slot_v2_DA, 0xd4)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_0889B394_source, 0x14) {
    GT_STRUCT_BEGIN(Object_0889B394_source, 0x14)
    GT_MEMBER(Ptr<Object_0889B394_handle>, handle, 0x10);
};

GT_STRUCT(Object_0889B4A8_entry, 0x6c) {
    GT_STRUCT_BEGIN(Object_0889B4A8_entry, 0x6c)
    GT_MEMBER(Ptr<Object_08AF7FF8_1>, child, 0x68);
};

GT_STRUCT(Object_0889B4A8_holder, 0x6c) {
    GT_STRUCT_BEGIN(Object_0889B4A8_holder, 0x6c)
    GT_MEMBER(Ptr<Object_08AF7FF8_1>, child, 0x68);
};

GT_STRUCT(Object_0889B624, 0x8) {
    GT_STRUCT_BEGIN(Object_0889B624, 0x8)
    GT_MEMBER(Ptr<Object_0889B624_block>, block, 0x4);
};

GT_STRUCT(Object_0889B624_block, 0x4) {
    GT_STRUCT_BEGIN(Object_0889B624_block, 0x4)
    GT_MEMBER(Ptr<Object_0889B624_table>, table, 0x0);
};

GT_STRUCT(Object_0889B624_table, 0x10) {
    GT_STRUCT_BEGIN(Object_0889B624_table, 0x10)
    GT_MEMBER(u32, release_method, 0xc);
};

GT_STRUCT(Object_0889B6B0, 0x8) {
    GT_STRUCT_BEGIN(Object_0889B6B0, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_0889B6B0_control>, control, 0x4);
};

GT_STRUCT(Object_0889B6B0_1, 0x8) {
    GT_STRUCT_BEGIN(Object_0889B6B0_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_0889B6B0_control>, control, 0x4);
};

GT_STRUCT(Object_0889B6B0_control, 0xc) {
    GT_STRUCT_BEGIN(Object_0889B6B0_control, 0xc)
    GT_MEMBER(Ptr<Object_0889B6B0_control_0>, f0, 0x0);
    GT_MEMBER(u32, reference_count, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0889B6B0_control_0, 0x10) {
    GT_STRUCT_BEGIN(Object_0889B6B0_control_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0889B810, 0xb90) {
    GT_STRUCT_BEGIN(Object_0889B810, 0xb90)
    GT_MEMBER(Ptr<Object_0889B810_holder>, holder, 0x58);
    GT_MEMBER(u32, fB04, 0xb04);
    GT_MEMBER(Ptr<Object_088853F0_1>, fB88, 0xb88);
    GT_MEMBER(u32, fB8C, 0xb8c);
};

GT_STRUCT(Object_0889B810_element, 0x18) {
    GT_STRUCT_BEGIN(Object_0889B810_element, 0x18)
    GT_MEMBER(float, position_x, 0x0);
    GT_MEMBER(float, position_y, 0x4);
    GT_MEMBER(float, position_z, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, cosine, 0x10);
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_0889B810_entry, 0x10) {
    GT_STRUCT_BEGIN(Object_0889B810_entry, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_0889B810_holder, 0x14) {
    GT_STRUCT_BEGIN(Object_0889B810_holder, 0x14)
    GT_MEMBER(Ptr<Object_0889B810_list>, list, 0x10);
};

GT_STRUCT(Object_0889B810_list, 0x40) {
    GT_STRUCT_BEGIN(Object_0889B810_list, 0x40)
    GT_MEMBER(s32, count, 0x38);
    GT_MEMBER(u32, elements, 0x3c);
};

GT_STRUCT(Object_0889BAB0, 0xc) {
    GT_STRUCT_BEGIN(Object_0889BAB0, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, car, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_0889BAB0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0889BAB0_1, 0x4)
    GT_MEMBER(Ptr<Object_08AF2B64_object>, f0, 0x0);
};

GT_STRUCT(Object_0889BAB0_body, 0x6c) {
    GT_STRUCT_BEGIN(Object_0889BAB0_body, 0x6c)
    GT_MEMBER(Ptr<Object_08AF7FF8_1>, list, 0x68);
};

GT_STRUCT(Object_0889BAB0_body_owner, 0xc) {
    GT_STRUCT_BEGIN(Object_0889BAB0_body_owner, 0xc)
    GT_MEMBER(Ptr<Object_0889BAB0_body>, body, 0x8);
};

GT_STRUCT(Object_0889BAB0_wheels, 0x14) {
    GT_STRUCT_BEGIN(Object_0889BAB0_wheels, 0x14)
    GT_MEMBER(Ptr<u16>, flags, 0x10);
};

GT_STRUCT(Object_0889C2C0_2, 0x2e0) {
    GT_STRUCT_BEGIN(Object_0889C2C0_2, 0x2e0)
    GT_MEMBER(Ptr<Object_088737EC_result>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08873ADC_node>, first_counted, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08873ADC_node>, second_counted, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f48, 0x48);
    GT_MEMBER(Ptr<Object_088AA6D8_member>, f4C, 0x4c);
    GT_MEMBER(u32, f50, 0x50);
    GT_MEMBER(Ptr<Object_088AA758_object>, f54, 0x54);
    GT_MEMBER(u32, f58, 0x58);
    GT_MEMBER(Object_088AA774_block, f5C, 0x5c);
    GT_MEMBER(u32, f6C, 0x6c);
    GT_MEMBER(u32, f7C, 0x7c);
    GT_MEMBER(Vector3, f80, 0x80);
    GT_MEMBER(float, f8C, 0x8c);
    GT_MEMBER(float, fA0, 0xa0);
    GT_MEMBER(float, fB4, 0xb4);
    GT_MEMBER(float, fBC, 0xbc);
    GT_MEMBER(float, fC0, 0xc0);
    GT_MEMBER(float, fC4, 0xc4);
    GT_MEMBER(float, fC8, 0xc8);
    GT_MEMBER(u16, fDA, 0xda);
    GT_MEMBER(Object_088AA774_base, fDC, 0xdc);
    GT_MEMBER(u8, f2DC, 0x2dc);
};

GT_STRUCT(Object_0889CA80, 0x8) {
    GT_STRUCT_BEGIN(Object_0889CA80, 0x8)
    GT_MEMBER(Ptr<Object_088737EC>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BACAE8>, control, 0x4);
};

GT_STRUCT(Object_0889CA80_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0889CA80_1, 0x4)
    GT_MEMBER(Ptr<Object_0889CA80_table>, table, 0x0);
};

GT_STRUCT(Object_0889CA80_table, 0x108) {
    GT_STRUCT_BEGIN(Object_0889CA80_table, 0x108)
    GT_MEMBER(u32, fFC, 0xfc);
    GT_MEMBER(u32, f104, 0x104);
};

GT_STRUCT(Object_0889D240, 0x78) {
    GT_STRUCT_BEGIN(Object_0889D240, 0x78)
    GT_MEMBER(u32, flags, 0x0);
    GT_MEMBER(float, point_x, 0x60);
    GT_MEMBER(float, point_y, 0x64);
    GT_MEMBER(float, point_z, 0x68);
    GT_MEMBER(float, other_point_x, 0x6c);
    GT_MEMBER(float, other_point_y, 0x70);
    GT_MEMBER(float, other_point_z, 0x74);
};

GT_STRUCT(Object_0889D2A0, 0x3) {
    GT_STRUCT_BEGIN(Object_0889D2A0, 0x3)
    GT_MEMBER(u8, f2, 0x2);
};

GT_STRUCT(Object_0889D30C, 0x67) {
    GT_STRUCT_BEGIN(Object_0889D30C, 0x67)
    GT_MEMBER(u8, red, 0x64);
    GT_MEMBER(u8, green, 0x65);
    GT_MEMBER(u8, blue, 0x66);
};

GT_STRUCT(Object_0889D30C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0889D30C_1, 0x4)
    GT_MEMBER(u8, red, 0x0);
    GT_MEMBER(u8, green, 0x1);
    GT_MEMBER(u8, blue, 0x2);
    GT_MEMBER(u8, f3, 0x3);
};

GT_STRUCT(Object_0889D338, 0xa4) {
    GT_STRUCT_BEGIN(Object_0889D338, 0xa4)
    GT_MEMBER(Ptr<Object_0889D338_node>, node, 0x50);
    GT_MEMBER(u32, count, 0x98);
    GT_MEMBER(Ptr<Object_0889D338_slot>, slot_table, 0x9c);
    GT_MEMBER(Ptr<Object_0889D338_cursor>, cursor_list, 0xa0);
};

GT_STRUCT(Object_0889D338_chain, 0x24) {
    GT_STRUCT_BEGIN(Object_0889D338_chain, 0x24)
    GT_MEMBER(u32, last, 0x20);
};

GT_STRUCT(Object_0889D338_cursor, 0x8) {
    GT_STRUCT_BEGIN(Object_0889D338_cursor, 0x8)
    GT_MEMBER(u32, count, 0x0);
    GT_MEMBER(Ptr<Object_0889D338_head>, head, 0x4);
};

GT_STRUCT(Object_0889D338_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_0889D338_entry, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0889D338_entry_v2, 0x8) {
    GT_STRUCT_BEGIN(Object_0889D338_entry_v2, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0889D338_head, 0x4) {
    GT_STRUCT_BEGIN(Object_0889D338_head, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0889D338_node, 0xf0) {
    GT_STRUCT_BEGIN(Object_0889D338_node, 0xf0)
    GT_MEMBER(Ptr<Object_0889D338_chain>, inner_chain, 0xec);
};

GT_STRUCT(Object_0889D338_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_0889D338_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0889D610, 0x18) {
    GT_STRUCT_BEGIN(Object_0889D610, 0x18)
    GT_MEMBER(Ptr<Object_0889D610>, base, 0x4);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_0889D6B8, 0x4) {
    GT_STRUCT_BEGIN(Object_0889D6B8, 0x4)
    GT_MEMBER(Ptr<Object_0889D6B8_self>, self, 0x0);
};

GT_STRUCT(Object_0889D6B8_self, 0x34) {
    GT_STRUCT_BEGIN(Object_0889D6B8_self, 0x34)
    GT_MEMBER(Ptr<Object_0889D6B8_slot>, slots, 0x28);
    GT_MEMBER(u32, slot_count, 0x30);
};

GT_STRUCT(Object_0889D6B8_slot, 0x8) {
    GT_STRUCT_BEGIN(Object_0889D6B8_slot, 0x8)
    GT_MEMBER(u32, handler_argument, 0x0);
    GT_MEMBER(u32, handler, 0x4);
};

GT_STRUCT(Object_0889D8A0, 0x8) {
    GT_STRUCT_BEGIN(Object_0889D8A0, 0x8)
    GT_MEMBER(Ptr<Object_0889D8A0_object>, f0, 0x0);
    GT_MEMBER(Ptr<u32>, holder, 0x4);
};

GT_STRUCT(Object_0889D8A0_object, 0x118) {
    GT_STRUCT_BEGIN(Object_0889D8A0_object, 0x118)
    GT_MEMBER(Object_08ACD7F4_1, channel, 0x0);
};

GT_STRUCT(Object_0889D8A0_slot, 0x8) {
    GT_STRUCT_BEGIN(Object_0889D8A0_slot, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0889D910, 0x4) {
    GT_STRUCT_BEGIN(Object_0889D910, 0x4)
    GT_MEMBER(Ptr<Object_0889D910_object>, f0, 0x0);
};

GT_STRUCT(Object_0889D910_object, 0x34) {
    GT_STRUCT_BEGIN(Object_0889D910_object, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_0889D940, 0x8) {
    GT_STRUCT_BEGIN(Object_0889D940, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, helper, 0x4);
};

GT_STRUCT(Object_0889D984, 0x8) {
    GT_STRUCT_BEGIN(Object_0889D984, 0x8)
    GT_MEMBER(Ptr<Object_0889D984_object>, f0, 0x0);
    GT_MEMBER(u32, locked_callback_list, 0x4);
};

GT_STRUCT(Object_0889D984_object, 0x118) {
    GT_STRUCT_BEGIN(Object_0889D984_object, 0x118)
    GT_MEMBER(Object_08ACD7F4_1, mutex, 0x0);
};

GT_STRUCT(Object_0889DB2C, 0x48) {
    GT_STRUCT_BEGIN(Object_0889DB2C, 0x48)
    GT_MEMBER(Ptr<Object_08B8EB80_table>, method_table, 0x0);
    GT_MEMBER(Object_0889C2C0_5, f24, 0x24);
    GT_MEMBER(Object_08899E34, f28, 0x28);
    GT_MEMBER(Object_0891126C, view, 0x30);
    GT_MEMBER(Vector4, vector, 0x38);
};

GT_STRUCT(Object_0889DB3C_1, 0x20) {
    GT_STRUCT_BEGIN(Object_0889DB3C_1, 0x20)
    GT_MEMBER(float, f1C, 0x1c);
};

GT_STRUCT(Object_0889DBAC_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0889DBAC_2, 0x4)
    GT_MEMBER(Ptr<Object_0889DBAC_2_0>, f0, 0x0);
};

GT_STRUCT(Object_0889DBAC_2_0, 0x34) {
    GT_STRUCT_BEGIN(Object_0889DBAC_2_0, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_0889DC3C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0889DC3C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0889DD0C, 0x0) {
    GT_STRUCT_BEGIN(Object_0889DD0C, 0x0)
};

GT_STRUCT(Object_0889DD64, 0x34) {
    GT_STRUCT_BEGIN(Object_0889DD64, 0x34)
    GT_MEMBER(Ptr<Object_0889E258_owner>, owner, 0x24);
    GT_MEMBER(Object_08899D60, f28, 0x28);
    GT_MEMBER(Object_08911780, f30, 0x30);
};

GT_STRUCT(Object_0889DD7C, 0x3770) {
    GT_STRUCT_BEGIN(Object_0889DD7C, 0x3770)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_0889DB2C, f4, 0x4);
    GT_MEMBER(Object_08B1BE30, requested_slot_list, 0x4c);
    GT_MEMBER(Object_0888233C_1[5], slots, 0x60);
    GT_MEMBER(Object_0886FA90, block, 0x3698);
};

GT_STRUCT(Object_0889DDE8_1, 0x10) {
    GT_STRUCT_BEGIN(Object_0889DDE8_1, 0x10)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, z, 0x8);
    GT_MEMBER(u32, w, 0xc);
};

GT_STRUCT(Object_0889DE44_1, 0x14) {
    GT_STRUCT_BEGIN(Object_0889DE44_1, 0x14)
    GT_MEMBER(Ptr<Object_08B1BE28>, f10, 0x10);
};

GT_STRUCT(Object_0889DE44_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0889DE44_2, 0x4)
    GT_MEMBER(Ptr<Object_088CDC48_vtable>, vtable, 0x0);
};

GT_STRUCT(Object_0889E258_1, 0x8) {
    GT_STRUCT_BEGIN(Object_0889E258_1, 0x8)
    GT_MEMBER(u32, raw, 0x0);
    GT_MEMBER(Ptr<Object_0889E258_control>, control, 0x4);
};

GT_STRUCT(Object_0889E258_control, 0xc) {
    GT_STRUCT_BEGIN(Object_0889E258_control, 0xc)
    GT_MEMBER(Ptr<Object_0889E258_second>, vtable, 0x0);
    GT_MEMBER(u32, use_count, 0x4);
    GT_MEMBER(u32, weak_count, 0x8);
};

GT_STRUCT(Object_0889E258_held, 0x4) {
    GT_STRUCT_BEGIN(Object_0889E258_held, 0x4)
    GT_MEMBER(Ptr<Object_0889E258_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_0889E258_owner, 0xf0) {
    GT_STRUCT_BEGIN(Object_0889E258_owner, 0xf0)
    GT_MEMBER(Object_08ACD404_1, recursive_lock, 0x0);
};

GT_STRUCT(Object_0889E258_second, 0x10) {
    GT_STRUCT_BEGIN(Object_0889E258_second, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, method, 0xc);
};

GT_STRUCT(Object_0889E258_slot, 0x8) {
    GT_STRUCT_BEGIN(Object_0889E258_slot, 0x8)
    GT_MEMBER(Ptr<Object_08BAD540>, node, 0x0);
    GT_MEMBER(Ptr<Object_0889E258_held>, held, 0x4);
};

GT_STRUCT(Object_0889E258_vtable, 0x4) {
    GT_STRUCT_BEGIN(Object_0889E258_vtable, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0889E534_1, 0x24) {
    GT_STRUCT_BEGIN(Object_0889E534_1, 0x24)
    GT_MEMBER(Ptr<Object_08B1BE38>, f10, 0x10);
    GT_MEMBER(float, weight, 0x20);
};

GT_STRUCT(Object_0889E534_entry_destroy, 0x4) {
    GT_STRUCT_BEGIN(Object_0889E534_entry_destroy, 0x4)
    GT_MEMBER(Ptr<Object_0889E534_table>, f0, 0x0);
};

GT_STRUCT(Object_0889E534_from, 0x1c) {
    GT_STRUCT_BEGIN(Object_0889E534_from, 0x1c)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_0889E534_from_v2, 0x14) {
    GT_STRUCT_BEGIN(Object_0889E534_from_v2, 0x14)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_0889E534_table, 0x4) {
    GT_STRUCT_BEGIN(Object_0889E534_table, 0x4)
    GT_MEMBER(u32, method, 0x0);
};

GT_STRUCT(Object_0889E6E8, 0x38) {
    GT_STRUCT_BEGIN(Object_0889E6E8, 0x38)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_0889E6E8_24>, f24, 0x24);
    GT_MEMBER(Object_08899E34, f28, 0x28);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_0889E6E8_24, 0xf0) {
    GT_STRUCT_BEGIN(Object_0889E6E8_24, 0xf0)
    GT_MEMBER(Object_08ACD404_1, f0, 0x0);
};

GT_STRUCT(Object_0889ED00_counted, 0xc) {
    GT_STRUCT_BEGIN(Object_0889ED00_counted, 0xc)
    GT_MEMBER(Ptr<Object_0889ED00_counted_0>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0889ED00_counted_0, 0x10) {
    GT_STRUCT_BEGIN(Object_0889ED00_counted_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0889ED00_first, 0x4) {
    GT_STRUCT_BEGIN(Object_0889ED00_first, 0x4)
    GT_MEMBER(Ptr<Object_0889ED00_first_0>, method_table, 0x0);
};

GT_STRUCT(Object_0889ED00_first_0, 0xc) {
    GT_STRUCT_BEGIN(Object_0889ED00_first_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0889ED00_listener, 0x4) {
    GT_STRUCT_BEGIN(Object_0889ED00_listener, 0x4)
    GT_MEMBER(Ptr<u32>, callback, 0x0);
};

GT_STRUCT(Object_0889ED00_pending, 0x4) {
    GT_STRUCT_BEGIN(Object_0889ED00_pending, 0x4)
    GT_MEMBER(Ptr<u32>, callback, 0x0);
};

GT_STRUCT(Object_0889ED00_record, 0xf0) {
    GT_STRUCT_BEGIN(Object_0889ED00_record, 0xf0)
    GT_MEMBER(Object_08ACD404_1, recursive_lock, 0x0);
};

GT_STRUCT(Object_0889FCE8_1, 0xc) {
    GT_STRUCT_BEGIN(Object_0889FCE8_1, 0xc)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, z, 0x8);
};

GT_STRUCT(Object_0889FCE8_2, 0xc) {
    GT_STRUCT_BEGIN(Object_0889FCE8_2, 0xc)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, z, 0x8);
};

GT_STRUCT(Object_0889FF48_first, 0xbc) {
    GT_STRUCT_BEGIN(Object_0889FF48_first, 0xbc)
    GT_MEMBER(float, fB8, 0xb8);
};

GT_STRUCT(Object_0889FF48_second, 0xbc) {
    GT_STRUCT_BEGIN(Object_0889FF48_second, 0xbc)
    GT_MEMBER(float, fB8, 0xb8);
};

GT_STRUCT(Object_0889FFDC_1, 0x18) {
    GT_STRUCT_BEGIN(Object_0889FFDC_1, 0x18)
    GT_MEMBER(float, sum_0, 0x0);
    GT_MEMBER(float, sum_1, 0x4);
    GT_MEMBER(float, sum_2, 0x8);
    GT_MEMBER(float, sum_3, 0xc);
    GT_MEMBER(float, sum_4, 0x10);
    GT_MEMBER(float, sum_5, 0x14);
};

GT_STRUCT(World, 0x3cc) {
    GT_STRUCT_BEGIN(World, 0x3cc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08BDFFB0>, elements, 0x4);
    GT_MEMBER(u32, car_slot_count, 0x8);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(Ptr<Object_08898FF8>, manager, 0x10);
    GT_MEMBER(Ptr<Object_088AF0B0>, listener, 0x14);
    GT_MEMBER(Ptr<Object_088AF0F8>, recorder, 0x18);
    GT_MEMBER(Ptr<Object_088A11F8>, handler, 0x1c);
    GT_MEMBER(u32, remaining_count, 0x20);
    GT_MEMBER(u32, rolling_average, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32[12], sample_buffer, 0x2c);
    GT_MEMBER(u32, position, 0x5c);
    GT_MEMBER(Object_0895E63C, wheel_record, 0x64);
    GT_MEMBER(u32, mode, 0xdc);
    GT_MEMBER(Object_089426C4_5, parameters_and_tables, 0xe0);
    GT_MEMBER(float, f3A8, 0x3a8);
    GT_MEMBER(float, quadratic, 0x3ac);
    GT_MEMBER(float, linear, 0x3b0);
    GT_MEMBER(float, multiplier, 0x3b4);
    GT_MEMBER(float[2], axle_blend, 0x3b8);
    GT_MEMBER(float[2], steer_factor, 0x3c0);
    GT_MEMBER(float, full_value, 0x3c8);
};

}  // namespace gt::game
