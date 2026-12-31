// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08A202F0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A202F0_1, 0x4)
    GT_MEMBER(Ptr<Object_08A20360_object>, f0, 0x0);
};

GT_STRUCT(Object_08A20360_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A20360_object, 0x4)
    GT_MEMBER(Ptr<Object_08A20360_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A20360_object_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08A20360_object_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08A20424_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A20424_object, 0x4)
    GT_MEMBER(Ptr<Object_08A20424_table>, f0, 0x0);
};

GT_STRUCT(Object_08A20424_object_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A20424_object_v2, 0x4)
    GT_MEMBER(Ptr<Object_08A20424_table_v2>, f0, 0x0);
};

GT_STRUCT(Object_08A20424_table, 0xe0) {
    GT_STRUCT_BEGIN(Object_08A20424_table, 0xe0)
    GT_MEMBER(u32, fDC, 0xdc);
};

GT_STRUCT(Object_08A20424_table_v2, 0xdc) {
    GT_STRUCT_BEGIN(Object_08A20424_table_v2, 0xdc)
    GT_MEMBER(u32, fD8, 0xd8);
};

GT_STRUCT(Object_08A205FC_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A205FC_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A20858_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A20858_object, 0x4)
    GT_MEMBER(Ptr<Object_08A20858_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A20858_object_0, 0x3c) {
    GT_STRUCT_BEGIN(Object_08A20858_object_0, 0x3c)
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08A208CC, 0x20) {
    GT_STRUCT_BEGIN(Object_08A208CC, 0x20)
    GT_MEMBER(u32, player, 0x14);
    GT_MEMBER(u32, handle, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
};

GT_STRUCT(Object_08A209A4, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A209A4, 0x1c)
    GT_MEMBER(Ptr<Object_08A209A4_owner>, owner, 0x14);
    GT_MEMBER(u32, pending, 0x18);
};

GT_STRUCT(Object_08A209A4_owner, 0x4) {
    GT_STRUCT_BEGIN(Object_08A209A4_owner, 0x4)
    GT_MEMBER(Ptr<Object_08A209A4_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08A209A4_vtable, 0x3c) {
    GT_STRUCT_BEGIN(Object_08A209A4_vtable, 0x3c)
    GT_MEMBER(u32, timed_method, 0x34);
    GT_MEMBER(u32, method, 0x38);
};

GT_STRUCT(Object_08A20C1C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A20C1C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A20D94_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A20D94_3, 0x4)
    GT_MEMBER(Ptr<Object_08A20D94_object>, f0, 0x0);
};

GT_STRUCT(Object_08A20D94_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A20D94_object, 0x4)
    GT_MEMBER(Ptr<Object_08A20D94_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A20D94_object_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08A20D94_object_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08A20EC0_object, 0x20) {
    GT_STRUCT_BEGIN(Object_08A20EC0_object, 0x20)
    GT_MEMBER(float, f1C, 0x1c);
};

GT_STRUCT(Object_08A20EC0_object_v2, 0x20) {
    GT_STRUCT_BEGIN(Object_08A20EC0_object_v2, 0x20)
    GT_MEMBER(float, f1C, 0x1c);
};

GT_STRUCT(Object_08A20EC0_source, 0x4) {
    GT_STRUCT_BEGIN(Object_08A20EC0_source, 0x4)
    GT_MEMBER(Ptr<Object_08A20EC0_table>, method_table, 0x0);
};

GT_STRUCT(Object_08A20EC0_table, 0x58) {
    GT_STRUCT_BEGIN(Object_08A20EC0_table, 0x58)
    GT_MEMBER(u32, method, 0x54);
};

GT_STRUCT(Object_08A211BC_3, 0x10) {
    GT_STRUCT_BEGIN(Object_08A211BC_3, 0x10)
    GT_MEMBER(Ptr<Object_08A211BC_item>, first_item, 0x0);
    GT_MEMBER(Ptr<Object_08A211BC_item>, second_item, 0x4);
    GT_MEMBER(Ptr<Object_08A211BC_item>, third_item, 0x8);
    GT_MEMBER(Ptr<Object_08A211BC_item>, fC, 0xc);
};

GT_STRUCT(Object_08A211BC_item, 0x4) {
    GT_STRUCT_BEGIN(Object_08A211BC_item, 0x4)
    GT_MEMBER(Ptr<Object_08A211BC_table>, method_table, 0x0);
};

GT_STRUCT(Object_08A211BC_table, 0x58) {
    GT_STRUCT_BEGIN(Object_08A211BC_table, 0x58)
    GT_MEMBER(u32, first_method, 0xc);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, second_method, 0x54);
};

GT_STRUCT(Object_08A213C0_argument, 0x4) {
    GT_STRUCT_BEGIN(Object_08A213C0_argument, 0x4)
    GT_MEMBER(Ptr<Object_08A213C0_table>, method_table, 0x0);
};

