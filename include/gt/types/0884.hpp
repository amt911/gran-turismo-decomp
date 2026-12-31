// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_088400B4_entries, 0x18) {
    GT_STRUCT_BEGIN(Object_088400B4_entries, 0x18)
    GT_MEMBER(u32, labels, 0x14);
};

GT_STRUCT(Object_088400B4_record, 0x8) {
    GT_STRUCT_BEGIN(Object_088400B4_record, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08840390_cursor, 0x8) {
    GT_STRUCT_BEGIN(Object_08840390_cursor, 0x8)
    GT_MEMBER(u32, id, 0x0);
};

GT_STRUCT(Object_08840390_list, 0x18) {
    GT_STRUCT_BEGIN(Object_08840390_list, 0x18)
    GT_MEMBER(u32, labels, 0x14);
};

GT_STRUCT(Object_088404F4_cursor, 0x8) {
    GT_STRUCT_BEGIN(Object_088404F4_cursor, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088404F4_list, 0x18) {
    GT_STRUCT_BEGIN(Object_088404F4_list, 0x18)
    GT_MEMBER(u32, labels, 0x14);
};

GT_STRUCT(Object_088407D0_2, 0x4) {
    GT_STRUCT_BEGIN(Object_088407D0_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0884085C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_0884085C_2, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08840C7C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08840C7C_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08840D00_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08840D00_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08840D84_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08840D84_2, 0x4)
    GT_MEMBER(u32, provider, 0x0);
};

GT_STRUCT(Object_08840F04_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08840F04_2, 0x8)
    GT_MEMBER(Object_0883B950, course, 0x4);
};

GT_STRUCT(Object_0884100C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0884100C_2, 0x4)
    GT_MEMBER(u32, provider, 0x0);
};

GT_STRUCT(Object_0884100C_elements, 0x8) {
    GT_STRUCT_BEGIN(Object_0884100C_elements, 0x8)
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_0884100C_table, 0x18) {
    GT_STRUCT_BEGIN(Object_0884100C_table, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_0884100C_table_v2, 0x1c) {
    GT_STRUCT_BEGIN(Object_0884100C_table_v2, 0x1c)
    GT_MEMBER(Object_0884100C_elements, f14, 0x14);
};

GT_STRUCT(Object_0884125C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0884125C_2, 0x4)
    GT_MEMBER(Ptr<Object_0884125C_source>, source, 0x0);
};

GT_STRUCT(Object_0884125C_current, 0x18) {
    GT_STRUCT_BEGIN(Object_0884125C_current, 0x18)
    GT_MEMBER(u32, car_codes, 0x14);
};

