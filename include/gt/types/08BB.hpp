// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08BB0C58_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB0C58_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BB0C78_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB0C78_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BB0C98_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB0C98_1, 0x4)
    GT_MEMBER(u32[1], pointers, 0x0);
};

GT_STRUCT(Object_08BB0C98_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08BB0C98_2, 0x8)
    GT_MEMBER(u32, function, 0x0);
    GT_MEMBER(u32, adjust, 0x4);
};

GT_STRUCT(Object_08BB0C98_receiver, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB0C98_receiver, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08BB0D40_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08BB0D40_2, 0x8)
    GT_MEMBER(u32, function, 0x0);
    GT_MEMBER(u32, stride, 0x4);
};

GT_STRUCT(Object_08BB0D40_object, 0x400) {
    GT_STRUCT_BEGIN(Object_08BB0D40_object, 0x400)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BB0DF4_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08BB0DF4_2, 0x8)
    GT_MEMBER(u32[2], f0, 0x0);
};

GT_STRUCT(Object_08BB0DF4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB0DF4_3, 0x4)
    GT_MEMBER(u32, expected_value, 0x0);
};

GT_STRUCT(Object_08BB0F28, 0xc) {
    GT_STRUCT_BEGIN(Object_08BB0F28, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08BB0F28_3, 0xc) {
    GT_STRUCT_BEGIN(Object_08BB0F28_3, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08BB1314_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB1314_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BB1324, 0x28) {
    GT_STRUCT_BEGIN(Object_08BB1324, 0x28)
    GT_MEMBER(Ptr<u8>, end, 0x0);
    GT_MEMBER(Ptr<u8>, begin, 0x4);
    GT_MEMBER(u32, sentinel, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08BB13D4, 0x28) {
    GT_STRUCT_BEGIN(Object_08BB13D4, 0x28)
    GT_MEMBER(u32, begin, 0x0);
    GT_MEMBER(Ptr<Object_08BB1314_1>, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
    GT_MEMBER(Ptr<Object_08BB1544_name>, name, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(Ptr<Object_08BB1544_name>, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08BB13D4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB13D4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BB13D4_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB13D4_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BB13D4_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB13D4_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BB1544_name_4, 0x8) {
    GT_STRUCT_BEGIN(Object_08BB1544_name_4, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BB1544_name_18, 0x8) {
    GT_STRUCT_BEGIN(Object_08BB1544_name_18, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BB1544_name, 0x20) {
    GT_STRUCT_BEGIN(Object_08BB1544_name, 0x20)
    GT_MEMBER(Ptr<Object_08BB1544_name>, next_block, 0x0);
    GT_MEMBER(Object_08BB1544_name_4[2], entries, 0x4);
    GT_MEMBER(Object_08BB1544_name_18[1], f18, 0x18);
};

GT_STRUCT(Object_08BB16EC_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB16EC_2, 0x4)
    GT_MEMBER(u32, fill_value, 0x0);
};

GT_STRUCT(Object_08BB1758, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB1758, 0x4)
    GT_MEMBER(Ptr<Object_08BB1758_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08BB1758_vtable, 0x24) {
    GT_STRUCT_BEGIN(Object_08BB1758_vtable, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08BB191C, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB191C, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BB1B40, 0x14) {
    GT_STRUCT_BEGIN(Object_08BB1B40, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BB1B8C, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB1B8C, 0x4)
    GT_MEMBER(Ptr<Object_08BB3B64_copy>, f0, 0x0);
};

GT_STRUCT(Object_08BB1B9C, 0x8) {
    GT_STRUCT_BEGIN(Object_08BB1B9C, 0x8)
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_08BB1C2C, 0x8) {
    GT_STRUCT_BEGIN(Object_08BB1C2C, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BB1CDC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB1CDC_1, 0x4)
    GT_MEMBER(Ptr<Object_08BB3B64_copy>, f0, 0x0);
};

GT_STRUCT(Object_08BB1D0C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB1D0C_2, 0x4)
    GT_MEMBER(u32, key, 0x0);
};

GT_STRUCT(Object_08BB1D9C_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB1D9C_result, 0x4)
    GT_MEMBER(Ptr<Object_08BB43C8_item>, item, 0x0);
};

GT_STRUCT(Object_08BB1D9C_slot_found_at_, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB1D9C_slot_found_at_, 0x4)
    GT_MEMBER(Ptr<Object_08BB1D9C_slot_found_at__0>, f0, 0x0);
};

GT_STRUCT(Object_08BB1D9C_slot_found_at__0, 0x10) {
    GT_STRUCT_BEGIN(Object_08BB1D9C_slot_found_at__0, 0x10)
    GT_MEMBER(Ptr<u16>, fC, 0xc);
};

GT_STRUCT(Object_08BB1FF0, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB1FF0, 0x4)
    GT_MEMBER(Ptr<Object_08BB1FF0_node>, node, 0x0);
};

GT_STRUCT(Object_08BB1FF0_node, 0x14) {
    GT_STRUCT_BEGIN(Object_08BB1FF0_node, 0x14)
    GT_MEMBER(Ptr<Object_08BB1FF0_second>, next, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BB1FF0_second, 0x14) {
    GT_STRUCT_BEGIN(Object_08BB1FF0_second, 0x14)
    GT_MEMBER(Ptr<Object_08BB1FF0_third>, next, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BB1FF0_third, 0x14) {
    GT_STRUCT_BEGIN(Object_08BB1FF0_third, 0x14)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BB2340_next_free, 0x14) {
    GT_STRUCT_BEGIN(Object_08BB2340_next_free, 0x14)
    GT_MEMBER(Ptr<Object_08BB2340_next_free>, next_free, 0x0);
    GT_MEMBER(Ptr<Object_08BB2340_next_free_v2>, payload, 0xc);
    GT_MEMBER(u32, reference_count, 0x10);
};

GT_STRUCT(Object_08BB2340_next_free_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB2340_next_free_v2, 0x4)
    GT_MEMBER(Ptr<Object_08BB2340_next_free_v2>, f0, 0x0);
};

GT_STRUCT(Object_08BB2340_object_head, 0x20) {
    GT_STRUCT_BEGIN(Object_08BB2340_object_head, 0x20)
    GT_MEMBER(Ptr<Object_08BB2340_next_free>, free_list_head, 0xc);
    GT_MEMBER(u32, used_count, 0x1c);
};

GT_STRUCT(Object_08BB2340_payload_head, 0x20) {
    GT_STRUCT_BEGIN(Object_08BB2340_payload_head, 0x20)
    GT_MEMBER(Ptr<Object_08BB2340_next_free_v2>, free_list_head, 0xc);
    GT_MEMBER(u32, used_count, 0x1c);
};

GT_STRUCT(Object_08BB24B0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB24B0_1, 0x4)
    GT_MEMBER(Ptr<Object_08BB43C8_item>, item, 0x0);
};

GT_STRUCT(Object_08BB2620, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB2620, 0x4)
    GT_MEMBER(Ptr<Object_08BB2620_object>, f0, 0x0);
};

GT_STRUCT(Object_08BB2620_object, 0x14) {
    GT_STRUCT_BEGIN(Object_08BB2620_object, 0x14)
    GT_MEMBER(u32, reference_count, 0x10);
};

GT_STRUCT(Object_08BB2660, 0x10) {
    GT_STRUCT_BEGIN(Object_08BB2660, 0x10)
    GT_MEMBER(Ptr<Object_08BB2660_head>, head, 0x0);
    GT_MEMBER(Ptr<u16>, trail_path, 0xc);
};

GT_STRUCT(Object_08BB2660_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB2660_1, 0x4)
    GT_MEMBER(Ptr<Object_08BB2660_head>, handle, 0x0);
};

GT_STRUCT(Object_08BB2660_entry, 0x20) {
    GT_STRUCT_BEGIN(Object_08BB2660_entry, 0x20)
    GT_MEMBER(Ptr<Object_08BB2660_head>, next, 0xc);
    GT_MEMBER(u32, type, 0x10);
    GT_MEMBER(u32, count, 0x1c);
};

GT_STRUCT(Object_08BB2660_given, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB2660_given, 0x4)
    GT_MEMBER(Ptr<Object_08BB2660_entry>, f0, 0x0);
};

GT_STRUCT(Object_08BB2660_given_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB2660_given_v2, 0x4)
    GT_MEMBER(Ptr<Object_08BB2660_entry>, f0, 0x0);
};

