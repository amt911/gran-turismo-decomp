// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08A001D4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A001D4_1, 0x4)
    GT_MEMBER(Ptr<Object_08A001D4_table>, method_table, 0x0);
};

GT_STRUCT(Object_08A001D4_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08A001D4_table, 0xc)
    GT_MEMBER(u32, method, 0x8);
};

GT_STRUCT(Object_08A003F8, 0x104) {
    GT_STRUCT_BEGIN(Object_08A003F8, 0x104)
    GT_MEMBER(Object_089B8804, child, 0xe8);
};

GT_STRUCT(Object_08A0048C_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08A0048C_1, 0xc)
    GT_MEMBER(u32, offset, 0x4);
    GT_MEMBER(u32, packed, 0x8);
};

GT_STRUCT(Object_08A0048C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A0048C_object, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08A0048C_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08A0048C_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A004C8, 0x0) {
    GT_STRUCT_BEGIN(Object_08A004C8, 0x0)
};

GT_STRUCT(Object_08A00574, 0xe8) {
    GT_STRUCT_BEGIN(Object_08A00574, 0xe8)
    GT_MEMBER(u32, flags, 0xe4);
};

GT_STRUCT(Object_08A005C0_node, 0xe4) {
    GT_STRUCT_BEGIN(Object_08A005C0_node, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08A00638, 0xfc) {
    GT_STRUCT_BEGIN(Object_08A00638, 0xfc)
    GT_MEMBER(Object_089B8F38, reference, 0xe8);
};

GT_STRUCT(Object_08A008FC, 0xfc) {
    GT_STRUCT_BEGIN(Object_08A008FC, 0xfc)
    GT_MEMBER(Ptr<Object_08965D98>, chain_head, 0xf8);
};

GT_STRUCT(Object_08A0095C, 0xfc) {
    GT_STRUCT_BEGIN(Object_08A0095C, 0xfc)
    GT_MEMBER(Ptr<Object_08808D54>, first_child, 0xf8);
};

GT_STRUCT(Object_08A009BC, 0xe8) {
    GT_STRUCT_BEGIN(Object_08A009BC, 0xe8)
    GT_MEMBER(u32, fE4, 0xe4);
};

GT_STRUCT(Object_08A009CC, 0xe8) {
    GT_STRUCT_BEGIN(Object_08A009CC, 0xe8)
    GT_MEMBER(u32, flags, 0xe4);
};

GT_STRUCT(Object_08A00AB0, 0xf8) {
    GT_STRUCT_BEGIN(Object_08A00AB0, 0xf8)
    GT_MEMBER(Ptr<Object_08808D54>, first_child, 0xf4);
};

GT_STRUCT(Object_08A00B0C, 0xf8) {
    GT_STRUCT_BEGIN(Object_08A00B0C, 0xf8)
    GT_MEMBER(Ptr<Object_08A00B0C_0>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08808D54>, first_child, 0xf4);
};

GT_STRUCT(Object_08A00B0C_0, 0x238) {
    GT_STRUCT_BEGIN(Object_08A00B0C_0, 0x238)
    GT_MEMBER(u32, f234, 0x234);
};

GT_STRUCT(Object_08A00E2C, 0xf8) {
    GT_STRUCT_BEGIN(Object_08A00E2C, 0xf8)
    GT_MEMBER(Ptr<Object_08808D54>, first_child, 0xf4);
};

GT_STRUCT(Object_08A01014, 0xf8) {
    GT_STRUCT_BEGIN(Object_08A01014, 0xf8)
    GT_MEMBER(Ptr<Object_08808D54>, first_child, 0xf4);
};

GT_STRUCT(Object_08A010D0, 0x110) {
    GT_STRUCT_BEGIN(Object_08A010D0, 0x110)
    GT_MEMBER(Ptr<Object_089E02C4_2>, attached_texture, 0x10c);
};

GT_STRUCT(Object_08A0128C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A0128C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A013D8, 0x114) {
    GT_STRUCT_BEGIN(Object_08A013D8, 0x114)
    GT_MEMBER(Object_089B8804, child, 0xe8);
    GT_MEMBER(u32, mask_path, 0x104);
    GT_MEMBER(u32, f110, 0x110);
};

GT_STRUCT(Object_08A018D8_target, 0x104) {
    GT_STRUCT_BEGIN(Object_08A018D8_target, 0x104)
    GT_MEMBER(Object_089B8804, fE8, 0xe8);
};

GT_STRUCT(Object_08A018D8_target_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A018D8_target_v2, 0x4)
    GT_MEMBER(Ptr<Object_08A018D8_target_v2_0>, f0, 0x0);
};

GT_STRUCT(Object_08A018D8_target_v2_0, 0x244) {
    GT_STRUCT_BEGIN(Object_08A018D8_target_v2_0, 0x244)
    GT_MEMBER(u32, f240, 0x240);
};

GT_STRUCT(Object_08A01A24_3, 0xc) {
    GT_STRUCT_BEGIN(Object_08A01A24_3, 0xc)
    GT_MEMBER(Object_0880B184_2, f0, 0x0);
    GT_MEMBER(Object_0880B184_2, f4, 0x4);
    GT_MEMBER(Object_0880B184_2, f8, 0x8);
};

GT_STRUCT(Object_08A01A24_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A01A24_object, 0x4)
    GT_MEMBER(Ptr<Object_08A01A24_table>, f0, 0x0);
};

