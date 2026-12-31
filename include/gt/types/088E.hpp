// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_088E06E8_fp, 0xa) {
    GT_STRUCT_BEGIN(Object_088E06E8_fp, 0xa)
    GT_MEMBER(u8, f9, 0x9);
};

GT_STRUCT(Object_088E06E8_s7, 0x10) {
    GT_STRUCT_BEGIN(Object_088E06E8_s7, 0x10)
    GT_MEMBER(Ptr<Object_088E06E8_vt7>, f0, 0x0);
    GT_MEMBER(u8, fB, 0xb);
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_088E06E8_vt7, 0x20) {
    GT_STRUCT_BEGIN(Object_088E06E8_vt7, 0x20)
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_088E0A58_record, 0x20) {
    GT_STRUCT_BEGIN(Object_088E0A58_record, 0x20)
    GT_MEMBER(u32, state_key, 0x4);
    GT_MEMBER(s32, item_count, 0x8);
    GT_MEMBER(u32, entries, 0xc);
};

GT_STRUCT(Object_088E0B78, 0x5d8) {
    GT_STRUCT_BEGIN(Object_088E0B78, 0x5d8)
    GT_MEMBER(u32, f5D0, 0x5d0);
    GT_MEMBER(Ptr<Object_088F9E38>, entry_manager, 0x5d4);
};

GT_STRUCT(Object_088E1404_entry, 0x38) {
    GT_STRUCT_BEGIN(Object_088E1404_entry, 0x38)
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u8, f2C, 0x2c);
    GT_MEMBER(u32, stamp_low, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_088E15BC_1, 0x808) {
    GT_STRUCT_BEGIN(Object_088E15BC_1, 0x808)
    GT_MEMBER(Ptr<Object_088E7E94>, slot_array, 0xc0);
    GT_MEMBER(Object_08ACD404_1, f718, 0x718);
};

GT_STRUCT(Object_088E15BC_task, 0x8) {
    GT_STRUCT_BEGIN(Object_088E15BC_task, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_088E15BC_1>, f4, 0x4);
};