GT_STRUCT(Object_08BB2660_head, 0x14) {
    GT_STRUCT_BEGIN(Object_08BB2660_head, 0x14)
    GT_MEMBER(Ptr<Object_08BB2660_head>, next, 0x0);
    GT_MEMBER(Ptr<Object_08BB2660_head>, previous, 0xc);
    GT_MEMBER(u32, use_count, 0x10);
};

GT_STRUCT(Object_08BB27BC_element, 0x14) {
    GT_STRUCT_BEGIN(Object_08BB27BC_element, 0x14)
    GT_MEMBER(u32, reference_count, 0x10);
};

GT_STRUCT(Object_08BB295C, 0x14) {
    GT_STRUCT_BEGIN(Object_08BB295C, 0x14)
    GT_MEMBER(Ptr<Object_08BB295C_element>, element, 0x10);
};

GT_STRUCT(Object_08BB295C_element, 0x14) {
    GT_STRUCT_BEGIN(Object_08BB295C_element, 0x14)
    GT_MEMBER(u32, reference_count, 0x10);
};

GT_STRUCT(Object_08BB2B00, 0x8) {
    GT_STRUCT_BEGIN(Object_08BB2B00, 0x8)
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_08BB2B00_given, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB2B00_given, 0x4)
    GT_MEMBER(Ptr<Object_08BB2660_entry>, f0, 0x0);
};

GT_STRUCT(Object_08BB2B00_given_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB2B00_given_v2, 0x4)
    GT_MEMBER(Ptr<Object_08BB2660_entry>, f0, 0x0);
};

GT_STRUCT(Object_08BB2B00_node, 0x14) {
    GT_STRUCT_BEGIN(Object_08BB2B00_node, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BB2B00_owner, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB2B00_owner, 0x4)
    GT_MEMBER(Ptr<Object_08BB2660_entry>, f0, 0x0);
};

GT_STRUCT(Object_08BB2CFC, 0x34) {
    GT_STRUCT_BEGIN(Object_08BB2CFC, 0x34)
    GT_MEMBER(Object_08BB295C, f4, 0x4);
    GT_MEMBER(Object_08BB2B00, counted_pointers, 0x18);
    GT_MEMBER(Ptr<Object_08BB2FB4_record>, record, 0x28);
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08BB2CFC_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08BB2CFC_1, 0x14)
    GT_MEMBER(Ptr<Object_08BB2CFC_1>, left, 0x8);
    GT_MEMBER(Ptr<Object_08BB2CFC_1>, right, 0xc);
    GT_MEMBER(Ptr<Object_08BB2CFC_payload>, payload, 0x10);
};

GT_STRUCT(Object_08BB2CFC_payload, 0x14) {
    GT_STRUCT_BEGIN(Object_08BB2CFC_payload, 0x14)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, reference_count, 0x10);
};

GT_STRUCT(Object_08BB2FB4_record, 0x14) {
    GT_STRUCT_BEGIN(Object_08BB2FB4_record, 0x14)
    GT_MEMBER(u32, reference_count, 0x10);
};

GT_STRUCT(Object_08BB3490, 0x8) {
    GT_STRUCT_BEGIN(Object_08BB3490, 0x8)
    GT_MEMBER(Ptr<Object_08BB3490_after>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BB3490_after, 0x8) {
    GT_STRUCT_BEGIN(Object_08BB3490_after, 0x8)
    GT_MEMBER(Ptr<Object_08BB3490_after>, next, 0x0);
    GT_MEMBER(u32, size, 0x4);
};

GT_STRUCT(Object_08BB35FC, 0xc) {
    GT_STRUCT_BEGIN(Object_08BB35FC, 0xc)
    GT_MEMBER(Ptr<Object_08BB3AE4_result>, begin, 0x0);
    GT_MEMBER(Ptr<Object_08BB3AE4_end>, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_08BB35FC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB35FC_1, 0x4)
    GT_MEMBER(Ptr<Object_08BB3B64_copy>, f0, 0x0);
};

GT_STRUCT(Object_08BB35FC_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB35FC_2, 0x4)
    GT_MEMBER(Ptr<Object_08BB3B64_copy>, f0, 0x0);
};

GT_STRUCT(Object_08BB3AE4_end, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB3AE4_end, 0x4)
    GT_MEMBER(Ptr<Object_08BB3B64_copy>, f0, 0x0);
};

GT_STRUCT(Object_08BB3AE4_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB3AE4_result, 0x4)
    GT_MEMBER(Ptr<Object_08BB2660_entry>, f0, 0x0);
};

GT_STRUCT(Object_08BB3B64, 0x3c) {
    GT_STRUCT_BEGIN(Object_08BB3B64, 0x3c)
    GT_MEMBER(Ptr<Object_08BB1B8C>, begin, 0x0);
    GT_MEMBER(Ptr<Object_08BB1CDC_1>, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
    GT_MEMBER(Ptr<Object_08BB3B64_copy>, record_copy, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, element_size, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(Object_08BB35FC, map, 0x24);
    GT_MEMBER(Ptr<Object_08BB3B64>, pool, 0x30);
    GT_MEMBER(Ptr<Object_08BB2660_entry>, entry, 0x34);
    GT_MEMBER(u32, default_element_size, 0x38);
};

GT_STRUCT(Object_08BB3B64_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB3B64_2, 0x4)
    GT_MEMBER(Ptr<Object_08BB3B64_copy>, copy, 0x0);
};

GT_STRUCT(Object_08BB3B64_copy, 0x24) {
    GT_STRUCT_BEGIN(Object_08BB3B64_copy, 0x24)
    GT_MEMBER(Ptr<Object_08BB3B64_copy>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08BB6D50_current_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB6D50_current_slot, 0x4)
    GT_MEMBER(Ptr<Object_08BB6D50_current_slot_0>, f0, 0x0);
};

GT_STRUCT(Object_08BB404C, 0x1d0) {
    GT_STRUCT_BEGIN(Object_08BB404C, 0x1d0)
    GT_MEMBER(Object_08B5F174, header, 0x4);
    GT_MEMBER(Object_08BB6D50_current_slot, current_slot, 0x28);
    GT_MEMBER(Object_088B5DA4, f34, 0x34);
};

GT_STRUCT(Object_08BB404C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB404C_3, 0x4)
    GT_MEMBER(Ptr<Object_08BB404C_key_value>, key_value, 0x0);
};

