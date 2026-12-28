// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08970508, 0x64) {
    GT_STRUCT_BEGIN(Object_08970508, 0x64)
    GT_MEMBER(u32, f60, 0x60);
};

GT_STRUCT(Object_08970758, 0x118) {
    GT_STRUCT_BEGIN(Object_08970758, 0x118)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f74, 0x74);
    GT_MEMBER(u32, f78, 0x78);
    GT_MEMBER(u32, f7C, 0x7c);
    GT_MEMBER(u32, fDC, 0xdc);
    GT_MEMBER(Object_089B8804, fE8, 0xe8);
    GT_MEMBER(u32, f104, 0x104);
    GT_MEMBER(u32, f108, 0x108);
    GT_MEMBER(u32, f110, 0x110);
    GT_MEMBER(u32, f114, 0x114);
};

GT_STRUCT(Object_08970758_1, 0x40) {
    GT_STRUCT_BEGIN(Object_08970758_1, 0x40)
    GT_MEMBER(Ptr<Object_089FB5B4_vtable>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(Object_08C0A8A0, f14, 0x14);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_08970938_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08970938_1, 0x4)
    GT_MEMBER(Ptr<Object_08970938_table>, f0, 0x0);
};

GT_STRUCT(Object_08970938_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08970938_table, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089709D8, 0xe4) {
    GT_STRUCT_BEGIN(Object_089709D8, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08970A94_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08970A94_1, 0x4)
    GT_MEMBER(Ptr<Object_08970A94_table>, f0, 0x0);
};

GT_STRUCT(Object_08970A94_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08970A94_table, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08970B80_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08970B80_1, 0x4)
    GT_MEMBER(Ptr<Object_08970B80_table>, f0, 0x0);
};

GT_STRUCT(Object_08970B80_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08970B80_table, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08970E44_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08970E44_1, 0x4)
    GT_MEMBER(Ptr<Object_08970E44_vtable>, f0, 0x0);
};

GT_STRUCT(Object_08970E44_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_08970E44_vtable, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089711DC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089711DC_1, 0x4)
    GT_MEMBER(Ptr<Object_089711DC_vtable>, f0, 0x0);
};

GT_STRUCT(Object_089711DC_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_089711DC_vtable, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08971294_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08971294_1, 0x4)
    GT_MEMBER(Ptr<Object_08971294_table>, f0, 0x0);
};

GT_STRUCT(Object_08971294_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08971294_table, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08971404, 0xe4) {
    GT_STRUCT_BEGIN(Object_08971404, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_089717D0, 0xe4) {
    GT_STRUCT_BEGIN(Object_089717D0, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_0897188C, 0xe4) {
    GT_STRUCT_BEGIN(Object_0897188C, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08971948_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08971948_1, 0x4)
    GT_MEMBER(Ptr<Object_08971948_vtable>, f0, 0x0);
};

GT_STRUCT(Object_08971948_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_08971948_vtable, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08971F10_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08971F10_1, 0x4)
    GT_MEMBER(Ptr<Object_08971F10_table>, f0, 0x0);
};

GT_STRUCT(Object_08971F10_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08971F10_table, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089724D8, 0xe4) {
    GT_STRUCT_BEGIN(Object_089724D8, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_089724D8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089724D8_1, 0x4)
    GT_MEMBER(Ptr<Object_089724D8_vtable>, f0, 0x0);
};

GT_STRUCT(Object_089724D8_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_089724D8_vtable, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08972594, 0xe4) {
    GT_STRUCT_BEGIN(Object_08972594, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08972650_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08972650_1, 0x4)
    GT_MEMBER(Ptr<Object_08972650_vtable>, f0, 0x0);
};

GT_STRUCT(Object_08972650_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_08972650_vtable, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089727C0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089727C0_1, 0x4)
    GT_MEMBER(Ptr<Object_089727C0_vtable>, f0, 0x0);
};

