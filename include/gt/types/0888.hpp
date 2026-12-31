// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08881248_handle, 0x8) {
    GT_STRUCT_BEGIN(Object_08881248_handle, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<u32>, f4, 0x4);
};

GT_STRUCT(Object_08880468, 0x14) {
    GT_STRUCT_BEGIN(Object_08880468, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08881248_handle, listener_handle, 0xc);
};

GT_STRUCT(Object_08880468_added, 0x4) {
    GT_STRUCT_BEGIN(Object_08880468_added, 0x4)
    GT_MEMBER(Ptr<Object_08880468_added_table>, added_table, 0x0);
};

GT_STRUCT(Object_08880468_added_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08880468_added_table, 0xc)
    GT_MEMBER(u32, set_kind, 0x8);
};

GT_STRUCT(Object_08880468_current, 0x4) {
    GT_STRUCT_BEGIN(Object_08880468_current, 0x4)
    GT_MEMBER(Ptr<Object_08880468_table>, table, 0x0);
};

GT_STRUCT(Object_08880468_old, 0x4) {
    GT_STRUCT_BEGIN(Object_08880468_old, 0x4)
    GT_MEMBER(Ptr<Object_08880468_old_table>, old_table, 0x0);
};

GT_STRUCT(Object_08880468_old_table, 0x30) {
    GT_STRUCT_BEGIN(Object_08880468_old_table, 0x30)
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_08880468_table, 0x2c) {
    GT_STRUCT_BEGIN(Object_08880468_table, 0x2c)
    GT_MEMBER(Ptr<Object_08880468_table>, next, 0x28);
};

GT_STRUCT(Object_0888062C, 0x10) {
    GT_STRUCT_BEGIN(Object_0888062C, 0x10)
    GT_MEMBER(Ptr<Object_0886AF24>, target, 0x8);
    GT_MEMBER(Ptr<Object_0888062C_object>, fC, 0xc);
};

GT_STRUCT(Object_0888062C_object, 0x3c) {
    GT_STRUCT_BEGIN(Object_0888062C_object, 0x3c)
    GT_MEMBER(u32, hook, 0x30);
    GT_MEMBER(u32, flags, 0x38);
};

GT_STRUCT(Object_08880738, 0x34) {
    GT_STRUCT_BEGIN(Object_08880738, 0x34)
    GT_MEMBER(u32, member, 0x30);
};

GT_STRUCT(Object_08880758, 0x10) {
    GT_STRUCT_BEGIN(Object_08880758, 0x10)
    GT_MEMBER(Ptr<Object_08880738>, member, 0xc);
};

GT_STRUCT(Object_08880874, 0x3c) {
    GT_STRUCT_BEGIN(Object_08880874, 0x3c)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_088809E8_last>, last, 0x10);
    GT_MEMBER(u32, block, 0x18);
    GT_MEMBER(u32, method_table, 0x20);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, owner, 0x34);
    GT_MEMBER(u32, flags, 0x38);
};

GT_STRUCT(Object_088809E8_last, 0x4) {
    GT_STRUCT_BEGIN(Object_088809E8_last, 0x4)
    GT_MEMBER(Ptr<Object_08880BAC_table>, f0, 0x0);
};

GT_STRUCT(Object_08880BAC_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08880BAC_table, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08880D70, 0x3c) {
    GT_STRUCT_BEGIN(Object_08880D70, 0x3c)
    GT_MEMBER(u32, state, 0x0);
    GT_MEMBER(Object_088D8B20_1, pair_value, 0xc);
    GT_MEMBER(Ptr<Object_088FD508>, owner, 0x30);
    GT_MEMBER(u32, previous_other, 0x34);
    GT_MEMBER(u32, flags, 0x38);
};

GT_STRUCT(Object_088811A8, 0x3c) {
    GT_STRUCT_BEGIN(Object_088811A8, 0x3c)
    GT_MEMBER(u32, method_table, 0x20);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_088811F8, 0x3c) {
    GT_STRUCT_BEGIN(Object_088811F8, 0x3c)
    GT_MEMBER(u32, method_table, 0x20);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, flags, 0x38);
};

GT_STRUCT(Object_088813A8, 0x10) {
    GT_STRUCT_BEGIN(Object_088813A8, 0x10)
    GT_MEMBER(u32, inner, 0x8);
    GT_MEMBER(Ptr<Object_088813A8_object>, fC, 0xc);
};

GT_STRUCT(Object_088813A8_object, 0x3c) {
    GT_STRUCT_BEGIN(Object_088813A8_object, 0x3c)
    GT_MEMBER(u32, receiver, 0x30);
    GT_MEMBER(u32, flags, 0x38);
};

GT_STRUCT(Object_0888195C_pair_value, 0x8) {
    GT_STRUCT_BEGIN(Object_0888195C_pair_value, 0x8)
    GT_MEMBER(u32, key, 0x0);
};

GT_STRUCT(Object_088819D0_DA8, 0xb8) {
    GT_STRUCT_BEGIN(Object_088819D0_DA8, 0xb8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f1C, 0x1c);
};

GT_STRUCT(Object_08882558_flags_address, 0x4) {
    GT_STRUCT_BEGIN(Object_08882558_flags_address, 0x4)
    GT_MEMBER(u32, flags, 0x0);
};

GT_STRUCT(Object_088819D0, 0x16f4) {
    GT_STRUCT_BEGIN(Object_088819D0, 0x16f4)
    GT_MEMBER(Ptr<Object_08881E10_holder>, holder, 0x4c);
    GT_MEMBER(Object_0888233C_1, transform, 0x130);
    GT_MEMBER(u32[4], fC08, 0xc08);
    GT_MEMBER(u32[3], fC18, 0xc18);
    GT_MEMBER(u32[4], fC3C, 0xc3c);
    GT_MEMBER(u32, fC60, 0xc60);
    GT_MEMBER(u32, fC68, 0xc68);
    GT_MEMBER(u32, fC6C, 0xc6c);
    GT_MEMBER(u32, fC70, 0xc70);
    GT_MEMBER(u32, fC7C, 0xc7c);
    GT_MEMBER(u32, fC80, 0xc80);
    GT_MEMBER(u32, fC88, 0xc88);
    GT_MEMBER(u32, fC8C, 0xc8c);
    GT_MEMBER(u32, fC90, 0xc90);
    GT_MEMBER(u32, fCD0, 0xcd0);
    GT_MEMBER(u32, fCD4, 0xcd4);
    GT_MEMBER(u32, fCD8, 0xcd8);
    GT_MEMBER(u32, fCDC, 0xcdc);
    GT_MEMBER(Object_088819D0_DA8[4], fDA8, 0xda8);
    GT_MEMBER(u32, f16C0, 0x16c0);
    GT_MEMBER(Object_08882558_flags_address, flags, 0x16e0);
    GT_MEMBER(float, degrees, 0x16e4);
    GT_MEMBER(float, scale_factor, 0x16e8);
    GT_MEMBER(u32, state_flags, 0x16ec);
    GT_MEMBER(u32, handle, 0x16f0);
};

GT_STRUCT(Object_088819D0_2D0, 0xb8) {
    GT_STRUCT_BEGIN(Object_088819D0_2D0, 0xb8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f1C, 0x1c);
};

GT_STRUCT(Object_088819D0_588, 0x24) {
    GT_STRUCT_BEGIN(Object_088819D0_588, 0x24)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_08881A4C, 0x40) {
    GT_STRUCT_BEGIN(Object_08881A4C, 0x40)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_0886AF24>, f8, 0x8);
    GT_MEMBER(Ptr<Object_088737EC>, first_table, 0xc);
    GT_MEMBER(Ptr<Object_08882928_helper>, helper, 0x10);
    GT_MEMBER(Object_0886F85C, f14, 0x14);
    GT_MEMBER(Object_08870210, f28, 0x28);
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08881A68_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08881A68_2, 0x4)
    GT_MEMBER(Ptr<Object_08881A68_2_0>, method_table, 0x0);
};

