// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08BC0090, 0x38) {
    GT_STRUCT_BEGIN(Object_08BC0090, 0x38)
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, base, 0x28);
    GT_MEMBER(u32, block, 0x2c);
    GT_MEMBER(u32, adjust, 0x34);
};

GT_STRUCT(Object_08BC0190_1, 0xac) {
    GT_STRUCT_BEGIN(Object_08BC0190_1, 0xac)
    GT_MEMBER(u32, fA8, 0xa8);
};

GT_STRUCT(Object_08BC0190_adjusted, 0x4) {
    GT_STRUCT_BEGIN(Object_08BC0190_adjusted, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BC0190_vtable, 0x10) {
    GT_STRUCT_BEGIN(Object_08BC0190_vtable, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BC0808_5, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC0808_5, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, block, 0x4);
};

GT_STRUCT(Object_08BC08E4, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC08E4, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BC08E4_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC08E4_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, shared, 0x4);
};

GT_STRUCT(Object_08BC08E4_object, 0xc) {
    GT_STRUCT_BEGIN(Object_08BC08E4_object, 0xc)
    GT_MEMBER(Ptr<Object_08BC08E4_object_0>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08BC08E4_object_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08BC08E4_object_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BC099C, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC099C, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BC09EC_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC09EC_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BC09EC_destination, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC09EC_destination, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BC09EC_front, 0x10) {
    GT_STRUCT_BEGIN(Object_08BC09EC_front, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08BC08E4, f8, 0x8);
};

GT_STRUCT(Object_08BC09EC_source, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC09EC_source, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BC0DA8, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC0DA8, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BC0DA8_block>, block, 0x4);
};

GT_STRUCT(Object_08BC0DA8_block, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC0DA8_block, 0x8)
    GT_MEMBER(u32, reference_count, 0x4);
};

GT_STRUCT(Object_08BC0DFC, 0x30) {
    GT_STRUCT_BEGIN(Object_08BC0DFC, 0x30)
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(Ptr<Object_08BC0DFC_current>, current, 0x2c);
};

GT_STRUCT(Object_08BC0DFC_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC0DFC_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BC0DFC_current>, f4, 0x4);
};

GT_STRUCT(Object_08BC0DFC_current, 0x4) {
    GT_STRUCT_BEGIN(Object_08BC0DFC_current, 0x4)
    GT_MEMBER(Ptr<Object_08BC0DFC_current_0>, method_table, 0x0);
};

GT_STRUCT(Object_08BC0DFC_current_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08BC0DFC_current_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BC0F50, 0x38) {
    GT_STRUCT_BEGIN(Object_08BC0F50, 0x38)
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, base, 0x28);
    GT_MEMBER(u32, block, 0x2c);
    GT_MEMBER(u32, adjust, 0x34);
};

GT_STRUCT(Object_08BC1048_block, 0x4) {
    GT_STRUCT_BEGIN(Object_08BC1048_block, 0x4)
    GT_MEMBER(Ptr<Object_08BC1048_block_0>, method_table, 0x0);
};

GT_STRUCT(Object_08BC1048_block_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08BC1048_block_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BC1170_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BC1170_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BC1170_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08BC1170_2, 0x4)
    GT_MEMBER(u32, source, 0x0);
};

GT_STRUCT(Object_08BC11DC_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC11DC_1, 0x8)
    GT_MEMBER(Ptr<Object_08BC11DC_object>, f0, 0x0);
    GT_MEMBER(u32, reference_count, 0x4);
};

GT_STRUCT(Object_08BC11DC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08BC11DC_object, 0x4)
    GT_MEMBER(Ptr<Object_08BC11DC_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08BC11DC_vtable, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC11DC_vtable, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BC1240_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BC1240_1, 0x4)
    GT_MEMBER(u32, previous, 0x0);
};

GT_STRUCT(Object_08BC1240_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08BC1240_2, 0x4)
    GT_MEMBER(u32, source, 0x0);
};

