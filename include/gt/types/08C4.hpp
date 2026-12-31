// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08C40088, 0xc) {
    GT_STRUCT_BEGIN(Object_08C40088, 0xc)
    GT_MEMBER(u32, table, 0x0);
    GT_MEMBER(u32, size, 0x4);
    GT_MEMBER(u8, kept_flag, 0x8);
};

GT_STRUCT(Object_08C40088_3, 0xc) {
    GT_STRUCT_BEGIN(Object_08C40088_3, 0xc)
    GT_MEMBER(u32, table, 0x0);
    GT_MEMBER(u32, size, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08C40088_element, 0x4) {
    GT_STRUCT_BEGIN(Object_08C40088_element, 0x4)
    GT_MEMBER(u32, offset, 0x0);
};

GT_STRUCT(Object_08C401C4, 0x10) {
    GT_STRUCT_BEGIN(Object_08C401C4, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C40904_2, 0xc) {
    GT_STRUCT_BEGIN(Object_08C40904_2, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C40A80, 0x4) {
    GT_STRUCT_BEGIN(Object_08C40A80, 0x4)
    GT_MEMBER(u32[1], entries, 0x0);
};

GT_STRUCT(Object_08C40A80_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C40A80_2, 0x4)
    GT_MEMBER(Ptr<u8>, key, 0x0);
};

GT_STRUCT(Object_08C40A80_record, 0x4) {
    GT_STRUCT_BEGIN(Object_08C40A80_record, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_08C40B9C_result, 0x8) {
    GT_STRUCT_BEGIN(Object_08C40B9C_result, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C40C90_result, 0x8) {
    GT_STRUCT_BEGIN(Object_08C40C90_result, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C40D84_result, 0x8) {
    GT_STRUCT_BEGIN(Object_08C40D84_result, 0x8)
    GT_MEMBER(u16, index, 0x6);
};

GT_STRUCT(Object_08C40E54_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C40E54_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C410DC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C410DC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C4130C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C4130C_1, 0x4)
    GT_MEMBER(Ptr<u32>, f0, 0x0);
};

GT_STRUCT(Object_08C41374_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C41374_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C414AC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C414AC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C415A4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C415A4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C4160C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C4160C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C41674_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C41674_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C41D90_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C41D90_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C41D90_pair_skip_pair, 0x4) {
    GT_STRUCT_BEGIN(Object_08C41D90_pair_skip_pair, 0x4)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, limit, 0x3);
};

GT_STRUCT(Object_08C422AC, 0x4) {
    GT_STRUCT_BEGIN(Object_08C422AC, 0x4)
    GT_MEMBER(u32[1], f0, 0x0);
};

GT_STRUCT(Object_08C422AC_entry, 0x6) {
    GT_STRUCT_BEGIN(Object_08C422AC_entry, 0x6)
    GT_MEMBER(u16, key, 0x4);
};

GT_STRUCT(Object_08C4230C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C4230C_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C4230C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C4230C_2, 0x4)
    GT_MEMBER(Ptr<u8>, key, 0x0);
};

GT_STRUCT(Object_08C42398, 0x8) {
    GT_STRUCT_BEGIN(Object_08C42398, 0x8)
    GT_MEMBER(Object_08C4230C_1[1], string_entries, 0x0);
};

GT_STRUCT(Object_08C426A0_1, 0x9) {
    GT_STRUCT_BEGIN(Object_08C426A0_1, 0x9)
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08C426A0_4, 0x4) {
    GT_STRUCT_BEGIN(Object_08C426A0_4, 0x4)
    GT_MEMBER(Ptr<Object_08C426A0_at_>, at, 0x0);
};

GT_STRUCT(Object_08C426A0_at_, 0x4) {
    GT_STRUCT_BEGIN(Object_08C426A0_at_, 0x4)
    GT_MEMBER(u8, opcode, 0x0);
    GT_MEMBER(u8, green, 0x2);
    GT_MEMBER(u8, count, 0x3);
};

GT_STRUCT(Object_08C426A0_value_v3, 0x0) {
    GT_STRUCT_BEGIN(Object_08C426A0_value_v3, 0x0)
};

GT_STRUCT(Object_08C437F8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C437F8_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C437F8_4, 0x4) {
    GT_STRUCT_BEGIN(Object_08C437F8_4, 0x4)
    GT_MEMBER(Ptr<Object_08C437F8_base>, start, 0x0);
};

GT_STRUCT(Object_08C437F8_base, 0x4) {
    GT_STRUCT_BEGIN(Object_08C437F8_base, 0x4)
    GT_MEMBER(u8, command, 0x0);
    GT_MEMBER(u8, element, 0x1);
    GT_MEMBER(u8, count, 0x3);
};

GT_STRUCT(Object_08C44570, 0x4) {
    GT_STRUCT_BEGIN(Object_08C44570, 0x4)
    GT_MEMBER(Ptr<Object_08C44570_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08C44570_vtable, 0x4c) {
    GT_STRUCT_BEGIN(Object_08C44570_vtable, 0x4c)
    GT_MEMBER(u32, f48, 0x48);
};

GT_STRUCT(Object_08C44884_result, 0xc) {
    GT_STRUCT_BEGIN(Object_08C44884_result, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C45D7C, 0x4) {
    GT_STRUCT_BEGIN(Object_08C45D7C, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C45D84, 0x4) {
    GT_STRUCT_BEGIN(Object_08C45D84, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C45DF8, 0x8) {
    GT_STRUCT_BEGIN(Object_08C45DF8, 0x8)
    GT_MEMBER(Ptr<float>, vector, 0x0);
    GT_MEMBER(Ptr<Object_08AFED50_level1>, level1, 0x4);
};

GT_STRUCT(Object_08C460C4, 0xc) {
    GT_STRUCT_BEGIN(Object_08C460C4, 0xc)
    GT_MEMBER(Object_08BAE2B0, f0, 0x0);
};

GT_STRUCT(Object_08C460E4, 0x24) {
    GT_STRUCT_BEGIN(Object_08C460E4, 0x24)
    GT_MEMBER(float, m00, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, m02, 0x8);
    GT_MEMBER(float, m10, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, m12, 0x14);
    GT_MEMBER(float, m20, 0x18);
    GT_MEMBER(float, m21, 0x1c);
    GT_MEMBER(float, m22, 0x20);
};

GT_STRUCT(Object_08C46184, 0x40) {
    GT_STRUCT_BEGIN(Object_08C46184, 0x40)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, m01, 0x4);
    GT_MEMBER(float, m02, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, m11, 0x14);
    GT_MEMBER(float, m12, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(float, m20, 0x20);
    GT_MEMBER(float, m21, 0x24);
    GT_MEMBER(float, m22, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, m31, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float, m33, 0x3c);
};

GT_STRUCT(Object_08C4624C, 0x10) {
    GT_STRUCT_BEGIN(Object_08C4624C, 0x10)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(u32, w, 0xc);
};

GT_STRUCT(Object_08C4624C_2, 0x10) {
    GT_STRUCT_BEGIN(Object_08C4624C_2, 0x10)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, z, 0x8);
    GT_MEMBER(u32, w, 0xc);
};

GT_STRUCT(Object_08C4636C, 0x24) {
    GT_STRUCT_BEGIN(Object_08C4636C, 0x24)
    GT_MEMBER(float, m00, 0x0);
    GT_MEMBER(float, m01, 0x4);
    GT_MEMBER(float, m02, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, m12, 0x14);
    GT_MEMBER(float, m20, 0x18);
    GT_MEMBER(float, m21, 0x1c);
    GT_MEMBER(float, f20, 0x20);
};

GT_STRUCT(Object_08C4636C_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08C4636C_1, 0x24)
    GT_MEMBER(float, m00, 0x0);
    GT_MEMBER(float, m01, 0x4);
    GT_MEMBER(float, m02, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, m12, 0x14);
    GT_MEMBER(float, m20, 0x18);
    GT_MEMBER(float, m21, 0x1c);
    GT_MEMBER(float, m22, 0x20);
};

GT_STRUCT(Object_08C467DC, 0x10) {
    GT_STRUCT_BEGIN(Object_08C467DC, 0x10)
    GT_MEMBER(float, matrix, 0x0);
    GT_MEMBER(u32, w1, 0x4);
    GT_MEMBER(u32, w2, 0x8);
    GT_MEMBER(u32, w3, 0xc);
};

GT_STRUCT(Object_08C46854, 0x10) {
    GT_STRUCT_BEGIN(Object_08C46854, 0x10)
    GT_MEMBER(u32, link, 0x4);
    GT_MEMBER(u32, node, 0x8);
    GT_MEMBER(Ptr<Object_08C46854_current>, fC, 0xc);
};

GT_STRUCT(Object_08C46854_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08C46854_1, 0xc)
    GT_MEMBER(u16, head, 0x0);
    GT_MEMBER(u16, tail, 0x2);
    GT_MEMBER(u32, count, 0x4);
    GT_MEMBER(Ptr<Object_08C46854_1_8>, f8, 0x8);
};

GT_STRUCT(Object_08C46854_1_8, 0x4) {
    GT_STRUCT_BEGIN(Object_08C46854_1_8, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C46854_2, 0x10) {
    GT_STRUCT_BEGIN(Object_08C46854_2, 0x10)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08C46854_2_8>, node, 0x8);
    GT_MEMBER(Ptr<Object_08C46854_current>, current, 0xc);
};

GT_STRUCT(Object_08C46854_2_8, 0x8) {
    GT_STRUCT_BEGIN(Object_08C46854_2_8, 0x8)
    GT_MEMBER(u16, f6, 0x6);
};

GT_STRUCT(Object_08C46854_current, 0x8) {
    GT_STRUCT_BEGIN(Object_08C46854_current, 0x8)
    GT_MEMBER(u16, next, 0x6);
};

GT_STRUCT(Object_08C468E4_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08C468E4_1, 0x24)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, m01, 0x4);
    GT_MEMBER(float, m02, 0x8);
    GT_MEMBER(float, m10, 0xc);
    GT_MEMBER(float, m11, 0x10);
    GT_MEMBER(float, m12, 0x14);
    GT_MEMBER(float, m20, 0x18);
    GT_MEMBER(float, m21, 0x1c);
    GT_MEMBER(float, f20, 0x20);
};

GT_STRUCT(Object_08C46CB0, 0x10) {
    GT_STRUCT_BEGIN(Object_08C46CB0, 0x10)
    GT_MEMBER(u32, link, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08C46CB0_current>, current, 0xc);
};

GT_STRUCT(Object_08C46CB0_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08C46CB0_1, 0xc)
    GT_MEMBER(s16, next, 0x0);
    GT_MEMBER(u16, index, 0x2);
    GT_MEMBER(u32, count, 0x4);
    GT_MEMBER(Ptr<Object_08B01B2C_table>, table, 0x8);
};

