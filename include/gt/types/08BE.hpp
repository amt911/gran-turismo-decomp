// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08BE0010_last_block, 0x4) {
    GT_STRUCT_BEGIN(Object_08BE0010_last_block, 0x4)
    GT_MEMBER(Ptr<Object_08BE0010_vtable>, f0, 0x0);
};

GT_STRUCT(Object_08BE0010_vtable, 0x10) {
    GT_STRUCT_BEGIN(Object_08BE0010_vtable, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BE03BC_last_block, 0x4) {
    GT_STRUCT_BEGIN(Object_08BE03BC_last_block, 0x4)
    GT_MEMBER(Ptr<Object_08BE03BC_vtable>, f0, 0x0);
};

GT_STRUCT(Object_08BE03BC_vtable, 0x10) {
    GT_STRUCT_BEGIN(Object_08BE03BC_vtable, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BE0548, 0x18) {
    GT_STRUCT_BEGIN(Object_08BE0548, 0x18)
    GT_MEMBER(Ptr<Object_08BE0548_target>, f8, 0x8);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(Ptr<Object_08BE0548>, f14, 0x14);
};

GT_STRUCT(Object_08BE0548_target, 0x7c) {
    GT_STRUCT_BEGIN(Object_08BE0548_target, 0x7c)
    GT_MEMBER(u32, f6C, 0x6c);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(u32, f74, 0x74);
    GT_MEMBER(Ptr<Object_08BE0548>, f78, 0x78);
};

GT_STRUCT(Object_08BE0590, 0xc) {
    GT_STRUCT_BEGIN(Object_08BE0590, 0xc)
    GT_MEMBER(Ptr<Object_08BE0590_result>, f8, 0x8);
};

GT_STRUCT(Object_08BE0590_result, 0x7c) {
    GT_STRUCT_BEGIN(Object_08BE0590_result, 0x7c)
    GT_MEMBER(u32, f6C, 0x6c);
    GT_MEMBER(Ptr<Object_08BE0590>, f70, 0x70);
    GT_MEMBER(u32, f74, 0x74);
    GT_MEMBER(Ptr<Object_08BE0590>, f78, 0x78);
};

GT_STRUCT(Object_08BE05E4, 0x18) {
    GT_STRUCT_BEGIN(Object_08BE05E4, 0x18)
    GT_MEMBER(Ptr<Object_08BE05E4_target>, f8, 0x8);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(Ptr<Object_08BE05E4>, f14, 0x14);
};

GT_STRUCT(Object_08BE05E4_target, 0x7c) {
    GT_STRUCT_BEGIN(Object_08BE05E4_target, 0x7c)
    GT_MEMBER(u32, f6C, 0x6c);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(u32, f74, 0x74);
    GT_MEMBER(Ptr<Object_08BE05E4>, f78, 0x78);
};

GT_STRUCT(Object_08BE0614, 0xc) {
    GT_STRUCT_BEGIN(Object_08BE0614, 0xc)
    GT_MEMBER(Ptr<Object_08BE0614_result>, f8, 0x8);
};

GT_STRUCT(Object_08BE0614_result, 0x7c) {
    GT_STRUCT_BEGIN(Object_08BE0614_result, 0x7c)
    GT_MEMBER(u32, f6C, 0x6c);
    GT_MEMBER(Ptr<Object_08BE0614>, f70, 0x70);
    GT_MEMBER(u32, f74, 0x74);
    GT_MEMBER(Ptr<Object_08BE0614>, f78, 0x78);
};

GT_STRUCT(Object_08BE0668, 0x14) {
    GT_STRUCT_BEGIN(Object_08BE0668, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08BE0828_2>, fC, 0xc);
    GT_MEMBER(Ptr<Object_0890A188_user>, f10, 0x10);
};

GT_STRUCT(Object_08BE0668_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08BE0668_table, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BE068C, 0x14) {
    GT_STRUCT_BEGIN(Object_08BE068C, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08BE079C_2>, fC, 0xc);
    GT_MEMBER(Ptr<Object_08961EF0_owner>, f10, 0x10);
};

GT_STRUCT(Object_08BE068C_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08BE068C_table, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BE06B0, 0x14) {
    GT_STRUCT_BEGIN(Object_08BE06B0, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BE06B0_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08BE06B0_entry, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BE0724_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08BE0724_target, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BE079C_2, 0x88) {
    GT_STRUCT_BEGIN(Object_08BE079C_2, 0x88)
    GT_MEMBER(Ptr<Object_08BE068C_table>, f0, 0x0);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(Ptr<Object_088737EC_result>, f40, 0x40);
    GT_MEMBER(Ptr<Object_08873ADC_node>, f44, 0x44);
    GT_MEMBER(u32, f48, 0x48);
    GT_MEMBER(Ptr<Object_08873ADC_node>, f4C, 0x4c);
    GT_MEMBER(Object_08B93CD8, f50, 0x50);
    GT_MEMBER(u32, f54, 0x54);
    GT_MEMBER(u32, f58, 0x58);
    GT_MEMBER(u32, f5C, 0x5c);
    GT_MEMBER(u32, f60, 0x60);
    GT_MEMBER(u32, f64, 0x64);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(u32, f74, 0x74);
    GT_MEMBER(u32, f78, 0x78);
    GT_MEMBER(u32, f7C, 0x7c);
    GT_MEMBER(u32, f80, 0x80);
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(Object_08BE0828_2, 0x6c) {
    GT_STRUCT_BEGIN(Object_08BE0828_2, 0x6c)
    GT_MEMBER(Ptr<Object_08BE0668_table>, f0, 0x0);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(Ptr<Object_08863348_first_data>, f40, 0x40);
    GT_MEMBER(Ptr<Object_088D8B20_previous>, f44, 0x44);
    GT_MEMBER(Ptr<Object_088D8B20_middle>, f48, 0x48);
    GT_MEMBER(Ptr<Object_088D8B20_previous>, f4C, 0x4c);
    GT_MEMBER(Object_08B93CD8, f50, 0x50);
    GT_MEMBER(u32, f54, 0x54);
    GT_MEMBER(u32, f58, 0x58);
    GT_MEMBER(u32, f5C, 0x5c);
    GT_MEMBER(u32, f64, 0x64);
    GT_MEMBER(u32, f68, 0x68);
};

GT_STRUCT(Object_08BE09C0, 0x38) {
    GT_STRUCT_BEGIN(Object_08BE09C0, 0x38)
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_08BE0FC4, 0x38) {
    GT_STRUCT_BEGIN(Object_08BE0FC4, 0x38)
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_08BE13DC, 0x8) {
    GT_STRUCT_BEGIN(Object_08BE13DC, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BC0DA8_block>, f4, 0x4);
};

GT_STRUCT(Object_08BE1430, 0x38) {
    GT_STRUCT_BEGIN(Object_08BE1430, 0x38)
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_08BE1430_this_ptr, 0x4) {
    GT_STRUCT_BEGIN(Object_08BE1430_this_ptr, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BE1528, 0x8) {
    GT_STRUCT_BEGIN(Object_08BE1528, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BC0DA8_block>, f4, 0x4);
};

GT_STRUCT(Object_08BE16D0, 0x38) {
    GT_STRUCT_BEGIN(Object_08BE16D0, 0x38)
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_08BE27C4_found, 0x8) {
    GT_STRUCT_BEGIN(Object_08BE27C4_found, 0x8)
    GT_MEMBER(Ptr<Object_08BBD3B4>, f0, 0x0);
    GT_MEMBER(Ptr<Object_088AFBA4_owner_v2>, f4, 0x4);
};

GT_STRUCT(Object_08BE38CC_member, 0x8) {
    GT_STRUCT_BEGIN(Object_08BE38CC_member, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BE3B38_node, 0x1c) {
    GT_STRUCT_BEGIN(Object_08BE3B38_node, 0x1c)
    GT_MEMBER(Ptr<Object_08BE3B38_node>, f8, 0x8);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08BE3BC0, 0x14) {
    GT_STRUCT_BEGIN(Object_08BE3BC0, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BE3BD0_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_08BE3BD0_1, 0x1c)
    GT_MEMBER(Ptr<Object_08BE3BD0_head>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BE3BD0_1>, f4, 0x4);
    GT_MEMBER(Ptr<Object_08BE3BD0_1>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08BE3BD0_1>, fC, 0xc);
    GT_MEMBER(Ptr<Object_08BE3BD0_1>, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08BE3F0C_head, 0x1c) {
    GT_STRUCT_BEGIN(Object_08BE3F0C_head, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BE3F0C_head>, f4, 0x4);
    GT_MEMBER(Ptr<Object_08BE3F0C_head>, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08BE41B0, 0x10) {
    GT_STRUCT_BEGIN(Object_08BE41B0, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08BE45C4>, fC, 0xc);
};

GT_STRUCT(Object_08BE41F4, 0x10) {
    GT_STRUCT_BEGIN(Object_08BE41F4, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08962918>, fC, 0xc);
};

GT_STRUCT(Object_08BE427C, 0x24) {
    GT_STRUCT_BEGIN(Object_08BE427C, 0x24)
    GT_MEMBER(Ptr<Object_08BE427C>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BE427C>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08BE427C_owner>, f10, 0x10);
    GT_MEMBER(Object_08BBD1B8, f18, 0x18);
};

GT_STRUCT(Object_08BE427C_element, 0x8) {
    GT_STRUCT_BEGIN(Object_08BE427C_element, 0x8)
    GT_MEMBER(Ptr<Object_08BE427C_element_0>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BE427C_element>, f4, 0x4);
};

GT_STRUCT(Object_08BE427C_element_0, 0x8) {
    GT_STRUCT_BEGIN(Object_08BE427C_element_0, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BE427C_owner, 0xc) {
    GT_STRUCT_BEGIN(Object_08BE427C_owner, 0xc)
    GT_MEMBER(Ptr<Object_08BE427C_owner_0>, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08BE427C_owner_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08BE427C_owner_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BE43B0, 0x8) {
    GT_STRUCT_BEGIN(Object_08BE43B0, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BE43B0_counted>, f4, 0x4);
};

GT_STRUCT(Object_08BE43B0_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BE43B0_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BE43B0_counted>, f4, 0x4);
};

GT_STRUCT(Object_08BE43B0_counted, 0x8) {
    GT_STRUCT_BEGIN(Object_08BE43B0_counted, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BE43E4, 0x8) {
    GT_STRUCT_BEGIN(Object_08BE43E4, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BE3BC0>, f4, 0x4);
};

GT_STRUCT(Object_08BE449C, 0x8) {
    GT_STRUCT_BEGIN(Object_08BE449C, 0x8)
    GT_MEMBER(Ptr<Object_08962918>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BE41F4>, f4, 0x4);
};

GT_STRUCT(Object_08BE45C4, 0x15c) {
    GT_STRUCT_BEGIN(Object_08BE45C4, 0x15c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BE476C_counted>, f4, 0x4);
    GT_MEMBER(Object_08B2C2E0, f8, 0x8);
    GT_MEMBER(u32, f68, 0x68);
    GT_MEMBER(Object_08ACD404_1, f6C, 0x6c);
};

GT_STRUCT(Object_08BE476C, 0x8) {
    GT_STRUCT_BEGIN(Object_08BE476C, 0x8)
    GT_MEMBER(Ptr<Object_08BE45C4>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BE476C_holder>, f4, 0x4);
};

GT_STRUCT(Object_08BE476C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BE476C_1, 0x8)
    GT_MEMBER(Ptr<Object_08BE476C_owner>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BE476C_counted>, f4, 0x4);
};

GT_STRUCT(Object_08BE476C_block, 0x18) {
    GT_STRUCT_BEGIN(Object_08BE476C_block, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Ptr<Object_08BE476C_owner>, f10, 0x10);
    GT_MEMBER(Ptr<Object_08BE476C_counted>, f14, 0x14);
};

GT_STRUCT(Object_08BE476C_counted, 0xc) {
    GT_STRUCT_BEGIN(Object_08BE476C_counted, 0xc)
    GT_MEMBER(Ptr<Object_08BE476C_counted_0>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08BE476C_counted_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08BE476C_counted_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BE476C_holder, 0x10) {
    GT_STRUCT_BEGIN(Object_08BE476C_holder, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08BE45C4>, fC, 0xc);
};

GT_STRUCT(Object_08BE476C_owner, 0x15c) {
    GT_STRUCT_BEGIN(Object_08BE476C_owner, 0x15c)
    GT_MEMBER(Object_08B2C2E0, f8, 0x8);
    GT_MEMBER(u32, f68, 0x68);
    GT_MEMBER(Object_08ACD404_1, f6C, 0x6c);
};

GT_STRUCT(Object_08BE4C7C, 0x1c) {
    GT_STRUCT_BEGIN(Object_08BE4C7C, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08BE4CA4, 0x18) {
    GT_STRUCT_BEGIN(Object_08BE4CA4, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08BE4DF4, 0x99) {
    GT_STRUCT_BEGIN(Object_08BE4DF4, 0x99)
    GT_MEMBER(u8, f98, 0x98);
};

GT_STRUCT(Object_08BE4DFC, 0x94) {
    GT_STRUCT_BEGIN(Object_08BE4DFC, 0x94)
    GT_MEMBER(Object_089B8804, f78, 0x78);
};

GT_STRUCT(Object_08BE4E04, 0x94) {
    GT_STRUCT_BEGIN(Object_08BE4E04, 0x94)
    GT_MEMBER(Object_089B8804, f78, 0x78);
};

GT_STRUCT(Object_08BE4E0C, 0x94) {
    GT_STRUCT_BEGIN(Object_08BE4E0C, 0x94)
    GT_MEMBER(Object_089B8804, f78, 0x78);
};

GT_STRUCT(Object_08BE4E14, 0x94) {
    GT_STRUCT_BEGIN(Object_08BE4E14, 0x94)
    GT_MEMBER(Object_089B8804, f78, 0x78);
};

GT_STRUCT(Object_08BE4E1C, 0x94) {
    GT_STRUCT_BEGIN(Object_08BE4E1C, 0x94)
    GT_MEMBER(Object_089B8804, f78, 0x78);
};

GT_STRUCT(Object_08BE571C_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08BE571C_1, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BE571C_member, 0x14) {
    GT_STRUCT_BEGIN(Object_08BE571C_member, 0x14)
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BE58C0_result, 0x28) {
    GT_STRUCT_BEGIN(Object_08BE58C0_result, 0x28)
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
};

GT_STRUCT(Object_08BE58F0, 0x30) {
    GT_STRUCT_BEGIN(Object_08BE58F0, 0x30)
    GT_MEMBER(Ptr<Object_08BE58F0_0>, f0, 0x0);
};

GT_STRUCT(Object_08BE58F0_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08BE58F0_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BE5988_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08BE5988_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BE59D4, 0x80) {
    GT_STRUCT_BEGIN(Object_08BE59D4, 0x80)
    GT_MEMBER(Ptr<Object_08BE59D4_0>, f0, 0x0);
    GT_MEMBER(u32[7], f4, 0x4);
    GT_MEMBER(Object_08C11318_target_assign_part, f20, 0x20);
};

GT_STRUCT(Object_08BE59D4_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08BE59D4_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BE5B74, 0x40) {
    GT_STRUCT_BEGIN(Object_08BE5B74, 0x40)
    GT_MEMBER(Ptr<Object_08BE5B74_0>, f0, 0x0);
};

GT_STRUCT(Object_08BE5B74_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08BE5B74_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BE5BC0, 0x30) {
    GT_STRUCT_BEGIN(Object_08BE5BC0, 0x30)
    GT_MEMBER(Ptr<Object_08BE5BC0_0>, f0, 0x0);
};

GT_STRUCT(Object_08BE5BC0_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08BE5BC0_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BE5C0C, 0x28) {
    GT_STRUCT_BEGIN(Object_08BE5C0C, 0x28)
    GT_MEMBER(Ptr<Object_08BE5C0C_0>, f0, 0x0);
};

GT_STRUCT(Object_08BE5C0C_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08BE5C0C_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BE5C58, 0x60) {
    GT_STRUCT_BEGIN(Object_08BE5C58, 0x60)
    GT_MEMBER(Ptr<Object_08BE5C58_0>, f0, 0x0);
};

GT_STRUCT(Object_08BE5C58_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08BE5C58_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BE5CB8_2, 0x40) {
    GT_STRUCT_BEGIN(Object_08BE5CB8_2, 0x40)
    GT_MEMBER(Object_089F7BD4_1, f20, 0x20);
    GT_MEMBER(Object_089F7BD4_1, f30, 0x30);
};

GT_STRUCT(Object_08BE5DC0_2, 0x28) {
    GT_STRUCT_BEGIN(Object_08BE5DC0_2, 0x28)
    GT_MEMBER(u32[2], f4, 0x4);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
};

GT_STRUCT(Object_08BE5EA0_1, 0x28) {
    GT_STRUCT_BEGIN(Object_08BE5EA0_1, 0x28)
    GT_MEMBER(u32[9], f4, 0x4);
};

GT_STRUCT(Object_08BE5EA0_2, 0x28) {
    GT_STRUCT_BEGIN(Object_08BE5EA0_2, 0x28)
    GT_MEMBER(u32[7], f4, 0x4);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08BE5F04, 0x30) {
    GT_STRUCT_BEGIN(Object_08BE5F04, 0x30)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
};

GT_STRUCT(Object_08BE5F04_1, 0x30) {
    GT_STRUCT_BEGIN(Object_08BE5F04_1, 0x30)
    GT_MEMBER(u32[11], f4, 0x4);
};

GT_STRUCT(Object_08BE6028, 0x20) {
    GT_STRUCT_BEGIN(Object_08BE6028, 0x20)
    GT_MEMBER(Object_089F9B34_result[1], f0, 0x0);
};

GT_STRUCT(Object_08BE6028_2, 0x14) {
    GT_STRUCT_BEGIN(Object_08BE6028_2, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BE6200_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08BE6200_1, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BE642C_field, 0x30) {
    GT_STRUCT_BEGIN(Object_08BE642C_field, 0x30)
    GT_MEMBER(float, f0, 0x0);
};

GT_STRUCT(Object_08BE642C, 0x5c) {
    GT_STRUCT_BEGIN(Object_08BE642C, 0x5c)
    GT_MEMBER(Object_08BE642C_field, f2C, 0x2c);
};

GT_STRUCT(Object_08BE642C_2, 0x30) {
    GT_STRUCT_BEGIN(Object_08BE642C_2, 0x30)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
};

GT_STRUCT(Object_08BE654C_2, 0x30) {
    GT_STRUCT_BEGIN(Object_08BE654C_2, 0x30)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
};

GT_STRUCT(Object_08BE65E0_2, 0x30) {
    GT_STRUCT_BEGIN(Object_08BE65E0_2, 0x30)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
};

GT_STRUCT(Object_08BE6708_source, 0x30) {
    GT_STRUCT_BEGIN(Object_08BE6708_source, 0x30)
    GT_MEMBER(u32[11], f4, 0x4);
};

GT_STRUCT(Object_08BE6B5C, 0x28) {
    GT_STRUCT_BEGIN(Object_08BE6B5C, 0x28)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
};

GT_STRUCT(Object_08BE6B5C_2, 0x28) {
    GT_STRUCT_BEGIN(Object_08BE6B5C_2, 0x28)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
};

GT_STRUCT(Object_08BE6CC4_2, 0x20) {
    GT_STRUCT_BEGIN(Object_08BE6CC4_2, 0x20)
    GT_MEMBER(u32[5], fC, 0xc);
};

GT_STRUCT(Object_08BE6D44, 0x28) {
    GT_STRUCT_BEGIN(Object_08BE6D44, 0x28)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08BE6D44_2, 0x28) {
    GT_STRUCT_BEGIN(Object_08BE6D44_2, 0x28)
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08BE6DB8_source, 0x28) {
    GT_STRUCT_BEGIN(Object_08BE6DB8_source, 0x28)
    GT_MEMBER(u32[9], f4, 0x4);
};

GT_STRUCT(Object_08BE7730, 0x60) {
    GT_STRUCT_BEGIN(Object_08BE7730, 0x60)
    GT_MEMBER(u32[2], f4, 0x4);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_08BE7730_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08BE7730_1, 0x20)
    GT_MEMBER(u32[5], fC, 0xc);
};

GT_STRUCT(Object_08BE7828, 0x60) {
    GT_STRUCT_BEGIN(Object_08BE7828, 0x60)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float[2], fC, 0xc);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(Object_089F9B34, f20, 0x20);
};

GT_STRUCT(Object_08BE7828_1, 0x60) {
    GT_STRUCT_BEGIN(Object_08BE7828_1, 0x60)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32[5], fC, 0xc);
    GT_MEMBER(Object_089F9B34, f20, 0x20);
};

GT_STRUCT(Object_08BE7828_2, 0x40) {
    GT_STRUCT_BEGIN(Object_08BE7828_2, 0x40)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(Object_089F7BD4_1, f20, 0x20);
    GT_MEMBER(Object_089F7BD4_1, f30, 0x30);
};

GT_STRUCT(Object_08BE78E8, 0x60) {
    GT_STRUCT_BEGIN(Object_08BE78E8, 0x60)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_08BE78E8_2, 0x54) {
    GT_STRUCT_BEGIN(Object_08BE78E8_2, 0x54)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_08BE7DCC_first, 0x14) {
    GT_STRUCT_BEGIN(Object_08BE7DCC_first, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BE7DCC_second, 0x14) {
    GT_STRUCT_BEGIN(Object_08BE7DCC_second, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BE7AE0_2, 0x54) {
    GT_STRUCT_BEGIN(Object_08BE7AE0_2, 0x54)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32[5], fC, 0xc);
    GT_MEMBER(Object_08BE7DCC_first, f20, 0x20);
    GT_MEMBER(Object_08BE7DCC_second, f40, 0x40);
};

GT_STRUCT(Object_08BE7DCC_sub_from, 0x14) {
    GT_STRUCT_BEGIN(Object_08BE7DCC_sub_from, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BE7DCC_sub2_from, 0x14) {
    GT_STRUCT_BEGIN(Object_08BE7DCC_sub2_from, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BE7DCC_from, 0x54) {
    GT_STRUCT_BEGIN(Object_08BE7DCC_from, 0x54)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32[5], fC, 0xc);
    GT_MEMBER(Object_08BE7DCC_sub_from, f20, 0x20);
    GT_MEMBER(Object_08BE7DCC_sub2_from, f40, 0x40);
};

GT_STRUCT(Object_08BE7DCC_sub2_to, 0x14) {
    GT_STRUCT_BEGIN(Object_08BE7DCC_sub2_to, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BE7DCC_sub_to, 0x14) {
    GT_STRUCT_BEGIN(Object_08BE7DCC_sub_to, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BE834C, 0x60) {
    GT_STRUCT_BEGIN(Object_08BE834C, 0x60)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32[7], f4, 0x4);
    GT_MEMBER(Object_089F9B34, f20, 0x20);
};

GT_STRUCT(Object_08BE834C_2, 0x60) {
    GT_STRUCT_BEGIN(Object_08BE834C_2, 0x60)
    GT_MEMBER(u32[7], f4, 0x4);
    GT_MEMBER(Object_089F9B34, f20, 0x20);
};

GT_STRUCT(Object_08BE84CC_2, 0x60) {
    GT_STRUCT_BEGIN(Object_08BE84CC_2, 0x60)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(Object_089F9B34, f20, 0x20);
};

GT_STRUCT(Object_08BE864C, 0x60) {
    GT_STRUCT_BEGIN(Object_08BE864C, 0x60)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_089F9B34, f20, 0x20);
};

GT_STRUCT(Object_08BE864C_2, 0x60) {
    GT_STRUCT_BEGIN(Object_08BE864C_2, 0x60)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_089F9B34, f20, 0x20);
};

GT_STRUCT(Object_08BE8700_source, 0x40) {
    GT_STRUCT_BEGIN(Object_08BE8700_source, 0x40)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32[5], fC, 0xc);
    GT_MEMBER(Object_089F7BD4_1, f20, 0x20);
    GT_MEMBER(Object_089F7BD4_1, f30, 0x30);
};

GT_STRUCT(Object_08BE8C18, 0x4) {
    GT_STRUCT_BEGIN(Object_08BE8C18, 0x4)
    GT_MEMBER(Ptr<Object_08BE8C18_table>, f0, 0x0);
};

GT_STRUCT(Object_08BE8C18_table, 0x3c) {
    GT_STRUCT_BEGIN(Object_08BE8C18_table, 0x3c)
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08BE8C48, 0xe4) {
    GT_STRUCT_BEGIN(Object_08BE8C48, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08BE8C54, 0xe4) {
    GT_STRUCT_BEGIN(Object_08BE8C54, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08BE8C68, 0xe4) {
    GT_STRUCT_BEGIN(Object_08BE8C68, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08BE8C74, 0xe4) {
    GT_STRUCT_BEGIN(Object_08BE8C74, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08BE8C88, 0xe4) {
    GT_STRUCT_BEGIN(Object_08BE8C88, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08BE8C94, 0xe4) {
    GT_STRUCT_BEGIN(Object_08BE8C94, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08BE8CA8, 0xe4) {
    GT_STRUCT_BEGIN(Object_08BE8CA8, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08BE8CBC, 0xe4) {
    GT_STRUCT_BEGIN(Object_08BE8CBC, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08BE8CD0, 0xe4) {
    GT_STRUCT_BEGIN(Object_08BE8CD0, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08BE8CDC, 0xe4) {
    GT_STRUCT_BEGIN(Object_08BE8CDC, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08BE8CF0, 0xe4) {
    GT_STRUCT_BEGIN(Object_08BE8CF0, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08BE8CFC, 0xe4) {
    GT_STRUCT_BEGIN(Object_08BE8CFC, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08BE8D10, 0xd8) {
    GT_STRUCT_BEGIN(Object_08BE8D10, 0xd8)
    GT_MEMBER(float, fD4, 0xd4);
};

GT_STRUCT(Object_08BE8D18, 0xd8) {
    GT_STRUCT_BEGIN(Object_08BE8D18, 0xd8)
    GT_MEMBER(u32, fD4, 0xd4);
};

GT_STRUCT(Object_08BE8D20, 0xdc) {
    GT_STRUCT_BEGIN(Object_08BE8D20, 0xdc)
    GT_MEMBER(float, fD8, 0xd8);
};

GT_STRUCT(Object_08BE8D28, 0xdc) {
    GT_STRUCT_BEGIN(Object_08BE8D28, 0xdc)
    GT_MEMBER(u32, fD8, 0xd8);
};

GT_STRUCT(Object_08BE8D30, 0xe0) {
    GT_STRUCT_BEGIN(Object_08BE8D30, 0xe0)
    GT_MEMBER(float, fDC, 0xdc);
};

GT_STRUCT(Object_08BE8D38, 0xe0) {
    GT_STRUCT_BEGIN(Object_08BE8D38, 0xe0)
    GT_MEMBER(u32, fDC, 0xdc);
};

GT_STRUCT(Object_08BE8D40, 0x0) {
    GT_STRUCT_BEGIN(Object_08BE8D40, 0x0)
};

GT_STRUCT(Object_08BE8DE8, 0x10) {
    GT_STRUCT_BEGIN(Object_08BE8DE8, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BE8E70, 0x20) {
    GT_STRUCT_BEGIN(Object_08BE8E70, 0x20)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08BE8F40, 0x8) {
    GT_STRUCT_BEGIN(Object_08BE8F40, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08BE8FA0, 0x24) {
    GT_STRUCT_BEGIN(Object_08BE8FA0, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08BE90D8_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BE90D8_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BE9114, 0x10) {
    GT_STRUCT_BEGIN(Object_08BE9114, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BE9114_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BE9114_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BE9114_vector, 0x10) {
    GT_STRUCT_BEGIN(Object_08BE9114_vector, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BE9188_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BE9188_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BE9218, 0x8) {
    GT_STRUCT_BEGIN(Object_08BE9218, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08BE92AC, 0x8) {
    GT_STRUCT_BEGIN(Object_08BE92AC, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BE93EC, 0x8) {
    GT_STRUCT_BEGIN(Object_08BE93EC, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08BE9428, 0x8) {
    GT_STRUCT_BEGIN(Object_08BE9428, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08BE953C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BE953C_1, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08BE9574_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BE9574_1, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08BE9708_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BE9708_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BE9A88, 0x10) {
    GT_STRUCT_BEGIN(Object_08BE9A88, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BE9C90, 0x18) {
    GT_STRUCT_BEGIN(Object_08BE9C90, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08BE9C90_2, 0x14) {
    GT_STRUCT_BEGIN(Object_08BE9C90_2, 0x14)
    GT_MEMBER(Ptr<Object_08838DA8_1>, f10, 0x10);
};

GT_STRUCT(Object_08BE9C90_3, 0x10) {
    GT_STRUCT_BEGIN(Object_08BE9C90_3, 0x10)
    GT_MEMBER(Object_08808608, f0, 0x0);
};

GT_STRUCT(Object_08BE9C90_part, 0x8) {
    GT_STRUCT_BEGIN(Object_08BE9C90_part, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BE9C90_result, 0x18) {
    GT_STRUCT_BEGIN(Object_08BE9C90_result, 0x18)
    GT_MEMBER(Object_08BE9C90_part, f10, 0x10);
};

GT_STRUCT(Object_08BEA080_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08BEA080_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BEA7C0_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08BEA7C0_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BEA858_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08BEA858_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BEA858_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08BEA858_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BEA858_4, 0x8) {
    GT_STRUCT_BEGIN(Object_08BEA858_4, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BEAD88_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08BEAD88_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BEAE1C, 0x24) {
    GT_STRUCT_BEGIN(Object_08BEAE1C, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08BEAE1C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08BEAE1C_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BEAE1C_4, 0x0) {
    GT_STRUCT_BEGIN(Object_08BEAE1C_4, 0x0)
};

GT_STRUCT(Object_08BEAE1C_next_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08BEAE1C_next_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BEAE1C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08BEAE1C_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BEAE1C_slot_address, 0x4) {
    GT_STRUCT_BEGIN(Object_08BEAE1C_slot_address, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BEAF2C, 0x24) {
    GT_STRUCT_BEGIN(Object_08BEAF2C, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08BEB08C, 0x24) {
    GT_STRUCT_BEGIN(Object_08BEB08C, 0x24)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08BEB268, 0x24) {
    GT_STRUCT_BEGIN(Object_08BEB268, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08BEB5E0, 0x2c) {
    GT_STRUCT_BEGIN(Object_08BEB5E0, 0x2c)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08BEB7BC, 0x24) {
    GT_STRUCT_BEGIN(Object_08BEB7BC, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08BEB7BC_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08BEB7BC_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BEB7BC_second_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08BEB7BC_second_target, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BEB7BC_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08BEB7BC_target, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BEB8D8, 0x2c) {
    GT_STRUCT_BEGIN(Object_08BEB8D8, 0x2c)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08BEB9E4_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08BEB9E4_1, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08BEBB28, 0x24) {
    GT_STRUCT_BEGIN(Object_08BEBB28, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08BEBB28_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08BEBB28_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BEBB28_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08BEBB28_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BEBB28_receiver, 0x4) {
    GT_STRUCT_BEGIN(Object_08BEBB28_receiver, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BEBBF8, 0x1c) {
    GT_STRUCT_BEGIN(Object_08BEBBF8, 0x1c)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08BEBBF8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BEBBF8_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BEBCB8_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08BEBCB8_1, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08BEBCB8_next_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08BEBCB8_next_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BEBCB8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08BEBCB8_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BEBDF0, 0x24) {
    GT_STRUCT_BEGIN(Object_08BEBDF0, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08BEBDF0_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08BEBDF0_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BEBDF0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08BEBDF0_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BEBDF0_pair_value, 0x8) {
    GT_STRUCT_BEGIN(Object_08BEBDF0_pair_value, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BEBDF0_second, 0x4) {
    GT_STRUCT_BEGIN(Object_08BEBDF0_second, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BEBECC, 0x2c) {
    GT_STRUCT_BEGIN(Object_08BEBECC, 0x2c)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08BEBECC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BEBECC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BEBECC_adjusted, 0x4) {
    GT_STRUCT_BEGIN(Object_08BEBECC_adjusted, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BEBECC_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08BEBECC_target, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BEBF8C, 0x8) {
    GT_STRUCT_BEGIN(Object_08BEBF8C, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BEBF8C_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08BEBF8C_1, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08BEBF8C_first_argument, 0x4) {
    GT_STRUCT_BEGIN(Object_08BEBF8C_first_argument, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BEBF8C_second, 0x8) {
    GT_STRUCT_BEGIN(Object_08BEBF8C_second, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BEBF8C_second_argument, 0x4) {
    GT_STRUCT_BEGIN(Object_08BEBF8C_second_argument, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BEC8A8, 0x10) {
    GT_STRUCT_BEGIN(Object_08BEC8A8, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BEC8CC_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08BEC8CC_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BEC8E8, 0x10) {
    GT_STRUCT_BEGIN(Object_08BEC8E8, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BEC904_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08BEC904_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BEC948, 0x24) {
    GT_STRUCT_BEGIN(Object_08BEC948, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08BEC948_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08BEC948_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BEC948_pair, 0x8) {
    GT_STRUCT_BEGIN(Object_08BEC948_pair, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08BEC948_second_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08BEC948_second_target, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BEC948_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08BEC948_target, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BECB24, 0x24) {
    GT_STRUCT_BEGIN(Object_08BECB24, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08BECB24_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08BECB24_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BECB24_4, 0x8) {
    GT_STRUCT_BEGIN(Object_08BECB24_4, 0x8)
    GT_MEMBER(Object_08974C20_3, f4, 0x4);
};

GT_STRUCT(Object_08BECB24_second_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08BECB24_second_target, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BECB24_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08BECB24_target, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BECBFC, 0x8) {
    GT_STRUCT_BEGIN(Object_08BECBFC, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BECD5C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08BECD5C_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BECEAC_4, 0x30) {
    GT_STRUCT_BEGIN(Object_08BECEAC_4, 0x30)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
};

GT_STRUCT(Object_08BECEAC, 0x34) {
    GT_STRUCT_BEGIN(Object_08BECEAC, 0x34)
    GT_MEMBER(Object_08BECEAC_4[1], f4, 0x4);
};

GT_STRUCT(Object_08BECEAC_2_0_v2, 0x30) {
    GT_STRUCT_BEGIN(Object_08BECEAC_2_0_v2, 0x30)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
};

GT_STRUCT(Object_08BECEAC_2, 0x30) {
    GT_STRUCT_BEGIN(Object_08BECEAC_2, 0x30)
    GT_MEMBER(Object_08BECEAC_2_0_v2[1], f0, 0x0);
};

GT_STRUCT(Object_08BECEAC_20, 0x28) {
    GT_STRUCT_BEGIN(Object_08BECEAC_20, 0x28)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BECEAC_2_0, 0x28) {
    GT_STRUCT_BEGIN(Object_08BECEAC_2_0, 0x28)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08BED2FC_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08BED2FC_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BED390_1, 0x30) {
    GT_STRUCT_BEGIN(Object_08BED390_1, 0x30)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
};

GT_STRUCT(Object_08BED390_2, 0x30) {
    GT_STRUCT_BEGIN(Object_08BED390_2, 0x30)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
};

GT_STRUCT(Object_08BED390_d, 0x30) {
    GT_STRUCT_BEGIN(Object_08BED390_d, 0x30)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
};

GT_STRUCT(Object_08BED390_last, 0x30) {
    GT_STRUCT_BEGIN(Object_08BED390_last, 0x30)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
};

GT_STRUCT(Object_08BED390_s, 0x30) {
    GT_STRUCT_BEGIN(Object_08BED390_s, 0x30)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
};

GT_STRUCT(Object_08BED9A0, 0x10) {
    GT_STRUCT_BEGIN(Object_08BED9A0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08BE5A78>, fC, 0xc);
};

GT_STRUCT(Object_08BEDD00, 0x8) {
    GT_STRUCT_BEGIN(Object_08BEDD00, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BEDD0C, 0x203) {
    GT_STRUCT_BEGIN(Object_08BEDD0C, 0x203)
    GT_MEMBER(u8, f202, 0x202);
};

GT_STRUCT(Object_08BEDD14, 0x203) {
    GT_STRUCT_BEGIN(Object_08BEDD14, 0x203)
    GT_MEMBER(u8, f202, 0x202);
};

GT_STRUCT(Object_08BEDD1C, 0x204) {
    GT_STRUCT_BEGIN(Object_08BEDD1C, 0x204)
    GT_MEMBER(u8, f203, 0x203);
};

GT_STRUCT(Object_08BEDD24, 0x204) {
    GT_STRUCT_BEGIN(Object_08BEDD24, 0x204)
    GT_MEMBER(u8, f203, 0x203);
};

GT_STRUCT(Object_08BEDD2C, 0x205) {
    GT_STRUCT_BEGIN(Object_08BEDD2C, 0x205)
    GT_MEMBER(u8, f204, 0x204);
};

GT_STRUCT(Object_08BEDD34, 0x205) {
    GT_STRUCT_BEGIN(Object_08BEDD34, 0x205)
    GT_MEMBER(u8, f204, 0x204);
};

GT_STRUCT(Object_08BEDD64_next, 0x18) {
    GT_STRUCT_BEGIN(Object_08BEDD64_next, 0x18)
    GT_MEMBER(Ptr<Object_08BEDD64_next>, f0, 0x0);
    GT_MEMBER(Object_08808608, f8, 0x8);
};

GT_STRUCT(Object_08BEDDC4_next, 0x18) {
    GT_STRUCT_BEGIN(Object_08BEDDC4_next, 0x18)
    GT_MEMBER(Ptr<Object_08BEDDC4_next>, f0, 0x0);
    GT_MEMBER(Object_08808608, f8, 0x8);
};

GT_STRUCT(Object_08BEDE24_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08BEDE24_1, 0x18)
    GT_MEMBER(Ptr<Object_08BEDE24_1>, f0, 0x0);
    GT_MEMBER(Object_08808608, f8, 0x8);
};

GT_STRUCT(Object_08BEDE74_created, 0x0) {
    GT_STRUCT_BEGIN(Object_08BEDE74_created, 0x0)
};

GT_STRUCT(Object_08BEDF34_block, 0x0) {
    GT_STRUCT_BEGIN(Object_08BEDF34_block, 0x0)
};

GT_STRUCT(Object_08BEE014, 0x8) {
    GT_STRUCT_BEGIN(Object_08BEE014, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BEE158, 0x24) {
    GT_STRUCT_BEGIN(Object_08BEE158, 0x24)
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08BEE500_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08BEE500_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BEE6AC, 0x24) {
    GT_STRUCT_BEGIN(Object_08BEE6AC, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08BEE8B8_result, 0x18) {
    GT_STRUCT_BEGIN(Object_08BEE8B8_result, 0x18)
    GT_MEMBER(Ptr<Object_08BEE8B8_result>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08BEE8B8_result>, fC, 0xc);
    GT_MEMBER(Ptr<Object_08838DA8_1>, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08BEEA3C, 0x10) {
    GT_STRUCT_BEGIN(Object_08BEEA3C, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BEEA60_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08BEEA60_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BEEA94, 0x18) {
    GT_STRUCT_BEGIN(Object_08BEEA94, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08BEECE8, 0x4) {
    GT_STRUCT_BEGIN(Object_08BEECE8, 0x4)
    GT_MEMBER(Ptr<Object_0880D054_2>, f0, 0x0);
};

GT_STRUCT(Object_08BEED1C, 0x4) {
    GT_STRUCT_BEGIN(Object_08BEED1C, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_08BEEE28_next, 0xc) {
    GT_STRUCT_BEGIN(Object_08BEEE28_next, 0xc)
    GT_MEMBER(Ptr<Object_08BEEE28_next>, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08BEEF60, 0x4) {
    GT_STRUCT_BEGIN(Object_08BEEF60, 0x4)
    GT_MEMBER(Ptr<Object_0880D054_2>, f0, 0x0);
};

GT_STRUCT(Object_08BEEF60_first_rep, 0xc) {
    GT_STRUCT_BEGIN(Object_08BEEF60_first_rep, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08BEEF60_second_rep, 0xc) {
    GT_STRUCT_BEGIN(Object_08BEEF60_second_rep, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08BEF0BC, 0x4) {
    GT_STRUCT_BEGIN(Object_08BEF0BC, 0x4)
    GT_MEMBER(float, f0, 0x0);
};

GT_STRUCT(Object_08BEF1A8, 0x8) {
    GT_STRUCT_BEGIN(Object_08BEF1A8, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BEF7E8_result, 0x18) {
    GT_STRUCT_BEGIN(Object_08BEF7E8_result, 0x18)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<u32>, fC, 0xc);
    GT_MEMBER(Ptr<u32>, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08BEFA18, 0x10) {
    GT_STRUCT_BEGIN(Object_08BEFA18, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_088219F8>, fC, 0xc);
};

GT_STRUCT(Object_08BEFCDC, 0x10) {
    GT_STRUCT_BEGIN(Object_08BEFCDC, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BEFD08_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08BEFD08_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BEFE64_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08BEFE64_1, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BEFEB0, 0x8) {
    GT_STRUCT_BEGIN(Object_08BEFEB0, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

}  // namespace gt::game