GT_STRUCT(Object_089727C0_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_089727C0_vtable, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0897287C, 0xe4) {
    GT_STRUCT_BEGIN(Object_0897287C, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08972938, 0xe4) {
    GT_STRUCT_BEGIN(Object_08972938, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_089729F4, 0xe4) {
    GT_STRUCT_BEGIN(Object_089729F4, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08972B68_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08972B68_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08972D78, 0xcc) {
    GT_STRUCT_BEGIN(Object_08972D78, 0xcc)
    GT_MEMBER(u32, fC8, 0xc8);
};

GT_STRUCT(Object_089731F4, 0x74) {
    GT_STRUCT_BEGIN(Object_089731F4, 0x74)
    GT_MEMBER(u32, f70, 0x70);
};

GT_STRUCT(Object_08973368, 0xdc) {
    GT_STRUCT_BEGIN(Object_08973368, 0xdc)
    GT_MEMBER(u32, fD8, 0xd8);
};

GT_STRUCT(Object_0897341C, 0xd8) {
    GT_STRUCT_BEGIN(Object_0897341C, 0xd8)
    GT_MEMBER(u32, fD4, 0xd4);
};

GT_STRUCT(Object_08973898, 0xc8) {
    GT_STRUCT_BEGIN(Object_08973898, 0xc8)
    GT_MEMBER(u32, fC4, 0xc4);
};

GT_STRUCT(Object_08973B8C, 0x1c) {
    GT_STRUCT_BEGIN(Object_08973B8C, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08973B94, 0x28) {
    GT_STRUCT_BEGIN(Object_08973B94, 0x28)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08973C2C, 0x28) {
    GT_STRUCT_BEGIN(Object_08973C2C, 0x28)
    GT_MEMBER(Ptr<Object_0897B800_table>, f0, 0x0);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08973D2C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08973D2C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08973DD0, 0x28) {
    GT_STRUCT_BEGIN(Object_08973DD0, 0x28)
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08973E4C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08973E4C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08973F38_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08973F38_3, 0x4)
    GT_MEMBER(Ptr<Object_08973F38_object>, f0, 0x0);
};

GT_STRUCT(Object_08973F38_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08973F38_object, 0x4)
    GT_MEMBER(Ptr<Object_08973F38_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08973F38_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08973F38_object_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_089742E8, 0xb8) {
    GT_STRUCT_BEGIN(Object_089742E8, 0xb8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f7C, 0x7c);
    GT_MEMBER(u8, f8C, 0x8c);
    GT_MEMBER(u32, fA4, 0xa4);
    GT_MEMBER(Object_08BE5A78, fA8, 0xa8);
    GT_MEMBER(Ptr<Object_08974A14_current>, fB4, 0xb4);
};

GT_STRUCT(Object_08974310_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08974310_1, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08974310_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08974310_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08974310_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08974310_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0897434C, 0x60) {
    GT_STRUCT_BEGIN(Object_0897434C, 0x60)
    GT_MEMBER(Object_08BE5A78_1[2], f0, 0x0);
};

GT_STRUCT(Object_0897434C_1, 0xc) {
    GT_STRUCT_BEGIN(Object_0897434C_1, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0897434C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0897434C_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0897434C_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_0897434C_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08974558_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08974558_object, 0x4)
    GT_MEMBER(Ptr<Object_08974558_table>, f0, 0x0);
};

GT_STRUCT(Object_08974558_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08974558_result, 0x4)
    GT_MEMBER(Ptr<Object_08974558_resultTable>, f0, 0x0);
};

GT_STRUCT(Object_08974558_resultTable, 0x28) {
    GT_STRUCT_BEGIN(Object_08974558_resultTable, 0x28)
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08974558_table, 0x28) {
    GT_STRUCT_BEGIN(Object_08974558_table, 0x28)
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08974618, 0xac) {
    GT_STRUCT_BEGIN(Object_08974618, 0xac)
    GT_MEMBER(Ptr<Object_08974618_row>, fA8, 0xa8);
};

GT_STRUCT(Object_08974618_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08974618_1, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08974618_row, 0x30) {
    GT_STRUCT_BEGIN(Object_08974618_row, 0x30)
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
};

GT_STRUCT(Object_08974698, 0xac) {
    GT_STRUCT_BEGIN(Object_08974698, 0xac)
    GT_MEMBER(Ptr<Object_08974698_row>, fA8, 0xa8);
};

GT_STRUCT(Object_08974698_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08974698_1, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08974698_row, 0x30) {
    GT_STRUCT_BEGIN(Object_08974698_row, 0x30)
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
};

GT_STRUCT(Object_08974788, 0xac) {
    GT_STRUCT_BEGIN(Object_08974788, 0xac)
    GT_MEMBER(Ptr<Object_08974788_A8>, fA8, 0xa8);
};

GT_STRUCT(Object_08974788_result, 0x8) {
    GT_STRUCT_BEGIN(Object_08974788_result, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08974788_A8, 0x30) {
    GT_STRUCT_BEGIN(Object_08974788_A8, 0x30)
    GT_MEMBER(Object_08974788_result, f20, 0x20);
};

GT_STRUCT(Object_089747A4, 0xac) {
    GT_STRUCT_BEGIN(Object_089747A4, 0xac)
    GT_MEMBER(Ptr<Object_089747A4_A8>, fA8, 0xa8);
};

GT_STRUCT(Object_089747A4_result, 0x8) {
    GT_STRUCT_BEGIN(Object_089747A4_result, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089747A4_A8, 0x30) {
    GT_STRUCT_BEGIN(Object_089747A4_A8, 0x30)
    GT_MEMBER(Object_089747A4_result, f28, 0x28);
};

GT_STRUCT(Object_089747C0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089747C0_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0897482C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0897482C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08974A14_current, 0x4) {
    GT_STRUCT_BEGIN(Object_08974A14_current, 0x4)
    GT_MEMBER(Ptr<Object_08974A14_current_0>, f0, 0x0);
};

GT_STRUCT(Object_08974A14_current_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08974A14_current_0, 0x40)
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08975088_node, 0x10) {
    GT_STRUCT_BEGIN(Object_08975088_node, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08975088_node>, fC, 0xc);
};

GT_STRUCT(Object_089751CC_state, 0x18) {
    GT_STRUCT_BEGIN(Object_089751CC_state, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08975270_record, 0x18) {
    GT_STRUCT_BEGIN(Object_08975270_record, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089755D8, 0xb0) {
    GT_STRUCT_BEGIN(Object_089755D8, 0xb0)
    GT_MEMBER(Ptr<Object_089755D8_base>, fA8, 0xa8);
    GT_MEMBER(u32, fAC, 0xac);
};

GT_STRUCT(Object_089755D8_2, 0x8) {
    GT_STRUCT_BEGIN(Object_089755D8_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089755D8_base, 0x30) {
    GT_STRUCT_BEGIN(Object_089755D8_base, 0x30)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_089755D8_entry, 0x28) {
    GT_STRUCT_BEGIN(Object_089755D8_entry, 0x28)
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_089756C0, 0xb0) {
    GT_STRUCT_BEGIN(Object_089756C0, 0xb0)
    GT_MEMBER(Ptr<Object_089756C0_base>, fA8, 0xa8);
    GT_MEMBER(u32, fAC, 0xac);
};

GT_STRUCT(Object_089756C0_2, 0x8) {
    GT_STRUCT_BEGIN(Object_089756C0_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089756C0_base, 0x30) {
    GT_STRUCT_BEGIN(Object_089756C0_base, 0x30)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_089756C0_entry, 0x30) {
    GT_STRUCT_BEGIN(Object_089756C0_entry, 0x30)
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_089761DC, 0x8) {
    GT_STRUCT_BEGIN(Object_089761DC, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_089761DC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089761DC_object, 0x4)
    GT_MEMBER(Ptr<Object_089761DC_object_0>, f0, 0x0);
};

GT_STRUCT(Object_089761DC_object_0, 0x88) {
    GT_STRUCT_BEGIN(Object_089761DC_object_0, 0x88)
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(Object_089761DC_part, 0x4) {
    GT_STRUCT_BEGIN(Object_089761DC_part, 0x4)
    GT_MEMBER(Ptr<Object_089761DC_part_0>, f0, 0x0);
};

GT_STRUCT(Object_089761DC_part_0, 0x58) {
    GT_STRUCT_BEGIN(Object_089761DC_part_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_089762F4_1, 0x8) {
    GT_STRUCT_BEGIN(Object_089762F4_1, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_089762F4_elements, 0x0) {
    GT_STRUCT_BEGIN(Object_089762F4_elements, 0x0)
};

GT_STRUCT(Object_089763C0, 0x14) {
    GT_STRUCT_BEGIN(Object_089763C0, 0x14)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089765C0, 0x8) {
    GT_STRUCT_BEGIN(Object_089765C0, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089767F0, 0x3c) {
    GT_STRUCT_BEGIN(Object_089767F0, 0x3c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_089768CC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089768CC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08976D14, 0x120) {
    GT_STRUCT_BEGIN(Object_08976D14, 0x120)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, fE4, 0xe4);
    GT_MEMBER(u16, f118, 0x118);
    GT_MEMBER(u16, f11A, 0x11a);
    GT_MEMBER(u16, f11C, 0x11c);
    GT_MEMBER(u16, f11E, 0x11e);
};

GT_STRUCT(Object_08976DF0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08976DF0_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08976E5C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08976E5C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089771F4_14A, 0x2) {
    GT_STRUCT_BEGIN(Object_089771F4_14A, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_089771F4, 0x324) {
    GT_STRUCT_BEGIN(Object_089771F4, 0x324)
    GT_MEMBER(Ptr<Object_08977320_table>, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Object_089FD5AC, f18, 0x18);
    GT_MEMBER(Object_08ACD404_1, f48, 0x48);
    GT_MEMBER(u32, f144, 0x144);
    GT_MEMBER(u8, f148, 0x148);
    GT_MEMBER(u8, f149, 0x149);
    GT_MEMBER(Object_089771F4_14A[1], f14A, 0x14a);
    GT_MEMBER(float[1], f14C, 0x14c);
    GT_MEMBER(u32, f150, 0x150);
    GT_MEMBER(u8, f154, 0x154);
    GT_MEMBER(u8, f155, 0x155);
    GT_MEMBER(u16[1], f156, 0x156);
    GT_MEMBER(u8, f158, 0x158);
    GT_MEMBER(u8, f159, 0x159);
    GT_MEMBER(u8, f15A, 0x15a);
    GT_MEMBER(u8, f15B, 0x15b);
    GT_MEMBER(u32[1], f15C, 0x15c);
    GT_MEMBER(u8, f160, 0x160);
    GT_MEMBER(u32, f164, 0x164);
    GT_MEMBER(u32, f168, 0x168);
    GT_MEMBER(u32, f16C, 0x16c);
    GT_MEMBER(float, f170, 0x170);
    GT_MEMBER(u16, f174, 0x174);
    GT_MEMBER(u16, f176, 0x176);
    GT_MEMBER(u32, f178, 0x178);
    GT_MEMBER(u32, f17C, 0x17c);
    GT_MEMBER(Object_08BEDDC4, f184, 0x184);
    GT_MEMBER(Object_08BEDDC4, f18C, 0x18c);
    GT_MEMBER(u8, f198, 0x198);
    GT_MEMBER(u32[4], f19C, 0x19c);
    GT_MEMBER(u32, f1AC, 0x1ac);
    GT_MEMBER(u32, f1B0, 0x1b0);
    GT_MEMBER(u8, f1B4, 0x1b4);
    GT_MEMBER(u8, f1B5, 0x1b5);
    GT_MEMBER(u8, f202, 0x202);
    GT_MEMBER(u8, f203, 0x203);
    GT_MEMBER(Object_08B21AAC, f208, 0x208);
};

GT_STRUCT(Object_08977260, 0x184) {
    GT_STRUCT_BEGIN(Object_08977260, 0x184)
    GT_MEMBER(u32, f180, 0x180);
};

GT_STRUCT(Object_089772C0, 0x1c4) {
    GT_STRUCT_BEGIN(Object_089772C0, 0x1c4)
    GT_MEMBER(u32, f1B8, 0x1b8);
    GT_MEMBER(u32, f1BC, 0x1bc);
    GT_MEMBER(u32, f1C0, 0x1c0);
};

GT_STRUCT(Object_089772E0, 0x1d8) {
    GT_STRUCT_BEGIN(Object_089772E0, 0x1d8)
    GT_MEMBER(u32, f1C8, 0x1c8);
    GT_MEMBER(u32, f1CC, 0x1cc);
    GT_MEMBER(u32, f1D0, 0x1d0);
    GT_MEMBER(u32, f1D4, 0x1d4);
};

GT_STRUCT(Object_089772F4, 0x1d8) {
    GT_STRUCT_BEGIN(Object_089772F4, 0x1d8)
    GT_MEMBER(u32, f1C8, 0x1c8);
    GT_MEMBER(u32, f1CC, 0x1cc);
    GT_MEMBER(u32, f1D0, 0x1d0);
    GT_MEMBER(u32, f1D4, 0x1d4);
};

GT_STRUCT(Object_089772F4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089772F4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089772F4_2, 0x4) {
    GT_STRUCT_BEGIN(Object_089772F4_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089772F4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089772F4_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089772F4_4, 0x4) {
    GT_STRUCT_BEGIN(Object_089772F4_4, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08977320_table, 0x134) {
    GT_STRUCT_BEGIN(Object_08977320_table, 0x134)
    GT_MEMBER(u32, f10C, 0x10c);
    GT_MEMBER(u32, f118, 0x118);
    GT_MEMBER(u32, f130, 0x130);
};

GT_STRUCT(Object_089773D0_2, 0xfc) {
    GT_STRUCT_BEGIN(Object_089773D0_2, 0xfc)
    GT_MEMBER(Ptr<Object_089771F4>, f14, 0x14);
    GT_MEMBER(u32, f74, 0x74);
    GT_MEMBER(u32, f78, 0x78);
    GT_MEMBER(float, f7C, 0x7c);
    GT_MEMBER(u32, f80, 0x80);
    GT_MEMBER(u32, f84, 0x84);
    GT_MEMBER(float, f88, 0x88);
    GT_MEMBER(float, fE4, 0xe4);
    GT_MEMBER(float, fE8, 0xe8);
    GT_MEMBER(u8, fF8, 0xf8);
    GT_MEMBER(u8, fF9, 0xf9);
    GT_MEMBER(u8, fFA, 0xfa);
};

GT_STRUCT(Object_089773D0_base, 0x15c) {
    GT_STRUCT_BEGIN(Object_089773D0_base, 0x15c)
    GT_MEMBER(u8, f158, 0x158);
    GT_MEMBER(s8, f159, 0x159);
    GT_MEMBER(s8, f15A, 0x15a);
    GT_MEMBER(s8, f15B, 0x15b);
};

GT_STRUCT(Object_089775D8, 0x1b4) {
    GT_STRUCT_BEGIN(Object_089775D8, 0x1b4)
    GT_MEMBER(u32, f1B0, 0x1b0);
};

GT_STRUCT(Object_08977610, 0x1b4) {
    GT_STRUCT_BEGIN(Object_08977610, 0x1b4)
    GT_MEMBER(u32, f1B0, 0x1b0);
};

GT_STRUCT(Object_08977650, 0x184) {
    GT_STRUCT_BEGIN(Object_08977650, 0x184)
    GT_MEMBER(u32, f180, 0x180);
};

GT_STRUCT(Object_0897B108_t2, 0x8) {
    GT_STRUCT_BEGIN(Object_0897B108_t2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0897B108_v1_1e0, 0x14) {
    GT_STRUCT_BEGIN(Object_0897B108_v1_1e0, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08977674, 0x208) {
    GT_STRUCT_BEGIN(Object_08977674, 0x208)
    GT_MEMBER(Ptr<Object_08977674_0>, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Object_08BEDD64, f18, 0x18);
    GT_MEMBER(Object_08ACD7F4_1, f20, 0x20);
    GT_MEMBER(Object_0897B108_t2, f13C, 0x13c);
    GT_MEMBER(float, f170, 0x170);
    GT_MEMBER(u16, f174, 0x174);
    GT_MEMBER(u16, f176, 0x176);
    GT_MEMBER(u32, f178, 0x178);
    GT_MEMBER(u32, f17C, 0x17c);
    GT_MEMBER(Ptr<Object_089A94B8>, f180, 0x180);
    GT_MEMBER(Object_08BEDDC4, f184, 0x184);
    GT_MEMBER(Object_08BEDDC4, f18C, 0x18c);
    GT_MEMBER(u32, f194, 0x194);
    GT_MEMBER(u8, f198, 0x198);
    GT_MEMBER(u32, f1AC, 0x1ac);
    GT_MEMBER(u32, f1B0, 0x1b0);
    GT_MEMBER(u8, f1B4, 0x1b4);
    GT_MEMBER(u8, f1B5, 0x1b5);
    GT_MEMBER(u32, f1B8, 0x1b8);
    GT_MEMBER(Object_0897B108_v1_1e0, f1E0, 0x1e0);
    GT_MEMBER(u8, f200, 0x200);
    GT_MEMBER(u8, f201, 0x201);
    GT_MEMBER(u8, f202, 0x202);
    GT_MEMBER(u8, f203, 0x203);
    GT_MEMBER(u8, f204, 0x204);
};

GT_STRUCT(Object_08977674_0, 0x114) {
    GT_STRUCT_BEGIN(Object_08977674_0, 0x114)
    GT_MEMBER(u32, f110, 0x110);
};

GT_STRUCT(Object_0897767C_table, 0x170) {
    GT_STRUCT_BEGIN(Object_0897767C_table, 0x170)
    GT_MEMBER(u32, f16C, 0x16c);
};

GT_STRUCT(Object_0897767C_target, 0x70) {
    GT_STRUCT_BEGIN(Object_0897767C_target, 0x70)
    GT_MEMBER(Ptr<Object_0897767C_table>, f0, 0x0);
    GT_MEMBER(u8, f6E, 0x6e);
};

GT_STRUCT(Object_08977760, 0x1a0) {
    GT_STRUCT_BEGIN(Object_08977760, 0x1a0)
    GT_MEMBER(u32, f19C, 0x19c);
};

GT_STRUCT(Object_08977790, 0x1b5) {
    GT_STRUCT_BEGIN(Object_08977790, 0x1b5)
    GT_MEMBER(u8, f1B4, 0x1b4);
};

GT_STRUCT(Object_089777E0_table, 0x16c) {
    GT_STRUCT_BEGIN(Object_089777E0_table, 0x16c)
    GT_MEMBER(u32, f168, 0x168);
};

GT_STRUCT(Object_089777E0_target, 0x70) {
    GT_STRUCT_BEGIN(Object_089777E0_target, 0x70)
    GT_MEMBER(Ptr<Object_089777E0_table>, f0, 0x0);
    GT_MEMBER(u8, f6E, 0x6e);
};

GT_STRUCT(Object_0897783C_object, 0x24) {
    GT_STRUCT_BEGIN(Object_0897783C_object, 0x24)
    GT_MEMBER(Ptr<Object_08A7D710_table>, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(Ptr<u8>, f14, 0x14);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08977904_flag, 0x14b) {
    GT_STRUCT_BEGIN(Object_08977904_flag, 0x14b)
    GT_MEMBER(u8, f14A, 0x14a);
};

GT_STRUCT(Object_08977F54_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08977F54_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08978080_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08978080_2, 0x4)
    GT_MEMBER(Ptr<Object_08978080_object>, f0, 0x0);
};

GT_STRUCT(Object_08978080_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08978080_object, 0x4)
    GT_MEMBER(Ptr<Object_08978080_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08978080_object_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08978080_object_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_089780E0_3, 0x10) {
    GT_STRUCT_BEGIN(Object_089780E0_3, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089780E0_third, 0x4) {
    GT_STRUCT_BEGIN(Object_089780E0_third, 0x4)
    GT_MEMBER(Ptr<Object_089780E0_third_0>, f0, 0x0);
};

GT_STRUCT(Object_089780E0_third_0, 0x58) {
    GT_STRUCT_BEGIN(Object_089780E0_third_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08978248_3, 0x10) {
    GT_STRUCT_BEGIN(Object_08978248_3, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0897837C_3, 0x10) {
    GT_STRUCT_BEGIN(Object_0897837C_3, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089786D0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089786D0_3, 0x4)
    GT_MEMBER(Ptr<Object_089786D0_held>, f0, 0x0);
};

GT_STRUCT(Object_089786D0_held, 0x4) {
    GT_STRUCT_BEGIN(Object_089786D0_held, 0x4)
    GT_MEMBER(Ptr<Object_089786D0_held_0>, f0, 0x0);
};

GT_STRUCT(Object_089786D0_held_0, 0x40) {
    GT_STRUCT_BEGIN(Object_089786D0_held_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_0897876C_end_word, 0x4) {
    GT_STRUCT_BEGIN(Object_0897876C_end_word, 0x4)
    GT_MEMBER(u32[1], f0, 0x0);
};

GT_STRUCT(Object_0897876C_node, 0xc) {
    GT_STRUCT_BEGIN(Object_0897876C_node, 0xc)
    GT_MEMBER(Ptr<Object_0897876C_node>, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089788A8, 0x84) {
    GT_STRUCT_BEGIN(Object_089788A8, 0x84)
    GT_MEMBER(u32, f74, 0x74);
    GT_MEMBER(u32, f78, 0x78);
    GT_MEMBER(u32, f7C, 0x7c);
    GT_MEMBER(u32, f80, 0x80);
};

GT_STRUCT(Object_089788CC, 0x19c) {
    GT_STRUCT_BEGIN(Object_089788CC, 0x19c)
    GT_MEMBER(Object_089613A8, f184, 0x184);
};

GT_STRUCT(Object_089788CC_node, 0x0) {
    GT_STRUCT_BEGIN(Object_089788CC_node, 0x0)
};

GT_STRUCT(Object_08978950_bits, 0x14) {
    GT_STRUCT_BEGIN(Object_08978950_bits, 0x14)
    GT_MEMBER(Ptr<Object_08978950_destination>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08978950_destination, 0x4) {
    GT_STRUCT_BEGIN(Object_08978950_destination, 0x4)
    GT_MEMBER(u32[1], f0, 0x0);
};

GT_STRUCT(Object_08978D3C, 0x84) {
    GT_STRUCT_BEGIN(Object_08978D3C, 0x84)
    GT_MEMBER(Object_08BEDF34, f18, 0x18);
    GT_MEMBER(u32, f74, 0x74);
    GT_MEMBER(u32, f78, 0x78);
    GT_MEMBER(u32, f7C, 0x7c);
    GT_MEMBER(u32, f80, 0x80);
};

GT_STRUCT(Object_08978D3C_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08978D3C_node, 0xc)
    GT_MEMBER(Ptr<Object_08978D3C_node>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08978D3C_object>, f8, 0x8);
};

GT_STRUCT(Object_08978D3C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08978D3C_object, 0x4)
    GT_MEMBER(Ptr<Object_08978D3C_table>, f0, 0x0);
};

GT_STRUCT(Object_08978D3C_table, 0x10c) {
    GT_STRUCT_BEGIN(Object_08978D3C_table, 0x10c)
    GT_MEMBER(u32, f108, 0x108);
};

GT_STRUCT(Object_08978E78_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08978E78_3, 0x4)
    GT_MEMBER(Ptr<Object_08978E78_value>, f0, 0x0);
};

GT_STRUCT(Object_08978E78_object, 0x174) {
    GT_STRUCT_BEGIN(Object_08978E78_object, 0x174)
    GT_MEMBER(float, f170, 0x170);
};

GT_STRUCT(Object_08978E78_object_v2, 0x174) {
    GT_STRUCT_BEGIN(Object_08978E78_object_v2, 0x174)
    GT_MEMBER(float, f170, 0x170);
};

GT_STRUCT(Object_08978E78_value, 0x4) {
    GT_STRUCT_BEGIN(Object_08978E78_value, 0x4)
    GT_MEMBER(Ptr<Object_08978E78_value_0>, f0, 0x0);
};

GT_STRUCT(Object_08978E78_value_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08978E78_value_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08978F6C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08978F6C_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08978F6C_target, 0x176) {
    GT_STRUCT_BEGIN(Object_08978F6C_target, 0x176)
    GT_MEMBER(s16, f174, 0x174);
};

GT_STRUCT(Object_08978F6C_target_v2, 0x176) {
    GT_STRUCT_BEGIN(Object_08978F6C_target_v2, 0x176)
    GT_MEMBER(u16, f174, 0x174);
};

GT_STRUCT(Object_08979060_self, 0x178) {
    GT_STRUCT_BEGIN(Object_08979060_self, 0x178)
    GT_MEMBER(s16, f176, 0x176);
};

GT_STRUCT(Object_08979060_self_v2, 0x178) {
    GT_STRUCT_BEGIN(Object_08979060_self_v2, 0x178)
    GT_MEMBER(u16, f176, 0x176);
};

GT_STRUCT(Object_08979154_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08979154_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08979174_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08979174_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089795AC_list, 0x18) {
    GT_STRUCT_BEGIN(Object_089795AC_list, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089797C0, 0x0) {
    GT_STRUCT_BEGIN(Object_089797C0, 0x0)
};

GT_STRUCT(Object_089797C0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089797C0_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089798C0, 0x0) {
    GT_STRUCT_BEGIN(Object_089798C0, 0x0)
};

GT_STRUCT(Object_08979C60_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08979C60_object, 0x4)
    GT_MEMBER(Ptr<Object_08979C60_table>, f0, 0x0);
};

GT_STRUCT(Object_08979C60_table, 0xd0) {
    GT_STRUCT_BEGIN(Object_08979C60_table, 0xd0)
    GT_MEMBER(u32, fCC, 0xcc);
};

GT_STRUCT(Object_08979D50_first_source_bind_ranges, 0x8) {
    GT_STRUCT_BEGIN(Object_08979D50_first_source_bind_ranges, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08979D50_second_source_bind_ranges, 0x8) {
    GT_STRUCT_BEGIN(Object_08979D50_second_source_bind_ranges, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0897A244_second, 0x4) {
    GT_STRUCT_BEGIN(Object_0897A244_second, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0897A244_3, 0xc) {
    GT_STRUCT_BEGIN(Object_0897A244_3, 0xc)
    GT_MEMBER(Object_0880B184_2, f0, 0x0);
    GT_MEMBER(Object_0897A244_second, f4, 0x4);
    GT_MEMBER(Ptr<Object_0897A244_second_v2>, f8, 0x8);
};

GT_STRUCT(Object_0897A244_first, 0x4) {
    GT_STRUCT_BEGIN(Object_0897A244_first, 0x4)
    GT_MEMBER(Ptr<Object_0897A244_first_0>, f0, 0x0);
};

GT_STRUCT(Object_0897A244_first_0, 0x10) {
    GT_STRUCT_BEGIN(Object_0897A244_first_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0897A244_second_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_0897A244_second_v2, 0x4)
    GT_MEMBER(Ptr<Object_0897A244_second_v2_0>, f0, 0x0);
};

GT_STRUCT(Object_0897A244_second_v2_0, 0x10) {
    GT_STRUCT_BEGIN(Object_0897A244_second_v2_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0897A244_string_at_release, 0x4) {
    GT_STRUCT_BEGIN(Object_0897A244_string_at_release, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0897A244_table, 0x128) {
    GT_STRUCT_BEGIN(Object_0897A244_table, 0x128)
    GT_MEMBER(Object_08B487AC, f120, 0x120);
};

GT_STRUCT(Object_0897A8BC_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0897A8BC_3, 0x4)
    GT_MEMBER(Ptr<Object_0897A8BC_value>, f0, 0x0);
};

GT_STRUCT(Object_0897A8BC_table, 0x10) {
    GT_STRUCT_BEGIN(Object_0897A8BC_table, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0897A8BC_value, 0x4) {
    GT_STRUCT_BEGIN(Object_0897A8BC_value, 0x4)
    GT_MEMBER(Ptr<Object_0897A8BC_table>, f0, 0x0);
};

GT_STRUCT(Object_0897A9C4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0897A9C4_3, 0x4)
    GT_MEMBER(Ptr<Object_0897A9C4_slot_object>, f0, 0x0);
};

GT_STRUCT(Object_0897A9C4_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0897A9C4_object, 0x4)
    GT_MEMBER(Ptr<Object_0897A9C4_object_0>, f0, 0x0);
};

GT_STRUCT(Object_0897A9C4_object_0, 0x10c) {
    GT_STRUCT_BEGIN(Object_0897A9C4_object_0, 0x10c)
    GT_MEMBER(u32, f108, 0x108);
};

GT_STRUCT(Object_0897A9C4_slot_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0897A9C4_slot_object, 0x4)
    GT_MEMBER(Ptr<Object_0897A9C4_slot_object_0>, f0, 0x0);
};

GT_STRUCT(Object_0897A9C4_slot_object_0, 0x10) {
    GT_STRUCT_BEGIN(Object_0897A9C4_slot_object_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0897ABF8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0897ABF8_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0897AD70_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0897AD70_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0897AEE4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0897AEE4_3, 0x4)
    GT_MEMBER(Ptr<Object_0897AEE4_member>, f0, 0x0);
};

GT_STRUCT(Object_0897AEE4_member, 0x4) {
    GT_STRUCT_BEGIN(Object_0897AEE4_member, 0x4)
    GT_MEMBER(Ptr<Object_0897AEE4_member_0>, f0, 0x0);
};

GT_STRUCT(Object_0897AEE4_member_0, 0x10) {
    GT_STRUCT_BEGIN(Object_0897AEE4_member_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0897AFF0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0897AFF0_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0897AFF0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0897AFF0_object, 0x4)
    GT_MEMBER(Ptr<Object_0897AFF0_table>, f0, 0x0);
};

GT_STRUCT(Object_0897AFF0_table, 0x10c) {
    GT_STRUCT_BEGIN(Object_0897AFF0_table, 0x10c)
    GT_MEMBER(u32, f108, 0x108);
};

GT_STRUCT(Object_0897B108_a2, 0x8) {
    GT_STRUCT_BEGIN(Object_0897B108_a2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0897B108_a3, 0x50) {
    GT_STRUCT_BEGIN(Object_0897B108_a3, 0x50)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0897B108_a3_v2, 0x50) {
    GT_STRUCT_BEGIN(Object_0897B108_a3_v2, 0x50)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0897B5C0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0897B5C0_1, 0x4)
    GT_MEMBER(Ptr<Object_0897B5C0_object>, f0, 0x0);
};

GT_STRUCT(Object_0897B5C0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0897B5C0_object, 0x4)
    GT_MEMBER(Ptr<Object_0897B5C0_object_0>, f0, 0x0);
};

GT_STRUCT(Object_0897B5C0_object_0, 0x114) {
    GT_STRUCT_BEGIN(Object_0897B5C0_object_0, 0x114)
    GT_MEMBER(u32, f110, 0x110);
};

GT_STRUCT(Object_0897B6E4_node, 0x4) {
    GT_STRUCT_BEGIN(Object_0897B6E4_node, 0x4)
    GT_MEMBER(Ptr<Object_0897B6E4_table>, f0, 0x0);
};

GT_STRUCT(Object_0897B6E4_table, 0x10c) {
    GT_STRUCT_BEGIN(Object_0897B6E4_table, 0x10c)
    GT_MEMBER(u32, f108, 0x108);
};

GT_STRUCT(Object_0897BC08_begin_bit, 0x4) {
    GT_STRUCT_BEGIN(Object_0897BC08_begin_bit, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0897BC08_end_word, 0x4) {
    GT_STRUCT_BEGIN(Object_0897BC08_end_word, 0x4)
    GT_MEMBER(Ptr<u32>, f0, 0x0);
};

GT_STRUCT(Object_0897BC08_end_bit, 0x4) {
    GT_STRUCT_BEGIN(Object_0897BC08_end_bit, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0897BC08_limit, 0x4) {
    GT_STRUCT_BEGIN(Object_0897BC08_limit, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0897B800_bits, 0x14) {
    GT_STRUCT_BEGIN(Object_0897B800_bits, 0x14)
    GT_MEMBER(Ptr<Object_0897BC08_begin_now>, f0, 0x0);
    GT_MEMBER(Object_0897BC08_begin_bit, f4, 0x4);
    GT_MEMBER(Object_0897BC08_end_word, f8, 0x8);
    GT_MEMBER(Object_0897BC08_end_bit, fC, 0xc);
    GT_MEMBER(Object_0897BC08_limit, f10, 0x10);
};

GT_STRUCT(Object_0897B800_first, 0x18) {
    GT_STRUCT_BEGIN(Object_0897B800_first, 0x18)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0897B800_node, 0x0) {
    GT_STRUCT_BEGIN(Object_0897B800_node, 0x0)
};

GT_STRUCT(Object_0897B800_node_v2, 0x18) {
    GT_STRUCT_BEGIN(Object_0897B800_node_v2, 0x18)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0897B800_node_v3, 0x0) {
    GT_STRUCT_BEGIN(Object_0897B800_node_v3, 0x0)
};

GT_STRUCT(Object_0897B800_node_v4, 0x18) {
    GT_STRUCT_BEGIN(Object_0897B800_node_v4, 0x18)
    GT_MEMBER(Ptr<Object_0897B800_node_v4>, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0897B800_node_v5, 0x0) {
    GT_STRUCT_BEGIN(Object_0897B800_node_v5, 0x0)
};

GT_STRUCT(Object_0897B800_object, 0x15) {
    GT_STRUCT_BEGIN(Object_0897B800_object, 0x15)
    GT_MEMBER(u8, f14, 0x14);
};

GT_STRUCT(Object_0897B800_table, 0x110) {
    GT_STRUCT_BEGIN(Object_0897B800_table, 0x110)
    GT_MEMBER(u32, f10C, 0x10c);
};

GT_STRUCT(Object_0897BC08_advanced, 0x0) {
    GT_STRUCT_BEGIN(Object_0897BC08_advanced, 0x0)
};

GT_STRUCT(Object_0897BC08_begin_now, 0x8) {
    GT_STRUCT_BEGIN(Object_0897BC08_begin_now, 0x8)
    GT_MEMBER(u32[2], f0, 0x0);
};

GT_STRUCT(Object_0897BFEC_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_0897BFEC_holder, 0x4)
    GT_MEMBER(Ptr<Object_0897BFEC_holder_0>, f0, 0x0);
};

GT_STRUCT(Object_0897BFEC_holder_0, 0xc8) {
    GT_STRUCT_BEGIN(Object_0897BFEC_holder_0, 0xc8)
    GT_MEMBER(u32, fC4, 0xc4);
};

GT_STRUCT(Object_0897C460_record, 0x14a) {
    GT_STRUCT_BEGIN(Object_0897C460_record, 0x14a)
    GT_MEMBER(u8, f148, 0x148);
    GT_MEMBER(s8, f149, 0x149);
};

GT_STRUCT(Object_0897C698_cursor, 0x8) {
    GT_STRUCT_BEGIN(Object_0897C698_cursor, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0897C698_cursor_v2, 0x8) {
    GT_STRUCT_BEGIN(Object_0897C698_cursor_v2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0897C698_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_0897C698_entry, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0897C698_entry_v2, 0x8) {
    GT_STRUCT_BEGIN(Object_0897C698_entry_v2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0897C698_entry_v3, 0x8) {
    GT_STRUCT_BEGIN(Object_0897C698_entry_v3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0897C698_entry_v4, 0x8) {
    GT_STRUCT_BEGIN(Object_0897C698_entry_v4, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0897CE9C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0897CE9C_object, 0x4)
    GT_MEMBER(Ptr<Object_0897CE9C_object_0>, f0, 0x0);
};

GT_STRUCT(Object_0897CE9C_object_0, 0x1c) {
    GT_STRUCT_BEGIN(Object_0897CE9C_object_0, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_0897CE9C_other, 0x4) {
    GT_STRUCT_BEGIN(Object_0897CE9C_other, 0x4)
    GT_MEMBER(Ptr<Object_0897CE9C_other_0>, f0, 0x0);
};

GT_STRUCT(Object_0897CE9C_other_0, 0x1c) {
    GT_STRUCT_BEGIN(Object_0897CE9C_other_0, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_0897D4AC, 0x10) {
    GT_STRUCT_BEGIN(Object_0897D4AC, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0897D520, 0x10) {
    GT_STRUCT_BEGIN(Object_0897D520, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0897D534, 0x10) {
    GT_STRUCT_BEGIN(Object_0897D534, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0897D5D0_0, 0x14) {
    GT_STRUCT_BEGIN(Object_0897D5D0_0, 0x14)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_0897D704, 0x28) {
    GT_STRUCT_BEGIN(Object_0897D704, 0x28)
    GT_MEMBER(Object_089C3CF0, f14, 0x14);
};

GT_STRUCT(Object_0897D738_m, 0x24) {
    GT_STRUCT_BEGIN(Object_0897D738_m, 0x24)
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

GT_STRUCT(Object_0897D738, 0x38) {
    GT_STRUCT_BEGIN(Object_0897D738, 0x38)
    GT_MEMBER(Object_0897D738_m, f14, 0x14);
};

GT_STRUCT(Object_0897D76C_matrix, 0x24) {
    GT_STRUCT_BEGIN(Object_0897D76C_matrix, 0x24)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
};

GT_STRUCT(Object_0897D76C, 0x38) {
    GT_STRUCT_BEGIN(Object_0897D76C, 0x38)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Object_0897D76C_matrix, f14, 0x14);
};

GT_STRUCT(Object_0897DAA4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0897DAA4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0897DDBC_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0897DDBC_3, 0x4)
    GT_MEMBER(Ptr<Object_0897DDBC_3_0>, f0, 0x0);
};

GT_STRUCT(Object_0897DDBC_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_0897DDBC_3_0, 0x4)
    GT_MEMBER(Ptr<Object_0897DDBC_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_0897DDBC_3_0_0, 0x58) {
    GT_STRUCT_BEGIN(Object_0897DDBC_3_0_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_0897E21C_table, 0x40c0) {
    GT_STRUCT_BEGIN(Object_0897E21C_table, 0x40c0)
    GT_MEMBER(Ptr<Object_08808D54>, f40BC, 0x40bc);
};

GT_STRUCT(Object_0897E2C8, 0x0) {
    GT_STRUCT_BEGIN(Object_0897E2C8, 0x0)
};

GT_STRUCT(Object_0897E2E0, 0x240) {
    GT_STRUCT_BEGIN(Object_0897E2E0, 0x240)
    GT_MEMBER(Ptr<Object_08982BE8_vtable>, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Object_0897D5D0, f38, 0x38);
    GT_MEMBER(u32, f1E0, 0x1e0);
    GT_MEMBER(u32, f1E4, 0x1e4);
    GT_MEMBER(u32, f1EC, 0x1ec);
    GT_MEMBER(u32, f1F4, 0x1f4);
    GT_MEMBER(u8, f1FC, 0x1fc);
    GT_MEMBER(float, f200, 0x200);
    GT_MEMBER(Object_08B29034, f21C, 0x21c);
    GT_MEMBER(Object_08B29034, f228, 0x228);
    GT_MEMBER(float, f234, 0x234);
    GT_MEMBER(float, f238, 0x238);
    GT_MEMBER(float, f23C, 0x23c);
};

GT_STRUCT(Object_0897E39C, 0x210) {
    GT_STRUCT_BEGIN(Object_0897E39C, 0x210)
    GT_MEMBER(float, f208, 0x208);
    GT_MEMBER(float, f20C, 0x20c);
};

GT_STRUCT(Object_0897E4F0_1, 0xc) {
    GT_STRUCT_BEGIN(Object_0897E4F0_1, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0897E4F0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0897E4F0_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0897E4F0_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_0897E4F0_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0897E6A4, 0x1f0) {
    GT_STRUCT_BEGIN(Object_0897E6A4, 0x1f0)
    GT_MEMBER(u32, f1E0, 0x1e0);
};

GT_STRUCT(Object_0897E72C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0897E72C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0897E798_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0897E798_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0897F128_table, 0x40ec) {
    GT_STRUCT_BEGIN(Object_0897F128_table, 0x40ec)
    GT_MEMBER(Ptr<Object_08808D54>, f40E8, 0x40e8);
};

GT_STRUCT(Object_0897F34C_slot_release, 0x4) {
    GT_STRUCT_BEGIN(Object_0897F34C_slot_release, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0897F474_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0897F474_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0897F54C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0897F54C_3, 0x4)
    GT_MEMBER(Ptr<Object_0897F54C_held>, f0, 0x0);
};

GT_STRUCT(Object_0897F54C_held, 0x4) {
    GT_STRUCT_BEGIN(Object_0897F54C_held, 0x4)
    GT_MEMBER(Ptr<Object_0897F54C_held_0>, f0, 0x0);
};

GT_STRUCT(Object_0897F54C_held_0, 0x10) {
    GT_STRUCT_BEGIN(Object_0897F54C_held_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0897F6A4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0897F6A4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0897F6A4_first, 0x18) {
    GT_STRUCT_BEGIN(Object_0897F6A4_first, 0x18)
    GT_MEMBER(Object_089613A8, f0, 0x0);
};

GT_STRUCT(Object_0897F6A4_shorter, 0x4) {
    GT_STRUCT_BEGIN(Object_0897F6A4_shorter, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0897F89C_a3, 0x4) {
    GT_STRUCT_BEGIN(Object_0897F89C_a3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0897F89C_hd, 0x18) {
    GT_STRUCT_BEGIN(Object_0897F89C_hd, 0x18)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0897FFA4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0897FFA4_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

}  // namespace gt::game