GT_STRUCT(Object_08BB404C_key_value, 0x14) {
    GT_STRUCT_BEGIN(Object_08BB404C_key_value, 0x14)
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(u32, reference_count, 0x10);
};

GT_STRUCT(Object_08BB43C8, 0xc) {
    GT_STRUCT_BEGIN(Object_08BB43C8, 0xc)
    GT_MEMBER(Ptr<u32>, begin, 0x0);
    GT_MEMBER(Ptr<Object_08BB24B0_1>, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_08BB43C8_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB43C8_2, 0x4)
    GT_MEMBER(Ptr<Object_08BB43C8_item>, item, 0x0);
};

GT_STRUCT(Object_08BB43C8_cursor, 0x8) {
    GT_STRUCT_BEGIN(Object_08BB43C8_cursor, 0x8)
    GT_MEMBER(Ptr<Object_08BB43C8_item>, item, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_08BB43C8_item, 0x14) {
    GT_STRUCT_BEGIN(Object_08BB43C8_item, 0x14)
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, reference_count, 0x10);
};

GT_STRUCT(Object_08BB43C8_moved, 0x14) {
    GT_STRUCT_BEGIN(Object_08BB43C8_moved, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BB4C74, 0xc) {
    GT_STRUCT_BEGIN(Object_08BB4C74, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BB4C74_1>, end, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08BB4C74_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB4C74_1, 0x4)
    GT_MEMBER(Ptr<Object_08BB5D50_block>, block, 0x0);
};

GT_STRUCT(Object_08BB4C74_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB4C74_2, 0x4)
    GT_MEMBER(Ptr<Object_08BB5D50_block>, f0, 0x0);
};

GT_STRUCT(Object_08BB515C, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB515C, 0x4)
    GT_MEMBER(Ptr<Object_08BB515C_record>, f0, 0x0);
};

GT_STRUCT(Object_08BB515C_created, 0x24) {
    GT_STRUCT_BEGIN(Object_08BB515C_created, 0x24)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08BB515C_found, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB515C_found, 0x4)
    GT_MEMBER(Ptr<Object_08BB3B64>, pool, 0x0);
};

GT_STRUCT(Object_08BB515C_record, 0x14) {
    GT_STRUCT_BEGIN(Object_08BB515C_record, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BB515C_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB515C_slot, 0x4)
    GT_MEMBER(Ptr<Object_08BB3B64>, pool, 0x0);
};

GT_STRUCT(Object_08BB5D50_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB5D50_1, 0x4)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_08BB5D50_block, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB5D50_block, 0x4)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_08BB5D50_found, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB5D50_found, 0x4)
    GT_MEMBER(Ptr<Object_08BB3B64>, record, 0x0);
};

GT_STRUCT(Object_08BB6BFC_block, 0x8) {
    GT_STRUCT_BEGIN(Object_08BB6BFC_block, 0x8)
    GT_MEMBER(Ptr<Object_08BB6BFC_block>, next, 0x0);
    GT_MEMBER(u32, size, 0x4);
};

GT_STRUCT(Object_08BB6BFC_state, 0x28) {
    GT_STRUCT_BEGIN(Object_08BB6BFC_state, 0x28)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08BB6BFC_block>, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(Ptr<Object_08BB6BFC_block>, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08BB6D50_current_slot_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08BB6D50_current_slot_0, 0x10)
    GT_MEMBER(Ptr<Object_088B859C_2>, fC, 0xc);
};

GT_STRUCT(Object_08BB6D50_end_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB6D50_end_slot, 0x4)
    GT_MEMBER(u32, vector_end, 0x0);
};

GT_STRUCT(Object_08BB6D50_end_slot_after, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB6D50_end_slot_after, 0x4)
    GT_MEMBER(u32, end, 0x0);
};

GT_STRUCT(Object_08BB6D50_node, 0x14) {
    GT_STRUCT_BEGIN(Object_08BB6D50_node, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BB6D50_object, 0x10) {
    GT_STRUCT_BEGIN(Object_08BB6D50_object, 0x10)
    GT_MEMBER(Ptr<Object_08BB6D50_parent>, f0, 0x0);
    GT_MEMBER(Ptr<Object_088B6C1C_2>, fC, 0xc);
};

GT_STRUCT(Object_08BB6D50_object_v2, 0x10) {
    GT_STRUCT_BEGIN(Object_08BB6D50_object_v2, 0x10)
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(Ptr<Object_088B6E08>, fC, 0xc);
};

GT_STRUCT(Object_08BB6D50_parent, 0x10) {
    GT_STRUCT_BEGIN(Object_08BB6D50_parent, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BB6D50_placed, 0x10) {
    GT_STRUCT_BEGIN(Object_08BB6D50_placed, 0x10)
    GT_MEMBER(float, score, 0x4);
    GT_MEMBER(float, total_score, 0x8);
    GT_MEMBER(Ptr<Object_088B6B48>, course_point, 0xc);
};

GT_STRUCT(Object_08BB6D50_removed, 0x14) {
    GT_STRUCT_BEGIN(Object_08BB6D50_removed, 0x14)
    GT_MEMBER(Ptr<Object_08BB43C8_item>, f10, 0x10);
};

GT_STRUCT(Object_08BB6D50_removed_v2, 0x14) {
    GT_STRUCT_BEGIN(Object_08BB6D50_removed_v2, 0x14)
    GT_MEMBER(Ptr<Object_08BB43C8_item>, f10, 0x10);
};

GT_STRUCT(Object_08BB6D50_slot_now, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB6D50_slot_now, 0x4)
    GT_MEMBER(Ptr<Object_08BB6D50_slot_now_0>, f0, 0x0);
};

GT_STRUCT(Object_08BB6D50_slot_now_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08BB6D50_slot_now_0, 0x10)
    GT_MEMBER(Ptr<Object_088B6B48_1>, fC, 0xc);
};

GT_STRUCT(Object_08BB6D50_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB6D50_target, 0x4)
    GT_MEMBER(Ptr<Object_08BB43C8_item>, item, 0x0);
};

GT_STRUCT(Object_08BB6D50_vector, 0x8) {
    GT_STRUCT_BEGIN(Object_08BB6D50_vector, 0x8)
    GT_MEMBER(u32, begin, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BB8500, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB8500, 0x4)
    GT_MEMBER(Ptr<u32>, method_table, 0x0);
};