GT_STRUCT(Object_088E1808_record, 0x38) {
    GT_STRUCT_BEGIN(Object_088E1808_record, 0x38)
    GT_MEMBER(u32, is_player, 0x0);
    GT_MEMBER(Ptr<Object_08862C90>, f4, 0x4);
    GT_MEMBER(u32, linked_entry_id, 0x8);
    GT_MEMBER(u32, linked_value, 0xc);
    GT_MEMBER(u32, previous, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(Ptr<Object_088E7E94>, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(Ptr<Object_08865F04_2>, race, 0x28);
    GT_MEMBER(u8, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_088E1C04_entry, 0x34) {
    GT_STRUCT_BEGIN(Object_088E1C04_entry, 0x34)
    GT_MEMBER(u32, elapsed_time, 0x30);
};

GT_STRUCT(Object_088E4108, 0x8) {
    GT_STRUCT_BEGIN(Object_088E4108, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088E4114, 0x8) {
    GT_STRUCT_BEGIN(Object_088E4114, 0x8)
    GT_MEMBER(Ptr<Object_088E4114_1>, inner, 0x0);
    GT_MEMBER(Ptr<Object_088E4114_2>, f4, 0x4);
};

GT_STRUCT(Object_088E4114_1, 0x538) {
    GT_STRUCT_BEGIN(Object_088E4114_1, 0x538)
    GT_MEMBER(Ptr<Object_088E537C_last>, last, 0xa4);
    GT_MEMBER(u32, f508, 0x508);
    GT_MEMBER(u32, f50C, 0x50c);
    GT_MEMBER(u32, is_fallback, 0x534);
};

GT_STRUCT(Object_088E4114_2, 0x538) {
    GT_STRUCT_BEGIN(Object_088E4114_2, 0x538)
    GT_MEMBER(u32, f534, 0x534);
};

GT_STRUCT(Object_088E4168_1, 0x0) {
    GT_STRUCT_BEGIN(Object_088E4168_1, 0x0)
};

GT_STRUCT(Object_088E43D0_helper, 0x534) {
    GT_STRUCT_BEGIN(Object_088E43D0_helper, 0x534)
    GT_MEMBER(Ptr<Object_088E43D0_helper_table>, method_table, 0x0);
    GT_MEMBER(u32, f530, 0x530);
};

GT_STRUCT(Object_088E43D0_helper_table, 0x54) {
    GT_STRUCT_BEGIN(Object_088E43D0_helper_table, 0x54)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_088E444C_table, 0x8c) {
    GT_STRUCT_BEGIN(Object_088E444C_table, 0x8c)
    GT_MEMBER(u32, destroy_handler, 0x4);
    GT_MEMBER(u32, clear_records, 0x14);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f44, 0x44);
    GT_MEMBER(u32, f48, 0x48);
    GT_MEMBER(u32, f50, 0x50);
    GT_MEMBER(u32, f60, 0x60);
    GT_MEMBER(u32, mark_slots, 0x6c);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(u32, f7C, 0x7c);
    GT_MEMBER(u32, f80, 0x80);
    GT_MEMBER(u32, f84, 0x84);
    GT_MEMBER(u32, f88, 0x88);
};

GT_STRUCT(Object_088E4694, 0x4) {
    GT_STRUCT_BEGIN(Object_088E4694, 0x4)
    GT_MEMBER(Ptr<Object_088ECE04>, target, 0x0);
};

GT_STRUCT(Object_088E488C, 0x4) {
    GT_STRUCT_BEGIN(Object_088E488C, 0x4)
    GT_MEMBER(Ptr<Object_088E488C_base>, base, 0x0);
};

GT_STRUCT(Object_088E488C_base, 0x45a) {
    GT_STRUCT_BEGIN(Object_088E488C_base, 0x45a)
    GT_MEMBER(s16, head, 0x458);
};

GT_STRUCT(Object_088E48B0_1, 0x8) {
    GT_STRUCT_BEGIN(Object_088E48B0_1, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_088E494C, 0x4) {
    GT_STRUCT_BEGIN(Object_088E494C, 0x4)
    GT_MEMBER(Ptr<Object_088E494C_object>, f0, 0x0);
};

GT_STRUCT(Object_088E494C_object, 0x526) {
    GT_STRUCT_BEGIN(Object_088E494C_object, 0x526)
    GT_MEMBER(u8, f525, 0x525);
};

GT_STRUCT(Object_088E49A0, 0x4) {
    GT_STRUCT_BEGIN(Object_088E49A0, 0x4)
    GT_MEMBER(Ptr<Object_088E49A0_self>, self, 0x0);
};

GT_STRUCT(Object_088E49A0_self, 0x4) {
    GT_STRUCT_BEGIN(Object_088E49A0_self, 0x4)
    GT_MEMBER(Ptr<Object_088E49A0_vtable>, vtable, 0x0);
};

GT_STRUCT(Object_088E49A0_vtable, 0x34) {
    GT_STRUCT_BEGIN(Object_088E49A0_vtable, 0x34)
    GT_MEMBER(u32, method, 0x30);
};

GT_STRUCT(Object_088E49C8_1, 0x44) {
    GT_STRUCT_BEGIN(Object_088E49C8_1, 0x44)
    GT_MEMBER(Object_0886B5A4, node, 0x2c);
};

GT_STRUCT(Object_088E49D0_1, 0x0) {
    GT_STRUCT_BEGIN(Object_088E49D0_1, 0x0)
};

GT_STRUCT(Object_088E49D8, 0x4) {
    GT_STRUCT_BEGIN(Object_088E49D8, 0x4)
    GT_MEMBER(Ptr<Object_088ECB44>, inner, 0x0);
};

GT_STRUCT(Object_088E4A58, 0x4) {
    GT_STRUCT_BEGIN(Object_088E4A58, 0x4)
    GT_MEMBER(Ptr<Object_088E4A58_object>, f0, 0x0);
};

GT_STRUCT(Object_088E4A58_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088E4A58_object, 0x4)
    GT_MEMBER(Ptr<Object_088E4A58_object_0>, vtable, 0x0);
};

GT_STRUCT(Object_088E4A58_object_0, 0x5c) {
    GT_STRUCT_BEGIN(Object_088E4A58_object_0, 0x5c)
    GT_MEMBER(u32, f58, 0x58);
};

GT_STRUCT(Object_088E4A80, 0x4) {
    GT_STRUCT_BEGIN(Object_088E4A80, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088E4B6C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_088E4B6C_2, 0x8)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(u16, f6, 0x6);
};

GT_STRUCT(Object_088E4BC8_entry, 0x8c) {
    GT_STRUCT_BEGIN(Object_088E4BC8_entry, 0x8c)
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u32, f84, 0x84);
    GT_MEMBER(u8, f88, 0x88);
    GT_MEMBER(u8, f89, 0x89);
};

GT_STRUCT(Object_088E4C08_result, 0x80) {
    GT_STRUCT_BEGIN(Object_088E4C08_result, 0x80)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u16, fC, 0xc);
    GT_MEMBER(u16, fE, 0xe);
    GT_MEMBER(u32[16], f10, 0x10);
    GT_MEMBER(u16[16], f50, 0x50);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(u32, f78, 0x78);
    GT_MEMBER(u32, f7C, 0x7c);
};

GT_STRUCT(Object_088E4C28_first, 0x4) {
    GT_STRUCT_BEGIN(Object_088E4C28_first, 0x4)
    GT_MEMBER(u32[1], f0, 0x0);
};

GT_STRUCT(Object_088E4C28_second, 0x4) {
    GT_STRUCT_BEGIN(Object_088E4C28_second, 0x4)
    GT_MEMBER(u32[1], best_record, 0x0);
};

GT_STRUCT(Object_088E4DFC_2, 0x8) {
    GT_STRUCT_BEGIN(Object_088E4DFC_2, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_088E50E8, 0x4) {
    GT_STRUCT_BEGIN(Object_088E50E8, 0x4)
    GT_MEMBER(Ptr<Object_088E50E8_0>, f0, 0x0);
};

GT_STRUCT(Object_088E50E8_0, 0x54c) {
    GT_STRUCT_BEGIN(Object_088E50E8_0, 0x54c)
    GT_MEMBER(u32, f548, 0x548);
};

GT_STRUCT(Object_088E5148_block, 0x8) {
    GT_STRUCT_BEGIN(Object_088E5148_block, 0x8)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(u16, f6, 0x6);
};

GT_STRUCT(Object_088E537C_last, 0x4) {
    GT_STRUCT_BEGIN(Object_088E537C_last, 0x4)
    GT_MEMBER(Ptr<Object_088E537C_table>, f0, 0x0);
};

GT_STRUCT(Object_088E537C_table, 0x2c) {
    GT_STRUCT_BEGIN(Object_088E537C_table, 0x2c)
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_088E5454, 0x4) {
    GT_STRUCT_BEGIN(Object_088E5454, 0x4)
    GT_MEMBER(Ptr<Object_088E5454_object>, owner, 0x0);
};

GT_STRUCT(Object_088E5454_object, 0x550) {
    GT_STRUCT_BEGIN(Object_088E5454_object, 0x550)
    GT_MEMBER(Ptr<Object_088EF2C4>, heap, 0x114);
    GT_MEMBER(u32, f510, 0x510);
    GT_MEMBER(u8, f514, 0x514);
    GT_MEMBER(u32, line, 0x548);
    GT_MEMBER(u32, other_line, 0x54c);
};

GT_STRUCT(Object_088E5454_state_0, 0x10) {
    GT_STRUCT_BEGIN(Object_088E5454_state_0, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088E5454_state, 0x50) {
    GT_STRUCT_BEGIN(Object_088E5454_state, 0x50)
    GT_MEMBER(Object_088E5454_state_0[1], f0, 0x0);
    GT_MEMBER(u16, f10, 0x10);
    GT_MEMBER(u8, f13, 0x13);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(u8, f19, 0x19);
    GT_MEMBER(u8, f1A, 0x1a);
    GT_MEMBER(u8, f1B, 0x1b);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(s32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, f44, 0x44);
    GT_MEMBER(u32, f48, 0x48);
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_088E5750, 0x4) {
    GT_STRUCT_BEGIN(Object_088E5750, 0x4)
    GT_MEMBER(Ptr<Object_088E5750_obj>, f0, 0x0);
};

GT_STRUCT(Object_088E5750_obj, 0x554) {
    GT_STRUCT_BEGIN(Object_088E5750_obj, 0x554)
    GT_MEMBER(Ptr<Object_088E5750_vtable>, method_table, 0x0);
    GT_MEMBER(u8, f523, 0x523);
    GT_MEMBER(u32, match_id, 0x548);
    GT_MEMBER(u32, second_match_id, 0x54c);
    GT_MEMBER(u32, f550, 0x550);
};

GT_STRUCT(Object_088E5750_vtable, 0x3c) {
    GT_STRUCT_BEGIN(Object_088E5750_vtable, 0x3c)
    GT_MEMBER(u32, method, 0x38);
};

GT_STRUCT(Object_088E5A34_child, 0x4) {
    GT_STRUCT_BEGIN(Object_088E5A34_child, 0x4)
    GT_MEMBER(Ptr<Object_088E5A34_table>, table, 0x0);
};

GT_STRUCT(Object_088E5A34_table, 0x30) {
    GT_STRUCT_BEGIN(Object_088E5A34_table, 0x30)
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_088E5C88_entry, 0x8c) {
    GT_STRUCT_BEGIN(Object_088E5C88_entry, 0x8c)
    GT_MEMBER(u16, key, 0x0);
    GT_MEMBER(u32, f80, 0x80);
    GT_MEMBER(u32, f84, 0x84);
    GT_MEMBER(u8, f88, 0x88);
    GT_MEMBER(u8, f89, 0x89);
};

GT_STRUCT(Object_088E5C88_base, 0x94) {
    GT_STRUCT_BEGIN(Object_088E5C88_base, 0x94)
    GT_MEMBER(Object_088E5C88_entry, f8, 0x8);
};

GT_STRUCT(Object_088E5E60_found, 0x30) {
    GT_STRUCT_BEGIN(Object_088E5E60_found, 0x30)
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_088E5E60_other, 0x30) {
    GT_STRUCT_BEGIN(Object_088E5E60_other, 0x30)
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_088E5E60_record, 0x20) {
    GT_STRUCT_BEGIN(Object_088E5E60_record, 0x20)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_088E5FE4_record, 0xc) {
    GT_STRUCT_BEGIN(Object_088E5FE4_record, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_088E60B4, 0x8) {
    GT_STRUCT_BEGIN(Object_088E60B4, 0x8)
    GT_MEMBER(Ptr<Object_088EC56C_2>, f0, 0x0);
    GT_MEMBER(Ptr<Object_088EC56C_2>, f4, 0x4);
};

GT_STRUCT(Object_088E6250_table, 0x94) {
    GT_STRUCT_BEGIN(Object_088E6250_table, 0x94)
    GT_MEMBER(u32, process_queue_callback, 0x10);
    GT_MEMBER(u32, target, 0x90);
};

GT_STRUCT(Object_088E642C, 0x4) {
    GT_STRUCT_BEGIN(Object_088E642C, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088E642C_record, 0x38) {
    GT_STRUCT_BEGIN(Object_088E642C_record, 0x38)
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_088E649C_member, 0xb) {
    GT_STRUCT_BEGIN(Object_088E649C_member, 0xb)
    GT_MEMBER(u8, fA, 0xa);
};

GT_STRUCT(Object_088E649C_target, 0xb) {
    GT_STRUCT_BEGIN(Object_088E649C_target, 0xb)
    GT_MEMBER(u8, fA, 0xa);
};

GT_STRUCT(Object_088E66C0_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_088E66C0_entry, 0x8)
    GT_MEMBER(u8, f7, 0x7);
};

GT_STRUCT(Object_088E672C_entry, 0xb) {
    GT_STRUCT_BEGIN(Object_088E672C_entry, 0xb)
    GT_MEMBER(u8, f7, 0x7);
    GT_MEMBER(u8, kind, 0xa);
};

GT_STRUCT(Object_088E672C_first, 0xb) {
    GT_STRUCT_BEGIN(Object_088E672C_first, 0xb)
    GT_MEMBER(u8, kind, 0xa);
};

GT_STRUCT(Object_088E698C_record, 0x9) {
    GT_STRUCT_BEGIN(Object_088E698C_record, 0x9)
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_088E6A14_record, 0xa) {
    GT_STRUCT_BEGIN(Object_088E6A14_record, 0xa)
    GT_MEMBER(u8, selection, 0x9);
};

GT_STRUCT(Object_088E6A9C_found, 0x30) {
    GT_STRUCT_BEGIN(Object_088E6A9C_found, 0x30)
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_088E6B0C_answer, 0x7) {
    GT_STRUCT_BEGIN(Object_088E6B0C_answer, 0x7)
    GT_MEMBER(u8, is_marked, 0x6);
};

GT_STRUCT(Object_088E6B84_record, 0x7) {
    GT_STRUCT_BEGIN(Object_088E6B84_record, 0x7)
    GT_MEMBER(u8, is_marked, 0x6);
};

GT_STRUCT(Object_088E6C00, 0x4) {
    GT_STRUCT_BEGIN(Object_088E6C00, 0x4)
    GT_MEMBER(Ptr<Object_088E6C00_obj>, f0, 0x0);
};

GT_STRUCT(Object_088E6C00_answer, 0x7) {
    GT_STRUCT_BEGIN(Object_088E6C00_answer, 0x7)
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, is_marked, 0x6);
};

GT_STRUCT(Object_088E6C00_obj, 0x4) {
    GT_STRUCT_BEGIN(Object_088E6C00_obj, 0x4)
    GT_MEMBER(Ptr<Object_088E6C00_obj_0>, f0, 0x0);
};

GT_STRUCT(Object_088E6C00_obj_0, 0x54) {
    GT_STRUCT_BEGIN(Object_088E6C00_obj_0, 0x54)
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_088E6C80, 0x4) {
    GT_STRUCT_BEGIN(Object_088E6C80, 0x4)
    GT_MEMBER(Ptr<Object_088E6C80_obj>, f0, 0x0);
};

GT_STRUCT(Object_088E6C80_answer, 0x7) {
    GT_STRUCT_BEGIN(Object_088E6C80_answer, 0x7)
    GT_MEMBER(u8, is_marked, 0x6);
};

GT_STRUCT(Object_088E6C80_obj, 0x4) {
    GT_STRUCT_BEGIN(Object_088E6C80_obj, 0x4)
    GT_MEMBER(Ptr<Object_088E6C80_obj_0>, method_table, 0x0);
};

GT_STRUCT(Object_088E6C80_obj_0, 0x54) {
    GT_STRUCT_BEGIN(Object_088E6C80_obj_0, 0x54)
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_088E6D00, 0x4) {
    GT_STRUCT_BEGIN(Object_088E6D00, 0x4)
    GT_MEMBER(Ptr<Object_088E6D00_obj>, f0, 0x0);
};

GT_STRUCT(Object_088E6D00_obj, 0x4) {
    GT_STRUCT_BEGIN(Object_088E6D00_obj, 0x4)
    GT_MEMBER(Ptr<Object_088E6D00_obj_0>, method_table, 0x0);
};

GT_STRUCT(Object_088E6D00_obj_0, 0x54) {
    GT_STRUCT_BEGIN(Object_088E6D00_obj_0, 0x54)
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_088E6D90_found, 0x28) {
    GT_STRUCT_BEGIN(Object_088E6D90_found, 0x28)
    GT_MEMBER(u32, low_word, 0x20);
    GT_MEMBER(u32, high_word, 0x24);
};

GT_STRUCT(Object_088E6F94_found, 0x1e) {
    GT_STRUCT_BEGIN(Object_088E6F94_found, 0x1e)
    GT_MEMBER(s16, halfword, 0x1c);
};

GT_STRUCT(Object_088E7004, 0x4) {
    GT_STRUCT_BEGIN(Object_088E7004, 0x4)
    GT_MEMBER(Ptr<Object_088E7004_current>, state, 0x0);
};

GT_STRUCT(Object_088E7004_current, 0x54c) {
    GT_STRUCT_BEGIN(Object_088E7004_current, 0x54c)
    GT_MEMBER(s32, number, 0x548);
};

GT_STRUCT(Object_088E7004_item, 0x3c) {
    GT_STRUCT_BEGIN(Object_088E7004_item, 0x3c)
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_088E70C0, 0x10) {
    GT_STRUCT_BEGIN(Object_088E70C0, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, entry_index, 0x4);
    GT_MEMBER(Ptr<Object_08865F04_2>, owner, 0x8);
    GT_MEMBER(Ptr<Object_088E7430_object>, indexed_object, 0xc);
};

GT_STRUCT(Object_088E7178_given, 0x18) {
    GT_STRUCT_BEGIN(Object_088E7178_given, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_088E71B0_given, 0x78) {
    GT_STRUCT_BEGIN(Object_088E71B0_given, 0x78)
    GT_MEMBER(u32, f74, 0x74);
};

GT_STRUCT(Object_088E7228_found, 0x80) {
    GT_STRUCT_BEGIN(Object_088E7228_found, 0x80)
    GT_MEMBER(u32, entry_word, 0x7c);
};

GT_STRUCT(Object_088E72E0_table, 0x148) {
    GT_STRUCT_BEGIN(Object_088E72E0_table, 0x148)
    GT_MEMBER(u32[1], f144, 0x144);
};

GT_STRUCT(Object_088E7380_given, 0x199) {
    GT_STRUCT_BEGIN(Object_088E7380_given, 0x199)
    GT_MEMBER(u8, f198, 0x198);
};

GT_STRUCT(Object_088E73BC_given, 0x19a) {
    GT_STRUCT_BEGIN(Object_088E73BC_given, 0x19a)
    GT_MEMBER(u8, f199, 0x199);
};

GT_STRUCT(Object_088E7430_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088E7430_object, 0x4)
    GT_MEMBER(Ptr<Object_088E7430_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_088E7430_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_088E7430_object_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_088E7468_given, 0x3d) {
    GT_STRUCT_BEGIN(Object_088E7468_given, 0x3d)
    GT_MEMBER(u8, f3C, 0x3c);
};

GT_STRUCT(Object_088E7568_given, 0x27) {
    GT_STRUCT_BEGIN(Object_088E7568_given, 0x27)
    GT_MEMBER(u8, f26, 0x26);
};

GT_STRUCT(Object_088E75A0_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_088E75A0_entry, 0x4)
    GT_MEMBER(Ptr<Object_088E75A0_entry_0>, method_table, 0x0);
};

GT_STRUCT(Object_088E75A0_entry_0, 0x5c) {
    GT_STRUCT_BEGIN(Object_088E75A0_entry_0, 0x5c)
    GT_MEMBER(u32, f58, 0x58);
};

GT_STRUCT(Object_088E76D0, 0x80) {
    GT_STRUCT_BEGIN(Object_088E76D0, 0x80)
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32[20], f30, 0x30);
};

GT_STRUCT(Object_088E7730, 0x80) {
    GT_STRUCT_BEGIN(Object_088E7730, 0x80)
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32[20], f30, 0x30);
};

GT_STRUCT(Object_088E7790, 0x80) {
    GT_STRUCT_BEGIN(Object_088E7790, 0x80)
    GT_MEMBER(Ptr<Object_08865F04_2>, owner, 0x0);
    GT_MEMBER(Ptr<Object_08861CB0_1>, f4, 0x4);
    GT_MEMBER(Ptr<Object_0888B208>, next, 0x8);
    GT_MEMBER(Ptr<Object_088CEF14_4>, fC, 0xc);
    GT_MEMBER(u32, entry_index, 0x10);
    GT_MEMBER(u32, countdown, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, slot_index, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, previous_mark, 0x24);
    GT_MEMBER(u32, delta, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32[20], slot_deltas, 0x30);
};

GT_STRUCT(Object_088E77D0_found, 0x78) {
    GT_STRUCT_BEGIN(Object_088E77D0_found, 0x78)
    GT_MEMBER(u32, mark, 0x74);
};

GT_STRUCT(Object_088E7894_made, 0x4) {
    GT_STRUCT_BEGIN(Object_088E7894_made, 0x4)
    GT_MEMBER(Ptr<Object_088E7894_made_table>, f0, 0x0);
};

GT_STRUCT(Object_088E7894_made_table, 0x20) {
    GT_STRUCT_BEGIN(Object_088E7894_made_table, 0x20)
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, method, 0x1c);
};