GT_STRUCT(Object_08A01A24_object_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A01A24_object_v2, 0x4)
    GT_MEMBER(Ptr<Object_08A01A24_table_v2>, f0, 0x0);
};

GT_STRUCT(Object_08A01A24_table, 0x240) {
    GT_STRUCT_BEGIN(Object_08A01A24_table, 0x240)
    GT_MEMBER(u32, f23C, 0x23c);
};

GT_STRUCT(Object_08A01A24_table_v2, 0x240) {
    GT_STRUCT_BEGIN(Object_08A01A24_table_v2, 0x240)
    GT_MEMBER(u32, f23C, 0x23c);
};

GT_STRUCT(Object_08A01C30, 0xf8) {
    GT_STRUCT_BEGIN(Object_08A01C30, 0xf8)
    GT_MEMBER(Ptr<Object_08808D54>, first_child, 0xf4);
};

GT_STRUCT(Object_08A02110, 0x114) {
    GT_STRUCT_BEGIN(Object_08A02110, 0x114)
    GT_MEMBER(u32, mask_path, 0x104);
    GT_MEMBER(u32, mask_path_id, 0x108);
    GT_MEMBER(u32, f110, 0x110);
};

GT_STRUCT(Object_08A02244, 0x118) {
    GT_STRUCT_BEGIN(Object_08A02244, 0x118)
    GT_MEMBER(u32, f114, 0x114);
};

GT_STRUCT(Object_08A022DC_given, 0xf4) {
    GT_STRUCT_BEGIN(Object_08A022DC_given, 0xf4)
    GT_MEMBER(u32, fF0, 0xf0);
};

GT_STRUCT(Object_08A0235C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A0235C_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A02434_object, 0xf8) {
    GT_STRUCT_BEGIN(Object_08A02434_object, 0xf8)
    GT_MEMBER(u32, fF4, 0xf4);
};

GT_STRUCT(Object_08A024C8_object, 0xfc) {
    GT_STRUCT_BEGIN(Object_08A024C8_object, 0xfc)
    GT_MEMBER(u32, last, 0xf8);
};

GT_STRUCT(Object_08A0268C_shorter, 0x4) {
    GT_STRUCT_BEGIN(Object_08A0268C_shorter, 0x4)
    GT_MEMBER(u32, length, 0x0);
};

GT_STRUCT(Object_08A027C8_state, 0x18) {
    GT_STRUCT_BEGIN(Object_08A027C8_state, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A0307C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A0307C_1, 0x4)
    GT_MEMBER(Ptr<Object_08A0307C_table>, table, 0x0);
};

GT_STRUCT(Object_08A0307C_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08A0307C_table, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A0311C, 0x114) {
    GT_STRUCT_BEGIN(Object_08A0311C, 0x114)
    GT_MEMBER(u32, flags, 0x110);
};

GT_STRUCT(Object_08A0311C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A0311C_1, 0x4)
    GT_MEMBER(Ptr<Object_08A0311C_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08A0311C_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_08A0311C_vtable, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A031D8, 0x114) {
    GT_STRUCT_BEGIN(Object_08A031D8, 0x114)
    GT_MEMBER(u32, f110, 0x110);
};

GT_STRUCT(Object_08A031D8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A031D8_1, 0x4)
    GT_MEMBER(Ptr<Object_08A031D8_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08A031D8_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_08A031D8_vtable, 0xc)
    GT_MEMBER(u32, method, 0x8);
};

GT_STRUCT(Object_08A03294, 0x114) {
    GT_STRUCT_BEGIN(Object_08A03294, 0x114)
    GT_MEMBER(u32, flags, 0x110);
};

GT_STRUCT(Object_08A03354, 0x114) {
    GT_STRUCT_BEGIN(Object_08A03354, 0x114)
    GT_MEMBER(u32, mask_path, 0x104);
};

GT_STRUCT(Object_08A03354_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A03354_1, 0x4)
    GT_MEMBER(Ptr<Object_08A03354_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08A03354_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_08A03354_vtable, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A034A0, 0x114) {
    GT_STRUCT_BEGIN(Object_08A034A0, 0x114)
    GT_MEMBER(u32, flags, 0x110);
};

GT_STRUCT(Object_08A034A0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A034A0_1, 0x4)
    GT_MEMBER(Ptr<Object_08A034A0_vtable>, f0, 0x0);
};

GT_STRUCT(Object_08A034A0_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_08A034A0_vtable, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A03674_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A03674_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A03ABC_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08A03ABC_1, 0x24)
    GT_MEMBER(float[1], elements, 0x20);
};

GT_STRUCT(Object_08A03BB8_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08A03BB8_1, 0x14)
    GT_MEMBER(u32, color, 0x10);
};

GT_STRUCT(Object_08A03C80_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A03C80_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A03CFC_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08A03CFC_1, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08A03DAC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A03DAC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A03FFC_target, 0x20) {
    GT_STRUCT_BEGIN(Object_08A03FFC_target, 0x20)
    GT_MEMBER(u32, color_component, 0x10);
};

GT_STRUCT(Object_08A04354_2, 0xc) {
    GT_STRUCT_BEGIN(Object_08A04354_2, 0xc)
    GT_MEMBER(Ptr<Object_08A04354_weight_object>, weight_object, 0x8);
};

GT_STRUCT(Object_08A04354_weight_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A04354_weight_object, 0x4)
    GT_MEMBER(Ptr<Object_08A04354_weight_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A04354_weight_object_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08A04354_weight_object_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08A04570_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A04570_3, 0x4)
    GT_MEMBER(Ptr<Object_08A04570_3_0>, f0, 0x0);
};