GT_STRUCT(Object_08BB86E4, 0x3c) {
    GT_STRUCT_BEGIN(Object_08BB86E4, 0x3c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_088EEF20>, owner, 0x38);
};

GT_STRUCT(Object_08BB8760_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB8760_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BB890C_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB890C_result, 0x4)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_08BB8A38_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB8A38_2, 0x4)
    GT_MEMBER(u16[1], f0, 0x0);
    GT_MEMBER(s16, f2, 0x2);
};

GT_STRUCT(Object_08BB8A38_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB8A38_3, 0x4)
    GT_MEMBER(u32, index, 0x0);
};

GT_STRUCT(Object_08BB8C5C_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BB8C5C_1, 0x10)
    GT_MEMBER(u32, lower, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, upper, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BB8D54, 0x8) {
    GT_STRUCT_BEGIN(Object_08BB8D54, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BB8D60_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08BB8D60_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BB8E8C, 0x814) {
    GT_STRUCT_BEGIN(Object_08BB8E8C, 0x814)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, secondary_method_table, 0x408);
    GT_MEMBER(u32, tertiary_method_table, 0x810);
};

GT_STRUCT(Object_08BB8EAC_4, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB8EAC_4, 0x4)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_08BB8EAC, 0x828) {
    GT_STRUCT_BEGIN(Object_08BB8EAC, 0x828)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08BB8EAC_4[1], entries, 0x4);
    GT_MEMBER(u32, entry_count, 0x404);
    GT_MEMBER(u32, subobject_method_table, 0x408);
    GT_MEMBER(u32, f80C, 0x80c);
    GT_MEMBER(u32, secondary_method_table, 0x810);
    GT_MEMBER(u32, subobject, 0x814);
    GT_MEMBER(Ptr<Object_08BB8EAC>, self, 0x818);
    GT_MEMBER(u32, magic, 0x81c);
    GT_MEMBER(u32, f820, 0x820);
    GT_MEMBER(u8, f824, 0x824);
};

GT_STRUCT(Object_08BB8F14_vtable, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB8F14_vtable, 0x4)
    GT_MEMBER(u32, destroy, 0x0);
};

GT_STRUCT(Object_08BB9044_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB9044_1, 0x4)
    GT_MEMBER(Ptr<Object_08BB9044_table>, table, 0x0);
};

GT_STRUCT(Object_08BB9044_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08BB9044_table, 0xc)
    GT_MEMBER(u32, third_virtual_method, 0x8);
};

GT_STRUCT(Object_08BB93F4, 0x14) {
    GT_STRUCT_BEGIN(Object_08BB93F4, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BB93FC, 0x14) {
    GT_STRUCT_BEGIN(Object_08BB93FC, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BB940C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BB940C_1, 0x8)
    GT_MEMBER(u32, reference_count, 0x4);
};

GT_STRUCT(Object_08BB941C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BB941C_1, 0x8)
    GT_MEMBER(u32, reference_count, 0x4);
};

GT_STRUCT(Object_08BB9450_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08BB9450_1, 0x14)
    GT_MEMBER(u32, reference_count, 0x10);
};

GT_STRUCT(Object_08BB9460_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08BB9460_1, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BB9488_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BB9488_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BB9488_2, 0x10) {
    GT_STRUCT_BEGIN(Object_08BB9488_2, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BB95AC_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BB95AC_1, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BB9A54, 0x14) {
    GT_STRUCT_BEGIN(Object_08BB9A54, 0x14)
    GT_MEMBER(Ptr<Object_08BB9B04_table>, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BB9AA8, 0x8) {
    GT_STRUCT_BEGIN(Object_08BB9AA8, 0x8)
    GT_MEMBER(Ptr<Object_08BB9BB0_table>, method_table, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08BB9B04_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB9B04_1, 0x4)
    GT_MEMBER(Ptr<Object_08BB9A54>, f0, 0x0);
};

GT_STRUCT(Object_08BB9B04_2, 0x10) {
    GT_STRUCT_BEGIN(Object_08BB9B04_2, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BB9B04_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08BB9B04_table, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BB9BB0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB9BB0_1, 0x4)
    GT_MEMBER(Ptr<Object_08BB9AA8>, previous, 0x0);
};

GT_STRUCT(Object_08BB9BB0_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08BB9BB0_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BB9BB0_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08BB9BB0_table, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BBA134_item, 0x14) {
    GT_STRUCT_BEGIN(Object_08BBA134_item, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BBA268_item, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBA268_item, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BBA2F0_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BBA2F0_1, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BBA554, 0xc) {
    GT_STRUCT_BEGIN(Object_08BBA554, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08BBA564, 0x18) {
    GT_STRUCT_BEGIN(Object_08BBA564, 0x18)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, f14, 0x14);
};

GT_STRUCT(Object_08BBA570_2, 0x18) {
    GT_STRUCT_BEGIN(Object_08BBA570_2, 0x18)
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08BBA6AC, 0xc) {
    GT_STRUCT_BEGIN(Object_08BBA6AC, 0xc)
    GT_MEMBER(Ptr<Object_088FFFF8>, begin, 0x0);
    GT_MEMBER(Ptr<Object_08BBA69C_1>, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_08BBA578, 0x90) {
    GT_STRUCT_BEGIN(Object_08BBA578, 0x90)
    GT_MEMBER(Ptr<Object_08BBA578_0>, method_table, 0x0);
    GT_MEMBER(u32, method_table_2, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, helper, 0x10);
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(u32, method_table_3, 0x18);
    GT_MEMBER(Object_08BBA6AC[1], entries, 0x1c);
    GT_MEMBER(Object_08B1C2BC, group_entries, 0x40);
};

GT_STRUCT(Object_08BBA578_0, 0x30) {
    GT_STRUCT_BEGIN(Object_08BBA578_0, 0x30)
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_08BBA65C, 0x4) {
    GT_STRUCT_BEGIN(Object_08BBA65C, 0x4)
    GT_MEMBER(Ptr<u32>, method_table, 0x0);
};

GT_STRUCT(Object_08BBA65C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BBA65C_1, 0x4)
    GT_MEMBER(Ptr<Object_08BBA65C_vtable>, f0, 0x0);
};

GT_STRUCT(Object_08BBA65C_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_08BBA65C_vtable, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08BBA67C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BBA67C_1, 0x4)
    GT_MEMBER(Ptr<Object_08BBA67C_vtable>, vtable, 0x0);
};

GT_STRUCT(Object_08BBA67C_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_08BBA67C_vtable, 0xc)
    GT_MEMBER(u32, virtual_method, 0x8);
};

GT_STRUCT(Object_08BBA69C_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08BBA69C_1, 0x20)
    GT_MEMBER(u32[8], f0, 0x0);
};

GT_STRUCT(Object_08BBA8C0, 0x10) {
    GT_STRUCT_BEGIN(Object_08BBA8C0, 0x10)
    GT_MEMBER(u32, counted_list, 0xc);
};