GT_STRUCT(Object_0884125C_member, 0x8) {
    GT_STRUCT_BEGIN(Object_0884125C_member, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_0884125C_holder, 0x1c) {
    GT_STRUCT_BEGIN(Object_0884125C_holder, 0x1c)
    GT_MEMBER(Object_0884125C_member, f14, 0x14);
};

GT_STRUCT(Object_0884125C_source, 0x4) {
    GT_STRUCT_BEGIN(Object_0884125C_source, 0x4)
    GT_MEMBER(Ptr<Object_0884125C_source_0>, method_table, 0x0);
};

GT_STRUCT(Object_0884125C_source_0, 0x10) {
    GT_STRUCT_BEGIN(Object_0884125C_source_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088414AC_2, 0x4) {
    GT_STRUCT_BEGIN(Object_088414AC_2, 0x4)
    GT_MEMBER(Ptr<Object_088414AC_object>, f0, 0x0);
};

GT_STRUCT(Object_088414AC_object, 0x18) {
    GT_STRUCT_BEGIN(Object_088414AC_object, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_088414AC_vector, 0x8) {
    GT_STRUCT_BEGIN(Object_088414AC_vector, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_088414AC_object_v2, 0x1c) {
    GT_STRUCT_BEGIN(Object_088414AC_object_v2, 0x1c)
    GT_MEMBER(Object_088414AC_vector, f14, 0x14);
};

GT_STRUCT(Object_088417E0, 0x18) {
    GT_STRUCT_BEGIN(Object_088417E0, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08841808_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08841808_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08841AD0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08841AD0_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08841D04_object, 0x14) {
    GT_STRUCT_BEGIN(Object_08841D04_object, 0x14)
    GT_MEMBER(u32, gtb_version, 0x10);
};

GT_STRUCT(Object_08841D9C_object, 0x18) {
    GT_STRUCT_BEGIN(Object_08841D9C_object, 0x18)
    GT_MEMBER(u32, spec_version, 0x14);
};

GT_STRUCT(Object_08841E34_object, 0x6c) {
    GT_STRUCT_BEGIN(Object_08841E34_object, 0x6c)
    GT_MEMBER(u32, onelap, 0x68);
};

GT_STRUCT(Object_08841F80_object, 0xdc) {
    GT_STRUCT_BEGIN(Object_08841F80_object, 0xdc)
    GT_MEMBER(u32, entry_num, 0xd8);
};

GT_STRUCT(Object_08842018_record, 0xe4) {
    GT_STRUCT_BEGIN(Object_08842018_record, 0xe4)
    GT_MEMBER(u32, total_frame_num, 0xe0);
};

GT_STRUCT(Object_088420B0_object, 0x68) {
    GT_STRUCT_BEGIN(Object_088420B0_object, 0x68)
    GT_MEMBER(u32, race_complete, 0x64);
};

GT_STRUCT(Object_088423B8_3, 0x8) {
    GT_STRUCT_BEGIN(Object_088423B8_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088424D8_3, 0x8) {
    GT_STRUCT_BEGIN(Object_088424D8_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08842604_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08842604_3, 0x4)
    GT_MEMBER(Ptr<Object_08842604_subject>, subject, 0x0);
};

GT_STRUCT(Object_08842604_subject, 0x4) {
    GT_STRUCT_BEGIN(Object_08842604_subject, 0x4)
    GT_MEMBER(u32, total_time, 0x0);
};

GT_STRUCT(Object_08842704_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08842704_3, 0x4)
    GT_MEMBER(Ptr<Object_08842704_subject>, subject, 0x0);
};

GT_STRUCT(Object_08842704_subject, 0x4) {
    GT_STRUCT_BEGIN(Object_08842704_subject, 0x4)
    GT_MEMBER(u32, best_time, 0x0);
};

GT_STRUCT(Object_08842704_table, 0x8c) {
    GT_STRUCT_BEGIN(Object_08842704_table, 0x8c)
    GT_MEMBER(u32[1], best_times, 0x88);
};

GT_STRUCT(Object_08842804_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08842804_3, 0x4)
    GT_MEMBER(Ptr<Object_08842804_subject>, subject, 0x0);
};

GT_STRUCT(Object_08842804_subject, 0x4) {
    GT_STRUCT_BEGIN(Object_08842804_subject, 0x4)
    GT_MEMBER(u32, result_order, 0x0);
};

GT_STRUCT(Object_08842804_table, 0x72) {
    GT_STRUCT_BEGIN(Object_08842804_table, 0x72)
    GT_MEMBER(u16[1], result_orders, 0x70);
};

GT_STRUCT(Object_08842908_object, 0x70) {
    GT_STRUCT_BEGIN(Object_08842908_object, 0x70)
    GT_MEMBER(u32, score, 0x6c);
};

GT_STRUCT(Object_08842CB8_answer, 0xec) {
    GT_STRUCT_BEGIN(Object_08842CB8_answer, 0xec)
    GT_MEMBER(u32, fE8, 0xe8);
};

GT_STRUCT(Object_08842CB8_table_of_methods, 0xa4) {
    GT_STRUCT_BEGIN(Object_08842CB8_table_of_methods, 0xa4)
    GT_MEMBER(u32, method, 0xa0);
};

GT_STRUCT(Object_08842CB8_target_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08842CB8_target_object, 0x4)
    GT_MEMBER(Ptr<Object_08842CB8_table_of_methods>, method_table, 0x0);
};

GT_STRUCT(Object_08843230_handle, 0x8) {
    GT_STRUCT_BEGIN(Object_08843230_handle, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<u32>, f4, 0x4);
};

GT_STRUCT(Object_08843404, 0x18) {
    GT_STRUCT_BEGIN(Object_08843404, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08843470_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08843470_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08843680_record, 0x88) {
    GT_STRUCT_BEGIN(Object_08843680_record, 0x88)
    GT_MEMBER(u32, topology_type, 0x84);
};

GT_STRUCT(Object_08843DF4_record, 0x80) {
    GT_STRUCT_BEGIN(Object_08843DF4_record, 0x80)
    GT_MEMBER(u32, vehicle_packet_interval, 0x7c);
};

GT_STRUCT(Object_08843E7C_entry, 0x81) {
    GT_STRUCT_BEGIN(Object_08843E7C_entry, 0x81)
    GT_MEMBER(u8, host_migration, 0x80);
};

GT_STRUCT(Object_08843F04_entry, 0x82) {
    GT_STRUCT_BEGIN(Object_08843F04_entry, 0x82)
    GT_MEMBER(u8, eligible_backup_host, 0x81);
};

GT_STRUCT(Object_08844238_handle, 0x8) {
    GT_STRUCT_BEGIN(Object_08844238_handle, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<u32>, f4, 0x4);
};

GT_STRUCT(Object_08844478_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08844478_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08844634, 0x18) {
    GT_STRUCT_BEGIN(Object_08844634, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_088446A8, 0x18) {
    GT_STRUCT_BEGIN(Object_088446A8, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_088446D0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088446D0_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0884473C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0884473C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08844924_3, 0x10) {
    GT_STRUCT_BEGIN(Object_08844924_3, 0x10)
    GT_MEMBER(u32, selector, 0x0);
    GT_MEMBER(u32, source, 0x4);
    GT_MEMBER(Object_0881E0AC_3, f8, 0x8);
    GT_MEMBER(Object_0881E0AC_3, fC, 0xc);
};

GT_STRUCT(Object_08844D1C_record, 0x10) {
    GT_STRUCT_BEGIN(Object_08844D1C_record, 0x10)
    GT_MEMBER(float[3], f0, 0x0);
    GT_MEMBER(s8, fC, 0xc);
};

GT_STRUCT(Object_0884509C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0884509C_3, 0x4)
    GT_MEMBER(Ptr<Object_0884509C_object>, f0, 0x0);
};

GT_STRUCT(Object_0884509C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0884509C_object, 0x4)
    GT_MEMBER(Ptr<Object_0884509C_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_0884509C_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_0884509C_object_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_088451C0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_088451C0_3, 0x4)
    GT_MEMBER(Ptr<Object_088451C0_object>, f0, 0x0);
};

GT_STRUCT(Object_088451C0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088451C0_object, 0x4)
    GT_MEMBER(u32, gadget_db_id, 0x0);
};

GT_STRUCT(Object_08845394_handle, 0x8) {
    GT_STRUCT_BEGIN(Object_08845394_handle, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<u32>, f4, 0x4);
};

GT_STRUCT(Object_08845798, 0x18) {
    GT_STRUCT_BEGIN(Object_08845798, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_088457FC, 0x18) {
    GT_STRUCT_BEGIN(Object_088457FC, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08845824_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08845824_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08845A78_owned, 0x4) {
    GT_STRUCT_BEGIN(Object_08845A78_owned, 0x4)
    GT_MEMBER(Ptr<u32>, method_table, 0x0);
};

GT_STRUCT(Object_08845CB0_destination, 0x8) {
    GT_STRUCT_BEGIN(Object_08845CB0_destination, 0x8)
    GT_MEMBER(u32, kind, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08845CB0_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08845CB0_table, 0x8)
    GT_MEMBER(Object_0881E0AC_3, f4, 0x4);
};

GT_STRUCT(Object_08846134_handle, 0x8) {
    GT_STRUCT_BEGIN(Object_08846134_handle, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<u32>, f4, 0x4);
};

GT_STRUCT(Object_08846374_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08846374_1, 0x4)
    GT_MEMBER(Ptr<Object_08894574_source>, source, 0x0);
};

GT_STRUCT(Object_088464EC_element, 0x1c) {
    GT_STRUCT_BEGIN(Object_088464EC_element, 0x1c)
    GT_MEMBER(u32, start, 0x14);
    GT_MEMBER(u32, end, 0x18);
};

GT_STRUCT(Object_088467D4_data, 0x8) {
    GT_STRUCT_BEGIN(Object_088467D4_data, 0x8)
    GT_MEMBER(Object_0881E0AC_3, f4, 0x4);
};

GT_STRUCT(Object_088467D4_holder, 0x1c) {
    GT_STRUCT_BEGIN(Object_088467D4_holder, 0x1c)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_088467D4_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088467D4_object, 0x4)
    GT_MEMBER(Ptr<Object_088467D4_object_0>, f0, 0x0);
};

GT_STRUCT(Object_088467D4_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_088467D4_object_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_088467D4_record, 0x10) {
    GT_STRUCT_BEGIN(Object_088467D4_record, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32[3], f4, 0x4);
};

GT_STRUCT(Object_08846E50, 0x18) {
    GT_STRUCT_BEGIN(Object_08846E50, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08846EC8, 0x18) {
    GT_STRUCT_BEGIN(Object_08846EC8, 0x18)
    GT_MEMBER(Ptr<Object_088D5018>, f14, 0x14);
};

GT_STRUCT(Object_08846F5C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08846F5C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08847958_result, 0x59) {
    GT_STRUCT_BEGIN(Object_08847958_result, 0x59)
    GT_MEMBER(u8, delay_start_seconds, 0x58);
};

GT_STRUCT(Object_08847B38_list, 0x1c) {
    GT_STRUCT_BEGIN(Object_08847B38_list, 0x1c)
    GT_MEMBER(u32, start, 0x14);
    GT_MEMBER(u32, end, 0x18);
};

GT_STRUCT(Object_08848398_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08848398_3, 0x4)
    GT_MEMBER(Ptr<Object_08848398_object>, f0, 0x0);
};

GT_STRUCT(Object_08848398_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08848398_object, 0x4)
    GT_MEMBER(Ptr<Object_08848398_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08848398_object_0, 0x54) {
    GT_STRUCT_BEGIN(Object_08848398_object_0, 0x54)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_0884865C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0884865C_3, 0x4)
    GT_MEMBER(Ptr<Object_08838DC4>, node, 0x0);
};

GT_STRUCT(Object_0884865C_vtable, 0x54) {
    GT_STRUCT_BEGIN(Object_0884865C_vtable, 0x54)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_08848B00_handle, 0x8) {
    GT_STRUCT_BEGIN(Object_08848B00_handle, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B8DDF4>, f4, 0x4);
};

GT_STRUCT(Object_08849848_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08849848_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0884A07C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0884A07C_3, 0x4)
    GT_MEMBER(Ptr<Object_0884A07C_3_0>, f0, 0x0);
};

GT_STRUCT(Object_0884A07C_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_0884A07C_3_0, 0x4)
    GT_MEMBER(Ptr<Object_0884A07C_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_0884A07C_3_0_0, 0x40) {
    GT_STRUCT_BEGIN(Object_0884A07C_3_0_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_0884A18C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0884A18C_3, 0x4)
    GT_MEMBER(Ptr<Object_0884A18C_3_0>, f0, 0x0);
};

GT_STRUCT(Object_0884A18C_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_0884A18C_3_0, 0x4)
    GT_MEMBER(Ptr<Object_0884A18C_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_0884A18C_3_0_0, 0x40) {
    GT_STRUCT_BEGIN(Object_0884A18C_3_0_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_0884A7EC_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0884A7EC_3, 0x4)
    GT_MEMBER(Ptr<Object_0884A7EC_3_0>, f0, 0x0);
};

GT_STRUCT(Object_0884A7EC_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_0884A7EC_3_0, 0x4)
    GT_MEMBER(Ptr<Object_0884A7EC_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_0884A7EC_3_0_0, 0x40) {
    GT_STRUCT_BEGIN(Object_0884A7EC_3_0_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_0884AA0C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0884AA0C_3, 0x4)
    GT_MEMBER(Ptr<Object_0884AA0C_3_0>, f0, 0x0);
};

GT_STRUCT(Object_0884AA0C_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_0884AA0C_3_0, 0x4)
    GT_MEMBER(Ptr<Object_0884AA0C_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_0884AA0C_3_0_0, 0x40) {
    GT_STRUCT_BEGIN(Object_0884AA0C_3_0_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_0884AC2C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0884AC2C_3, 0x4)
    GT_MEMBER(u32, rolling_player_grid, 0x0);
};

GT_STRUCT(Object_0884AD3C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0884AD3C_3, 0x4)
    GT_MEMBER(Ptr<Object_0884AD3C_3_0>, f0, 0x0);
};