GT_STRUCT(Object_08881A68_2_0, 0x1c) {
    GT_STRUCT_BEGIN(Object_08881A68_2_0, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08881A68_current, 0x4) {
    GT_STRUCT_BEGIN(Object_08881A68_current, 0x4)
    GT_MEMBER(Ptr<Object_08881A68_current_0>, method_table, 0x0);
};

GT_STRUCT(Object_08881A68_current_0, 0x18) {
    GT_STRUCT_BEGIN(Object_08881A68_current_0, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08881A68_last, 0x4) {
    GT_STRUCT_BEGIN(Object_08881A68_last, 0x4)
    GT_MEMBER(Ptr<Object_08881A68_last_0>, method_table, 0x0);
};

GT_STRUCT(Object_08881A68_last_0, 0x2c) {
    GT_STRUCT_BEGIN(Object_08881A68_last_0, 0x2c)
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08881A68_slots, 0x44) {
    GT_STRUCT_BEGIN(Object_08881A68_slots, 0x44)
    GT_MEMBER(Ptr<Object_08881A68_last>, last, 0x40);
};

GT_STRUCT(Object_08881C38, 0x10) {
    GT_STRUCT_BEGIN(Object_08881C38, 0x10)
    GT_MEMBER(Ptr<Object_0886AF24>, handle, 0x8);
    GT_MEMBER(Ptr<Object_08881C38_C>, inner, 0xc);
};

GT_STRUCT(Object_08881C38_C, 0x16f4) {
    GT_STRUCT_BEGIN(Object_08881C38_C, 0x16f4)
    GT_MEMBER(u32, f16F0, 0x16f0);
};

GT_STRUCT(Object_08881C38_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08881C38_object, 0x4)
    GT_MEMBER(Ptr<Object_08881C38_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08881C38_object_0, 0x34) {
    GT_STRUCT_BEGIN(Object_08881C38_object_0, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08881CA4, 0x10) {
    GT_STRUCT_BEGIN(Object_08881CA4, 0x10)
    GT_MEMBER(Ptr<Object_0886B08C>, handle, 0x8);
    GT_MEMBER(Ptr<Object_08881CA4_inner>, inner, 0xc);
};

GT_STRUCT(Object_08881CA4_inner, 0x16f4) {
    GT_STRUCT_BEGIN(Object_08881CA4_inner, 0x16f4)
    GT_MEMBER(u32, status, 0x16f0);
};

GT_STRUCT(Object_08881D10, 0x10) {
    GT_STRUCT_BEGIN(Object_08881D10, 0x10)
    GT_MEMBER(Ptr<Object_08881D10_owner>, owner, 0xc);
};

GT_STRUCT(Object_08881D10_owner, 0x16f0) {
    GT_STRUCT_BEGIN(Object_08881D10_owner, 0x16f0)
    GT_MEMBER(u32, flags, 0x16ec);
};

GT_STRUCT(Object_08881D28, 0x10) {
    GT_STRUCT_BEGIN(Object_08881D28, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08881DC4, 0x10) {
    GT_STRUCT_BEGIN(Object_08881DC4, 0x10)
    GT_MEMBER(Ptr<Object_08881DC4_again>, target, 0xc);
};

GT_STRUCT(Object_08881DC4_again, 0x16e4) {
    GT_STRUCT_BEGIN(Object_08881DC4_again, 0x16e4)
    GT_MEMBER(float, fC6C, 0xc6c);
    GT_MEMBER(float, factor, 0xc70);
    GT_MEMBER(u32, flags, 0x16e0);
};

GT_STRUCT(Object_08881E10_1, 0x30) {
    GT_STRUCT_BEGIN(Object_08881E10_1, 0x30)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08885F78_1>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08885F78_1>, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(Ptr<Object_08899AB0_1>, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u8, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_08881E10_holder, 0x30) {
    GT_STRUCT_BEGIN(Object_08881E10_holder, 0x30)
    GT_MEMBER(Ptr<Object_08881E10_holder_0>, f0, 0x0);
    GT_MEMBER(Object_08899E34, block, 0x28);
};

GT_STRUCT(Object_08881E10_holder_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08881E10_holder_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08881F18, 0x10) {
    GT_STRUCT_BEGIN(Object_08881F18, 0x10)
    GT_MEMBER(Ptr<Object_08881F18_target>, target, 0x4);
    GT_MEMBER(Ptr<Object_0886AF24>, handle, 0x8);
    GT_MEMBER(Ptr<Object_088819D0>, fC, 0xc);
};

GT_STRUCT(Object_08881F18_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08881F18_1, 0x4)
    GT_MEMBER(Ptr<Object_08881F18_1_0>, method_table, 0x0);
};

GT_STRUCT(Object_08881F18_1_0, 0x28) {
    GT_STRUCT_BEGIN(Object_08881F18_1_0, 0x28)
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08881F18_record, 0x8) {
    GT_STRUCT_BEGIN(Object_08881F18_record, 0x8)
    GT_MEMBER(u32, flags, 0x4);
};

GT_STRUCT(Object_08881F18_found, 0x14) {
    GT_STRUCT_BEGIN(Object_08881F18_found, 0x14)
    GT_MEMBER(Object_08881F18_record, record, 0xc);
};

GT_STRUCT(Object_08881F18_target, 0x21) {
    GT_STRUCT_BEGIN(Object_08881F18_target, 0x21)
    GT_MEMBER(u8, f20, 0x20);
};

GT_STRUCT(Object_08881FCC, 0x10) {
    GT_STRUCT_BEGIN(Object_08881FCC, 0x10)
    GT_MEMBER(Ptr<Object_08881FCC_owner>, owner, 0xc);
};

GT_STRUCT(Object_08881FCC_owner, 0x50) {
    GT_STRUCT_BEGIN(Object_08881FCC_owner, 0x50)
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_08882030_ids, 0x10) {
    GT_STRUCT_BEGIN(Object_08882030_ids, 0x10)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(s16[7], entries, 0x2);
};

GT_STRUCT(Object_08882030_out, 0x26) {
    GT_STRUCT_BEGIN(Object_08882030_out, 0x26)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u16[18], f2, 0x2);
};

GT_STRUCT(Object_08882030_record, 0x32) {
    GT_STRUCT_BEGIN(Object_08882030_record, 0x32)
    GT_MEMBER(Object_08882030_out, fC, 0xc);
};

GT_STRUCT(Object_08882030_values, 0x8) {
    GT_STRUCT_BEGIN(Object_08882030_values, 0x8)
    GT_MEMBER(float, angle_degrees, 0x0);
    GT_MEMBER(float, active_node, 0x4);
};

GT_STRUCT(Object_088822CC_1, 0x3c) {
    GT_STRUCT_BEGIN(Object_088822CC_1, 0x3c)
    GT_MEMBER(float, x, 0x10);
    GT_MEMBER(float, y, 0x14);
    GT_MEMBER(float, z, 0x18);
    GT_MEMBER(float, w, 0x1c);
    GT_MEMBER(float, point_x, 0x30);
    GT_MEMBER(float, point_y, 0x34);
    GT_MEMBER(float, point_z, 0x38);
};

GT_STRUCT(Object_0888244C_DC4, 0xb8) {
    GT_STRUCT_BEGIN(Object_0888244C_DC4, 0xb8)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_0888244C, 0x16fc) {
    GT_STRUCT_BEGIN(Object_0888244C, 0x16fc)
    GT_MEMBER(Ptr<Object_0889DD64>, holder, 0x4c);
    GT_MEMBER(u32, block, 0x50);
    GT_MEMBER(Object_0888233C_1, point_data, 0x130);
    GT_MEMBER(Object_0888244C_DC4[12], fDC4, 0xdc4);
    GT_MEMBER(u32, entry_flags, 0x16e0);
    GT_MEMBER(float, f16E4, 0x16e4);
    GT_MEMBER(u32, f16E8, 0x16e8);
    GT_MEMBER(u32, flags, 0x16ec);
    GT_MEMBER(u32, index, 0x16f0);
    GT_MEMBER(u32, count, 0x16f4);
    GT_MEMBER(float, f16F8, 0x16f8);
};

GT_STRUCT(Object_088824F8, 0x10) {
    GT_STRUCT_BEGIN(Object_088824F8, 0x10)
    GT_MEMBER(Ptr<Object_088824F8_result>, handler, 0xc);
};

GT_STRUCT(Object_088824F8_result, 0x16e4) {
    GT_STRUCT_BEGIN(Object_088824F8_result, 0x16e4)
    GT_MEMBER(float, fDA8, 0xda8);
    GT_MEMBER(float, fE60, 0xe60);
    GT_MEMBER(float, fF18, 0xf18);
    GT_MEMBER(float, fFD0, 0xfd0);
    GT_MEMBER(u32, flags, 0x16e0);
};

GT_STRUCT(Object_08882558_dest, 0xc) {
    GT_STRUCT_BEGIN(Object_08882558_dest, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08882558_source, 0x24) {
    GT_STRUCT_BEGIN(Object_08882558_source, 0x24)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08882928_helper, 0x4) {
    GT_STRUCT_BEGIN(Object_08882928_helper, 0x4)
    GT_MEMBER(Ptr<u32>, vtable, 0x0);
};

GT_STRUCT(Object_088829A0, 0x5c) {
    GT_STRUCT_BEGIN(Object_088829A0, 0x5c)
    GT_MEMBER(Ptr<Object_088829A0_block>, shared_block, 0x50);
    GT_MEMBER(u32, method_table_1, 0x54);
    GT_MEMBER(u32, method_table_2, 0x58);
};

GT_STRUCT(Object_088829A0_block, 0x4) {
    GT_STRUCT_BEGIN(Object_088829A0_block, 0x4)
    GT_MEMBER(Ptr<Object_088829A0_table>, f0, 0x0);
};

GT_STRUCT(Object_088829A0_table, 0x10) {
    GT_STRUCT_BEGIN(Object_088829A0_table, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08882B20_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08882B20_1, 0x10)
    GT_MEMBER(Ptr<Object_08882B20_container>, container, 0xc);
};

GT_STRUCT(Object_08882B20_container, 0xc08) {
    GT_STRUCT_BEGIN(Object_08882B20_container, 0xc08)
    GT_MEMBER(Ptr<Object_0889DD64>, f4C, 0x4c);
    GT_MEMBER(Object_0888233C_1, quaternion, 0x130);
};

GT_STRUCT(Object_08882B20_entry_C, 0xc) {
    GT_STRUCT_BEGIN(Object_08882B20_entry_C, 0xc)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_08882B20_entry, 0x18) {
    GT_STRUCT_BEGIN(Object_08882B20_entry, 0x18)
    GT_MEMBER(Ptr<u8>, name, 0x4);
    GT_MEMBER(u32, count, 0x8);
    GT_MEMBER(Object_08882B20_entry_C[1], fC, 0xc);
};

GT_STRUCT(Object_08882B20_lookup, 0xa0) {
    GT_STRUCT_BEGIN(Object_08882B20_lookup, 0xa0)
    GT_MEMBER(u32, limit, 0x98);
    GT_MEMBER(Ptr<u32>, list, 0x9c);
};

GT_STRUCT(Object_08883010_found, 0x54) {
    GT_STRUCT_BEGIN(Object_08883010_found, 0x54)
    GT_MEMBER(Ptr<Object_08883010_member>, member, 0x50);
};

GT_STRUCT(Object_08883010_member, 0xd0) {
    GT_STRUCT_BEGIN(Object_08883010_member, 0xd0)
    GT_MEMBER(Vector3, f34, 0x34);
    GT_MEMBER(Vector3, fC4, 0xc4);
};

GT_STRUCT(Object_0888329C_fields, 0x4) {
    GT_STRUCT_BEGIN(Object_0888329C_fields, 0x4)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(s16[1], f2, 0x2);
};

GT_STRUCT(Object_0888329C_again, 0x10) {
    GT_STRUCT_BEGIN(Object_0888329C_again, 0x10)
    GT_MEMBER(Object_0888329C_fields, fC, 0xc);
};

GT_STRUCT(Object_0888329C_reference, 0x10) {
    GT_STRUCT_BEGIN(Object_0888329C_reference, 0x10)
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_08883B7C, 0x10) {
    GT_STRUCT_BEGIN(Object_08883B7C, 0x10)
    GT_MEMBER(Ptr<Object_08883B7C_4>, f4, 0x4);
    GT_MEMBER(Ptr<Object_0886AF24>, f8, 0x8);
    GT_MEMBER(Ptr<Object_088819D0>, fC, 0xc);
};

GT_STRUCT(Object_08883B7C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08883B7C_1, 0x4)
    GT_MEMBER(Ptr<Object_08883B7C_1_0>, method_table, 0x0);
};

GT_STRUCT(Object_08883B7C_1_0, 0x20) {
    GT_STRUCT_BEGIN(Object_08883B7C_1_0, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08883B7C_4, 0x21) {
    GT_STRUCT_BEGIN(Object_08883B7C_4, 0x21)
    GT_MEMBER(u8, f20, 0x20);
};

GT_STRUCT(Object_08883B7C_o, 0x4) {
    GT_STRUCT_BEGIN(Object_08883B7C_o, 0x4)
    GT_MEMBER(Ptr<Object_08883B7C_o_0>, f0, 0x0);
};

GT_STRUCT(Object_08883B7C_o_0, 0x2c) {
    GT_STRUCT_BEGIN(Object_08883B7C_o_0, 0x2c)
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08883E74_handler, 0x4) {
    GT_STRUCT_BEGIN(Object_08883E74_handler, 0x4)
    GT_MEMBER(Ptr<Object_08883E74_table>, table, 0x0);
};

GT_STRUCT(Object_08883E74_table, 0x34) {
    GT_STRUCT_BEGIN(Object_08883E74_table, 0x34)
    GT_MEMBER(u32, notify, 0x30);
};

GT_STRUCT(Object_08884208_base, 0x26) {
    GT_STRUCT_BEGIN(Object_08884208_base, 0x26)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u16[18], f2, 0x2);
};

GT_STRUCT(Object_08884208, 0x197c) {
    GT_STRUCT_BEGIN(Object_08884208, 0x197c)
    GT_MEMBER(u32[3], f40, 0x40);
    GT_MEMBER(u32, f4C, 0x4c);
    GT_MEMBER(u32, f50, 0x50);
    GT_MEMBER(Object_0889FC80, blend, 0x54);
    GT_MEMBER(Object_0889FBA0, records, 0xc08);
    GT_MEMBER(u32, f16E0, 0x16e0);
    GT_MEMBER(u32, f16E4, 0x16e4);
    GT_MEMBER(float, f16E8, 0x16e8);
    GT_MEMBER(u32, f16EC, 0x16ec);
    GT_MEMBER(u32, f16F0, 0x16f0);
    GT_MEMBER(u32, f16F4, 0x16f4);
    GT_MEMBER(u32, f16F8, 0x16f8);
    GT_MEMBER(u32[4], f16FC, 0x16fc);
    GT_MEMBER(u32[4], f170C, 0x170c);
    GT_MEMBER(Object_08884208_base[16], row_records, 0x171c);
};

GT_STRUCT(Object_08884208_DC4, 0xb8) {
    GT_STRUCT_BEGIN(Object_08884208_DC4, 0xb8)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_088845A0_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_088845A0_slot, 0x4)
    GT_MEMBER(Ptr<Object_088845A0_owned>, owned_object, 0x0);
};

GT_STRUCT(Object_088845A0, 0x12c) {
    GT_STRUCT_BEGIN(Object_088845A0, 0x12c)
    GT_MEMBER(Object_088845A0_slot[3], slots, 0x40);
    GT_MEMBER(Ptr<Object_088845A0_block>, shared_block, 0x50);
    GT_MEMBER(Object_0886FA90, member, 0x54);
};

GT_STRUCT(Object_088845A0_block, 0x4) {
    GT_STRUCT_BEGIN(Object_088845A0_block, 0x4)
    GT_MEMBER(Ptr<Object_088845A0_table>, table, 0x0);
};

GT_STRUCT(Object_088845A0_methods, 0x30) {
    GT_STRUCT_BEGIN(Object_088845A0_methods, 0x30)
    GT_MEMBER(u32, release, 0x2c);
};

GT_STRUCT(Object_088845A0_owned, 0x4) {
    GT_STRUCT_BEGIN(Object_088845A0_owned, 0x4)
    GT_MEMBER(Ptr<Object_088845A0_methods>, methods, 0x0);
};

GT_STRUCT(Object_088845A0_table, 0x10) {
    GT_STRUCT_BEGIN(Object_088845A0_table, 0x10)
    GT_MEMBER(u32, destroy, 0xc);
};

GT_STRUCT(Object_08884758, 0x14) {
    GT_STRUCT_BEGIN(Object_08884758, 0x14)
    GT_MEMBER(u16, lookup_result, 0x12);
};

GT_STRUCT(Object_08884B80, 0x4) {
    GT_STRUCT_BEGIN(Object_08884B80, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08884B80_1, 0x170) {
    GT_STRUCT_BEGIN(Object_08884B80_1, 0x170)
    GT_MEMBER(u32, f16C, 0x16c);
};

GT_STRUCT(Object_08884B8C_1, 0x16c) {
    GT_STRUCT_BEGIN(Object_08884B8C_1, 0x16c)
    GT_MEMBER(float, f168, 0x168);
};

GT_STRUCT(Object_08884B98_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08884B98_object, 0x4)
    GT_MEMBER(Ptr<Object_08BA637C_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08884DF4_address, 0x4) {
    GT_STRUCT_BEGIN(Object_08884DF4_address, 0x4)
    GT_MEMBER(u32, flags, 0x0);
};

GT_STRUCT(Object_08884DA0_base, 0x80) {
    GT_STRUCT_BEGIN(Object_08884DA0_base, 0x80)
    GT_MEMBER(Object_08884DF4_address[31], flag_bitmaps, 0x0);
    GT_MEMBER(u32, f7C, 0x7c);
};

GT_STRUCT(Object_08884FA0, 0x74) {
    GT_STRUCT_BEGIN(Object_08884FA0, 0x74)
    GT_MEMBER(Ptr<Object_08884FA0_held>, held_object, 0x40);
    GT_MEMBER(u32, enabled, 0x70);
};

GT_STRUCT(Object_08884FA0_held, 0x50) {
    GT_STRUCT_BEGIN(Object_08884FA0_held, 0x50)
    GT_MEMBER(Ptr<Object_08AFBDB0>, entry, 0x4c);
};

GT_STRUCT(Object_08884FF4_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08884FF4_object, 0x4)
    GT_MEMBER(Ptr<Object_08884FF4_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08884FF4_object_0, 0x90) {
    GT_STRUCT_BEGIN(Object_08884FF4_object_0, 0x90)
    GT_MEMBER(u32, f8C, 0x8c);
};

GT_STRUCT(Object_0888504C_stored, 0x4) {
    GT_STRUCT_BEGIN(Object_0888504C_stored, 0x4)
    GT_MEMBER(Ptr<Object_0888504C_stored_0>, method_table, 0x0);
};

GT_STRUCT(Object_0888504C_stored_0, 0xc) {
    GT_STRUCT_BEGIN(Object_0888504C_stored_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0888504C_tail, 0x4) {
    GT_STRUCT_BEGIN(Object_0888504C_tail, 0x4)
    GT_MEMBER(Ptr<Object_0888504C_tail_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_0888504C_tail_vtable, 0x2c) {
    GT_STRUCT_BEGIN(Object_0888504C_tail_vtable, 0x2c)
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08885268_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08885268_result, 0x4)
    GT_MEMBER(Ptr<Object_08885268_result_0>, method_table, 0x0);
};

GT_STRUCT(Object_08885268_result_0, 0x38) {
    GT_STRUCT_BEGIN(Object_08885268_result_0, 0x38)
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_08885274, 0x10) {
    GT_STRUCT_BEGIN(Object_08885274, 0x10)
    GT_MEMBER(Ptr<Object_08885274_object>, fC, 0xc);
};

GT_STRUCT(Object_08885274_object, 0x50) {
    GT_STRUCT_BEGIN(Object_08885274_object, 0x50)
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_088852A0, 0x10) {
    GT_STRUCT_BEGIN(Object_088852A0, 0x10)
    GT_MEMBER(Ptr<Object_08884FA0>, named_entry, 0xc);
};

GT_STRUCT(Object_088852A8, 0x10) {
    GT_STRUCT_BEGIN(Object_088852A8, 0x10)
    GT_MEMBER(Ptr<Object_088852A8_result>, inner, 0xc);
};

GT_STRUCT(Object_088852A8_result, 0x78) {
    GT_STRUCT_BEGIN(Object_088852A8_result, 0x78)
    GT_MEMBER(u32, f74, 0x74);
};

GT_STRUCT(Object_088852BC, 0x10) {
    GT_STRUCT_BEGIN(Object_088852BC, 0x10)
    GT_MEMBER(Ptr<Object_088737EC>, flags, 0xc);
};

GT_STRUCT(Object_088852C4, 0x10) {
    GT_STRUCT_BEGIN(Object_088852C4, 0x10)
    GT_MEMBER(Ptr<Object_088737EC>, flag_bitmap, 0xc);
};

GT_STRUCT(Object_0888531C_header, 0xc) {
    GT_STRUCT_BEGIN(Object_0888531C_header, 0xc)
    GT_MEMBER(s16, f6, 0x6);
    GT_MEMBER(u32[1], entry_ids, 0x8);
};

GT_STRUCT(Object_0888531C_node, 0x4) {
    GT_STRUCT_BEGIN(Object_0888531C_node, 0x4)
    GT_MEMBER(Ptr<u8>, name, 0x0);
};

GT_STRUCT(Object_088853F0_1, 0xdc) {
    GT_STRUCT_BEGIN(Object_088853F0_1, 0xdc)
    GT_MEMBER(Ptr<Object_088853F0_1_0>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_088853F0_1>, base, 0x8);
    GT_MEMBER(u16, track_id, 0xc);
    GT_MEMBER(u16, fE, 0xe);
    GT_MEMBER(u16, entry_count, 0x10);
    GT_MEMBER(u16, string_index, 0x12);
    GT_MEMBER(u16, part_count, 0x14);
    GT_MEMBER(u16, f18, 0x18);
    GT_MEMBER(u16, f1C, 0x1c);
    GT_MEMBER(u16, named_entry_count, 0x1e);
    GT_MEMBER(u16, word_count, 0x20);
    GT_MEMBER(u16, base_count, 0x2a);
    GT_MEMBER(u16, f2C, 0x2c);
    GT_MEMBER(s16, f2E, 0x2e);
    GT_MEMBER(Ptr<Object_08BA61DC_block>, entries, 0x30);
    GT_MEMBER(Ptr<Object_08C42398>, name_entries, 0x34);
    GT_MEMBER(Ptr<Object_08AF8624>, display_entries, 0x38);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, f44, 0x44);
    GT_MEMBER(Ptr<Object_0890153C>, textures, 0x48);
    GT_MEMBER(Ptr<u32>, f4C, 0x4c);
    GT_MEMBER(Ptr<Object_08AF5BF0_entry>, node_entries, 0x50);
    GT_MEMBER(Ptr<u32>, id_table, 0x54);
    GT_MEMBER(Ptr<Object_08AF802C_entries>, handler_entries, 0x58);
    GT_MEMBER(u32, script_data, 0x64);
    GT_MEMBER(Ptr<Object_08AF7FF8_1>, track, 0x68);
    GT_MEMBER(u32, f6C, 0x6c);
    GT_MEMBER(Ptr<Object_08AFD45C>, animation_data, 0x84);
    GT_MEMBER(u32, f88, 0x88);
    GT_MEMBER(u16, kind, 0x8c);
    GT_MEMBER(Ptr<Object_08B531B4>, mesh, 0x94);
    GT_MEMBER(Ptr<Object_08AF5BF0_node>, nodes, 0x9c);
    GT_MEMBER(Ptr<u32>, records, 0xa4);
    GT_MEMBER(Ptr<Object_08B53258>, draw_entries, 0xa8);
    GT_MEMBER(u32, stamp, 0xac);
    GT_MEMBER(Object_08AF7FF8_1, embedded_track, 0xb0);
};

GT_STRUCT(Object_088853F0_1_0, 0x1c) {
    GT_STRUCT_BEGIN(Object_088853F0_1_0, 0x1c)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_0888549C, 0x10) {
    GT_STRUCT_BEGIN(Object_0888549C, 0x10)
    GT_MEMBER(Ptr<Object_0888549C_object>, fC, 0xc);
};

GT_STRUCT(Object_0888549C_object, 0x44) {
    GT_STRUCT_BEGIN(Object_0888549C_object, 0x44)
    GT_MEMBER(u32, f40, 0x40);
};

GT_STRUCT(Object_088854A8_C, 0x44) {
    GT_STRUCT_BEGIN(Object_088854A8_C, 0x44)
    GT_MEMBER(Ptr<Object_088854A8_holder>, f40, 0x40);
};

GT_STRUCT(Object_088854A8_holder, 0x34) {
    GT_STRUCT_BEGIN(Object_088854A8_holder, 0x34)
    GT_MEMBER(Ptr<Object_088854A8_object>, f30, 0x30);
};

GT_STRUCT(Object_088854A8_object, 0x18) {
    GT_STRUCT_BEGIN(Object_088854A8_object, 0x18)
    GT_MEMBER(u8, low, 0x13);
    GT_MEMBER(u32, high, 0x14);
};

GT_STRUCT(Object_088854DC_1, 0x10) {
    GT_STRUCT_BEGIN(Object_088854DC_1, 0x10)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, z, 0x8);
    GT_MEMBER(u32, w, 0xc);
};

GT_STRUCT(Object_088854DC_source, 0x40) {
    GT_STRUCT_BEGIN(Object_088854DC_source, 0x40)
    GT_MEMBER(u32, x, 0x30);
    GT_MEMBER(u32, y, 0x34);
    GT_MEMBER(u32, z, 0x38);
    GT_MEMBER(u32, w, 0x3c);
};

GT_STRUCT(Object_08885558, 0x8) {
    GT_STRUCT_BEGIN(Object_08885558, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08885790_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08885790_1, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088858B0_slot, 0xc) {
    GT_STRUCT_BEGIN(Object_088858B0_slot, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, child, 0x8);
};

GT_STRUCT(Object_0888598C, 0x10) {
    GT_STRUCT_BEGIN(Object_0888598C, 0x10)
    GT_MEMBER(Ptr<Object_088737EC>, archive, 0xc);
};

GT_STRUCT(Object_08885994_back, 0x1c) {
    GT_STRUCT_BEGIN(Object_08885994_back, 0x1c)
    GT_MEMBER(u32, is_ready, 0x18);
};

GT_STRUCT(Object_08885994_front, 0xc) {
    GT_STRUCT_BEGIN(Object_08885994_front, 0xc)
    GT_MEMBER(Ptr<Object_088853F0_1>, source, 0x8);
};

GT_STRUCT(Object_08885B90_again, 0x10) {
    GT_STRUCT_BEGIN(Object_08885B90_again, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, callback, 0xc);
};

GT_STRUCT(Object_08885B90_owned, 0x4) {
    GT_STRUCT_BEGIN(Object_08885B90_owned, 0x4)
    GT_MEMBER(Ptr<Object_08885B90_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08885B90_vtable, 0x30) {
    GT_STRUCT_BEGIN(Object_08885B90_vtable, 0x30)
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_08885F78_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08885F78_1, 0x8)
    GT_MEMBER(Ptr<Object_08AF1C40>, f4, 0x4);
};

GT_STRUCT(Object_0888619C_1, 0x14) {
    GT_STRUCT_BEGIN(Object_0888619C_1, 0x14)
    GT_MEMBER(Ptr<Object_08885F78_1>, handler_1, 0x4);
    GT_MEMBER(Ptr<Object_08885F78_1>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08885F78_1>, handler_3, 0x10);
};

GT_STRUCT(Object_0888619C_point, 0x8) {
    GT_STRUCT_BEGIN(Object_0888619C_point, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0888619C_point_v2, 0x8) {
    GT_STRUCT_BEGIN(Object_0888619C_point_v2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0888619C_state, 0x8) {
    GT_STRUCT_BEGIN(Object_0888619C_state, 0x8)
    GT_MEMBER(u32, flags, 0x0);
    GT_MEMBER(u32, secondary_flags, 0x4);
};

GT_STRUCT(Object_0888619C_record3, 0x14) {
    GT_STRUCT_BEGIN(Object_0888619C_record3, 0x14)
    GT_MEMBER(Object_0888619C_state, state, 0xc);
};

GT_STRUCT(Object_0888654C, 0x10) {
    GT_STRUCT_BEGIN(Object_0888654C, 0x10)
    GT_MEMBER(Ptr<Object_0886A9C0>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_088737EC>, target, 0xc);
};

GT_STRUCT(Object_08886B00_colon, 0x0) {
    GT_STRUCT_BEGIN(Object_08886B00_colon, 0x0)
};

GT_STRUCT(Object_08886B00_first_record, 0x28) {
    GT_STRUCT_BEGIN(Object_08886B00_first_record, 0x28)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_089F09EC_1, text, 0xc);
    GT_MEMBER(u32, text_flag, 0x24);
};

GT_STRUCT(Object_08886E88, 0x10) {
    GT_STRUCT_BEGIN(Object_08886E88, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08887054_1>, member, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_08886EDC_table, 0x2c) {
    GT_STRUCT_BEGIN(Object_08886EDC_table, 0x2c)
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08886F74_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08886F74_1, 0xc)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, z, 0x8);
};

GT_STRUCT(Object_08886FE8_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08886FE8_1, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08887054_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08887054_1, 0x4)
    GT_MEMBER(Ptr<Object_08886EDC_table>, method_table, 0x0);
};

GT_STRUCT(Object_08887094, 0xc) {
    GT_STRUCT_BEGIN(Object_08887094, 0xc)
    GT_MEMBER(u32, base, 0x8);
};

GT_STRUCT(Object_088870A4, 0x10) {
    GT_STRUCT_BEGIN(Object_088870A4, 0x10)
    GT_MEMBER(u32, begin, 0x8);
    GT_MEMBER(u32, end, 0xc);
};

GT_STRUCT(Object_088870C0, 0x58) {
    GT_STRUCT_BEGIN(Object_088870C0, 0x58)
    GT_MEMBER(u32, group, 0x54);
};

GT_STRUCT(Object_088870C0_begin, 0x8) {
    GT_STRUCT_BEGIN(Object_088870C0_begin, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088870C0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088870C0_object, 0x4)
    GT_MEMBER(Ptr<Object_088870C0_table>, method_table, 0x0);
};

GT_STRUCT(Object_088870C0_record, 0x10) {
    GT_STRUCT_BEGIN(Object_088870C0_record, 0x10)
    GT_MEMBER(Ptr<Object_088870C0_begin>, begin, 0x8);
    GT_MEMBER(u32, end, 0xc);
};

GT_STRUCT(Object_088870C0_table, 0x2c) {
    GT_STRUCT_BEGIN(Object_088870C0_table, 0x2c)
    GT_MEMBER(u32, method, 0x28);
};

GT_STRUCT(Object_0888712C, 0x9c) {
    GT_STRUCT_BEGIN(Object_0888712C, 0x9c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_0888712C_counter>, counter, 0x4);
    GT_MEMBER(u32, block_begin, 0x8);
    GT_MEMBER(u32, block_end, 0xc);
    GT_MEMBER(Ptr<Object_08BA7990_element>, element, 0x1c);
    GT_MEMBER(Object_08BA7D2C[1], slot_element_lists, 0x28);
    GT_MEMBER(Object_08BA7990_node, f40, 0x40);
    GT_MEMBER(Object_08B1C2BC, container, 0x4c);
};

GT_STRUCT(Object_0888712C_1_28, 0xc) {
    GT_STRUCT_BEGIN(Object_0888712C_1_28, 0xc)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0888712C_1, 0x58) {
    GT_STRUCT_BEGIN(Object_0888712C_1, 0x58)
    GT_MEMBER(Object_0888712C_1_28[3], bank_tables, 0x28);
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_0888712C_counter, 0x8) {
    GT_STRUCT_BEGIN(Object_0888712C_counter, 0x8)
    GT_MEMBER(u32, reference_count, 0x4);
};

GT_STRUCT(Object_0888712C_pair_value, 0x8) {
    GT_STRUCT_BEGIN(Object_0888712C_pair_value, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_0888712C_counter>, counter, 0x4);
};

GT_STRUCT(Object_08887180_answer, 0x8) {
    GT_STRUCT_BEGIN(Object_08887180_answer, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, shared, 0x4);
};

GT_STRUCT(Object_088871DC, 0x28) {
    GT_STRUCT_BEGIN(Object_088871DC, 0x28)
    GT_MEMBER(u32, holder, 0x24);
};

GT_STRUCT(Object_08887520, 0x8) {
    GT_STRUCT_BEGIN(Object_08887520, 0x8)
    GT_MEMBER(Ptr<Object_08887520_0>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08887520_4>, f4, 0x4);
};

GT_STRUCT(Object_08887520_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08887520_0, 0x4)
    GT_MEMBER(Ptr<Object_08887520_0_0>, f0, 0x0);
};

GT_STRUCT(Object_08887520_0_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08887520_0_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08887520_4, 0xc) {
    GT_STRUCT_BEGIN(Object_08887520_4, 0xc)
    GT_MEMBER(Ptr<Object_08887520_4_0>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08887520_4_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08887520_4_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088875CC, 0x8) {
    GT_STRUCT_BEGIN(Object_088875CC, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_088875CC_block>, block, 0x4);
};

GT_STRUCT(Object_088875CC_block, 0x4) {
    GT_STRUCT_BEGIN(Object_088875CC_block, 0x4)
    GT_MEMBER(Ptr<Object_088875CC_table>, method_table, 0x0);
};

GT_STRUCT(Object_088875CC_table, 0x10) {
    GT_STRUCT_BEGIN(Object_088875CC_table, 0x10)
    GT_MEMBER(u32, destroy_method, 0xc);
};

GT_STRUCT(Object_08887678, 0x4) {
    GT_STRUCT_BEGIN(Object_08887678, 0x4)
    GT_MEMBER(Ptr<Object_08887678_0>, f0, 0x0);
};

GT_STRUCT(Object_08887678_0, 0x2c) {
    GT_STRUCT_BEGIN(Object_08887678_0, 0x2c)
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08887678_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08887678_2, 0x4)
    GT_MEMBER(Ptr<Object_08887678_2_0>, f0, 0x0);
};

GT_STRUCT(Object_08887678_2_0, 0x28) {
    GT_STRUCT_BEGIN(Object_08887678_2_0, 0x28)
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_088877DC_1, 0x14) {
    GT_STRUCT_BEGIN(Object_088877DC_1, 0x14)
    GT_MEMBER(Ptr<Object_088877DC_table>, table, 0x4);
    GT_MEMBER(Ptr<Object_08B1BE48>, key, 0x10);
};

GT_STRUCT(Object_088877DC_2, 0x4) {
    GT_STRUCT_BEGIN(Object_088877DC_2, 0x4)
    GT_MEMBER(Ptr<Object_088877DC_2_0>, method_table, 0x0);
};

GT_STRUCT(Object_088877DC_2_0, 0xc) {
    GT_STRUCT_BEGIN(Object_088877DC_2_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088877DC_block, 0x4) {
    GT_STRUCT_BEGIN(Object_088877DC_block, 0x4)
    GT_MEMBER(Ptr<Object_088877DC_block_0>, method_table, 0x0);
};

GT_STRUCT(Object_088877DC_block_0, 0x10) {
    GT_STRUCT_BEGIN(Object_088877DC_block_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088877DC_entity, 0x4) {
    GT_STRUCT_BEGIN(Object_088877DC_entity, 0x4)
    GT_MEMBER(Ptr<Object_088877DC_entity_0>, method_table, 0x0);
};

GT_STRUCT(Object_088877DC_entity_0, 0xc) {
    GT_STRUCT_BEGIN(Object_088877DC_entity_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088877DC_first, 0x4) {
    GT_STRUCT_BEGIN(Object_088877DC_first, 0x4)
    GT_MEMBER(Ptr<Object_088877DC_first_0>, method_table, 0x0);
};

GT_STRUCT(Object_088877DC_first_0, 0x28) {
    GT_STRUCT_BEGIN(Object_088877DC_first_0, 0x28)
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_088877DC_once, 0x4) {
    GT_STRUCT_BEGIN(Object_088877DC_once, 0x4)
    GT_MEMBER(Ptr<Object_088877DC_once_0>, method_table, 0x0);
};

GT_STRUCT(Object_088877DC_once_0, 0xc) {
    GT_STRUCT_BEGIN(Object_088877DC_once_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088877DC_pointer, 0x4) {
    GT_STRUCT_BEGIN(Object_088877DC_pointer, 0x4)
    GT_MEMBER(Ptr<Object_088877DC_pointer_0>, method_table, 0x0);
};

GT_STRUCT(Object_088877DC_pointer_0, 0x20) {
    GT_STRUCT_BEGIN(Object_088877DC_pointer_0, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_088877DC_table, 0x28) {
    GT_STRUCT_BEGIN(Object_088877DC_table, 0x28)
    GT_MEMBER(u32, begin, 0x20);
    GT_MEMBER(u32, end, 0x24);
};

GT_STRUCT(Object_08887F14_source, 0x8) {
    GT_STRUCT_BEGIN(Object_08887F14_source, 0x8)
    GT_MEMBER(u32, payload, 0x0);
    GT_MEMBER(u32, holder, 0x4);
};

GT_STRUCT(Object_088898DC_slots, 0xc) {
    GT_STRUCT_BEGIN(Object_088898DC_slots, 0xc)
    GT_MEMBER(s32, slot, 0x8);
};

GT_STRUCT(Object_088881C8_list, 0xc) {
    GT_STRUCT_BEGIN(Object_088881C8_list, 0xc)
    GT_MEMBER(s32, current_index, 0x8);
};

GT_STRUCT(Object_088881C8, 0x58) {
    GT_STRUCT_BEGIN(Object_088881C8, 0x58)
    GT_MEMBER(Object_088898DC_slots, slots, 0x40);
    GT_MEMBER(Object_088881C8_list, list, 0x4c);
};

GT_STRUCT(Object_088881C8_1, 0x24) {
    GT_STRUCT_BEGIN(Object_088881C8_1, 0x24)
    GT_MEMBER(Ptr<Object_08B1BE58>, f10, 0x10);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_088881C8_begin, 0x8) {
    GT_STRUCT_BEGIN(Object_088881C8_begin, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088881C8_elements, 0x8) {
    GT_STRUCT_BEGIN(Object_088881C8_elements, 0x8)
    GT_MEMBER(Ptr<Object_088881C8_begin>, begin, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_088881C8_record, 0x10) {
    GT_STRUCT_BEGIN(Object_088881C8_record, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_088881C8_elements, elements, 0x8);
};

GT_STRUCT(Object_088882C0_begin, 0x8) {
    GT_STRUCT_BEGIN(Object_088882C0_begin, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088882C0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_088882C0_object, 0x4)
    GT_MEMBER(Ptr<Object_088882C0_table>, method_table, 0x0);
};

GT_STRUCT(Object_088882C0_record, 0x10) {
    GT_STRUCT_BEGIN(Object_088882C0_record, 0x10)
    GT_MEMBER(Ptr<Object_088882C0_begin>, begin, 0x8);
    GT_MEMBER(u32, end, 0xc);
};

GT_STRUCT(Object_088882C0_table, 0x28) {
    GT_STRUCT_BEGIN(Object_088882C0_table, 0x28)
    GT_MEMBER(u32, method, 0x24);
};

GT_STRUCT(Object_0888832C_1_0, 0xc) {
    GT_STRUCT_BEGIN(Object_0888832C_1_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0888832C_2_0, 0xc) {
    GT_STRUCT_BEGIN(Object_0888832C_2_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088884C4, 0x10) {
    GT_STRUCT_BEGIN(Object_088884C4, 0x10)
    GT_MEMBER(u32, base, 0xc);
};

GT_STRUCT(Object_088884D4, 0x14) {
    GT_STRUCT_BEGIN(Object_088884D4, 0x14)
    GT_MEMBER(u32, begin, 0xc);
    GT_MEMBER(u32, end, 0x10);
};

GT_STRUCT(Object_088884F8, 0x10) {
    GT_STRUCT_BEGIN(Object_088884F8, 0x10)
    GT_MEMBER(Ptr<Object_088884F8_C>, children, 0xc);
};

GT_STRUCT(Object_088884F8_C, 0x8) {
    GT_STRUCT_BEGIN(Object_088884F8_C, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088884F8_child, 0x4) {
    GT_STRUCT_BEGIN(Object_088884F8_child, 0x4)
    GT_MEMBER(Ptr<Object_088884F8_child_0>, method_table, 0x0);
};

GT_STRUCT(Object_088884F8_child_0, 0x24) {
    GT_STRUCT_BEGIN(Object_088884F8_child_0, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08888578, 0x4c) {
    GT_STRUCT_BEGIN(Object_08888578, 0x4c)
    GT_MEMBER(u32, group, 0x48);
};

GT_STRUCT(Object_08888578_begin, 0x8) {
    GT_STRUCT_BEGIN(Object_08888578_begin, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08888578_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08888578_object, 0x4)
    GT_MEMBER(Ptr<Object_08888578_table>, method_table, 0x0);
};

GT_STRUCT(Object_08888578_record, 0x14) {
    GT_STRUCT_BEGIN(Object_08888578_record, 0x14)
    GT_MEMBER(Ptr<Object_08888578_begin>, begin, 0xc);
    GT_MEMBER(u32, end, 0x10);
};

GT_STRUCT(Object_08888578_table, 0x3c) {
    GT_STRUCT_BEGIN(Object_08888578_table, 0x3c)
    GT_MEMBER(u32, method, 0x38);
};

GT_STRUCT(Object_088885E4_counted, 0x8) {
    GT_STRUCT_BEGIN(Object_088885E4_counted, 0x8)
    GT_MEMBER(u32, reference_count, 0x4);
};

GT_STRUCT(Object_088885E4_source, 0x8) {
    GT_STRUCT_BEGIN(Object_088885E4_source, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_088885E4_counted>, counter, 0x4);
};

GT_STRUCT(Object_08888640, 0x90) {
    GT_STRUCT_BEGIN(Object_08888640, 0x90)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08888640_counter>, counter, 0x4);
    GT_MEMBER(u32, second_method_table, 0x8);
    GT_MEMBER(u32, buffer, 0xc);
    GT_MEMBER(u32, size, 0x10);
    GT_MEMBER(Object_08BA9710[3], slot_item_lists, 0x1c);
    GT_MEMBER(Object_08B1C2BC, slots, 0x40);
};

GT_STRUCT(Object_08888640_1_1C, 0xc) {
    GT_STRUCT_BEGIN(Object_08888640_1_1C, 0xc)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08888640_1, 0x4c) {
    GT_STRUCT_BEGIN(Object_08888640_1, 0x4c)
    GT_MEMBER(Object_08888640_1_1C[3], bank_tables, 0x1c);
    GT_MEMBER(u32, bank, 0x48);
};

GT_STRUCT(Object_08888640_counter, 0x8) {
    GT_STRUCT_BEGIN(Object_08888640_counter, 0x8)
    GT_MEMBER(u32, reference_count, 0x4);
};

GT_STRUCT(Object_08888640_pair_value, 0x8) {
    GT_STRUCT_BEGIN(Object_08888640_pair_value, 0x8)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08888640_counter>, counter, 0x4);
};

GT_STRUCT(Object_08888694, 0x8) {
    GT_STRUCT_BEGIN(Object_08888694, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08888694_control>, control, 0x4);
};

GT_STRUCT(Object_08888694_control, 0x8) {
    GT_STRUCT_BEGIN(Object_08888694_control, 0x8)
    GT_MEMBER(u32, reference_count, 0x4);
};

GT_STRUCT(Object_08888694_found, 0x8) {
    GT_STRUCT_BEGIN(Object_08888694_found, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08888694_control>, control, 0x4);
};

GT_STRUCT(Object_088886F0, 0x8) {
    GT_STRUCT_BEGIN(Object_088886F0, 0x8)
    GT_MEMBER(Ptr<Object_088886F0_owner>, owner, 0x0);
    GT_MEMBER(Ptr<Object_088886F0_control>, control, 0x4);
};

GT_STRUCT(Object_088886F0_control, 0x4) {
    GT_STRUCT_BEGIN(Object_088886F0_control, 0x4)
    GT_MEMBER(Ptr<Object_088886F0_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_088886F0_owner, 0x4) {
    GT_STRUCT_BEGIN(Object_088886F0_owner, 0x4)
    GT_MEMBER(Ptr<Object_088886F0_owner_0>, method_table, 0x0);
};

GT_STRUCT(Object_088886F0_owner_0, 0xc) {
    GT_STRUCT_BEGIN(Object_088886F0_owner_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088886F0_vtable, 0x10) {
    GT_STRUCT_BEGIN(Object_088886F0_vtable, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0888879C, 0x8) {
    GT_STRUCT_BEGIN(Object_0888879C, 0x8)
    GT_MEMBER(Ptr<Object_0888879C_first>, f0, 0x0);
    GT_MEMBER(Ptr<Object_0888879C_second>, f4, 0x4);
};

GT_STRUCT(Object_0888879C_first, 0x4) {
    GT_STRUCT_BEGIN(Object_0888879C_first, 0x4)
    GT_MEMBER(Ptr<Object_0888879C_first_0>, method_table, 0x0);
};

GT_STRUCT(Object_0888879C_first_0, 0xc) {
    GT_STRUCT_BEGIN(Object_0888879C_first_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0888879C_second, 0xc) {
    GT_STRUCT_BEGIN(Object_0888879C_second, 0xc)
    GT_MEMBER(Ptr<Object_0888879C_vtable>, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0888879C_vtable, 0x10) {
    GT_STRUCT_BEGIN(Object_0888879C_vtable, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, release_method, 0xc);
};

GT_STRUCT(Object_08888988, 0x4) {
    GT_STRUCT_BEGIN(Object_08888988, 0x4)
    GT_MEMBER(Ptr<Object_08888988_0>, method_table, 0x0);
};

GT_STRUCT(Object_08888988_0, 0x28) {
    GT_STRUCT_BEGIN(Object_08888988_0, 0x28)
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08888988_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08888988_2, 0x4)
    GT_MEMBER(Ptr<Object_08888988_2_0>, method_table, 0x0);
};

GT_STRUCT(Object_08888988_2_0, 0x20) {
    GT_STRUCT_BEGIN(Object_08888988_2_0, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08888988_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08888988_3, 0x4)
    GT_MEMBER(Ptr<Object_08888988_3_0>, method_table, 0x0);
};

GT_STRUCT(Object_08888988_3_0, 0x68) {
    GT_STRUCT_BEGIN(Object_08888988_3_0, 0x68)
    GT_MEMBER(u32, f64, 0x64);
};

GT_STRUCT(Object_08888988_block, 0xc) {
    GT_STRUCT_BEGIN(Object_08888988_block, 0xc)
    GT_MEMBER(Ptr<Object_08888988_block_0>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08888988_block_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08888988_block_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08888988_global, 0x4) {
    GT_STRUCT_BEGIN(Object_08888988_global, 0x4)
    GT_MEMBER(Ptr<Object_08888988_global_0>, method_table, 0x0);
};

GT_STRUCT(Object_08888988_global_0, 0x20) {
    GT_STRUCT_BEGIN(Object_08888988_global_0, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08888988_item, 0x4) {
    GT_STRUCT_BEGIN(Object_08888988_item, 0x4)
    GT_MEMBER(Ptr<Object_08888988_item_0>, method_table, 0x0);
};

GT_STRUCT(Object_08888988_item_0, 0x14) {
    GT_STRUCT_BEGIN(Object_08888988_item_0, 0x14)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08888988_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08888988_object, 0x4)
    GT_MEMBER(Ptr<Object_08888988_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08888988_object_0, 0x14) {
    GT_STRUCT_BEGIN(Object_08888988_object_0, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08888988_pair_block, 0x8) {
    GT_STRUCT_BEGIN(Object_08888988_pair_block, 0x8)
    GT_MEMBER(u32, reference_count, 0x4);
};

GT_STRUCT(Object_08888D58_entry, 0x14) {
    GT_STRUCT_BEGIN(Object_08888D58_entry, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08888D58_entry_v2, 0x14) {
    GT_STRUCT_BEGIN(Object_08888D58_entry_v2, 0x14)
    GT_MEMBER(s8, f11, 0x11);
};

GT_STRUCT(Object_08888D58_result_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08888D58_result_object, 0x4)
    GT_MEMBER(Ptr<Object_08888D58_table>, method_table, 0x0);
};

GT_STRUCT(Object_08888D58_table, 0x1c) {
    GT_STRUCT_BEGIN(Object_08888D58_table, 0x1c)
    GT_MEMBER(u32, target, 0x18);
};

GT_STRUCT(Object_08889244_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08889244_1, 0x14)
    GT_MEMBER(Ptr<Object_08889244_vector>, vector, 0x0);
    GT_MEMBER(Ptr<Object_08B1BE48>, source_count, 0x10);
};

GT_STRUCT(Object_08889244_vector, 0x8) {
    GT_STRUCT_BEGIN(Object_08889244_vector, 0x8)
    GT_MEMBER(u32, begin, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_08889628_item, 0x8) {
    GT_STRUCT_BEGIN(Object_08889628_item, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, block, 0x4);
};

GT_STRUCT(Object_088898DC_begin, 0x8) {
    GT_STRUCT_BEGIN(Object_088898DC_begin, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088898DC_list, 0x14) {
    GT_STRUCT_BEGIN(Object_088898DC_list, 0x14)
    GT_MEMBER(Ptr<Object_088898DC_begin>, begin, 0x0);
    GT_MEMBER(Object_088881C8_record, end_record, 0x4);
};

GT_STRUCT(Object_08889B7C, 0x4) {
    GT_STRUCT_BEGIN(Object_08889B7C, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08889B84, 0x4) {
    GT_STRUCT_BEGIN(Object_08889B84, 0x4)
    GT_MEMBER(Ptr<Object_08889B84_result>, f0, 0x0);
};

GT_STRUCT(Object_08889B84_result, 0x114) {
    GT_STRUCT_BEGIN(Object_08889B84_result, 0x114)
    GT_MEMBER(u32, f110, 0x110);
};

GT_STRUCT(Object_08889B90, 0x4) {
    GT_STRUCT_BEGIN(Object_08889B90, 0x4)
    GT_MEMBER(Ptr<Object_08889B90_result>, f0, 0x0);
};

GT_STRUCT(Object_08889B90_result, 0x118) {
    GT_STRUCT_BEGIN(Object_08889B90_result, 0x118)
    GT_MEMBER(u32, f114, 0x114);
};

GT_STRUCT(Object_08889B9C, 0x4) {
    GT_STRUCT_BEGIN(Object_08889B9C, 0x4)
    GT_MEMBER(Ptr<Object_08889B9C_result>, f0, 0x0);
};

GT_STRUCT(Object_08889B9C_result, 0x11c) {
    GT_STRUCT_BEGIN(Object_08889B9C_result, 0x11c)
    GT_MEMBER(u32, f118, 0x118);
};

GT_STRUCT(Object_08889BA8, 0x4) {
    GT_STRUCT_BEGIN(Object_08889BA8, 0x4)
    GT_MEMBER(Ptr<Object_08889BA8_result>, f0, 0x0);
};

GT_STRUCT(Object_08889BA8_result, 0x120) {
    GT_STRUCT_BEGIN(Object_08889BA8_result, 0x120)
    GT_MEMBER(u32, f11C, 0x11c);
};

GT_STRUCT(Object_08889BC0, 0x4) {
    GT_STRUCT_BEGIN(Object_08889BC0, 0x4)
    GT_MEMBER(Ptr<Object_08889BC0_0>, f0, 0x0);
};

GT_STRUCT(Object_08889BC0_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08889BC0_0, 0x10)
    GT_MEMBER(Object_08889BB4, f8, 0x8);
};

GT_STRUCT(Object_08889BCC, 0x4) {
    GT_STRUCT_BEGIN(Object_08889BCC, 0x4)
    GT_MEMBER(Ptr<Object_08889BCC_object>, f0, 0x0);
};

GT_STRUCT(Object_08889BCC_begin, 0xac) {
    GT_STRUCT_BEGIN(Object_08889BCC_begin, 0xac)
    GT_MEMBER(Ptr<Object_08889BCC_begin>, self_pointer, 0xa8);
};

GT_STRUCT(Object_08889BCC_slot, 0x50) {
    GT_STRUCT_BEGIN(Object_08889BCC_slot, 0x50)
    GT_MEMBER(Ptr<Object_08889BCC_begin>, begin, 0x40);
    GT_MEMBER(u32, end, 0x44);
};

GT_STRUCT(Object_08889BCC_object, 0x11c) {
    GT_STRUCT_BEGIN(Object_08889BCC_object, 0x11c)
    GT_MEMBER(Ptr<Object_08889BCC_slot>, slot, 0x4);
    GT_MEMBER(Object_08889BCC_slot[3], slots, 0x10);
    GT_MEMBER(Object_08B1BF1C, selection, 0x100);
    GT_MEMBER(u32, f10C, 0x10c);
    GT_MEMBER(Ptr<Object_088881C8>, part, 0x110);
    GT_MEMBER(Ptr<Object_088881C8>, f114, 0x114);
    GT_MEMBER(Ptr<Object_088F9528>, last, 0x118);
};

GT_STRUCT(Object_08889CF0_object, 0x8) {
    GT_STRUCT_BEGIN(Object_08889CF0_object, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08889D40, 0x4) {
    GT_STRUCT_BEGIN(Object_08889D40, 0x4)
    GT_MEMBER(Ptr<Object_08889D40_0>, f0, 0x0);
};

GT_STRUCT(Object_08889D40_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08889D40_0, 0xc)
    GT_MEMBER(Object_08889CF0, f8, 0x8);
};

GT_STRUCT(Object_08889D4C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08889D4C_1, 0x8)
    GT_MEMBER(Object_08BBB988_entry[1], f0, 0x0);
    GT_MEMBER(Ptr<Object_08889D4C_1>, next, 0x4);
};

GT_STRUCT(Object_08889D84, 0x4) {
    GT_STRUCT_BEGIN(Object_08889D84, 0x4)
    GT_MEMBER(Ptr<Object_08889D84_0>, f0, 0x0);
};

GT_STRUCT(Object_08889D84_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08889D84_0, 0x10)
    GT_MEMBER(Object_08889BB4, f8, 0x8);
};

GT_STRUCT(Object_08889D90_1, 0x28) {
    GT_STRUCT_BEGIN(Object_08889D90_1, 0x28)
    GT_MEMBER(Ptr<Object_08B1BE48>, f10, 0x10);
    GT_MEMBER(u8, f25, 0x25);
};

GT_STRUCT(Object_08889F58, 0x4) {
    GT_STRUCT_BEGIN(Object_08889F58, 0x4)
    GT_MEMBER(Ptr<Object_08889F58_0>, f0, 0x0);
};

GT_STRUCT(Object_08889F58_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08889F58_0, 0x10)
    GT_MEMBER(Object_08889BB4, f8, 0x8);
};

GT_STRUCT(Object_0888A048, 0x4) {
    GT_STRUCT_BEGIN(Object_0888A048, 0x4)
    GT_MEMBER(Ptr<Object_08867D0C_1>, inner, 0x0);
};

GT_STRUCT(Object_0888A0E8, 0x4) {
    GT_STRUCT_BEGIN(Object_0888A0E8, 0x4)
    GT_MEMBER(Ptr<Object_0888A0E8_0>, f0, 0x0);
};

GT_STRUCT(Object_0888A0E8_0, 0x10) {
    GT_STRUCT_BEGIN(Object_0888A0E8_0, 0x10)
    GT_MEMBER(Object_08889BB4, f8, 0x8);
};

GT_STRUCT(Object_0888A0F4_origin, 0x8) {
    GT_STRUCT_BEGIN(Object_0888A0F4_origin, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0888A0F4_position, 0x14) {
    GT_STRUCT_BEGIN(Object_0888A0F4_position, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_0888A0F4_result>, f10, 0x10);
};

GT_STRUCT(Object_0888A0F4_result, 0x4) {
    GT_STRUCT_BEGIN(Object_0888A0F4_result, 0x4)
    GT_MEMBER(Ptr<Object_0888A0F4_table>, table, 0x0);
};

GT_STRUCT(Object_0888A0F4_table, 0xc) {
    GT_STRUCT_BEGIN(Object_0888A0F4_table, 0xc)
    GT_MEMBER(u32, callback, 0x8);
};

GT_STRUCT(Object_0888A23C, 0x4) {
    GT_STRUCT_BEGIN(Object_0888A23C, 0x4)
    GT_MEMBER(Ptr<Object_08867D0C_1>, node, 0x0);
};

GT_STRUCT(Object_0888A29C, 0x4) {
    GT_STRUCT_BEGIN(Object_0888A29C, 0x4)
    GT_MEMBER(Ptr<Object_0888A29C_0>, f0, 0x0);
};

GT_STRUCT(Object_0888A29C_0, 0x10) {
    GT_STRUCT_BEGIN(Object_0888A29C_0, 0x10)
    GT_MEMBER(Object_08889BB4, f8, 0x8);
};

GT_STRUCT(Object_0888A2A8, 0x4c) {
    GT_STRUCT_BEGIN(Object_0888A2A8, 0x4c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u8, f24, 0x24);
    GT_MEMBER(u8, f25, 0x25);
    GT_MEMBER(u8, f26, 0x26);
    GT_MEMBER(u8, f27, 0x27);
    GT_MEMBER(u16, f28, 0x28);
    GT_MEMBER(u16, f2A, 0x2a);
    GT_MEMBER(u16, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u8, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(Object_08BAAD9C, records, 0x40);
};

GT_STRUCT(Object_0888A490, 0x4) {
    GT_STRUCT_BEGIN(Object_0888A490, 0x4)
    GT_MEMBER(Ptr<Object_0888A490_base>, base, 0x0);
};

GT_STRUCT(Object_0888A490_base, 0x108) {
    GT_STRUCT_BEGIN(Object_0888A490_base, 0x108)
    GT_MEMBER(Object_08889BB4, f8, 0x8);
    GT_MEMBER(Object_08B1BE50, index, 0x100);
};

GT_STRUCT(Object_0888A554, 0x8) {
    GT_STRUCT_BEGIN(Object_0888A554, 0x8)
    GT_MEMBER(Ptr<Object_0888A554_object>, f0, 0x0);
    GT_MEMBER(Ptr<u32>, slot, 0x4);
};

GT_STRUCT(Object_0888A554_object, 0x20) {
    GT_STRUCT_BEGIN(Object_0888A554_object, 0x20)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_0888A6AC, 0x8) {
    GT_STRUCT_BEGIN(Object_0888A6AC, 0x8)
    GT_MEMBER(Ptr<Object_088CE240>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0888A95C, 0x68) {
    GT_STRUCT_BEGIN(Object_0888A95C, 0x68)
    GT_MEMBER(u8, f11, 0x11);
    GT_MEMBER(u16, half, 0x14);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32[16], f28, 0x28);
};

GT_STRUCT(Object_0888A9B8_1018, 0xa8) {
    GT_STRUCT_BEGIN(Object_0888A9B8_1018, 0xa8)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_0888A9B8_12B8, 0xa8) {
    GT_STRUCT_BEGIN(Object_0888A9B8_12B8, 0xa8)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_0888B1F8, 0x38) {
    GT_STRUCT_BEGIN(Object_0888B1F8, 0x38)
    GT_MEMBER(Ptr<Object_0888D088_table>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08865F04_2>, entry_list, 0x4);
    GT_MEMBER(Ptr<Object_0888E77C_2>, race_manager, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Ptr<Object_0888E77C_4>, f10, 0x10);
    GT_MEMBER(Ptr<Object_08865F04_2>, f14, 0x14);
    GT_MEMBER(Ptr<Object_08865F04_4>, callback_target, 0x18);
    GT_MEMBER(u32, state, 0x1c);
    GT_MEMBER(u32, notify_callback, 0x20);
    GT_MEMBER(u32, close_callback, 0x24);
    GT_MEMBER(u32, message_handler, 0x28);
    GT_MEMBER(u32, hook_callback, 0x2c);
    GT_MEMBER(u32, callback_context, 0x30);
    GT_MEMBER(Ptr<Object_08861538_1>, record_table, 0x34);
};

GT_STRUCT(Object_0888B208, 0x4) {
    GT_STRUCT_BEGIN(Object_0888B208, 0x4)
    GT_MEMBER(Ptr<Object_088DB0AC_table>, method_table, 0x0);
};

GT_STRUCT(Object_0888B24C_3, 0x8) {
    GT_STRUCT_BEGIN(Object_0888B24C_3, 0x8)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
};

GT_STRUCT(Object_0888B2D4_3, 0x0) {
    GT_STRUCT_BEGIN(Object_0888B2D4_3, 0x0)
};

GT_STRUCT(Object_0888B3E0_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_0888B3E0_entry, 0x4)
    GT_MEMBER(Ptr<Object_0888B3E0_entry_0>, f0, 0x0);
};

GT_STRUCT(Object_0888B3E0_entry_0, 0x20) {
    GT_STRUCT_BEGIN(Object_0888B3E0_entry_0, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_0888B6C8_2, 0x8) {
    GT_STRUCT_BEGIN(Object_0888B6C8_2, 0x8)
    GT_MEMBER(s8, f1, 0x1);
    GT_MEMBER(s8, f2, 0x2);
    GT_MEMBER(s8, f3, 0x3);
    GT_MEMBER(s16, f4, 0x4);
    GT_MEMBER(s16, f6, 0x6);
};

GT_STRUCT(Object_0888B748_entry, 0x9) {
    GT_STRUCT_BEGIN(Object_0888B748_entry, 0x9)
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_0888B748_found, 0x4) {
    GT_STRUCT_BEGIN(Object_0888B748_found, 0x4)
    GT_MEMBER(Ptr<Object_0888B748_found_0>, f0, 0x0);
};

GT_STRUCT(Object_0888B748_found_0, 0x20) {
    GT_STRUCT_BEGIN(Object_0888B748_found_0, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_0888B748_given, 0x58) {
    GT_STRUCT_BEGIN(Object_0888B748_given, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_0888BAF0_item, 0x18) {
    GT_STRUCT_BEGIN(Object_0888BAF0_item, 0x18)
    GT_MEMBER(s32, f14, 0x14);
};

GT_STRUCT(Object_0888BD14_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0888BD14_1, 0x4)
    GT_MEMBER(Ptr<Object_088D5938_kept_v1>, f0, 0x0);
};

GT_STRUCT(Object_0888BF70_4, 0x24) {
    GT_STRUCT_BEGIN(Object_0888BF70_4, 0x24)
    GT_MEMBER(Object_08896FB8, name, 0x20);
};

GT_STRUCT(Object_0888C0E4_flags, 0x4) {
    GT_STRUCT_BEGIN(Object_0888C0E4_flags, 0x4)
    GT_MEMBER(u32, flag_bits, 0x0);
};

GT_STRUCT(Object_0888C2B8_entry, 0x10) {
    GT_STRUCT_BEGIN(Object_0888C2B8_entry, 0x10)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, z, 0x8);
    GT_MEMBER(s8, gadget_id, 0xc);
};

GT_STRUCT(Object_0888C534_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_0888C534_slot, 0x4)
    GT_MEMBER(Ptr<Object_0888C534_slot_0>, f0, 0x0);
};

GT_STRUCT(Object_0888C534_slot_0, 0x24) {
    GT_STRUCT_BEGIN(Object_0888C534_slot_0, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_0888C750_first_entry, 0x78) {
    GT_STRUCT_BEGIN(Object_0888C750_first_entry, 0x78)
    GT_MEMBER(u32, bound, 0x74);
};

GT_STRUCT(Object_0888C750_limits, 0x10) {
    GT_STRUCT_BEGIN(Object_0888C750_limits, 0x10)
    GT_MEMBER(u32, kind, 0x0);
    GT_MEMBER(u32, limit_23, 0x4);
    GT_MEMBER(u32, limit_24, 0x8);
    GT_MEMBER(u32, limit_25, 0xc);
};

GT_STRUCT(Object_0888CBAC_result, 0x18) {
    GT_STRUCT_BEGIN(Object_0888CBAC_result, 0x18)
    GT_MEMBER(s32, f14, 0x14);
};

GT_STRUCT(Object_0888CFCC_4, 0x24) {
    GT_STRUCT_BEGIN(Object_0888CFCC_4, 0x24)
    GT_MEMBER(Object_08896FB8, text, 0x20);
};

GT_STRUCT(Object_0888D088_entry, 0x10) {
    GT_STRUCT_BEGIN(Object_0888D088_entry, 0x10)
    GT_MEMBER(u32, kind, 0x0);
    GT_MEMBER(u32, first_fallback_bound, 0x4);
    GT_MEMBER(u32, second_fallback_bound, 0x8);
    GT_MEMBER(u32, bound, 0xc);
};

GT_STRUCT(Object_0888D088_given, 0x0) {
    GT_STRUCT_BEGIN(Object_0888D088_given, 0x0)
};

GT_STRUCT(Object_0888D088_table, 0x74) {
    GT_STRUCT_BEGIN(Object_0888D088_table, 0x74)
    GT_MEMBER(u32, f6C, 0x6c);
    GT_MEMBER(u32, f70, 0x70);
};

GT_STRUCT(Object_0888D20C_message, 0x8) {
    GT_STRUCT_BEGIN(Object_0888D20C_message, 0x8)
    GT_MEMBER(u32, message_type, 0x0);
    GT_MEMBER(u32, slot_index, 0x4);
};

GT_STRUCT(Object_0888D20C_race, 0x78) {
    GT_STRUCT_BEGIN(Object_0888D20C_race, 0x78)
    GT_MEMBER(u32, bound, 0x74);
};

GT_STRUCT(Object_0888D2E8_entry, 0x74) {
    GT_STRUCT_BEGIN(Object_0888D2E8_entry, 0x74)
    GT_MEMBER(u32, bound, 0x70);
};

GT_STRUCT(Object_0888D3D0_record, 0x4) {
    GT_STRUCT_BEGIN(Object_0888D3D0_record, 0x4)
    GT_MEMBER(u32, kind, 0x0);
};

GT_STRUCT(Object_0888D82C_object, 0x199) {
    GT_STRUCT_BEGIN(Object_0888D82C_object, 0x199)
    GT_MEMBER(u8, f198, 0x198);
};

GT_STRUCT(Object_0888D82C_object_v2, 0x199) {
    GT_STRUCT_BEGIN(Object_0888D82C_object_v2, 0x199)
    GT_MEMBER(u8, f198, 0x198);
};

GT_STRUCT(Object_0888D8B4_entry, 0x27) {
    GT_STRUCT_BEGIN(Object_0888D8B4_entry, 0x27)
    GT_MEMBER(u8, busy, 0x26);
};

GT_STRUCT(Object_0888D9A8_2, 0x74) {
    GT_STRUCT_BEGIN(Object_0888D9A8_2, 0x74)
    GT_MEMBER(u16, index, 0x0);
    GT_MEMBER(u16, position, 0x2);
    GT_MEMBER(u8, request_count, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u32, pair_low, 0x8);
    GT_MEMBER(u32[16], time_gaps, 0x10);
    GT_MEMBER(u16[16], scaled_time_gaps, 0x50);
    GT_MEMBER(u32, request_word, 0x70);
};

GT_STRUCT(Object_0888D9A8_buffer, 0xb8) {
    GT_STRUCT_BEGIN(Object_0888D9A8_buffer, 0xb8)
    GT_MEMBER(Object_0888A878, record, 0x0);
    GT_MEMBER(u32, fB0, 0xb0);
    GT_MEMBER(u32, fB4, 0xb4);
};

GT_STRUCT(Object_0888D9A8_old_count, 0x0) {
    GT_STRUCT_BEGIN(Object_0888D9A8_old_count, 0x0)
};

GT_STRUCT(Object_0888DD84_current_scene_v2, 0x304) {
    GT_STRUCT_BEGIN(Object_0888DD84_current_scene_v2, 0x304)
    GT_MEMBER(u32, f22C, 0x22c);
    GT_MEMBER(u32, f300, 0x300);
};

GT_STRUCT(Object_0888DD84_first_v2, 0x78) {
    GT_STRUCT_BEGIN(Object_0888DD84_first_v2, 0x78)
    GT_MEMBER(u32, f74, 0x74);
};

GT_STRUCT(Object_0888DD84_second, 0x18) {
    GT_STRUCT_BEGIN(Object_0888DD84_second, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_0888DD84_third, 0x19a) {
    GT_STRUCT_BEGIN(Object_0888DD84_third, 0x19a)
    GT_MEMBER(u8, f199, 0x199);
};

GT_STRUCT(Object_0888E62C_flags, 0x4) {
    GT_STRUCT_BEGIN(Object_0888E62C_flags, 0x4)
    GT_MEMBER(u32, flag_bits, 0x0);
};

GT_STRUCT(Object_0888E62C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0888E62C_object, 0x4)
    GT_MEMBER(Ptr<Object_0888E62C_object_0>, f0, 0x0);
};

GT_STRUCT(Object_0888E62C_object_0, 0x14) {
    GT_STRUCT_BEGIN(Object_0888E62C_object_0, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_0888E77C_2_0, 0x38) {
    GT_STRUCT_BEGIN(Object_0888E77C_2_0, 0x38)
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_0888E77C_4_0, 0x8) {
    GT_STRUCT_BEGIN(Object_0888E77C_4_0, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0888E81C_entry, 0x28) {
    GT_STRUCT_BEGIN(Object_0888E81C_entry, 0x28)
    GT_MEMBER(u8, f25, 0x25);
    GT_MEMBER(u8, f26, 0x26);
    GT_MEMBER(u8, f27, 0x27);
};

GT_STRUCT(Object_0888E81C_other_position, 0x10) {
    GT_STRUCT_BEGIN(Object_0888E81C_other_position, 0x10)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0888E81C_other, 0x1cc) {
    GT_STRUCT_BEGIN(Object_0888E81C_other, 0x1cc)
    GT_MEMBER(Object_0888E81C_other_position, position, 0x1bc);
};

GT_STRUCT(Object_0888E81C_record, 0x4) {
    GT_STRUCT_BEGIN(Object_0888E81C_record, 0x4)
    GT_MEMBER(u32, flags, 0x0);
};

GT_STRUCT(Object_0888EA68_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_0888EA68_slot, 0x4)
    GT_MEMBER(Ptr<Object_0881AFA0_1>, f0, 0x0);
};

GT_STRUCT(Object_0888EA68, 0x1d8) {
    GT_STRUCT_BEGIN(Object_0888EA68, 0x1d8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, encoded_count, 0xf0);
    GT_MEMBER(u32, base, 0xf4);
    GT_MEMBER(u32, count, 0x180);
    GT_MEMBER(Ptr<Object_0888EA68_block>, loaded_block, 0x184);
    GT_MEMBER(Object_08861CB0_1, front_part, 0x188);
    GT_MEMBER(Object_08890448_1, block, 0x190);
    GT_MEMBER(Object_08890418_1, array, 0x198);
    GT_MEMBER(Object_0888EA68_slot[4], slots, 0x1a0);
    GT_MEMBER(u32, f1D0, 0x1d0);
    GT_MEMBER(u8, is_active, 0x1d4);
};

GT_STRUCT(Object_0888EA68_block, 0x20) {
    GT_STRUCT_BEGIN(Object_0888EA68_block, 0x20)
    GT_MEMBER(u32[8], f0, 0x0);
};

GT_STRUCT(Object_0888EA68_slot_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_0888EA68_slot_v2, 0x4)
    GT_MEMBER(Ptr<Object_08866510_4>, f0, 0x0);
};

GT_STRUCT(Object_0888FC14, 0xc) {
    GT_STRUCT_BEGIN(Object_0888FC14, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0888EB6C, 0x14) {
    GT_STRUCT_BEGIN(Object_0888EB6C, 0x14)
    GT_MEMBER(Object_0888FC14, f8, 0x8);
};

GT_STRUCT(Object_0888EB80, 0x4) {
    GT_STRUCT_BEGIN(Object_0888EB80, 0x4)
    GT_MEMBER(Ptr<Object_0888EA68>, loaded_objects, 0x0);
};

GT_STRUCT(Object_0888EB88, 0x4) {
    GT_STRUCT_BEGIN(Object_0888EB88, 0x4)
    GT_MEMBER(Ptr<Object_0888EB6C>, f0, 0x0);
};

GT_STRUCT(Object_0888EB90, 0x4) {
    GT_STRUCT_BEGIN(Object_0888EB90, 0x4)
    GT_MEMBER(Ptr<Object_0888EB90_0>, f0, 0x0);
};

GT_STRUCT(Object_0888EB90_0, 0x4) {
    GT_STRUCT_BEGIN(Object_0888EB90_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0888EB9C, 0x4) {
    GT_STRUCT_BEGIN(Object_0888EB9C, 0x4)
    GT_MEMBER(Ptr<Object_0888EB9C_0>, f0, 0x0);
};

GT_STRUCT(Object_0888EB9C_0, 0x0) {
    GT_STRUCT_BEGIN(Object_0888EB9C_0, 0x0)
};

GT_STRUCT(Object_0888EBA8, 0x4) {
    GT_STRUCT_BEGIN(Object_0888EBA8, 0x4)
    GT_MEMBER(Ptr<Object_0888EBA8_inner>, inner, 0x0);
};

GT_STRUCT(Object_0888EBA8_inner, 0x188) {
    GT_STRUCT_BEGIN(Object_0888EBA8_inner, 0x188)
    GT_MEMBER(Ptr<Object_0888EBA8_result>, results, 0x184);
};

GT_STRUCT(Object_0888EBA8_result, 0x20) {
    GT_STRUCT_BEGIN(Object_0888EBA8_result, 0x20)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_0888EBBC, 0x4) {
    GT_STRUCT_BEGIN(Object_0888EBBC, 0x4)
    GT_MEMBER(Ptr<Object_0888EBBC_0>, f0, 0x0);
};

GT_STRUCT(Object_0888EBBC_0, 0x0) {
    GT_STRUCT_BEGIN(Object_0888EBBC_0, 0x0)
};

GT_STRUCT(Object_0888EBC8, 0x4) {
    GT_STRUCT_BEGIN(Object_0888EBC8, 0x4)
    GT_MEMBER(Ptr<Object_0888EBC8_0>, f0, 0x0);
};

GT_STRUCT(Object_0888EBC8_0, 0x0) {
    GT_STRUCT_BEGIN(Object_0888EBC8_0, 0x0)
};

GT_STRUCT(Object_0888EBD4, 0x4) {
    GT_STRUCT_BEGIN(Object_0888EBD4, 0x4)
    GT_MEMBER(Ptr<Object_0888EBD4_0>, f0, 0x0);
};

GT_STRUCT(Object_0888EBD4_0, 0x0) {
    GT_STRUCT_BEGIN(Object_0888EBD4_0, 0x0)
};

GT_STRUCT(Object_0888EBE0_answer, 0x1d4) {
    GT_STRUCT_BEGIN(Object_0888EBE0_answer, 0x1d4)
    GT_MEMBER(u32[4], f1A0, 0x1a0);
    GT_MEMBER(u32[8], table_entries, 0x1b0);
    GT_MEMBER(u32, f1D0, 0x1d0);
};

GT_STRUCT(Object_0888EC10, 0x8) {
    GT_STRUCT_BEGIN(Object_0888EC10, 0x8)
    GT_MEMBER(Ptr<Object_0888EC10_object>, f0, 0x0);
    GT_MEMBER(u32, singleton, 0x4);
};

GT_STRUCT(Object_0888EC10_object, 0x1d8) {
    GT_STRUCT_BEGIN(Object_0888EC10_object, 0x1d8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u32, f180, 0x180);
    GT_MEMBER(u32, f184, 0x184);
    GT_MEMBER(Object_08861CB0_1, f188, 0x188);
    GT_MEMBER(Object_08890448_1, f190, 0x190);
    GT_MEMBER(Object_08890418_1, f198, 0x198);
    GT_MEMBER(u32[4], f1A0, 0x1a0);
    GT_MEMBER(u32, f1D0, 0x1d0);
    GT_MEMBER(u8, f1D4, 0x1d4);
};

GT_STRUCT(Object_0888ED2C, 0x8) {
    GT_STRUCT_BEGIN(Object_0888ED2C, 0x8)
    GT_MEMBER(Ptr<Object_0888ED2C_object>, f0, 0x0);
    GT_MEMBER(Ptr<u32>, shared, 0x4);
};

GT_STRUCT(Object_0888ED2C_object, 0x1d8) {
    GT_STRUCT_BEGIN(Object_0888ED2C_object, 0x1d8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u32, f180, 0x180);
    GT_MEMBER(u32, f184, 0x184);
    GT_MEMBER(Object_08861CB0_1, f188, 0x188);
    GT_MEMBER(Object_08890448_1, f190, 0x190);
    GT_MEMBER(Object_08890418_1, f198, 0x198);
    GT_MEMBER(u32[4], f1A0, 0x1a0);
    GT_MEMBER(u32, f1D0, 0x1d0);
    GT_MEMBER(u8, f1D4, 0x1d4);
};

GT_STRUCT(Object_0888F374, 0x4) {
    GT_STRUCT_BEGIN(Object_0888F374, 0x4)
    GT_MEMBER(Ptr<Object_0888EA68>, f0, 0x0);
};

GT_STRUCT(Object_0888F3C0, 0x8) {
    GT_STRUCT_BEGIN(Object_0888F3C0, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0888F530, 0x8) {
    GT_STRUCT_BEGIN(Object_0888F530, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0888F53C_1, 0xf8) {
    GT_STRUCT_BEGIN(Object_0888F53C_1, 0xf8)
    GT_MEMBER(u32, base_address, 0x4);
    GT_MEMBER(u32, size, 0xc);
    GT_MEMBER(u32, record_count, 0xd8);
    GT_MEMBER(u32, records, 0xdc);
    GT_MEMBER(Object_08890788_table_compact, word_table, 0xe8);
    GT_MEMBER(Object_08890788_table_compact, halfword_table, 0xf0);
};

GT_STRUCT(Object_0888F550, 0x4) {
    GT_STRUCT_BEGIN(Object_0888F550, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0888F558_at_, 0x10) {
    GT_STRUCT_BEGIN(Object_0888F558_at_, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0888F558_at__v2, 0x10) {
    GT_STRUCT_BEGIN(Object_0888F558_at__v2, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0888F558_car, 0x0) {
    GT_STRUCT_BEGIN(Object_0888F558_car, 0x0)
};

GT_STRUCT(Object_0888F558_entry, 0x10) {
    GT_STRUCT_BEGIN(Object_0888F558_entry, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0888F558_found, 0xc) {
    GT_STRUCT_BEGIN(Object_0888F558_found, 0xc)
    GT_MEMBER(Object_088A6F74, f8, 0x8);
};

GT_STRUCT(Object_0888F558_header_size, 0x0) {
    GT_STRUCT_BEGIN(Object_0888F558_header_size, 0x0)
};

GT_STRUCT(Object_0888F558_object, 0x8) {
    GT_STRUCT_BEGIN(Object_0888F558_object, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0888F558_object_v2, 0x8) {
    GT_STRUCT_BEGIN(Object_0888F558_object_v2, 0x8)
    GT_MEMBER(Object_088D53FC, f4, 0x4);
};

GT_STRUCT(Object_0888F558_object_v3, 0x8) {
    GT_STRUCT_BEGIN(Object_0888F558_object_v3, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0888F558_out, 0x104) {
    GT_STRUCT_BEGIN(Object_0888F558_out, 0x104)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u8, f20, 0x20);
    GT_MEMBER(u32, f60, 0x60);
    GT_MEMBER(u32, f64, 0x64);
    GT_MEMBER(u32, f68, 0x68);
    GT_MEMBER(u32, f6C, 0x6c);
    GT_MEMBER(u16[4], f70, 0x70);
    GT_MEMBER(u32[4], f78, 0x78);
    GT_MEMBER(u32[4], f88, 0x88);
    GT_MEMBER(u32, f98, 0x98);
    GT_MEMBER(u32, f9C, 0x9c);
    GT_MEMBER(u32, fA0, 0xa0);
    GT_MEMBER(u32, fA4, 0xa4);
    GT_MEMBER(u32, fA8, 0xa8);
    GT_MEMBER(u32, fAC, 0xac);
    GT_MEMBER(u32, fB0, 0xb0);
    GT_MEMBER(u32, fB4, 0xb4);
    GT_MEMBER(u32, fB8, 0xb8);
    GT_MEMBER(u32, fBC, 0xbc);
    GT_MEMBER(u32, fC0, 0xc0);
    GT_MEMBER(u32, fC4, 0xc4);
    GT_MEMBER(u32, fC8, 0xc8);
    GT_MEMBER(u32, fCC, 0xcc);
    GT_MEMBER(u32, fD0, 0xd0);
    GT_MEMBER(u32, fD4, 0xd4);
    GT_MEMBER(u32, fD8, 0xd8);
    GT_MEMBER(u32, fDC, 0xdc);
    GT_MEMBER(u32, fE0, 0xe0);
    GT_MEMBER(u32, fE4, 0xe4);
    GT_MEMBER(u32, fE8, 0xe8);
    GT_MEMBER(u32, fEC, 0xec);
    GT_MEMBER(u32, fF0, 0xf0);
    GT_MEMBER(u32, fF4, 0xf4);
    GT_MEMBER(u32, fF8, 0xf8);
    GT_MEMBER(u32, fFC, 0xfc);
    GT_MEMBER(u8, f100, 0x100);
};

GT_STRUCT(Object_0888F558_record, 0x20) {
    GT_STRUCT_BEGIN(Object_0888F558_record, 0x20)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_0888F558_stream, 0x8) {
    GT_STRUCT_BEGIN(Object_0888F558_stream, 0x8)
    GT_MEMBER(Ptr<Object_0888F558_out>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0888F558_table, 0x70) {
    GT_STRUCT_BEGIN(Object_0888F558_table, 0x70)
    GT_MEMBER(u32, f6C, 0x6c);
};

GT_STRUCT(Object_0888FDE4_answer, 0xdc) {
    GT_STRUCT_BEGIN(Object_0888FDE4_answer, 0xdc)
    GT_MEMBER(u32, entry_count, 0xd8);
};

GT_STRUCT(Object_0888FE08, 0x10) {
    GT_STRUCT_BEGIN(Object_0888FE08, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, next, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0888FE40, 0x10) {
    GT_STRUCT_BEGIN(Object_0888FE40, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, next, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0888FE78_owner, 0xe0) {
    GT_STRUCT_BEGIN(Object_0888FE78_owner, 0xe0)
    GT_MEMBER(u32, table, 0xdc);
};

GT_STRUCT(Object_0888FE78_table, 0x20) {
    GT_STRUCT_BEGIN(Object_0888FE78_table, 0x20)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_0888FEB4_base, 0xe0) {
    GT_STRUCT_BEGIN(Object_0888FEB4_base, 0xe0)
    GT_MEMBER(u32, table, 0xdc);
};

GT_STRUCT(Object_0888FEB4_table, 0x20) {
    GT_STRUCT_BEGIN(Object_0888FEB4_table, 0x20)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0888FEF0_answer, 0xe0) {
    GT_STRUCT_BEGIN(Object_0888FEF0_answer, 0xe0)
    GT_MEMBER(u32, entry_count, 0xd8);
    GT_MEMBER(u32, table, 0xdc);
};

GT_STRUCT(Object_0888FEF0_current, 0x20) {
    GT_STRUCT_BEGIN(Object_0888FEF0_current, 0x20)
    GT_MEMBER(u32, entry_id, 0x0);
};

GT_STRUCT(Object_0888FF7C_owner, 0xe0) {
    GT_STRUCT_BEGIN(Object_0888FF7C_owner, 0xe0)
    GT_MEMBER(u32, entry_count, 0xd8);
    GT_MEMBER(u32, table, 0xdc);
};

GT_STRUCT(Object_0888FF7C_table, 0x20) {
    GT_STRUCT_BEGIN(Object_0888FF7C_table, 0x20)
    GT_MEMBER(u32, f0, 0x0);
};

}  // namespace gt::game
