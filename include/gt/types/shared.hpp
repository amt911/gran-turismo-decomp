// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/declared.hpp"

namespace gt::game {

GT_STRUCT(Object_0894161C, 0xc) {
    GT_STRUCT_BEGIN(Object_0894161C, 0xc)
    GT_MEMBER(s16, f0, 0x0);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(Ptr<float>, f4, 0x4);
    GT_MEMBER(Ptr<float>, f8, 0x8);
};

GT_STRUCT(Object_0894BFA0, 0x100) {
    GT_STRUCT_BEGIN(Object_0894BFA0, 0x100)
    GT_MEMBER(Object_0894161C, f0, 0x0);
    GT_MEMBER(float[24], fC, 0xc);
    GT_MEMBER(float[24], f6C, 0x6c);
    GT_MEMBER(u16, fCC, 0xcc);
    GT_MEMBER(u16, fCE, 0xce);
    GT_MEMBER(float, fD0, 0xd0);
    GT_MEMBER(u16[2], fD4, 0xd4);
    GT_MEMBER(u8[2], fD8, 0xd8);
    GT_MEMBER(u8, fDB, 0xdb);
    GT_MEMBER(float, fDC, 0xdc);
    GT_MEMBER(float, fE0, 0xe0);
    GT_MEMBER(float[2], fE4, 0xe4);
    GT_MEMBER(float[2], fEC, 0xec);
    GT_MEMBER(float[2], fF4, 0xf4);
    GT_MEMBER(float, fFC, 0xfc);
};

GT_STRUCT(Object_0893EB08, 0xf0) {
    GT_STRUCT_BEGIN(Object_0893EB08, 0xf0)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8, f11, 0x11);
    GT_MEMBER(u8, f12, 0x12);
    GT_MEMBER(u8, f13, 0x13);
    GT_MEMBER(u8[2], f14, 0x14);
    GT_MEMBER(u8, f16, 0x16);
    GT_MEMBER(u8, f17, 0x17);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float[2], f1C, 0x1c);
    GT_MEMBER(float[2], f24, 0x24);
    GT_MEMBER(float[2], f2C, 0x2c);
    GT_MEMBER(u16, f34, 0x34);
    GT_MEMBER(u16[7], f36, 0x36);
    GT_MEMBER(u16[2], f44, 0x44);
    GT_MEMBER(u16[8], f48, 0x48);
    GT_MEMBER(float[10], f58, 0x58);
    GT_MEMBER(float[10], f80, 0x80);
    GT_MEMBER(float[2], fA8, 0xa8);
    GT_MEMBER(float[2], fB0, 0xb0);
    GT_MEMBER(float[2], fB8, 0xb8);
    GT_MEMBER(float[2], fC0, 0xc0);
    GT_MEMBER(float[2], fD0, 0xd0);
    GT_MEMBER(float[2], fD8, 0xd8);
    GT_MEMBER(float, fE0, 0xe0);
    GT_MEMBER(float, fE4, 0xe4);
    GT_MEMBER(float[2], fE8, 0xe8);
};

GT_STRUCT(Object_0893D6A4, 0x74) {
    GT_STRUCT_BEGIN(Object_0893D6A4, 0x74)
    GT_MEMBER(float[2], f0, 0x0);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float[2], f10, 0x10);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float[2], f3C, 0x3c);
    GT_MEMBER(float, f44, 0x44);
    GT_MEMBER(float, f48, 0x48);
    GT_MEMBER(float, f4C, 0x4c);
    GT_MEMBER(float, f50, 0x50);
    GT_MEMBER(u8, f5C, 0x5c);
};

GT_STRUCT(CarRecord_460, 0x10) {
    GT_STRUCT_BEGIN(CarRecord_460, 0x10)
    GT_MEMBER(float, f0, 0x0);
};

GT_STRUCT(CarRecord_480, 0x10) {
    GT_STRUCT_BEGIN(CarRecord_480, 0x10)
    GT_MEMBER(float, f0, 0x0);
};

GT_STRUCT(Object_0894268C_result, 0x268) {
    GT_STRUCT_BEGIN(Object_0894268C_result, 0x268)
    GT_MEMBER(float[135], f8, 0x8);
    GT_MEMBER(Object_0894161C, f224, 0x224);
    GT_MEMBER(u8, f250, 0x250);
    GT_MEMBER(u8, f251, 0x251);
};

GT_STRUCT(Object_08945630, 0x34) {
    GT_STRUCT_BEGIN(Object_08945630, 0x34)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(u8[4], fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(u8[4], f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(u8, f30, 0x30);
    GT_MEMBER(u8, f31, 0x31);
    GT_MEMBER(u8, f32, 0x32);
    GT_MEMBER(u8, f33, 0x33);
};

GT_STRUCT(CarRecord, 0x14a0) {
    GT_STRUCT_BEGIN(CarRecord, 0x14a0)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, width, 0x8);
    GT_MEMBER(float, height, 0xc);
    GT_MEMBER(float[2], f10, 0x10);
    GT_MEMBER(float, wheel_base, 0x18);
    GT_MEMBER(float, track, 0x1c);
    GT_MEMBER(float[2], f20, 0x20);
    GT_MEMBER(float[2], f28, 0x28);
    GT_MEMBER(float[4], f30, 0x30);
    GT_MEMBER(float[4], f40, 0x40);
    GT_MEMBER(u8, f50, 0x50);
    GT_MEMBER(u8, f52, 0x52);
    GT_MEMBER(u8, f53, 0x53);
    GT_MEMBER(float, f54, 0x54);
    GT_MEMBER(float, f58, 0x58);
    GT_MEMBER(float, f5C, 0x5c);
    GT_MEMBER(float[2], f60, 0x60);
    GT_MEMBER(float, f68, 0x68);
    GT_MEMBER(float, f6C, 0x6c);
    GT_MEMBER(float, f70, 0x70);
    GT_MEMBER(u32, f74, 0x74);
    GT_MEMBER(float, f78, 0x78);
    GT_MEMBER(float, f7C, 0x7c);
    GT_MEMBER(float, f80, 0x80);
    GT_MEMBER(Object_0894161C, f84, 0x84);
    GT_MEMBER(float, f90, 0x90);
    GT_MEMBER(float, fA8, 0xa8);
    GT_MEMBER(Object_0894161C, fC0, 0xc0);
    GT_MEMBER(float, fCC, 0xcc);
    GT_MEMBER(float, fE4, 0xe4);
    GT_MEMBER(Object_0894161C, fFC, 0xfc);
    GT_MEMBER(float, f108, 0x108);
    GT_MEMBER(float, f120, 0x120);
    GT_MEMBER(float[2], f138, 0x138);
    GT_MEMBER(float, f140, 0x140);
    GT_MEMBER(float, f144, 0x144);
    GT_MEMBER(float, f148, 0x148);
    GT_MEMBER(float, f14C, 0x14c);
    GT_MEMBER(float, f150, 0x150);
    GT_MEMBER(float, f154, 0x154);
    GT_MEMBER(float, f158, 0x158);
    GT_MEMBER(float, f15C, 0x15c);
    GT_MEMBER(float[2], f160, 0x160);
    GT_MEMBER(float[2], f168, 0x168);
    GT_MEMBER(Object_0894BFA0, f170, 0x170);
    GT_MEMBER(Object_0893EB08, f270, 0x270);
    GT_MEMBER(Object_0893D6A4[2], f360, 0x360);
    GT_MEMBER(Object_0894161C[2], f448, 0x448);
    GT_MEMBER(CarRecord_460[2], f460, 0x460);
    GT_MEMBER(CarRecord_480[2], f480, 0x480);
    GT_MEMBER(float[2], f4A0, 0x4a0);
    GT_MEMBER(Object_0894268C_result[6], f4A8, 0x4a8);
    GT_MEMBER(u8[24], f1318, 0x1318);
    GT_MEMBER(u8[24], f1330, 0x1330);
    GT_MEMBER(float, f1348, 0x1348);
    GT_MEMBER(float, f134C, 0x134c);
    GT_MEMBER(float[2], f1350, 0x1350);
    GT_MEMBER(float, f1358, 0x1358);
    GT_MEMBER(float, f135C, 0x135c);
    GT_MEMBER(float, f1360, 0x1360);
    GT_MEMBER(float, f1368, 0x1368);
    GT_MEMBER(float[2], f136C, 0x136c);
    GT_MEMBER(float[2], f1374, 0x1374);
    GT_MEMBER(float[2], f137C, 0x137c);
    GT_MEMBER(float[2], f1384, 0x1384);
    GT_MEMBER(float, f138C, 0x138c);
    GT_MEMBER(float, f1390, 0x1390);
    GT_MEMBER(float, f1394, 0x1394);
    GT_MEMBER(float[2], f1398, 0x1398);
    GT_MEMBER(float[2], f13A0, 0x13a0);
    GT_MEMBER(float, f13A8, 0x13a8);
    GT_MEMBER(float, f13AC, 0x13ac);
    GT_MEMBER(float, f13B0, 0x13b0);
    GT_MEMBER(float[2], f13B4, 0x13b4);
    GT_MEMBER(float[2], f13BC, 0x13bc);
    GT_MEMBER(float[2], f13C4, 0x13c4);
    GT_MEMBER(float, f13CC, 0x13cc);
    GT_MEMBER(float[2], f13D0, 0x13d0);
    GT_MEMBER(float, f13D8, 0x13d8);
    GT_MEMBER(float, f13DC, 0x13dc);
    GT_MEMBER(s16, f13E0, 0x13e0);
    GT_MEMBER(s8, f13E2, 0x13e2);
    GT_MEMBER(u8, f13E3, 0x13e3);
    GT_MEMBER(float, f13E4, 0x13e4);
    GT_MEMBER(float[2], f13E8, 0x13e8);
    GT_MEMBER(float[2], f13F0, 0x13f0);
    GT_MEMBER(float, f13F8, 0x13f8);
    GT_MEMBER(float, f13FC, 0x13fc);
    GT_MEMBER(float, f1400, 0x1400);
    GT_MEMBER(float[2], f1404, 0x1404);
    GT_MEMBER(u8, f140C, 0x140c);
    GT_MEMBER(u8, f140D, 0x140d);
    GT_MEMBER(u8, f140E, 0x140e);
    GT_MEMBER(u8, f140F, 0x140f);
    GT_MEMBER(float, f1410, 0x1410);
    GT_MEMBER(float, f1414, 0x1414);
    GT_MEMBER(float, f1418, 0x1418);
    GT_MEMBER(float, f141C, 0x141c);
    GT_MEMBER(float[2], f1420, 0x1420);
    GT_MEMBER(float[2], f1428, 0x1428);
    GT_MEMBER(Object_08945630, f1430, 0x1430);
    GT_MEMBER(u32, f1464, 0x1464);
    GT_MEMBER(float, f1468, 0x1468);
    GT_MEMBER(u8, f146C, 0x146c);
    GT_MEMBER(u8, f146D, 0x146d);
    GT_MEMBER(u8, f146E, 0x146e);
    GT_MEMBER(float, f1470, 0x1470);
    GT_MEMBER(float, f1474, 0x1474);
    GT_MEMBER(float, f1478, 0x1478);
    GT_MEMBER(u8, f149D, 0x149d);
    GT_MEMBER(u8, f149E, 0x149e);
};

GT_STRUCT(Vector3, 0xc) {
    GT_STRUCT_BEGIN(Vector3, 0xc)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
    GT_MEMBER(float, z, 0x8);
};

GT_STRUCT(Object_0893C3E4_2, 0xc) {
    GT_STRUCT_BEGIN(Object_0893C3E4_2, 0xc)
    GT_MEMBER(float[3], f0, 0x0);
};

GT_STRUCT(Wheel, 0x118) {
    GT_STRUCT_BEGIN(Wheel, 0x118)
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f4C, 0x4c);
    GT_MEMBER(float, load, 0x54);
    GT_MEMBER(u8, fE9, 0xe9);
    GT_MEMBER(float, f100, 0x100);
    GT_MEMBER(float, f104, 0x104);
    GT_MEMBER(u8, f10C, 0x10c);
};

GT_STRUCT(Object_08955358_result, 0xc) {
    GT_STRUCT_BEGIN(Object_08955358_result, 0xc)
    GT_MEMBER(float[3], f0, 0x0);
};

GT_STRUCT(Object_0893F010_base, 0xc) {
    GT_STRUCT_BEGIN(Object_0893F010_base, 0xc)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_08808608, 0x10) {
    GT_STRUCT_BEGIN(Object_08808608, 0x10)
    GT_MEMBER(u32[2], f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0896E9F4_inner, 0x10) {
    GT_STRUCT_BEGIN(Object_0896E9F4_inner, 0x10)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_0896D850_children, 0x10) {
    GT_STRUCT_BEGIN(Object_0896D850_children, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08808D54>, fC, 0xc);
};

GT_STRUCT(Object_0896AD58_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_0896AD58_slot, 0x4)
    GT_MEMBER(Ptr<Object_0897D738>, f0, 0x0);
};

GT_STRUCT(Object_089B8F38, 0x14) {
    GT_STRUCT_BEGIN(Object_089B8F38, 0x14)
    GT_MEMBER(Ptr<Object_08808D54>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08808D54>, fC, 0xc);
    GT_MEMBER(Ptr<Object_08808D54>, f10, 0x10);
};

GT_STRUCT(Object_08A7CE50_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A7CE50_1, 0x4)
    GT_MEMBER(Ptr<Object_08808D54>, f0, 0x0);
};