GT_STRUCT(Object_088E7A04_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088E7A04_object, 0x4)
    GT_MEMBER(Ptr<Object_088E7A04_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_088E7A04_object_0, 0x20) {
    GT_STRUCT_BEGIN(Object_088E7A04_object_0, 0x20)
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_088E7BEC_current, 0x1c) {
    GT_STRUCT_BEGIN(Object_088E7BEC_current, 0x1c)
    GT_MEMBER(float, base, 0x0);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_088E7BEC_found, 0x4) {
    GT_STRUCT_BEGIN(Object_088E7BEC_found, 0x4)
    GT_MEMBER(Ptr<Object_088E7BEC_found_0>, method_table, 0x0);
};

GT_STRUCT(Object_088E7BEC_found_0, 0x20) {
    GT_STRUCT_BEGIN(Object_088E7BEC_found_0, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_088E7BEC_second, 0x4) {
    GT_STRUCT_BEGIN(Object_088E7BEC_second, 0x4)
    GT_MEMBER(Ptr<Object_088E7BEC_second_0>, method_table, 0x0);
};

GT_STRUCT(Object_088E7BEC_second_0, 0x78) {
    GT_STRUCT_BEGIN(Object_088E7BEC_second_0, 0x78)
    GT_MEMBER(u32, f50, 0x50);
    GT_MEMBER(u32, f5C, 0x5c);
    GT_MEMBER(u32, f74, 0x74);
};

GT_STRUCT(Object_088E7BEC_table_first, 0x4) {
    GT_STRUCT_BEGIN(Object_088E7BEC_table_first, 0x4)
    GT_MEMBER(Ptr<Object_088E7BEC_table_first_0>, method_table, 0x0);
};

GT_STRUCT(Object_088E7BEC_table_first_0, 0x18) {
    GT_STRUCT_BEGIN(Object_088E7BEC_table_first_0, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_088E7BEC_third, 0x4) {
    GT_STRUCT_BEGIN(Object_088E7BEC_third, 0x4)
    GT_MEMBER(Ptr<Object_088E7BEC_third_0>, method_table, 0x0);
};

GT_STRUCT(Object_088E7BEC_third_0, 0x78) {
    GT_STRUCT_BEGIN(Object_088E7BEC_third_0, 0x78)
    GT_MEMBER(u32, f50, 0x50);
    GT_MEMBER(u32, f60, 0x60);
    GT_MEMBER(u32, f74, 0x74);
};

GT_STRUCT(Object_088E7E94_2B0, 0x30) {
    GT_STRUCT_BEGIN(Object_088E7E94_2B0, 0x30)
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_088E7EBC_mirror, 0x3d) {
    GT_STRUCT_BEGIN(Object_088E7EBC_mirror, 0x3d)
    GT_MEMBER(u8, mirrored_index, 0x3c);
};

GT_STRUCT(Object_088E7EDC, 0x2e8) {
    GT_STRUCT_BEGIN(Object_088E7EDC, 0x2e8)
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u8, f2A0, 0x2a0);
    GT_MEMBER(u8, f2A1, 0x2a1);
    GT_MEMBER(Ptr<Object_088E7EDC_child>, child, 0x2e4);
};

GT_STRUCT(Object_088E7EDC_child, 0x3f) {
    GT_STRUCT_BEGIN(Object_088E7EDC_child, 0x3f)
    GT_MEMBER(u8, f3D, 0x3d);
    GT_MEMBER(u8, f3E, 0x3e);
};

GT_STRUCT(Object_088E7F48, 0x2e8) {
    GT_STRUCT_BEGIN(Object_088E7F48, 0x2e8)
    GT_MEMBER(u32, lock_state, 0x1c);
    GT_MEMBER(u8, mirrored_byte, 0x22);
    GT_MEMBER(Ptr<Object_088E7F48_child>, child, 0x2e4);
};

GT_STRUCT(Object_088E7F48_child, 0x2) {
    GT_STRUCT_BEGIN(Object_088E7F48_child, 0x2)
    GT_MEMBER(u8, mirrored_byte, 0x1);
};

GT_STRUCT(Object_088E7FA4_2, 0x8) {
    GT_STRUCT_BEGIN(Object_088E7FA4_2, 0x8)
    GT_MEMBER(u32, component_bits, 0x4);
};

GT_STRUCT(Object_088E8184, 0x2e8) {
    GT_STRUCT_BEGIN(Object_088E8184, 0x2e8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_088E8184_holder>, holder, 0xc);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8, busy, 0x11);
    GT_MEMBER(u8, f12, 0x12);
    GT_MEMBER(u8, f13, 0x13);
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(u8, f15, 0x15);
    GT_MEMBER(u8, f16, 0x16);
    GT_MEMBER(u8, f17, 0x17);
    GT_MEMBER(u8, f19, 0x19);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u16, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(Object_0888C228_1, race_times_state, 0x30);
    GT_MEMBER(u32, f1FC, 0x1fc);
    GT_MEMBER(u8, f2A0, 0x2a0);
    GT_MEMBER(u8, f2A1, 0x2a1);
    GT_MEMBER(u8, f2A2, 0x2a2);
    GT_MEMBER(u32[3], f2A4, 0x2a4);
    GT_MEMBER(u8, f2B7, 0x2b7);
    GT_MEMBER(u32, f2B8, 0x2b8);
    GT_MEMBER(u32, f2BC, 0x2bc);
    GT_MEMBER(u32, f2C0, 0x2c0);
    GT_MEMBER(u32, f2C4, 0x2c4);
    GT_MEMBER(u32, f2D8, 0x2d8);
    GT_MEMBER(u32, f2DC, 0x2dc);
    GT_MEMBER(u32, f2E0, 0x2e0);
    GT_MEMBER(u32, f2E4, 0x2e4);
};

GT_STRUCT(Object_088E8184_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_088E8184_holder, 0x4)
    GT_MEMBER(Ptr<Object_088E8184_holder_0>, f0, 0x0);
};

GT_STRUCT(Object_088E8184_holder_0, 0xd4) {
    GT_STRUCT_BEGIN(Object_088E8184_holder_0, 0xd4)
    GT_MEMBER(u32, fD0, 0xd0);
};

GT_STRUCT(Object_088E82AC_mirror, 0x40) {
    GT_STRUCT_BEGIN(Object_088E82AC_mirror, 0x40)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, stamp_low, 0x18);
    GT_MEMBER(u32, stamp_high, 0x1c);
    GT_MEMBER(u32[3], f20, 0x20);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(s8, wanted_second, 0x34);
    GT_MEMBER(s8, wanted, 0x35);
    GT_MEMBER(u8, f36, 0x36);
    GT_MEMBER(u8, f37, 0x37);
    GT_MEMBER(u32, mode, 0x38);
    GT_MEMBER(s8, value_b, 0x3d);
    GT_MEMBER(s8, value_a, 0x3e);
    GT_MEMBER(u8, f3F, 0x3f);
};

GT_STRUCT(Object_088E832C, 0x2e8) {
    GT_STRUCT_BEGIN(Object_088E832C, 0x2e8)
    GT_MEMBER(u8, attached_byte, 0x18);
    GT_MEMBER(Ptr<Object_088E832C_result>, f2E4, 0x2e4);
};

GT_STRUCT(Object_088E832C_result, 0x37) {
    GT_STRUCT_BEGIN(Object_088E832C_result, 0x37)
    GT_MEMBER(u8, f36, 0x36);
};

GT_STRUCT(Object_088E8348_given, 0x6) {
    GT_STRUCT_BEGIN(Object_088E8348_given, 0x6)
    GT_MEMBER(u8, f5, 0x5);
};

GT_STRUCT(Object_088E8394_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088E8394_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088E8394_answer, 0x8) {
    GT_STRUCT_BEGIN(Object_088E8394_answer, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
};

GT_STRUCT(Object_088E845C, 0x2e8) {
    GT_STRUCT_BEGIN(Object_088E845C, 0x2e8)
    GT_MEMBER(u32, f2E0, 0x2e0);
    GT_MEMBER(u32, f2E4, 0x2e4);
};

GT_STRUCT(Object_088E84B8, 0x2e8) {
    GT_STRUCT_BEGIN(Object_088E84B8, 0x2e8)
    GT_MEMBER(u32, link, 0x1c);
    GT_MEMBER(u32, time_low, 0x2d8);
    GT_MEMBER(u32, time_high, 0x2dc);
    GT_MEMBER(Ptr<Object_088E84B8_target>, f2E4, 0x2e4);
};

GT_STRUCT(Object_088E84B8_target, 0x20) {
    GT_STRUCT_BEGIN(Object_088E84B8_target, 0x20)
    GT_MEMBER(u32, time_low, 0x18);
    GT_MEMBER(u32, time_high, 0x1c);
};

GT_STRUCT(Object_088E84E4, 0x57) {
    GT_STRUCT_BEGIN(Object_088E84E4, 0x57)
    GT_MEMBER(Object_088D0918, timestamp_sentinels, 0x30);
};

GT_STRUCT(Object_088E862C, 0x2e8) {
    GT_STRUCT_BEGIN(Object_088E862C, 0x2e8)
    GT_MEMBER(u32, answer, 0x1c);
    GT_MEMBER(Ptr<Object_088E862C_inner>, inner, 0x2e4);
};

GT_STRUCT(Object_088E862C_inner, 0x37) {
    GT_STRUCT_BEGIN(Object_088E862C_inner, 0x37)
    GT_MEMBER(u8, pending_kind, 0x36);
};

GT_STRUCT(Object_088E864C, 0x2e8) {
    GT_STRUCT_BEGIN(Object_088E864C, 0x2e8)
    GT_MEMBER(u8, pending_kind, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(Ptr<Object_088E864C_record>, f2E4, 0x2e4);
};

GT_STRUCT(Object_088E864C_record, 0x37) {
    GT_STRUCT_BEGIN(Object_088E864C_record, 0x37)
    GT_MEMBER(u8, kind, 0x36);
};

GT_STRUCT(Object_088E8688_entry, 0x6) {
    GT_STRUCT_BEGIN(Object_088E8688_entry, 0x6)
    GT_MEMBER(u8, linked_entry_flag, 0x5);
};

GT_STRUCT(Object_088E86D0_entry, 0x6) {
    GT_STRUCT_BEGIN(Object_088E86D0_entry, 0x6)
    GT_MEMBER(s8, f5, 0x5);
};

GT_STRUCT(Object_088E8778_entry, 0x6) {
    GT_STRUCT_BEGIN(Object_088E8778_entry, 0x6)
    GT_MEMBER(u8, f5, 0x5);
};

GT_STRUCT(Object_088E884C_1, 0x18) {
    GT_STRUCT_BEGIN(Object_088E884C_1, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08B8F680, f8, 0x8);
};

GT_STRUCT(Object_088E89CC, 0x2f8) {
    GT_STRUCT_BEGIN(Object_088E89CC, 0x2f8)
    GT_MEMBER(u8, f13, 0x13);
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(Object_088D08B0, f30, 0x30);
};

GT_STRUCT(Object_088E8A24_mirror, 0x34) {
    GT_STRUCT_BEGIN(Object_088E8A24_mirror, 0x34)
    GT_MEMBER(u32, mirrored_word, 0x30);
};

GT_STRUCT(Object_088E8A84_slot, 0x8) {
    GT_STRUCT_BEGIN(Object_088E8A84_slot, 0x8)
    GT_MEMBER(u32, owner, 0x0);
    GT_MEMBER(u8, attached_byte, 0x4);
};

GT_STRUCT(Object_088E90F0, 0x2f8) {
    GT_STRUCT_BEGIN(Object_088E90F0, 0x2f8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8, f11, 0x11);
    GT_MEMBER(u8, f12, 0x12);
    GT_MEMBER(u8, f13, 0x13);
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(u8, f15, 0x15);
    GT_MEMBER(u8, f16, 0x16);
    GT_MEMBER(u8, f17, 0x17);
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(u8, f19, 0x19);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u16, f20, 0x20);
    GT_MEMBER(u8, f22, 0x22);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f1FC, 0x1fc);
    GT_MEMBER(u8, f2A0, 0x2a0);
    GT_MEMBER(u8, f2A1, 0x2a1);
    GT_MEMBER(u8, f2A2, 0x2a2);
    GT_MEMBER(u32[3], f2A4, 0x2a4);
    GT_MEMBER(Ptr<Object_088E90F0_block>, block, 0x2b0);
    GT_MEMBER(u8, f2B4, 0x2b4);
    GT_MEMBER(u8, f2B5, 0x2b5);
    GT_MEMBER(u8, f2B6, 0x2b6);
    GT_MEMBER(u8, f2B7, 0x2b7);
    GT_MEMBER(u32, f2B8, 0x2b8);
    GT_MEMBER(u32, f2BC, 0x2bc);
    GT_MEMBER(u32, f2C0, 0x2c0);
    GT_MEMBER(u32, f2C4, 0x2c4);
    GT_MEMBER(u32, f2C8, 0x2c8);
    GT_MEMBER(u32, f2D0, 0x2d0);
    GT_MEMBER(u32, f2D4, 0x2d4);
    GT_MEMBER(u32, f2D8, 0x2d8);
    GT_MEMBER(u32, f2DC, 0x2dc);
    GT_MEMBER(u32, f2E0, 0x2e0);
    GT_MEMBER(u32, f2E4, 0x2e4);
    GT_MEMBER(u32, method_table, 0x2e8);
    GT_MEMBER(u32, f2EC, 0x2ec);
    GT_MEMBER(u32, f2F0, 0x2f0);
    GT_MEMBER(u32, f2F4, 0x2f4);
};