GT_STRUCT(Object_08BC12AC, 0xa4) {
    GT_STRUCT_BEGIN(Object_08BC12AC, 0xa4)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, weak_block, 0x24);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f84, 0x84);
    GT_MEMBER(u32, f8C, 0x8c);
    GT_MEMBER(u32, f98, 0x98);
    GT_MEMBER(u32, first_block, 0xa0);
};

GT_STRUCT(Object_08BC17C8, 0xc) {
    GT_STRUCT_BEGIN(Object_08BC17C8, 0xc)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08BBEA18_owner>, f8, 0x8);
};

GT_STRUCT(Object_08BC17C8_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC17C8_entry, 0x8)
    GT_MEMBER(Ptr<Object_08BC17C8_entry>, next, 0x4);
};

GT_STRUCT(Object_08BC1AFC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BC1AFC_1, 0x4)
    GT_MEMBER(Ptr<Object_08838DA8_1>, key, 0x0);
};

GT_STRUCT(Object_08BC1AFC_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC1AFC_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, adjustment, 0x4);
};

GT_STRUCT(Object_08BC1AFC_table, 0x4) {
    GT_STRUCT_BEGIN(Object_08BC1AFC_table, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BC1AFC_target_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08BC1AFC_target_object, 0x4)
    GT_MEMBER(Ptr<Object_08BC1AFC_table>, table, 0x0);
};

GT_STRUCT(Object_08BC1CB4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BC1CB4_1, 0x4)
    GT_MEMBER(Ptr<Object_08838DA8_1>, f0, 0x0);
};

GT_STRUCT(Object_08BC1DFC, 0xc) {
    GT_STRUCT_BEGIN(Object_08BC1DFC, 0xc)
    GT_MEMBER(Ptr<Object_08BBD540_table>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08BBCFA0>, f4, 0x4);
    GT_MEMBER(Ptr<Object_08838DA8_1>, string_data, 0x8);
};

GT_STRUCT(Object_08BC1FE8, 0x18) {
    GT_STRUCT_BEGIN(Object_08BC1FE8, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, handle, 0xc);
    GT_MEMBER(Ptr<Object_08BC1FE8_owner>, owner, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08BC1FE8_owner, 0x15c) {
    GT_STRUCT_BEGIN(Object_08BC1FE8_owner, 0x15c)
    GT_MEMBER(Object_08B2C2E0, handle, 0x8);
    GT_MEMBER(u32, f68, 0x68);
    GT_MEMBER(Object_08ACD404_1, lock, 0x6c);
};

GT_STRUCT(Object_08BC207C, 0x18) {
    GT_STRUCT_BEGIN(Object_08BC207C, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_089059D4>, fC, 0xc);
    GT_MEMBER(Ptr<Object_08BBD3B4>, target_record, 0x10);
    GT_MEMBER(Ptr<Object_08BC789C_shared>, shared_block, 0x14);
};

GT_STRUCT(Object_08BC2214_again, 0x10) {
    GT_STRUCT_BEGIN(Object_08BC2214_again, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BC2214_shared, 0xc) {
    GT_STRUCT_BEGIN(Object_08BC2214_shared, 0xc)
    GT_MEMBER(Ptr<Object_08BC2214_again>, method_table, 0x0);
    GT_MEMBER(u32, use_count, 0x4);
    GT_MEMBER(u32, weak_count, 0x8);
};

GT_STRUCT(Object_08BC23E8_block, 0x4) {
    GT_STRUCT_BEGIN(Object_08BC23E8_block, 0x4)
    GT_MEMBER(Ptr<Object_08BC23E8_block_0>, f0, 0x0);
};

GT_STRUCT(Object_08BC23E8_block_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08BC23E8_block_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BC26B0_block, 0x4) {
    GT_STRUCT_BEGIN(Object_08BC26B0_block, 0x4)
    GT_MEMBER(Ptr<u32>, f0, 0x0);
};

GT_STRUCT(Object_08BC3538_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BC3538_1, 0x4)
    GT_MEMBER(Ptr<Object_08BBD9D4>, previous, 0x0);
};

GT_STRUCT(Object_08BC3538_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC3538_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BC35D4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BC35D4_1, 0x4)
    GT_MEMBER(Ptr<Object_08BBE0DC>, previous, 0x0);
};