GT_STRUCT(Object_08A213C0_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08A213C0_table, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A2176C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A2176C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A21928_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A21928_object, 0x4)
    GT_MEMBER(Ptr<Object_08A21928_table>, f0, 0x0);
};

GT_STRUCT(Object_08A21928_table, 0x58) {
    GT_STRUCT_BEGIN(Object_08A21928_table, 0x58)
    GT_MEMBER(u32, method, 0x54);
};

GT_STRUCT(Object_08A21928_temporary, 0x20) {
    GT_STRUCT_BEGIN(Object_08A21928_temporary, 0x20)
    GT_MEMBER(float, f1C, 0x1c);
};

GT_STRUCT(Object_08A21C48_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08A21C48_3, 0x8)
    GT_MEMBER(Ptr<Object_08A21C48_source>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08A21C48_other>, f4, 0x4);
};

GT_STRUCT(Object_08A21C48_other, 0x4) {
    GT_STRUCT_BEGIN(Object_08A21C48_other, 0x4)
    GT_MEMBER(Ptr<Object_08A21C48_otherTable>, method_table, 0x0);
};

GT_STRUCT(Object_08A21C48_otherTable, 0x58) {
    GT_STRUCT_BEGIN(Object_08A21C48_otherTable, 0x58)
    GT_MEMBER(u32, method, 0x54);
};

GT_STRUCT(Object_08A21C48_source, 0x4) {
    GT_STRUCT_BEGIN(Object_08A21C48_source, 0x4)
    GT_MEMBER(Ptr<Object_08A21C48_table>, f0, 0x0);
};

GT_STRUCT(Object_08A21C48_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08A21C48_table, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A21D5C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A21D5C_3, 0x4)
    GT_MEMBER(Ptr<Object_08A21D5C_source>, source, 0x0);
};

GT_STRUCT(Object_08A21D5C_source, 0x4) {
    GT_STRUCT_BEGIN(Object_08A21D5C_source, 0x4)
    GT_MEMBER(Ptr<Object_08A21D5C_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08A21D5C_vtable, 0x10) {
    GT_STRUCT_BEGIN(Object_08A21D5C_vtable, 0x10)
    GT_MEMBER(u32, method, 0xc);
};

GT_STRUCT(Object_08A21FA4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A21FA4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A22090_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08A22090_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08A22090_second>, f4, 0x4);
};

GT_STRUCT(Object_08A22090_result, 0x27c) {
    GT_STRUCT_BEGIN(Object_08A22090_result, 0x27c)
    GT_MEMBER(u32, f268, 0x268);
    GT_MEMBER(u8, f27A, 0x27a);
};

GT_STRUCT(Object_08A22090_second, 0x4) {
    GT_STRUCT_BEGIN(Object_08A22090_second, 0x4)
    GT_MEMBER(Ptr<Object_08A22090_second_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A22090_second_0, 0x34) {
    GT_STRUCT_BEGIN(Object_08A22090_second_0, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08A22090_temporary, 0x18) {
    GT_STRUCT_BEGIN(Object_08A22090_temporary, 0x18)
    GT_MEMBER(Object_08AB87C0, f14, 0x14);
};

GT_STRUCT(Object_08A22210_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A22210_3, 0x4)
    GT_MEMBER(Ptr<Object_08A22210_object>, f0, 0x0);
};

GT_STRUCT(Object_08A22210_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A22210_object, 0x4)
    GT_MEMBER(Ptr<Object_08A22210_table>, method_table, 0x0);
};

GT_STRUCT(Object_08A22210_self, 0x18) {
    GT_STRUCT_BEGIN(Object_08A22210_self, 0x18)
    GT_MEMBER(Object_0890F664_1, destination, 0x14);
};

GT_STRUCT(Object_08A22210_table, 0x58) {
    GT_STRUCT_BEGIN(Object_08A22210_table, 0x58)
    GT_MEMBER(u32, method, 0x54);
};

GT_STRUCT(Object_08A2240C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A2240C_2, 0x4)
    GT_MEMBER(Ptr<Object_08A2240C_object>, f0, 0x0);
};

GT_STRUCT(Object_08A2240C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A2240C_object, 0x4)
    GT_MEMBER(Ptr<Object_08A2240C_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A2240C_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08A2240C_object_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08A224C8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A224C8_3, 0x4)
    GT_MEMBER(Ptr<Object_08A224C8_3_0>, f0, 0x0);
};

GT_STRUCT(Object_08A224C8_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08A224C8_3_0, 0x4)
    GT_MEMBER(Ptr<Object_08A224C8_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_08A224C8_3_0_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08A224C8_3_0_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08A22CF0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A22CF0_3, 0x4)
    GT_MEMBER(Ptr<Object_08A22CF0_object>, f0, 0x0);
};

GT_STRUCT(Object_08A22CF0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A22CF0_object, 0x4)
    GT_MEMBER(Ptr<Object_08A22CF0_table>, method_table, 0x0);
};