GT_STRUCT(Object_08BBAA74, 0x10) {
    GT_STRUCT_BEGIN(Object_08BBAA74, 0x10)
    GT_MEMBER(Ptr<Object_088853F0_1>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08BBAA74_elements>, list, 0xc);
};

GT_STRUCT(Object_08BBAA74_box, 0x10) {
    GT_STRUCT_BEGIN(Object_08BBAA74_box, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BBAA74_elements, 0x4) {
    GT_STRUCT_BEGIN(Object_08BBAA74_elements, 0x4)
    GT_MEMBER(Ptr<Object_08BBAA74_elements_0>, vtable, 0x0);
};

GT_STRUCT(Object_08BBAA74_elements_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08BBAA74_elements_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BBAA74_record, 0x30) {
    GT_STRUCT_BEGIN(Object_08BBAA74_record, 0x30)
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, position_x, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
};

GT_STRUCT(Object_08BBAF7C_2, 0x10) {
    GT_STRUCT_BEGIN(Object_08BBAF7C_2, 0x10)
    GT_MEMBER(u16, count, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(Ptr<Object_08BBAF84_entry>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BBAF84_entry, 0x20) {
    GT_STRUCT_BEGIN(Object_08BBAF84_entry, 0x20)
    GT_MEMBER(u16, count, 0x1c);
};

GT_STRUCT(Object_08BBAF84_slot, 0x20) {
    GT_STRUCT_BEGIN(Object_08BBAF84_slot, 0x20)
    GT_MEMBER(Ptr<Object_08BBAF84_entry>, entry_array, 0x1c);
};

GT_STRUCT(Object_08BBB630, 0x18) {
    GT_STRUCT_BEGIN(Object_08BBB630, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, secondary_method_table, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, request_result, 0xc);
    GT_MEMBER(Ptr<Object_088F9888_1>, source, 0x10);
    GT_MEMBER(u8, f14, 0x14);
};

GT_STRUCT(Object_08BBB694, 0x4) {
    GT_STRUCT_BEGIN(Object_08BBB694, 0x4)
    GT_MEMBER(u16, flags, 0x2);
};

GT_STRUCT(Object_08BBB6C8, 0x4) {
    GT_STRUCT_BEGIN(Object_08BBB6C8, 0x4)
    GT_MEMBER(Ptr<u32>, method_table, 0x0);
};

GT_STRUCT(Object_08BBB6C8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BBB6C8_1, 0x4)
    GT_MEMBER(Ptr<Object_08BBB6C8_1_0>, f0, 0x0);
};

GT_STRUCT(Object_08BBB6C8_1_0, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBB6C8_1_0, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BBB848_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08BBB848_result, 0x4)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_08BBB6E8, 0x4) {
    GT_STRUCT_BEGIN(Object_08BBB6E8, 0x4)
    GT_MEMBER(Object_08BBB848_result[1], pairs, 0x0);
};

GT_STRUCT(Object_08BBB6F8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BBB6F8_1, 0x4)
    GT_MEMBER(Object_08BBB6E8[1], records, 0x0);
};

GT_STRUCT(Object_08BBB6F8_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08BBB6F8_2, 0x4)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_08BBB790_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08BBB790_0, 0x4)
    GT_MEMBER(s16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_08BBBC8C_in, 0x4) {
    GT_STRUCT_BEGIN(Object_08BBBC8C_in, 0x4)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_08BBB790, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBB790, 0x8)
    GT_MEMBER(Object_08BBB790_0[1], f0, 0x0);
    GT_MEMBER(Object_08BBBC8C_in, f4, 0x4);
};

GT_STRUCT(Object_08BBB790_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBB790_2, 0x8)
    GT_MEMBER(u32, function, 0x0);
    GT_MEMBER(u32, span, 0x4);
};

GT_STRUCT(Object_08BBB790_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08BBB790_slot, 0x4)
    GT_MEMBER(u32, base_offset, 0x0);
};

GT_STRUCT(Object_08BBB988, 0x20) {
    GT_STRUCT_BEGIN(Object_08BBB988, 0x20)
    GT_MEMBER(Ptr<Object_08889D4C_1>, head, 0x0);
    GT_MEMBER(Object_088FA08C_first, first_list, 0x4);
    GT_MEMBER(Object_088FA08C_second, second_list, 0x10);
    GT_MEMBER(Ptr<Object_08889BB4>, f1C, 0x1c);
};

GT_STRUCT(Object_08BBB988_2, 0x18) {
    GT_STRUCT_BEGIN(Object_08BBB988_2, 0x18)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(Ptr<Object_08BBB988_object>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, flagged_pointer, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08BBB988_object, 0xe4) {
    GT_STRUCT_BEGIN(Object_08BBB988_object, 0xe4)
    GT_MEMBER(u16, flags, 0xe2);
};

GT_STRUCT(Object_08BBBA44_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08BBBA44_2, 0x4)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_08BBBA44_from, 0x4) {
    GT_STRUCT_BEGIN(Object_08BBBA44_from, 0x4)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_08BBBA44_middle, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBBA44_middle, 0x8)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(Object_08BBB6E8, pair_range, 0x4);
};

GT_STRUCT(Object_08BBBA44_to, 0x4) {
    GT_STRUCT_BEGIN(Object_08BBBA44_to, 0x4)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_08BBBBF0_2, 0x10) {
    GT_STRUCT_BEGIN(Object_08BBBBF0_2, 0x10)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(Ptr<Object_08BBBBF0_entry>, entry, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, flagged_pointer, 0xc);
};

GT_STRUCT(Object_08BBBBF0_entry, 0xe4) {
    GT_STRUCT_BEGIN(Object_08BBBBF0_entry, 0xe4)
    GT_MEMBER(u16, flags, 0xe2);
};

GT_STRUCT(Object_08BBBFC4, 0x14) {
    GT_STRUCT_BEGIN(Object_08BBBFC4, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BBC024, 0xc) {
    GT_STRUCT_BEGIN(Object_08BBC024, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, second_method_table, 0x4);
    GT_MEMBER(u32, third_method_table, 0x8);
};

GT_STRUCT(Object_08BBC08C, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBC08C, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BBC0E4_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08BBC0E4_1, 0xc)
    GT_MEMBER(u32, reference_count, 0x8);
};

GT_STRUCT(Object_08BBC0F4_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08BBC0F4_1, 0xc)
    GT_MEMBER(u32, reference_count, 0x8);
};

GT_STRUCT(Object_08BBC11C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBC11C_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BBC11C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBC11C_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BBC130_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08BBC130_1, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08BBC140_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08BBC140_1, 0xc)
    GT_MEMBER(u32, reference_count, 0x8);
};

GT_STRUCT(Object_08BBC168_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBC168_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BBC168_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBC168_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BBC17C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBC17C_1, 0x8)
    GT_MEMBER(u32, reference_count, 0x4);
};