GT_STRUCT(Object_08BC35D4_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC35D4_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BC3670_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BC3670_1, 0x4)
    GT_MEMBER(Ptr<Object_08BBDE84>, f0, 0x0);
};

GT_STRUCT(Object_08BC3670_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08BC3670_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BC3670_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC3670_table, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BC3704_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BC3704_1, 0x4)
    GT_MEMBER(Ptr<Object_08BBE014>, previous, 0x0);
};

GT_STRUCT(Object_08BC3798_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BC3798_1, 0x4)
    GT_MEMBER(Ptr<Object_08BBDF4C>, previous, 0x0);
};

GT_STRUCT(Object_08BC382C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BC382C_1, 0x4)
    GT_MEMBER(Ptr<Object_08BBDA9C>, previous, 0x0);
};

GT_STRUCT(Object_08BC382C_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC382C_table, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BC38C0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BC38C0_1, 0x4)
    GT_MEMBER(Ptr<Object_08BBDCF4>, previous, 0x0);
};

GT_STRUCT(Object_08BC38C0_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC38C0_table, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BC3954_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BC3954_1, 0x4)
    GT_MEMBER(Ptr<Object_08BBDB64>, f0, 0x0);
};

GT_STRUCT(Object_08BC3954_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC3954_table, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BC3AC0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BC3AC0_1, 0x4)
    GT_MEMBER(Ptr<Object_08BBE3D0>, f0, 0x0);
};

GT_STRUCT(Object_08BC3AC0_vtable, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC3AC0_vtable, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BC3C40_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BC3C40_1, 0x4)
    GT_MEMBER(Ptr<Object_08BBDC2C>, previous, 0x0);
};

GT_STRUCT(Object_08BC3CE8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BC3CE8_1, 0x4)
    GT_MEMBER(Ptr<Object_08BBE560>, old, 0x0);
};

GT_STRUCT(Object_08BC3CE8_2, 0x10) {
    GT_STRUCT_BEGIN(Object_08BC3CE8_2, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_08BC3CE8_vtable, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC3CE8_vtable, 0x8)
    GT_MEMBER(u32, destroy, 0x4);
};

GT_STRUCT(Object_08BC3D94_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BC3D94_1, 0x4)
    GT_MEMBER(Ptr<Object_08BBDDBC>, old, 0x0);
};

GT_STRUCT(Object_08BC3D94_2, 0x14) {
    GT_STRUCT_BEGIN(Object_08BC3D94_2, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BC3D94_vtable, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC3D94_vtable, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BC3E48_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BC3E48_1, 0x4)
    GT_MEMBER(Ptr<Object_08BBE498>, f0, 0x0);
};

GT_STRUCT(Object_08BC3E48_2_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08BC3E48_2_0, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BC3E48_2, 0x20) {
    GT_STRUCT_BEGIN(Object_08BC3E48_2, 0x20)
    GT_MEMBER(Object_08BC3E48_2_0[2], f0, 0x0);
};

GT_STRUCT(Object_08BC3E48_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC3E48_table, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BC3F18_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BC3F18_1, 0x4)
    GT_MEMBER(Ptr<Object_08BBE628>, old, 0x0);
};

GT_STRUCT(Object_08BC3F18_2, 0x10) {
    GT_STRUCT_BEGIN(Object_08BC3F18_2, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BC3F18_vtable, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC3F18_vtable, 0x8)
    GT_MEMBER(u32, destroy, 0x4);
};