GT_STRUCT(Object_08A04570_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08A04570_3_0, 0x4)
    GT_MEMBER(Ptr<Object_08A04570_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_08A04570_3_0_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A04570_3_0_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A04704_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A04704_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A04704_owner, 0x34) {
    GT_STRUCT_BEGIN(Object_08A04704_owner, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08A04704_target, 0x14) {
    GT_STRUCT_BEGIN(Object_08A04704_target, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08A04704_owner_v2, 0x34) {
    GT_STRUCT_BEGIN(Object_08A04704_owner_v2, 0x34)
    GT_MEMBER(Object_08A04704_target, f20, 0x20);
};

GT_STRUCT(Object_08A04C14_0, 0x1cc) {
    GT_STRUCT_BEGIN(Object_08A04C14_0, 0x1cc)
    GT_MEMBER(u32, f1C8, 0x1c8);
};

GT_STRUCT(Object_08A04C3C_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08A04C3C_1, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, packed, 0x8);
};

GT_STRUCT(Object_08A04C3C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A04C3C_object, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08A04C3C_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08A04C3C_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A04C78_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08A04C78_1, 0xc)
    GT_MEMBER(u32, offset, 0x4);
    GT_MEMBER(u32, packed, 0x8);
};

GT_STRUCT(Object_08A04C78_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A04C78_object, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08A04C78_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08A04C78_slot, 0x4)
    GT_MEMBER(u32, method, 0x0);
};

GT_STRUCT(Object_08A04E84_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A04E84_object, 0x4)
    GT_MEMBER(Ptr<Object_08A04E84_table>, table, 0x0);
};

GT_STRUCT(Object_08A04E84_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08A04E84_result, 0x4)
    GT_MEMBER(Ptr<Object_08A04E84_resultTable>, f0, 0x0);
};

GT_STRUCT(Object_08A04E84_resultTable, 0x28) {
    GT_STRUCT_BEGIN(Object_08A04E84_resultTable, 0x28)
    GT_MEMBER(u32, method, 0x24);
};

GT_STRUCT(Object_08A04E84_table, 0x28) {
    GT_STRUCT_BEGIN(Object_08A04E84_table, 0x28)
    GT_MEMBER(u32, method, 0x24);
};

GT_STRUCT(Object_08A04FB4, 0xac) {
    GT_STRUCT_BEGIN(Object_08A04FB4, 0xac)
    GT_MEMBER(Ptr<Object_08A04FB4_A8>, entries, 0xa8);
};

GT_STRUCT(Object_08A04FB4_A8, 0x60) {
    GT_STRUCT_BEGIN(Object_08A04FB4_A8, 0x60)
};

GT_STRUCT(Object_08A04FD0, 0xac) {
    GT_STRUCT_BEGIN(Object_08A04FD0, 0xac)
    GT_MEMBER(Ptr<Object_08A04FD0_A8>, fA8, 0xa8);
};

GT_STRUCT(Object_08A04FD0_A8, 0x60) {
    GT_STRUCT_BEGIN(Object_08A04FD0_A8, 0x60)
};

GT_STRUCT(Object_08A04FEC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A04FEC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A05058_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A05058_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A05214_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A05214_object, 0x4)
    GT_MEMBER(Ptr<Object_08A05214_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A05214_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08A05214_object_0, 0x40)
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08A05490, 0xac) {
    GT_STRUCT_BEGIN(Object_08A05490, 0xac)
    GT_MEMBER(u32, fA8, 0xa8);
};

GT_STRUCT(Object_08A05490_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08A05490_1, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08A05BF4_answer, 0x18) {
    GT_STRUCT_BEGIN(Object_08A05BF4_answer, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A05C98_record, 0x18) {
    GT_STRUCT_BEGIN(Object_08A05C98_record, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A05FA4_vector, 0x8) {
    GT_STRUCT_BEGIN(Object_08A05FA4_vector, 0x8)
    GT_MEMBER(Ptr<Object_08A05FA4_begin>, begin, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A05FA4, 0xb0) {
    GT_STRUCT_BEGIN(Object_08A05FA4, 0xb0)
    GT_MEMBER(Object_08A05FA4_vector, fA8, 0xa8);
};

GT_STRUCT(Object_08A05FA4_1, 0x0) {
    GT_STRUCT_BEGIN(Object_08A05FA4_1, 0x0)
};

GT_STRUCT(Object_08A05FA4_2, 0x14) {
    GT_STRUCT_BEGIN(Object_08A05FA4_2, 0x14)
    GT_MEMBER(u32, start_value, 0x10);
};

GT_STRUCT(Object_08A05FA4_target, 0x14) {
    GT_STRUCT_BEGIN(Object_08A05FA4_target, 0x14)
    GT_MEMBER(u32, start_value, 0x10);
};

GT_STRUCT(Object_08A05FA4_begin, 0x60) {
    GT_STRUCT_BEGIN(Object_08A05FA4_begin, 0x60)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_08A05FA4_target, target, 0x20);
};

GT_STRUCT(Object_08A05FA4_record, 0xc) {
    GT_STRUCT_BEGIN(Object_08A05FA4_record, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A060F4_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08A060F4_table, 0x8)
    GT_MEMBER(Ptr<Object_08A060F4_base>, base, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_08A060F4, 0xb0) {
    GT_STRUCT_BEGIN(Object_08A060F4, 0xb0)
    GT_MEMBER(Object_08A060F4_table, table, 0xa8);
};

GT_STRUCT(Object_08A060F4_2, 0x14) {
    GT_STRUCT_BEGIN(Object_08A060F4_2, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08A060F4_payload, 0x14) {
    GT_STRUCT_BEGIN(Object_08A060F4_payload, 0x14)
    GT_MEMBER(u32, end_value, 0x10);
};

GT_STRUCT(Object_08A060F4_base, 0x60) {
    GT_STRUCT_BEGIN(Object_08A060F4_base, 0x60)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_08A060F4_payload, payload, 0x40);
};

GT_STRUCT(Object_08A06B1C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A06B1C_1, 0x4)
    GT_MEMBER(Ptr<Object_08A06B1C_1_0>, f0, 0x0);
};

GT_STRUCT(Object_08A06B1C_1_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08A06B1C_1_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A06BF8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A06BF8_1, 0x4)
    GT_MEMBER(Ptr<Object_08A06BF8_1_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A06BF8_1_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08A06BF8_1_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A06E58_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08A06E58_1, 0xc)
    GT_MEMBER(u32, offset, 0x4);
    GT_MEMBER(u32, packed, 0x8);
};

GT_STRUCT(Object_08A06E58_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A06E58_object, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08A06E58_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08A06E58_slot, 0x4)
    GT_MEMBER(u32, method, 0x0);
};