GT_STRUCT(Object_08C46CB0_2, 0x10) {
    GT_STRUCT_BEGIN(Object_08C46CB0_2, 0x10)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08C46CB0_2_8>, node, 0x8);
    GT_MEMBER(Ptr<Object_08C46CB0_current>, current, 0xc);
};

GT_STRUCT(Object_08C46CB0_2_8, 0x54) {
    GT_STRUCT_BEGIN(Object_08C46CB0_2_8, 0x54)
    GT_MEMBER(u16, f52, 0x52);
};

GT_STRUCT(Object_08C46CB0_current, 0x54) {
    GT_STRUCT_BEGIN(Object_08C46CB0_current, 0x54)
    GT_MEMBER(u16, next, 0x52);
};

GT_STRUCT(Object_08C46DA4, 0xf0) {
    GT_STRUCT_BEGIN(Object_08C46DA4, 0xf0)
    GT_MEMBER(u16, fEE, 0xee);
};

GT_STRUCT(Object_08C46DDC_1, 0x3) {
    GT_STRUCT_BEGIN(Object_08C46DDC_1, 0x3)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f2, 0x2);
};

GT_STRUCT(Object_08C49C28_from, 0x54) {
    GT_STRUCT_BEGIN(Object_08C49C28_from, 0x54)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C46E38_1, 0x54) {
    GT_STRUCT_BEGIN(Object_08C46E38_1, 0x54)
    GT_MEMBER(Object_08C49C28_from[1], f0, 0x0);
};