GT_STRUCT(Object_08993480_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08993480_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089AFA10_2, 0x58) {
    GT_STRUCT_BEGIN(Object_089AFA10_2, 0x58)
    GT_MEMBER(Ptr<Object_08B014BC_1>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08C46F94_1>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08AFEC54_1>, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(Ptr<Object_08B058A0_row>, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u8, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(float, f44, 0x44);
    GT_MEMBER(u8, f48, 0x48);
    GT_MEMBER(float, f4C, 0x4c);
    GT_MEMBER(float, f50, 0x50);
    GT_MEMBER(float, f54, 0x54);
};

GT_STRUCT(Object_089B09CC_first_vector, 0xc) {
    GT_STRUCT_BEGIN(Object_089B09CC_first_vector, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089B09CC_second_vector, 0xc) {
    GT_STRUCT_BEGIN(Object_089B09CC_second_vector, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089B09CC_third_vector, 0xc) {
    GT_STRUCT_BEGIN(Object_089B09CC_third_vector, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Vector4, 0x10) {
    GT_STRUCT_BEGIN(Vector4, 0x10)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
    GT_MEMBER(float, z, 0x8);
    GT_MEMBER(float, w, 0xc);
};

GT_STRUCT(Object_08BFA998, 0xc) {
    GT_STRUCT_BEGIN(Object_08BFA998, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08983F74_floats, 0x10) {
    GT_STRUCT_BEGIN(Object_08983F74_floats, 0x10)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_089613A8, 0x18) {
    GT_STRUCT_BEGIN(Object_089613A8, 0x18)
    GT_MEMBER(Ptr<Object_0897F6A4_first>, f0, 0x0);
    GT_MEMBER(Ptr<Object_089613A8>, f4, 0x4);
    GT_MEMBER(Object_08808608, f8, 0x8);
};

GT_STRUCT(Object_08BF9054, 0x8) {
    GT_STRUCT_BEGIN(Object_08BF9054, 0x8)
    GT_MEMBER(Ptr<Object_089A9DDC_begin>, f0, 0x0);
    GT_MEMBER(Ptr<u8>, f4, 0x4);
};

GT_STRUCT(Object_088173AC, 0x8) {
    GT_STRUCT_BEGIN(Object_088173AC, 0x8)
    GT_MEMBER(Ptr<Object_089DADCC>, f0, 0x0);
    GT_MEMBER(Ptr<Object_088173AC_flag_owner>, f4, 0x4);
};

GT_STRUCT(Object_0880B184_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0880B184_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B2C2C8, 0x8) {
    GT_STRUCT_BEGIN(Object_08B2C2C8, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B1F1C4, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1F1C4, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08B2C2C8, f8, 0x8);
};

GT_STRUCT(Object_08ACD404_1, 0xf0) {
    GT_STRUCT_BEGIN(Object_08ACD404_1, 0xf0)
    GT_MEMBER(Ptr<Object_08B34748_answer>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B34748_answer>, f4, 0x4);
    GT_MEMBER(Ptr<Object_08B34748_answer>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08B34748_answer>, fC, 0xc);
    GT_MEMBER(Ptr<Object_08B34748_answer>, f10, 0x10);
    GT_MEMBER(Ptr<Object_08B34748_answer>, f14, 0x14);
    GT_MEMBER(Ptr<Object_08B34748_answer>, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(Ptr<Object_08B34748_answer>, f20, 0x20);
    GT_MEMBER(Ptr<Object_08B34748_answer>, f24, 0x24);
    GT_MEMBER(u8, f28, 0x28);
    GT_MEMBER(u8, f29, 0x29);
    GT_MEMBER(Object_08B1F1C4, f2C, 0x2c);
    GT_MEMBER(u32, fA8, 0xa8);
    GT_MEMBER(Ptr<Object_08B242AC>, fAC, 0xac);
    GT_MEMBER(u32, fBC, 0xbc);
    GT_MEMBER(u32, fC0, 0xc0);
    GT_MEMBER(u8, fC5, 0xc5);
    GT_MEMBER(u32, fE4, 0xe4);
    GT_MEMBER(u8, fE8, 0xe8);
};

GT_STRUCT(Object_08ACD7F4_1, 0x118) {
    GT_STRUCT_BEGIN(Object_08ACD7F4_1, 0x118)
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(Object_08ACD404_1, f28, 0x28);
};

GT_STRUCT(Object_0886A074, 0x8) {
    GT_STRUCT_BEGIN(Object_0886A074, 0x8)
    GT_MEMBER(Ptr<Object_0886A074_member_owner>, f4, 0x4);
};

GT_STRUCT(Object_08869230, 0x1b8) {
    GT_STRUCT_BEGIN(Object_08869230, 0x1b8)
    GT_MEMBER(Object_0886A074, f1B0, 0x1b0);
};

GT_STRUCT(Object_0886A464, 0x8) {
    GT_STRUCT_BEGIN(Object_0886A464, 0x8)
    GT_MEMBER(Ptr<Object_0886A464_base>, f4, 0x4);
};

GT_STRUCT(Object_08869220, 0x1b8) {
    GT_STRUCT_BEGIN(Object_08869220, 0x1b8)
    GT_MEMBER(Object_0886A464, f1B0, 0x1b0);
};

GT_STRUCT(Object_08869D04, 0x8) {
    GT_STRUCT_BEGIN(Object_08869D04, 0x8)
    GT_MEMBER(Ptr<Object_0886A13C>, f4, 0x4);
};

GT_STRUCT(Object_08869244, 0x1b8) {
    GT_STRUCT_BEGIN(Object_08869244, 0x1b8)
    GT_MEMBER(Object_08869D04, f1B0, 0x1b0);
};

GT_STRUCT(Object_0886A020, 0x8) {
    GT_STRUCT_BEGIN(Object_0886A020, 0x8)
    GT_MEMBER(Ptr<Object_0886A020_4>, f4, 0x4);
};

GT_STRUCT(Object_0886978C, 0x1b8) {
    GT_STRUCT_BEGIN(Object_0886978C, 0x1b8)
    GT_MEMBER(Object_0886A020, f1B0, 0x1b0);
};

GT_STRUCT(Object_08869BB4, 0x1b8) {
    GT_STRUCT_BEGIN(Object_08869BB4, 0x1b8)
    GT_MEMBER(Object_0886A020, f1B0, 0x1b0);
};

GT_STRUCT(Object_088693CC, 0x1b8) {
    GT_STRUCT_BEGIN(Object_088693CC, 0x1b8)
    GT_MEMBER(Object_0886A020, f1B0, 0x1b0);
};

GT_STRUCT(Object_08869B28, 0x1b8) {
    GT_STRUCT_BEGIN(Object_08869B28, 0x1b8)
    GT_MEMBER(Object_0886A020, f1B0, 0x1b0);
};

GT_STRUCT(Object_088693C4, 0x1c5) {
    GT_STRUCT_BEGIN(Object_088693C4, 0x1c5)
    GT_MEMBER(u8, f1C4, 0x1c4);
};

GT_STRUCT(Object_08B9355C, 0x18) {
    GT_STRUCT_BEGIN(Object_08B9355C, 0x18)
    GT_MEMBER(Ptr<Object_08B9355C_1>, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08869D28_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08869D28_1, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_0887AA74>, f4, 0x4);
    GT_MEMBER(Ptr<u32>, f8, 0x8);
};

GT_STRUCT(Object_0890B3D0, 0x104) {
    GT_STRUCT_BEGIN(Object_0890B3D0, 0x104)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, fE4, 0xe4);
    GT_MEMBER(u32, f100, 0x100);
};

GT_STRUCT(Object_08869C6C, 0xc) {
    GT_STRUCT_BEGIN(Object_08869C6C, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_0886A5C8>, f4, 0x4);
    GT_MEMBER(Ptr<u32>, f8, 0x8);
};

GT_STRUCT(Object_088697E8, 0x1bc) {
    GT_STRUCT_BEGIN(Object_088697E8, 0x1bc)
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(Object_08B9355C, f30, 0x30);
    GT_MEMBER(Object_08869D28_1, f74, 0x74);
    GT_MEMBER(u32, f80, 0x80);
    GT_MEMBER(Object_0890B3D0, f90, 0x90);
    GT_MEMBER(u32, f1A0, 0x1a0);
    GT_MEMBER(u32, f1A4, 0x1a4);
    GT_MEMBER(u32, f1A8, 0x1a8);
    GT_MEMBER(Object_08869C6C, f1B0, 0x1b0);
};

GT_STRUCT(Object_08869CCC, 0x8) {
    GT_STRUCT_BEGIN(Object_08869CCC, 0x8)
    GT_MEMBER(Ptr<Object_08869CCC_object>, f4, 0x4);
};

GT_STRUCT(Object_08869148, 0x1c4) {
    GT_STRUCT_BEGIN(Object_08869148, 0x1c4)
    GT_MEMBER(Object_08869CCC, f1B0, 0x1b0);
    GT_MEMBER(u32, f1BC, 0x1bc);
    GT_MEMBER(Ptr<Object_08869148_last>, f1C0, 0x1c0);
};

GT_STRUCT(Object_0880D054_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0880D054_2, 0x4)
    GT_MEMBER(u8[4], f0, 0x0);
};

GT_STRUCT(Object_08810010_entries, 0x4) {
    GT_STRUCT_BEGIN(Object_08810010_entries, 0x4)
    GT_MEMBER(Ptr<Object_08810010_record>, f0, 0x0);
};

GT_STRUCT(Object_0880E0F8, 0x4) {
    GT_STRUCT_BEGIN(Object_0880E0F8, 0x4)
    GT_MEMBER(Ptr<Object_0880E0F8_row>, f0, 0x0);
};

GT_STRUCT(Object_08B89338, 0x8) {
    GT_STRUCT_BEGIN(Object_08B89338, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B893E8, 0x8) {
    GT_STRUCT_BEGIN(Object_08B893E8, 0x8)
    GT_MEMBER(Ptr<Object_08B892A0>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B892A0_1>, f4, 0x4);
};

GT_STRUCT(Object_08A75DB8, 0xc) {
    GT_STRUCT_BEGIN(Object_08A75DB8, 0xc)
    GT_MEMBER(u32[2], f0, 0x0);
    GT_MEMBER(u32[1], f8, 0x8);
};

GT_STRUCT(Object_08C0DBBC_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08C0DBBC_1, 0x20)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08A0B050, 0x40) {
    GT_STRUCT_BEGIN(Object_08A0B050, 0x40)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(Object_08C0DBBC_1, f20, 0x20);
};

GT_STRUCT(Object_089DE7D4_third, 0x14) {
    GT_STRUCT_BEGIN(Object_089DE7D4_third, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B4AD10_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08B4AD10_1, 0x20)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
};

GT_STRUCT(Object_08818168_record, 0x94) {
    GT_STRUCT_BEGIN(Object_08818168_record, 0x94)
    GT_MEMBER(u32, f90, 0x90);
};

GT_STRUCT(Object_08B89DAC, 0xa4) {
    GT_STRUCT_BEGIN(Object_08B89DAC, 0xa4)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Object_08818168_record, f10, 0x10);
};

GT_STRUCT(Object_08B89CD4, 0x10) {
    GT_STRUCT_BEGIN(Object_08B89CD4, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0899CB44_from, 0x4) {
    GT_STRUCT_BEGIN(Object_0899CB44_from, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0881AFA0_1, 0x8) {
    GT_STRUCT_BEGIN(Object_0881AFA0_1, 0x8)
    GT_MEMBER(Object_0899CB44_from[1], f0, 0x0);
    GT_MEMBER(Ptr<Object_08BAE120>, f4, 0x4);
};

GT_STRUCT(Object_08857B24_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08857B24_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B8A03C, 0x14) {
    GT_STRUCT_BEGIN(Object_08B8A03C, 0x14)
    GT_MEMBER(Ptr<Object_08808608>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B859C4_1>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8, f11, 0x11);
};

GT_STRUCT(Object_08B93AE8_result, 0x18) {
    GT_STRUCT_BEGIN(Object_08B93AE8_result, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08B93AE8_result>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08B93AE8_result>, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_089BA6E8_2, 0x1c) {
    GT_STRUCT_BEGIN(Object_089BA6E8_2, 0x1c)
    GT_MEMBER(Object_08B93AE8_result, f4, 0x4);
};

GT_STRUCT(Object_0881BF5C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0881BF5C_2, 0x4)
    GT_MEMBER(u32[1], f0, 0x0);
};

GT_STRUCT(Object_0881E0AC_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0881E0AC_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088219F8, 0xc) {
    GT_STRUCT_BEGIN(Object_088219F8, 0xc)
    GT_MEMBER(Ptr<Object_088219F8_begin>, f0, 0x0);
    GT_MEMBER(Ptr<u8>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088296FC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088296FC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08861CB0_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08861CB0_1, 0x8)
    GT_MEMBER(Ptr<Object_088D5AA8_result>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BB8500>, f4, 0x4);
};

GT_STRUCT(Object_08BE5A78, 0xc) {
    GT_STRUCT_BEGIN(Object_08BE5A78, 0xc)
    GT_MEMBER(Ptr<Object_089A0774>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BECEAC_2>, f4, 0x4);
    GT_MEMBER(Ptr<Object_0897434C>, f8, 0x8);
};

GT_STRUCT(Object_08AB8B80, 0x10) {
    GT_STRUCT_BEGIN(Object_08AB8B80, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_0890F878, 0xa8) {
    GT_STRUCT_BEGIN(Object_0890F878, 0xa8)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08AB8B80, f8, 0x8);
    GT_MEMBER(Object_08AB8B80, f18, 0x18);
    GT_MEMBER(u8, f28, 0x28);
    GT_MEMBER(u8, f29, 0x29);
    GT_MEMBER(u8, f2A, 0x2a);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f80, 0x80);
    GT_MEMBER(u32, f84, 0x84);
    GT_MEMBER(u32, f88, 0x88);
    GT_MEMBER(u32, f8C, 0x8c);
    GT_MEMBER(u32, f90, 0x90);
    GT_MEMBER(u32, f94, 0x94);
    GT_MEMBER(u32, f98, 0x98);
    GT_MEMBER(u32, f9C, 0x9c);
    GT_MEMBER(u32, fA0, 0xa0);
    GT_MEMBER(u32, fA4, 0xa4);
};

GT_STRUCT(Object_08838DA8_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08838DA8_1, 0x10)
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0883B950, 0x4) {
    GT_STRUCT_BEGIN(Object_0883B950, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08896E38_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08896E38_1, 0x24)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8[4], f8, 0x8);
    GT_MEMBER(u8[4], fC, 0xc);
    GT_MEMBER(u8[4], f10, 0x10);
    GT_MEMBER(u8[4], f14, 0x14);
    GT_MEMBER(u8[4], f18, 0x18);
    GT_MEMBER(u8, f1C, 0x1c);
    GT_MEMBER(u8, f1D, 0x1d);
    GT_MEMBER(u8, f1E, 0x1e);
    GT_MEMBER(u8, f1F, 0x1f);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_0886B5A4, 0x18) {
    GT_STRUCT_BEGIN(Object_0886B5A4, 0x18)
    GT_MEMBER(Ptr<Object_08B1FD24_1>, f0, 0x0);
    GT_MEMBER(Ptr<Object_0886B5A4>, f4, 0x4);
    GT_MEMBER(Ptr<Object_0886B5A4>, f8, 0x8);
    GT_MEMBER(u32[3], fC, 0xc);
};

GT_STRUCT(Object_0887C4B4, 0xc) {
    GT_STRUCT_BEGIN(Object_0887C4B4, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_0887C2BC>, f4, 0x4);
    GT_MEMBER(Ptr<u32>, f8, 0x8);
};

GT_STRUCT(Object_0885C1D0_3, 0x30) {
    GT_STRUCT_BEGIN(Object_0885C1D0_3, 0x30)
    GT_MEMBER(Ptr<Object_08897130_result>, f0, 0x0);
    GT_MEMBER(Object_08896E38_1, f8, 0x8);
};

GT_STRUCT(Object_08896D7C, 0x4) {
    GT_STRUCT_BEGIN(Object_08896D7C, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08896D94, 0x24) {
    GT_STRUCT_BEGIN(Object_08896D94, 0x24)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8[4], f8, 0x8);
    GT_MEMBER(u8[4], fC, 0xc);
    GT_MEMBER(u8[4], f10, 0x10);
    GT_MEMBER(u8[4], f14, 0x14);
    GT_MEMBER(u8[4], f18, 0x18);
    GT_MEMBER(u8, f1C, 0x1c);
    GT_MEMBER(u8, f1D, 0x1d);
    GT_MEMBER(u8, f1E, 0x1e);
    GT_MEMBER(u8, f1F, 0x1f);
    GT_MEMBER(Object_08896D7C, f20, 0x20);
};

GT_STRUCT(Object_08866510_4, 0x30) {
    GT_STRUCT_BEGIN(Object_08866510_4, 0x30)
    GT_MEMBER(Ptr<Object_088972BC_block>, f0, 0x0);
    GT_MEMBER(Ptr<Object_088978B4_object>, f4, 0x4);
    GT_MEMBER(Object_08896D94, f8, 0x8);
};

GT_STRUCT(Object_088661B8_5, 0x30) {
    GT_STRUCT_BEGIN(Object_088661B8_5, 0x30)
    GT_MEMBER(Ptr<Object_08897470_dest>, f0, 0x0);
    GT_MEMBER(Object_08896D94, f8, 0x8);
};

GT_STRUCT(Object_088A5928, 0x4) {
    GT_STRUCT_BEGIN(Object_088A5928, 0x4)
    GT_MEMBER(Ptr<Object_088A5928_0>, f0, 0x0);
};

GT_STRUCT(Object_0889793C, 0x30) {
    GT_STRUCT_BEGIN(Object_0889793C, 0x30)
    GT_MEMBER(Ptr<Object_0889793C_block>, f0, 0x0);
    GT_MEMBER(Object_08896D94, f8, 0x8);
};

GT_STRUCT(Object_08B21AAC, 0x11c) {
    GT_STRUCT_BEGIN(Object_08B21AAC, 0x11c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08ACD7F4_1, f4, 0x4);
};

GT_STRUCT(Object_08B240C0, 0x134) {
    GT_STRUCT_BEGIN(Object_08B240C0, 0x134)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(Object_08ACD7F4_1, f1C, 0x1c);
};

GT_STRUCT(Object_08B21A98, 0x268) {
    GT_STRUCT_BEGIN(Object_08B21A98, 0x268)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08B240C0, f40, 0x40);
};

GT_STRUCT(Object_08867DE8_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08867DE8_2, 0x4)
    GT_MEMBER(Ptr<Object_08867DE8_2_0>, f0, 0x0);
};

GT_STRUCT(Object_0888E77C_2, 0x24) {
    GT_STRUCT_BEGIN(Object_0888E77C_2, 0x24)
    GT_MEMBER(Ptr<Object_0888E77C_2_0>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08907AA0>, f4, 0x4);
    GT_MEMBER(u32[2], f8, 0x8);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(u8, f19, 0x19);
    GT_MEMBER(u8, f1A, 0x1a);
    GT_MEMBER(u8, f1B, 0x1b);
    GT_MEMBER(Object_08867DE8_2, f1C, 0x1c);
    GT_MEMBER(Ptr<Object_0888E77C_2>, f20, 0x20);
};

GT_STRUCT(Object_08889BB4, 0x8) {
    GT_STRUCT_BEGIN(Object_08889BB4, 0x8)
    GT_MEMBER(Ptr<Object_08893280>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BBB6C8>, f4, 0x4);
};

GT_STRUCT(Object_0888A9B8_0, 0xa8) {
    GT_STRUCT_BEGIN(Object_0888A9B8_0, 0xa8)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f11, 0x11);
};

GT_STRUCT(Object_0888A878, 0xa8) {
    GT_STRUCT_BEGIN(Object_0888A878, 0xa8)
    GT_MEMBER(u8[16], f0, 0x0);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8, f11, 0x11);
    GT_MEMBER(u8, f12, 0x12);
    GT_MEMBER(u8, f13, 0x13);
    GT_MEMBER(s16, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32[16], f28, 0x28);
    GT_MEMBER(u32[16], f68, 0x68);
};

GT_STRUCT(Object_08867DE8_extra, 0x1b0) {
    GT_STRUCT_BEGIN(Object_08867DE8_extra, 0x1b0)
    GT_MEMBER(s16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(s16, f4, 0x4);
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(u32[100], f1C, 0x1c);
};

GT_STRUCT(Object_0888A9B8, 0x1c38) {
    GT_STRUCT_BEGIN(Object_0888A9B8, 0x1c38)
    GT_MEMBER(Object_0888A9B8_0[20], f0, 0x0);
    GT_MEMBER(u32[20], fD20, 0xd20);
    GT_MEMBER(u32, fD70, 0xd70);
    GT_MEMBER(Object_0888A878[9], fD78, 0xd78);
    GT_MEMBER(s16[4], f1558, 0x1558);
    GT_MEMBER(Object_08867DE8_extra[4], f1560, 0x1560);
    GT_MEMBER(s16[4], f1C20, 0x1c20);
    GT_MEMBER(s16, f1C28, 0x1c28);
    GT_MEMBER(s16[4], f1C2A, 0x1c2a);
    GT_MEMBER(s16, f1C32, 0x1c32);
    GT_MEMBER(u8, f1C34, 0x1c34);
    GT_MEMBER(u8, f1C35, 0x1c35);
};

GT_STRUCT(Object_08865E54, 0x28) {
    GT_STRUCT_BEGIN(Object_08865E54, 0x28)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08895E74_2>, f4, 0x4);
    GT_MEMBER(Ptr<Object_08865F04_2>, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(u8, f19, 0x19);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u8, f24, 0x24);
};

GT_STRUCT(Object_08890448_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08890448_1, 0x8)
    GT_MEMBER(Ptr<Object_088940EC_result>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08894028_object>, f4, 0x4);
};

GT_STRUCT(Object_08890418_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08890418_1, 0x8)
    GT_MEMBER(Ptr<Object_08893E30_record>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08893CC0_object>, f4, 0x4);
};

GT_STRUCT(Object_08860740_entry, 0x50) {
    GT_STRUCT_BEGIN(Object_08860740_entry, 0x50)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(u8, f1A, 0x1a);
    GT_MEMBER(s16, f1E, 0x1e);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(Ptr<Object_08866510>, f44, 0x44);
    GT_MEMBER(u32, f48, 0x48);
};

GT_STRUCT(Object_088676F0_2, 0x8) {
    GT_STRUCT_BEGIN(Object_088676F0_2, 0x8)
    GT_MEMBER(Ptr<Object_088676F0_begin>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088FEB9C_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_088FEB9C_slot, 0x4)
    GT_MEMBER(Ptr<Object_088D8B20_previous>, f0, 0x0);
};

GT_STRUCT(Object_088D8B20_1, 0x10) {
    GT_STRUCT_BEGIN(Object_088D8B20_1, 0x10)
    GT_MEMBER(Ptr<Object_08863348_first_data>, f0, 0x0);
    GT_MEMBER(Object_088FEB9C_slot, f4, 0x4);
    GT_MEMBER(Ptr<Object_088D8B20_middle>, f8, 0x8);
    GT_MEMBER(Object_088FEB9C_slot, fC, 0xc);
};

GT_STRUCT(Object_08B90E50_member_44a0, 0x8) {
    GT_STRUCT_BEGIN(Object_08B90E50_member_44a0, 0x8)
    GT_MEMBER(Ptr<Object_088E884C_1>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B907C4, 0x10) {
    GT_STRUCT_BEGIN(Object_08B907C4, 0x10)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B90E50_member_44ec, 0x8) {
    GT_STRUCT_BEGIN(Object_08B90E50_member_44ec, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0890F10C, 0xc) {
    GT_STRUCT_BEGIN(Object_0890F10C, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_0890F10C_block>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AF1274_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AF1274_1, 0x4)
    GT_MEMBER(Ptr<Object_08AF1274_1_0>, f0, 0x0);
};

GT_STRUCT(Object_08B8EA8C, 0xc) {
    GT_STRUCT_BEGIN(Object_08B8EA8C, 0xc)
    GT_MEMBER(Ptr<Object_08BA9498_1>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BA7AC8_1>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088884F0, 0x1c) {
    GT_STRUCT_BEGIN(Object_088884F0, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_088885E4_counted>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_08B8EA8C, fC, 0xc);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_0888832C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0888832C_1, 0x4)
    GT_MEMBER(Ptr<Object_0888832C_1_0>, f0, 0x0);
};

GT_STRUCT(Object_0888832C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0888832C_2, 0x4)
    GT_MEMBER(Ptr<Object_0888832C_2_0>, f0, 0x0);
};

GT_STRUCT(Object_088877DC_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_088877DC_slot, 0x4)
    GT_MEMBER(Ptr<Object_088877DC_block>, f0, 0x0);
};