GT_STRUCT(Object_0884AD3C_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_0884AD3C_3_0, 0x4)
    GT_MEMBER(Ptr<Object_0884AD3C_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_0884AD3C_3_0_0, 0x40) {
    GT_STRUCT_BEGIN(Object_0884AD3C_3_0_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_0884AE4C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0884AE4C_3, 0x4)
    GT_MEMBER(u32, packet_timeout_latency, 0x0);
};

GT_STRUCT(Object_0884AF5C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0884AF5C_3, 0x4)
    GT_MEMBER(u32, packet_timeout_lag, 0x0);
};

GT_STRUCT(Object_0884B478_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_0884B478_entry, 0x4)
    GT_MEMBER(Ptr<Object_0884B478_entry_0>, f0, 0x0);
};

GT_STRUCT(Object_0884B478_entry_0, 0x40) {
    GT_STRUCT_BEGIN(Object_0884B478_entry_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_0884B8C0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0884B8C0_3, 0x4)
    GT_MEMBER(Ptr<Object_0884B8C0_3_0>, f0, 0x0);
};

GT_STRUCT(Object_0884B8C0_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_0884B8C0_3_0, 0x4)
    GT_MEMBER(Ptr<Object_0884B8C0_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_0884B8C0_3_0_0, 0x40) {
    GT_STRUCT_BEGIN(Object_0884B8C0_3_0_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_0884BBBC_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0884BBBC_3, 0x4)
    GT_MEMBER(u32, accumulation, 0x0);
};