GT_STRUCT(Object_08A06E94, 0x110) {
    GT_STRUCT_BEGIN(Object_08A06E94, 0x110)
    GT_MEMBER(Object_089F9B54, f10C, 0x10c);
};

GT_STRUCT(Object_08A06E9C_vtable, 0x1bc) {
    GT_STRUCT_BEGIN(Object_08A06E9C_vtable, 0x1bc)
    GT_MEMBER(u32, method, 0x1b8);
};

GT_STRUCT(Object_08A06EAC, 0x4) {
    GT_STRUCT_BEGIN(Object_08A06EAC, 0x4)
    GT_MEMBER(Ptr<Object_08A06EAC_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08A06EAC_vtable, 0x1b4) {
    GT_STRUCT_BEGIN(Object_08A06EAC_vtable, 0x1b4)
    GT_MEMBER(u32, method, 0x1b0);
};

GT_STRUCT(Object_08A06EC8, 0x114) {
    GT_STRUCT_BEGIN(Object_08A06EC8, 0x114)
    GT_MEMBER(Object_089FA8A0, f10C, 0x10c);
};

GT_STRUCT(Object_08A06ED0, 0x14c) {
    GT_STRUCT_BEGIN(Object_08A06ED0, 0x14c)
    GT_MEMBER(Object_089F9B34, f10C, 0x10c);
};

GT_STRUCT(Object_08A06ED8_result, 0x10) {
    GT_STRUCT_BEGIN(Object_08A06ED8_result, 0x10)
    GT_MEMBER(float, level, 0xc);
};

GT_STRUCT(Object_08A074C0_entry, 0x14) {
    GT_STRUCT_BEGIN(Object_08A074C0_entry, 0x14)
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08A074C0_entry_v2, 0x14) {
    GT_STRUCT_BEGIN(Object_08A074C0_entry_v2, 0x14)
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08A0758C_element, 0x10) {
    GT_STRUCT_BEGIN(Object_08A0758C_element, 0x10)
    GT_MEMBER(float, element_level, 0xc);
};

GT_STRUCT(Object_08A0888C_target, 0x14) {
    GT_STRUCT_BEGIN(Object_08A0888C_target, 0x14)
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(u32, emission_color, 0x10);
};

GT_STRUCT(Object_08A075E4, 0x1a4) {
    GT_STRUCT_BEGIN(Object_08A075E4, 0x1a4)
    GT_MEMBER(Object_08A0888C_target, emission_color, 0x130);
    GT_MEMBER(u32, flags, 0x1a0);
};

GT_STRUCT(Object_08A088E0_target, 0x14) {
    GT_STRUCT_BEGIN(Object_08A088E0_target, 0x14)
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(u32, umbra_color, 0x10);
};

GT_STRUCT(Object_08A07660_target, 0x14) {
    GT_STRUCT_BEGIN(Object_08A07660_target, 0x14)
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(u32, penumbra_color, 0x10);
};

GT_STRUCT(Object_08A0761C, 0x1a4) {
    GT_STRUCT_BEGIN(Object_08A0761C, 0x1a4)
    GT_MEMBER(Object_08A088E0_target, umbra_color, 0x160);
    GT_MEMBER(Object_08A07660_target, penumbra_color, 0x180);
    GT_MEMBER(u32, flags, 0x1a0);
};

GT_STRUCT(Object_08A07660_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08A07660_1, 0x14)
    GT_MEMBER(u32, penumbra_color, 0x10);
};