GT_STRUCT(Object_08A22CF0_table, 0x58) {
    GT_STRUCT_BEGIN(Object_08A22CF0_table, 0x58)
    GT_MEMBER(u32, method, 0x54);
};

GT_STRUCT(Object_08A23118_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A23118_3, 0x4)
    GT_MEMBER(Ptr<Object_08A23118_object>, f0, 0x0);
};

GT_STRUCT(Object_08A23118_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A23118_object, 0x4)
    GT_MEMBER(Ptr<Object_08A23118_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A23118_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08A23118_object_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08A23118_record, 0x34) {
    GT_STRUCT_BEGIN(Object_08A23118_record, 0x34)
    GT_MEMBER(u32, packed, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, integer_value, 0x28);
    GT_MEMBER(float, f30, 0x30);
};

GT_STRUCT(Object_08A233B0_3, 0x18) {
    GT_STRUCT_BEGIN(Object_08A233B0_3, 0x18)
    GT_MEMBER(u32[3], f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Ptr<Object_08A233B0_object_v3>, object_v3, 0x10);
    GT_MEMBER(Ptr<Object_08A233B0_object_v4>, object_v4, 0x14);
};

GT_STRUCT(Object_08A233B0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A233B0_object, 0x4)
    GT_MEMBER(Ptr<Object_08A233B0_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A233B0_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08A233B0_object_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08A233B0_object_v3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A233B0_object_v3, 0x4)
    GT_MEMBER(Ptr<Object_08A233B0_object_v3_0>, f0, 0x0);
};

GT_STRUCT(Object_08A233B0_object_v3_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08A233B0_object_v3_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08A233B0_object_v4, 0x4) {
    GT_STRUCT_BEGIN(Object_08A233B0_object_v4, 0x4)
    GT_MEMBER(Ptr<Object_08A233B0_object_v4_0>, f0, 0x0);
};

GT_STRUCT(Object_08A233B0_object_v4_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08A233B0_object_v4_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08A235F8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A235F8_object, 0x4)
    GT_MEMBER(Ptr<Object_08A235F8_table>, f0, 0x0);
};

GT_STRUCT(Object_08A235F8_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08A235F8_table, 0x10)
    GT_MEMBER(u32, method, 0xc);
};

GT_STRUCT(Object_08A24B9C_address_release, 0x4) {
    GT_STRUCT_BEGIN(Object_08A24B9C_address_release, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A237A8, 0x70) {
    GT_STRUCT_BEGIN(Object_08A237A8, 0x70)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
    GT_MEMBER(u32, second_high, 0x8);
    GT_MEMBER(u32, second_low, 0xc);
    GT_MEMBER(Object_08911ED8_2, f10, 0x10);
    GT_MEMBER(Object_08911ED8_2, f34, 0x34);
    GT_MEMBER(Object_08A24B9C_address_release, first_release, 0x64);
    GT_MEMBER(Object_08A24B9C_address_release, second_release, 0x68);
    GT_MEMBER(u32, buffer, 0x6c);
};

GT_STRUCT(Object_08A23ABC_first, 0x10) {
    GT_STRUCT_BEGIN(Object_08A23ABC_first, 0x10)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, fD, 0xd);
};

GT_STRUCT(Object_08A23ABC_second, 0x10) {
    GT_STRUCT_BEGIN(Object_08A23ABC_second, 0x10)
    GT_MEMBER(u32, voice_buffer_size, 0x4);
    GT_MEMBER(u8, fD, 0xd);
};

GT_STRUCT(Object_08A23838, 0x74) {
    GT_STRUCT_BEGIN(Object_08A23838, 0x74)
    GT_MEMBER(Object_08A23ABC_first, first_voice, 0x10);
    GT_MEMBER(Object_08A23ABC_second, second_voice, 0x34);
    GT_MEMBER(Ptr<Object_08ABBB60>, holder, 0x58);
    GT_MEMBER(u32, first_voice_handle, 0x5c);
    GT_MEMBER(u32, second_voice_handle, 0x60);
    GT_MEMBER(u32, string, 0x64);
    GT_MEMBER(float, f70, 0x70);
};

GT_STRUCT(Object_08A239B4, 0x18) {
    GT_STRUCT_BEGIN(Object_08A239B4, 0x18)
    GT_MEMBER(Ptr<Object_08A239B4_14>, f14, 0x14);
};

GT_STRUCT(Object_08A239B4_14, 0x8c) {
    GT_STRUCT_BEGIN(Object_08A239B4_14, 0x8c)
    GT_MEMBER(float, f88, 0x88);
};

GT_STRUCT(Object_08A23A1C, 0x18) {
    GT_STRUCT_BEGIN(Object_08A23A1C, 0x18)
    GT_MEMBER(Ptr<Object_08A237A8>, buffer, 0x14);
};