GT_STRUCT(Object_08BBC18C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBC18C_1, 0x8)
    GT_MEMBER(u32, reference_count, 0x4);
};

GT_STRUCT(Object_08BBC1B4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BBC1B4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BBC1B4_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08BBC1B4_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BBC1C0_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBC1C0_1, 0x8)
    GT_MEMBER(u32, reference_count, 0x4);
};

GT_STRUCT(Object_08BBC1D0_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBC1D0_1, 0x8)
    GT_MEMBER(u32, reference_count, 0x4);
};

GT_STRUCT(Object_08BBC204_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBC204_1, 0x8)
    GT_MEMBER(u32, reference_count, 0x4);
};

GT_STRUCT(Object_08BBC214_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBC214_1, 0x8)
    GT_MEMBER(u32, reference_count, 0x4);
};

GT_STRUCT(Object_08BBC248_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBC248_1, 0x8)
    GT_MEMBER(u32, reference_count, 0x4);
};

GT_STRUCT(Object_08BBC258_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBC258_1, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BBC28C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBC28C_1, 0x8)
    GT_MEMBER(u32, reference_count, 0x4);
};

GT_STRUCT(Object_08BBC29C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBC29C_1, 0x8)
    GT_MEMBER(u32, reference_count, 0x4);
};

GT_STRUCT(Object_08BBC2D0_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBC2D0_1, 0x8)
    GT_MEMBER(u32, reference_count, 0x4);
};

GT_STRUCT(Object_08BBC2E0_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBC2E0_1, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BBC314_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBC314_1, 0x8)
    GT_MEMBER(u32, reference_count, 0x4);
};

GT_STRUCT(Object_08BBC324_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBC324_1, 0x8)
    GT_MEMBER(u32, reference_count, 0x4);
};

GT_STRUCT(Object_08BBC334_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BBC334_1, 0x4)
    GT_MEMBER(Ptr<Object_08BBC334_1_0>, f0, 0x0);
};

GT_STRUCT(Object_08BBC334_1_0, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBC334_1_0, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BBC354_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BBC354_1, 0x4)
    GT_MEMBER(Ptr<Object_08BBC354_1_0>, f0, 0x0);
};

GT_STRUCT(Object_08BBC354_1_0, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBC354_1_0, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BBC374_1, 0x4b0) {
    GT_STRUCT_BEGIN(Object_08BBC374_1, 0x4b0)
    GT_MEMBER(u32, reference_count, 0x4ac);
};

GT_STRUCT(Object_08BBC384_1, 0x4b0) {
    GT_STRUCT_BEGIN(Object_08BBC384_1, 0x4b0)
    GT_MEMBER(u32, reference_count, 0x4ac);
};

GT_STRUCT(Object_08BBC3AC_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BBC3AC_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BBC3AC_2_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08BBC3AC_2_0, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BBC3AC_2, 0x4a0) {
    GT_STRUCT_BEGIN(Object_08BBC3AC_2, 0x4a0)
    GT_MEMBER(Object_08BBC3AC_2_0[74], f0, 0x0);
};

GT_STRUCT(Object_08BBC564_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBC564_1, 0x8)
    GT_MEMBER(u32, reference_count, 0x4);
};

GT_STRUCT(Object_08BBC574_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08BBC574_1, 0x14)
    GT_MEMBER(u32, reference_count, 0x10);
};

GT_STRUCT(Object_08BBC584_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08BBC584_1, 0x14)
    GT_MEMBER(u32, reference_count, 0x10);
};

GT_STRUCT(Object_08BBC5AC_1, 0xd) {
    GT_STRUCT_BEGIN(Object_08BBC5AC_1, 0xd)
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_08BBC5AC_2, 0xd) {
    GT_STRUCT_BEGIN(Object_08BBC5AC_2, 0xd)
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_08BBC5E8, 0x14) {
    GT_STRUCT_BEGIN(Object_08BBC5E8, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BBC5F0, 0x14) {
    GT_STRUCT_BEGIN(Object_08BBC5F0, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BBC600_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08BBC600_1, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BBC610_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08BBC610_1, 0x14)
    GT_MEMBER(u32, reference_count, 0x10);
};

GT_STRUCT(Object_08BBC638_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BBC638_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BBC638_2, 0x10) {
    GT_STRUCT_BEGIN(Object_08BBC638_2, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BBC65C, 0x14) {
    GT_STRUCT_BEGIN(Object_08BBC65C, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BBC664, 0x14) {
    GT_STRUCT_BEGIN(Object_08BBC664, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BBC674_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08BBC674_1, 0x18)
    GT_MEMBER(u32, reference_count, 0x14);
};

GT_STRUCT(Object_08BBC684_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08BBC684_1, 0x18)
    GT_MEMBER(u32, reference_count, 0x14);
};

GT_STRUCT(Object_08BBC6AC_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08BBC6AC_1, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BBC6AC_2, 0x14) {
    GT_STRUCT_BEGIN(Object_08BBC6AC_2, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BBC6D8_1, 0x2c) {
    GT_STRUCT_BEGIN(Object_08BBC6D8_1, 0x2c)
    GT_MEMBER(u32, reference_count, 0x28);
};

GT_STRUCT(Object_08BBC6E8_1, 0x2c) {
    GT_STRUCT_BEGIN(Object_08BBC6E8_1, 0x2c)
    GT_MEMBER(u32, reference_count, 0x28);
};

GT_STRUCT(Object_08BBC710_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BBC710_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BBC710_2_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08BBC710_2_0, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BBC710_2, 0x20) {
    GT_STRUCT_BEGIN(Object_08BBC710_2, 0x20)
    GT_MEMBER(Object_08BBC710_2_0[2], f0, 0x0);
};

GT_STRUCT(Object_08BBC758, 0x18) {
    GT_STRUCT_BEGIN(Object_08BBC758, 0x18)
    GT_MEMBER(Ptr<Object_08BBC758_target>, target, 0x8);
    GT_MEMBER(u32, callback, 0x10);
    GT_MEMBER(Ptr<Object_08BBC758>, self, 0x14);
};

GT_STRUCT(Object_08BBC758_target, 0x7c) {
    GT_STRUCT_BEGIN(Object_08BBC758_target, 0x7c)
    GT_MEMBER(u32, f6C, 0x6c);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(u32, f74, 0x74);
    GT_MEMBER(Ptr<Object_08BBC758>, self, 0x78);
};

GT_STRUCT(Object_08BBC804_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BBC804_1, 0x4)
    GT_MEMBER(Ptr<Object_08BBE1A4>, previous, 0x0);
};

GT_STRUCT(Object_08BBC804_end, 0xc) {
    GT_STRUCT_BEGIN(Object_08BBC804_end, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08BBC804_2, 0x4ac) {
    GT_STRUCT_BEGIN(Object_08BBC804_2, 0x4ac)
    GT_MEMBER(Object_08BBC804_end, f4A0, 0x4a0);
};

GT_STRUCT(Object_08BBC804_at_, 0x10) {
    GT_STRUCT_BEGIN(Object_08BBC804_at_, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08BBCFA0, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBCFA0, 0x8)
    GT_MEMBER(Ptr<Object_08BBD3B4>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BC789C_shared>, shared_block, 0x4);
};

GT_STRUCT(Object_08BBD138, 0x10) {
    GT_STRUCT_BEGIN(Object_08BBD138, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BBD154, 0x14) {
    GT_STRUCT_BEGIN(Object_08BBD154, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_088FBC1C_result>, target_object, 0x4);
    GT_MEMBER(Ptr<Object_088FC630_counted>, shared_ref, 0x8);
    GT_MEMBER(u32, function_offset, 0xc);
    GT_MEMBER(u32, adjustment, 0x10);
};

GT_STRUCT(Object_08BBD154_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08BBD154_entry, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BBD154_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08BBD154_object, 0x4)
    GT_MEMBER(u32, entries, 0x0);
};

GT_STRUCT(Object_08BBD194, 0x10) {
    GT_STRUCT_BEGIN(Object_08BBD194, 0x10)
    GT_MEMBER(Ptr<Object_08BBD194_result>, child, 0xc);
};

GT_STRUCT(Object_08BBD194_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08BBD194_result, 0x4)
    GT_MEMBER(Ptr<Object_08BBD194_table>, table, 0x0);
};

GT_STRUCT(Object_08BBD194_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBD194_table, 0x8)
    GT_MEMBER(u32, method, 0x4);
};

GT_STRUCT(Object_08BBD1B8_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBD1B8_1, 0x8)
    GT_MEMBER(u32, node, 0x0);
    GT_MEMBER(Ptr<Object_08BBD5F8>, previous, 0x4);
};