GT_STRUCT(Object_08BC3FE4_result, 0x34) {
    GT_STRUCT_BEGIN(Object_08BC3FE4_result, 0x34)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08BC40E8_object, 0xc) {
    GT_STRUCT_BEGIN(Object_08BC40E8_object, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08BC415C_result, 0x34) {
    GT_STRUCT_BEGIN(Object_08BC415C_result, 0x34)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, text, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, creator, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08BC4260_object, 0xc) {
    GT_STRUCT_BEGIN(Object_08BC4260_object, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08BC43D8_object, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC43D8_object, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BC4550_object, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC4550_object, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BC46C8_object, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC46C8_object, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BC4840_object, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC4840_object, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BC49B8_object, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC49B8_object, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BC4B30_object, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC4B30_object, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BC4CA8_holder, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC4CA8_holder, 0x8)
    GT_MEMBER(u32, table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BC4DDC, 0xc) {
    GT_STRUCT_BEGIN(Object_08BC4DDC, 0xc)
    GT_MEMBER(Ptr<Object_08BC415C_result>, answer, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08BC4E30_holder, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC4E30_holder, 0x8)
    GT_MEMBER(u32, table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BC4FB8_block, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC4FB8_block, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BC5030_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BC5030_1, 0x10)
    GT_MEMBER(u32, offset, 0xc);
};

GT_STRUCT(Object_08BC51CC, 0xc) {
    GT_STRUCT_BEGIN(Object_08BC51CC, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08BC51CC_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BC51CC_1, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BC55DC, 0xc) {
    GT_STRUCT_BEGIN(Object_08BC55DC, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08BC55DC_object, 0x14) {
    GT_STRUCT_BEGIN(Object_08BC55DC_object, 0x14)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BC5698_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BC5698_1, 0x10)
    GT_MEMBER(u32, offset, 0xc);
};

GT_STRUCT(Object_08BC56F4_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BC56F4_1, 0x10)
    GT_MEMBER(u32, offset, 0xc);
};

GT_STRUCT(Object_08BC5734_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BC5734_1, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BC5774_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BC5774_1, 0x10)
    GT_MEMBER(u32, offset, 0xc);
};

GT_STRUCT(Object_08BC57B4_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BC57B4_1, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BC57F4_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BC57F4_1, 0x10)
    GT_MEMBER(u32, offset, 0xc);
};

GT_STRUCT(Object_08BC5834_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BC5834_1, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BC5A5C_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BC5A5C_1, 0x10)
    GT_MEMBER(u32, offset, 0xc);
};

GT_STRUCT(Object_08BC5CE0_block, 0x18) {
    GT_STRUCT_BEGIN(Object_08BC5CE0_block, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08BC5EC8_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BC5EC8_1, 0x10)
    GT_MEMBER(u32, offset, 0xc);
};

GT_STRUCT(Object_08BC6138, 0xc) {
    GT_STRUCT_BEGIN(Object_08BC6138, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08BC6138_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BC6138_1, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BC62EC, 0xc) {
    GT_STRUCT_BEGIN(Object_08BC62EC, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08BC62EC_block, 0x14) {
    GT_STRUCT_BEGIN(Object_08BC62EC_block, 0x14)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BC6550_s0, 0x34) {
    GT_STRUCT_BEGIN(Object_08BC6550_s0, 0x34)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08BC65F4, 0x28) {
    GT_STRUCT_BEGIN(Object_08BC65F4, 0x28)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_088B0AA0, text, 0x4);
};

GT_STRUCT(Object_08BC65F4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BC65F4_1, 0x4)
    GT_MEMBER(Ptr<u8>, cursor, 0x0);
};

GT_STRUCT(Object_08BC65F4_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC65F4_2, 0x8)
    GT_MEMBER(u32, name, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BC65F4_at_, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC65F4_at_, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BC65F4_field, 0x10) {
    GT_STRUCT_BEGIN(Object_08BC65F4_field, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, type, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BC65F4_fields, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC65F4_fields, 0x8)
    GT_MEMBER(Ptr<Object_08BC65F4_field>, begin, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_08BC65F4_record, 0xc) {
    GT_STRUCT_BEGIN(Object_08BC65F4_record, 0xc)
    GT_MEMBER(Object_08BC65F4_fields, f4, 0x4);
};

GT_STRUCT(Object_08BC65F4_record_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08BC65F4_record_v2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BC728C, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC728C, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BC728C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC728C_1, 0x8)
    GT_MEMBER(Ptr<Object_08BC1FE8_owner>, owner, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BC728C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08BC728C_2, 0x4)
    GT_MEMBER(Ptr<Object_08838DA8_1>, name, 0x0);
};

GT_STRUCT(Object_08BC7744, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC7744, 0x8)
    GT_MEMBER(Ptr<Object_08BC1DFC>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BBD540>, block, 0x4);
};