GT_STRUCT(Object_08A23A24, 0x18) {
    GT_STRUCT_BEGIN(Object_08A23A24, 0x18)
    GT_MEMBER(Ptr<Object_08A237A8>, buffer, 0x14);
};

GT_STRUCT(Object_08A23A2C, 0x18) {
    GT_STRUCT_BEGIN(Object_08A23A2C, 0x18)
    GT_MEMBER(Ptr<Object_08A23838>, f14, 0x14);
};

GT_STRUCT(Object_08A23A34, 0x18) {
    GT_STRUCT_BEGIN(Object_08A23A34, 0x18)
    GT_MEMBER(Ptr<Object_08A23838>, f14, 0x14);
};

GT_STRUCT(Object_08A23A3C, 0x18) {
    GT_STRUCT_BEGIN(Object_08A23A3C, 0x18)
    GT_MEMBER(Ptr<Object_08A23838>, f14, 0x14);
};

GT_STRUCT(Object_08A23A44, 0x18) {
    GT_STRUCT_BEGIN(Object_08A23A44, 0x18)
    GT_MEMBER(Ptr<Object_08A23838>, f14, 0x14);
};

GT_STRUCT(Object_08A23A4C, 0x18) {
    GT_STRUCT_BEGIN(Object_08A23A4C, 0x18)
    GT_MEMBER(Ptr<Object_08A23838>, f14, 0x14);
};

GT_STRUCT(Object_08A23A54, 0x18) {
    GT_STRUCT_BEGIN(Object_08A23A54, 0x18)
    GT_MEMBER(Ptr<Object_08A23A54_14>, f14, 0x14);
};

GT_STRUCT(Object_08A23A54_14, 0x78) {
    GT_STRUCT_BEGIN(Object_08A23A54_14, 0x78)
    GT_MEMBER(float, f74, 0x74);
};

GT_STRUCT(Object_08A23A60, 0x18) {
    GT_STRUCT_BEGIN(Object_08A23A60, 0x18)
    GT_MEMBER(Ptr<Object_08A23A60_14>, f14, 0x14);
};

GT_STRUCT(Object_08A23A60_14, 0x84) {
    GT_STRUCT_BEGIN(Object_08A23A60_14, 0x84)
    GT_MEMBER(float, f80, 0x80);
};

GT_STRUCT(Object_08A23A6C, 0x18) {
    GT_STRUCT_BEGIN(Object_08A23A6C, 0x18)
    GT_MEMBER(Ptr<Object_08A23A6C_14>, f14, 0x14);
};

GT_STRUCT(Object_08A23A6C_14, 0x74) {
    GT_STRUCT_BEGIN(Object_08A23A6C_14, 0x74)
    GT_MEMBER(float, f70, 0x70);
};

GT_STRUCT(Object_08A23A78, 0x18) {
    GT_STRUCT_BEGIN(Object_08A23A78, 0x18)
    GT_MEMBER(Ptr<Object_08A23838>, f14, 0x14);
};

GT_STRUCT(Object_08A23A80, 0x18) {
    GT_STRUCT_BEGIN(Object_08A23A80, 0x18)
    GT_MEMBER(Ptr<Object_08A23838>, f14, 0x14);
};

GT_STRUCT(Object_08A23A88, 0x18) {
    GT_STRUCT_BEGIN(Object_08A23A88, 0x18)
    GT_MEMBER(Ptr<Object_08A23838>, f14, 0x14);
};

GT_STRUCT(Object_08A23A90, 0x18) {
    GT_STRUCT_BEGIN(Object_08A23A90, 0x18)
    GT_MEMBER(Ptr<Object_08A23838>, f14, 0x14);
};

GT_STRUCT(Object_08A23A98, 0x18) {
    GT_STRUCT_BEGIN(Object_08A23A98, 0x18)
    GT_MEMBER(Ptr<Object_08A23A98_14>, f14, 0x14);
};

GT_STRUCT(Object_08A23A98_14, 0x7c) {
    GT_STRUCT_BEGIN(Object_08A23A98_14, 0x7c)
    GT_MEMBER(float, f78, 0x78);
};

GT_STRUCT(Object_08A23AA4, 0x18) {
    GT_STRUCT_BEGIN(Object_08A23AA4, 0x18)
    GT_MEMBER(Ptr<Object_08A23AA4_14>, f14, 0x14);
};

GT_STRUCT(Object_08A23AA4_14, 0x88) {
    GT_STRUCT_BEGIN(Object_08A23AA4_14, 0x88)
    GT_MEMBER(float, f84, 0x84);
};

GT_STRUCT(Object_08A23AB0, 0x18) {
    GT_STRUCT_BEGIN(Object_08A23AB0, 0x18)
    GT_MEMBER(Ptr<Object_08A23AB0_14>, f14, 0x14);
};