GT_STRUCT(Object_08C46F94_1_50, 0x54) {
    GT_STRUCT_BEGIN(Object_08C46F94_1_50, 0x54)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C46F94_1, 0xa4) {
    GT_STRUCT_BEGIN(Object_08C46F94_1, 0xa4)
    GT_MEMBER(Ptr<Object_08B01680_1>, f0, 0x0);
    GT_MEMBER(Object_08C46F94_1_50[1], f50, 0x50);
};

GT_STRUCT(Object_08C470A4, 0x6) {
    GT_STRUCT_BEGIN(Object_08C470A4, 0x6)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u16, f4, 0x4);
};

GT_STRUCT(Object_08C470B4, 0x6) {
    GT_STRUCT_BEGIN(Object_08C470B4, 0x6)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u16, f4, 0x4);
};

GT_STRUCT(Object_08C470F4, 0x8) {
    GT_STRUCT_BEGIN(Object_08C470F4, 0x8)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(u16, f6, 0x6);
};

GT_STRUCT(Object_08C47150_1, 0x5) {
    GT_STRUCT_BEGIN(Object_08C47150_1, 0x5)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_08C471AC_1, 0x5) {
    GT_STRUCT_BEGIN(Object_08C471AC_1, 0x5)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_08C47468_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C47468_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C47728, 0xc) {
    GT_STRUCT_BEGIN(Object_08C47728, 0xc)
    GT_MEMBER(Ptr<Object_08C470A4>, begin, 0x0);
    GT_MEMBER(Ptr<Object_08C47728_end>, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_08C47728_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C47728_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u16, f4, 0x4);
};

GT_STRUCT(Object_08C47728_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C47728_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u16, f4, 0x4);
};

GT_STRUCT(Object_08C47728_destination, 0x6) {
    GT_STRUCT_BEGIN(Object_08C47728_destination, 0x6)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u16, f4, 0x4);
};

GT_STRUCT(Object_08C47728_end, 0x6) {
    GT_STRUCT_BEGIN(Object_08C47728_end, 0x6)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u16, f4, 0x4);
};

GT_STRUCT(Object_08C47728_last, 0x6) {
    GT_STRUCT_BEGIN(Object_08C47728_last, 0x6)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u16, f4, 0x4);
};

GT_STRUCT(Object_08C47728_middle, 0xc) {
    GT_STRUCT_BEGIN(Object_08C47728_middle, 0xc)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(Object_08C470A4, f6, 0x6);
};

GT_STRUCT(Object_08C47924_slot, 0xa8) {
    GT_STRUCT_BEGIN(Object_08C47924_slot, 0xa8)
    GT_MEMBER(Object_08B014BC_1, f54, 0x54);
};

GT_STRUCT(Object_08C47C08, 0xc) {
    GT_STRUCT_BEGIN(Object_08C47C08, 0xc)
    GT_MEMBER(Ptr<Object_08C470F4>, begin, 0x0);
    GT_MEMBER(u32, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_08C47C08_first_slot, 0x10) {
    GT_STRUCT_BEGIN(Object_08C47C08_first_slot, 0x10)
    GT_MEMBER(Object_08C470F4, f8, 0x8);
};

GT_STRUCT(Object_08C47DFC, 0x10) {
    GT_STRUCT_BEGIN(Object_08C47DFC, 0x10)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, element, 0x8);
    GT_MEMBER(Ptr<Object_08C47DFC_end>, end, 0xc);
};

GT_STRUCT(Object_08C47DFC_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08C47DFC_1, 0xc)
    GT_MEMBER(s16, index, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u32, count, 0x4);
    GT_MEMBER(Ptr<Object_08B020EC_table_pointer>, table_pointer, 0x8);
};

GT_STRUCT(Object_08C47DFC_2, 0x10) {
    GT_STRUCT_BEGIN(Object_08C47DFC_2, 0x10)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08C47DFC_source>, source, 0x8);
    GT_MEMBER(Ptr<Object_08C47DFC_end>, end, 0xc);
};

GT_STRUCT(Object_08C47DFC_end, 0x6) {
    GT_STRUCT_BEGIN(Object_08C47DFC_end, 0x6)
    GT_MEMBER(u16, next, 0x4);
};

GT_STRUCT(Object_08C47DFC_source, 0x6) {
    GT_STRUCT_BEGIN(Object_08C47DFC_source, 0x6)
    GT_MEMBER(s16, f4, 0x4);
};

GT_STRUCT(Object_08C47EA4_1, 0x2) {
    GT_STRUCT_BEGIN(Object_08C47EA4_1, 0x2)
    GT_MEMBER(u16, index, 0x0);
};

GT_STRUCT(Object_08C47EA4_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C47EA4_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C48004, 0x10) {
    GT_STRUCT_BEGIN(Object_08C48004, 0x10)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u32, next, 0x4);
    GT_MEMBER(u32, slot, 0x8);
    GT_MEMBER(Ptr<Object_08C46DA4>, node, 0xc);
};