GT_STRUCT(Object_08BC789C_shared, 0xc) {
    GT_STRUCT_BEGIN(Object_08BC789C_shared, 0xc)
    GT_MEMBER(Ptr<Object_08BC789C_shared_0>, f0, 0x0);
    GT_MEMBER(u32, use_count, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08BC789C_shared_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08BC789C_shared_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BC7948, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC7948, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BC7948_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08BC7948_2, 0x4)
    GT_MEMBER(Ptr<Object_08838DA8_1>, name, 0x0);
};

GT_STRUCT(Object_08BC7948_shorter, 0x4) {
    GT_STRUCT_BEGIN(Object_08BC7948_shorter, 0x4)
    GT_MEMBER(u32, length, 0x0);
};

GT_STRUCT(Object_08BCAF38, 0xc) {
    GT_STRUCT_BEGIN(Object_08BCAF38, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08BCB358, 0xc) {
    GT_STRUCT_BEGIN(Object_08BCB358, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08BCBDF4_block, 0x2c) {
    GT_STRUCT_BEGIN(Object_08BCBDF4_block, 0x2c)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08BCCA54_fields, 0xc) {
    GT_STRUCT_BEGIN(Object_08BCCA54_fields, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08BCCA54_object, 0x4b0) {
    GT_STRUCT_BEGIN(Object_08BCCA54_object, 0x4b0)
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(float, f3EC, 0x3ec);
    GT_MEMBER(float, f3F0, 0x3f0);
    GT_MEMBER(float, f3F4, 0x3f4);
    GT_MEMBER(float, f3F8, 0x3f8);
    GT_MEMBER(float, f3FC, 0x3fc);
    GT_MEMBER(float, f400, 0x400);
    GT_MEMBER(float, f404, 0x404);
    GT_MEMBER(float, f408, 0x408);
    GT_MEMBER(float, f40C, 0x40c);
    GT_MEMBER(float, f410, 0x410);
    GT_MEMBER(float, f414, 0x414);
    GT_MEMBER(float, f418, 0x418);
    GT_MEMBER(float, f41C, 0x41c);
    GT_MEMBER(float, f420, 0x420);
    GT_MEMBER(u32, f424, 0x424);
    GT_MEMBER(u32, f428, 0x428);
    GT_MEMBER(u32, f42C, 0x42c);
    GT_MEMBER(float, f430, 0x430);
    GT_MEMBER(float, f434, 0x434);
    GT_MEMBER(float, f49C, 0x49c);
    GT_MEMBER(float, f4A0, 0x4a0);
    GT_MEMBER(u32, f4A4, 0x4a4);
    GT_MEMBER(u8, f4A8, 0x4a8);
    GT_MEMBER(u32, f4AC, 0x4ac);
};

GT_STRUCT(Object_08BCCDE4, 0x54c) {
    GT_STRUCT_BEGIN(Object_08BCCDE4, 0x54c)
    GT_MEMBER(Ptr<Object_08BBD564_answer>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08BCCDE4_owner>, owner, 0x4);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(u32, f6C, 0x6c);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(u32, f74, 0x74);
    GT_MEMBER(u32, f528, 0x528);
    GT_MEMBER(u32, owned_object, 0x52c);
    GT_MEMBER(u32, f53C, 0x53c);
    GT_MEMBER(Object_08961310, ring_nodes, 0x540);
};

GT_STRUCT(Object_08BCCDE4_block, 0x4) {
    GT_STRUCT_BEGIN(Object_08BCCDE4_block, 0x4)
    GT_MEMBER(Ptr<Object_08BCCDE4_table>, table, 0x0);
};

GT_STRUCT(Object_08BCCDE4_owner, 0xf0) {
    GT_STRUCT_BEGIN(Object_08BCCDE4_owner, 0xf0)
    GT_MEMBER(Object_08ACD404_1, lock, 0x0);
};

GT_STRUCT(Object_08BCCDE4_table, 0x4) {
    GT_STRUCT_BEGIN(Object_08BCCDE4_table, 0x4)
    GT_MEMBER(u32, target, 0x0);
};

GT_STRUCT(Object_08BCD6A8, 0x4) {
    GT_STRUCT_BEGIN(Object_08BCD6A8, 0x4)
    GT_MEMBER(Ptr<Object_08BBD51C_table>, method_table, 0x0);
};

GT_STRUCT(Object_08BCDF6C_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BCDF6C_1, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BCDFAC_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BCDFAC_1, 0x10)
    GT_MEMBER(u32, offset, 0xc);
};

GT_STRUCT(Object_08BCDFEC_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BCDFEC_1, 0x10)
    GT_MEMBER(u32, offset, 0xc);
};

GT_STRUCT(Object_08BCE02C_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BCE02C_1, 0x10)
    GT_MEMBER(u32, offset, 0xc);
};