GT_STRUCT(Object_0884C03C_second_target, 0x4) {
    GT_STRUCT_BEGIN(Object_0884C03C_second_target, 0x4)
    GT_MEMBER(Ptr<Object_0884C03C_second_target_0>, method_table, 0x0);
};

GT_STRUCT(Object_0884C03C_second_target_0, 0xa4) {
    GT_STRUCT_BEGIN(Object_0884C03C_second_target_0, 0xa4)
    GT_MEMBER(u32, fA0, 0xa0);
};

GT_STRUCT(Object_0884C03C_target, 0x4) {
    GT_STRUCT_BEGIN(Object_0884C03C_target, 0x4)
    GT_MEMBER(Ptr<Object_0884C03C_target_0>, method_table, 0x0);
};

GT_STRUCT(Object_0884C03C_target_0, 0xa4) {
    GT_STRUCT_BEGIN(Object_0884C03C_target_0, 0xa4)
    GT_MEMBER(u32, fA0, 0xa0);
};

GT_STRUCT(Object_0884C244_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0884C244_1, 0x4)
    GT_MEMBER(Ptr<Object_0884C244_object>, f0, 0x0);
};

GT_STRUCT(Object_0884C244_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0884C244_object, 0x4)
    GT_MEMBER(Ptr<Object_0884C244_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_0884C244_object_0, 0xa0) {
    GT_STRUCT_BEGIN(Object_0884C244_object_0, 0xa0)
    GT_MEMBER(u32, f9C, 0x9c);
};

