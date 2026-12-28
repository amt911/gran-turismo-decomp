// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_089A01F8, 0x134) {
    GT_STRUCT_BEGIN(Object_089A01F8, 0x134)
    GT_MEMBER(u32, f128, 0x128);
    GT_MEMBER(u32, f130, 0x130);
};

GT_STRUCT(Object_089A01F8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089A01F8_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089A02AC, 0x130) {
    GT_STRUCT_BEGIN(Object_089A02AC, 0x130)
    GT_MEMBER(u32, f124, 0x124);
    GT_MEMBER(u32, f12C, 0x12c);
};

GT_STRUCT(Object_089A02AC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089A02AC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089A04A0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089A04A0_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089A0558_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089A0558_1, 0x4)
    GT_MEMBER(Ptr<Object_089A0558_vtable>, f0, 0x0);
};

GT_STRUCT(Object_089A0558_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_089A0558_vtable, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089A0610_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089A0610_1, 0x4)
    GT_MEMBER(Ptr<Object_089A0610_table>, f0, 0x0);
};

GT_STRUCT(Object_089A0610_table, 0xc) {
    GT_STRUCT_BEGIN(Object_089A0610_table, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089A0710, 0xb8) {
    GT_STRUCT_BEGIN(Object_089A0710, 0xb8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f7C, 0x7c);
    GT_MEMBER(u8, f8C, 0x8c);
    GT_MEMBER(u32, fA4, 0xa4);
    GT_MEMBER(Object_08BE5A78, fA8, 0xa8);
    GT_MEMBER(Ptr<Object_089A0E24_target>, fB4, 0xb4);
};

GT_STRUCT(Object_089A0738_1, 0xc) {
    GT_STRUCT_BEGIN(Object_089A0738_1, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089A0738_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089A0738_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089A0738_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_089A0738_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089A0774_0, 0x4) {
    GT_STRUCT_BEGIN(Object_089A0774_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089A0774_1, 0xc) {
    GT_STRUCT_BEGIN(Object_089A0774_1, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089A0774_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089A0774_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089A0774_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_089A0774_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089A0980_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089A0980_object, 0x4)
    GT_MEMBER(Ptr<Object_089A0980_table>, f0, 0x0);
};

GT_STRUCT(Object_089A0980_result, 0x4) {
    GT_STRUCT_BEGIN(Object_089A0980_result, 0x4)
    GT_MEMBER(Ptr<Object_089A0980_resultTable>, f0, 0x0);
};

GT_STRUCT(Object_089A0980_resultTable, 0x28) {
    GT_STRUCT_BEGIN(Object_089A0980_resultTable, 0x28)
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_089A0980_table, 0x28) {
    GT_STRUCT_BEGIN(Object_089A0980_table, 0x28)
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_089A0A40, 0xac) {
    GT_STRUCT_BEGIN(Object_089A0A40, 0xac)
    GT_MEMBER(Ptr<Object_089A0A40_0>, f0, 0x0);
    GT_MEMBER(u32, fA8, 0xa8);
};

GT_STRUCT(Object_089A0A40_0, 0x1cc) {
    GT_STRUCT_BEGIN(Object_089A0A40_0, 0x1cc)
    GT_MEMBER(u32, f1C8, 0x1c8);
};

GT_STRUCT(Object_089A0AB4, 0xac) {
    GT_STRUCT_BEGIN(Object_089A0AB4, 0xac)
    GT_MEMBER(Ptr<Object_089A0AB4_0>, f0, 0x0);
    GT_MEMBER(u32, fA8, 0xa8);
};

GT_STRUCT(Object_089A0AB4_0, 0x1cc) {
    GT_STRUCT_BEGIN(Object_089A0AB4_0, 0x1cc)
    GT_MEMBER(u32, f1C8, 0x1c8);
};

GT_STRUCT(Object_089A0B98, 0xac) {
    GT_STRUCT_BEGIN(Object_089A0B98, 0xac)
    GT_MEMBER(Ptr<Object_089A0B98_table>, fA8, 0xa8);
};

GT_STRUCT(Object_089A0B98_table, 0x28) {
    GT_STRUCT_BEGIN(Object_089A0B98_table, 0x28)
    GT_MEMBER(float, f20, 0x20);
};

GT_STRUCT(Object_089A0BB4, 0xac) {
    GT_STRUCT_BEGIN(Object_089A0BB4, 0xac)
    GT_MEMBER(Ptr<Object_089A0BB4_table>, fA8, 0xa8);
};

GT_STRUCT(Object_089A0BB4_table, 0x28) {
    GT_STRUCT_BEGIN(Object_089A0BB4_table, 0x28)
    GT_MEMBER(float, f24, 0x24);
};

GT_STRUCT(Object_089A0C3C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089A0C3C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089A0E24_target, 0x4) {
    GT_STRUCT_BEGIN(Object_089A0E24_target, 0x4)
    GT_MEMBER(Ptr<Object_089A0E24_target_0>, f0, 0x0);
};

GT_STRUCT(Object_089A0E24_target_0, 0x40) {
    GT_STRUCT_BEGIN(Object_089A0E24_target_0, 0x40)
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_089A1584_answer, 0x18) {
    GT_STRUCT_BEGIN(Object_089A1584_answer, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089A1628_record, 0x18) {
    GT_STRUCT_BEGIN(Object_089A1628_record, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089A16CC, 0x8) {
    GT_STRUCT_BEGIN(Object_089A16CC, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089A1990_list, 0x8) {
    GT_STRUCT_BEGIN(Object_089A1990_list, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089A1990, 0xb0) {
    GT_STRUCT_BEGIN(Object_089A1990, 0xb0)
    GT_MEMBER(Object_089A1990_list, fA8, 0xa8);
};

GT_STRUCT(Object_089A1990_1, 0x0) {
    GT_STRUCT_BEGIN(Object_089A1990_1, 0x0)
};

GT_STRUCT(Object_089A1990_after, 0x24) {
    GT_STRUCT_BEGIN(Object_089A1990_after, 0x24)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, f20, 0x20);
};

GT_STRUCT(Object_089A1990_before, 0x24) {
    GT_STRUCT_BEGIN(Object_089A1990_before, 0x24)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, f20, 0x20);
};

GT_STRUCT(Object_089A1A48_list, 0x8) {
    GT_STRUCT_BEGIN(Object_089A1A48_list, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089A1A48, 0xb0) {
    GT_STRUCT_BEGIN(Object_089A1A48, 0xb0)
    GT_MEMBER(Object_089A1A48_list, fA8, 0xa8);
};

GT_STRUCT(Object_089A1A48_1, 0x0) {
    GT_STRUCT_BEGIN(Object_089A1A48_1, 0x0)
};

GT_STRUCT(Object_089A1A48_after, 0x28) {
    GT_STRUCT_BEGIN(Object_089A1A48_after, 0x28)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, f24, 0x24);
};

GT_STRUCT(Object_089A1A48_before, 0x28) {
    GT_STRUCT_BEGIN(Object_089A1A48_before, 0x28)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, f24, 0x24);
};

GT_STRUCT(Object_089A2234_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089A2234_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089A22EC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089A22EC_1, 0x4)
    GT_MEMBER(Ptr<Object_089A22EC_1_0>, f0, 0x0);
};

GT_STRUCT(Object_089A22EC_1_0, 0xc) {
    GT_STRUCT_BEGIN(Object_089A22EC_1_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089A2528, 0x120) {
    GT_STRUCT_BEGIN(Object_089A2528, 0x120)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f110, 0x110);
    GT_MEMBER(u16, f118, 0x118);
    GT_MEMBER(u16, f11A, 0x11a);
    GT_MEMBER(u16, f11C, 0x11c);
    GT_MEMBER(u16, f11E, 0x11e);
};

GT_STRUCT(Object_089A2564, 0x3c) {
    GT_STRUCT_BEGIN(Object_089A2564, 0x3c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_089A26AC, 0xf8) {
    GT_STRUCT_BEGIN(Object_089A26AC, 0xf8)
    GT_MEMBER(Ptr<Object_08808D54>, fF4, 0xf4);
};

GT_STRUCT(Object_089A2BAC_1, 0xc) {
    GT_STRUCT_BEGIN(Object_089A2BAC_1, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089A2BAC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089A2BAC_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089A2BAC_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_089A2BAC_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089A2BF8, 0x14c) {
    GT_STRUCT_BEGIN(Object_089A2BF8, 0x14c)
    GT_MEMBER(Ptr<Object_0897E2E0>, f148, 0x148);
};

GT_STRUCT(Object_089A2FCC, 0x154) {
    GT_STRUCT_BEGIN(Object_089A2FCC, 0x154)
    GT_MEMBER(Object_089613A8, f13C, 0x13c);
};

GT_STRUCT(Object_089A2FCC_1, 0xe4) {
    GT_STRUCT_BEGIN(Object_089A2FCC_1, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_089A2FCC_block, 0xc) {
    GT_STRUCT_BEGIN(Object_089A2FCC_block, 0xc)
    GT_MEMBER(Ptr<Object_089A2FCC_1>, f8, 0x8);
};

GT_STRUCT(Object_089A324C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_089A324C_2, 0x4)
    GT_MEMBER(Ptr<Object_089A324C_object>, f0, 0x0);
};

GT_STRUCT(Object_089A324C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089A324C_object, 0x4)
    GT_MEMBER(Ptr<Object_089A324C_object_0>, f0, 0x0);
};

GT_STRUCT(Object_089A324C_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_089A324C_object_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_089A32C4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089A32C4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089A33F0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089A33F0_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089A361C_3, 0x8) {
    GT_STRUCT_BEGIN(Object_089A361C_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_089A361C_second>, f4, 0x4);
};

GT_STRUCT(Object_089A361C_second, 0x4) {
    GT_STRUCT_BEGIN(Object_089A361C_second, 0x4)
    GT_MEMBER(Ptr<Object_089A361C_second_0>, f0, 0x0);
};

GT_STRUCT(Object_089A361C_second_0, 0x58) {
    GT_STRUCT_BEGIN(Object_089A361C_second_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_089A3930_2, 0x3c) {
    GT_STRUCT_BEGIN(Object_089A3930_2, 0x3c)
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
};

GT_STRUCT(Object_089A3FEC_object, 0x13c) {
    GT_STRUCT_BEGIN(Object_089A3FEC_object, 0x13c)
    GT_MEMBER(u32, f138, 0x138);
};

GT_STRUCT(Object_089A41A8, 0x178) {
    GT_STRUCT_BEGIN(Object_089A41A8, 0x178)
    GT_MEMBER(u32, f138, 0x138);
    GT_MEMBER(Ptr<Object_089F528C_object>, f14C, 0x14c);
    GT_MEMBER(Object_0896BF44, f154, 0x154);
};

GT_STRUCT(Object_089A41A8_entry, 0x18) {
    GT_STRUCT_BEGIN(Object_089A41A8_entry, 0x18)
    GT_MEMBER(Ptr<Object_089A41A8_value>, f14, 0x14);
};

GT_STRUCT(Object_089A41A8_value, 0x8) {
    GT_STRUCT_BEGIN(Object_089A41A8_value, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089A4250, 0x190) {
    GT_STRUCT_BEGIN(Object_089A4250, 0x190)
    GT_MEMBER(u32, f138, 0x138);
    GT_MEMBER(Object_0896BF44, f16C, 0x16c);
};

GT_STRUCT(Object_089A4284_node, 0x18) {
    GT_STRUCT_BEGIN(Object_089A4284_node, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089A43E8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089A43E8_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089A44F0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089A44F0_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089A4C18_state, 0x18) {
    GT_STRUCT_BEGIN(Object_089A4C18_state, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089A4CBC_owner, 0xe4) {
    GT_STRUCT_BEGIN(Object_089A4CBC_owner, 0xe4)
    GT_MEMBER(Object_0897F1D8_1, fCC, 0xcc);
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_089A4EFC_found, 0x24) {
    GT_STRUCT_BEGIN(Object_089A4EFC_found, 0x24)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089A4EFC_held, 0x8) {
    GT_STRUCT_BEGIN(Object_089A4EFC_held, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089A4EFC_shorter_at_, 0x4) {
    GT_STRUCT_BEGIN(Object_089A4EFC_shorter_at_, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089A54A0_2, 0x4) {
    GT_STRUCT_BEGIN(Object_089A54A0_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089A5F94, 0x124) {
    GT_STRUCT_BEGIN(Object_089A5F94, 0x124)
    GT_MEMBER(u32, f120, 0x120);
};

GT_STRUCT(Object_089A6160, 0x13c) {
    GT_STRUCT_BEGIN(Object_089A6160, 0x13c)
    GT_MEMBER(u32, f138, 0x138);
};

GT_STRUCT(Object_089A6160_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089A6160_1, 0x4)
    GT_MEMBER(Ptr<Object_089A6160_vtable>, f0, 0x0);
};

GT_STRUCT(Object_089A6160_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_089A6160_vtable, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089A62D8, 0x13c) {
    GT_STRUCT_BEGIN(Object_089A62D8, 0x13c)
    GT_MEMBER(u32, f138, 0x138);
};

GT_STRUCT(Object_089A62D8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089A62D8_1, 0x4)
    GT_MEMBER(Ptr<Object_089A62D8_vtable>, f0, 0x0);
};

GT_STRUCT(Object_089A62D8_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_089A62D8_vtable, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089A696C, 0x0) {
    GT_STRUCT_BEGIN(Object_089A696C, 0x0)
};

GT_STRUCT(Object_089A6974, 0x0) {
    GT_STRUCT_BEGIN(Object_089A6974, 0x0)
};

GT_STRUCT(Object_089A697C, 0x0) {
    GT_STRUCT_BEGIN(Object_089A697C, 0x0)
};

GT_STRUCT(Object_089A6984, 0x0) {
    GT_STRUCT_BEGIN(Object_089A6984, 0x0)
};

GT_STRUCT(Object_089A6A34, 0x0) {
    GT_STRUCT_BEGIN(Object_089A6A34, 0x0)
};

GT_STRUCT(Object_089A6A34_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089A6A34_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089A6A88_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089A6A88_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089A6C20, 0x3c) {
    GT_STRUCT_BEGIN(Object_089A6C20, 0x3c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Ptr<Object_089A717C_result>, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(Ptr<Object_089A71C8_first>, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(Ptr<Object_089A6C20_2C>, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_089A6C20_2C, 0x4) {
    GT_STRUCT_BEGIN(Object_089A6C20_2C, 0x4)
    GT_MEMBER(Ptr<Object_089A6C20_2C_0>, f0, 0x0);
};

GT_STRUCT(Object_089A6C20_2C_0, 0xd0) {
    GT_STRUCT_BEGIN(Object_089A6C20_2C_0, 0xd0)
    GT_MEMBER(u32, fCC, 0xcc);
};

GT_STRUCT(Object_089A707C, 0x0) {
    GT_STRUCT_BEGIN(Object_089A707C, 0x0)
};

GT_STRUCT(Object_089A707C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089A707C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089A717C_result, 0x138) {
    GT_STRUCT_BEGIN(Object_089A717C_result, 0x138)
    GT_MEMBER(u32, f134, 0x134);
};

GT_STRUCT(Object_089A71C8_first, 0x4) {
    GT_STRUCT_BEGIN(Object_089A71C8_first, 0x4)
    GT_MEMBER(Ptr<Object_089A71C8_first_0>, f0, 0x0);
};

GT_STRUCT(Object_089A71C8_first_0, 0x1bc) {
    GT_STRUCT_BEGIN(Object_089A71C8_first_0, 0x1bc)
    GT_MEMBER(u32, f1B8, 0x1b8);
};

GT_STRUCT(Object_089A71C8_table, 0x164) {
    GT_STRUCT_BEGIN(Object_089A71C8_table, 0x164)
    GT_MEMBER(u32, f160, 0x160);
};

GT_STRUCT(Object_089A71C8_writer, 0x4) {
    GT_STRUCT_BEGIN(Object_089A71C8_writer, 0x4)
    GT_MEMBER(Ptr<Object_089A71C8_table>, f0, 0x0);
};

GT_STRUCT(Object_089A758C, 0x0) {
    GT_STRUCT_BEGIN(Object_089A758C, 0x0)
};

GT_STRUCT(Object_089A758C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089A758C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089A76A4_high_source, 0x8) {
    GT_STRUCT_BEGIN(Object_089A76A4_high_source, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089A76A4_low_source, 0x8) {
    GT_STRUCT_BEGIN(Object_089A76A4_low_source, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089A81C4_target, 0x4) {
    GT_STRUCT_BEGIN(Object_089A81C4_target, 0x4)
    GT_MEMBER(Ptr<Object_089A81C4_vptr>, f0, 0x0);
};

GT_STRUCT(Object_089A81C4_vptr, 0x168) {
    GT_STRUCT_BEGIN(Object_089A81C4_vptr, 0x168)
    GT_MEMBER(u32, f164, 0x164);
};

GT_STRUCT(Object_089A8864, 0x0) {
    GT_STRUCT_BEGIN(Object_089A8864, 0x0)
};

GT_STRUCT(Object_089A8864_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089A8864_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089A8880, 0x0) {
    GT_STRUCT_BEGIN(Object_089A8880, 0x0)
};

GT_STRUCT(Object_089A8880_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089A8880_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089A889C, 0x0) {
    GT_STRUCT_BEGIN(Object_089A889C, 0x0)
};

GT_STRUCT(Object_089A889C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089A889C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089AA708_x_channel, 0xc) {
    GT_STRUCT_BEGIN(Object_089AA708_x_channel, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_089AA708_y_channel, 0xc) {
    GT_STRUCT_BEGIN(Object_089AA708_y_channel, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_089A8920, 0x110) {
    GT_STRUCT_BEGIN(Object_089A8920, 0x110)
    GT_MEMBER(u8, f6D, 0x6d);
    GT_MEMBER(u8, f6E, 0x6e);
    GT_MEMBER(Object_089AA708_x_channel, f74, 0x74);
    GT_MEMBER(Object_089AA708_y_channel, f80, 0x80);
    GT_MEMBER(Object_08B29034, f8C, 0x8c);
    GT_MEMBER(u32, fC0, 0xc0);
    GT_MEMBER(float, fE4, 0xe4);
    GT_MEMBER(float, fE8, 0xe8);
    GT_MEMBER(float, fEC, 0xec);
    GT_MEMBER(u8, fFA, 0xfa);
    GT_MEMBER(u8, fFB, 0xfb);
    GT_MEMBER(u8, fFC, 0xfc);
    GT_MEMBER(u8, fFD, 0xfd);
    GT_MEMBER(u32, f108, 0x108);
    GT_MEMBER(u32, f10C, 0x10c);
};

GT_STRUCT(Object_089A8990_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089A8990_1, 0x4)
    GT_MEMBER(Ptr<Object_089A8D0C_answer>, f0, 0x0);
};

GT_STRUCT(Object_089A8B20_given, 0x0) {
    GT_STRUCT_BEGIN(Object_089A8B20_given, 0x0)
};

GT_STRUCT(Object_089A8B50_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_089A8B50_entry, 0x8)
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_089A8B68_entry, 0xc) {
    GT_STRUCT_BEGIN(Object_089A8B68_entry, 0xc)
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_089A8B80_entry, 0x10) {
    GT_STRUCT_BEGIN(Object_089A8B80_entry, 0x10)
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_089A8BD4, 0x0) {
    GT_STRUCT_BEGIN(Object_089A8BD4, 0x0)
};

GT_STRUCT(Object_089A8BDC_given, 0x0) {
    GT_STRUCT_BEGIN(Object_089A8BDC_given, 0x0)
};

GT_STRUCT(Object_089A8BF4_entry, 0x38) {
    GT_STRUCT_BEGIN(Object_089A8BF4_entry, 0x38)
    GT_MEMBER(float, f34, 0x34);
};

GT_STRUCT(Object_089A8C0C_result, 0x38) {
    GT_STRUCT_BEGIN(Object_089A8C0C_result, 0x38)
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_089A8C40_answer, 0x2c) {
    GT_STRUCT_BEGIN(Object_089A8C40_answer, 0x2c)
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_089AE3C4_vector_v3, 0xc) {
    GT_STRUCT_BEGIN(Object_089AE3C4_vector_v3, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089AE3C4_vector_v2, 0xc) {
    GT_STRUCT_BEGIN(Object_089AE3C4_vector_v2, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089AE3C4_vector, 0xc) {
    GT_STRUCT_BEGIN(Object_089AE3C4_vector, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089ABBB0_list, 0xc) {
    GT_STRUCT_BEGIN(Object_089ABBB0_list, 0xc)
    GT_MEMBER(Ptr<Object_089ABBB0_result>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089A8CA8, 0x190) {
    GT_STRUCT_BEGIN(Object_089A8CA8, 0x190)
    GT_MEMBER(Ptr<Object_089A8CA8_0>, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Object_089AE3C4_vector_v3, f18, 0x18);
    GT_MEMBER(Object_089AE3C4_vector_v2, f24, 0x24);
    GT_MEMBER(Object_089AE3C4_vector, f30, 0x30);
    GT_MEMBER(u8, f3C, 0x3c);
    GT_MEMBER(u32, f58, 0x58);
    GT_MEMBER(u32, f5C, 0x5c);
    GT_MEMBER(u8, f60, 0x60);
    GT_MEMBER(u32, f64, 0x64);
    GT_MEMBER(u32, f68, 0x68);
    GT_MEMBER(u8, f6C, 0x6c);
    GT_MEMBER(u8, f6D, 0x6d);
    GT_MEMBER(u8, f6E, 0x6e);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(u32, f74, 0x74);
    GT_MEMBER(u32, fA0, 0xa0);
    GT_MEMBER(u32, fA4, 0xa4);
    GT_MEMBER(float, fA8, 0xa8);
    GT_MEMBER(float, fAC, 0xac);
    GT_MEMBER(u32, fB0, 0xb0);
    GT_MEMBER(u32, fB4, 0xb4);
    GT_MEMBER(u32, fB8, 0xb8);
    GT_MEMBER(u32, fBC, 0xbc);
    GT_MEMBER(u32, fC0, 0xc0);
    GT_MEMBER(u32, fC4, 0xc4);
    GT_MEMBER(float, fE8, 0xe8);
    GT_MEMBER(u32, fEC, 0xec);
    GT_MEMBER(u32, fF0, 0xf0);
    GT_MEMBER(u32, fF4, 0xf4);
    GT_MEMBER(u8, fF8, 0xf8);
    GT_MEMBER(u8, fF9, 0xf9);
    GT_MEMBER(u8, fFA, 0xfa);
    GT_MEMBER(u8, fFB, 0xfb);
    GT_MEMBER(u8, fFC, 0xfc);
    GT_MEMBER(u8, fFD, 0xfd);
    GT_MEMBER(u32, f108, 0x108);
    GT_MEMBER(u32, f10C, 0x10c);
    GT_MEMBER(float, f110, 0x110);
    GT_MEMBER(u32, f114, 0x114);
    GT_MEMBER(u8, f118, 0x118);
    GT_MEMBER(u32, f11C, 0x11c);
    GT_MEMBER(u8, f120, 0x120);
    GT_MEMBER(u32, f124, 0x124);
    GT_MEMBER(Object_089ABBB0_list, f12C, 0x12c);
    GT_MEMBER(u8, f138, 0x138);
    GT_MEMBER(u32, f13C, 0x13c);
    GT_MEMBER(Object_089B1124_v3Block, f140, 0x140);
    GT_MEMBER(u8, f150, 0x150);
    GT_MEMBER(u8, f151, 0x151);
    GT_MEMBER(u8, f152, 0x152);
    GT_MEMBER(Object_089B1124_a2Block, f160, 0x160);
    GT_MEMBER(u32, f170, 0x170);
    GT_MEMBER(u32, f174, 0x174);
    GT_MEMBER(Object_08BF8B64, f178, 0x178);
};

GT_STRUCT(Object_089A8CA8_0, 0x11c) {
    GT_STRUCT_BEGIN(Object_089A8CA8_0, 0x11c)
    GT_MEMBER(u32, f118, 0x118);
};

GT_STRUCT(Object_089A8D0C_answer, 0xc) {
    GT_STRUCT_BEGIN(Object_089A8D0C_answer, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089A8D6C_given, 0x38) {
    GT_STRUCT_BEGIN(Object_089A8D6C_given, 0x38)
    GT_MEMBER(float, f34, 0x34);
};

GT_STRUCT(Object_089A8F2C, 0x61) {
    GT_STRUCT_BEGIN(Object_089A8F2C, 0x61)
    GT_MEMBER(u8, f60, 0x60);
};

GT_STRUCT(Object_089A930C, 0x18) {
    GT_STRUCT_BEGIN(Object_089A930C, 0x18)
    GT_MEMBER(Ptr<Object_089771F4>, f14, 0x14);
};

GT_STRUCT(Object_089A932C_n, 0x0) {
    GT_STRUCT_BEGIN(Object_089A932C_n, 0x0)
};

GT_STRUCT(Object_089A94B8_block, 0x10) {
    GT_STRUCT_BEGIN(Object_089A94B8_block, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089A94B8, 0xb0) {
    GT_STRUCT_BEGIN(Object_089A94B8, 0xb0)
    GT_MEMBER(Ptr<Object_089A94B8_0>, f0, 0x0);
    GT_MEMBER(Object_089A94B8_block, fA0, 0xa0);
};

GT_STRUCT(Object_089A94B8_0, 0x194) {
    GT_STRUCT_BEGIN(Object_089A94B8_0, 0x194)
    GT_MEMBER(u32, f190, 0x190);
};

GT_STRUCT(Object_089A94B8_1, 0x10) {
    GT_STRUCT_BEGIN(Object_089A94B8_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089A9654_1, 0x8) {
    GT_STRUCT_BEGIN(Object_089A9654_1, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_089A9DDC_begin, 0x4) {
    GT_STRUCT_BEGIN(Object_089A9DDC_begin, 0x4)
    GT_MEMBER(u32[1], f0, 0x0);
};

GT_STRUCT(Object_089A9E58_2_0, 0x8) {
    GT_STRUCT_BEGIN(Object_089A9E58_2_0, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_089A9E58_2, 0x20) {
    GT_STRUCT_BEGIN(Object_089A9E58_2, 0x20)
    GT_MEMBER(Object_089A9E58_2_0[4], f0, 0x0);
};

GT_STRUCT(Object_089A9E58_2_8, 0x8) {
    GT_STRUCT_BEGIN(Object_089A9E58_2_8, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_089AA1C0_4, 0x4) {
    GT_STRUCT_BEGIN(Object_089AA1C0_4, 0x4)
    GT_MEMBER(Ptr<Object_089E4BC4>, f0, 0x0);
};

GT_STRUCT(Object_089AA334_4, 0x4) {
    GT_STRUCT_BEGIN(Object_089AA334_4, 0x4)
    GT_MEMBER(Ptr<Object_089E4BC4>, f0, 0x0);
};

GT_STRUCT(Object_089AA48C, 0xec) {
    GT_STRUCT_BEGIN(Object_089AA48C, 0xec)
    GT_MEMBER(Ptr<Object_089AA48C_result>, f40, 0x40);
    GT_MEMBER(Vector4, fA0, 0xa0);
    GT_MEMBER(float, fE4, 0xe4);
    GT_MEMBER(float, fE8, 0xe8);
};

GT_STRUCT(Object_089AA48C_result, 0x8) {
    GT_STRUCT_BEGIN(Object_089AA48C_result, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089AA544_result, 0x8) {
    GT_STRUCT_BEGIN(Object_089AA544_result, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089AA5A0_result, 0x8) {
    GT_STRUCT_BEGIN(Object_089AA5A0_result, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089AA5FC_result, 0x8) {
    GT_STRUCT_BEGIN(Object_089AA5FC_result, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089AA6B0, 0x38) {
    GT_STRUCT_BEGIN(Object_089AA6B0, 0x38)
    GT_MEMBER(Ptr<Object_089AA6B0_first>, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_089AA6B0_first, 0x4) {
    GT_STRUCT_BEGIN(Object_089AA6B0_first, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089AA95C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089AA95C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089AA95C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_089AA95C_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089AB114_1, 0xe4) {
    GT_STRUCT_BEGIN(Object_089AB114_1, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_089AB194_node, 0x0) {
    GT_STRUCT_BEGIN(Object_089AB194_node, 0x0)
};

GT_STRUCT(Object_089AB2C4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089AB2C4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089AB3EC_given, 0x18) {
    GT_STRUCT_BEGIN(Object_089AB3EC_given, 0x18)
    GT_MEMBER(Ptr<Object_089771F4>, f14, 0x14);
};

GT_STRUCT(Object_089AB444_object, 0x18) {
    GT_STRUCT_BEGIN(Object_089AB444_object, 0x18)
    GT_MEMBER(Ptr<Object_08978D3C>, f14, 0x14);
};

GT_STRUCT(Object_089AB49C_object, 0x18) {
    GT_STRUCT_BEGIN(Object_089AB49C_object, 0x18)
    GT_MEMBER(Ptr<Object_089771F4>, f14, 0x14);
};

GT_STRUCT(Object_089AB4F4_object, 0x18) {
    GT_STRUCT_BEGIN(Object_089AB4F4_object, 0x18)
    GT_MEMBER(Ptr<Object_08978D3C>, f14, 0x14);
};

GT_STRUCT(Object_089AB54C_given, 0x18) {
    GT_STRUCT_BEGIN(Object_089AB54C_given, 0x18)
    GT_MEMBER(Ptr<Object_089771F4>, f14, 0x14);
};

GT_STRUCT(Object_089AB5D8_handle, 0x18) {
    GT_STRUCT_BEGIN(Object_089AB5D8_handle, 0x18)
    GT_MEMBER(Ptr<Object_089771F4>, f14, 0x14);
};

GT_STRUCT(Object_089ABB0C, 0xbc) {
    GT_STRUCT_BEGIN(Object_089ABB0C, 0xbc)
    GT_MEMBER(u32, fB8, 0xb8);
};

GT_STRUCT(Object_089ABBB0_again, 0xe8) {
    GT_STRUCT_BEGIN(Object_089ABBB0_again, 0xe8)
    GT_MEMBER(u32, fE4, 0xe4);
};

GT_STRUCT(Object_089ABBB0_result, 0xe8) {
    GT_STRUCT_BEGIN(Object_089ABBB0_result, 0xe8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fE4, 0xe4);
};

GT_STRUCT(Object_089ABDCC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089ABDCC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089AC618_3, 0xc) {
    GT_STRUCT_BEGIN(Object_089AC618_3, 0xc)
    GT_MEMBER(Ptr<Object_089E4BC4>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089AD0E0_entry, 0x40) {
    GT_STRUCT_BEGIN(Object_089AD0E0_entry, 0x40)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Object_08B4EB70, f10, 0x10);
    GT_MEMBER(float, f34, 0x34);
};

GT_STRUCT(Object_089AD0E0_previous, 0x38) {
    GT_STRUCT_BEGIN(Object_089AD0E0_previous, 0x38)
    GT_MEMBER(float, f34, 0x34);
};

GT_STRUCT(Object_089AD750, 0x138) {
    GT_STRUCT_BEGIN(Object_089AD750, 0x138)
    GT_MEMBER(u32, f12C, 0x12c);
    GT_MEMBER(u32, f130, 0x130);
    GT_MEMBER(u32, f134, 0x134);
};

GT_STRUCT(Object_089AD804_given, 0x18) {
    GT_STRUCT_BEGIN(Object_089AD804_given, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089AD9FC_object, 0xbc) {
    GT_STRUCT_BEGIN(Object_089AD9FC_object, 0xbc)
    GT_MEMBER(u32, fB8, 0xb8);
};

GT_STRUCT(Object_089ADB38_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089ADB38_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089ADB38_info, 0x201) {
    GT_STRUCT_BEGIN(Object_089ADB38_info, 0x201)
    GT_MEMBER(u8, f200, 0x200);
};

GT_STRUCT(Object_089ADB38_info_v2, 0x201) {
    GT_STRUCT_BEGIN(Object_089ADB38_info_v2, 0x201)
    GT_MEMBER(u8, f200, 0x200);
};

GT_STRUCT(Object_089ADB38_object, 0x18) {
    GT_STRUCT_BEGIN(Object_089ADB38_object, 0x18)
    GT_MEMBER(Ptr<Object_089ADB38_info>, f14, 0x14);
};

GT_STRUCT(Object_089ADB38_object_v2, 0x18) {
    GT_STRUCT_BEGIN(Object_089ADB38_object_v2, 0x18)
    GT_MEMBER(Ptr<Object_089ADB38_info_v2>, f14, 0x14);
};

GT_STRUCT(Object_089ADD40_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089ADD40_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089ADD40_object, 0x18) {
    GT_STRUCT_BEGIN(Object_089ADD40_object, 0x18)
    GT_MEMBER(Ptr<Object_089775D8>, f14, 0x14);
};

GT_STRUCT(Object_089ADD40_object_v2, 0x18) {
    GT_STRUCT_BEGIN(Object_089ADD40_object_v2, 0x18)
    GT_MEMBER(Ptr<Object_08977610>, f14, 0x14);
};

GT_STRUCT(Object_089ADE38_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089ADE38_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089ADE38_info, 0x174) {
    GT_STRUCT_BEGIN(Object_089ADE38_info, 0x174)
    GT_MEMBER(float, f170, 0x170);
};

GT_STRUCT(Object_089ADE38_info_v2, 0x174) {
    GT_STRUCT_BEGIN(Object_089ADE38_info_v2, 0x174)
    GT_MEMBER(float, f170, 0x170);
};

GT_STRUCT(Object_089ADE38_object, 0x18) {
    GT_STRUCT_BEGIN(Object_089ADE38_object, 0x18)
    GT_MEMBER(Ptr<Object_089ADE38_info>, f14, 0x14);
};

GT_STRUCT(Object_089ADE38_object_v2, 0x18) {
    GT_STRUCT_BEGIN(Object_089ADE38_object_v2, 0x18)
    GT_MEMBER(Ptr<Object_089ADE38_info_v2>, f14, 0x14);
};

GT_STRUCT(Object_089AE3C4_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_089AE3C4_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089AE57C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089AE57C_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089AE690_3, 0x14) {
    GT_STRUCT_BEGIN(Object_089AE690_3, 0x14)
    GT_MEMBER(Object_0880B184_2, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089AE690_second, 0x4) {
    GT_STRUCT_BEGIN(Object_089AE690_second, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089AEB0C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089AEB0C_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089AEBE4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089AEBE4_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089AECEC_3, 0x8) {
    GT_STRUCT_BEGIN(Object_089AECEC_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089AF334_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089AF334_1, 0x4)
    GT_MEMBER(Ptr<Object_08838DA8_1>, f0, 0x0);
};

GT_STRUCT(Object_089AF334_header, 0x4) {
    GT_STRUCT_BEGIN(Object_089AF334_header, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089AF6A0_source, 0xf8) {
    GT_STRUCT_BEGIN(Object_089AF6A0_source, 0xf8)
    GT_MEMBER(Ptr<Object_08808D54>, fF4, 0xf4);
};

GT_STRUCT(Object_089AF890, 0x124) {
    GT_STRUCT_BEGIN(Object_089AF890, 0x124)
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(u32, fBC, 0xbc);
    GT_MEMBER(u32, f108, 0x108);
    GT_MEMBER(u32, f10C, 0x10c);
    GT_MEMBER(u8, f120, 0x120);
};

GT_STRUCT(Object_089AFC78_1, 0x13c) {
    GT_STRUCT_BEGIN(Object_089AFC78_1, 0x13c)
    GT_MEMBER(u32, f138, 0x138);
};

}  // namespace gt::game