GT_STRUCT(Object_08A076B4_2, 0x14) {
    GT_STRUCT_BEGIN(Object_08A076B4_2, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08A076B4, 0x1a4) {
    GT_STRUCT_BEGIN(Object_08A076B4, 0x1a4)
    GT_MEMBER(float, corner_radius, 0x11c);
    GT_MEMBER(float, front_radius, 0x120);
    GT_MEMBER(Object_08A076B4_2, front_block, 0x130);
    GT_MEMBER(float, translate_x, 0x150);
    GT_MEMBER(float, translate_y, 0x154);
    GT_MEMBER(float, back_radius, 0x158);
    GT_MEMBER(Object_08A076B4_2, back_block, 0x160);
    GT_MEMBER(u32, flags, 0x1a0);
};

GT_STRUCT(Object_08A076B4_circle, 0x8) {
    GT_STRUCT_BEGIN(Object_08A076B4_circle, 0x8)
    GT_MEMBER(float, sin, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08A076B4_quad_a, 0x20) {
    GT_STRUCT_BEGIN(Object_08A076B4_quad_a, 0x20)
};

GT_STRUCT(Object_08A076B4_seam, 0x8) {
    GT_STRUCT_BEGIN(Object_08A076B4_seam, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08A076B4_slot, 0x8) {
    GT_STRUCT_BEGIN(Object_08A076B4_slot, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08A076B4_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08A076B4_table, 0x8)
    GT_MEMBER(float, pitch, 0x0);
    GT_MEMBER(float, yaw, 0x4);
};

GT_STRUCT(Object_08A07E28_entry, 0x10) {
    GT_STRUCT_BEGIN(Object_08A07E28_entry, 0x10)
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_08A080F0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A080F0_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A082A8_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08A082A8_3, 0x8)
    GT_MEMBER(Ptr<Object_08A082A8_first>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A082A8_first, 0x4) {
    GT_STRUCT_BEGIN(Object_08A082A8_first, 0x4)
    GT_MEMBER(Ptr<Object_08A082A8_first_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A082A8_first_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08A082A8_first_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08A082A8_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08A082A8_target, 0x4)
    GT_MEMBER(Ptr<Object_08A082A8_target_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A082A8_target_0, 0x1bc) {
    GT_STRUCT_BEGIN(Object_08A082A8_target_0, 0x1bc)
    GT_MEMBER(u32, f1B8, 0x1b8);
};

GT_STRUCT(Object_08A08384_1, 0x1a4) {
    GT_STRUCT_BEGIN(Object_08A08384_1, 0x1a4)
    GT_MEMBER(u32, flags, 0x1a0);
};

GT_STRUCT(Object_08A083F0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A083F0_3, 0x4)
    GT_MEMBER(Ptr<Object_08A083F0_node>, node, 0x0);
};

GT_STRUCT(Object_08A083F0_node, 0x4) {
    GT_STRUCT_BEGIN(Object_08A083F0_node, 0x4)
    GT_MEMBER(Ptr<Object_08A083F0_node_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A083F0_node_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08A083F0_node_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08A083F0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A083F0_object, 0x4)
    GT_MEMBER(Ptr<Object_08A083F0_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A083F0_object_0, 0x1b4) {
    GT_STRUCT_BEGIN(Object_08A083F0_object_0, 0x1b4)
    GT_MEMBER(u32, f1B0, 0x1b0);
};

GT_STRUCT(Object_08A085B0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A085B0_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A085B0_object, 0x1a4) {
    GT_STRUCT_BEGIN(Object_08A085B0_object, 0x1a4)
    GT_MEMBER(u32, f1A0, 0x1a0);
};

GT_STRUCT(Object_08A085B0_object_v2, 0x1a4) {
    GT_STRUCT_BEGIN(Object_08A085B0_object_v2, 0x1a4)
    GT_MEMBER(u32, f1A0, 0x1a0);
};

GT_STRUCT(Object_08A086B0_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08A086B0_1, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08A086B0_entry, 0x14) {
    GT_STRUCT_BEGIN(Object_08A086B0_entry, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08A086B0_entry_v2, 0x14) {
    GT_STRUCT_BEGIN(Object_08A086B0_entry_v2, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08A087AC_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08A087AC_3, 0x8)
    GT_MEMBER(Ptr<Object_08A087AC_object>, f4, 0x4);
};

GT_STRUCT(Object_08A087AC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A087AC_object, 0x4)
    GT_MEMBER(Ptr<Object_08A087AC_table>, table, 0x0);
};

GT_STRUCT(Object_08A087AC_source, 0x34) {
    GT_STRUCT_BEGIN(Object_08A087AC_source, 0x34)
    GT_MEMBER(Object_08A086B0_1, f20, 0x20);
};

GT_STRUCT(Object_08A087AC_table, 0x40) {
    GT_STRUCT_BEGIN(Object_08A087AC_table, 0x40)
    GT_MEMBER(u32, method, 0x3c);
};

GT_STRUCT(Object_08A0888C_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08A0888C_1, 0x14)
    GT_MEMBER(u32, emission_color, 0x10);
};

GT_STRUCT(Object_08A088E0_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08A088E0_1, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08A08EF8_object, 0x18) {
    GT_STRUCT_BEGIN(Object_08A08EF8_object, 0x18)
    GT_MEMBER(u32, property_map, 0x14);
};

GT_STRUCT(Object_08A09274_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A09274_3, 0x4)
    GT_MEMBER(u32, blend_func_name, 0x0);
};

GT_STRUCT(Object_08A09648, 0x10c) {
    GT_STRUCT_BEGIN(Object_08A09648, 0x10c)
    GT_MEMBER(Object_08C12584, row_knots, 0xe8);
    GT_MEMBER(u32, column_knots_begin, 0xf4);
    GT_MEMBER(u32, column_knots_end, 0xf8);
    GT_MEMBER(Object_089ACCA0_3, cells, 0x100);
};

GT_STRUCT(Object_08A09824, 0x10c) {
    GT_STRUCT_BEGIN(Object_08A09824, 0x10c)
    GT_MEMBER(Object_08C13880, row_knots, 0xe8);
    GT_MEMBER(u32, column_knots_begin, 0xf4);
    GT_MEMBER(u32, column_knots_end, 0xf8);
    GT_MEMBER(Object_089ACCA0_3, cells, 0x100);
};

GT_STRUCT(Object_08A09824_end, 0x4) {
    GT_STRUCT_BEGIN(Object_08A09824_end, 0x4)
    GT_MEMBER(float, f0, 0x0);
};

GT_STRUCT(Object_08A09AFC, 0x10c) {
    GT_STRUCT_BEGIN(Object_08A09AFC, 0x10c)
    GT_MEMBER(u32, row_knots_begin, 0xe8);
    GT_MEMBER(u32, row_knots_end, 0xec);
    GT_MEMBER(Object_08C13880, column_knots, 0xf4);
    GT_MEMBER(Object_089ACCA0_3, cells, 0x100);
};

GT_STRUCT(Object_08A09DD0, 0x10c) {
    GT_STRUCT_BEGIN(Object_08A09DD0, 0x10c)
    GT_MEMBER(u32, row_knots_begin, 0xe8);
    GT_MEMBER(u32, row_knots_end, 0xec);
    GT_MEMBER(Object_08C12584, column_knots, 0xf4);
    GT_MEMBER(Object_089ACCA0_3, cells, 0x100);
};

GT_STRUCT(Object_08A0A12C, 0x10c) {
    GT_STRUCT_BEGIN(Object_08A0A12C, 0x10c)
    GT_MEMBER(Object_089ACCA0_1, fE8, 0xe8);
    GT_MEMBER(Object_089ACCA0_1, fF4, 0xf4);
    GT_MEMBER(Object_089ACCA0_3, third_vector, 0x100);
};

GT_STRUCT(Object_08A0A7AC, 0x1a4) {
    GT_STRUCT_BEGIN(Object_08A0A7AC, 0x1a4)
    GT_MEMBER(u32, emission_flags, 0x1a0);
};

GT_STRUCT(Object_08A0AA60, 0x1a4) {
    GT_STRUCT_BEGIN(Object_08A0AA60, 0x1a4)
    GT_MEMBER(u32, blend_flags, 0x1a0);
};

GT_STRUCT(Object_08A0AA60_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A0AA60_1, 0x4)
    GT_MEMBER(Ptr<Object_08A0AA60_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08A0AA60_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_08A0AA60_vtable, 0xc)
    GT_MEMBER(u32, load_method, 0x8);
};

GT_STRUCT(Object_08A0AC10, 0x1a4) {
    GT_STRUCT_BEGIN(Object_08A0AC10, 0x1a4)
    GT_MEMBER(u32, shadow_flags, 0x1a0);
};

GT_STRUCT(Object_08A0AD70_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08A0AD70_1, 0x14)
    GT_MEMBER(u32, name_key, 0x10);
};