GT_STRUCT(Object_088870B8, 0x28) {
    GT_STRUCT_BEGIN(Object_088870B8, 0x28)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08B8EA8C, f8, 0x8);
    GT_MEMBER(Ptr<Object_0888832C_1>, f14, 0x14);
    GT_MEMBER(Ptr<Object_088877DC_once>, f18, 0x18);
    GT_MEMBER(Object_088877DC_slot, f1C, 0x1c);
    GT_MEMBER(Ptr<Object_0888832C_2>, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_088FBB70, 0x10) {
    GT_STRUCT_BEGIN(Object_088FBB70, 0x10)
    GT_MEMBER(Ptr<Object_088FBB70_0>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088F2824_renderer, 0x4) {
    GT_STRUCT_BEGIN(Object_088F2824_renderer, 0x4)
    GT_MEMBER(Ptr<Object_088F2BA8>, f0, 0x0);
};

GT_STRUCT(Object_088F27F0, 0x10) {
    GT_STRUCT_BEGIN(Object_088F27F0, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_088F2824_renderer, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088F95A8, 0x10) {
    GT_STRUCT_BEGIN(Object_088F95A8, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08BBB630>, f8, 0x8);
    GT_MEMBER(Ptr<u32>, fC, 0xc);
};

GT_STRUCT(Object_088F24E8_renderer, 0x4) {
    GT_STRUCT_BEGIN(Object_088F24E8_renderer, 0x4)
    GT_MEMBER(Ptr<Object_088F1AC4>, f0, 0x0);
};

GT_STRUCT(Object_088F1C40, 0x10) {
    GT_STRUCT_BEGIN(Object_088F1C40, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_088F24E8_renderer, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08867D0C_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08867D0C_1, 0x10)
    GT_MEMBER(Ptr<Object_088CD73C_table>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08865F04_2>, f4, 0x4);
    GT_MEMBER(Object_08889BB4, f8, 0x8);
};

GT_STRUCT(Object_08B90E50_member_4658, 0x14) {
    GT_STRUCT_BEGIN(Object_08B90E50_member_4658, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08861CB0_lock, 0x4) {
    GT_STRUCT_BEGIN(Object_08861CB0_lock, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088D45D8_1_0, 0x10) {
    GT_STRUCT_BEGIN(Object_088D45D8_1_0, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088D45D8_1, 0x30) {
    GT_STRUCT_BEGIN(Object_088D45D8_1, 0x30)
    GT_MEMBER(Object_088D45D8_1_0[1], f0, 0x0);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(Ptr<u8>, f14, 0x14);
    GT_MEMBER(s8, f28, 0x28);
    GT_MEMBER(s8, f29, 0x29);
    GT_MEMBER(s8, f2A, 0x2a);
    GT_MEMBER(s16, f2C, 0x2c);
};

GT_STRUCT(Object_0885E4DC_entry, 0x50) {
    GT_STRUCT_BEGIN(Object_0885E4DC_entry, 0x50)
    GT_MEMBER(u8, f17, 0x17);
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(u8, f1C, 0x1c);
};

GT_STRUCT(Object_08917840, 0x14) {
    GT_STRUCT_BEGIN(Object_08917840, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08917E5C, 0xc) {
    GT_STRUCT_BEGIN(Object_08917E5C, 0xc)
    GT_MEMBER(u32[1], f8, 0x8);
};

GT_STRUCT(Object_08896EFC, 0x4) {
    GT_STRUCT_BEGIN(Object_08896EFC, 0x4)
    GT_MEMBER(Ptr<Object_08896EFC_target>, f0, 0x0);
};

GT_STRUCT(Object_08894098, 0x4) {
    GT_STRUCT_BEGIN(Object_08894098, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08893C40, 0x4) {
    GT_STRUCT_BEGIN(Object_08893C40, 0x4)
    GT_MEMBER(Ptr<Object_08893C40_target>, f0, 0x0);
};

GT_STRUCT(Object_088915E0, 0x4) {
    GT_STRUCT_BEGIN(Object_088915E0, 0x4)
    GT_MEMBER(Ptr<Object_0889111C>, f0, 0x0);
};

GT_STRUCT(Object_08891838, 0x4) {
    GT_STRUCT_BEGIN(Object_08891838, 0x4)
    GT_MEMBER(Ptr<Object_088917B4>, f0, 0x0);
};

GT_STRUCT(Object_088915E8, 0x4) {
    GT_STRUCT_BEGIN(Object_088915E8, 0x4)
    GT_MEMBER(Ptr<Object_08891140>, f0, 0x0);
};

GT_STRUCT(Object_08865F44, 0x19) {
    GT_STRUCT_BEGIN(Object_08865F44, 0x19)
    GT_MEMBER(u8, f18, 0x18);
};

GT_STRUCT(Object_08865F60, 0x1a) {
    GT_STRUCT_BEGIN(Object_08865F60, 0x1a)
    GT_MEMBER(u8, f19, 0x19);
};

GT_STRUCT(Object_088916C0, 0x4) {
    GT_STRUCT_BEGIN(Object_088916C0, 0x4)
    GT_MEMBER(Ptr<Object_08891650>, f0, 0x0);
};

GT_STRUCT(Object_088D8F8C_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_088D8F8C_1, 0x1c)
    GT_MEMBER(Ptr<Object_088E884C_1>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B8F680>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_088D8CA8_1, 0x3c) {
    GT_STRUCT_BEGIN(Object_088D8CA8_1, 0x3c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(Object_088D8F8C_1, f20, 0x20);
};

GT_STRUCT(Object_0890EFC0, 0xc) {
    GT_STRUCT_BEGIN(Object_0890EFC0, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_0890EFC0_block>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0890F1C0, 0x8) {
    GT_STRUCT_BEGIN(Object_0890F1C0, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_088AFBA4_owner_v2>, f4, 0x4);
};

GT_STRUCT(Object_08893664, 0x4) {
    GT_STRUCT_BEGIN(Object_08893664, 0x4)
    GT_MEMBER(Ptr<Object_08893230>, f0, 0x0);
};

GT_STRUCT(Object_08889CF0, 0x4) {
    GT_STRUCT_BEGIN(Object_08889CF0, 0x4)
    GT_MEMBER(Ptr<Object_08889CF0_object>, f0, 0x0);
};

GT_STRUCT(Object_08917E70, 0xc) {
    GT_STRUCT_BEGIN(Object_08917E70, 0xc)
    GT_MEMBER(u32[1], f8, 0x8);
};

GT_STRUCT(Object_08917E80, 0xc) {
    GT_STRUCT_BEGIN(Object_08917E80, 0xc)
    GT_MEMBER(u32[1], f8, 0x8);
};

GT_STRUCT(Object_088F27F8, 0xc) {
    GT_STRUCT_BEGIN(Object_088F27F8, 0xc)
    GT_MEMBER(Ptr<Object_088F27F8_object>, f8, 0x8);
};

GT_STRUCT(Object_08895E74_2, 0x268) {
    GT_STRUCT_BEGIN(Object_08895E74_2, 0x268)
    GT_MEMBER(Ptr<Object_08895E74_2_60>, f60, 0x60);
    GT_MEMBER(u32, f6C, 0x6c);
    GT_MEMBER(Ptr<Object_0892BB04_kept_v1>, f260, 0x260);
};

GT_STRUCT(Object_0888AD94_record, 0xa8) {
    GT_STRUCT_BEGIN(Object_0888AD94_record, 0xa8)
    GT_MEMBER(u8[16], f0, 0x0);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8, f11, 0x11);
    GT_MEMBER(u8, f12, 0x12);
    GT_MEMBER(u8, f13, 0x13);
    GT_MEMBER(u16, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32[16], f28, 0x28);
    GT_MEMBER(u32[1], f68, 0x68);
};

GT_STRUCT(Object_0888B88C_uses, 0x1b0) {
    GT_STRUCT_BEGIN(Object_0888B88C_uses, 0x1b0)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(u32[1], f1C, 0x1c);
};

GT_STRUCT(Object_08891534, 0x4) {
    GT_STRUCT_BEGIN(Object_08891534, 0x4)
    GT_MEMBER(Ptr<Object_088910C0>, f0, 0x0);
};

GT_STRUCT(Object_08896CC8, 0x8) {
    GT_STRUCT_BEGIN(Object_08896CC8, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32[1], f4, 0x4);
};

GT_STRUCT(Object_0888E77C_4, 0x4) {
    GT_STRUCT_BEGIN(Object_0888E77C_4, 0x4)
    GT_MEMBER(Ptr<Object_0888E77C_4_0>, f0, 0x0);
};

GT_STRUCT(Object_0887ACD0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0887ACD0_1, 0x4)
    GT_MEMBER(Ptr<Object_08AFD994_1>, f0, 0x0);
};

GT_STRUCT(Object_088DAF78_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088DAF78_1, 0x4)
    GT_MEMBER(Ptr<Object_088CE7F0_result>, f0, 0x0);
};

GT_STRUCT(Object_08B1F7B4, 0x0) {
    GT_STRUCT_BEGIN(Object_08B1F7B4, 0x0)
};

GT_STRUCT(Object_0892B9DC_1, 0x2c) {
    GT_STRUCT_BEGIN(Object_0892B9DC_1, 0x2c)
    GT_MEMBER(Object_08B1F7B4, f2C, 0x2c);
};

GT_STRUCT(Object_0892B9DC, 0x264) {
    GT_STRUCT_BEGIN(Object_0892B9DC, 0x264)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08ACD7F4_1, f4, 0x4);
    GT_MEMBER(Ptr<u32>, f260, 0x260);
};

GT_STRUCT(Object_08917E54, 0xc) {
    GT_STRUCT_BEGIN(Object_08917E54, 0xc)
    GT_MEMBER(Ptr<Object_08927278>, f8, 0x8);
};

GT_STRUCT(Object_08891708, 0x4) {
    GT_STRUCT_BEGIN(Object_08891708, 0x4)
    GT_MEMBER(Ptr<Object_08891650>, f0, 0x0);
};

GT_STRUCT(Object_08B21590, 0x6) {
    GT_STRUCT_BEGIN(Object_08B21590, 0x6)
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u16[1], f4, 0x4);
};

GT_STRUCT(Object_088F8A20_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_088F8A20_slot, 0x4)
    GT_MEMBER(u32[1], f0, 0x0);
};

GT_STRUCT(Object_08B19F10, 0xf0) {
    GT_STRUCT_BEGIN(Object_08B19F10, 0xf0)
    GT_MEMBER(Object_08ACD404_1, f0, 0x0);
};

GT_STRUCT(Object_088A71A4_1, 0x0) {
    GT_STRUCT_BEGIN(Object_088A71A4_1, 0x0)
};

GT_STRUCT(Object_08B5F1F8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B5F1F8_1, 0x4)
    GT_MEMBER(Ptr<Object_08B5F2B8_1>, f0, 0x0);
};

GT_STRUCT(Object_08B5F444_leftmost_ref, 0x4) {
    GT_STRUCT_BEGIN(Object_08B5F444_leftmost_ref, 0x4)
    GT_MEMBER(Ptr<Object_08B5F174>, f0, 0x0);
};

GT_STRUCT(Object_08B5F444_rightmost_ref, 0x4) {
    GT_STRUCT_BEGIN(Object_08B5F444_rightmost_ref, 0x4)
    GT_MEMBER(Ptr<Object_08B5F174>, f0, 0x0);
};

GT_STRUCT(Object_08C34990_part, 0x10) {
    GT_STRUCT_BEGIN(Object_08C34990_part, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B5F174, 0x20) {
    GT_STRUCT_BEGIN(Object_08B5F174, 0x20)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08B5F1F8_1, f4, 0x4);
    GT_MEMBER(Object_08B5F444_leftmost_ref, f8, 0x8);
    GT_MEMBER(Object_08B5F444_rightmost_ref, fC, 0xc);
    GT_MEMBER(Object_08C34990_part, f10, 0x10);
};

GT_STRUCT(Object_0890B92C_target_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_0890B92C_target_slot, 0x4)
    GT_MEMBER(Ptr<Object_08AF11A0>, f0, 0x0);
};

GT_STRUCT(Object_08ABEAEC_slot, 0x10) {
    GT_STRUCT_BEGIN(Object_08ABEAEC_slot, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08ABEAEC_buffer>, f8, 0x8);
    GT_MEMBER(Ptr<u32>, fC, 0xc);
};

GT_STRUCT(Object_08ABEAEC_slot_base, 0x218) {
    GT_STRUCT_BEGIN(Object_08ABEAEC_slot_base, 0x218)
    GT_MEMBER(Object_08ABEAEC_slot[16], f0, 0x0);
    GT_MEMBER(Object_08ACD7F4_1, f100, 0x100);
};

GT_STRUCT(Object_088750E4, 0x4) {
    GT_STRUCT_BEGIN(Object_088750E4, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08875114, 0x4) {
    GT_STRUCT_BEGIN(Object_08875114, 0x4)
    GT_MEMBER(Ptr<Object_08869F08_result>, f0, 0x0);
};

GT_STRUCT(Object_08875120, 0x4) {
    GT_STRUCT_BEGIN(Object_08875120, 0x4)
    GT_MEMBER(Ptr<Object_08875514>, f0, 0x0);
};

GT_STRUCT(Object_08875128, 0x4) {
    GT_STRUCT_BEGIN(Object_08875128, 0x4)
    GT_MEMBER(Ptr<Object_0887551C>, f0, 0x0);
};

GT_STRUCT(Object_08875130, 0x4) {
    GT_STRUCT_BEGIN(Object_08875130, 0x4)
    GT_MEMBER(Ptr<Object_08875524>, f0, 0x0);
};

GT_STRUCT(Object_08875088, 0x4) {
    GT_STRUCT_BEGIN(Object_08875088, 0x4)
    GT_MEMBER(Ptr<Object_08875974>, f0, 0x0);
};

GT_STRUCT(Object_08875038, 0x4) {
    GT_STRUCT_BEGIN(Object_08875038, 0x4)
    GT_MEMBER(Ptr<Object_088765D4>, f0, 0x0);
};

GT_STRUCT(Object_08875138, 0x4) {
    GT_STRUCT_BEGIN(Object_08875138, 0x4)
    GT_MEMBER(Ptr<Object_08875138_object>, f0, 0x0);
};

GT_STRUCT(Object_0886A9E0_table, 0x24) {
    GT_STRUCT_BEGIN(Object_0886A9E0_table, 0x24)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_0886AAA4_1, 0x14) {
    GT_STRUCT_BEGIN(Object_0886AAA4_1, 0x14)
    GT_MEMBER(Ptr<Object_0886AAA4_table>, f0, 0x0);
    GT_MEMBER(Ptr<Object_0886A9C0>, f4, 0x4);
    GT_MEMBER(Ptr<Object_0886AF24>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08880D70>, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08AC2204, 0x2c) {
    GT_STRUCT_BEGIN(Object_08AC2204, 0x2c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08AC1E18_1>, f4, 0x4);
    GT_MEMBER(u32[2], f8, 0x8);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08BA42D0, 0x8) {
    GT_STRUCT_BEGIN(Object_08BA42D0, 0x8)
    GT_MEMBER(Ptr<Object_0887DF4C_first_target>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BA42D0_control>, f4, 0x4);
};

GT_STRUCT(Object_0887D38C, 0x64) {
    GT_STRUCT_BEGIN(Object_0887D38C, 0x64)
    GT_MEMBER(Ptr<Object_08C3C850_vtable>, f0, 0x0);
    GT_MEMBER(Object_08AC2204, f4, 0x4);
    GT_MEMBER(Ptr<Object_08AC1E18_1>, f30, 0x30);
    GT_MEMBER(Ptr<u32>, f34, 0x34);
    GT_MEMBER(Ptr<Object_08AC2204>, f38, 0x38);
    GT_MEMBER(u16, f3C, 0x3c);
    GT_MEMBER(u16, f3E, 0x3e);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(Ptr<Object_0886A9E0_1>, f50, 0x50);
    GT_MEMBER(Ptr<Object_0887D3BC_block>, f54, 0x54);
    GT_MEMBER(Object_08BA42D0, f58, 0x58);
    GT_MEMBER(Ptr<Object_0886AF24>, f60, 0x60);
};

GT_STRUCT(Object_08B93AB0, 0x24) {
    GT_STRUCT_BEGIN(Object_08B93AB0, 0x24)
    GT_MEMBER(Object_08B5F174, f4, 0x4);
};

GT_STRUCT(Object_0887D33C, 0x54) {
    GT_STRUCT_BEGIN(Object_0887D33C, 0x54)
    GT_MEMBER(Ptr<Object_0887D33C_child>, f50, 0x50);
};

GT_STRUCT(Object_0887D398, 0x54) {
    GT_STRUCT_BEGIN(Object_0887D398, 0x54)
    GT_MEMBER(Ptr<Object_0886B1A0_result>, f50, 0x50);
};

GT_STRUCT(Object_0887D310, 0x54) {
    GT_STRUCT_BEGIN(Object_0887D310, 0x54)
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_08872548_1, 0x50) {
    GT_STRUCT_BEGIN(Object_08872548_1, 0x50)
    GT_MEMBER(Ptr<Object_08872548_table>, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(Vector3, f14, 0x14);
    GT_MEMBER(Vector3, f20, 0x20);
    GT_MEMBER(Vector3, f2C, 0x2c);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(float, f40, 0x40);
    GT_MEMBER(float, f44, 0x44);
    GT_MEMBER(float, f48, 0x48);
    GT_MEMBER(float, f4C, 0x4c);
};

GT_STRUCT(Object_0887C900, 0x8) {
    GT_STRUCT_BEGIN(Object_0887C900, 0x8)
    GT_MEMBER(Ptr<Object_0887C900_4>, f4, 0x4);
};

GT_STRUCT(Object_0887D364, 0x54) {
    GT_STRUCT_BEGIN(Object_0887D364, 0x54)
    GT_MEMBER(Ptr<Object_0887D364_child>, f50, 0x50);
};

GT_STRUCT(Object_08B93D94_result, 0x18) {
    GT_STRUCT_BEGIN(Object_08B93D94_result, 0x18)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08B93D94_result>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08B93D94_result>, fC, 0xc);
    GT_MEMBER(Ptr<Object_08838DA8_1>, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08B93D94, 0x1f4) {
    GT_STRUCT_BEGIN(Object_08B93D94, 0x1f4)
    GT_MEMBER(Object_08B93D94_result, f4, 0x4);
};

GT_STRUCT(Object_0896BF44, 0x24) {
    GT_STRUCT_BEGIN(Object_0896BF44, 0x24)
    GT_MEMBER(Object_08B5F174, f4, 0x4);
};

GT_STRUCT(Object_08B95120, 0x18) {
    GT_STRUCT_BEGIN(Object_08B95120, 0x18)
    GT_MEMBER(Ptr<Object_08B95120_1>, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08AF43EC_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF43EC_1, 0xc)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_08AF43B4_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF43B4_1, 0xc)
    GT_MEMBER(float[3], f0, 0x0);
};

GT_STRUCT(Object_0886CBE8_1_98, 0xc) {
    GT_STRUCT_BEGIN(Object_0886CBE8_1_98, 0xc)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0886CBE8_1, 0xbc) {
    GT_STRUCT_BEGIN(Object_0886CBE8_1, 0xbc)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(Object_08AF43EC_1, f10, 0x10);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(Object_08AF43B4_1, f30, 0x30);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(Vector3, f40, 0x40);
    GT_MEMBER(float, f50, 0x50);
    GT_MEMBER(float, f54, 0x54);
    GT_MEMBER(float, f58, 0x58);
    GT_MEMBER(Ptr<Object_08870218_child>, f80, 0x80);
    GT_MEMBER(u32, f84, 0x84);
    GT_MEMBER(Ptr<u8>, f88, 0x88);
    GT_MEMBER(u8, f8C, 0x8c);
    GT_MEMBER(float, f90, 0x90);
    GT_MEMBER(float, f94, 0x94);
    GT_MEMBER(Object_0886CBE8_1_98[3], f98, 0x98);
};

GT_STRUCT(Object_0886CE44_list_a, 0x18) {
    GT_STRUCT_BEGIN(Object_0886CE44_list_a, 0x18)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_0886CE44_list_b, 0x18) {
    GT_STRUCT_BEGIN(Object_0886CE44_list_b, 0x18)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_0886CE44_list_c, 0x18) {
    GT_STRUCT_BEGIN(Object_0886CE44_list_c, 0x18)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_0886CE44_v1, 0x24) {
    GT_STRUCT_BEGIN(Object_0886CE44_v1, 0x24)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_0886DB78_result, 0x6) {
    GT_STRUCT_BEGIN(Object_0886DB78_result, 0x6)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u16, f4, 0x4);
};

GT_STRUCT(Object_0887C5A4, 0x8) {
    GT_STRUCT_BEGIN(Object_0887C5A4, 0x8)
    GT_MEMBER(Ptr<Object_0887C3AC>, f4, 0x4);
};

GT_STRUCT(Object_08872834_1, 0x38) {
    GT_STRUCT_BEGIN(Object_08872834_1, 0x38)
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_08AF322C, 0x14) {
    GT_STRUCT_BEGIN(Object_08AF322C, 0x14)
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
};

GT_STRUCT(Object_089F09EC_1, 0xc) {
    GT_STRUCT_BEGIN(Object_089F09EC_1, 0xc)
    GT_MEMBER(Ptr<Object_0880D054_2>, f0, 0x0);
};

GT_STRUCT(Object_0886F85C, 0x14) {
    GT_STRUCT_BEGIN(Object_0886F85C, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_088845A0_element_v2, 0x14) {
    GT_STRUCT_BEGIN(Object_088845A0_element_v2, 0x14)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_0886FA90, 0xd8) {
    GT_STRUCT_BEGIN(Object_0886FA90, 0xd8)
    GT_MEMBER(u32, f5C, 0x5c);
    GT_MEMBER(u32, f60, 0x60);
    GT_MEMBER(Object_088845A0_element_v2[4], f88, 0x88);
};

GT_STRUCT(Object_0886FDB0, 0x14) {
    GT_STRUCT_BEGIN(Object_0886FDB0, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08870210, 0x14) {
    GT_STRUCT_BEGIN(Object_08870210, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_0886CBE8_1>, fC, 0xc);
    GT_MEMBER(Ptr<u32>, f10, 0x10);
};

GT_STRUCT(Object_088CDE3C_state, 0x10) {
    GT_STRUCT_BEGIN(Object_088CDE3C_state, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088A84B0, 0xb8) {
    GT_STRUCT_BEGIN(Object_088A84B0, 0xb8)
    GT_MEMBER(u8, f44, 0x44);
    GT_MEMBER(float, f48, 0x48);
    GT_MEMBER(u32, f4C, 0x4c);
    GT_MEMBER(u32, f50, 0x50);
    GT_MEMBER(u32, fAC, 0xac);
    GT_MEMBER(float, fB0, 0xb0);
    GT_MEMBER(float, fB4, 0xb4);
};

GT_STRUCT(Object_088CDD7C, 0x24) {
    GT_STRUCT_BEGIN(Object_088CDD7C, 0x24)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(Vector3, f14, 0x14);
    GT_MEMBER(u8, f20, 0x20);
};

GT_STRUCT(Object_0888233C_1_514, 0x20) {
    GT_STRUCT_BEGIN(Object_0888233C_1_514, 0x20)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_0888233C_1, 0xad8) {
    GT_STRUCT_BEGIN(Object_0888233C_1, 0xad8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(Object_088CDE3C_state, f34, 0x34);
    GT_MEMBER(float, f44, 0x44);
    GT_MEMBER(u32, f48, 0x48);
    GT_MEMBER(u32, f50, 0x50);
    GT_MEMBER(u32, f54, 0x54);
    GT_MEMBER(float, f8C, 0x8c);
    GT_MEMBER(float, f90, 0x90);
    GT_MEMBER(float, f94, 0x94);
    GT_MEMBER(float, f98, 0x98);
    GT_MEMBER(float, f9C, 0x9c);
    GT_MEMBER(float[4], fB8, 0xb8);
    GT_MEMBER(float[44], fC8, 0xc8);
    GT_MEMBER(Object_088A84B0[4], f178, 0x178);
    GT_MEMBER(Object_088CDD7C[4], f458, 0x458);
    GT_MEMBER(float[11], f4E8, 0x4e8);
    GT_MEMBER(Object_0888233C_1_514[31], f514, 0x514);
    GT_MEMBER(u8, f8F8, 0x8f8);
    GT_MEMBER(u16, fAB4, 0xab4);
    GT_MEMBER(u16, fAB6, 0xab6);
    GT_MEMBER(u32, fAB8, 0xab8);
    GT_MEMBER(u32, fABC, 0xabc);
    GT_MEMBER(u32, fAC0, 0xac0);
    GT_MEMBER(u8, fAC4, 0xac4);
    GT_MEMBER(u8, fAC5, 0xac5);
};

GT_STRUCT(Object_0890AFC0, 0x8) {
    GT_STRUCT_BEGIN(Object_0890AFC0, 0x8)
    GT_MEMBER(Ptr<Object_0887AA74>, f0, 0x0);
    GT_MEMBER(Ptr<u32>, f4, 0x4);
};

GT_STRUCT(Object_08AF43D0_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08AF43D0_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B98FB8, 0x8) {
    GT_STRUCT_BEGIN(Object_08B98FB8, 0x8)
    GT_MEMBER(Ptr<Object_08874820_new_holder>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08874820_new_block>, f4, 0x4);
};

GT_STRUCT(Object_08909D98, 0x10) {
    GT_STRUCT_BEGIN(Object_08909D98, 0x10)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(Ptr<Object_08909D98_block>, f4, 0x4);
    GT_MEMBER(u32[1], f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_08BACF7C_record, 0xd4) {
    GT_STRUCT_BEGIN(Object_08BACF7C_record, 0xd4)
    GT_MEMBER(u32, fCC, 0xcc);
    GT_MEMBER(u8, fD0, 0xd0);
    GT_MEMBER(u8, fD1, 0xd1);
    GT_MEMBER(u8, fD2, 0xd2);
};

GT_STRUCT(Object_0888619C_halves, 0x6) {
    GT_STRUCT_BEGIN(Object_0888619C_halves, 0x6)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u16[1], f2, 0x2);
    GT_MEMBER(s16, f4, 0x4);
};

GT_STRUCT(Object_08B4B114_1, 0x40) {
    GT_STRUCT_BEGIN(Object_08B4B114_1, 0x40)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float, f3C, 0x3c);
};

GT_STRUCT(Object_0889A5BC_list, 0xc) {
    GT_STRUCT_BEGIN(Object_0889A5BC_list, 0xc)
    GT_MEMBER(Ptr<Object_08AF5D60_4>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0889AD18, 0x8) {
    GT_STRUCT_BEGIN(Object_0889AD18, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_088737EC>, f4, 0x4);
};

GT_STRUCT(Object_0889966C, 0x8) {
    GT_STRUCT_BEGIN(Object_0889966C, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_088737EC>, f4, 0x4);
};

GT_STRUCT(Object_08BACF7C_v1_b20, 0x10) {
    GT_STRUCT_BEGIN(Object_08BACF7C_v1_b20, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_088737EC>, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BACB08, 0x10) {
    GT_STRUCT_BEGIN(Object_08BACB08, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_088737EC>, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BACF7C_a1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BACF7C_a1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_088737EC>, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BACF7C_a3, 0xc) {
    GT_STRUCT_BEGIN(Object_08BACF7C_a3, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_088737EC>, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08BACF7C_t0, 0xc) {
    GT_STRUCT_BEGIN(Object_08BACF7C_t0, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_088737EC>, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_0889FBA0, 0xac8) {
    GT_STRUCT_BEGIN(Object_0889FBA0, 0xac8)
    GT_MEMBER(float, f58, 0x58);
    GT_MEMBER(float, f60, 0x60);
    GT_MEMBER(float, f64, 0x64);
    GT_MEMBER(float, f68, 0x68);
    GT_MEMBER(float, f74, 0x74);
    GT_MEMBER(float, f78, 0x78);
    GT_MEMBER(float, f80, 0x80);
    GT_MEMBER(float, f84, 0x84);
    GT_MEMBER(float, f88, 0x88);
    GT_MEMBER(u32, fAB8, 0xab8);
    GT_MEMBER(u32, fAC0, 0xac0);
    GT_MEMBER(u8, fAC4, 0xac4);
    GT_MEMBER(u8, fAC5, 0xac5);
};

GT_STRUCT(Object_088737EC_1074, 0x24) {
    GT_STRUCT_BEGIN(Object_088737EC_1074, 0x24)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
    GT_MEMBER(float, z, 0x8);
};

GT_STRUCT(Object_08B99268, 0x8) {
    GT_STRUCT_BEGIN(Object_08B99268, 0x8)
    GT_MEMBER(Ptr<Object_08874C04_entry>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B0C23C, 0x34) {
    GT_STRUCT_BEGIN(Object_08B0C23C, 0x34)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u8, f30, 0x30);
};

GT_STRUCT(Object_08B0DC34, 0x130) {
    GT_STRUCT_BEGIN(Object_08B0DC34, 0x130)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08ACD404_1, f4, 0x4);
    GT_MEMBER(u32, fF4, 0xf4);
    GT_MEMBER(Object_08B0C23C, fF8, 0xf8);
};

GT_STRUCT(Object_08AC0290_1, 0x150) {
    GT_STRUCT_BEGIN(Object_08AC0290_1, 0x150)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08AC0248_1>, f8, 0x8);
    GT_MEMBER(u8, f16, 0x16);
    GT_MEMBER(Object_08B0DC34, f20, 0x20);
};

GT_STRUCT(Object_08AD0700, 0x398) {
    GT_STRUCT_BEGIN(Object_08AD0700, 0x398)
    GT_MEMBER(Object_08AC0290_1, f248, 0x248);
};

GT_STRUCT(Object_08B9A258, 0x8) {
    GT_STRUCT_BEGIN(Object_08B9A258, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AD07B8, 0x398) {
    GT_STRUCT_BEGIN(Object_08AD07B8, 0x398)
    GT_MEMBER(Object_08AC0290_1, f248, 0x248);
};

GT_STRUCT(Object_08AD04AC, 0x434) {
    GT_STRUCT_BEGIN(Object_08AD04AC, 0x434)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u8, fD, 0xd);
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(u8, fF, 0xf);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8, f215, 0x215);
    GT_MEMBER(u32, f414, 0x414);
    GT_MEMBER(u32, f418, 0x418);
    GT_MEMBER(u32, f41C, 0x41c);
    GT_MEMBER(u32, f420, 0x420);
    GT_MEMBER(u32, f424, 0x424);
    GT_MEMBER(u32, f428, 0x428);
    GT_MEMBER(float, f42C, 0x42c);
    GT_MEMBER(u32, f430, 0x430);
};

GT_STRUCT(Object_08AF4470, 0x10) {
    GT_STRUCT_BEGIN(Object_08AF4470, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08AF4468, 0xc) {
    GT_STRUCT_BEGIN(Object_08AF4468, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AF4458, 0x8) {
    GT_STRUCT_BEGIN(Object_08AF4458, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AF43EC, 0x38) {
    GT_STRUCT_BEGIN(Object_08AF43EC, 0x38)
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_08AF43B4, 0x20) {
    GT_STRUCT_BEGIN(Object_08AF43B4, 0x20)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08B8ED98, 0x38) {
    GT_STRUCT_BEGIN(Object_08B8ED98, 0x38)
    GT_MEMBER(Ptr<Object_08B8ED98_block>, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08B9A958, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B9A958, 0x1c)
    GT_MEMBER(Ptr<Object_088E884C_1>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08B9AB4C, 0x1c) {
    GT_STRUCT_BEGIN(Object_08B9AB4C, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08AC26A4, 0x4) {
    GT_STRUCT_BEGIN(Object_08AC26A4, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0890E41C_s0, 0x40) {
    GT_STRUCT_BEGIN(Object_0890E41C_s0, 0x40)
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(Vector4, f20, 0x20);
    GT_MEMBER(Vector4, f30, 0x30);
};

GT_STRUCT(Object_0887C8E8, 0x8) {
    GT_STRUCT_BEGIN(Object_0887C8E8, 0x8)
    GT_MEMBER(Ptr<Object_0887C894>, f0, 0x0);
    GT_MEMBER(Ptr<Object_0887C894>, f4, 0x4);
};

GT_STRUCT(Object_0887CA00, 0xc) {
    GT_STRUCT_BEGIN(Object_0887CA00, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_0887C8E8, f4, 0x4);
};

GT_STRUCT(Object_08B9B6E0, 0xc) {
    GT_STRUCT_BEGIN(Object_08B9B6E0, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08BA3718, 0x8) {
    GT_STRUCT_BEGIN(Object_08BA3718, 0x8)
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08A3E4F8_inner, 0x8) {
    GT_STRUCT_BEGIN(Object_08A3E4F8_inner, 0x8)
    GT_MEMBER(Ptr<Object_08A3D710>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08C1B6D0>, f4, 0x4);
};

GT_STRUCT(Object_088854A8, 0x10) {
    GT_STRUCT_BEGIN(Object_088854A8, 0x10)
    GT_MEMBER(Ptr<Object_088854A8_C>, fC, 0xc);
};

GT_STRUCT(Object_08899E34, 0x8) {
    GT_STRUCT_BEGIN(Object_08899E34, 0x8)
    GT_MEMBER(Ptr<Object_088737EC>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BACAE8>, f4, 0x4);
};

GT_STRUCT(Object_088A8568, 0x1c) {
    GT_STRUCT_BEGIN(Object_088A8568, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_088A8AC4_1>, f4, 0x4);
    GT_MEMBER(Ptr<Object_088A8AC4_1>, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_088A09DC_small, 0x14) {
    GT_STRUCT_BEGIN(Object_088A09DC_small, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
};

GT_STRUCT(Object_0889FC80, 0xd8) {
    GT_STRUCT_BEGIN(Object_0889FC80, 0xd8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_088A09DC_1>, f8, 0x8);
    GT_MEMBER(Ptr<Object_088A09DC_1>, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(Object_088A8568[4], f18, 0x18);
    GT_MEMBER(Object_088A09DC_small[4], f88, 0x88);
};

GT_STRUCT(Object_088845A0_second_array, 0x1c) {
    GT_STRUCT_BEGIN(Object_088845A0_second_array, 0x1c)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08AF7FF8_1, 0x2c) {
    GT_STRUCT_BEGIN(Object_08AF7FF8_1, 0x2c)
    GT_MEMBER(Ptr<Object_088853F0_1>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08AF6474_2>, f4, 0x4);
    GT_MEMBER(Ptr<float>, fC, 0xc);
    GT_MEMBER(Ptr<u8>, f10, 0x10);
    GT_MEMBER(Ptr<Object_08AF92E8_table>, f14, 0x14);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(s16, f20, 0x20);
    GT_MEMBER(u16, f22, 0x22);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08885790_position, 0xc) {
    GT_STRUCT_BEGIN(Object_08885790_position, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08BA7D2C, 0xc) {
    GT_STRUCT_BEGIN(Object_08BA7D2C, 0xc)
    GT_MEMBER(Ptr<Object_08BA76B8>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BA76B8_1>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08BA7990_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08BA7990_node, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B1C2BC, 0x50) {
    GT_STRUCT_BEGIN(Object_08B1C2BC, 0x50)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, f44, 0x44);
};

GT_STRUCT(Object_088877DC_slot_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_088877DC_slot_v2, 0x4)
    GT_MEMBER(Ptr<Object_088877DC_block>, f0, 0x0);
};

GT_STRUCT(Object_08BA9710, 0xc) {
    GT_STRUCT_BEGIN(Object_08BA9710, 0xc)
    GT_MEMBER(Ptr<Object_08BA8D90>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BA8D90_1>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B1BF1C, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1BF1C, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08BBB988_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08BBB988_entry, 0x4)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_08BAAD9C, 0xc) {
    GT_STRUCT_BEGIN(Object_08BAAD9C, 0xc)
    GT_MEMBER(Ptr<Object_08BAA4E0>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BAA4E0_1>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B1BE50, 0x8) {
    GT_STRUCT_BEGIN(Object_08B1BE50, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08896FB8, 0x4) {
    GT_STRUCT_BEGIN(Object_08896FB8, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088D0DC4_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_088D0DC4_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088D1858_result, 0x10) {
    GT_STRUCT_BEGIN(Object_088D1858_result, 0x10)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_0888C228_1, 0x1cc) {
    GT_STRUCT_BEGIN(Object_0888C228_1, 0x1cc)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(u8, f24, 0x24);
    GT_MEMBER(u8, f25, 0x25);
    GT_MEMBER(u8, f27, 0x27);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u8, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u8, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, f44, 0x44);
    GT_MEMBER(u8, f48, 0x48);
    GT_MEMBER(u32, f4C, 0x4c);
    GT_MEMBER(float, f50, 0x50);
    GT_MEMBER(u32, f54, 0x54);
    GT_MEMBER(u8, f58, 0x58);
    GT_MEMBER(u8, f59, 0x59);
    GT_MEMBER(u8, f5A, 0x5a);
    GT_MEMBER(u8, f5B, 0x5b);
    GT_MEMBER(u32, f5C, 0x5c);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(u32, f74, 0x74);
    GT_MEMBER(u32, f78, 0x78);
    GT_MEMBER(u32, f7C, 0x7c);
    GT_MEMBER(u32[16], f80, 0x80);
    GT_MEMBER(u32[16], fC0, 0xc0);
    GT_MEMBER(u32[16], f100, 0x100);
    GT_MEMBER(u32, f140, 0x140);
    GT_MEMBER(u32[16], f144, 0x144);
    GT_MEMBER(Object_088D0DC4_slot[4], f184, 0x184);
    GT_MEMBER(u32, f194, 0x194);
    GT_MEMBER(u8, f198, 0x198);
    GT_MEMBER(u8, f199, 0x199);
    GT_MEMBER(Vector4, f19C, 0x19c);
    GT_MEMBER(Vector4, f1AC, 0x1ac);
    GT_MEMBER(Object_088D1858_result, f1BC, 0x1bc);
};

GT_STRUCT(Object_0888F3CC, 0x8) {
    GT_STRUCT_BEGIN(Object_0888F3CC, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0888F53C, 0x8) {
    GT_STRUCT_BEGIN(Object_0888F53C, 0x8)
    GT_MEMBER(Ptr<Object_0888F53C_1>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08890788_table_compact, 0x8) {
    GT_STRUCT_BEGIN(Object_08890788_table_compact, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088A6F74, 0x4) {
    GT_STRUCT_BEGIN(Object_088A6F74, 0x4)
    GT_MEMBER(Ptr<Object_088A6DEC>, f0, 0x0);
};

GT_STRUCT(Object_088D53FC, 0x4) {
    GT_STRUCT_BEGIN(Object_088D53FC, 0x4)
    GT_MEMBER(Ptr<Object_088D53FC_source>, f0, 0x0);
};

GT_STRUCT(Object_088A34BC_member_slot, 0x8) {
    GT_STRUCT_BEGIN(Object_088A34BC_member_slot, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B34584, 0x28) {
    GT_STRUCT_BEGIN(Object_08B34584, 0x28)
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08B1C920, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1C920, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<u8>, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0892B440, 0x8) {
    GT_STRUCT_BEGIN(Object_0892B440, 0x8)
    GT_MEMBER(u8[4], f0, 0x0);
    GT_MEMBER(s16, f4, 0x4);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, f7, 0x7);
};

GT_STRUCT(Object_088970D4, 0x4) {
    GT_STRUCT_BEGIN(Object_088970D4, 0x4)
    GT_MEMBER(Ptr<Object_088970D4_0>, f0, 0x0);
};

GT_STRUCT(Object_088F9420_1, 0x0) {
    GT_STRUCT_BEGIN(Object_088F9420_1, 0x0)
};

GT_STRUCT(Object_088FED3C_holder, 0x8) {
    GT_STRUCT_BEGIN(Object_088FED3C_holder, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BAEF98, 0x4) {
    GT_STRUCT_BEGIN(Object_08BAEF98, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088FF228_target, 0x8) {
    GT_STRUCT_BEGIN(Object_088FF228_target, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08BAEF98, f4, 0x4);
};

GT_STRUCT(Object_088FF228_target_v2, 0x8) {
    GT_STRUCT_BEGIN(Object_088FF228_target_v2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08BAEF98, f4, 0x4);
};

GT_STRUCT(Object_08898918_1, 0x48) {
    GT_STRUCT_BEGIN(Object_08898918_1, 0x48)
    GT_MEMBER(Ptr<Object_08903350>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08900DE8>, f4, 0x4);
    GT_MEMBER(Object_088FED3C_holder[2], f10, 0x10);
    GT_MEMBER(Ptr<Object_088FE3A4_owner>, f20, 0x20);
    GT_MEMBER(Object_088FF228_target, f28, 0x28);
    GT_MEMBER(Object_088FF228_target_v2, f34, 0x34);
    GT_MEMBER(Ptr<Object_08900058>, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u8, f44, 0x44);
};

GT_STRUCT(Object_088F93EC_1, 0x0) {
    GT_STRUCT_BEGIN(Object_088F93EC_1, 0x0)
};

GT_STRUCT(Object_088FE5B4_entry, 0x60) {
    GT_STRUCT_BEGIN(Object_088FE5B4_entry, 0x60)
    GT_MEMBER(s16, f2C, 0x2c);
};

GT_STRUCT(Object_08899D84_3C, 0x18) {
    GT_STRUCT_BEGIN(Object_08899D84_3C, 0x18)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(u8, f14, 0x14);
};

GT_STRUCT(Object_08899D84_A8, 0x1c) {
    GT_STRUCT_BEGIN(Object_08899D84_A8, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_088AA230_block, 0xad8) {
    GT_STRUCT_BEGIN(Object_088AA230_block, 0xad8)
    GT_MEMBER(Object_0888233C_1, f0, 0x0);
};

GT_STRUCT(Object_08899D84, 0xc68) {
    GT_STRUCT_BEGIN(Object_08899D84, 0xc68)
    GT_MEMBER(Ptr<Object_08899D84_0>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_088A3654>, f8, 0x8);
    GT_MEMBER(Ptr<Car>, fC, 0xc);
    GT_MEMBER(Ptr<Object_088A5928>, f10, 0x10);
    GT_MEMBER(u8[4], f14, 0x14);
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float[1], f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(u8, f38, 0x38);
    GT_MEMBER(u8, f39, 0x39);
    GT_MEMBER(Object_08899D84_3C[4], f3C, 0x3c);
    GT_MEMBER(u8, f9C, 0x9c);
    GT_MEMBER(u32, fA0, 0xa0);
    GT_MEMBER(Object_08899D84_A8[4], fA8, 0xa8);
    GT_MEMBER(Object_08B4B114_1, f150, 0x150);
    GT_MEMBER(Object_088AA230_block, f190, 0x190);
};

GT_STRUCT(Object_08BAC46C, 0xc) {
    GT_STRUCT_BEGIN(Object_08BAC46C, 0xc)
    GT_MEMBER(Ptr<Object_08BAC354_1>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BAC354_1>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AF6474_2, 0x18) {
    GT_STRUCT_BEGIN(Object_08AF6474_2, 0x18)
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_088AA774_block, 0x4) {
    GT_STRUCT_BEGIN(Object_088AA774_block, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088AA774_base_E0, 0x10) {
    GT_STRUCT_BEGIN(Object_088AA774_base_E0, 0x10)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
    GT_MEMBER(float, z, 0x8);
};

GT_STRUCT(Object_088AA774_base, 0x200) {
    GT_STRUCT_BEGIN(Object_088AA774_base, 0x200)
    GT_MEMBER(Vector4[14], f0, 0x0);
    GT_MEMBER(Object_088AA774_base_E0[12], fE0, 0xe0);
    GT_MEMBER(float, f1A0, 0x1a0);
    GT_MEMBER(float, f1A4, 0x1a4);
    GT_MEMBER(float, f1A8, 0x1a8);
    GT_MEMBER(float, f1AC, 0x1ac);
    GT_MEMBER(float, f1B0, 0x1b0);
    GT_MEMBER(float, f1B4, 0x1b4);
    GT_MEMBER(float, f1B8, 0x1b8);
    GT_MEMBER(float, f1BC, 0x1bc);
    GT_MEMBER(u8[56], f1C0, 0x1c0);
    GT_MEMBER(u32, f1F8, 0x1f8);
    GT_MEMBER(u32, f1FC, 0x1fc);
};

GT_STRUCT(Object_0889C2C0_5, 0x4) {
    GT_STRUCT_BEGIN(Object_0889C2C0_5, 0x4)
    GT_MEMBER(Ptr<Object_0890A188_user>, f0, 0x0);
};

GT_STRUCT(Object_0891126C, 0x8) {
    GT_STRUCT_BEGIN(Object_0891126C, 0x8)
    GT_MEMBER(Ptr<Object_08911594_1>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08911780, 0x4) {
    GT_STRUCT_BEGIN(Object_08911780, 0x4)
    GT_MEMBER(Ptr<Object_08911130>, f0, 0x0);
};

GT_STRUCT(Object_08BAD7F0_entry, 0x14) {
    GT_STRUCT_BEGIN(Object_08BAD7F0_entry, 0x14)
    GT_MEMBER(Ptr<u32>, f0, 0x0);
};

GT_STRUCT(Object_08B1BE30, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1BE30, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089592BC_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089592BC_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089592BC_4, 0x4) {
    GT_STRUCT_BEGIN(Object_089592BC_4, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088D176C_address_store, 0x4) {
    GT_STRUCT_BEGIN(Object_088D176C_address_store, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088A6C80_to, 0x180) {
    GT_STRUCT_BEGIN(Object_088A6C80_to, 0x180)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8[4], f4, 0x4);
    GT_MEMBER(u32[8], f8, 0x8);
};

GT_STRUCT(Object_0892C9F0, 0x180) {
    GT_STRUCT_BEGIN(Object_0892C9F0, 0x180)
    GT_MEMBER(Object_088A6C80_to[1], f0, 0x0);
};

GT_STRUCT(Object_0892F0A8_1, 0x180) {
    GT_STRUCT_BEGIN(Object_0892F0A8_1, 0x180)
    GT_MEMBER(u32, fF8, 0xf8);
    GT_MEMBER(u32, fFC, 0xfc);
};

GT_STRUCT(Object_0896108C, 0x10) {
    GT_STRUCT_BEGIN(Object_0896108C, 0x10)
    GT_MEMBER(Ptr<Object_088A7F1C_holder>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B05370_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08B05370_0, 0x10)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
    GT_MEMBER(float, z, 0x8);
};

GT_STRUCT(Object_08B05370_pair, 0x2) {
    GT_STRUCT_BEGIN(Object_08B05370_pair, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08B05370, 0x200) {
    GT_STRUCT_BEGIN(Object_08B05370, 0x200)
    GT_MEMBER(Object_08B05370_0[28], f0, 0x0);
    GT_MEMBER(Object_08B05370_pair, f1C0, 0x1c0);
    GT_MEMBER(u32, f1FC, 0x1fc);
};

GT_STRUCT(Object_08AD2174_point, 0x50) {
    GT_STRUCT_BEGIN(Object_08AD2174_point, 0x50)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B4BA68_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08B4BA68_1, 0xc)
    GT_MEMBER(Vector3, f0, 0x0);
};

GT_STRUCT(Object_08AD1040, 0x7c) {
    GT_STRUCT_BEGIN(Object_08AD1040, 0x7c)
    GT_MEMBER(Vector3, f40, 0x40);
    GT_MEMBER(Object_08B4BA68_1, f4C, 0x4c);
    GT_MEMBER(Object_08B4BA68_1, f58, 0x58);
    GT_MEMBER(u32[3], f64, 0x64);
    GT_MEMBER(float, f70, 0x70);
    GT_MEMBER(float, f74, 0x74);
    GT_MEMBER(u8, f78, 0x78);
    GT_MEMBER(u8, f79, 0x79);
};

GT_STRUCT(Object_08AD11C4, 0x1c) {
    GT_STRUCT_BEGIN(Object_08AD11C4, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f18, 0x18);
};

GT_STRUCT(Object_08AD272C_sync, 0x8) {
    GT_STRUCT_BEGIN(Object_08AD272C_sync, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08AD272C_listener>, f4, 0x4);
};

GT_STRUCT(Object_08C3DAA0, 0x3d9a) {
    GT_STRUCT_BEGIN(Object_08C3DAA0, 0x3d9a)
    GT_MEMBER(u16, f3D98, 0x3d98);
};

GT_STRUCT(Object_08AD1518, 0x4040) {
    GT_STRUCT_BEGIN(Object_08AD1518, 0x4040)
    GT_MEMBER(Object_08AD2174_point[3], fC0, 0xc0);
    GT_MEMBER(u32, f1C0, 0x1c0);
    GT_MEMBER(Object_08AD1040, f1D0, 0x1d0);
    GT_MEMBER(float, f254, 0x254);
    GT_MEMBER(float, f258, 0x258);
    GT_MEMBER(float, f25C, 0x25c);
    GT_MEMBER(float, f260, 0x260);
    GT_MEMBER(float, f264, 0x264);
    GT_MEMBER(float, f26C, 0x26c);
    GT_MEMBER(u8, f278, 0x278);
    GT_MEMBER(u8, f279, 0x279);
    GT_MEMBER(u8, f27A, 0x27a);
    GT_MEMBER(Object_08AD11C4, f27C, 0x27c);
    GT_MEMBER(Object_08AD272C_sync, f29C, 0x29c);
    GT_MEMBER(Object_08C3DAA0, f2A4, 0x2a4);
};

GT_STRUCT(Object_08B2C2E0, 0x60) {
    GT_STRUCT_BEGIN(Object_08B2C2E0, 0x60)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B2C42C_1>, f4, 0x4);
    GT_MEMBER(Ptr<Object_08B2C42C_1>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08B2C42C_1>, fC, 0xc);
    GT_MEMBER(u32[16], f10, 0x10);
    GT_MEMBER(Ptr<Object_08B2C42C_1>, f50, 0x50);
    GT_MEMBER(u32, f54, 0x54);
    GT_MEMBER(Object_08B2C2C8, f58, 0x58);
};

GT_STRUCT(Object_088AEFD4, 0x8) {
    GT_STRUCT_BEGIN(Object_088AEFD4, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08898918_1>, f4, 0x4);
};

GT_STRUCT(Object_088AF0B0, 0x8) {
    GT_STRUCT_BEGIN(Object_088AF0B0, 0x8)
    GT_MEMBER(Ptr<Object_088AF0B0_0>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088B0818_2, 0x8) {
    GT_STRUCT_BEGIN(Object_088B0818_2, 0x8)
    GT_MEMBER(Ptr<Object_08A5D460>, f0, 0x0);
    GT_MEMBER(Ptr<Object_088AFB3C_next>, f4, 0x4);
};

GT_STRUCT(Object_088B0AA0, 0x24) {
    GT_STRUCT_BEGIN(Object_088B0AA0, 0x24)
    GT_MEMBER(Ptr<Object_08838DA8_1>, f0, 0x0);
    GT_MEMBER(Ptr<Object_088B0AA0>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08BD8780_from, 0x10) {
    GT_STRUCT_BEGIN(Object_08BD8780_from, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08909FC8_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08909FC8_1, 0x8)
    GT_MEMBER(Ptr<Object_08909FC8>, f0, 0x0);
    GT_MEMBER(Ptr<Object_0889B6B0_control>, f4, 0x4);
};

GT_STRUCT(Object_0890F1C0_address, 0x4) {
    GT_STRUCT_BEGIN(Object_0890F1C0_address, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BAED18_result, 0x1c) {
    GT_STRUCT_BEGIN(Object_08BAED18_result, 0x1c)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08BAED18_result>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08BAED18_result>, fC, 0xc);
    GT_MEMBER(Ptr<Object_08838DA8_1>, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Ptr<Object_088B0638_counted>, f18, 0x18);
};

GT_STRUCT(Object_08BAED18, 0x20) {
    GT_STRUCT_BEGIN(Object_08BAED18, 0x20)
    GT_MEMBER(Object_08BAED18_result, f4, 0x4);
};

GT_STRUCT(Object_08BB0C58_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BB0C58_1, 0x8)
    GT_MEMBER(Ptr<Object_088B4398>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088BA534_1, 0xc) {
    GT_STRUCT_BEGIN(Object_088BA534_1, 0xc)
    GT_MEMBER(s8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f6, 0x6);
};

GT_STRUCT(Object_088BC9A8, 0x10) {
    GT_STRUCT_BEGIN(Object_088BC9A8, 0x10)
    GT_MEMBER(Ptr<CarRecord>, f0, 0x0);
    GT_MEMBER(Ptr<Object_088BC31C_scale_object>, f4, 0x4);
    GT_MEMBER(Ptr<Object_08865F04_2>, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088C37C0, 0x30) {
    GT_STRUCT_BEGIN(Object_088C37C0, 0x30)
    GT_MEMBER(Ptr<Object_088B5670_1>, f1C, 0x1c);
    GT_MEMBER(Ptr<Object_088C37C0_q>, f24, 0x24);
    GT_MEMBER(Ptr<Object_088B5D30>, f28, 0x28);
    GT_MEMBER(Ptr<Object_088B5534>, f2C, 0x2c);
};

GT_STRUCT(Object_088B6600_result, 0x8) {
    GT_STRUCT_BEGIN(Object_088B6600_result, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_088B66E8_result, 0x8) {
    GT_STRUCT_BEGIN(Object_088B66E8_result, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_088B67DC_2, 0x48) {
    GT_STRUCT_BEGIN(Object_088B67DC_2, 0x48)
    GT_MEMBER(Object_088B66E8_result[8], f0, 0x0);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(float, f44, 0x44);
};

GT_STRUCT(Object_088B5DA4, 0x19c) {
    GT_STRUCT_BEGIN(Object_088B5DA4, 0x19c)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float, f40, 0x40);
    GT_MEMBER(float, f44, 0x44);
    GT_MEMBER(float, f48, 0x48);
    GT_MEMBER(float, f50, 0x50);
    GT_MEMBER(float, f54, 0x54);
    GT_MEMBER(float, f58, 0x58);
    GT_MEMBER(float, f60, 0x60);
    GT_MEMBER(float, f64, 0x64);
    GT_MEMBER(float, f68, 0x68);
    GT_MEMBER(float, f70, 0x70);
    GT_MEMBER(float, f78, 0x78);
    GT_MEMBER(float, f80, 0x80);
    GT_MEMBER(float, f84, 0x84);
    GT_MEMBER(Object_088B6600_result, f88, 0x88);
    GT_MEMBER(Object_088B6600_result, f90, 0x90);
    GT_MEMBER(float, f98, 0x98);
    GT_MEMBER(float, f9C, 0x9c);
    GT_MEMBER(float, fA0, 0xa0);
    GT_MEMBER(Object_088B67DC_2[3], fA4, 0xa4);
    GT_MEMBER(u32[3], f17C, 0x17c);
    GT_MEMBER(u32, f188, 0x188);
    GT_MEMBER(u32, f18C, 0x18c);
    GT_MEMBER(float, f190, 0x190);
    GT_MEMBER(float, f194, 0x194);
    GT_MEMBER(u32, f198, 0x198);
};

GT_STRUCT(Object_088C12B0_wheel0, 0x118) {
    GT_STRUCT_BEGIN(Object_088C12B0_wheel0, 0x118)
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(float, f58, 0x58);
    GT_MEMBER(float, f68, 0x68);
    GT_MEMBER(float, f74, 0x74);
    GT_MEMBER(u8, fED, 0xed);
};

GT_STRUCT(Object_088C22C8_record, 0x118) {
    GT_STRUCT_BEGIN(Object_088C22C8_record, 0x118)
    GT_MEMBER(float, f5C, 0x5c);
    GT_MEMBER(u8, fE9, 0xe9);
};

GT_STRUCT(Object_088C7948_8E4, 0x18) {
    GT_STRUCT_BEGIN(Object_088C7948_8E4, 0x18)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
    GT_MEMBER(float, z, 0x8);
};

GT_STRUCT(Object_08BAB554_first, 0x50) {
    GT_STRUCT_BEGIN(Object_08BAB554_first, 0x50)
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, f44, 0x44);
    GT_MEMBER(u32, f48, 0x48);
};

GT_STRUCT(Object_08BBB6F8, 0xc) {
    GT_STRUCT_BEGIN(Object_08BBB6F8, 0xc)
    GT_MEMBER(Ptr<Object_08BBB6E8>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BBB6E8>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08BBB908, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBB908, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088D04F0, 0x8) {
    GT_STRUCT_BEGIN(Object_088D04F0, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_088D04FC, 0x8) {
    GT_STRUCT_BEGIN(Object_088D04FC, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088D0514, 0xa0) {
    GT_STRUCT_BEGIN(Object_088D0514, 0xa0)
    GT_MEMBER(u32[16], f0, 0x0);
    GT_MEMBER(u32[16], f40, 0x40);
    GT_MEMBER(Object_088D04FC, f80, 0x80);
    GT_MEMBER(Object_088D04FC, f88, 0x88);
    GT_MEMBER(Object_088D04F0, f98, 0x98);
};

GT_STRUCT(Object_088D08B0, 0x25) {
    GT_STRUCT_BEGIN(Object_088D08B0, 0x25)
    GT_MEMBER(u8, f24, 0x24);
};

GT_STRUCT(Object_088D0918, 0x27) {
    GT_STRUCT_BEGIN(Object_088D0918, 0x27)
    GT_MEMBER(u8, f26, 0x26);
};

GT_STRUCT(Object_088D2D10_1, 0x38) {
    GT_STRUCT_BEGIN(Object_088D2D10_1, 0x38)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_088FE3C0_3, 0xc) {
    GT_STRUCT_BEGIN(Object_088FE3C0_3, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088D4768_1_0, 0x10) {
    GT_STRUCT_BEGIN(Object_088D4768_1_0, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088D4768_1, 0x28) {
    GT_STRUCT_BEGIN(Object_088D4768_1, 0x28)
    GT_MEMBER(Object_088D4768_1_0[2], f0, 0x0);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_088EF554, 0x93) {
    GT_STRUCT_BEGIN(Object_088EF554, 0x93)
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u8, fA, 0xa);
    GT_MEMBER(u8, fB, 0xb);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8, f11, 0x11);
    GT_MEMBER(u8, f16, 0x16);
    GT_MEMBER(u8, f17, 0x17);
    GT_MEMBER(u8, f1C, 0x1c);
    GT_MEMBER(u8, f1D, 0x1d);
    GT_MEMBER(u8, f1E, 0x1e);
    GT_MEMBER(u8, f1F, 0x1f);
    GT_MEMBER(u8, f20, 0x20);
    GT_MEMBER(u8, f21, 0x21);
    GT_MEMBER(u8, f22, 0x22);
    GT_MEMBER(u8, f23, 0x23);
    GT_MEMBER(u8, f64, 0x64);
    GT_MEMBER(u8, f65, 0x65);
    GT_MEMBER(u8, f68, 0x68);
    GT_MEMBER(u8, f69, 0x69);
    GT_MEMBER(u8, f6A, 0x6a);
    GT_MEMBER(u8, f6B, 0x6b);
    GT_MEMBER(u8, f6C, 0x6c);
    GT_MEMBER(u8, f6D, 0x6d);
    GT_MEMBER(u8, f72, 0x72);
    GT_MEMBER(u8, f73, 0x73);
    GT_MEMBER(u8, f78, 0x78);
    GT_MEMBER(u8, f79, 0x79);
    GT_MEMBER(u8, f7A, 0x7a);
    GT_MEMBER(u8, f7B, 0x7b);
    GT_MEMBER(u8, f7E, 0x7e);
    GT_MEMBER(u8, f7F, 0x7f);
    GT_MEMBER(u8, f80, 0x80);
    GT_MEMBER(u8, f81, 0x81);
    GT_MEMBER(u8, f92, 0x92);
};

GT_STRUCT(Object_088EF470, 0x93) {
    GT_STRUCT_BEGIN(Object_088EF470, 0x93)
    GT_MEMBER(u8, f92, 0x92);
};

GT_STRUCT(Object_088EF448, 0x93) {
    GT_STRUCT_BEGIN(Object_088EF448, 0x93)
    GT_MEMBER(u8, f92, 0x92);
};

GT_STRUCT(Object_088E70B0, 0x10) {
    GT_STRUCT_BEGIN(Object_088E70B0, 0x10)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08865F04_2>, f8, 0x8);
    GT_MEMBER(Ptr<Object_088DB5CC_1>, fC, 0xc);
};

GT_STRUCT(Object_088E7E94, 0x2f8) {
    GT_STRUCT_BEGIN(Object_088E7E94, 0x2f8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_088A3710>, fC, 0xc);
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
    GT_MEMBER(s16, f20, 0x20);
    GT_MEMBER(u8, f22, 0x22);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(Object_0888C228_1, f30, 0x30);
    GT_MEMBER(u32, f1FC, 0x1fc);
    GT_MEMBER(Object_088D0514, f200, 0x200);
    GT_MEMBER(s8, f2A0, 0x2a0);
    GT_MEMBER(s8, f2A1, 0x2a1);
    GT_MEMBER(u8, f2A2, 0x2a2);
    GT_MEMBER(u32[3], f2A4, 0x2a4);
    GT_MEMBER(Ptr<Object_088E7E94_2B0>, f2B0, 0x2b0);
    GT_MEMBER(u8, f2B4, 0x2b4);
    GT_MEMBER(u8, f2B5, 0x2b5);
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
    GT_MEMBER(Ptr<Object_088DB990>, f2E4, 0x2e4);
    GT_MEMBER(Object_088E70B0, f2E8, 0x2e8);
};

GT_STRUCT(Object_088F024C_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_088F024C_1, 0x1c)
    GT_MEMBER(Ptr<Object_08865F04_2>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Ptr<Object_08BB8758_result>, f10, 0x10);
    GT_MEMBER(Ptr<Object_088EF814>, f14, 0x14);
    GT_MEMBER(Ptr<Object_088DB5CC_1>, f18, 0x18);
};

GT_STRUCT(Object_08BB8758_result_24, 0x8) {
    GT_STRUCT_BEGIN(Object_08BB8758_result_24, 0x8)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_08BB8758_result, 0x6c) {
    GT_STRUCT_BEGIN(Object_08BB8758_result, 0x6c)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(Object_08BB8758_result_24[8], f24, 0x24);
    GT_MEMBER(u8, f6B, 0x6b);
};

GT_STRUCT(Object_088EF814, 0x2) {
    GT_STRUCT_BEGIN(Object_088EF814, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08B8F680, 0x10) {
    GT_STRUCT_BEGIN(Object_08B8F680, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B8F680_4>, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BC1048_cursor, 0x8) {
    GT_STRUCT_BEGIN(Object_08BC1048_cursor, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B1ED60, 0x4) {
    GT_STRUCT_BEGIN(Object_08B1ED60, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BBBC8C, 0x8) {
    GT_STRUCT_BEGIN(Object_08BBBC8C, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088FA08C_first, 0xc) {
    GT_STRUCT_BEGIN(Object_088FA08C_first, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088FA08C_second, 0xc) {
    GT_STRUCT_BEGIN(Object_088FA08C_second, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08905000_2, 0xc) {
    GT_STRUCT_BEGIN(Object_08905000_2, 0xc)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_08902C00_2, 0xc) {
    GT_STRUCT_BEGIN(Object_08902C00_2, 0xc)
    GT_MEMBER(Object_08905000_2, f0, 0x0);
};

GT_STRUCT(Object_088FB578, 0x8) {
    GT_STRUCT_BEGIN(Object_088FB578, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08961374, 0x4) {
    GT_STRUCT_BEGIN(Object_08961374, 0x4)
    GT_MEMBER(Ptr<Object_08BDFFD0_1>, f0, 0x0);
};

GT_STRUCT(Object_08961310, 0xc) {
    GT_STRUCT_BEGIN(Object_08961310, 0xc)
    GT_MEMBER(Ptr<Object_08961310>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08961310>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0890640C, 0x4) {
    GT_STRUCT_BEGIN(Object_0890640C, 0x4)
    GT_MEMBER(Ptr<Object_0890640C_0>, f0, 0x0);
};

GT_STRUCT(Object_08906378, 0x4) {
    GT_STRUCT_BEGIN(Object_08906378, 0x4)
    GT_MEMBER(Ptr<Object_0890638C_object>, f0, 0x0);
};

GT_STRUCT(Object_089064D8, 0x4) {
    GT_STRUCT_BEGIN(Object_089064D8, 0x4)
    GT_MEMBER(Ptr<Object_089064D8_base>, f0, 0x0);
};

GT_STRUCT(Object_089064D8_4, 0x0) {
    GT_STRUCT_BEGIN(Object_089064D8_4, 0x0)
};

GT_STRUCT(Object_089000BC, 0x4a8) {
    GT_STRUCT_BEGIN(Object_089000BC, 0x4a8)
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
    GT_MEMBER(u32[4], f3EC, 0x3ec);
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
    GT_MEMBER(u32[3], f424, 0x424);
    GT_MEMBER(float, f430, 0x430);
    GT_MEMBER(float, f434, 0x434);
    GT_MEMBER(float, f49C, 0x49c);
    GT_MEMBER(float, f4A0, 0x4a0);
    GT_MEMBER(float, f4A4, 0x4a4);
};

GT_STRUCT(Object_089000CC, 0x4bc) {
    GT_STRUCT_BEGIN(Object_089000CC, 0x4bc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_089000BC, fC, 0xc);
    GT_MEMBER(u8, f4B4, 0x4b4);
    GT_MEMBER(u32, f4B8, 0x4b8);
};

GT_STRUCT(Object_08910FA0, 0x8) {
    GT_STRUCT_BEGIN(Object_08910FA0, 0x8)
    GT_MEMBER(Ptr<Object_08910EE0>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BD2A58, 0xc) {
    GT_STRUCT_BEGIN(Object_08BD2A58, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C40364_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C40364_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C402FC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C402FC_1, 0x4)
    GT_MEMBER(Ptr<Object_08AF7684>, f0, 0x0);
};

GT_STRUCT(Object_08C4022C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C4022C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C4015C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C4015C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BC09EC, 0xc) {
    GT_STRUCT_BEGIN(Object_08BC09EC, 0xc)
    GT_MEMBER(Ptr<Object_08BC08E4>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BC08E4_1>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08BD2BD8, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD2BD8, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BD2C20, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD2C20, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BD2D24, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD2D24, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BD2C38, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD2C38, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0890673C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_0890673C_1, 0x8)
    GT_MEMBER(Ptr<Object_0890673C_object>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BD31AC, 0x28) {
    GT_STRUCT_BEGIN(Object_08BD31AC, 0x28)
    GT_MEMBER(Ptr<Object_08BD31AC_answer>, f4, 0x4);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08BD31C0, 0x18) {
    GT_STRUCT_BEGIN(Object_08BD31C0, 0x18)
    GT_MEMBER(Ptr<Object_08BD31AC_answer>, f4, 0x4);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08BD5B0C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD5B0C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BD5AF4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD5AF4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BD5B3C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD5B3C_1, 0x4)
    GT_MEMBER(Ptr<Object_08BD5B54_1>, f0, 0x0);
};

GT_STRUCT(Object_08BD5BEC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD5BEC_1, 0x4)
    GT_MEMBER(Ptr<Object_08908EF0>, f0, 0x0);
};

GT_STRUCT(Object_08BD5B24_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD5B24_1, 0x4)
    GT_MEMBER(Ptr<Object_08908F00>, f0, 0x0);
};

GT_STRUCT(Object_089099A0, 0x14) {
    GT_STRUCT_BEGIN(Object_089099A0, 0x14)
    GT_MEMBER(Ptr<Object_08909B60>, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(Ptr<u16>, f10, 0x10);
};

GT_STRUCT(Object_0890A78C_fields, 0x10) {
    GT_STRUCT_BEGIN(Object_0890A78C_fields, 0x10)
    GT_MEMBER(Ptr<Object_088737EC_result>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08873ADC_node>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08873ADC_node>, fC, 0xc);
};

GT_STRUCT(Object_0890AD68, 0xc) {
    GT_STRUCT_BEGIN(Object_0890AD68, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0890AD68_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0890AD68_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0890B014, 0x4) {
    GT_STRUCT_BEGIN(Object_0890B014, 0x4)
    GT_MEMBER(Ptr<Object_0890B014_word_address>, f0, 0x0);
};

GT_STRUCT(Object_0890F664_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0890F664_1, 0x4)
    GT_MEMBER(Ptr<Object_08AD1518>, f0, 0x0);
};

GT_STRUCT(Object_089101F0_cursor, 0x8) {
    GT_STRUCT_BEGIN(Object_089101F0_cursor, 0x8)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_089109A0, 0x4c) {
    GT_STRUCT_BEGIN(Object_089109A0, 0x4c)
    GT_MEMBER(Ptr<Vector4>, f40, 0x40);
    GT_MEMBER(s8, f44, 0x44);
    GT_MEMBER(s8, f46, 0x46);
    GT_MEMBER(s8, f47, 0x47);
    GT_MEMBER(u8, f48, 0x48);
    GT_MEMBER(u8, f49, 0x49);
};

GT_STRUCT(Object_08910C7C, 0x4) {
    GT_STRUCT_BEGIN(Object_08910C7C, 0x4)
    GT_MEMBER(Ptr<Object_08910B8C>, f0, 0x0);
};

GT_STRUCT(Object_08AB91D8, 0x24) {
    GT_STRUCT_BEGIN(Object_08AB91D8, 0x24)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u8, fD, 0xd);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08911ED8_2, 0x24) {
    GT_STRUCT_BEGIN(Object_08911ED8_2, 0x24)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08A24D04>, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08914268_key, 0x8) {
    GT_STRUCT_BEGIN(Object_08914268_key, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08915E94_10, 0x10) {
    GT_STRUCT_BEGIN(Object_08915E94_10, 0x10)
    GT_MEMBER(float, x, 0x0);
    GT_MEMBER(float, y, 0x4);
    GT_MEMBER(float, z, 0x8);
};

GT_STRUCT(Object_089264E8, 0x30) {
    GT_STRUCT_BEGIN(Object_089264E8, 0x30)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_08926514, 0x5c) {
    GT_STRUCT_BEGIN(Object_08926514, 0x5c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(Object_089264E8, f2C, 0x2c);
};

GT_STRUCT(Object_08926398, 0x2c) {
    GT_STRUCT_BEGIN(Object_08926398, 0x2c)
    GT_MEMBER(Ptr<Object_08926398_0>, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
};

GT_STRUCT(Object_08926784, 0x14) {
    GT_STRUCT_BEGIN(Object_08926784, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
};

GT_STRUCT(Object_08BDCDC4_result, 0x10) {
    GT_STRUCT_BEGIN(Object_08BDCDC4_result, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08925A90, 0x3c) {
    GT_STRUCT_BEGIN(Object_08925A90, 0x3c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08865F04_1>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08926AB8_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08926AB8_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08928880_1, 0x8c) {
    GT_STRUCT_BEGIN(Object_08928880_1, 0x8c)
    GT_MEMBER(Object_08926AB8_1, f5C, 0x5c);
    GT_MEMBER(u32, f6C, 0x6c);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(u32, f74, 0x74);
    GT_MEMBER(u32, f78, 0x78);
    GT_MEMBER(float, f7C, 0x7c);
    GT_MEMBER(float, f80, 0x80);
    GT_MEMBER(u32, f84, 0x84);
    GT_MEMBER(u32, f88, 0x88);
};

GT_STRUCT(Object_08928E24_t2, 0xc) {
    GT_STRUCT_BEGIN(Object_08928E24_t2, 0xc)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_08928E24_a1, 0xc) {
    GT_STRUCT_BEGIN(Object_08928E24_a1, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_0891FC34_3>, f8, 0x8);
};

GT_STRUCT(Object_08928E24_a3, 0xc) {
    GT_STRUCT_BEGIN(Object_08928E24_a3, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08928E24_a1>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08927148_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08927148_1, 0x10)
    GT_MEMBER(Ptr<Object_089274C8_record>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BDD028_entry, 0x2c) {
    GT_STRUCT_BEGIN(Object_08BDD028_entry, 0x2c)
    GT_MEMBER(Ptr<u32>, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08B215B8_2, 0x6) {
    GT_STRUCT_BEGIN(Object_08B215B8_2, 0x6)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(s16[1], f4, 0x4);
};

GT_STRUCT(Object_08B242AC, 0x134) {
    GT_STRUCT_BEGIN(Object_08B242AC, 0x134)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(Object_08ACD404_1, f44, 0x44);
};

GT_STRUCT(Object_08941978_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08941978_1, 0x18)
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, f7, 0x7);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u8, fA, 0xa);
    GT_MEMBER(u8, fB, 0xb);
    GT_MEMBER(u8, fD, 0xd);
    GT_MEMBER(u16, fE, 0xe);
    GT_MEMBER(s16, f10, 0x10);
    GT_MEMBER(s16, f12, 0x12);
    GT_MEMBER(s16, f14, 0x14);
    GT_MEMBER(s16, f16, 0x16);
};

GT_STRUCT(Object_08957478_first_copy_tables, 0xc) {
    GT_STRUCT_BEGIN(Object_08957478_first_copy_tables, 0xc)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, fA, 0xa);
    GT_MEMBER(u8, fB, 0xb);
};

GT_STRUCT(Object_08941D74_1, 0xc0) {
    GT_STRUCT_BEGIN(Object_08941D74_1, 0xc0)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u8, fA, 0xa);
    GT_MEMBER(u8, fB, 0xb);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u8, fF, 0xf);
    GT_MEMBER(u8[8], f10, 0x10);
    GT_MEMBER(u8[8], f18, 0x18);
    GT_MEMBER(u8[8], f20, 0x20);
    GT_MEMBER(u8[8], f28, 0x28);
    GT_MEMBER(u8[8], f30, 0x30);
    GT_MEMBER(u8[8], f38, 0x38);
    GT_MEMBER(u8[8], f40, 0x40);
    GT_MEMBER(u8[8], f48, 0x48);
    GT_MEMBER(u8[6], f50, 0x50);
    GT_MEMBER(u8[6], f56, 0x56);
    GT_MEMBER(u8[4], f5C, 0x5c);
    GT_MEMBER(u8[4], f60, 0x60);
    GT_MEMBER(u8[32], f64, 0x64);
    GT_MEMBER(u8[8], f94, 0x94);
    GT_MEMBER(u8[1], f9C, 0x9c);
};

GT_STRUCT(Object_08948D04_1, 0xa4) {
    GT_STRUCT_BEGIN(Object_08948D04_1, 0xa4)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u16, f8, 0x8);
    GT_MEMBER(u16, fA, 0xa);
    GT_MEMBER(u16, fC, 0xc);
    GT_MEMBER(u16[25], fE, 0xe);
    GT_MEMBER(float[24], f40, 0x40);
    GT_MEMBER(float[1], fA0, 0xa0);
};

GT_STRUCT(Object_089511BC_2, 0x58) {
    GT_STRUCT_BEGIN(Object_089511BC_2, 0x58)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u16[10], f4, 0x4);
    GT_MEMBER(u16[10], f18, 0x18);
    GT_MEMBER(float[10], f2C, 0x2c);
    GT_MEMBER(float[1], f54, 0x54);
};

GT_STRUCT(Object_08940BF8_entry, 0x24) {
    GT_STRUCT_BEGIN(Object_08940BF8_entry, 0x24)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u8, f20, 0x20);
    GT_MEMBER(u8, f21, 0x21);
};

GT_STRUCT(Object_0895FA54, 0x298) {
    GT_STRUCT_BEGIN(Object_0895FA54, 0x298)
    GT_MEMBER(Object_0894161C, f0, 0x0);
    GT_MEMBER(float[8], fC, 0xc);
    GT_MEMBER(float[8], f2C, 0x2c);
    GT_MEMBER(float, f4C, 0x4c);
    GT_MEMBER(float[2], f50, 0x50);
    GT_MEMBER(float[2], f58, 0x58);
    GT_MEMBER(float[2], f60, 0x60);
    GT_MEMBER(float, f68, 0x68);
    GT_MEMBER(float, f6C, 0x6c);
    GT_MEMBER(float, f70, 0x70);
    GT_MEMBER(float[24], f74, 0x74);
    GT_MEMBER(float[24], fD4, 0xd4);
    GT_MEMBER(float, f134, 0x134);
    GT_MEMBER(float, f138, 0x138);
    GT_MEMBER(float[2], f13C, 0x13c);
    GT_MEMBER(float, f144, 0x144);
    GT_MEMBER(float[24], f148, 0x148);
    GT_MEMBER(float[24], f1A8, 0x1a8);
    GT_MEMBER(float[24], f208, 0x208);
    GT_MEMBER(u8[24], f268, 0x268);
    GT_MEMBER(u8[24], f280, 0x280);
};

GT_STRUCT(Object_089571E0, 0x14) {
    GT_STRUCT_BEGIN(Object_089571E0, 0x14)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
};

GT_STRUCT(Object_089426C4_5, 0x2b0) {
    GT_STRUCT_BEGIN(Object_089426C4_5, 0x2b0)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(Object_0895FA54, f4, 0x4);
    GT_MEMBER(Object_089571E0, f29C, 0x29c);
};

GT_STRUCT(Object_08946B38, 0xc) {
    GT_STRUCT_BEGIN(Object_08946B38, 0xc)
    GT_MEMBER(s16, f0, 0x0);
    GT_MEMBER(Ptr<float>, f4, 0x4);
    GT_MEMBER(Ptr<float>, f8, 0x8);
};

GT_STRUCT(Object_08949AC4, 0x10) {
    GT_STRUCT_BEGIN(Object_08949AC4, 0x10)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, fC, 0xc);
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(u8, fF, 0xf);
};

GT_STRUCT(WheelContact, 0x38) {
    GT_STRUCT_BEGIN(WheelContact, 0x38)
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u16, f28, 0x28);
    GT_MEMBER(u16, f2A, 0x2a);
    GT_MEMBER(u8, f2F, 0x2f);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_089551E0_v, 0xc) {
    GT_STRUCT_BEGIN(Object_089551E0_v, 0xc)
    GT_MEMBER(u32[1], f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0894CFD8_result, 0x44) {
    GT_STRUCT_BEGIN(Object_0894CFD8_result, 0x44)
    GT_MEMBER(u32[2], f0, 0x0);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(Object_089551E0_v, f14, 0x14);
    GT_MEMBER(Object_08940BF8_entry, f20, 0x20);
};

GT_STRUCT(Object_08BDFFB0, 0x2100) {
    GT_STRUCT_BEGIN(Object_08BDFFB0, 0x2100)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, f67C, 0x67c);
    GT_MEMBER(Object_08945630, f14AC, 0x14ac);
    GT_MEMBER(WheelContact[4], f1E70, 0x1e70);
    GT_MEMBER(Object_0894CFD8_result, f1F50, 0x1f50);
    GT_MEMBER(Object_08949AC4, f2000, 0x2000);
};

GT_STRUCT(Object_0895E63C, 0x6c) {
    GT_STRUCT_BEGIN(Object_0895E63C, 0x6c)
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
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(float, f40, 0x40);
    GT_MEMBER(float, f44, 0x44);
    GT_MEMBER(float, f48, 0x48);
    GT_MEMBER(float, f4C, 0x4c);
    GT_MEMBER(float, f50, 0x50);
    GT_MEMBER(float, f54, 0x54);
    GT_MEMBER(float, f58, 0x58);
    GT_MEMBER(float, f5C, 0x5c);
    GT_MEMBER(float, f60, 0x60);
    GT_MEMBER(float, f64, 0x64);
    GT_MEMBER(u8, f68, 0x68);
    GT_MEMBER(u8, f69, 0x69);
};

GT_STRUCT(Object_08961468, 0x48) {
    GT_STRUCT_BEGIN(Object_08961468, 0x48)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_0886D0CC_second_block>, f8, 0x8);
    GT_MEMBER(Ptr<Object_0886D0CC_second_block>, f10, 0x10);
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(Ptr<Object_0886D0CC_second_block>, f44, 0x44);
};

GT_STRUCT(Object_089624F4, 0x0) {
    GT_STRUCT_BEGIN(Object_089624F4, 0x0)
};

GT_STRUCT(Object_08BE3B38, 0x8) {
    GT_STRUCT_BEGIN(Object_08BE3B38, 0x8)
    GT_MEMBER(Ptr<Object_08BE3B38_node>, f4, 0x4);
};

GT_STRUCT(Object_08BE3BD0_head, 0x4) {
    GT_STRUCT_BEGIN(Object_08BE3BD0_head, 0x4)
    GT_MEMBER(Ptr<Object_08BE3BD0_1>, f0, 0x0);
};

GT_STRUCT(Object_08BE3BD0, 0xc) {
    GT_STRUCT_BEGIN(Object_08BE3BD0, 0xc)
    GT_MEMBER(Object_08BE3BD0_head, f4, 0x4);
    GT_MEMBER(Object_08BE3BD0_head, f8, 0x8);
};

GT_STRUCT(Object_08BE3F0C, 0x124) {
    GT_STRUCT_BEGIN(Object_08BE3F0C, 0x124)
    GT_MEMBER(Ptr<Object_08BE3F0C_head>, f4, 0x4);
    GT_MEMBER(Ptr<Object_08BE3F0C_head>, f8, 0x8);
    GT_MEMBER(Object_08ACD7F4_1, fC, 0xc);
};

GT_STRUCT(Object_089F7BD4_1, 0x10) {
    GT_STRUCT_BEGIN(Object_089F7BD4_1, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089B8804, 0x1c) {
    GT_STRUCT_BEGIN(Object_089B8804, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08808D54>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08808D54>, fC, 0xc);
    GT_MEMBER(Ptr<Object_08808D54>, f10, 0x10);
    GT_MEMBER(Ptr<Object_089B8804>, f14, 0x14);
    GT_MEMBER(Ptr<Object_089B8804>, f18, 0x18);
};

GT_STRUCT(Object_08BF5ADC, 0x8) {
    GT_STRUCT_BEGIN(Object_08BF5ADC, 0x8)
    GT_MEMBER(Ptr<Object_08BF5ADC>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BF5ADC>, f4, 0x4);
};

GT_STRUCT(Object_08BF7980, 0x18) {
    GT_STRUCT_BEGIN(Object_08BF7980, 0x18)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08BF7980_1>, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08969500_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08969500_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08998838_source_8, 0xc) {
    GT_STRUCT_BEGIN(Object_08998838_source_8, 0xc)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_08998838_source, 0x18) {
    GT_STRUCT_BEGIN(Object_08998838_source, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08998838_source_8[1], f8, 0x8);
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_08984824_second_sub, 0x14) {
    GT_STRUCT_BEGIN(Object_08984824_second_sub, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08984824_third_sub, 0x14) {
    GT_STRUCT_BEGIN(Object_08984824_third_sub, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_089ACCA0_1, 0xc) {
    GT_STRUCT_BEGIN(Object_089ACCA0_1, 0xc)
    GT_MEMBER(Ptr<Object_08984824_answer>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08984824_answer>, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_0897D5D0, 0xf0) {
    GT_STRUCT_BEGIN(Object_0897D5D0, 0xf0)
    GT_MEMBER(Ptr<Object_0897D5D0_0>, f0, 0x0);
    GT_MEMBER(Object_08808608, f4, 0x4);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(Object_08808608, f30, 0x30);
    GT_MEMBER(float, f40, 0x40);
    GT_MEMBER(float, f44, 0x44);
    GT_MEMBER(float, f48, 0x48);
    GT_MEMBER(Object_08984824_second_sub, f50, 0x50);
    GT_MEMBER(float, f70, 0x70);
    GT_MEMBER(Object_08984824_third_sub, f80, 0x80);
    GT_MEMBER(u32, f98, 0x98);
    GT_MEMBER(float, fA0, 0xa0);
    GT_MEMBER(float, fA4, 0xa4);
    GT_MEMBER(u8, fA8, 0xa8);
    GT_MEMBER(u8, fA9, 0xa9);
    GT_MEMBER(u32, fAC, 0xac);
    GT_MEMBER(u32, fB0, 0xb0);
    GT_MEMBER(float, fB4, 0xb4);
    GT_MEMBER(float, fB8, 0xb8);
    GT_MEMBER(float, fBC, 0xbc);
    GT_MEMBER(float, fC0, 0xc0);
    GT_MEMBER(u8, fC4, 0xc4);
    GT_MEMBER(u32, fC8, 0xc8);
    GT_MEMBER(Object_089ACCA0_1, fCC, 0xcc);
    GT_MEMBER(u32, fD8, 0xd8);
    GT_MEMBER(u32, fDC, 0xdc);
    GT_MEMBER(u32, fE0, 0xe0);
    GT_MEMBER(Object_089ACCA0_1, fE4, 0xe4);
};

GT_STRUCT(Object_0898D5A0_vec_b, 0x8) {
    GT_STRUCT_BEGIN(Object_0898D5A0_vec_b, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0898D5A0_vec_a, 0x8) {
    GT_STRUCT_BEGIN(Object_0898D5A0_vec_a, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A6A23C_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08A6A23C_1, 0xc)
    GT_MEMBER(Ptr<Object_0881B068>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A0A12C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08A0A12C_1, 0x8)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0898449C_1, 0xec) {
    GT_STRUCT_BEGIN(Object_0898449C_1, 0xec)
    GT_MEMBER(u8[4], f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(Object_08808608, f30, 0x30);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(float, f44, 0x44);
    GT_MEMBER(float, f48, 0x48);
    GT_MEMBER(float, f4C, 0x4c);
    GT_MEMBER(float, f50, 0x50);
    GT_MEMBER(u32, f54, 0x54);
    GT_MEMBER(u32, f58, 0x58);
    GT_MEMBER(u32, f5C, 0x5c);
    GT_MEMBER(u32, f60, 0x60);
    GT_MEMBER(u32, f64, 0x64);
    GT_MEMBER(float, f68, 0x68);
    GT_MEMBER(float, f6C, 0x6c);
    GT_MEMBER(u32[6], f70, 0x70);
    GT_MEMBER(u32, f88, 0x88);
    GT_MEMBER(u32, f8C, 0x8c);
    GT_MEMBER(u32, f90, 0x90);
    GT_MEMBER(u32, f94, 0x94);
    GT_MEMBER(u32, f98, 0x98);
    GT_MEMBER(float, f9C, 0x9c);
    GT_MEMBER(float, fA0, 0xa0);
    GT_MEMBER(float, fA4, 0xa4);
    GT_MEMBER(u32, fA8, 0xa8);
    GT_MEMBER(u32, fAC, 0xac);
    GT_MEMBER(u32, fB0, 0xb0);
    GT_MEMBER(u32, fB4, 0xb4);
    GT_MEMBER(u32, fB8, 0xb8);
    GT_MEMBER(u32, fC0, 0xc0);
    GT_MEMBER(u32, fC4, 0xc4);
    GT_MEMBER(u32, fC8, 0xc8);
    GT_MEMBER(Object_08A0A12C_1, fCC, 0xcc);
    GT_MEMBER(u8, fD4, 0xd4);
    GT_MEMBER(u32, fE0, 0xe0);
    GT_MEMBER(Object_08A0A12C_1, fE4, 0xe4);
};

GT_STRUCT(Object_08A13784_1, 0x38) {
    GT_STRUCT_BEGIN(Object_08A13784_1, 0x38)
    GT_MEMBER(u8[4], f0, 0x0);
    GT_MEMBER(Object_08808608, f4, 0x4);
    GT_MEMBER(u8, f34, 0x34);
};

GT_STRUCT(Object_089EDA30_1_0, 0x10) {
    GT_STRUCT_BEGIN(Object_089EDA30_1_0, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089EDA30_1, 0x260) {
    GT_STRUCT_BEGIN(Object_089EDA30_1, 0x260)
    GT_MEMBER(Object_089EDA30_1_0[28], f0, 0x0);
    GT_MEMBER(u8[128], f1C4, 0x1c4);
    GT_MEMBER(u32, f244, 0x244);
    GT_MEMBER(u32, f248, 0x248);
    GT_MEMBER(u32, f24C, 0x24c);
    GT_MEMBER(u32, f250, 0x250);
    GT_MEMBER(u32, f254, 0x254);
    GT_MEMBER(u32, f258, 0x258);
    GT_MEMBER(u8, f25C, 0x25c);
};

GT_STRUCT(Object_08B29034, 0xc) {
    GT_STRUCT_BEGIN(Object_08B29034, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_08C0A8A0, 0xc) {
    GT_STRUCT_BEGIN(Object_08C0A8A0, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08C0A860_1>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089749A4_result, 0x8) {
    GT_STRUCT_BEGIN(Object_089749A4_result, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08974718_result, 0x8) {
    GT_STRUCT_BEGIN(Object_08974718_result, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08BE5A78_1, 0x30) {
    GT_STRUCT_BEGIN(Object_08BE5A78_1, 0x30)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(Object_089749A4_result, f20, 0x20);
    GT_MEMBER(Object_08974718_result, f28, 0x28);
};

GT_STRUCT(Object_08974C20_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08974C20_3, 0x4)
    GT_MEMBER(Ptr<Object_089761DC_object>, f0, 0x0);
};

GT_STRUCT(Object_089FD5AC, 0x18) {
    GT_STRUCT_BEGIN(Object_089FD5AC, 0x18)
    GT_MEMBER(Ptr<Object_08BEDE24_1>, f0, 0x0);
    GT_MEMBER(Ptr<Object_089FD5AC>, f4, 0x4);
    GT_MEMBER(Object_08808608, f8, 0x8);
};

GT_STRUCT(Object_08BEDDC4, 0x8) {
    GT_STRUCT_BEGIN(Object_08BEDDC4, 0x8)
    GT_MEMBER(Ptr<Object_08BEDDC4_next>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BEDDC4>, f4, 0x4);
};

GT_STRUCT(Object_08BEDD64, 0x8) {
    GT_STRUCT_BEGIN(Object_08BEDD64, 0x8)
    GT_MEMBER(Ptr<Object_08BEDD64_next>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BEDD64>, f4, 0x4);
};

GT_STRUCT(Object_08BEDF34, 0x4) {
    GT_STRUCT_BEGIN(Object_08BEDF34, 0x4)
    GT_MEMBER(Ptr<Object_08BEDE24_1>, f0, 0x0);
};

GT_STRUCT(Object_08B487AC, 0x8) {
    GT_STRUCT_BEGIN(Object_08B487AC, 0x8)
    GT_MEMBER(Ptr<Object_08B489D0>, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_089C3CF0, 0x14) {
    GT_STRUCT_BEGIN(Object_089C3CF0, 0x14)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
};

GT_STRUCT(Object_0897F1D8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0897F1D8_1, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_08B60804, 0x4) {
    GT_STRUCT_BEGIN(Object_08B60804, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BE5CA4_member, 0x14) {
    GT_STRUCT_BEGIN(Object_08BE5CA4_member, 0x14)
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08991140_vector_v2, 0xc) {
    GT_STRUCT_BEGIN(Object_08991140_vector_v2, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08991140_vector, 0xc) {
    GT_STRUCT_BEGIN(Object_08991140_vector, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A17B10, 0x14) {
    GT_STRUCT_BEGIN(Object_08A17B10, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_089E67FC_cursor, 0xc) {
    GT_STRUCT_BEGIN(Object_089E67FC_cursor, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089E8408_current, 0xc) {
    GT_STRUCT_BEGIN(Object_089E8408_current, 0xc)
    GT_MEMBER(u32[2], f0, 0x0);
    GT_MEMBER(u32[1], f8, 0x8);
};

GT_STRUCT(Object_089A0774, 0x28) {
    GT_STRUCT_BEGIN(Object_089A0774, 0x28)
    GT_MEMBER(Ptr<Object_089A0774_0>, f0, 0x0);
    GT_MEMBER(u32[2], f4, 0x4);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
};

GT_STRUCT(Object_089B1124_v3Block, 0x10) {
    GT_STRUCT_BEGIN(Object_089B1124_v3Block, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_089B1124_a2Block, 0x10) {
    GT_STRUCT_BEGIN(Object_089B1124_a2Block, 0x10)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_08BF8B64, 0x18) {
    GT_STRUCT_BEGIN(Object_08BF8B64, 0x18)
    GT_MEMBER(Ptr<Object_08BF8B64>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BF8B64>, f4, 0x4);
    GT_MEMBER(Object_08808608, f8, 0x8);
};

GT_STRUCT(Object_08B4AC54_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08B4AC54_1, 0x10)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_089A90B4_1, 0x10) {
    GT_STRUCT_BEGIN(Object_089A90B4_1, 0x10)
    GT_MEMBER(Object_08B4AC54_1[1], f0, 0x0);
};

GT_STRUCT(Object_089ACCA0_3, 0xc) {
    GT_STRUCT_BEGIN(Object_089ACCA0_3, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B4EB70, 0x24) {
    GT_STRUCT_BEGIN(Object_08B4EB70, 0x24)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
};

GT_STRUCT(Object_08B2080C, 0xc) {
    GT_STRUCT_BEGIN(Object_08B2080C, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A19BA0, 0x34) {
    GT_STRUCT_BEGIN(Object_08A19BA0, 0x34)
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08A19688, 0x34) {
    GT_STRUCT_BEGIN(Object_08A19688, 0x34)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(u8, f15, 0x15);
    GT_MEMBER(u8, f16, 0x16);
    GT_MEMBER(u8, f17, 0x17);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(Object_08808608, f24, 0x24);
};

GT_STRUCT(Object_08C01C34, 0x18) {
    GT_STRUCT_BEGIN(Object_08C01C34, 0x18)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08C01C34_1>, f8, 0x8);
    GT_MEMBER(Ptr<Object_089C946C_node>, fC, 0xc);
    GT_MEMBER(Ptr<Object_089C946C_node>, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08B8634C, 0x4) {
    GT_STRUCT_BEGIN(Object_08B8634C, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_08C00EB8_result, 0x18) {
    GT_STRUCT_BEGIN(Object_08C00EB8_result, 0x18)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08C00EB8_result>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08C00EB8_result>, fC, 0xc);
    GT_MEMBER(Ptr<Object_08838DA8_1>, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C00EB8, 0x1c) {
    GT_STRUCT_BEGIN(Object_08C00EB8, 0x1c)
    GT_MEMBER(Object_08C00EB8_result, f4, 0x4);
};

GT_STRUCT(Object_08BE7BDC_result, 0x60) {
    GT_STRUCT_BEGIN(Object_08BE7BDC_result, 0x60)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32[2], f4, 0x4);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(float, f40, 0x40);
    GT_MEMBER(float, f44, 0x44);
    GT_MEMBER(float, f48, 0x48);
    GT_MEMBER(float, f4C, 0x4c);
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_08BF1070, 0x8) {
    GT_STRUCT_BEGIN(Object_08BF1070, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_089F3108_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_089F3108_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089F9B34, 0x40) {
    GT_STRUCT_BEGIN(Object_089F9B34, 0x40)
    GT_MEMBER(Ptr<Object_08BE6028>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BE6028>, f4, 0x4);
    GT_MEMBER(Ptr<Object_08BE6028>, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B0B06C, 0x9) {
    GT_STRUCT_BEGIN(Object_08B0B06C, 0x9)
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08A3D710, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A3D710, 0x1c)
    GT_MEMBER(Ptr<Object_08B0B630_table>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B0B1F8>, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_089F9B34_result, 0x20) {
    GT_STRUCT_BEGIN(Object_089F9B34_result, 0x20)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_089F9B54, 0x4) {
    GT_STRUCT_BEGIN(Object_089F9B54, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089FA424_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089FA424_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089FA8A0, 0x8) {
    GT_STRUCT_BEGIN(Object_089FA8A0, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BF913C, 0x10) {
    GT_STRUCT_BEGIN(Object_08BF913C, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_089FD8B0_node>, fC, 0xc);
};

GT_STRUCT(Object_08A03ED8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A03ED8_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BE6244, 0xc) {
    GT_STRUCT_BEGIN(Object_08BE6244, 0xc)
    GT_MEMBER(Ptr<Object_08BE7730>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BE7730_1>, f4, 0x4);
    GT_MEMBER(Ptr<Object_08C10EE8_2>, f8, 0x8);
};

GT_STRUCT(Object_08C12584, 0x8) {
    GT_STRUCT_BEGIN(Object_08C12584, 0x8)
    GT_MEMBER(Ptr<Object_08C12584_1>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C13880, 0xc) {
    GT_STRUCT_BEGIN(Object_08C13880, 0xc)
    GT_MEMBER(Ptr<Object_08BEF140>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08A09824_end>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A0AF00, 0x14) {
    GT_STRUCT_BEGIN(Object_08A0AF00, 0x14)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08B2EDD4, 0x14) {
    GT_STRUCT_BEGIN(Object_08B2EDD4, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(Ptr<u8>, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08ACCB50, 0x564) {
    GT_STRUCT_BEGIN(Object_08ACCB50, 0x564)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08B2EDD4, f4, 0x4);
    GT_MEMBER(Object_08B2EDD4, f18, 0x18);
    GT_MEMBER(Object_08B2EDD4, f2C, 0x2c);
    GT_MEMBER(Object_08AC0290_1, f40, 0x40);
    GT_MEMBER(u32, f300, 0x300);
    GT_MEMBER(u8, f304, 0x304);
    GT_MEMBER(u8, f305, 0x305);
    GT_MEMBER(u8, f306, 0x306);
    GT_MEMBER(u32, f308, 0x308);
    GT_MEMBER(u32, f30C, 0x30c);
    GT_MEMBER(u32, f310, 0x310);
    GT_MEMBER(u32, f314, 0x314);
    GT_MEMBER(u32, f318, 0x318);
    GT_MEMBER(u32, f31C, 0x31c);
    GT_MEMBER(u32, f320, 0x320);
    GT_MEMBER(u32, f324, 0x324);
    GT_MEMBER(u32, f328, 0x328);
    GT_MEMBER(u32, f32C, 0x32c);
    GT_MEMBER(u32, f330, 0x330);
    GT_MEMBER(Object_08ACD404_1, f360, 0x360);
    GT_MEMBER(Object_08ACD404_1, f474, 0x474);
};

GT_STRUCT(Object_08ABFF0C, 0x14) {
    GT_STRUCT_BEGIN(Object_08ABFF0C, 0x14)
    GT_MEMBER(Ptr<Object_08ABFE9C>, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08A1A8C0, 0x180) {
    GT_STRUCT_BEGIN(Object_08A1A8C0, 0x180)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08ABFF0C, f30, 0x30);
    GT_MEMBER(Object_08ABFF0C, f44, 0x44);
    GT_MEMBER(u32, f64, 0x64);
    GT_MEMBER(Object_08ACD7F4_1, f68, 0x68);
};

GT_STRUCT(Object_08C16984, 0xc) {
    GT_STRUCT_BEGIN(Object_08C16984, 0xc)
    GT_MEMBER(Ptr<Object_08C15F9C>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08C15F9C>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A15800_1, 0x2c) {
    GT_STRUCT_BEGIN(Object_08A15800_1, 0x2c)
    GT_MEMBER(Ptr<Object_08808D54>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(float[4], f8, 0x8);
    GT_MEMBER(float[4], f18, 0x18);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08AAE4E4_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08AAE4E4_1, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08808608>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A8D308_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8D308_2, 0x4)
    GT_MEMBER(Ptr<Object_08AAE5F0>, f0, 0x0);
};

GT_STRUCT(Object_08A8D574_source, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8D574_source, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08ACA880_4, 0x4) {
    GT_STRUCT_BEGIN(Object_08ACA880_4, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AB8644, 0x4) {
    GT_STRUCT_BEGIN(Object_08AB8644, 0x4)
    GT_MEMBER(Ptr<Object_08AD1528>, f0, 0x0);
};

GT_STRUCT(Object_08AB87C0, 0x4) {
    GT_STRUCT_BEGIN(Object_08AB87C0, 0x4)
    GT_MEMBER(Ptr<Object_08A22090_result>, f0, 0x0);
};

GT_STRUCT(Object_08C1ABE0, 0xc) {
    GT_STRUCT_BEGIN(Object_08C1ABE0, 0xc)
    GT_MEMBER(Ptr<Object_08808608>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B1B60C, 0x3) {
    GT_STRUCT_BEGIN(Object_08B1B60C, 0x3)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
};

GT_STRUCT(Object_08B1B40C, 0x8) {
    GT_STRUCT_BEGIN(Object_08B1B40C, 0x8)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(Object_08B1B60C, f4, 0x4);
};

GT_STRUCT(Object_08B1ED7C, 0x9c8) {
    GT_STRUCT_BEGIN(Object_08B1ED7C, 0x9c8)
    GT_MEMBER(u32[624], f0, 0x0);
    GT_MEMBER(u32, f9C0, 0x9c0);
    GT_MEMBER(u32, f9C4, 0x9c4);
};

GT_STRUCT(Object_08B1EDE8, 0x9c4) {
    GT_STRUCT_BEGIN(Object_08B1EDE8, 0x9c4)
    GT_MEMBER(u32[624], f0, 0x0);
    GT_MEMBER(u32, f9C0, 0x9c0);
};

GT_STRUCT(Object_08C1B4A0, 0x228) {
    GT_STRUCT_BEGIN(Object_08C1B4A0, 0x228)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08ACD7F4_1, f110, 0x110);
};

GT_STRUCT(Object_08C1B56C, 0x10) {
    GT_STRUCT_BEGIN(Object_08C1B56C, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C1B60C, 0x14) {
    GT_STRUCT_BEGIN(Object_08C1B60C, 0x14)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u8, f10, 0x10);
};

GT_STRUCT(Object_08B34890, 0x28) {
    GT_STRUCT_BEGIN(Object_08B34890, 0x28)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08B21410, 0x5) {
    GT_STRUCT_BEGIN(Object_08B21410, 0x5)
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_08C1B84C_result, 0x14) {
    GT_STRUCT_BEGIN(Object_08C1B84C_result, 0x14)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08C1B84C_result>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08C1B84C_result>, fC, 0xc);
    GT_MEMBER(Ptr<Object_08838DA8_1>, f10, 0x10);
};

GT_STRUCT(Object_08C1B84C, 0x18) {
    GT_STRUCT_BEGIN(Object_08C1B84C, 0x18)
    GT_MEMBER(Object_08C1B84C_result, f4, 0x4);
};

GT_STRUCT(Object_08A4DF6C, 0x4) {
    GT_STRUCT_BEGIN(Object_08A4DF6C, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_08C1CC2C, 0x24) {
    GT_STRUCT_BEGIN(Object_08C1CC2C, 0x24)
    GT_MEMBER(Object_08B5F174, f4, 0x4);
};

GT_STRUCT(Object_08C1CF0C, 0x24) {
    GT_STRUCT_BEGIN(Object_08C1CF0C, 0x24)
    GT_MEMBER(Object_08B5F174, f4, 0x4);
};

GT_STRUCT(Object_08C2F130, 0xc) {
    GT_STRUCT_BEGIN(Object_08C2F130, 0xc)
    GT_MEMBER(Ptr<Object_08808608>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C2B54C, 0xc) {
    GT_STRUCT_BEGIN(Object_08C2B54C, 0xc)
    GT_MEMBER(Ptr<Object_08808608>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08808608>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C2F130_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C2F130_1, 0x8)
    GT_MEMBER(Ptr<u32>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C2B54C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08C2B54C_1, 0x8)
    GT_MEMBER(Ptr<Object_08808608>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C22ED8, 0xc) {
    GT_STRUCT_BEGIN(Object_08C22ED8, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08C1FC00_1>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AA6404_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA6404_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AA6394_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA6394_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AA63CC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08AA63CC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AA6310_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA6310_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AA62D4_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA62D4_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08AA6298_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08AA6298_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C22DDC, 0xc) {
    GT_STRUCT_BEGIN(Object_08C22DDC, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A62DC8_parameters, 0x8) {
    GT_STRUCT_BEGIN(Object_08A62DC8_parameters, 0x8)
    GT_MEMBER(Ptr<Object_08A84910_1>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B8D750, 0x4) {
    GT_STRUCT_BEGIN(Object_08B8D750, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C24AEC, 0xc) {
    GT_STRUCT_BEGIN(Object_08C24AEC, 0xc)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08A70D40_begin>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C24A70, 0x8) {
    GT_STRUCT_BEGIN(Object_08C24A70, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<u8>, f4, 0x4);
};

GT_STRUCT(Object_08B89054_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08B89054_1, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_08C28648_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08C28648_1, 0x20)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08C28648_1>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08C28648_1>, fC, 0xc);
    GT_MEMBER(Object_08808608, f10, 0x10);
};

GT_STRUCT(Object_08C28648, 0x24) {
    GT_STRUCT_BEGIN(Object_08C28648, 0x24)
    GT_MEMBER(Ptr<Object_08A80F84>, f0, 0x0);
    GT_MEMBER(Object_08C28648_1, f4, 0x4);
};

GT_STRUCT(Object_08A8220C, 0x28) {
    GT_STRUCT_BEGIN(Object_08A8220C, 0x28)
    GT_MEMBER(s8[20], f0, 0x0);
    GT_MEMBER(Object_08B8A03C, f14, 0x14);
};

GT_STRUCT(Object_08C2AB98, 0x4) {
    GT_STRUCT_BEGIN(Object_08C2AB98, 0x4)
    GT_MEMBER(Ptr<Object_08C2AB98_0>, f0, 0x0);
};

GT_STRUCT(Object_08C2B7F0, 0xc) {
    GT_STRUCT_BEGIN(Object_08C2B7F0, 0xc)
    GT_MEMBER(Ptr<Object_08808608>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08C2B7F0_finish>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C2B010_best, 0x14) {
    GT_STRUCT_BEGIN(Object_08C2B010_best, 0x14)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08C2B010_best>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08C2B010_best>, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C2B010, 0x18) {
    GT_STRUCT_BEGIN(Object_08C2B010, 0x18)
    GT_MEMBER(Object_08C2B010_best, f4, 0x4);
};

GT_STRUCT(Object_08C2ABE4, 0xc) {
    GT_STRUCT_BEGIN(Object_08C2ABE4, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08C2C09C_1>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C2C1FC, 0xc) {
    GT_STRUCT_BEGIN(Object_08C2C1FC, 0xc)
    GT_MEMBER(Ptr<Object_08C2B76C_2>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08C2B76C_2>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C2DB60_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C2DB60_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A9ACC8_element, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9ACC8_element, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C301B0, 0x18) {
    GT_STRUCT_BEGIN(Object_08C301B0, 0x18)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08C301B0_1>, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C2F9A4, 0xc) {
    GT_STRUCT_BEGIN(Object_08C2F9A4, 0xc)
    GT_MEMBER(Ptr<Object_08A9CEFC_end>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08C2F9A4>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C30F28, 0xc) {
    GT_STRUCT_BEGIN(Object_08C30F28, 0xc)
    GT_MEMBER(Ptr<Object_08AA6178_1>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08808608>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C345A8, 0x24) {
    GT_STRUCT_BEGIN(Object_08C345A8, 0x24)
    GT_MEMBER(Object_08B5F174, f4, 0x4);
};

GT_STRUCT(Object_08C2AE10, 0x18) {
    GT_STRUCT_BEGIN(Object_08C2AE10, 0x18)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08C2AE10_1>, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C356C8, 0xc) {
    GT_STRUCT_BEGIN(Object_08C356C8, 0xc)
    GT_MEMBER(Ptr<Object_08C35198>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08C35198_1>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C379F8_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C379F8_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B1E97C, 0x10) {
    GT_STRUCT_BEGIN(Object_08B1E97C, 0x10)
    GT_MEMBER(Ptr<Object_08B1E9F0_object>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u8, fD, 0xd);
};

GT_STRUCT(Object_08B1EB50, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1EB50, 0xc)
    GT_MEMBER(Ptr<Object_08B376F4>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08B1EB50_old_table>, f8, 0x8);
};

GT_STRUCT(Object_08B1EA48, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1EA48, 0xc)
    GT_MEMBER(Ptr<Object_08B3772C>, f0, 0x0);
    GT_MEMBER(s32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08B1EA48_entries>, f8, 0x8);
};

GT_STRUCT(Object_08C37A54, 0xc) {
    GT_STRUCT_BEGIN(Object_08C37A54, 0xc)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AD1A3C_1, 0xad8) {
    GT_STRUCT_BEGIN(Object_08AD1A3C_1, 0xad8)
    GT_MEMBER(Object_0888233C_1, f0, 0x0);
};

GT_STRUCT(Object_08B1DDEC, 0x18) {
    GT_STRUCT_BEGIN(Object_08B1DDEC, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C3C65C, 0x34) {
    GT_STRUCT_BEGIN(Object_08C3C65C, 0x34)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u8, f30, 0x30);
};

GT_STRUCT(Object_08AD5AC4_result, 0x10) {
    GT_STRUCT_BEGIN(Object_08AD5AC4_result, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08AD5B4C_holder>, f4, 0x4);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_08AD5834, 0x110) {
    GT_STRUCT_BEGIN(Object_08AD5834, 0x110)
    GT_MEMBER(Object_08AD5AC4_result[2], f0, 0x0);
    GT_MEMBER(Ptr<Object_08AD5CE8_records>, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(Object_0886B5A4, f48, 0x48);
    GT_MEMBER(u8[32], f64, 0x64);
    GT_MEMBER(u32[32], f84, 0x84);
    GT_MEMBER(float, f104, 0x104);
    GT_MEMBER(float, f108, 0x108);
    GT_MEMBER(u8, f10C, 0x10c);
};

GT_STRUCT(Object_08AD5990, 0x108) {
    GT_STRUCT_BEGIN(Object_08AD5990, 0x108)
    GT_MEMBER(float[1], f104, 0x104);
};

GT_STRUCT(Object_08C3D0C8, 0xc) {
    GT_STRUCT_BEGIN(Object_08C3D0C8, 0xc)
    GT_MEMBER(Ptr<Object_08AC9CC8_begin>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08C3D0A4_1>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AD5098_from, 0x44) {
    GT_STRUCT_BEGIN(Object_08AD5098_from, 0x44)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
};

GT_STRUCT(Object_08B1BC98, 0x118) {
    GT_STRUCT_BEGIN(Object_08B1BC98, 0x118)
    GT_MEMBER(Object_08ACD7F4_1, f0, 0x0);
};

GT_STRUCT(Object_08AFA5C0_0_v2, 0xd4) {
    GT_STRUCT_BEGIN(Object_08AFA5C0_0_v2, 0xd4)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08AFA5C0, 0xd4) {
    GT_STRUCT_BEGIN(Object_08AFA5C0, 0xd4)
    GT_MEMBER(Object_08AFA5C0_0_v2[1], f0, 0x0);
};

GT_STRUCT(Object_08AF5164, 0x428) {
    GT_STRUCT_BEGIN(Object_08AF5164, 0x428)
    GT_MEMBER(Object_08AFA5C0, f1A8, 0x1a8);
    GT_MEMBER(Object_08AFA5C0, f27C, 0x27c);
    GT_MEMBER(u8, f426, 0x426);
    GT_MEMBER(u8, f427, 0x427);
};

GT_STRUCT(Object_08B2AE10_storage_end, 0xc) {
    GT_STRUCT_BEGIN(Object_08B2AE10_storage_end, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B2A934_address>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B2A908, 0x10) {
    GT_STRUCT_BEGIN(Object_08B2A908, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08B2AE10_storage_end, f4, 0x4);
};

GT_STRUCT(Object_08B2ABE4_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08B2ABE4_1, 0xc)
    GT_MEMBER(Ptr<u32>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AD230C_region, 0x38) {
    GT_STRUCT_BEGIN(Object_08AD230C_region, 0x38)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
};

GT_STRUCT(Object_08AD230C, 0x7c) {
    GT_STRUCT_BEGIN(Object_08AD230C, 0x7c)
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(u16, f6, 0x6);
    GT_MEMBER(u16, f8, 0x8);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Object_08AD230C_region, f20, 0x20);
    GT_MEMBER(u8, f58, 0x58);
    GT_MEMBER(u8, f59, 0x59);
    GT_MEMBER(u8, f5A, 0x5a);
    GT_MEMBER(u8, f5B, 0x5b);
    GT_MEMBER(u8, f5C, 0x5c);
    GT_MEMBER(float, f60, 0x60);
    GT_MEMBER(float, f64, 0x64);
    GT_MEMBER(u32, f68, 0x68);
    GT_MEMBER(u32, f6C, 0x6c);
    GT_MEMBER(float, f70, 0x70);
    GT_MEMBER(float, f74, 0x74);
    GT_MEMBER(Ptr<Object_08AD230C_1>, f78, 0x78);
};

GT_STRUCT(Object_08C3DB68, 0x88) {
    GT_STRUCT_BEGIN(Object_08C3DB68, 0x88)
    GT_MEMBER(s16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(s16, f4, 0x4);
    GT_MEMBER(u16, f8, 0x8);
    GT_MEMBER(Object_08AD230C, fC, 0xc);
};

GT_STRUCT(Object_08AD8960_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08AD8960_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08AD8C18, 0x10) {
    GT_STRUCT_BEGIN(Object_08AD8C18, 0x10)
    GT_MEMBER(Ptr<Object_08AD8C18>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08AD8C18>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C3F598, 0x8) {
    GT_STRUCT_BEGIN(Object_08C3F598, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B52578_params, 0x10) {
    GT_STRUCT_BEGIN(Object_08B52578_params, 0x10)
    GT_MEMBER(u32[2], f0, 0x0);
    GT_MEMBER(u8, fA, 0xa);
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_08B52578_row_8, 0x8) {
    GT_STRUCT_BEGIN(Object_08B52578_row_8, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, f7, 0x7);
};

GT_STRUCT(Object_08B52578_row, 0x10) {
    GT_STRUCT_BEGIN(Object_08B52578_row, 0x10)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08B52578_row_8[1], f8, 0x8);
};

GT_STRUCT(Object_08B5596C_2, 0x2c) {
    GT_STRUCT_BEGIN(Object_08B5596C_2, 0x2c)
    GT_MEMBER(u32[1], f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u16, fA, 0xa);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(u8, f19, 0x19);
    GT_MEMBER(u8, f1C, 0x1c);
    GT_MEMBER(u8, f1D, 0x1d);
    GT_MEMBER(u8, f20, 0x20);
    GT_MEMBER(u8, f22, 0x22);
    GT_MEMBER(u8, f24, 0x24);
    GT_MEMBER(u8, f25, 0x25);
    GT_MEMBER(u8, f26, 0x26);
    GT_MEMBER(u8, f28, 0x28);
    GT_MEMBER(u8, f29, 0x29);
    GT_MEMBER(u8, f2A, 0x2a);
};

GT_STRUCT(Object_08AF6D2C_1, 0x98) {
    GT_STRUCT_BEGIN(Object_08AF6D2C_1, 0x98)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Object_08B5596C_2, f18, 0x18);
    GT_MEMBER(u32, f88, 0x88);
    GT_MEMBER(s16, f8E, 0x8e);
};

GT_STRUCT(Object_08B5284C, 0xb8) {
    GT_STRUCT_BEGIN(Object_08B5284C, 0xb8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08B52870_1>, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Ptr<Object_08B52870_1>, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(Object_08AF6D2C_1, f20, 0x20);
};

GT_STRUCT(Object_08B52A64, 0x20) {
    GT_STRUCT_BEGIN(Object_08B52A64, 0x20)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08B54720, 0x25) {
    GT_STRUCT_BEGIN(Object_08B54720, 0x25)
    GT_MEMBER(u8, f24, 0x24);
};

GT_STRUCT(Object_08B52C8C, 0x45) {
    GT_STRUCT_BEGIN(Object_08B52C8C, 0x45)
    GT_MEMBER(Object_08B54720, f20, 0x20);
};

GT_STRUCT(Object_08BAE2B0, 0xc) {
    GT_STRUCT_BEGIN(Object_08BAE2B0, 0xc)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_08AFD524, 0xf0) {
    GT_STRUCT_BEGIN(Object_08AFD524, 0xf0)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(Object_08BAE2B0, f20, 0x20);
    GT_MEMBER(Object_08BAE2B0, f38, 0x38);
    GT_MEMBER(Object_08BAE2B0, f44, 0x44);
    GT_MEMBER(Object_08BAE2B0, f50, 0x50);
    GT_MEMBER(u32, f80, 0x80);
    GT_MEMBER(u32, f84, 0x84);
    GT_MEMBER(u32, f88, 0x88);
    GT_MEMBER(u32, f8C, 0x8c);
    GT_MEMBER(u32, f90, 0x90);
    GT_MEMBER(u32, f94, 0x94);
    GT_MEMBER(float[3], f98, 0x98);
    GT_MEMBER(float[3], fA4, 0xa4);
    GT_MEMBER(Vector4, fB0, 0xb0);
    GT_MEMBER(float, fC0, 0xc0);
    GT_MEMBER(float, fC4, 0xc4);
    GT_MEMBER(float, fC8, 0xc8);
    GT_MEMBER(u32, fD0, 0xd0);
    GT_MEMBER(float, fD4, 0xd4);
    GT_MEMBER(Ptr<Object_088A82F8_2>, fD8, 0xd8);
    GT_MEMBER(u32, fDC, 0xdc);
    GT_MEMBER(s16, fE0, 0xe0);
    GT_MEMBER(u16, fE2, 0xe2);
    GT_MEMBER(s16, fE4, 0xe4);
    GT_MEMBER(s16, fE6, 0xe6);
    GT_MEMBER(s16, fE8, 0xe8);
    GT_MEMBER(u16, fEA, 0xea);
    GT_MEMBER(s16, fEC, 0xec);
    GT_MEMBER(u16, fEE, 0xee);
};

GT_STRUCT(Object_08C45E6C, 0xc) {
    GT_STRUCT_BEGIN(Object_08C45E6C, 0xc)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C45E58, 0xc) {
    GT_STRUCT_BEGIN(Object_08C45E58, 0xc)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AFD67C_vector, 0xc) {
    GT_STRUCT_BEGIN(Object_08AFD67C_vector, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08AFDCD8_entries, 0x2) {
    GT_STRUCT_BEGIN(Object_08AFDCD8_entries, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08AFFCF4_result, 0x200) {
    GT_STRUCT_BEGIN(Object_08AFFCF4_result, 0x200)
    GT_MEMBER(u32, f1FC, 0x1fc);
};

GT_STRUCT(Object_08AFFCF4_block, 0x200) {
    GT_STRUCT_BEGIN(Object_08AFFCF4_block, 0x200)
    GT_MEMBER(Object_08AFFCF4_result[1], f0, 0x0);
};

GT_STRUCT(Object_08C47034_result, 0x54) {
    GT_STRUCT_BEGIN(Object_08C47034_result, 0x54)
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float[7], f34, 0x34);
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_08B014BC_1, 0x54) {
    GT_STRUCT_BEGIN(Object_08B014BC_1, 0x54)
    GT_MEMBER(Object_08C47034_result[1], f0, 0x0);
};

GT_STRUCT(Object_08C471AC, 0x8) {
    GT_STRUCT_BEGIN(Object_08C471AC, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C4B43C, 0xc) {
    GT_STRUCT_BEGIN(Object_08C4B43C, 0xc)
    GT_MEMBER(Ptr<Object_08C498C4>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08C498C4_1>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B084F0_entry_C, 0x8) {
    GT_STRUCT_BEGIN(Object_08B084F0_entry_C, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B084F0_entry, 0x14) {
    GT_STRUCT_BEGIN(Object_08B084F0_entry, 0x14)
    GT_MEMBER(Object_08B084F0_entry_C[1], fC, 0xc);
};

GT_STRUCT(Object_08B4173C_table, 0x488) {
    GT_STRUCT_BEGIN(Object_08B4173C_table, 0x488)
    GT_MEMBER(u32[128], f0, 0x0);
    GT_MEMBER(u32[128], f200, 0x200);
    GT_MEMBER(u8[128], f400, 0x400);
    GT_MEMBER(u32, f480, 0x480);
    GT_MEMBER(u32, f484, 0x484);
};

GT_STRUCT(Object_08B3F4D0_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08B3F4D0_slot, 0x4)
    GT_MEMBER(Ptr<Object_08B3F4D0_node>, f0, 0x0);
};

GT_STRUCT(Object_08B3EBFC_result, 0x10) {
    GT_STRUCT_BEGIN(Object_08B3EBFC_result, 0x10)
    GT_MEMBER(u32[2], f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B3EBFC_flags, 0x4) {
    GT_STRUCT_BEGIN(Object_08B3EBFC_flags, 0x4)
    GT_MEMBER(u8[2], f0, 0x0);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
};

GT_STRUCT(Object_08B3EBF4, 0x30) {
    GT_STRUCT_BEGIN(Object_08B3EBF4, 0x30)
    GT_MEMBER(Object_08B3F4D0_slot[1], f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Object_08B3EBFC_result, f10, 0x10);
    GT_MEMBER(Object_08B3EBFC_flags, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_08B40514_destination_address, 0x10) {
    GT_STRUCT_BEGIN(Object_08B40514_destination_address, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08B3F7CC, 0x16) {
    GT_STRUCT_BEGIN(Object_08B3F7CC, 0x16)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_08B08450, 0xcd8) {
    GT_STRUCT_BEGIN(Object_08B08450, 0xcd8)
    GT_MEMBER(Ptr<Object_088EAB7C_vtable>, f0, 0x0);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(Object_08B084F0_entry, f20, 0x20);
    GT_MEMBER(u8, fAC, 0xac);
    GT_MEMBER(u8, fAD, 0xad);
    GT_MEMBER(Ptr<Object_08B46270>, fB0, 0xb0);
    GT_MEMBER(u16, fB4, 0xb4);
    GT_MEMBER(u8[5], fB6, 0xb6);
    GT_MEMBER(u32, fBC, 0xbc);
    GT_MEMBER(u32, fC0, 0xc0);
    GT_MEMBER(u32, fC4, 0xc4);
    GT_MEMBER(u32, fC8, 0xc8);
    GT_MEMBER(Object_08B2C2E0, fCC, 0xcc);
    GT_MEMBER(Object_08ACD7F4_1, f12C, 0x12c);
    GT_MEMBER(Object_08B4173C_table, f454, 0x454);
    GT_MEMBER(Object_08B3EBF4, f8DC, 0x8dc);
    GT_MEMBER(u32[8], f910, 0x910);
    GT_MEMBER(Ptr<Object_08B3E8B4>, f930, 0x930);
    GT_MEMBER(u16, f934, 0x934);
    GT_MEMBER(u8, f936, 0x936);
    GT_MEMBER(u16, f938, 0x938);
    GT_MEMBER(u32, f93C, 0x93c);
    GT_MEMBER(u32, f940, 0x940);
    GT_MEMBER(u32, f944, 0x944);
    GT_MEMBER(s16[32], f948, 0x948);
    GT_MEMBER(u32, f988, 0x988);
    GT_MEMBER(u32, f98C, 0x98c);
    GT_MEMBER(u8, f990, 0x990);
    GT_MEMBER(u8, f998, 0x998);
    GT_MEMBER(Object_08B40514_destination_address, f9B8, 0x9b8);
    GT_MEMBER(Object_08B3F7CC, fBB8, 0xbb8);
    GT_MEMBER(u32, fCD4, 0xcd4);
};

GT_STRUCT(Object_08B088AC, 0x4) {
    GT_STRUCT_BEGIN(Object_08B088AC, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B2F44C_9D0, 0x98) {
    GT_STRUCT_BEGIN(Object_08B2F44C_9D0, 0x98)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u32, f88, 0x88);
    GT_MEMBER(u32, f90, 0x90);
    GT_MEMBER(u32, f94, 0x94);
};

GT_STRUCT(Object_08B30660_slot, 0x8) {
    GT_STRUCT_BEGIN(Object_08B30660_slot, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B2F1B4, 0x4) {
    GT_STRUCT_BEGIN(Object_08B2F1B4, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B2F44C_base, 0x9640) {
    GT_STRUCT_BEGIN(Object_08B2F44C_base, 0x9640)
    GT_MEMBER(u32, f9638, 0x9638);
    GT_MEMBER(u32, f963C, 0x963c);
};

GT_STRUCT(Object_08B2F44C, 0x19640) {
    GT_STRUCT_BEGIN(Object_08B2F44C, 0x19640)
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, f7, 0x7);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u8, f1C, 0x1c);
    GT_MEMBER(Object_08838DA8_1, fA0, 0xa0);
    GT_MEMBER(u8, fB0, 0xb0);
    GT_MEMBER(u32, f8F8, 0x8f8);
    GT_MEMBER(Object_08B2F44C_9D0[15], f9D0, 0x9d0);
    GT_MEMBER(Object_08B30660_slot[16], f95B8, 0x95b8);
    GT_MEMBER(u32, f9638, 0x9638);
    GT_MEMBER(u32, f963C, 0x963c);
    GT_MEMBER(u32, f9640, 0x9640);
    GT_MEMBER(u32, f9644, 0x9644);
    GT_MEMBER(u8, f9648, 0x9648);
    GT_MEMBER(Object_08B2F1B4, f964C, 0x964c);
    GT_MEMBER(Object_08B2F44C_base, f10000, 0x10000);
};

GT_STRUCT(Object_08B2F1EC, 0x9650) {
    GT_STRUCT_BEGIN(Object_08B2F1EC, 0x9650)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, f7, 0x7);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u8, f1C, 0x1c);
    GT_MEMBER(u32, fA0, 0xa0);
    GT_MEMBER(u32, fA4, 0xa4);
    GT_MEMBER(u32, fA8, 0xa8);
    GT_MEMBER(u32, fAC, 0xac);
    GT_MEMBER(u8, fB0, 0xb0);
    GT_MEMBER(u32, f8F8, 0x8f8);
    GT_MEMBER(Object_08ACD7F4_1, f8FC, 0x8fc);
    GT_MEMBER(u32, f12A8, 0x12a8);
    GT_MEMBER(u32, f12B0, 0x12b0);
    GT_MEMBER(u32, f12B4, 0x12b4);
    GT_MEMBER(u8, f12B8, 0x12b8);
    GT_MEMBER(u8, f95B8, 0x95b8);
    GT_MEMBER(Object_08B2F1B4, f964C, 0x964c);
};

GT_STRUCT(Object_08B15FC0_address_reverse, 0x4) {
    GT_STRUCT_BEGIN(Object_08B15FC0_address_reverse, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B15FC0_entry, 0x10) {
    GT_STRUCT_BEGIN(Object_08B15FC0_entry, 0x10)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(Object_08B15FC0_address_reverse, f4, 0x4);
    GT_MEMBER(Object_08B15FC0_address_reverse, f8, 0x8);
    GT_MEMBER(Object_08B15FC0_address_reverse, fC, 0xc);
};

GT_STRUCT(Object_08B137E0_current, 0x8) {
    GT_STRUCT_BEGIN(Object_08B137E0_current, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B125F0_result, 0x8) {
    GT_STRUCT_BEGIN(Object_08B125F0_result, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B0CE24>, f4, 0x4);
};

GT_STRUCT(Object_08B17E84, 0x8) {
    GT_STRUCT_BEGIN(Object_08B17E84, 0x8)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, f7, 0x7);
};

GT_STRUCT(Object_08B1F928, 0xc) {
    GT_STRUCT_BEGIN(Object_08B1F928, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_0886B5A4>, f4, 0x4);
    GT_MEMBER(Ptr<Object_0886B5A4>, f8, 0x8);
};

GT_STRUCT(Object_08B784B0_result, 0x5c) {
    GT_STRUCT_BEGIN(Object_08B784B0_result, 0x5c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u16, fC, 0xc);
    GT_MEMBER(u16, fE, 0xe);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f44, 0x44);
    GT_MEMBER(u32, f48, 0x48);
};

GT_STRUCT(Object_08B783B8_result, 0x68) {
    GT_STRUCT_BEGIN(Object_08B783B8_result, 0x68)
    GT_MEMBER(Ptr<Object_08B783B8_result>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08B784B0_result>, f8, 0x8);
    GT_MEMBER(Object_08B784B0_result, fC, 0xc);
};

GT_STRUCT(Object_08C5086C, 0xc) {
    GT_STRUCT_BEGIN(Object_08C5086C, 0xc)
    GT_MEMBER(Ptr<Object_08C50744>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08C50744_1>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B37C24_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B37C24_1, 0x8)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B38E74_vector, 0xc) {
    GT_STRUCT_BEGIN(Object_08B38E74_vector, 0xc)
    GT_MEMBER(Ptr<Object_08C4F48C_1>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B3E7FC_1, 0x50) {
    GT_STRUCT_BEGIN(Object_08B3E7FC_1, 0x50)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u16, f10, 0x10);
    GT_MEMBER(Object_08B3F7CC, f12, 0x12);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, f44, 0x44);
    GT_MEMBER(u32, f48, 0x48);
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_08C53CDC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C53CDC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B5C450, 0x4) {
    GT_STRUCT_BEGIN(Object_08B5C450, 0x4)
    GT_MEMBER(Ptr<Object_08B5CC1C>, f0, 0x0);
};

GT_STRUCT(Object_08B61528, 0x8) {
    GT_STRUCT_BEGIN(Object_08B61528, 0x8)
    GT_MEMBER(Ptr<Object_08B6197C_1>, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_08B61664, 0x4) {
    GT_STRUCT_BEGIN(Object_08B61664, 0x4)
    GT_MEMBER(Ptr<Object_08B7831C>, f0, 0x0);
};

GT_STRUCT(Object_08B6166C, 0x4) {
    GT_STRUCT_BEGIN(Object_08B6166C, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B61674, 0x8) {
    GT_STRUCT_BEGIN(Object_08B61674, 0x8)
    GT_MEMBER(Ptr<Object_08B6197C_1>, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_08B7B3C0_1, 0x1) {
    GT_STRUCT_BEGIN(Object_08B7B3C0_1, 0x1)
    GT_MEMBER(u8[1], f0, 0x0);
};

GT_STRUCT(Object_08B789A4_base_release_ungetc, 0x400) {
    GT_STRUCT_BEGIN(Object_08B789A4_base_release_ungetc, 0x400)
    GT_MEMBER(u8[2], f0, 0x0);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(Object_08B7B3C0_1, f3FD, 0x3fd);
};

GT_STRUCT(Object_08B733F0, 0xc) {
    GT_STRUCT_BEGIN(Object_08B733F0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08B7450C_output, 0x4) {
    GT_STRUCT_BEGIN(Object_08B7450C_output, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08B7721C_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08B7721C_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B64C80, 0x4) {
    GT_STRUCT_BEGIN(Object_08B64C80, 0x4)
    GT_MEMBER(Ptr<Object_08B64C80_descriptor>, f0, 0x0);
};

GT_STRUCT(Object_08B6543C_member, 0x8) {
    GT_STRUCT_BEGIN(Object_08B6543C_member, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08B6534C, 0x88) {
    GT_STRUCT_BEGIN(Object_08B6534C, 0x88)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Ptr<Object_08B6534C_node>, f18, 0x18);
    GT_MEMBER(Object_08B6543C_member, f24, 0x24);
    GT_MEMBER(u32, f64, 0x64);
    GT_MEMBER(Ptr<Object_08B6543C_member>, f68, 0x68);
    GT_MEMBER(Object_08B5C450, f6C, 0x6c);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(u8, f74, 0x74);
    GT_MEMBER(u8, f75, 0x75);
    GT_MEMBER(Ptr<Object_08C54C20_child>, f78, 0x78);
    GT_MEMBER(u32, f7C, 0x7c);
    GT_MEMBER(u32, f80, 0x80);
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(Object_08B93CD8, 0x4) {
    GT_STRUCT_BEGIN(Object_08B93CD8, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BBB450_slot, 0xc) {
    GT_STRUCT_BEGIN(Object_08BBB450_slot, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BBAA74_row, 0x60) {
    GT_STRUCT_BEGIN(Object_08BBAA74_row, 0x60)
    GT_MEMBER(s16, f2C, 0x2c);
};

GT_STRUCT(Object_08BBD1B8, 0xc) {
    GT_STRUCT_BEGIN(Object_08BBD1B8, 0xc)
    GT_MEMBER(Ptr<Object_08BBD5F8>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BBD5F8>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08BCF61C_head, 0x4) {
    GT_STRUCT_BEGIN(Object_08BCF61C_head, 0x4)
    GT_MEMBER(Ptr<Object_08BCF61C_node>, f0, 0x0);
};

GT_STRUCT(Object_08BC3E48_to, 0x10) {
    GT_STRUCT_BEGIN(Object_08BC3E48_to, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BC728C_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08BC728C_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BCF958, 0x4) {
    GT_STRUCT_BEGIN(Object_08BCF958, 0x4)
    GT_MEMBER(Ptr<Object_08BCF828>, f0, 0x0);
};

GT_STRUCT(Object_08BD319C, 0x8) {
    GT_STRUCT_BEGIN(Object_08BD319C, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BE5988, 0x60) {
    GT_STRUCT_BEGIN(Object_08BE5988, 0x60)
    GT_MEMBER(Ptr<Object_08BE5988_0>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float[5], fC, 0xc);
    GT_MEMBER(Object_089F9B34, f20, 0x20);
};

GT_STRUCT(Object_08C11318_target_assign_part, 0x60) {
    GT_STRUCT_BEGIN(Object_08C11318_target_assign_part, 0x60)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BE6BD4_2, 0x28) {
    GT_STRUCT_BEGIN(Object_08BE6BD4_2, 0x28)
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

GT_STRUCT(Object_08BEF140, 0x4) {
    GT_STRUCT_BEGIN(Object_08BEF140, 0x4)
    GT_MEMBER(float, f0, 0x0);
};

GT_STRUCT(Object_08C4F48C, 0xc) {
    GT_STRUCT_BEGIN(Object_08C4F48C, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<u8>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C53F94, 0x84) {
    GT_STRUCT_BEGIN(Object_08C53F94, 0x84)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(Object_08B5C450, f1C, 0x1c);
    GT_MEMBER(Object_08B61528, f24, 0x24);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32[6], f30, 0x30);
    GT_MEMBER(u32[6], f48, 0x48);
    GT_MEMBER(u32[6], f60, 0x60);
    GT_MEMBER(u32, f78, 0x78);
    GT_MEMBER(u32, f7C, 0x7c);
    GT_MEMBER(u8, f80, 0x80);
    GT_MEMBER(u8, f81, 0x81);
    GT_MEMBER(u8, f82, 0x82);
};

GT_STRUCT(Object_08C7863C, 0xa4) {
    GT_STRUCT_BEGIN(Object_08C7863C, 0xa4)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08B5C450, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(Object_08B61528, f24, 0x24);
    GT_MEMBER(u32, f7C, 0x7c);
    GT_MEMBER(u32, f84, 0x84);
    GT_MEMBER(u32, f88, 0x88);
    GT_MEMBER(u8, f8C, 0x8c);
    GT_MEMBER(u32, f90, 0x90);
    GT_MEMBER(u32, fA0, 0xa0);
};

GT_STRUCT(Object_08C78724, 0x88) {
    GT_STRUCT_BEGIN(Object_08C78724, 0x88)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(u8, f74, 0x74);
    GT_MEMBER(u8, f75, 0x75);
    GT_MEMBER(u32, f78, 0x78);
    GT_MEMBER(u32, f7C, 0x7c);
    GT_MEMBER(u32, f80, 0x80);
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(Object_08C553B0_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08C553B0_1, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

}  // namespace gt::game