GT_STRUCT(Object_08A23AB0_14, 0x80) {
    GT_STRUCT_BEGIN(Object_08A23AB0_14, 0x80)
    GT_MEMBER(float, f7C, 0x7c);
};

GT_STRUCT(Object_08A23BA0, 0x18) {
    GT_STRUCT_BEGIN(Object_08A23BA0, 0x18)
    GT_MEMBER(Ptr<Object_08A23838>, voice_object, 0x14);
};

GT_STRUCT(Object_08A23BA8, 0x18) {
    GT_STRUCT_BEGIN(Object_08A23BA8, 0x18)
    GT_MEMBER(Ptr<Object_08A23BA8_14>, f14, 0x14);
};

GT_STRUCT(Object_08A23BA8_14, 0x74) {
    GT_STRUCT_BEGIN(Object_08A23BA8_14, 0x74)
    GT_MEMBER(u32, f64, 0x64);
};

GT_STRUCT(Object_08A23BB4, 0x18) {
    GT_STRUCT_BEGIN(Object_08A23BB4, 0x18)
    GT_MEMBER(Ptr<Object_08A23BB4_14>, f14, 0x14);
};

GT_STRUCT(Object_08A23BB4_14, 0x78) {
    GT_STRUCT_BEGIN(Object_08A23BB4_14, 0x78)
    GT_MEMBER(u32, f68, 0x68);
};

GT_STRUCT(Object_08A23BE0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A23BE0_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A23E10_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A23E10_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A23FD8_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08A23FD8_1, 0x18)
    GT_MEMBER(Ptr<Object_08A23FD8_1_14>, second_string_holder, 0x14);
};

GT_STRUCT(Object_08A23FD8_1_14, 0x78) {
    GT_STRUCT_BEGIN(Object_08A23FD8_1_14, 0x78)
    GT_MEMBER(u32, f68, 0x68);
};

GT_STRUCT(Object_08A24008_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08A24008_1, 0x18)
    GT_MEMBER(Ptr<Object_08A24008_1_14>, first_string_holder, 0x14);
};

GT_STRUCT(Object_08A24008_1_14, 0x74) {
    GT_STRUCT_BEGIN(Object_08A24008_1_14, 0x74)
    GT_MEMBER(u32, f64, 0x64);
};

GT_STRUCT(Object_08A242F8_source, 0x4) {
    GT_STRUCT_BEGIN(Object_08A242F8_source, 0x4)
    GT_MEMBER(Ptr<Object_08A242F8_table>, method_table, 0x0);
};

GT_STRUCT(Object_08A242F8_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08A242F8_table, 0x10)
    GT_MEMBER(u32, method, 0xc);
};

GT_STRUCT(Object_08A24584_1_C, 0x8) {
    GT_STRUCT_BEGIN(Object_08A24584_1_C, 0x8)
    GT_MEMBER(s32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A24584_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08A24584_1, 0x14)
    GT_MEMBER(Object_08A24584_1_C[1], fC, 0xc);
};

GT_STRUCT(Object_08A24584_record, 0x4) {
    GT_STRUCT_BEGIN(Object_08A24584_record, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A24A2C_member, 0x10) {
    GT_STRUCT_BEGIN(Object_08A24A2C_member, 0x10)
    GT_MEMBER(Ptr<Object_08A24584_1>, record_arrays, 0x4);
    GT_MEMBER(u8, fD, 0xd);
};

GT_STRUCT(Object_08A24A2C, 0x44) {
    GT_STRUCT_BEGIN(Object_08A24A2C, 0x44)
    GT_MEMBER(Object_08A24A2C_member, serialize_data, 0x34);
};

GT_STRUCT(Object_08A24A4C, 0x18) {
    GT_STRUCT_BEGIN(Object_08A24A4C, 0x18)
    GT_MEMBER(Ptr<Object_08A24A2C>, serialize_object, 0x14);
};

GT_STRUCT(Object_08A24AE4_member, 0x10) {
    GT_STRUCT_BEGIN(Object_08A24AE4_member, 0x10)
    GT_MEMBER(Ptr<Object_08A24584_1>, record_arrays, 0x4);
    GT_MEMBER(u8, serialize_flag, 0xd);
};

GT_STRUCT(Object_08A24AE4, 0x20) {
    GT_STRUCT_BEGIN(Object_08A24AE4, 0x20)
    GT_MEMBER(Object_08A24AE4_member, f10, 0x10);
};

GT_STRUCT(Object_08A24B04, 0x18) {
    GT_STRUCT_BEGIN(Object_08A24B04, 0x18)
    GT_MEMBER(Ptr<Object_08A24AE4>, serialize_object, 0x14);
};

GT_STRUCT(Object_08A24D04, 0x8c) {
    GT_STRUCT_BEGIN(Object_08A24D04, 0x8c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Object_08911ED8_2, first_link, 0x10);
    GT_MEMBER(Object_08911ED8_2, second_link, 0x34);
    GT_MEMBER(u32, f58, 0x58);
    GT_MEMBER(u32, f5C, 0x5c);
    GT_MEMBER(u32, f60, 0x60);
    GT_MEMBER(u32, method_table, 0x64);
    GT_MEMBER(u32, second_method_table, 0x68);
    GT_MEMBER(u32, f6C, 0x6c);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(float, f74, 0x74);
    GT_MEMBER(u32, f78, 0x78);
    GT_MEMBER(float, f7C, 0x7c);
    GT_MEMBER(float, f80, 0x80);
    GT_MEMBER(u32, f84, 0x84);
    GT_MEMBER(float, f88, 0x88);
};

GT_STRUCT(Object_08A25054, 0x18) {
    GT_STRUCT_BEGIN(Object_08A25054, 0x18)
    GT_MEMBER(Ptr<Object_08A23838>, stream_name_object, 0x14);
};

GT_STRUCT(Object_08A25158_handle, 0x8) {
    GT_STRUCT_BEGIN(Object_08A25158_handle, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<u32>, f4, 0x4);
};

GT_STRUCT(Object_08A25A9C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A25A9C_2, 0x4)
    GT_MEMBER(Ptr<Object_08A25A9C_object>, f0, 0x0);
};