GT_STRUCT(Object_088E90F0_block, 0xf0) {
    GT_STRUCT_BEGIN(Object_088E90F0_block, 0xf0)
    GT_MEMBER(Object_08ACD404_1, lock, 0x0);
};

GT_STRUCT(Object_088E939C, 0x2f8) {
    GT_STRUCT_BEGIN(Object_088E939C, 0x2f8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8, f11, 0x11);
    GT_MEMBER(u8, f12, 0x12);
    GT_MEMBER(u8, f13, 0x13);
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(u8, f15, 0x15);
    GT_MEMBER(u8, f16, 0x16);
    GT_MEMBER(u8, f17, 0x17);
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(u8, f19, 0x19);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u16, f20, 0x20);
    GT_MEMBER(u8, f22, 0x22);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f1FC, 0x1fc);
    GT_MEMBER(u8, f2A0, 0x2a0);
    GT_MEMBER(u8, f2A1, 0x2a1);
    GT_MEMBER(u8, f2A2, 0x2a2);
    GT_MEMBER(u32[3], f2A4, 0x2a4);
    GT_MEMBER(Ptr<Object_088E939C_s1>, f2B0, 0x2b0);
    GT_MEMBER(u8, f2B4, 0x2b4);
    GT_MEMBER(u8, f2B5, 0x2b5);
    GT_MEMBER(u8, f2B6, 0x2b6);
    GT_MEMBER(u8, f2B7, 0x2b7);
    GT_MEMBER(u32, f2B8, 0x2b8);
    GT_MEMBER(u32, f2BC, 0x2bc);
    GT_MEMBER(u32, f2C0, 0x2c0);
    GT_MEMBER(u32, f2C4, 0x2c4);
    GT_MEMBER(u32, f2C8, 0x2c8);
    GT_MEMBER(u32, f2D0, 0x2d0);
    GT_MEMBER(u32, f2D4, 0x2d4);
    GT_MEMBER(u32, f2D8, 0x2d8);
    GT_MEMBER(u32, f2DC, 0x2dc);
    GT_MEMBER(u32, f2E0, 0x2e0);
    GT_MEMBER(u32, f2E4, 0x2e4);
    GT_MEMBER(u32, f2E8, 0x2e8);
    GT_MEMBER(u32, f2EC, 0x2ec);
    GT_MEMBER(u32, f2F0, 0x2f0);
    GT_MEMBER(u32, f2F4, 0x2f4);
};

GT_STRUCT(Object_088E939C_s1, 0xf0) {
    GT_STRUCT_BEGIN(Object_088E939C_s1, 0xf0)
    GT_MEMBER(Object_08ACD404_1, lock, 0x0);
};

GT_STRUCT(Object_088E9504, 0x14) {
    GT_STRUCT_BEGIN(Object_088E9504, 0x14)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_088E97B0_2, 0x138) {
    GT_STRUCT_BEGIN(Object_088E97B0_2, 0x138)
    GT_MEMBER(Ptr<Object_088E97B0_listener>, listener, 0x134);
};

GT_STRUCT(Object_088E97B0_listener, 0x4) {
    GT_STRUCT_BEGIN(Object_088E97B0_listener, 0x4)
    GT_MEMBER(u32, table, 0x0);
};

GT_STRUCT(Object_088E9804_2, 0x138) {
    GT_STRUCT_BEGIN(Object_088E9804_2, 0x138)
    GT_MEMBER(Ptr<Object_088E9804_inner>, inner, 0x134);
};

GT_STRUCT(Object_088E9804_inner, 0x4) {
    GT_STRUCT_BEGIN(Object_088E9804_inner, 0x4)
    GT_MEMBER(Ptr<Object_088E9804_table>, table, 0x0);
};

GT_STRUCT(Object_088E9804_table, 0x90) {
    GT_STRUCT_BEGIN(Object_088E9804_table, 0x90)
    GT_MEMBER(u32, callback, 0x8c);
};