GT_STRUCT(Object_0884C49C, 0x24) {
    GT_STRUCT_BEGIN(Object_0884C49C, 0x24)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u16, f20, 0x20);
    GT_MEMBER(u16, f22, 0x22);
};

GT_STRUCT(Object_0884C4E4, 0x24) {
    GT_STRUCT_BEGIN(Object_0884C4E4, 0x24)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u16, f20, 0x20);
    GT_MEMBER(u16, f22, 0x22);
};

GT_STRUCT(Object_0884C750_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0884C750_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0884C7BC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0884C7BC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0884C8E8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0884C8E8_3, 0x4)
    GT_MEMBER(Ptr<Object_0884C8E8_node>, node, 0x0);
};

GT_STRUCT(Object_0884C8E8_node, 0x4) {
    GT_STRUCT_BEGIN(Object_0884C8E8_node, 0x4)
    GT_MEMBER(Ptr<Object_0884C8E8_node_0>, method_table, 0x0);
};

GT_STRUCT(Object_0884C8E8_node_0, 0x40) {
    GT_STRUCT_BEGIN(Object_0884C8E8_node_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_0884C8E8_object, 0x24) {
    GT_STRUCT_BEGIN(Object_0884C8E8_object, 0x24)
    GT_MEMBER(u16, f22, 0x22);
};

GT_STRUCT(Object_0884C8E8_object_v2, 0x24) {
    GT_STRUCT_BEGIN(Object_0884C8E8_object_v2, 0x24)
    GT_MEMBER(s16, f22, 0x22);
};

GT_STRUCT(Object_0884C9D0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0884C9D0_3, 0x4)
    GT_MEMBER(Ptr<Object_0884C9D0_object>, f0, 0x0);
};