GT_STRUCT(Object_08C48004_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08C48004_1, 0xc)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u32, free_count, 0x4);
    GT_MEMBER(Ptr<Object_08C48004_1_8>, base, 0x8);
};

GT_STRUCT(Object_08C48004_1_8, 0x4) {
    GT_STRUCT_BEGIN(Object_08C48004_1_8, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C48004_2, 0x10) {
    GT_STRUCT_BEGIN(Object_08C48004_2, 0x10)
    GT_MEMBER(u8, kind, 0x0);
    GT_MEMBER(u32, next, 0x4);
    GT_MEMBER(Ptr<Object_08AFD524>, callback, 0x8);
    GT_MEMBER(Ptr<Object_08C46DA4>, node, 0xc);
};

GT_STRUCT(Object_08C48120, 0x10) {
    GT_STRUCT_BEGIN(Object_08C48120, 0x10)
    GT_MEMBER(u32, kept, 0x4);
    GT_MEMBER(u32, element, 0x8);
    GT_MEMBER(Ptr<Object_08C48120_second>, fC, 0xc);
};

GT_STRUCT(Object_08C48120_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08C48120_1, 0xc)
    GT_MEMBER(s16, index, 0x0);
    GT_MEMBER(s16, position, 0x2);
    GT_MEMBER(u32, count, 0x4);
    GT_MEMBER(Ptr<Object_08B02938_table>, table, 0x8);
};

GT_STRUCT(Object_08C48120_2, 0x10) {
    GT_STRUCT_BEGIN(Object_08C48120_2, 0x10)
    GT_MEMBER(u32, kept, 0x4);
    GT_MEMBER(Ptr<Object_08C48120_entry>, entry, 0x8);
    GT_MEMBER(Ptr<Object_08C48120_second>, fC, 0xc);
};

GT_STRUCT(Object_08C48120_entry, 0xea) {
    GT_STRUCT_BEGIN(Object_08C48120_entry, 0xea)
    GT_MEMBER(u16, fE8, 0xe8);
};

GT_STRUCT(Object_08C48120_second, 0xea) {
    GT_STRUCT_BEGIN(Object_08C48120_second, 0xea)
    GT_MEMBER(u16, index, 0xe8);
};

GT_STRUCT(Object_08C48488_inserted, 0x1e0) {
    GT_STRUCT_BEGIN(Object_08C48488_inserted, 0x1e0)
    GT_MEMBER(Object_08AFD524, fF0, 0xf0);
};

GT_STRUCT(Object_08C48CDC, 0x10) {
    GT_STRUCT_BEGIN(Object_08C48CDC, 0x10)
    GT_MEMBER(Ptr<Object_08C48CDC_4>, f4, 0x4);
    GT_MEMBER(u32, index, 0x8);
    GT_MEMBER(Ptr<Object_08C46DA4>, member_slot, 0xc);
};

GT_STRUCT(Object_08C48CDC_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08C48CDC_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08C46DA4>, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C48CDC_2, 0x10) {
    GT_STRUCT_BEGIN(Object_08C48CDC_2, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08C46DA4>, fC, 0xc);
};

GT_STRUCT(Object_08C48CDC_4, 0x4) {
    GT_STRUCT_BEGIN(Object_08C48CDC_4, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C48EC4_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08C48EC4_1, 0x10)
    GT_MEMBER(u32, zero_value, 0x0);
    GT_MEMBER(u32, one_value, 0x4);
    GT_MEMBER(u32, two_value, 0x8);
    GT_MEMBER(u32, three_value, 0xc);
};

GT_STRUCT(Object_08C48FC4_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C48FC4_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08C48FC4_table_base>, f4, 0x4);
};

GT_STRUCT(Object_08C48FC4_ours_at_, 0x9c) {
    GT_STRUCT_BEGIN(Object_08C48FC4_ours_at_, 0x9c)
    GT_MEMBER(float, key, 0x98);
};

GT_STRUCT(Object_08C48FC4_table_base, 0x4) {
    GT_STRUCT_BEGIN(Object_08C48FC4_table_base, 0x4)
    GT_MEMBER(u32, table, 0x0);
};

GT_STRUCT(Object_08C48FC4_theirs_at_, 0x9c) {
    GT_STRUCT_BEGIN(Object_08C48FC4_theirs_at_, 0x9c)
    GT_MEMBER(float, key, 0x98);
};

GT_STRUCT(Object_08C49038_cursor, 0x2) {
    GT_STRUCT_BEGIN(Object_08C49038_cursor, 0x2)
    GT_MEMBER(u16[1], index, 0x0);
};

GT_STRUCT(Object_08C49038, 0x74) {
    GT_STRUCT_BEGIN(Object_08C49038, 0x74)
    GT_MEMBER(s16[1], front_key, 0x0);
    GT_MEMBER(Object_08C49038_cursor, cursor, 0x2);
    GT_MEMBER(Object_08C46E38_1, f20, 0x20);
};

GT_STRUCT(Object_08C49038_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C49038_2, 0x8)
    GT_MEMBER(u32, column, 0x0);
    GT_MEMBER(Ptr<Object_08C49038_table>, table, 0x4);
};

GT_STRUCT(Object_08C49038_table, 0x4) {
    GT_STRUCT_BEGIN(Object_08C49038_table, 0x4)
    GT_MEMBER(u32, records, 0x0);
};

GT_STRUCT(Object_08C49140_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C49140_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C491E4_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08C491E4_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08C491E4_table_holder>, table_holder, 0x4);
};

GT_STRUCT(Object_08C491E4_table_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_08C491E4_table_holder, 0x4)
    GT_MEMBER(u32, table, 0x0);
};