GT_STRUCT(Object_08A0ADE8, 0x14) {
    GT_STRUCT_BEGIN(Object_08A0ADE8, 0x14)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08A0B1A4, 0x8) {
    GT_STRUCT_BEGIN(Object_08A0B1A4, 0x8)
    GT_MEMBER(u32, records_begin, 0x0);
    GT_MEMBER(u32, records_end, 0x4);
};

GT_STRUCT(Object_08A0B1A4_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08A0B1A4_1, 0x8)
    GT_MEMBER(u32, records_begin, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A0B264, 0x14) {
    GT_STRUCT_BEGIN(Object_08A0B264, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, text, 0x4);
    GT_MEMBER(u32, colour, 0xc);
};

GT_STRUCT(Object_08A0B264_colour, 0x14) {
    GT_STRUCT_BEGIN(Object_08A0B264_colour, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08A0BB58_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A0BB58_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A0BC44_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08A0BC44_3, 0x8)
    GT_MEMBER(Object_0880B184_2, widget_holder, 0x4);
};

GT_STRUCT(Object_08A0BC44_target, 0x20) {
    GT_STRUCT_BEGIN(Object_08A0BC44_target, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A0BC44_target_v2, 0x24) {
    GT_STRUCT_BEGIN(Object_08A0BC44_target_v2, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08A0C180_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A0C180_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A0C5DC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A0C5DC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A0C9EC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A0C9EC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A0CA58_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A0CA58_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A0CBA4_3, 0x18) {
    GT_STRUCT_BEGIN(Object_08A0CBA4_3, 0x18)
    GT_MEMBER(Object_0880B184_2, widget_holder, 0x4);
    GT_MEMBER(Ptr<Object_08A0CBA4_item>, first_item, 0x8);
    GT_MEMBER(Ptr<Object_08A0CBA4_item_v2>, second_item, 0xc);
    GT_MEMBER(Ptr<Object_08A0CBA4_item_v3>, third_item, 0x10);
    GT_MEMBER(Ptr<Object_08A0CBA4_item_v4>, fourth_item, 0x14);
};

GT_STRUCT(Object_08A0CBA4_item, 0x4) {
    GT_STRUCT_BEGIN(Object_08A0CBA4_item, 0x4)
    GT_MEMBER(Ptr<Object_08A0CBA4_item_0>, f0, 0x0);
};

GT_STRUCT(Object_08A0CBA4_item_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08A0CBA4_item_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08A0CBA4_item_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A0CBA4_item_v2, 0x4)
    GT_MEMBER(Ptr<Object_08A0CBA4_item_v2_0>, f0, 0x0);
};

GT_STRUCT(Object_08A0CBA4_item_v2_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08A0CBA4_item_v2_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08A0CBA4_item_v3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A0CBA4_item_v3, 0x4)
    GT_MEMBER(Ptr<Object_08A0CBA4_item_v3_0>, f0, 0x0);
};