GT_STRUCT(Object_0884C9D0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0884C9D0_object, 0x4)
    GT_MEMBER(Ptr<Object_0884C9D0_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_0884C9D0_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_0884C9D0_object_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_0884C9D0_target, 0x22) {
    GT_STRUCT_BEGIN(Object_0884C9D0_target, 0x22)
    GT_MEMBER(u16, f20, 0x20);
};

GT_STRUCT(Object_0884C9D0_target_v2, 0x22) {
    GT_STRUCT_BEGIN(Object_0884C9D0_target_v2, 0x22)
    GT_MEMBER(s16, f20, 0x20);
};

GT_STRUCT(Object_0884CC18_1, 0x8) {
    GT_STRUCT_BEGIN(Object_0884CC18_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0884CF78_3, 0x8) {
    GT_STRUCT_BEGIN(Object_0884CF78_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0884CF78_record, 0x20) {
    GT_STRUCT_BEGIN(Object_0884CF78_record, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_0884CF78_record_v2, 0x20) {
    GT_STRUCT_BEGIN(Object_0884CF78_record_v2, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_0884CF78_record_v3, 0x20) {
    GT_STRUCT_BEGIN(Object_0884CF78_record_v3, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_0884CF78_record_v4, 0x22) {
    GT_STRUCT_BEGIN(Object_0884CF78_record_v4, 0x22)
    GT_MEMBER(u16, f20, 0x20);
};

GT_STRUCT(Object_0884D1E0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0884D1E0_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0884D1E0_record, 0x20) {
    GT_STRUCT_BEGIN(Object_0884D1E0_record, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_0884D1E0_record_v2, 0x20) {
    GT_STRUCT_BEGIN(Object_0884D1E0_record_v2, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_0884D3D8, 0x18) {
    GT_STRUCT_BEGIN(Object_0884D3D8, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_0884D448, 0x18) {
    GT_STRUCT_BEGIN(Object_0884D448, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_0884D470_table, 0x18) {
    GT_STRUCT_BEGIN(Object_0884D470_table, 0x18)
    GT_MEMBER(Ptr<Object_088975D0_1>, f14, 0x14);
};

GT_STRUCT(Object_0884D550_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0884D550_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0884D5B4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0884D5B4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0884D6A0_3, 0x8) {
    GT_STRUCT_BEGIN(Object_0884D6A0_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0884D8B0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0884D8B0_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0884DB04_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0884DB04_3, 0x4)
    GT_MEMBER(Ptr<Object_0884DB04_object>, f0, 0x0);
};

GT_STRUCT(Object_0884DB04_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0884DB04_object, 0x4)
    GT_MEMBER(Ptr<Object_0884DB04_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_0884DB04_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_0884DB04_object_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_0884DCA4_owner, 0x4) {
    GT_STRUCT_BEGIN(Object_0884DCA4_owner, 0x4)
    GT_MEMBER(Ptr<u32>, method_table, 0x0);
};

GT_STRUCT(Object_0884DEA0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0884DEA0_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0884DEA0_target, 0x8c) {
    GT_STRUCT_BEGIN(Object_0884DEA0_target, 0x8c)
    GT_MEMBER(u32, f88, 0x88);
};

GT_STRUCT(Object_0884DEA0_target_v2, 0x8c) {
    GT_STRUCT_BEGIN(Object_0884DEA0_target_v2, 0x8c)
    GT_MEMBER(u32, f88, 0x88);
};

GT_STRUCT(Object_0884E278_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0884E278_3, 0x4)
    GT_MEMBER(Ptr<Object_0884E278_3_0>, f0, 0x0);
};

GT_STRUCT(Object_0884E278_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_0884E278_3_0, 0x4)
    GT_MEMBER(Ptr<Object_0884E278_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_0884E278_3_0_0, 0x40) {
    GT_STRUCT_BEGIN(Object_0884E278_3_0_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_0884E370_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0884E370_3, 0x4)
    GT_MEMBER(Ptr<Object_0884E370_3_0>, f0, 0x0);
};

GT_STRUCT(Object_0884E370_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_0884E370_3_0, 0x4)
    GT_MEMBER(Ptr<Object_0884E370_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_0884E370_3_0_0, 0x40) {
    GT_STRUCT_BEGIN(Object_0884E370_3_0_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_0884E5F4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0884E5F4_3, 0x4)
    GT_MEMBER(Ptr<Object_0884E5F4_3_0>, f0, 0x0);
};

GT_STRUCT(Object_0884E5F4_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_0884E5F4_3_0, 0x4)
    GT_MEMBER(Ptr<Object_0884E5F4_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_0884E5F4_3_0_0, 0x40) {
    GT_STRUCT_BEGIN(Object_0884E5F4_3_0_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_0884E7E4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0884E7E4_3, 0x4)
    GT_MEMBER(Ptr<Object_0884E7E4_3_0>, f0, 0x0);
};

GT_STRUCT(Object_0884E7E4_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_0884E7E4_3_0, 0x4)
    GT_MEMBER(Ptr<Object_0884E7E4_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_0884E7E4_3_0_0, 0x40) {
    GT_STRUCT_BEGIN(Object_0884E7E4_3_0_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_0884ED44_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0884ED44_3, 0x4)
    GT_MEMBER(Ptr<u32>, f0, 0x0);
};

GT_STRUCT(Object_0884EFAC_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0884EFAC_3, 0x4)
    GT_MEMBER(u32, region, 0x0);
};

GT_STRUCT(Object_0884EFAC_record, 0x81) {
    GT_STRUCT_BEGIN(Object_0884EFAC_record, 0x81)
    GT_MEMBER(u8, region_name, 0x80);
};

GT_STRUCT(Object_0884F138_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0884F138_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0884F2C4_1, 0x2c) {
    GT_STRUCT_BEGIN(Object_0884F2C4_1, 0x2c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08896E38_1, codes, 0x8);
};

GT_STRUCT(Object_0884F37C_handle, 0x8) {
    GT_STRUCT_BEGIN(Object_0884F37C_handle, 0x8)
    GT_MEMBER(u32, member, 0x0);
    GT_MEMBER(Ptr<u32>, f4, 0x4);
};

GT_STRUCT(mCarDriverParameter, 0x1c) {
    GT_STRUCT_BEGIN(mCarDriverParameter, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Object_0884F37C_handle, handle, 0x14);
};

GT_STRUCT(mCarThin, 0x28) {
    GT_STRUCT_BEGIN(mCarThin, 0x28)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u16, f20, 0x20);
    GT_MEMBER(u16, f22, 0x22);
};

GT_STRUCT(mGadgetCondition, 0x1c) {
    GT_STRUCT_BEGIN(mGadgetCondition, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Object_08845394_handle, f14, 0x14);
};

GT_STRUCT(mGameCondition, 0x1c) {
    GT_STRUCT_BEGIN(mGameCondition, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Object_08846134_handle, member, 0x14);
};

GT_STRUCT(mRaceBuildParameter, 0x1c) {
    GT_STRUCT_BEGIN(mRaceBuildParameter, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Object_08844238_handle, member, 0x14);
};

GT_STRUCT(mRaceParameter, 0x1c) {
    GT_STRUCT_BEGIN(mRaceParameter, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Object_08848B00_handle, handle, 0x14);
};

GT_STRUCT(mReplayInfo, 0x1c) {
    GT_STRUCT_BEGIN(mReplayInfo, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Object_08843230_handle, handle, 0x14);
};

}  // namespace gt::game