GT_STRUCT(Object_08C4929C_4, 0x8) {
    GT_STRUCT_BEGIN(Object_08C4929C_4, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08C4929C_table>, table, 0x4);
};

GT_STRUCT(Object_08C4929C_table, 0x4) {
    GT_STRUCT_BEGIN(Object_08C4929C_table, 0x4)
    GT_MEMBER(u32, records, 0x0);
};

GT_STRUCT(Object_08C4935C_4, 0x8) {
    GT_STRUCT_BEGIN(Object_08C4935C_4, 0x8)
    GT_MEMBER(u32, column, 0x0);
    GT_MEMBER(Ptr<Object_08C4935C_table>, f4, 0x4);
};

GT_STRUCT(Object_08C4935C_table, 0x4) {
    GT_STRUCT_BEGIN(Object_08C4935C_table, 0x4)
    GT_MEMBER(u32, rows, 0x0);
};

GT_STRUCT(Object_08C49480_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C49480_2, 0x8)
    GT_MEMBER(u32, column, 0x0);
    GT_MEMBER(u32, table, 0x4);
};

GT_STRUCT(Object_08C49524_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08C49524_3, 0x8)
    GT_MEMBER(u32, column, 0x0);
    GT_MEMBER(Ptr<Object_08C49524_table>, table, 0x4);
};

GT_STRUCT(Object_08C49524_table, 0x4) {
    GT_STRUCT_BEGIN(Object_08C49524_table, 0x4)
    GT_MEMBER(u32, rows, 0x0);
};

GT_STRUCT(Object_08C496A4_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08C496A4_3, 0x8)
    GT_MEMBER(u32, column, 0x0);
    GT_MEMBER(Ptr<Object_08C496A4_object>, f4, 0x4);
};

GT_STRUCT(Object_08C496A4_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C496A4_object, 0x4)
    GT_MEMBER(u32, base, 0x0);
};

GT_STRUCT(Object_08C4B568_result, 0x18) {
    GT_STRUCT_BEGIN(Object_08C4B568_result, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C498C4, 0x18) {
    GT_STRUCT_BEGIN(Object_08C498C4, 0x18)
    GT_MEMBER(Object_08C4B568_result[1], f0, 0x0);
};

GT_STRUCT(Object_08C498C4_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08C498C4_1, 0x18)
    GT_MEMBER(u32[6], f0, 0x0);
};

GT_STRUCT(Object_08C49B00_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C49B00_1, 0x8)
    GT_MEMBER(s16, target, 0x2);
    GT_MEMBER(s16, f4, 0x4);
    GT_MEMBER(s16, next_node, 0x6);
};

GT_STRUCT(Object_08C49C28_1, 0x54) {
    GT_STRUCT_BEGIN(Object_08C49C28_1, 0x54)
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(u8, f51, 0x51);
    GT_MEMBER(u16, index, 0x52);
};

GT_STRUCT(Object_08C49E50, 0x54) {
    GT_STRUCT_BEGIN(Object_08C49E50, 0x54)
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_08C49E50_2, 0x54) {
    GT_STRUCT_BEGIN(Object_08C49E50_2, 0x54)
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_08C49EC8, 0x8) {
    GT_STRUCT_BEGIN(Object_08C49EC8, 0x8)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(u16, f6, 0x6);
};

GT_STRUCT(Object_08C49EC8_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C49EC8_2, 0x8)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(u16, f6, 0x6);
};

GT_STRUCT(Object_08C49F24, 0x6) {
    GT_STRUCT_BEGIN(Object_08C49F24, 0x6)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u16, f4, 0x4);
};

GT_STRUCT(Object_08C49F24_2, 0x6) {
    GT_STRUCT_BEGIN(Object_08C49F24_2, 0x6)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u16, f4, 0x4);
};

GT_STRUCT(Object_08C4A4AC, 0xc) {
    GT_STRUCT_BEGIN(Object_08C4A4AC, 0xc)
    GT_MEMBER(u32, begin, 0x0);
    GT_MEMBER(u32, end, 0x4);
    GT_MEMBER(u32, capacity_end, 0x8);
};