GT_STRUCT(Object_08BBD210, 0x14) {
    GT_STRUCT_BEGIN(Object_08BBD210, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_088FBC04_result>, base_object, 0x4);
    GT_MEMBER(Ptr<Object_088FC6FC_block>, shared_control, 0x8);
    GT_MEMBER(u32, function, 0xc);
    GT_MEMBER(u32, adjustment, 0x10);
};

GT_STRUCT(Object_08BBD210_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08BBD210_entry, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BBD210_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08BBD210_object, 0x4)
    GT_MEMBER(u32, entries, 0x0);
};

GT_STRUCT(Object_08BBD288, 0xc) {
    GT_STRUCT_BEGIN(Object_08BBD288, 0xc)
    GT_MEMBER(Ptr<Object_08BBD288_result>, target, 0x8);
};

GT_STRUCT(Object_08BBD288_result, 0x7c) {
    GT_STRUCT_BEGIN(Object_08BBD288_result, 0x7c)
    GT_MEMBER(u32, f6C, 0x6c);
    GT_MEMBER(Ptr<Object_08BBD288>, f70, 0x70);
    GT_MEMBER(u32, f74, 0x74);
    GT_MEMBER(Ptr<Object_08BBD288>, f78, 0x78);
};

GT_STRUCT(Object_08BBD2DC_node, 0x10) {
    GT_STRUCT_BEGIN(Object_08BBD2DC_node, 0x10)
    GT_MEMBER(u32, length, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, characters, 0xc);
};

GT_STRUCT(Object_08BBD380, 0x4) {
    GT_STRUCT_BEGIN(Object_08BBD380, 0x4)
    GT_MEMBER(Ptr<u8>, string, 0x0);
};

GT_STRUCT(Object_08BBD3B4, 0x15c) {
    GT_STRUCT_BEGIN(Object_08BBD3B4, 0x15c)
    GT_MEMBER(Object_08B2C2E0, allocator, 0x8);
    GT_MEMBER(u32, capacity, 0x68);
    GT_MEMBER(Object_08ACD404_1, lock, 0x6c);
};

GT_STRUCT(Object_08BBD51C, 0x10) {
    GT_STRUCT_BEGIN(Object_08BBD51C, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08BCD6A8>, child, 0xc);
};

GT_STRUCT(Object_08BBD51C_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBD51C_table, 0x8)
    GT_MEMBER(u32, method, 0x4);
};

GT_STRUCT(Object_08BBD540, 0x10) {
    GT_STRUCT_BEGIN(Object_08BBD540, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08BC1DFC>, child, 0xc);
};

GT_STRUCT(Object_08BBD540_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBD540_table, 0x8)
    GT_MEMBER(u32, method, 0x4);
};

GT_STRUCT(Object_08BBD564, 0x10) {
    GT_STRUCT_BEGIN(Object_08BBD564, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08BCCDE4>, child_object, 0xc);
};

GT_STRUCT(Object_08BBD564_answer, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBD564_answer, 0x8)
    GT_MEMBER(u32, method_address, 0x4);
};

GT_STRUCT(Object_08BBD5F8, 0x14) {
    GT_STRUCT_BEGIN(Object_08BBD5F8, 0x14)
    GT_MEMBER(Ptr<Object_08BBD5F8_0>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08BBD5F8>, next, 0x4);
    GT_MEMBER(Ptr<Object_08AC032C>, f8, 0x8);
    GT_MEMBER(u32, function_offset, 0xc);
    GT_MEMBER(u32, adjustment, 0x10);
};

GT_STRUCT(Object_08BBD5F8_0, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBD5F8_0, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BBD5F8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08BBD5F8_object, 0x4)
    GT_MEMBER(u32, table, 0x0);
};

GT_STRUCT(Object_08BBD828, 0x544) {
    GT_STRUCT_BEGIN(Object_08BBD828, 0x544)
    GT_MEMBER(Ptr<Object_08BBD828_4>, f4, 0x4);
    GT_MEMBER(Ptr<Object_08BBD828_source>, source, 0x18);
    GT_MEMBER(Object_08906378, f34, 0x34);
    GT_MEMBER(Object_089000BC, part, 0x78);
    GT_MEMBER(u32, pending, 0x538);
    GT_MEMBER(Object_08BCF61C_head, head, 0x540);
};

GT_STRUCT(Object_08BBD828_4, 0x30) {
    GT_STRUCT_BEGIN(Object_08BBD828_4, 0x30)
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_08BBD828_source, 0x4c) {
    GT_STRUCT_BEGIN(Object_08BBD828_source, 0x4c)
    GT_MEMBER(Ptr<Object_08BBD828_source_48>, f48, 0x48);
};

GT_STRUCT(Object_08BBD828_source_48, 0x1c) {
    GT_STRUCT_BEGIN(Object_08BBD828_source_48, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08BBD8CC_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBD8CC_1, 0x8)
    GT_MEMBER(u32, text, 0x0);
    GT_MEMBER(u32, reference_count, 0x4);
};

GT_STRUCT(Object_08BBD954_2, 0x10) {
    GT_STRUCT_BEGIN(Object_08BBD954_2, 0x10)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BBD9D4, 0x10) {
    GT_STRUCT_BEGIN(Object_08BBD9D4, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BBDA9C, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBDA9C, 0x8)
    GT_MEMBER(Ptr<Object_08BC382C_table>, method_table, 0x0);
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_08BBDB64, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBDB64, 0x8)
    GT_MEMBER(Ptr<Object_08BC3954_table>, method_table, 0x0);
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_08BBDC2C, 0x28) {
    GT_STRUCT_BEGIN(Object_08BBDC2C, 0x28)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_088B0AA0, string, 0x4);
};