GT_STRUCT(Object_08A0CBA4_item_v3_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08A0CBA4_item_v3_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08A0CBA4_item_v4, 0x4) {
    GT_STRUCT_BEGIN(Object_08A0CBA4_item_v4, 0x4)
    GT_MEMBER(Ptr<Object_08A0CBA4_item_v4_0>, f0, 0x0);
};

GT_STRUCT(Object_08A0CBA4_item_v4_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08A0CBA4_item_v4_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08A0CBA4_out, 0x28) {
    GT_STRUCT_BEGIN(Object_08A0CBA4_out, 0x28)
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08A0CBA4_out_v2, 0x2c) {
    GT_STRUCT_BEGIN(Object_08A0CBA4_out_v2, 0x2c)
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08A0CBA4_out_v3, 0x30) {
    GT_STRUCT_BEGIN(Object_08A0CBA4_out_v3, 0x30)
    GT_MEMBER(float, f2C, 0x2c);
};

GT_STRUCT(Object_08A0CBA4_out_v4, 0x34) {
    GT_STRUCT_BEGIN(Object_08A0CBA4_out_v4, 0x34)
    GT_MEMBER(float, f30, 0x30);
};

GT_STRUCT(Object_08A0CBA4_target, 0x20) {
    GT_STRUCT_BEGIN(Object_08A0CBA4_target, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A0CBA4_target_v2, 0x24) {
    GT_STRUCT_BEGIN(Object_08A0CBA4_target_v2, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08A0D090_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08A0D090_1, 0xc)
    GT_MEMBER(u32, offset, 0x4);
    GT_MEMBER(u32, packed_value, 0x8);
};

GT_STRUCT(Object_08A0D090_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A0D090_object, 0x4)
    GT_MEMBER(u32, slot_table, 0x0);
};

GT_STRUCT(Object_08A0D090_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08A0D090_slot, 0x4)
    GT_MEMBER(u32, method, 0x0);
};

GT_STRUCT(Object_08A0D724_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A0D724_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A0E050_answer, 0x18) {
    GT_STRUCT_BEGIN(Object_08A0E050_answer, 0x18)
    GT_MEMBER(u32, property_map, 0x14);
};

GT_STRUCT(Object_08A0E284_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A0E284_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A0E33C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A0E33C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A0E3F4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A0E3F4_1, 0x4)
    GT_MEMBER(Ptr<Object_08A0E3F4_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08A0E3F4_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_08A0E3F4_vtable, 0xc)
    GT_MEMBER(u32, load_method, 0x8);
};

GT_STRUCT(Object_08A0E4AC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A0E4AC_1, 0x4)
    GT_MEMBER(Ptr<Object_08A0E4AC_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08A0E4AC_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_08A0E4AC_vtable, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A0E918, 0x20) {
    GT_STRUCT_BEGIN(Object_08A0E918, 0x20)
    GT_MEMBER(float, fade_start, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(u8, f1C, 0x1c);
    GT_MEMBER(u8, f1D, 0x1d);
};

GT_STRUCT(Object_08A0EA3C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A0EA3C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A0EAA8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A0EAA8_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A0EBF4_3, 0x10) {
    GT_STRUCT_BEGIN(Object_08A0EBF4_3, 0x10)
    GT_MEMBER(u32, first_component, 0x0);
    GT_MEMBER(u32, second_component, 0x4);
    GT_MEMBER(u32, third_component, 0x8);
    GT_MEMBER(u32, fourth_component, 0xc);
};

GT_STRUCT(Object_08A0F080_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08A0F080_1, 0xc)
    GT_MEMBER(u32, offset, 0x4);
    GT_MEMBER(u32, packed_value, 0x8);
};

GT_STRUCT(Object_08A0F080_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A0F080_object, 0x4)
    GT_MEMBER(u32, slot_table, 0x0);
};

GT_STRUCT(Object_08A0F080_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08A0F080_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A0F344, 0x64) {
    GT_STRUCT_BEGIN(Object_08A0F344, 0x64)
    GT_MEMBER(u8, mode, 0x63);
};

GT_STRUCT(Object_08A0F4D4, 0x4) {
    GT_STRUCT_BEGIN(Object_08A0F4D4, 0x4)
    GT_MEMBER(Ptr<Object_08A0F4D4_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A0F4D4_0, 0x1b4) {
    GT_STRUCT_BEGIN(Object_08A0F4D4_0, 0x1b4)
    GT_MEMBER(u32, f1A8, 0x1a8);
    GT_MEMBER(u32, f1B0, 0x1b0);
};

GT_STRUCT(Object_08A0F800_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A0F800_1, 0x4)
    GT_MEMBER(Ptr<u8>, action_name, 0x0);
};

GT_STRUCT(Object_08A0F858, 0x50) {
    GT_STRUCT_BEGIN(Object_08A0F858, 0x50)
    GT_MEMBER(Ptr<Object_08A0F858_node>, first_node, 0x4c);
};