GT_STRUCT(Object_088E9838_first, 0x18) {
    GT_STRUCT_BEGIN(Object_088E9838_first, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_088E9838_from_record, 0x1c) {
    GT_STRUCT_BEGIN(Object_088E9838_from_record, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_088E9838_record, 0x54) {
    GT_STRUCT_BEGIN(Object_088E9838_record, 0x54)
    GT_MEMBER(float, boost_ratio, 0x50);
};

GT_STRUCT(Object_088E9838_third, 0x18) {
    GT_STRUCT_BEGIN(Object_088E9838_third, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_088E9838_to_record, 0x1c) {
    GT_STRUCT_BEGIN(Object_088E9838_to_record, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_088EAA34, 0x598) {
    GT_STRUCT_BEGIN(Object_088EAA34, 0x598)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08B089DC>, fA8, 0xa8);
    GT_MEMBER(u32, state, 0x4e8);
    GT_MEMBER(u32, f530, 0x530);
    GT_MEMBER(Ptr<Object_08B08450>, manager, 0x538);
    GT_MEMBER(u32, f560, 0x560);
    GT_MEMBER(u32, f564, 0x564);
    GT_MEMBER(u32, f568, 0x568);
    GT_MEMBER(u32, f570, 0x570);
    GT_MEMBER(u32, f574, 0x574);
    GT_MEMBER(u32, first_id, 0x578);
    GT_MEMBER(u32, third_id, 0x57c);
    GT_MEMBER(u32, second_id, 0x580);
    GT_MEMBER(u32, fourth_id, 0x584);
    GT_MEMBER(u8, done, 0x588);
    GT_MEMBER(u32, sixth_id, 0x58c);
    GT_MEMBER(u32, sixth_first, 0x590);
    GT_MEMBER(u32, sixth_second, 0x594);
};

GT_STRUCT(Object_088EAB7C_vtable, 0xe4) {
    GT_STRUCT_BEGIN(Object_088EAB7C_vtable, 0xe4)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, send_request, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, submit_record, 0x34);
    GT_MEMBER(u32, update_state, 0x40);
    GT_MEMBER(u32, f4C, 0x4c);
    GT_MEMBER(u32, enter_state_four, 0x54);
    GT_MEMBER(u32, send_pending, 0x5c);
    GT_MEMBER(u32, ownership_check, 0x90);
    GT_MEMBER(u32, f9C, 0x9c);
    GT_MEMBER(u32, fA4, 0xa4);
    GT_MEMBER(u32, fB0, 0xb0);
    GT_MEMBER(u32, clear_handler, 0xd8);
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_088EB088, 0x5bc) {
    GT_STRUCT_BEGIN(Object_088EB088, 0x5bc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08B089DC>, pending_object, 0xa8);
    GT_MEMBER(u32, state, 0x4e8);
    GT_MEMBER(u32, f530, 0x530);
    GT_MEMBER(Ptr<Object_08B08450>, manager, 0x538);
    GT_MEMBER(u32, f558, 0x558);
    GT_MEMBER(u32, f55C, 0x55c);
    GT_MEMBER(u32, poll_count, 0x560);
    GT_MEMBER(u32, f564, 0x564);
    GT_MEMBER(u32, f568, 0x568);
    GT_MEMBER(u32, f570, 0x570);
    GT_MEMBER(u32, f574, 0x574);
    GT_MEMBER(u32, first_id, 0x578);
    GT_MEMBER(u32, third_id, 0x57c);
    GT_MEMBER(u32, second_id, 0x580);
    GT_MEMBER(u32, fourth_id, 0x584);
    GT_MEMBER(u8, done, 0x588);
    GT_MEMBER(u32, f58C, 0x58c);
    GT_MEMBER(u32, detail, 0x590);
    GT_MEMBER(u32, detail_value, 0x594);
    GT_MEMBER(u32[4], f598, 0x598);
    GT_MEMBER(u32[4], f5A8, 0x5a8);
    GT_MEMBER(u8, f5B8, 0x5b8);
    GT_MEMBER(u8, f5B9, 0x5b9);
};

GT_STRUCT(Object_088EB1BC, 0x53c) {
    GT_STRUCT_BEGIN(Object_088EB1BC, 0x53c)
    GT_MEMBER(Ptr<Object_088EB1BC_object>, f538, 0x538);
};

GT_STRUCT(Object_088EB1BC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088EB1BC_object, 0x4)
    GT_MEMBER(Ptr<Object_088EB1BC_table>, table, 0x0);
};

GT_STRUCT(Object_088EB1BC_table, 0x90) {
    GT_STRUCT_BEGIN(Object_088EB1BC_table, 0x90)
    GT_MEMBER(u32, target, 0x8c);
};

GT_STRUCT(Object_088EB1D4, 0x598) {
    GT_STRUCT_BEGIN(Object_088EB1D4, 0x598)
    GT_MEMBER(u32, f590, 0x590);
    GT_MEMBER(u32, duration, 0x594);
};

GT_STRUCT(Object_088EB1F0, 0x598) {
    GT_STRUCT_BEGIN(Object_088EB1F0, 0x598)
    GT_MEMBER(u32, f594, 0x594);
};

GT_STRUCT(Object_088EB1F8_1, 0x574) {
    GT_STRUCT_BEGIN(Object_088EB1F8_1, 0x574)
    GT_MEMBER(u32, f570, 0x570);
};

GT_STRUCT(Object_088EB208_1, 0x578) {
    GT_STRUCT_BEGIN(Object_088EB208_1, 0x578)
    GT_MEMBER(u32, count, 0x574);
};

GT_STRUCT(Object_088EB300, 0x53c) {
    GT_STRUCT_BEGIN(Object_088EB300, 0x53c)
    GT_MEMBER(u32, f530, 0x530);
    GT_MEMBER(Ptr<Object_088EB30C_object>, attached_object, 0x538);
};

GT_STRUCT(Object_088EB30C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088EB30C_object, 0x4)
    GT_MEMBER(Ptr<Object_088EB30C_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_088EB30C_object_0, 0xa8) {
    GT_STRUCT_BEGIN(Object_088EB30C_object_0, 0xa8)
    GT_MEMBER(u32, fA4, 0xa4);
};

GT_STRUCT(Object_088EB35C, 0x53c) {
    GT_STRUCT_BEGIN(Object_088EB35C, 0x53c)
    GT_MEMBER(u32, component, 0x538);
};

GT_STRUCT(Object_088EB388, 0x53c) {
    GT_STRUCT_BEGIN(Object_088EB388, 0x53c)
    GT_MEMBER(Ptr<Object_088EB388_self>, member, 0x538);
};

GT_STRUCT(Object_088EB388_self, 0x4) {
    GT_STRUCT_BEGIN(Object_088EB388_self, 0x4)
    GT_MEMBER(Ptr<Object_088EB388_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_088EB388_vtable, 0xb8) {
    GT_STRUCT_BEGIN(Object_088EB388_vtable, 0xb8)
    GT_MEMBER(u32, fB4, 0xb4);
};

GT_STRUCT(Object_088EB3B0, 0x55c) {
    GT_STRUCT_BEGIN(Object_088EB3B0, 0x55c)
    GT_MEMBER(u32, f530, 0x530);
    GT_MEMBER(u32, f538, 0x538);
    GT_MEMBER(u32, f558, 0x558);
};

GT_STRUCT(Object_088EB410_28, 0x28) {
    GT_STRUCT_BEGIN(Object_088EB410_28, 0x28)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_088EB410_468, 0x8) {
    GT_STRUCT_BEGIN(Object_088EB410_468, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088EB410_488, 0x8) {
    GT_STRUCT_BEGIN(Object_088EB410_488, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088ED494, 0x14) {
    GT_STRUCT_BEGIN(Object_088ED494, 0x14)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08861538_2>, record_buffer, 0xc);
    GT_MEMBER(u32, count, 0x10);
};

GT_STRUCT(Object_088EB410, 0x584) {
    GT_STRUCT_BEGIN(Object_088EB410, 0x584)
    GT_MEMBER(Ptr<Object_088E444C_table>, method_table, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(Object_088EB410_28[4], children, 0x28);
    GT_MEMBER(Ptr<Object_088ED6F4_object>, child_object, 0x114);
    GT_MEMBER(Ptr<Object_088EEEB0>, f118, 0x118);
    GT_MEMBER(Ptr<s16>, entry_table, 0x11c);
    GT_MEMBER(Ptr<Object_088E5148_block>, halfword_data, 0x120);
    GT_MEMBER(u32, halfword_count, 0x124);
    GT_MEMBER(Object_088E4C28_first, first_record, 0x128);
    GT_MEMBER(Object_088E4C28_second, second_record, 0x178);
    GT_MEMBER(u32, f1F0, 0x1f0);
    GT_MEMBER(u32, f1F8, 0x1f8);
    GT_MEMBER(u32, ready_flag, 0x200);
    GT_MEMBER(u32, wide_low, 0x208);
    GT_MEMBER(u32, wide_high, 0x20c);
    GT_MEMBER(Object_088EB410_468[4], f468, 0x468);
    GT_MEMBER(Object_088EB410_488[4], f488, 0x488);
    GT_MEMBER(s8[4], f4AC, 0x4ac);
    GT_MEMBER(s8[4], locked_bytes, 0x4b0);
    GT_MEMBER(u8[12], f4B4, 0x4b4);
    GT_MEMBER(Object_088ED494, lock_state, 0x4c0);
    GT_MEMBER(u32, f4E0, 0x4e0);
    GT_MEMBER(u32, f4E4, 0x4e4);
    GT_MEMBER(u32, f4E8, 0x4e8);
    GT_MEMBER(u32, f4EC, 0x4ec);
    GT_MEMBER(u32, f4F0, 0x4f0);
    GT_MEMBER(u32, f4F4, 0x4f4);
    GT_MEMBER(u32, flagged_low, 0x500);
    GT_MEMBER(u32, flagged_high, 0x504);
    GT_MEMBER(u32, f508, 0x508);
    GT_MEMBER(u32, f50C, 0x50c);
    GT_MEMBER(u32, f510, 0x510);
    GT_MEMBER(u8, f514, 0x514);
    GT_MEMBER(u32, f518, 0x518);
    GT_MEMBER(u32, f51C, 0x51c);
    GT_MEMBER(u8, is_active, 0x521);
    GT_MEMBER(u8, f524, 0x524);
    GT_MEMBER(u8, is_flagged, 0x525);
    GT_MEMBER(u8, companion_flag, 0x526);
    GT_MEMBER(u8, f528, 0x528);
    GT_MEMBER(u8, f529, 0x529);
    GT_MEMBER(u8, ordering, 0x52a);
    GT_MEMBER(u8, has_present_slots, 0x52b);
    GT_MEMBER(u8, has_flagged_pair, 0x52c);
    GT_MEMBER(s8, record_mark, 0x52d);
    GT_MEMBER(s8, selection, 0x52e);
    GT_MEMBER(u8, current_record_value, 0x52f);
    GT_MEMBER(u32, f530, 0x530);
    GT_MEMBER(u32, is_busy, 0x534);
    GT_MEMBER(Ptr<Object_088EB410_host>, host, 0x538);
    GT_MEMBER(u32, ring_slot, 0x53c);
    GT_MEMBER(u32, ring_index, 0x540);
    GT_MEMBER(u32, ring_value, 0x544);
    GT_MEMBER(u32, line_id, 0x548);
    GT_MEMBER(u32, current_line, 0x54c);
    GT_MEMBER(u32, required_count, 0x550);
    GT_MEMBER(u8, is_override, 0x554);
    GT_MEMBER(u32, f558, 0x558);
    GT_MEMBER(u32, f55C, 0x55c);
    GT_MEMBER(s16, f57C, 0x57c);
    GT_MEMBER(s16, f580, 0x580);
};

GT_STRUCT(Object_088EB410_host, 0x4) {
    GT_STRUCT_BEGIN(Object_088EB410_host, 0x4)
    GT_MEMBER(Ptr<Object_088EB410_host_0>, method_table, 0x0);
};

GT_STRUCT(Object_088EB410_host_0, 0x88) {
    GT_STRUCT_BEGIN(Object_088EB410_host_0, 0x88)
    GT_MEMBER(u32, f68, 0x68);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(Object_088EB530, 0x5bc) {
    GT_STRUCT_BEGIN(Object_088EB530, 0x5bc)
    GT_MEMBER(Ptr<Object_088EB7C4_table>, table, 0x0);
    GT_MEMBER(Ptr<Object_088EB530_manager>, manager, 0x538);
    GT_MEMBER(u32, f548, 0x548);
    GT_MEMBER(u32, f54C, 0x54c);
    GT_MEMBER(u32, f550, 0x550);
    GT_MEMBER(u32[4], slots, 0x5a8);
    GT_MEMBER(u8, f5B8, 0x5b8);
    GT_MEMBER(u8, f5B9, 0x5b9);
};

GT_STRUCT(Object_088EB530_manager, 0x4) {
    GT_STRUCT_BEGIN(Object_088EB530_manager, 0x4)
    GT_MEMBER(Ptr<Object_088EB530_manager_0>, method_table, 0x0);
};

GT_STRUCT(Object_088EB530_manager_0, 0xc0) {
    GT_STRUCT_BEGIN(Object_088EB530_manager_0, 0xc0)
    GT_MEMBER(u32, f90, 0x90);
    GT_MEMBER(u32, f94, 0x94);
    GT_MEMBER(u32, f98, 0x98);
    GT_MEMBER(u32, fBC, 0xbc);
};

GT_STRUCT(Object_088EB530_record, 0x1e) {
    GT_STRUCT_BEGIN(Object_088EB530_record, 0x1e)
    GT_MEMBER(u8[4], f0, 0x0);
    GT_MEMBER(u8, reaches_9, 0x4);
    GT_MEMBER(u8, last_loaded, 0x5);
    GT_MEMBER(u8, limit_8, 0x8);
    GT_MEMBER(u8, limit_9, 0x9);
    GT_MEMBER(u16, f1C, 0x1c);
};

GT_STRUCT(Object_088EB530_slot, 0x7) {
    GT_STRUCT_BEGIN(Object_088EB530_slot, 0x7)
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u8, f6, 0x6);
};

GT_STRUCT(Object_088EB644, 0x53c) {
    GT_STRUCT_BEGIN(Object_088EB644, 0x53c)
    GT_MEMBER(Ptr<Object_088EB644_first>, f538, 0x538);
};

GT_STRUCT(Object_088EB644_1, 0x14) {
    GT_STRUCT_BEGIN(Object_088EB644_1, 0x14)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_088EB644_first, 0x4) {
    GT_STRUCT_BEGIN(Object_088EB644_first, 0x4)
    GT_MEMBER(Ptr<Object_088EB644_vtable>, f0, 0x0);
};

GT_STRUCT(Object_088EB644_vtable, 0x84) {
    GT_STRUCT_BEGIN(Object_088EB644_vtable, 0x84)
    GT_MEMBER(u32, f80, 0x80);
};

GT_STRUCT(Object_088EB6EC, 0x53c) {
    GT_STRUCT_BEGIN(Object_088EB6EC, 0x53c)
    GT_MEMBER(Ptr<Object_088EB6EC_object>, f538, 0x538);
};

GT_STRUCT(Object_088EB6EC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088EB6EC_object, 0x4)
    GT_MEMBER(Ptr<Object_088EB6EC_object_0>, f0, 0x0);
};

GT_STRUCT(Object_088EB6EC_object_0, 0xe8) {
    GT_STRUCT_BEGIN(Object_088EB6EC_object_0, 0xe8)
    GT_MEMBER(u32, fE4, 0xe4);
};

GT_STRUCT(Object_088EB714, 0x53c) {
    GT_STRUCT_BEGIN(Object_088EB714, 0x53c)
    GT_MEMBER(Ptr<Object_088EB714_object>, f538, 0x538);
};

GT_STRUCT(Object_088EB714_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088EB714_object, 0x4)
    GT_MEMBER(Ptr<Object_088EB714_table>, f0, 0x0);
};

GT_STRUCT(Object_088EB714_table, 0xec) {
    GT_STRUCT_BEGIN(Object_088EB714_table, 0xec)
    GT_MEMBER(u32, target, 0xe8);
};

GT_STRUCT(Object_088EB754, 0x5ac) {
    GT_STRUCT_BEGIN(Object_088EB754, 0x5ac)
    GT_MEMBER(u32, component, 0x538);
    GT_MEMBER(u32[1], entries, 0x5a8);
};

GT_STRUCT(Object_088EB7B4, 0x5b9) {
    GT_STRUCT_BEGIN(Object_088EB7B4, 0x5b9)
    GT_MEMBER(u8, f5B8, 0x5b8);
};

GT_STRUCT(Object_088EB7BC, 0x5ba) {
    GT_STRUCT_BEGIN(Object_088EB7BC, 0x5ba)
    GT_MEMBER(u8, f5B9, 0x5b9);
};

GT_STRUCT(Object_088EB7C4_table, 0x14) {
    GT_STRUCT_BEGIN(Object_088EB7C4_table, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_088EB868, 0x560) {
    GT_STRUCT_BEGIN(Object_088EB868, 0x560)
    GT_MEMBER(u32, fA8, 0xa8);
    GT_MEMBER(u8, matches, 0x522);
    GT_MEMBER(u32, helper, 0x538);
    GT_MEMBER(s16, f558, 0x558);
    GT_MEMBER(s16, f55C, 0x55c);
};

GT_STRUCT(Object_088EB868_found, 0x3c) {
    GT_STRUCT_BEGIN(Object_088EB868_found, 0x3c)
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_088EB964, 0x5bc) {
    GT_STRUCT_BEGIN(Object_088EB964, 0x5bc)
    GT_MEMBER(Ptr<Object_08B08544>, f538, 0x538);
    GT_MEMBER(u32, f570, 0x570);
    GT_MEMBER(u32, f574, 0x574);
    GT_MEMBER(u8, f588, 0x588);
    GT_MEMBER(u32[4], f598, 0x598);
    GT_MEMBER(u32[4], f5A8, 0x5a8);
    GT_MEMBER(u8, f5B8, 0x5b8);
    GT_MEMBER(u8, f5B9, 0x5b9);
};

GT_STRUCT(Object_088EBAC8, 0x58c) {
    GT_STRUCT_BEGIN(Object_088EBAC8, 0x58c)
    GT_MEMBER(Ptr<Object_088EBAC8_0>, method_table, 0x0);
    GT_MEMBER(u8, f521, 0x521);
    GT_MEMBER(Ptr<Object_088EBAC8_argument_value>, f538, 0x538);
    GT_MEMBER(u32, f578, 0x578);
    GT_MEMBER(u32, f57C, 0x57c);
    GT_MEMBER(u32, f580, 0x580);
    GT_MEMBER(u8, f588, 0x588);
};

GT_STRUCT(Object_088EBAC8_0, 0x14) {
    GT_STRUCT_BEGIN(Object_088EBAC8_0, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_088EBAC8_argument_value, 0x4) {
    GT_STRUCT_BEGIN(Object_088EBAC8_argument_value, 0x4)
    GT_MEMBER(Ptr<Object_088EBAC8_argument_value_0>, f0, 0x0);
};

GT_STRUCT(Object_088EBAC8_argument_value_0, 0xfc) {
    GT_STRUCT_BEGIN(Object_088EBAC8_argument_value_0, 0xfc)
    GT_MEMBER(u32, fD4, 0xd4);
    GT_MEMBER(u32, fF8, 0xf8);
};

GT_STRUCT(Object_088EBCFC_2, 0x560) {
    GT_STRUCT_BEGIN(Object_088EBCFC_2, 0x560)
    GT_MEMBER(u32, helper_result, 0x11c);
    GT_MEMBER(u32, helper, 0x538);
    GT_MEMBER(u32, f55C, 0x55c);
};

GT_STRUCT(Object_088EBFDC, 0x564) {
    GT_STRUCT_BEGIN(Object_088EBFDC, 0x564)
    GT_MEMBER(u32, helper, 0x538);
    GT_MEMBER(u32, f560, 0x560);
};

GT_STRUCT(Object_088EC09C, 0x564) {
    GT_STRUCT_BEGIN(Object_088EC09C, 0x564)
    GT_MEMBER(Ptr<Object_088EC09C_object>, f538, 0x538);
    GT_MEMBER(u32, timeout, 0x560);
};

GT_STRUCT(Object_088EC09C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088EC09C_object, 0x4)
    GT_MEMBER(Ptr<Object_088EC09C_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_088EC09C_object_0, 0xbc) {
    GT_STRUCT_BEGIN(Object_088EC09C_object_0, 0xbc)
    GT_MEMBER(u32, fAC, 0xac);
    GT_MEMBER(u32, fB8, 0xb8);
};

GT_STRUCT(Object_088EC13C, 0x570) {
    GT_STRUCT_BEGIN(Object_088EC13C, 0x570)
    GT_MEMBER(u32, member, 0x538);
    GT_MEMBER(u32, f56C, 0x56c);
};

GT_STRUCT(Object_088EC1A8, 0x570) {
    GT_STRUCT_BEGIN(Object_088EC1A8, 0x570)
    GT_MEMBER(u32, child, 0x538);
    GT_MEMBER(u32, timeout, 0x56c);
};

GT_STRUCT(Object_088EC28C_3, 0x5ac) {
    GT_STRUCT_BEGIN(Object_088EC28C_3, 0x5ac)
    GT_MEMBER(u32[1], f5A8, 0x5a8);
};

GT_STRUCT(Object_088EC28C_object, 0xc) {
    GT_STRUCT_BEGIN(Object_088EC28C_object, 0xc)
    GT_MEMBER(u8, name, 0xb);
};

GT_STRUCT(Object_088EC328_2, 0x5ac) {
    GT_STRUCT_BEGIN(Object_088EC328_2, 0x5ac)
    GT_MEMBER(Ptr<Object_088EC328_object>, f538, 0x538);
    GT_MEMBER(u32[4], f598, 0x598);
    GT_MEMBER(u32[1], f5A8, 0x5a8);
};

GT_STRUCT(Object_088EC328_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088EC328_object, 0x4)
    GT_MEMBER(Ptr<Object_088EC328_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_088EC328_object_0, 0x78) {
    GT_STRUCT_BEGIN(Object_088EC328_object_0, 0x78)
    GT_MEMBER(u32, f74, 0x74);
};

GT_STRUCT(Object_088EC3C4_2, 0x5ac) {
    GT_STRUCT_BEGIN(Object_088EC3C4_2, 0x5ac)
    GT_MEMBER(u32[4], f598, 0x598);
    GT_MEMBER(u32[1], slot_records, 0x5a8);
};

GT_STRUCT(Object_088EC3C4_record, 0x3c) {
    GT_STRUCT_BEGIN(Object_088EC3C4_record, 0x3c)
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_088EC42C, 0x5ac) {
    GT_STRUCT_BEGIN(Object_088EC42C, 0x5ac)
    GT_MEMBER(u32, manager, 0x538);
    GT_MEMBER(s16, f584, 0x584);
    GT_MEMBER(u32[4], slot_ids, 0x598);
    GT_MEMBER(u32[1], slot_records, 0x5a8);
};

GT_STRUCT(Object_088EC56C_2_28, 0x28) {
    GT_STRUCT_BEGIN(Object_088EC56C_2_28, 0x28)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088EE1EC_lock, 0x4) {
    GT_STRUCT_BEGIN(Object_088EE1EC_lock, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088EC56C_2, 0x550) {
    GT_STRUCT_BEGIN(Object_088EC56C_2, 0x550)
    GT_MEMBER(Ptr<Object_088E6250_table>, table, 0x0);
    GT_MEMBER(Object_088EC56C_2_28[3], f28, 0x28);
    GT_MEMBER(u32, index_callback, 0xb0);
    GT_MEMBER(u32, callback, 0xb4);
    GT_MEMBER(u32, fBC, 0xbc);
    GT_MEMBER(u32, fC0, 0xc0);
    GT_MEMBER(Ptr<Object_088EEEB8>, buffer_table, 0x118);
    GT_MEMBER(Ptr<Object_088ECA38_kept_v1>, ring, 0x11c);
    GT_MEMBER(s8[4], slot_flags, 0x4b8);
    GT_MEMBER(Object_088EE1EC_lock, lock, 0x4e8);
    GT_MEMBER(u32, f4EC, 0x4ec);
    GT_MEMBER(u32, f4F0, 0x4f0);
    GT_MEMBER(u32, pair_lock, 0x508);
    GT_MEMBER(u32, f50C, 0x50c);
    GT_MEMBER(u8, f525, 0x525);
    GT_MEMBER(u32, state, 0x530);
    GT_MEMBER(u32, f534, 0x534);
    GT_MEMBER(u32, source, 0x538);
    GT_MEMBER(u32, current_index, 0x53c);
    GT_MEMBER(u32, end_index, 0x540);
    GT_MEMBER(Ptr<Object_088ECA80_result>, elements, 0x544);
    GT_MEMBER(u32, current_id, 0x548);
    GT_MEMBER(u32, target_id, 0x54c);
};

GT_STRUCT(Object_088EC56C_found, 0x14) {
    GT_STRUCT_BEGIN(Object_088EC56C_found, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_088EC61C_guard, 0x4) {
    GT_STRUCT_BEGIN(Object_088EC61C_guard, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088EC61C_2, 0x53c) {
    GT_STRUCT_BEGIN(Object_088EC61C_2, 0x53c)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, callback, 0xb8);
    GT_MEMBER(u32, fBC, 0xbc);
    GT_MEMBER(u32, f118, 0x118);
    GT_MEMBER(Ptr<Object_088EC61C_table>, table, 0x11c);
    GT_MEMBER(Object_088EC61C_guard, guard, 0x4e8);
    GT_MEMBER(u32, f4EC, 0x4ec);
    GT_MEMBER(u32, f4F0, 0x4f0);
    GT_MEMBER(Ptr<Object_088EC61C_holder>, holder, 0x538);
};

GT_STRUCT(Object_088EC61C_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_088EC61C_holder, 0x4)
    GT_MEMBER(Ptr<Object_088EC61C_holder_0>, f0, 0x0);
};

GT_STRUCT(Object_088EC61C_holder_0, 0x78) {
    GT_STRUCT_BEGIN(Object_088EC61C_holder_0, 0x78)
    GT_MEMBER(u32, f74, 0x74);
};

GT_STRUCT(Object_088EC61C_table, 0x1c) {
    GT_STRUCT_BEGIN(Object_088EC61C_table, 0x1c)
    GT_MEMBER(u16[13], entries, 0x0);
    GT_MEMBER(u8, f1A, 0x1a);
};

GT_STRUCT(Object_088EC7D8, 0x590) {
    GT_STRUCT_BEGIN(Object_088EC7D8, 0x590)
    GT_MEMBER(u32, holder, 0x538);
    GT_MEMBER(s16, final_kind, 0x578);
    GT_MEMBER(s16, second_kind, 0x58c);
};

GT_STRUCT(Object_088EC7D8_1, 0x20) {
    GT_STRUCT_BEGIN(Object_088EC7D8_1, 0x20)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_088EC7D8_result, 0x8) {
    GT_STRUCT_BEGIN(Object_088EC7D8_result, 0x8)
    GT_MEMBER(u32, final_id, 0x4);
};

GT_STRUCT(Object_088EC7D8_tail, 0x8) {
    GT_STRUCT_BEGIN(Object_088EC7D8_tail, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
};

GT_STRUCT(Object_088ECA38_kept_v1, 0x1c) {
    GT_STRUCT_BEGIN(Object_088ECA38_kept_v1, 0x1c)
    GT_MEMBER(s16[4], f0, 0x0);
    GT_MEMBER(u16[4], ring_values, 0x10);
    GT_MEMBER(u8, limit, 0x18);
    GT_MEMBER(u8, index, 0x19);
    GT_MEMBER(u8, closed, 0x1a);
};

GT_STRUCT(Object_088ECA80_result, 0x20) {
    GT_STRUCT_BEGIN(Object_088ECA80_result, 0x20)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_088ECB44, 0x53c) {
    GT_STRUCT_BEGIN(Object_088ECB44, 0x53c)
    GT_MEMBER(u8, f514, 0x514);
    GT_MEMBER(u32, f538, 0x538);
};

GT_STRUCT(Object_088ECB84, 0x53c) {
    GT_STRUCT_BEGIN(Object_088ECB84, 0x53c)
    GT_MEMBER(Ptr<Object_088ECB84_object>, f538, 0x538);
};

GT_STRUCT(Object_088ECB84_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088ECB84_object, 0x4)
    GT_MEMBER(Ptr<Object_088ECB84_table>, table, 0x0);
};

GT_STRUCT(Object_088ECB84_table, 0xf8) {
    GT_STRUCT_BEGIN(Object_088ECB84_table, 0xf8)
    GT_MEMBER(u32, target, 0xf4);
};

GT_STRUCT(Object_088ECBB0, 0x53c) {
    GT_STRUCT_BEGIN(Object_088ECBB0, 0x53c)
    GT_MEMBER(Ptr<Object_088ECBB0_table>, table, 0x0);
    GT_MEMBER(u32, queue, 0x538);
};

GT_STRUCT(Object_088ECBB0_table, 0x1c) {
    GT_STRUCT_BEGIN(Object_088ECBB0_table, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_088ECC74, 0x53c) {
    GT_STRUCT_BEGIN(Object_088ECC74, 0x53c)
    GT_MEMBER(u8[4], f4AC, 0x4ac);
    GT_MEMBER(u32, component, 0x538);
};

GT_STRUCT(Object_088ECCD4, 0x53c) {
    GT_STRUCT_BEGIN(Object_088ECCD4, 0x53c)
    GT_MEMBER(u8[4], f4AC, 0x4ac);
    GT_MEMBER(u32, f538, 0x538);
};

GT_STRUCT(Object_088ECD98, 0x53c) {
    GT_STRUCT_BEGIN(Object_088ECD98, 0x53c)
    GT_MEMBER(Ptr<Object_088ECD98_device>, device, 0x538);
};

GT_STRUCT(Object_088ECD98_device, 0x4) {
    GT_STRUCT_BEGIN(Object_088ECD98_device, 0x4)
    GT_MEMBER(Ptr<Object_088ECD98_table>, f0, 0x0);
};

GT_STRUCT(Object_088ECD98_table, 0xf8) {
    GT_STRUCT_BEGIN(Object_088ECD98_table, 0xf8)
    GT_MEMBER(u32, method, 0xf4);
};

GT_STRUCT(Object_088ECDCC, 0x53c) {
    GT_STRUCT_BEGIN(Object_088ECDCC, 0x53c)
    GT_MEMBER(Ptr<Object_088ECDCC_device>, device, 0x538);
};

GT_STRUCT(Object_088ECDCC_1, 0x8c) {
    GT_STRUCT_BEGIN(Object_088ECDCC_1, 0x8c)
    GT_MEMBER(u32, count, 0x80);
    GT_MEMBER(u8, f88, 0x88);
};

GT_STRUCT(Object_088ECDCC_device, 0x4) {
    GT_STRUCT_BEGIN(Object_088ECDCC_device, 0x4)
    GT_MEMBER(Ptr<Object_088ECDCC_table>, table, 0x0);
};

GT_STRUCT(Object_088ECDCC_table, 0xf8) {
    GT_STRUCT_BEGIN(Object_088ECDCC_table, 0xf8)
    GT_MEMBER(u32, method, 0xf4);
};

GT_STRUCT(Object_088ECE04, 0x53c) {
    GT_STRUCT_BEGIN(Object_088ECE04, 0x53c)
    GT_MEMBER(Ptr<Object_088ECE04_object>, f538, 0x538);
};

GT_STRUCT(Object_088ECE04_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088ECE04_object, 0x4)
    GT_MEMBER(Ptr<Object_088ECE04_vtable>, vtable, 0x0);
};

GT_STRUCT(Object_088ECE04_vtable, 0xf8) {
    GT_STRUCT_BEGIN(Object_088ECE04_vtable, 0xf8)
    GT_MEMBER(u32, method, 0xf4);
};

GT_STRUCT(Object_088ECE38, 0x53c) {
    GT_STRUCT_BEGIN(Object_088ECE38, 0x53c)
    GT_MEMBER(u32, f538, 0x538);
};

GT_STRUCT(Object_088ECE38_1, 0x3) {
    GT_STRUCT_BEGIN(Object_088ECE38_1, 0x3)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, channel, 0x2);
};

GT_STRUCT(Object_088ECEAC, 0x53c) {
    GT_STRUCT_BEGIN(Object_088ECEAC, 0x53c)
    GT_MEMBER(u32, f538, 0x538);
};

GT_STRUCT(Object_088ECEAC_1, 0x3) {
    GT_STRUCT_BEGIN(Object_088ECEAC_1, 0x3)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f2, 0x2);
};

GT_STRUCT(Object_088ECEEC, 0x53c) {
    GT_STRUCT_BEGIN(Object_088ECEEC, 0x53c)
    GT_MEMBER(Ptr<Object_088ECEEC_object>, f538, 0x538);
};

GT_STRUCT(Object_088ECEEC_2, 0x3) {
    GT_STRUCT_BEGIN(Object_088ECEEC_2, 0x3)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f2, 0x2);
};

GT_STRUCT(Object_088ECEEC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088ECEEC_object, 0x4)
    GT_MEMBER(Ptr<Object_088ECEEC_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_088ECEEC_object_0, 0xf8) {
    GT_STRUCT_BEGIN(Object_088ECEEC_object_0, 0xf8)
    GT_MEMBER(u32, fF4, 0xf4);
};

GT_STRUCT(Object_088ECFB0_slot, 0x90) {
    GT_STRUCT_BEGIN(Object_088ECFB0_slot, 0x90)
    GT_MEMBER(u32, id, 0x84);
    GT_MEMBER(s8, f88, 0x88);
    GT_MEMBER(s8, pending, 0x89);
};

GT_STRUCT(Object_088ECF3C, 0x550) {
    GT_STRUCT_BEGIN(Object_088ECF3C, 0x550)
    GT_MEMBER(Ptr<Object_088ECFB0_table>, table, 0x0);
    GT_MEMBER(u32, f120, 0x120);
    GT_MEMBER(u32, selector, 0x124);
    GT_MEMBER(s16, f178, 0x178);
    GT_MEMBER(u32, handler, 0x1f0);
    GT_MEMBER(u32, f1F4, 0x1f4);
    GT_MEMBER(u32, callback, 0x1f8);
    GT_MEMBER(u32, f1FC, 0x1fc);
    GT_MEMBER(Object_088ECFB0_slot[4], slots, 0x218);
    GT_MEMBER(u32, f4C8, 0x4c8);
    GT_MEMBER(u32, counter, 0x518);
    GT_MEMBER(u32, current_slot_index, 0x51c);
    GT_MEMBER(u8, f528, 0x528);
    GT_MEMBER(u8, f529, 0x529);
    GT_MEMBER(Ptr<Object_088ECF3C_538>, f538, 0x538);
    GT_MEMBER(u32, pending_value, 0x548);
    GT_MEMBER(u32, f54C, 0x54c);
};

GT_STRUCT(Object_088ECF3C_538, 0x4) {
    GT_STRUCT_BEGIN(Object_088ECF3C_538, 0x4)
    GT_MEMBER(Ptr<Object_088ECF3C_538_0>, f0, 0x0);
};

GT_STRUCT(Object_088ECF3C_538_0, 0xf8) {
    GT_STRUCT_BEGIN(Object_088ECF3C_538_0, 0xf8)
    GT_MEMBER(u32, fF4, 0xf4);
};

GT_STRUCT(Object_088ECFB0_table, 0x7c) {
    GT_STRUCT_BEGIN(Object_088ECFB0_table, 0x7c)
    GT_MEMBER(u32, f78, 0x78);
};

GT_STRUCT(Object_088ED078_28, 0x28) {
    GT_STRUCT_BEGIN(Object_088ED078_28, 0x28)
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

GT_STRUCT(Object_088EE6C0_entry, 0x90) {
    GT_STRUCT_BEGIN(Object_088EE6C0_entry, 0x90)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u32, f80, 0x80);
    GT_MEMBER(u32, f84, 0x84);
    GT_MEMBER(u8, f88, 0x88);
    GT_MEMBER(u8, f89, 0x89);
};

GT_STRUCT(Object_088ED078_468, 0x8) {
    GT_STRUCT_BEGIN(Object_088ED078_468, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088ED078_488, 0x8) {
    GT_STRUCT_BEGIN(Object_088ED078_488, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088ED078, 0x558) {
    GT_STRUCT_BEGIN(Object_088ED078, 0x558)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(Object_088ED078_28[4], owned_objects, 0x28);
    GT_MEMBER(Object_08ACD7F4_1, mutex, 0xec);
    GT_MEMBER(Object_088EE6C0_entry[4], entries, 0x218);
    GT_MEMBER(u16[4], f458, 0x458);
    GT_MEMBER(Object_088ED078_468[4], f468, 0x468);
    GT_MEMBER(Object_088ED078_488[4], f488, 0x488);
    GT_MEMBER(Object_088ED494, f4C0, 0x4c0);
    GT_MEMBER(u32, f4E0, 0x4e0);
    GT_MEMBER(u32, f4E4, 0x4e4);
    GT_MEMBER(u32, f4E8, 0x4e8);
    GT_MEMBER(u32, f4EC, 0x4ec);
    GT_MEMBER(u32, f4F0, 0x4f0);
    GT_MEMBER(u32, f4F4, 0x4f4);
    GT_MEMBER(u32, f4F8, 0x4f8);
    GT_MEMBER(u32, f500, 0x500);
    GT_MEMBER(u32, f504, 0x504);
    GT_MEMBER(u32, f510, 0x510);
    GT_MEMBER(u8, f514, 0x514);
    GT_MEMBER(u32, f518, 0x518);
    GT_MEMBER(u32, f51C, 0x51c);
    GT_MEMBER(u8, f520, 0x520);
    GT_MEMBER(u8, f521, 0x521);
    GT_MEMBER(u8, f522, 0x522);
    GT_MEMBER(u8, f523, 0x523);
    GT_MEMBER(u8, f524, 0x524);
    GT_MEMBER(u8, f525, 0x525);
    GT_MEMBER(u8, f526, 0x526);
    GT_MEMBER(u8, f527, 0x527);
    GT_MEMBER(u8, f528, 0x528);
    GT_MEMBER(u8, f529, 0x529);
    GT_MEMBER(u8, f52A, 0x52a);
    GT_MEMBER(u8, f52B, 0x52b);
    GT_MEMBER(u8, f52C, 0x52c);
    GT_MEMBER(u8, f52D, 0x52d);
    GT_MEMBER(u8, f52E, 0x52e);
    GT_MEMBER(u8, f52F, 0x52f);
    GT_MEMBER(u32, f530, 0x530);
    GT_MEMBER(u32, f534, 0x534);
    GT_MEMBER(u32, f538, 0x538);
    GT_MEMBER(u32, f53C, 0x53c);
    GT_MEMBER(u32, f540, 0x540);
    GT_MEMBER(Ptr<Object_088EEF20>, buffer, 0x544);
    GT_MEMBER(u32, f548, 0x548);
    GT_MEMBER(u32, f54C, 0x54c);
    GT_MEMBER(u32, f550, 0x550);
    GT_MEMBER(u8, f554, 0x554);
};

GT_STRUCT(Object_088ED088, 0x53c) {
    GT_STRUCT_BEGIN(Object_088ED088, 0x53c)
    GT_MEMBER(u32, helper, 0x538);
};

GT_STRUCT(Object_088ED0D4, 0x53c) {
    GT_STRUCT_BEGIN(Object_088ED0D4, 0x53c)
    GT_MEMBER(u32, f538, 0x538);
};

GT_STRUCT(Object_088ED4BC_entry, 0x20) {
    GT_STRUCT_BEGIN(Object_088ED4BC_entry, 0x20)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, low, 0x18);
    GT_MEMBER(u32, high, 0x1c);
};

GT_STRUCT(Object_088ED4BC, 0x54c) {
    GT_STRUCT_BEGIN(Object_088ED4BC, 0x54c)
    GT_MEMBER(Object_088ED4BC_entry, entry, 0x4c0);
    GT_MEMBER(u32, f538, 0x538);
    GT_MEMBER(u32, state, 0x548);
};

GT_STRUCT(Object_088ED6F4_object, 0x3c) {
    GT_STRUCT_BEGIN(Object_088ED6F4_object, 0x3c)
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_088ED758_2, 0x18) {
    GT_STRUCT_BEGIN(Object_088ED758_2, 0x18)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
    GT_MEMBER(s16, f8, 0x8);
    GT_MEMBER(s16, fA, 0xa);
    GT_MEMBER(u16[4], fC, 0xc);
    GT_MEMBER(u8[4], f14, 0x14);
};

GT_STRUCT(Object_088ED758_held, 0x10) {
    GT_STRUCT_BEGIN(Object_088ED758_held, 0x10)
    GT_MEMBER(s16, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088ED758_entry, 0x90) {
    GT_STRUCT_BEGIN(Object_088ED758_entry, 0x90)
    GT_MEMBER(u8, f89, 0x89);
};

GT_STRUCT(Object_088ED758_4_468, 0x8) {
    GT_STRUCT_BEGIN(Object_088ED758_4_468, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088ED758_4_488, 0x8) {
    GT_STRUCT_BEGIN(Object_088ED758_4_488, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088ED758_group, 0x20) {
    GT_STRUCT_BEGIN(Object_088ED758_group, 0x20)
    GT_MEMBER(u8[8], f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, total, 0x10);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_088ED758_4, 0x550) {
    GT_STRUCT_BEGIN(Object_088ED758_4, 0x550)
    GT_MEMBER(Ptr<Object_088ED758_table>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_0880D054_2>, buffer, 0x120);
    GT_MEMBER(u32, half_length, 0x124);
    GT_MEMBER(Object_088ED758_held, held, 0x178);
    GT_MEMBER(u32, f200, 0x200);
    GT_MEMBER(u32, f208, 0x208);
    GT_MEMBER(u32, f20C, 0x20c);
    GT_MEMBER(u8[8], flags, 0x210);
    GT_MEMBER(Object_088ED758_entry[4], entries, 0x218);
    GT_MEMBER(u16[4], f458, 0x458);
    GT_MEMBER(Object_088ED758_4_468[4], f468, 0x468);
    GT_MEMBER(Object_088ED758_4_488[4], f488, 0x488);
    GT_MEMBER(u8[4], f4A8, 0x4a8);
    GT_MEMBER(u8[4], f4AC, 0x4ac);
    GT_MEMBER(u8[16], f4B0, 0x4b0);
    GT_MEMBER(Object_088ED758_group, f4C0, 0x4c0);
    GT_MEMBER(u32, callback, 0x4e0);
    GT_MEMBER(u32, user, 0x4e4);
    GT_MEMBER(u32, f4F4, 0x4f4);
    GT_MEMBER(u32, user_2, 0x4f8);
    GT_MEMBER(u32, f500, 0x500);
    GT_MEMBER(u32, f504, 0x504);
    GT_MEMBER(u32, f510, 0x510);
    GT_MEMBER(u8, f527, 0x527);
    GT_MEMBER(u8, f528, 0x528);
    GT_MEMBER(u8, f529, 0x529);
    GT_MEMBER(u8, f52A, 0x52a);
    GT_MEMBER(u8, f52B, 0x52b);
    GT_MEMBER(u8, f52C, 0x52c);
    GT_MEMBER(u32, owner, 0x538);
    GT_MEMBER(u32, f548, 0x548);
    GT_MEMBER(u32, f54C, 0x54c);
};

GT_STRUCT(Object_088ED758_table, 0x1c) {
    GT_STRUCT_BEGIN(Object_088ED758_table, 0x1c)
    GT_MEMBER(u32, callback, 0x18);
};

GT_STRUCT(Object_088ED758_transfer, 0x14) {
    GT_STRUCT_BEGIN(Object_088ED758_transfer, 0x14)
    GT_MEMBER(u32, received, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_0880D054_2>, buffer, 0xc);
    GT_MEMBER(u32, expected, 0x10);
};

GT_STRUCT(Object_088EDD5C_2, 0x1c) {
    GT_STRUCT_BEGIN(Object_088EDD5C_2, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_088EE1EC_data, 0x8c) {
    GT_STRUCT_BEGIN(Object_088EE1EC_data, 0x8c)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u32, f80, 0x80);
    GT_MEMBER(u32, f84, 0x84);
    GT_MEMBER(u8, f88, 0x88);
    GT_MEMBER(u8, f89, 0x89);
};

GT_STRUCT(Object_088EE1EC_area, 0x94) {
    GT_STRUCT_BEGIN(Object_088EE1EC_area, 0x94)
    GT_MEMBER(Object_088EE1EC_data, f8, 0x8);
};

GT_STRUCT(Object_088EE1EC_entry, 0x28) {
    GT_STRUCT_BEGIN(Object_088EE1EC_entry, 0x28)
    GT_MEMBER(Ptr<s8>, index_pointer, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, frame_word, 0x18);
    GT_MEMBER(u32, counter, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_088EE1EC_base, 0x2c) {
    GT_STRUCT_BEGIN(Object_088EE1EC_base, 0x2c)
    GT_MEMBER(Object_088EE1EC_entry, entry, 0x4);
};

GT_STRUCT(Object_088EE6C0_cell, 0x28) {
    GT_STRUCT_BEGIN(Object_088EE6C0_cell, 0x28)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088EE9A4_at_, 0x4b9) {
    GT_STRUCT_BEGIN(Object_088EE9A4_at_, 0x4b9)
    GT_MEMBER(u8, f210, 0x210);
    GT_MEMBER(u8, f460, 0x460);
    GT_MEMBER(u8, f4A8, 0x4a8);
    GT_MEMBER(u8, f4AC, 0x4ac);
    GT_MEMBER(u8, f4B0, 0x4b0);
    GT_MEMBER(u8, f4B4, 0x4b4);
    GT_MEMBER(u8, f4B8, 0x4b8);
};

GT_STRUCT(Object_088EEC88_1_0, 0x10) {
    GT_STRUCT_BEGIN(Object_088EEC88_1_0, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088EEC88_1, 0x38) {
    GT_STRUCT_BEGIN(Object_088EEC88_1, 0x38)
    GT_MEMBER(Object_088EEC88_1_0[3], f0, 0x0);
    GT_MEMBER(u8, f37, 0x37);
};

GT_STRUCT(Object_088EEC88, 0x8c) {
    GT_STRUCT_BEGIN(Object_088EEC88, 0x8c)
    GT_MEMBER(Ptr<Object_088EEC88_1>, source, 0x0);
    GT_MEMBER(Object_088EEC88_1, buffer, 0x8);
    GT_MEMBER(Object_088EEC88_1, inline_block, 0x48);
    GT_MEMBER(u8, f88, 0x88);
};

GT_STRUCT(Object_088EEE98, 0x8) {
    GT_STRUCT_BEGIN(Object_088EEE98, 0x8)
    GT_MEMBER(u32, base_offset, 0x4);
};

GT_STRUCT(Object_088EEEB0, 0x4) {
    GT_STRUCT_BEGIN(Object_088EEEB0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088EEEB8, 0x8) {
    GT_STRUCT_BEGIN(Object_088EEEB8, 0x8)
    GT_MEMBER(u32, buffer_base, 0x4);
};

GT_STRUCT(Object_088EEF20, 0x284) {
    GT_STRUCT_BEGIN(Object_088EEF20, 0x284)
    GT_MEMBER(Ptr<Object_08BB86E4>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_088EEF20_block>, block, 0x4);
    GT_MEMBER(Object_08ACD7F4_1, mutex, 0x8);
    GT_MEMBER(u8, f160, 0x160);
    GT_MEMBER(u8, f280, 0x280);
};

GT_STRUCT(Object_088EEF20_block, 0x90) {
    GT_STRUCT_BEGIN(Object_088EEF20_block, 0x90)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f48, 0x48);
    GT_MEMBER(u8, f88, 0x88);
};

GT_STRUCT(Object_088EEFC0, 0x8) {
    GT_STRUCT_BEGIN(Object_088EEFC0, 0x8)
    GT_MEMBER(u32, owned, 0x0);
    GT_MEMBER(u32, buffer, 0x4);
};

GT_STRUCT(Object_088EF2C4, 0x284) {
    GT_STRUCT_BEGIN(Object_088EF2C4, 0x284)
    GT_MEMBER(Object_088E5454_state, primary_state, 0x40);
    GT_MEMBER(Object_088E5454_state, alternate_state, 0x160);
    GT_MEMBER(u8, use_alternate_state, 0x280);
};

GT_STRUCT(Object_088EF554_limits, 0x8) {
    GT_STRUCT_BEGIN(Object_088EF554_limits, 0x8)
    GT_MEMBER(s32, f0, 0x0);
    GT_MEMBER(s32, upper_limit, 0x4);
};

GT_STRUCT(Object_088EF7EC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088EF7EC_1, 0x4)
    GT_MEMBER(Ptr<Object_088EF7EC_1_0>, method_table, 0x0);
};

GT_STRUCT(Object_088EF7EC_1_0, 0x8) {
    GT_STRUCT_BEGIN(Object_088EF7EC_1_0, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088EF814_1, 0x2e) {
    GT_STRUCT_BEGIN(Object_088EF814_1, 0x2e)
    GT_MEMBER(u8, f2C, 0x2c);
    GT_MEMBER(u8, f2D, 0x2d);
};

GT_STRUCT(Object_088EF828_in, 0x92) {
    GT_STRUCT_BEGIN(Object_088EF828_in, 0x92)
    GT_MEMBER(u16, f90, 0x90);
};

GT_STRUCT(Object_088EF8FC_vtable, 0x14) {
    GT_STRUCT_BEGIN(Object_088EF8FC_vtable, 0x14)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, method, 0x10);
};

GT_STRUCT(Object_088EF9F8_2, 0x4) {
    GT_STRUCT_BEGIN(Object_088EF9F8_2, 0x4)
    GT_MEMBER(Ptr<Object_088EF9F8_object>, f0, 0x0);
};

GT_STRUCT(Object_088EF9F8_object, 0xc) {
    GT_STRUCT_BEGIN(Object_088EF9F8_object, 0xc)
    GT_MEMBER(Ptr<Object_088EF814_1>, f8, 0x8);
};

GT_STRUCT(Object_088EFA1C_pairs, 0x10) {
    GT_STRUCT_BEGIN(Object_088EFA1C_pairs, 0x10)
    GT_MEMBER(Ptr<Object_088F1268>, records, 0x0);
    GT_MEMBER(u32, count, 0x4);
    GT_MEMBER(Ptr<Object_088F0EF4>, pairs, 0x8);
    GT_MEMBER(u32, pair_count, 0xc);
};

GT_STRUCT(Object_088EFD54_described, 0x1a) {
    GT_STRUCT_BEGIN(Object_088EFD54_described, 0x1a)
    GT_MEMBER(u8, f19, 0x19);
};

GT_STRUCT(Object_088EFD54_given, 0x18) {
    GT_STRUCT_BEGIN(Object_088EFD54_given, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_088EFD54_given_v2, 0x1c) {
    GT_STRUCT_BEGIN(Object_088EFD54_given_v2, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_088EFD54_methods, 0x18) {
    GT_STRUCT_BEGIN(Object_088EFD54_methods, 0x18)
    GT_MEMBER(u32, method, 0x14);
};

GT_STRUCT(Object_088EFD54_second, 0x4) {
    GT_STRUCT_BEGIN(Object_088EFD54_second, 0x4)
    GT_MEMBER(Ptr<Object_088EFD54_methods>, methods, 0x0);
};

GT_STRUCT(Object_088EFD54_table, 0x8) {
    GT_STRUCT_BEGIN(Object_088EFD54_table, 0x8)
    GT_MEMBER(Ptr<s8>, f0, 0x0);
    GT_MEMBER(u32, count, 0x4);
};

}  // namespace gt::game