GT_STRUCT(Object_08BCE06C_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BCE06C_1, 0x10)
    GT_MEMBER(u32, offset, 0xc);
};

GT_STRUCT(Object_08BCE0B4_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BCE0B4_1, 0x10)
    GT_MEMBER(u32, offset, 0xc);
};

GT_STRUCT(Object_08BCE0F4_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BCE0F4_1, 0x10)
    GT_MEMBER(u32, offset, 0xc);
};

GT_STRUCT(Object_08BCE134_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BCE134_1, 0x10)
    GT_MEMBER(u32, offset, 0xc);
};

GT_STRUCT(Object_08BCE174_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BCE174_1, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BCE1B4_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BCE1B4_1, 0x10)
    GT_MEMBER(u32, offset, 0xc);
};

GT_STRUCT(Object_08BCE1F4_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BCE1F4_1, 0x10)
    GT_MEMBER(u32, offset, 0xc);
};

GT_STRUCT(Object_08BCE234_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BCE234_1, 0x10)
    GT_MEMBER(u32, offset, 0xc);
};

GT_STRUCT(Object_08BCE274_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BCE274_1, 0x10)
    GT_MEMBER(u32, offset, 0xc);
};

GT_STRUCT(Object_08BCE2B4_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BCE2B4_1, 0x10)
    GT_MEMBER(u32, offset, 0xc);
};

GT_STRUCT(Object_08BCE2F4_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BCE2F4_1, 0x10)
    GT_MEMBER(u32, offset, 0xc);
};

GT_STRUCT(Object_08BCE334_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BCE334_1, 0x10)
    GT_MEMBER(u32, offset, 0xc);
};