GT_STRUCT(Object_08A0F858_node, 0x50) {
    GT_STRUCT_BEGIN(Object_08A0F858_node, 0x50)
    GT_MEMBER(Ptr<Object_08A0F858_table>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08A0F858_node>, f4C, 0x4c);
};

GT_STRUCT(Object_08A0F858_table, 0x178) {
    GT_STRUCT_BEGIN(Object_08A0F858_table, 0x178)
    GT_MEMBER(u32, f168, 0x168);
    GT_MEMBER(u32, method, 0x174);
};

GT_STRUCT(Object_08A0F8C8, 0x50) {
    GT_STRUCT_BEGIN(Object_08A0F8C8, 0x50)
    GT_MEMBER(Ptr<Object_08A0F8C8_object>, f4C, 0x4c);
};

GT_STRUCT(Object_08A0F8C8_kept_v1, 0x17c) {
    GT_STRUCT_BEGIN(Object_08A0F8C8_kept_v1, 0x17c)
    GT_MEMBER(u32, f178, 0x178);
};

GT_STRUCT(Object_08A0F8C8_object, 0x50) {
    GT_STRUCT_BEGIN(Object_08A0F8C8_object, 0x50)
    GT_MEMBER(Ptr<Object_08A0F8C8_kept_v1>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08A0F8C8_object>, next, 0x4c);
};

GT_STRUCT(Object_08A0F938_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A0F938_1, 0x4)
    GT_MEMBER(Ptr<u8>, action_name, 0x0);
};

GT_STRUCT(Object_08A0F990_1, 0x64) {
    GT_STRUCT_BEGIN(Object_08A0F990_1, 0x64)
    GT_MEMBER(u8, leave_action_index, 0x63);
};

GT_STRUCT(Object_08A0FA1C_1, 0x64) {
    GT_STRUCT_BEGIN(Object_08A0FA1C_1, 0x64)
    GT_MEMBER(u32, enter_action_index, 0x60);
};

GT_STRUCT(Object_08A0FAA8_1, 0x74) {
    GT_STRUCT_BEGIN(Object_08A0FAA8_1, 0x74)
    GT_MEMBER(u32, on_effect_start, 0x64);
};

GT_STRUCT(Object_08A0FB00_1, 0x78) {
    GT_STRUCT_BEGIN(Object_08A0FB00_1, 0x78)
    GT_MEMBER(u32, on_effect_end, 0x68);
};

GT_STRUCT(Object_08A0FB58_1, 0x7c) {
    GT_STRUCT_BEGIN(Object_08A0FB58_1, 0x7c)
    GT_MEMBER(u32, rt_effect_start, 0x6c);
};

GT_STRUCT(Object_08A0FBB0_1, 0x80) {
    GT_STRUCT_BEGIN(Object_08A0FBB0_1, 0x80)
    GT_MEMBER(u32, f70, 0x70);
};

GT_STRUCT(Object_08A0FC74_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A0FC74_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A0FEC8, 0x78) {
    GT_STRUCT_BEGIN(Object_08A0FEC8, 0x78)
    GT_MEMBER(Ptr<Object_08A0FEC8_0>, method_table, 0x0);
    GT_MEMBER(u32, flags, 0x60);
    GT_MEMBER(u32, f74, 0x74);
};

GT_STRUCT(Object_08A0FEC8_0, 0x19c) {
    GT_STRUCT_BEGIN(Object_08A0FEC8_0, 0x19c)
    GT_MEMBER(u32, f198, 0x198);
};

GT_STRUCT(mAdjustment, 0x20) {
    GT_STRUCT_BEGIN(mAdjustment, 0x20)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(u8, f1C, 0x1c);
    GT_MEMBER(u8, f1D, 0x1d);
};

GT_STRUCT(mButtonEvent, 0x34) {
    GT_STRUCT_BEGIN(mButtonEvent, 0x34)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Ptr<Object_089A930C>, target, 0x1c);
};

GT_STRUCT(mButtonPressEvent, 0x34) {
    GT_STRUCT_BEGIN(mButtonPressEvent, 0x34)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(mButtonReleaseEvent, 0x34) {
    GT_STRUCT_BEGIN(mButtonReleaseEvent, 0x34)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(mCancelEvent, 0x24) {
    GT_STRUCT_BEGIN(mCancelEvent, 0x24)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
};

GT_STRUCT(mColorFace, 0x1b0) {
    GT_STRUCT_BEGIN(mColorFace, 0x1b0)
    GT_MEMBER(Ptr<Object_08A06E9C_vtable>, method_table, 0x0);
    GT_MEMBER(Object_089F9B34, face_color, 0x10c);
    GT_MEMBER(Ptr<Object_08A06ED8_result>, level_flags, 0x1a0);
};

GT_STRUCT(mColorInterpolator, 0xb8) {
    GT_STRUCT_BEGIN(mColorInterpolator, 0xb8)
    GT_MEMBER(Ptr<Object_08A04C14_0>, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, second_method_table, 0x38);
    GT_MEMBER(u32, mode, 0x7c);
    GT_MEMBER(Object_08BE6244, elements, 0xa8);
    GT_MEMBER(Ptr<Object_08A05214_object>, fB4, 0xb4);
};

GT_STRUCT(mColorObject, 0x40) {
    GT_STRUCT_BEGIN(mColorObject, 0x40)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Object_08A0ADE8, r, 0x20);
};

GT_STRUCT(mComponent, 0x120) {
    GT_STRUCT_BEGIN(mComponent, 0x120)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, secondary_method_table, 0x38);
};

}  // namespace gt::game