GT_STRUCT(Object_08C4A594, 0xc) {
    GT_STRUCT_BEGIN(Object_08C4A594, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C4ACC0, 0x8) {
    GT_STRUCT_BEGIN(Object_08C4ACC0, 0x8)
    GT_MEMBER(Ptr<Vector3>, f0, 0x0);
    GT_MEMBER(Ptr<Vector3>, f4, 0x4);
};

GT_STRUCT(Object_08C4ACC8, 0x8) {
    GT_STRUCT_BEGIN(Object_08C4ACC8, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C4AD60, 0x4) {
    GT_STRUCT_BEGIN(Object_08C4AD60, 0x4)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_08C4AD60_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C4AD60_2, 0x4)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_08C4AD94, 0x18) {
    GT_STRUCT_BEGIN(Object_08C4AD94, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C4AD94_2, 0x18) {
    GT_STRUCT_BEGIN(Object_08C4AD94_2, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C4ADF0, 0x4) {
    GT_STRUCT_BEGIN(Object_08C4ADF0, 0x4)
    GT_MEMBER(u16, low, 0x0);
    GT_MEMBER(u16, high, 0x2);
};

GT_STRUCT(Object_08C4ADF0_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C4ADF0_2, 0x4)
    GT_MEMBER(u16, low, 0x0);
    GT_MEMBER(u16, high, 0x2);
};

GT_STRUCT(Object_08C4AF5C, 0x18) {
    GT_STRUCT_BEGIN(Object_08C4AF5C, 0x18)
    GT_MEMBER(Object_08C498C4_1[1], records, 0x0);
};

GT_STRUCT(Object_08C4AF5C_2, 0x18) {
    GT_STRUCT_BEGIN(Object_08C4AF5C_2, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C4AFB4_2, 0x18) {
    GT_STRUCT_BEGIN(Object_08C4AFB4_2, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C4B014, 0x4) {
    GT_STRUCT_BEGIN(Object_08C4B014, 0x4)
    GT_MEMBER(u16, first_half, 0x0);
    GT_MEMBER(u16, second_half, 0x2);
};

GT_STRUCT(Object_08C4B014_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C4B014_2, 0x4)
    GT_MEMBER(u16, answer, 0x0);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_08C4B040, 0x4) {
    GT_STRUCT_BEGIN(Object_08C4B040, 0x4)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_08C4B078_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08C4B078_0, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C4B078, 0x70) {
    GT_STRUCT_BEGIN(Object_08C4B078, 0x70)
    GT_MEMBER(Object_08C4B078_0[7], f0, 0x0);
};

GT_STRUCT(Object_08C4B078_2_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08C4B078_2_0, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C4B078_2, 0x70) {
    GT_STRUCT_BEGIN(Object_08C4B078_2, 0x70)
    GT_MEMBER(Object_08C4B078_2_0[7], f0, 0x0);
};

GT_STRUCT(Object_08C4B164, 0x4) {
    GT_STRUCT_BEGIN(Object_08C4B164, 0x4)
    GT_MEMBER(u16, first_half, 0x0);
    GT_MEMBER(u16, second_half, 0x2);
};

GT_STRUCT(Object_08C4B20C, 0x4) {
    GT_STRUCT_BEGIN(Object_08C4B20C, 0x4)
    GT_MEMBER(u16, low, 0x0);
    GT_MEMBER(u16, high, 0x2);
};

GT_STRUCT(Object_08C4B20C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C4B20C_2, 0x4)
    GT_MEMBER(u16, low, 0x0);
    GT_MEMBER(u16, high, 0x2);
};

GT_STRUCT(Object_08C4B23C, 0x4) {
    GT_STRUCT_BEGIN(Object_08C4B23C, 0x4)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_08C4B42C, 0x18) {
    GT_STRUCT_BEGIN(Object_08C4B42C, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C4BB10_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08C4BB10_3, 0x4)
    GT_MEMBER(u8, low_byte, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
};

GT_STRUCT(Object_08C4BB10_source, 0x4) {
    GT_STRUCT_BEGIN(Object_08C4BB10_source, 0x4)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_08C4C6A4_1, 0xa448) {
    GT_STRUCT_BEGIN(Object_08C4C6A4_1, 0xa448)
    GT_MEMBER(Object_08B088AC, held_object, 0x100);
    GT_MEMBER(Object_08B2F1EC, f120, 0x120);
    GT_MEMBER(Object_08B08450, f9770, 0x9770);
};

GT_STRUCT(Object_08C4C920, 0x1c) {
    GT_STRUCT_BEGIN(Object_08C4C920, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, base_address, 0x4);
    GT_MEMBER(u32, area_size, 0x8);
    GT_MEMBER(u32, entry_size, 0xc);
    GT_MEMBER(Ptr<Object_08C4C964_after>, free_list_head, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08C4C964_after, 0x4) {
    GT_STRUCT_BEGIN(Object_08C4C964_after, 0x4)
    GT_MEMBER(Ptr<Object_08C4C964_after>, f0, 0x0);
};

GT_STRUCT(Object_08C4CADC_node, 0x8) {
    GT_STRUCT_BEGIN(Object_08C4CADC_node, 0x8)
    GT_MEMBER(Ptr<Object_08C4CADC_node>, next, 0x0);
    GT_MEMBER(Ptr<Object_08C4CADC_table>, table, 0x4);
};

GT_STRUCT(Object_08C4CADC_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08C4CADC_table, 0xc)
    GT_MEMBER(u32, function, 0x8);
};

GT_STRUCT(Object_08C4CB24_node, 0x8) {
    GT_STRUCT_BEGIN(Object_08C4CB24_node, 0x8)
    GT_MEMBER(Ptr<Object_08C4CB24_node>, next, 0x0);
    GT_MEMBER(Ptr<Object_08C4CB24_table>, f4, 0x4);
};

GT_STRUCT(Object_08C4CB24_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08C4CB24_table, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C4CB6C, 0xc) {
    GT_STRUCT_BEGIN(Object_08C4CB6C, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08C4CB8C_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08C4CB8C_1, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C4CB9C_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08C4CB9C_1, 0xc)
    GT_MEMBER(u32, reference_count, 0x8);
};

GT_STRUCT(Object_08C4CBC4_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C4CBC4_1, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08C4CBC4_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C4CBC4_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08C4CD2C, 0xc) {
    GT_STRUCT_BEGIN(Object_08C4CD2C, 0xc)
    GT_MEMBER(Ptr<u8>, tail, 0x4);
    GT_MEMBER(Ptr<Object_08C4CD2C_level1>, level1, 0x8);
};

GT_STRUCT(Object_08C4CD2C_level1, 0xc) {
    GT_STRUCT_BEGIN(Object_08C4CD2C_level1, 0xc)
    GT_MEMBER(Ptr<Object_08C4CD2C_level2>, f8, 0x8);
};

GT_STRUCT(Object_08C4CD2C_level2, 0xc) {
    GT_STRUCT_BEGIN(Object_08C4CD2C_level2, 0xc)
    GT_MEMBER(Ptr<Object_08C4CD2C_level3>, level3, 0x8);
};

GT_STRUCT(Object_08C4CD2C_level3, 0xc) {
    GT_STRUCT_BEGIN(Object_08C4CD2C_level3, 0xc)
    GT_MEMBER(Ptr<Object_08C4CD2C_level4>, level4, 0x8);
};

GT_STRUCT(Object_08C4CD2C_level4, 0xc) {
    GT_STRUCT_BEGIN(Object_08C4CD2C_level4, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C4CD2C_node_emit, 0x8) {
    GT_STRUCT_BEGIN(Object_08C4CD2C_node_emit, 0x8)
    GT_MEMBER(Ptr<u8>, f4, 0x4);
};

GT_STRUCT(Object_08C4CF7C, 0x10) {
    GT_STRUCT_BEGIN(Object_08C4CF7C, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, low, 0x8);
    GT_MEMBER(u32, high, 0xc);
};

GT_STRUCT(Object_08C4D0D0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C4D0D0_1, 0x4)
    GT_MEMBER(Ptr<Object_08C4CF7C>, held_object, 0x0);
};

GT_STRUCT(Object_08C4D0D0_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C4D0D0_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C4D290_object, 0xc) {
    GT_STRUCT_BEGIN(Object_08C4D290_object, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C4D2E4_data, 0x8) {
    GT_STRUCT_BEGIN(Object_08C4D2E4_data, 0x8)
    GT_MEMBER(float, low_word, 0x0);
    GT_MEMBER(u32, high_word, 0x4);
};

GT_STRUCT(Object_08C4D4EC_slot, 0x8) {
    GT_STRUCT_BEGIN(Object_08C4D4EC_slot, 0x8)
    GT_MEMBER(float, low_word, 0x0);
    GT_MEMBER(u32, high_word, 0x4);
};

GT_STRUCT(Object_08C4D7D4_target_v10, 0x8) {
    GT_STRUCT_BEGIN(Object_08C4D7D4_target_v10, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C4D7D4_target_v2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C4D7D4_target_v2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C4D7D4_target_v7, 0x4) {
    GT_STRUCT_BEGIN(Object_08C4D7D4_target_v7, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C4D7D4_target_v8, 0x4) {
    GT_STRUCT_BEGIN(Object_08C4D7D4_target_v8, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C4D7D4_target_v9, 0x8) {
    GT_STRUCT_BEGIN(Object_08C4D7D4_target_v9, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C4DA5C_destination, 0x8) {
    GT_STRUCT_BEGIN(Object_08C4DA5C_destination, 0x8)
    GT_MEMBER(u32, low_word, 0x0);
    GT_MEMBER(u32, high_word, 0x4);
};

GT_STRUCT(Object_08C4DA5C_target_v2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C4DA5C_target_v2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C4DC48_value, 0x8) {
    GT_STRUCT_BEGIN(Object_08C4DC48_value, 0x8)
    GT_MEMBER(float, low_word, 0x0);
    GT_MEMBER(u32, high_word, 0x4);
};

GT_STRUCT(Object_08C4DF20_payload, 0x8) {
    GT_STRUCT_BEGIN(Object_08C4DF20_payload, 0x8)
    GT_MEMBER(float, low_word, 0x0);
    GT_MEMBER(u32, high_word, 0x4);
};

GT_STRUCT(Object_08C4E244_data_v10, 0x4) {
    GT_STRUCT_BEGIN(Object_08C4E244_data_v10, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C4E244_data_v11, 0x4) {
    GT_STRUCT_BEGIN(Object_08C4E244_data_v11, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C4E244_data_v12, 0x4) {
    GT_STRUCT_BEGIN(Object_08C4E244_data_v12, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C4E244_data_v2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C4E244_data_v2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C4E244_data_v9, 0x4) {
    GT_STRUCT_BEGIN(Object_08C4E244_data_v9, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C4E448_payload, 0x8) {
    GT_STRUCT_BEGIN(Object_08C4E448_payload, 0x8)
    GT_MEMBER(float, low_word, 0x0);
    GT_MEMBER(u32, high_word, 0x4);
};

GT_STRUCT(Object_08C4E6B0, 0x4) {
    GT_STRUCT_BEGIN(Object_08C4E6B0, 0x4)
    GT_MEMBER(Ptr<Object_08C4E6B0_held>, held_object, 0x0);
};

GT_STRUCT(Object_08C4E6B0_held, 0x0) {
    GT_STRUCT_BEGIN(Object_08C4E6B0_held, 0x0)
};

GT_STRUCT(Object_08C4E810, 0x10) {
    GT_STRUCT_BEGIN(Object_08C4E810, 0x10)
    GT_MEMBER(Ptr<Object_08B1A17C_table>, method_table, 0x0);
    GT_MEMBER(u32, use_count, 0x4);
    GT_MEMBER(u32, weak_count, 0x8);
    GT_MEMBER(Ptr<Object_08B1A088>, owned_object, 0xc);
};

GT_STRUCT(Object_08C4E874, 0x18) {
    GT_STRUCT_BEGIN(Object_08C4E874, 0x18)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08C4E874_1>, subtree, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C4E874_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08C4E874_1, 0x18)
    GT_MEMBER(Ptr<Object_08C4E874_1>, next, 0x8);
    GT_MEMBER(Ptr<Object_08C4E874_1>, child, 0xc);
    GT_MEMBER(u32, first_text_id, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C4E950, 0x24) {
    GT_STRUCT_BEGIN(Object_08C4E950, 0x24)
    GT_MEMBER(Object_08B5F174, header, 0x4);
};

GT_STRUCT(Object_08C4E950_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C4E950_1, 0x4)
    GT_MEMBER(Ptr<Object_08838DA8_1>, key, 0x0);
};

GT_STRUCT(Object_08C4EA54_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08C4EA54_3, 0x4)
    GT_MEMBER(u32, key, 0x0);
};

GT_STRUCT(Object_08C4EF88, 0x24) {
    GT_STRUCT_BEGIN(Object_08C4EF88, 0x24)
    GT_MEMBER(Object_08B5F174, tree_header, 0x4);
};

GT_STRUCT(Object_08C4EF88_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C4EF88_1, 0x4)
    GT_MEMBER(Ptr<Object_08838DA8_1>, f0, 0x0);
};

GT_STRUCT(Object_08C4EF88_shorter_at_, 0x4) {
    GT_STRUCT_BEGIN(Object_08C4EF88_shorter_at_, 0x4)
    GT_MEMBER(u32, shorter_length, 0x0);
};

GT_STRUCT(Object_08C4F068, 0xc) {
    GT_STRUCT_BEGIN(Object_08C4F068, 0xc)
    GT_MEMBER(u32, left_value, 0x8);
};

GT_STRUCT(Object_08C4F068_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08C4F068_1, 0xc)
    GT_MEMBER(u32, right_value, 0x8);
};

GT_STRUCT(Object_08C4F07C, 0xa) {
    GT_STRUCT_BEGIN(Object_08C4F07C, 0xa)
    GT_MEMBER(u16, f8, 0x8);
};

GT_STRUCT(Object_08C4F08C, 0xc) {
    GT_STRUCT_BEGIN(Object_08C4F08C, 0xc)
    GT_MEMBER(u16, fA, 0xa);
};

GT_STRUCT(Object_08C4F094, 0xc) {
    GT_STRUCT_BEGIN(Object_08C4F094, 0xc)
    GT_MEMBER(u16, fA, 0xa);
};

GT_STRUCT(Object_08C4F094_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08C4F094_1, 0xc)
    GT_MEMBER(u16, fA, 0xa);
};

GT_STRUCT(Object_08C4F0A8, 0xa) {
    GT_STRUCT_BEGIN(Object_08C4F0A8, 0xa)
    GT_MEMBER(u16, f8, 0x8);
};

GT_STRUCT(Object_08C4F0A8_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08C4F0A8_1, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C4F134, 0x8) {
    GT_STRUCT_BEGIN(Object_08C4F134, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C4F1B4, 0x18) {
    GT_STRUCT_BEGIN(Object_08C4F1B4, 0x18)
    GT_MEMBER(Ptr<Object_08C4F1B4_0>, method_table, 0x0);
    GT_MEMBER(u32, reference_count, 0x4);
    GT_MEMBER(Object_08B38E74_vector, f8, 0x8);
    GT_MEMBER(u8, f14, 0x14);
};

GT_STRUCT(Object_08C4F1B4_0, 0x8) {
    GT_STRUCT_BEGIN(Object_08C4F1B4_0, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C4F218, 0x10) {
    GT_STRUCT_BEGIN(Object_08C4F218, 0x10)
    GT_MEMBER(u32, answer, 0x0);
    GT_MEMBER(u8[1], f8, 0x8);
};

GT_STRUCT(Object_08C4F32C, 0xc) {
    GT_STRUCT_BEGIN(Object_08C4F32C, 0xc)
    GT_MEMBER(Ptr<Object_08C4F218>, begin, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C4F420, 0xc) {
    GT_STRUCT_BEGIN(Object_08C4F420, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C4F420_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08C4F420_1, 0x18)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08A4DF6C, f14, 0x14);
};

GT_STRUCT(Object_08C4F48C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C4F48C_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C4F48C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C4F48C_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C4F62C, 0xc) {
    GT_STRUCT_BEGIN(Object_08C4F62C, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C4F62C_2, 0xc) {
    GT_STRUCT_BEGIN(Object_08C4F62C_2, 0xc)
    GT_MEMBER(Ptr<Object_08C4F48C_1>, f4, 0x4);
    GT_MEMBER(u32, end, 0x8);
};

GT_STRUCT(Object_08C4F694, 0x10) {
    GT_STRUCT_BEGIN(Object_08C4F694, 0x10)
    GT_MEMBER(Ptr<Object_08C4F694_a>, begin, 0x8);
    GT_MEMBER(u32, end, 0xc);
};

GT_STRUCT(Object_08C4F694_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08C4F694_1, 0x10)
    GT_MEMBER(Ptr<Object_08C4F694_b>, begin, 0x8);
    GT_MEMBER(u32, end, 0xc);
};

GT_STRUCT(Object_08C4F694_a, 0x8) {
    GT_STRUCT_BEGIN(Object_08C4F694_a, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C4F694_b, 0x8) {
    GT_STRUCT_BEGIN(Object_08C4F694_b, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C4F70C, 0x18) {
    GT_STRUCT_BEGIN(Object_08C4F70C, 0x18)
    GT_MEMBER(Ptr<Object_08C4F70C_range>, range_begin, 0x8);
    GT_MEMBER(u32, range_end, 0xc);
    GT_MEMBER(u8, inverted, 0x14);
};

GT_STRUCT(Object_08C4F70C_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08C4F70C_1, 0x18)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08A4DF6C, f14, 0x14);
};

GT_STRUCT(Object_08C4F70C_range, 0x8) {
    GT_STRUCT_BEGIN(Object_08C4F70C_range, 0x8)
    GT_MEMBER(s32, lower_bound, 0x0);
    GT_MEMBER(s32, upper_bound, 0x4);
};

GT_STRUCT(Object_08C4F79C, 0xc) {
    GT_STRUCT_BEGIN(Object_08C4F79C, 0xc)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C4F79C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C4F79C_1, 0x8)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C4F94C, 0x18) {
    GT_STRUCT_BEGIN(Object_08C4F94C, 0x18)
    GT_MEMBER(Object_08C4F79C_1, ranges, 0x8);
    GT_MEMBER(u8, inverted, 0x14);
};

GT_STRUCT(Object_08C4FD6C_4, 0x8) {
    GT_STRUCT_BEGIN(Object_08C4FD6C_4, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, span, 0x4);
};

}  // namespace gt::game