GT_STRUCT(Object_08A25A9C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A25A9C_object, 0x4)
    GT_MEMBER(Ptr<Object_08A25A9C_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A25A9C_object_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08A25A9C_object_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08A25B9C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A25B9C_2, 0x4)
    GT_MEMBER(Ptr<Object_08A25B9C_object>, f0, 0x0);
};

GT_STRUCT(Object_08A25B9C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A25B9C_object, 0x4)
    GT_MEMBER(Ptr<Object_08A25B9C_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A25B9C_object_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08A25B9C_object_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08A25C7C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A25C7C_2, 0x4)
    GT_MEMBER(Ptr<Object_08A25C7C_object>, f0, 0x0);
};

GT_STRUCT(Object_08A25C7C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A25C7C_object, 0x4)
    GT_MEMBER(Ptr<Object_08A25C7C_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A25C7C_object_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08A25C7C_object_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08A25D14_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A25D14_2, 0x4)
    GT_MEMBER(Ptr<Object_08A25D14_object>, f0, 0x0);
};

GT_STRUCT(Object_08A25D14_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A25D14_object, 0x4)
    GT_MEMBER(Ptr<Object_08A25D14_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A25D14_object_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08A25D14_object_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08A265F8_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A265F8_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A26744_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A26744_2, 0x4)
    GT_MEMBER(Ptr<Object_08A26744_object>, f0, 0x0);
};

GT_STRUCT(Object_08A26744_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A26744_object, 0x4)
    GT_MEMBER(Ptr<Object_08A26744_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A26744_object_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08A26744_object_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08A26940_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A26940_2, 0x4)
    GT_MEMBER(Ptr<Object_08A26940_object>, f0, 0x0);
};

GT_STRUCT(Object_08A26940_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A26940_object, 0x4)
    GT_MEMBER(Ptr<Object_08A26940_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A26940_object_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08A26940_object_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08A26C38_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A26C38_2, 0x4)
    GT_MEMBER(Ptr<u32>, amount, 0x0);
};

GT_STRUCT(Object_08A26D30, 0x118) {
    GT_STRUCT_BEGIN(Object_08A26D30, 0x118)
    GT_MEMBER(Object_08ACD7F4_1, mutex, 0x0);
};

GT_STRUCT(Object_08A26D68, 0x118) {
    GT_STRUCT_BEGIN(Object_08A26D68, 0x118)
    GT_MEMBER(Object_08ACD7F4_1, f0, 0x0);
};

GT_STRUCT(Object_08A26DB0, 0x38) {
    GT_STRUCT_BEGIN(Object_08A26DB0, 0x38)
    GT_MEMBER(u32, thread_record, 0x28);
    GT_MEMBER(u8, f2C, 0x2c);
    GT_MEMBER(u8, f2D, 0x2d);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_08A26ED8, 0x38) {
    GT_STRUCT_BEGIN(Object_08A26ED8, 0x38)
    GT_MEMBER(u32, worker_thread_handle, 0x28);
    GT_MEMBER(u8, running, 0x2c);
    GT_MEMBER(u8, succeeded, 0x2d);
    GT_MEMBER(u32, progress, 0x34);
};

GT_STRUCT(Object_08A2703C, 0x38) {
    GT_STRUCT_BEGIN(Object_08A2703C, 0x38)
    GT_MEMBER(u8, callback_called, 0x2c);
    GT_MEMBER(u8, callback_answer, 0x2d);
    GT_MEMBER(u32, callback, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_08A27FB0_head, 0x28) {
    GT_STRUCT_BEGIN(Object_08A27FB0_head, 0x28)
    GT_MEMBER(Object_08B8A03C, language_elements, 0x14);
};

GT_STRUCT(Object_08A28D8C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A28D8C_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A29408_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A29408_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A29780_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08A29780_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A29C9C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08A29C9C_2, 0x8)
    GT_MEMBER(u32, flags_object, 0x0);
    GT_MEMBER(u32, time_object, 0x4);
};