GT_STRUCT(Object_08BCE37C, 0xd) {
    GT_STRUCT_BEGIN(Object_08BCE37C, 0xd)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_08BCE37C_field, 0x10) {
    GT_STRUCT_BEGIN(Object_08BCE37C_field, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BCE37C_fields, 0x8) {
    GT_STRUCT_BEGIN(Object_08BCE37C_fields, 0x8)
    GT_MEMBER(Ptr<Object_08BCE37C_field>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BCE37C_record, 0x14) {
    GT_STRUCT_BEGIN(Object_08BCE37C_record, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08BCE37C_fields, f4, 0x4);
};

GT_STRUCT(Object_08BCF5D8, 0x4) {
    GT_STRUCT_BEGIN(Object_08BCF5D8, 0x4)
    GT_MEMBER(Ptr<Object_08BCE37C>, record, 0x0);
};

GT_STRUCT(Object_08BCF61C_node, 0x10) {
    GT_STRUCT_BEGIN(Object_08BCF61C_node, 0x10)
    GT_MEMBER(Ptr<Object_08BCF61C_node>, next, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_08BCF720, 0x18) {
    GT_STRUCT_BEGIN(Object_08BCF720, 0x18)
    GT_MEMBER(Ptr<Object_08BCF720_target>, target, 0x8);
    GT_MEMBER(u32, callback, 0x10);
    GT_MEMBER(Ptr<Object_08BCF720>, f14, 0x14);
};

GT_STRUCT(Object_08BCF720_target, 0x7c) {
    GT_STRUCT_BEGIN(Object_08BCF720_target, 0x7c)
    GT_MEMBER(u32, callback, 0x6c);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(u32, second_callback, 0x74);
    GT_MEMBER(Ptr<Object_08BCF720>, f78, 0x78);
};

GT_STRUCT(Object_08BCF7D4, 0xc) {
    GT_STRUCT_BEGIN(Object_08BCF7D4, 0xc)
    GT_MEMBER(Ptr<Object_08BCF7D4_result>, target, 0x8);
};

GT_STRUCT(Object_08BCF7D4_result, 0x7c) {
    GT_STRUCT_BEGIN(Object_08BCF7D4_result, 0x7c)
    GT_MEMBER(u32, callback, 0x6c);
    GT_MEMBER(Ptr<Object_08BCF7D4>, f70, 0x70);
    GT_MEMBER(u32, second_callback, 0x74);
    GT_MEMBER(Ptr<Object_08BCF7D4>, second_callback_context, 0x78);
};

GT_STRUCT(Object_08BCF828, 0x14) {
    GT_STRUCT_BEGIN(Object_08BCF828, 0x14)
    GT_MEMBER(Ptr<Object_08BCF958_vtable>, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, reference_count, 0x8);
    GT_MEMBER(Ptr<Object_08BCF958_2>, fC, 0xc);
    GT_MEMBER(Ptr<Object_08BD25E4_owner>, owner, 0x10);
};

GT_STRUCT(Object_08BCF828_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08BCF828_table, 0x8)
    GT_MEMBER(u32, method, 0x4);
};

GT_STRUCT(Object_08BCF958_next, 0x4) {
    GT_STRUCT_BEGIN(Object_08BCF958_next, 0x4)
    GT_MEMBER(Ptr<Object_08BCF828>, f0, 0x0);
};

GT_STRUCT(Object_08BCF958_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BCF958_1, 0x8)
    GT_MEMBER(Ptr<Object_08BCF958_2>, f0, 0x0);
    GT_MEMBER(Object_08BCF958_next, next, 0x4);
};

GT_STRUCT(Object_08BCF958_2, 0xa4) {
    GT_STRUCT_BEGIN(Object_08BCF958_2, 0xa4)
    GT_MEMBER(Ptr<Object_08BCF828_table>, method_table, 0x0);
    GT_MEMBER(Object_08BCF958_1, inner_object, 0x20);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(Ptr<Object_08898918_1>, f38, 0x38);
    GT_MEMBER(u32, f84, 0x84);
    GT_MEMBER(u32, f8C, 0x8c);
    GT_MEMBER(u32, f98, 0x98);
    GT_MEMBER(u32, fA0, 0xa0);
};

GT_STRUCT(Object_08BCF958_vtable, 0x10) {
    GT_STRUCT_BEGIN(Object_08BCF958_vtable, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BCF9E4_5, 0x8) {
    GT_STRUCT_BEGIN(Object_08BCF9E4_5, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, block, 0x4);
};

GT_STRUCT(Object_08BCFEF8, 0x38) {
    GT_STRUCT_BEGIN(Object_08BCFEF8, 0x38)
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(Ptr<Object_08BCFEF8_owner>, owner, 0x2c);
    GT_MEMBER(u32, offset, 0x30);
    GT_MEMBER(u32, flags, 0x34);
};

GT_STRUCT(Object_08BCFEF8_owner, 0xc) {
    GT_STRUCT_BEGIN(Object_08BCFEF8_owner, 0xc)
    GT_MEMBER(Ptr<Object_08BCFEF8_owner_0>, f0, 0x0);
    GT_MEMBER(u32, reference_count, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08BCFEF8_owner_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08BCFEF8_owner_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BCFEF8_this_adj, 0x4) {
    GT_STRUCT_BEGIN(Object_08BCFEF8_this_adj, 0x4)
    GT_MEMBER(u32, base, 0x0);
};

GT_STRUCT(Object_08BCFFF8_1, 0xac) {
    GT_STRUCT_BEGIN(Object_08BCFFF8_1, 0xac)
    GT_MEMBER(u32, fA8, 0xa8);
};

GT_STRUCT(Object_08BCFFF8_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08BCFFF8_target, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

}  // namespace gt::game