GT_STRUCT(Object_08BBDCF4, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBDCF4, 0x8)
    GT_MEMBER(Ptr<Object_08BC38C0_table>, method_table, 0x0);
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_08BBDDBC, 0x18) {
    GT_STRUCT_BEGIN(Object_08BBDDBC, 0x18)
    GT_MEMBER(Ptr<Object_08BC3D94_vtable>, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08BBDE84, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBDE84, 0x8)
    GT_MEMBER(Ptr<Object_08BC3670_table>, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BBDF4C, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBDF4C, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u16, f4, 0x4);
};

GT_STRUCT(Object_08BBE014, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBE014, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u16, f4, 0x4);
};

GT_STRUCT(Object_08BBE0DC, 0x10) {
    GT_STRUCT_BEGIN(Object_08BBE0DC, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BBE1A4, 0x4b0) {
    GT_STRUCT_BEGIN(Object_08BBE1A4, 0x4b0)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08BBC804_at_, f4, 0x4);
    GT_MEMBER(u32, f4A4, 0x4a4);
    GT_MEMBER(u32, f4A8, 0x4a8);
    GT_MEMBER(u32, f4AC, 0x4ac);
};

GT_STRUCT(Object_08BBE3D0, 0x4) {
    GT_STRUCT_BEGIN(Object_08BBE3D0, 0x4)
    GT_MEMBER(Ptr<Object_08BC3AC0_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08BBE498, 0x2c) {
    GT_STRUCT_BEGIN(Object_08BBE498, 0x2c)
    GT_MEMBER(Ptr<Object_08BC3E48_table>, method_table, 0x0);
    GT_MEMBER(Object_08BC3E48_to, f4, 0x4);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08BBE560, 0x14) {
    GT_STRUCT_BEGIN(Object_08BBE560, 0x14)
    GT_MEMBER(Ptr<Object_08BC3CE8_vtable>, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u8, f10, 0x10);
};

GT_STRUCT(Object_08BBE628, 0x14) {
    GT_STRUCT_BEGIN(Object_08BBE628, 0x14)
    GT_MEMBER(Ptr<Object_08BC3F18_vtable>, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BBE774, 0xc) {
    GT_STRUCT_BEGIN(Object_08BBE774, 0xc)
    GT_MEMBER(Ptr<Object_088B0AA0>, begin, 0x0);
    GT_MEMBER(Ptr<Object_088B0AA0>, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_08BBE850_2, 0x24) {
    GT_STRUCT_BEGIN(Object_08BBE850_2, 0x24)
    GT_MEMBER(Object_088B0AA0, string, 0x0);
};

GT_STRUCT(Object_08BBE958_2, 0x24) {
    GT_STRUCT_BEGIN(Object_08BBE958_2, 0x24)
    GT_MEMBER(Object_088B0AA0, string, 0x0);
};

GT_STRUCT(Object_08BBE958_slot, 0x24) {
    GT_STRUCT_BEGIN(Object_08BBE958_slot, 0x24)
    GT_MEMBER(Object_088B0AA0, string, 0x0);
};

GT_STRUCT(Object_08BBE958_result, 0x2c) {
    GT_STRUCT_BEGIN(Object_08BBE958_result, 0x2c)
    GT_MEMBER(Object_08BBE958_slot, slot, 0x8);
};

GT_STRUCT(Object_08BBE958_shared, 0xc) {
    GT_STRUCT_BEGIN(Object_08BBE958_shared, 0xc)
    GT_MEMBER(u32, reference_count, 0x8);
};

GT_STRUCT(Object_08BBEA18, 0x24) {
    GT_STRUCT_BEGIN(Object_08BBEA18, 0x24)
    GT_MEMBER(Ptr<Object_08BBEA18>, next, 0x0);
    GT_MEMBER(Ptr<Object_08838DA8_1>, name, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Object_08BC728C_slot, slot, 0x10);
    GT_MEMBER(u8, enabled, 0x14);
    GT_MEMBER(Object_08BBD1B8, list, 0x18);
};

GT_STRUCT(Object_08BBEA18_owner, 0xc) {
    GT_STRUCT_BEGIN(Object_08BBEA18_owner, 0xc)
    GT_MEMBER(Ptr<Object_08BBEA18_owner_0>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, count, 0x8);
};

GT_STRUCT(Object_08BBEA18_owner_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08BBEA18_owner_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BBEB68_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBEB68_1, 0x8)
    GT_MEMBER(u32, text, 0x0);
    GT_MEMBER(u32, reference_count, 0x4);
};

GT_STRUCT(Object_08BBEED0, 0x0) {
    GT_STRUCT_BEGIN(Object_08BBEED0, 0x0)
};

GT_STRUCT(Object_08BBEED0_2, 0x28) {
    GT_STRUCT_BEGIN(Object_08BBEED0_2, 0x28)
    GT_MEMBER(Object_088B0AA0, vector, 0x4);
};

GT_STRUCT(Object_08BBF46C, 0xc) {
    GT_STRUCT_BEGIN(Object_08BBF46C, 0xc)
    GT_MEMBER(Ptr<Object_088B0AA0>, begin, 0x0);
    GT_MEMBER(Ptr<Object_088B0AA0>, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_08BBF554_2, 0x24) {
    GT_STRUCT_BEGIN(Object_08BBF554_2, 0x24)
    GT_MEMBER(Object_088B0AA0, string, 0x0);
};

GT_STRUCT(Object_08BBF734, 0x14) {
    GT_STRUCT_BEGIN(Object_08BBF734, 0x14)
    GT_MEMBER(u32, text, 0x0);
    GT_MEMBER(u32, range_begin, 0x4);
    GT_MEMBER(u32, range_end, 0x8);
};

GT_STRUCT(Object_08BBF7E8_slot, 0xc) {
    GT_STRUCT_BEGIN(Object_08BBF7E8_slot, 0xc)
    GT_MEMBER(Ptr<Object_088B0AA0>, f0, 0x0);
    GT_MEMBER(Ptr<Object_088B0AA0>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08BBF8CC_2, 0x24) {
    GT_STRUCT_BEGIN(Object_08BBF8CC_2, 0x24)
    GT_MEMBER(Object_088B0AA0, string, 0x0);
};

GT_STRUCT(Object_08BBF9B8_vector, 0xc) {
    GT_STRUCT_BEGIN(Object_08BBF9B8_vector, 0xc)
    GT_MEMBER(Ptr<Object_088B0AA0>, buffer, 0x0);
    GT_MEMBER(Ptr<Object_088B0AA0>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08BBFAAC_inner, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBFAAC_inner, 0x8)
    GT_MEMBER(Ptr<Object_088B0AA0>, begin, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

}  // namespace gt::game