GT_STRUCT(Object_08A29C9C_pattern, 0x10) {
    GT_STRUCT_BEGIN(Object_08A29C9C_pattern, 0x10)
    GT_MEMBER(u32, word0, 0x0);
    GT_MEMBER(u32, word1, 0x4);
    GT_MEMBER(u32, word2, 0x8);
    GT_MEMBER(u32, word3, 0xc);
};

GT_STRUCT(Object_08A29C9C_text, 0x4) {
    GT_STRUCT_BEGIN(Object_08A29C9C_text, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A2AA84, 0x4) {
    GT_STRUCT_BEGIN(Object_08A2AA84, 0x4)
    GT_MEMBER(Ptr<Object_08ACBBA8>, netconf, 0x0);
};

GT_STRUCT(Object_08A2ADB4_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A2ADB4_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A2AEDC_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A2AEDC_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A2B004_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08A2B004_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A2B004_address, 0x6) {
    GT_STRUCT_BEGIN(Object_08A2B004_address, 0x6)
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
};

GT_STRUCT(Object_08A2B004_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08A2B004_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A2BA74_record, 0x10) {
    GT_STRUCT_BEGIN(Object_08A2BA74_record, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_08A2CCC8_number, 0x4) {
    GT_STRUCT_BEGIN(Object_08A2CCC8_number, 0x4)
    GT_MEMBER(Ptr<Object_08A2CCC8_number_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A2CCC8_number_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08A2CCC8_number_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08A2D14C, 0x18) {
    GT_STRUCT_BEGIN(Object_08A2D14C, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A2D1B8, 0x18) {
    GT_STRUCT_BEGIN(Object_08A2D1B8, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A2D764_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A2D764_3, 0x4)
    GT_MEMBER(Ptr<Object_08A2D764_object>, f0, 0x0);
};

GT_STRUCT(Object_08A2D764_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A2D764_object, 0x4)
    GT_MEMBER(Ptr<Object_08A2D764_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A2D764_object_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A2D764_object_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A2D9E8_handle, 0x8) {
    GT_STRUCT_BEGIN(Object_08A2D9E8_handle, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<u32>, f4, 0x4);
};

GT_STRUCT(Object_08A2E0A8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A2E0A8_3, 0x4)
    GT_MEMBER(Ptr<Object_08A2E0A8_object>, f0, 0x0);
};

GT_STRUCT(Object_08A2E0A8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A2E0A8_object, 0x4)
    GT_MEMBER(Ptr<Object_08A2E0A8_table>, method_table, 0x0);
};

GT_STRUCT(Object_08A2E0A8_table, 0x34) {
    GT_STRUCT_BEGIN(Object_08A2E0A8_table, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08A2E264_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08A2E264_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, timeout_second, 0x4);
};

GT_STRUCT(Object_08A2E410_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08A2E410_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A2E660_object, 0x18) {
    GT_STRUCT_BEGIN(Object_08A2E660_object, 0x18)
    GT_MEMBER(Ptr<Object_0885E194_2>, f14, 0x14);
};

GT_STRUCT(Object_08A2E6D4_object, 0x18) {
    GT_STRUCT_BEGIN(Object_08A2E6D4_object, 0x18)
    GT_MEMBER(Ptr<Object_08B088F0_1>, f14, 0x14);
};

GT_STRUCT(Object_08A2EDE4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A2EDE4_3, 0x4)
    GT_MEMBER(Ptr<Object_08A2EDE4_object>, f0, 0x0);
};

GT_STRUCT(Object_08A2EDE4_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A2EDE4_object, 0x4)
    GT_MEMBER(Ptr<Object_08A2EDE4_table>, method_table, 0x0);
};

GT_STRUCT(Object_08A2EDE4_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08A2EDE4_table, 0x10)
    GT_MEMBER(u32, method, 0xc);
};

GT_STRUCT(Object_08A2EEDC_element, 0x4) {
    GT_STRUCT_BEGIN(Object_08A2EEDC_element, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A2EEDC_given, 0x4) {
    GT_STRUCT_BEGIN(Object_08A2EEDC_given, 0x4)
    GT_MEMBER(Ptr<Object_08A2EEDC_element>, f0, 0x0);
};

GT_STRUCT(Object_08A2F1C8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A2F1C8_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A2F530_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A2F530_3, 0x4)
    GT_MEMBER(Ptr<Object_08A2F530_object>, f0, 0x0);
};

GT_STRUCT(Object_08A2F530_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A2F530_object, 0x4)
    GT_MEMBER(Ptr<Object_08A2F530_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A2F530_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08A2F530_object_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08A2F8A8_jobs, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A2F8A8_jobs, 0x1c)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Ptr<Object_08B0980C>, service, 0x18);
};

GT_STRUCT(Object_08A2FB84_3, 0x10) {
    GT_STRUCT_BEGIN(Object_08A2FB84_3, 0x10)
    GT_MEMBER(Ptr<Object_08A2FB84_object>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08A2FB84_lookup>, lookup, 0x4);
    GT_MEMBER(Ptr<Object_08A2FB84_object_8>, object_8, 0x8);
    GT_MEMBER(Ptr<Object_08A2FB84_object_c>, fC, 0xc);
};

GT_STRUCT(Object_08A2FB84_item, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A2FB84_item, 0x1c)
    GT_MEMBER(Ptr<u8>, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08A2FB84_lookup, 0x4) {
    GT_STRUCT_BEGIN(Object_08A2FB84_lookup, 0x4)
    GT_MEMBER(Ptr<Object_08A2FB84_lookup_0>, f0, 0x0);
};

GT_STRUCT(Object_08A2FB84_lookup_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A2FB84_lookup_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A2FB84_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A2FB84_object, 0x4)
    GT_MEMBER(Ptr<Object_08A2FB84_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A2FB84_object_0, 0x54) {
    GT_STRUCT_BEGIN(Object_08A2FB84_object_0, 0x54)
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_08A2FB84_object_8, 0x4) {
    GT_STRUCT_BEGIN(Object_08A2FB84_object_8, 0x4)
    GT_MEMBER(Ptr<Object_08A2FB84_object_8_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A2FB84_object_8_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08A2FB84_object_8_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08A2FB84_object_c, 0x4) {
    GT_STRUCT_BEGIN(Object_08A2FB84_object_c, 0x4)
    GT_MEMBER(Ptr<Object_08A2FB84_object_c_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A2FB84_object_c_0, 0x34) {
    GT_STRUCT_BEGIN(Object_08A2FB84_object_c_0, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08A2FE90_3, 0xc) {
    GT_STRUCT_BEGIN(Object_08A2FE90_3, 0xc)
    GT_MEMBER(Ptr<Object_08A2FE90_first>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08A2FE90_object>, f4, 0x4);
    GT_MEMBER(Ptr<Object_08A2FE90_object_v2>, f8, 0x8);
};

GT_STRUCT(Object_08A2FE90_first, 0x4) {
    GT_STRUCT_BEGIN(Object_08A2FE90_first, 0x4)
    GT_MEMBER(Ptr<Object_08A2FE90_first_0>, f0, 0x0);
};

GT_STRUCT(Object_08A2FE90_first_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A2FE90_first_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A2FE90_first_text, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A2FE90_first_text, 0x1c)
    GT_MEMBER(Ptr<u8>, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08A2FE90_head, 0xc) {
    GT_STRUCT_BEGIN(Object_08A2FE90_head, 0xc)
    GT_MEMBER(Object_08B60804, reference_count, 0x8);
};

GT_STRUCT(Object_08A2FE90_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A2FE90_object, 0x4)
    GT_MEMBER(Ptr<Object_08A2FE90_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A2FE90_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08A2FE90_object_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08A2FE90_object_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A2FE90_object_v2, 0x4)
    GT_MEMBER(Ptr<Object_08A2FE90_object_v2_0>, f0, 0x0);
};

GT_STRUCT(Object_08A2FE90_object_v2_0, 0x34) {
    GT_STRUCT_BEGIN(Object_08A2FE90_object_v2_0, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(mEngineSound, 0x1c) {
    GT_STRUCT_BEGIN(mEngineSound, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Object_08A25158_handle, handle, 0x14);
};

GT_STRUCT(mGameObjectManager, 0x18) {
    GT_STRUCT_BEGIN(mGameObjectManager, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(mPDINetwork, 0x14) {
    GT_STRUCT_BEGIN(mPDINetwork, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
};

GT_STRUCT(mPDINetworkUserId, 0x1c) {
    GT_STRUCT_BEGIN(mPDINetworkUserId, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Object_08A2D9E8_handle, member, 0x14);
};

GT_STRUCT(mSoundContext, 0x18) {
    GT_STRUCT_BEGIN(mSoundContext, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Object_08AB8644, global_instance, 0x14);
};

GT_STRUCT(mSoundEffect, 0x20) {
    GT_STRUCT_BEGIN(mSoundEffect, 0x20)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, second_sound, 0x14);
    GT_MEMBER(Ptr<Object_08ABBEF8>, first_sound, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
};

GT_STRUCT(mStreamPlayer, 0x20) {
    GT_STRUCT_BEGIN(mStreamPlayer, 0x20)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Ptr<Object_08A20858_object>, f14, 0x14);
    GT_MEMBER(u32, count, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

}  // namespace gt::game
