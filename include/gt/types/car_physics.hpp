// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/declared.hpp"

namespace gt::game {

GT_STRUCT(Car, 0x18) {
    GT_STRUCT_BEGIN(Car, 0x18)
    GT_MEMBER(Ptr<World>, world, 0x0);
    GT_MEMBER(Ptr<CarState>, body, 0x4);
    GT_MEMBER(Ptr<CarState>, state, 0x8);
    GT_MEMBER(Ptr<CarRecord>, record, 0xc);
    GT_MEMBER(Ptr<WheelContact>, contacts, 0x10);
    GT_MEMBER(Ptr<Object_0894CFD8_result>, f14, 0x14);
};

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
    GT_MEMBER(u16[1], fD4, 0xd4);
    GT_MEMBER(u16, fD6, 0xd6);
    GT_MEMBER(u8[1], fD8, 0xd8);
    GT_MEMBER(u8, fD9, 0xd9);
    GT_MEMBER(u8, fDB, 0xdb);
    GT_MEMBER(float, fDC, 0xdc);
    GT_MEMBER(float, fE0, 0xe0);
    GT_MEMBER(float[2], fE4, 0xe4);
    GT_MEMBER(float[2], fEC, 0xec);
    GT_MEMBER(float[1], fF4, 0xf4);
    GT_MEMBER(float, fF8, 0xf8);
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
    GT_MEMBER(u16[1], f36, 0x36);
    GT_MEMBER(u16[6], f38, 0x38);
    GT_MEMBER(u16[2], f44, 0x44);
    GT_MEMBER(u16[8], f48, 0x48);
    GT_MEMBER(float[1], f58, 0x58);
    GT_MEMBER(float[1], f5C, 0x5c);
    GT_MEMBER(float[8], f60, 0x60);
    GT_MEMBER(float[2], f80, 0x80);
    GT_MEMBER(float[8], f88, 0x88);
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
    GT_MEMBER(float[1], f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float[1], f10, 0x10);
    GT_MEMBER(float[1], f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float[1], f3C, 0x3c);
    GT_MEMBER(float, f40, 0x40);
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
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float[24], f8, 0x8);
    GT_MEMBER(float, f68, 0x68);
    GT_MEMBER(Object_0894161C, f6C, 0x6c);
    GT_MEMBER(float, f164, 0x164);
    GT_MEMBER(float, f16C, 0x16c);
    GT_MEMBER(Object_0894161C, f224, 0x224);
    GT_MEMBER(u8, f250, 0x250);
    GT_MEMBER(u8, f251, 0x251);
    GT_MEMBER(float, f25C, 0x25c);
    GT_MEMBER(float, f260, 0x260);
    GT_MEMBER(float, f264, 0x264);
};

GT_STRUCT(Object_0894F1C8, 0x30) {
    GT_STRUCT_BEGIN(Object_0894F1C8, 0x30)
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
};

GT_STRUCT(CarRecord, 0x14a0) {
    GT_STRUCT_BEGIN(CarRecord, 0x14a0)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float[2], f10, 0x10);
    GT_MEMBER(float, wheel_base, 0x18);
    GT_MEMBER(float, track, 0x1c);
    GT_MEMBER(float[1], f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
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
    GT_MEMBER(float[1], f138, 0x138);
    GT_MEMBER(float, f13C, 0x13c);
    GT_MEMBER(float, f140, 0x140);
    GT_MEMBER(float, f144, 0x144);
    GT_MEMBER(float, f148, 0x148);
    GT_MEMBER(float, f14C, 0x14c);
    GT_MEMBER(float, f150, 0x150);
    GT_MEMBER(float, f154, 0x154);
    GT_MEMBER(float, f158, 0x158);
    GT_MEMBER(float, f15C, 0x15c);
    GT_MEMBER(float[1], f160, 0x160);
    GT_MEMBER(float, f164, 0x164);
    GT_MEMBER(float[1], f168, 0x168);
    GT_MEMBER(float, f16C, 0x16c);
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
    GT_MEMBER(u8, f13E2, 0x13e2);
    GT_MEMBER(u8, f13E3, 0x13e3);
    GT_MEMBER(float, f13E4, 0x13e4);
    GT_MEMBER(float[1], f13E8, 0x13e8);
    GT_MEMBER(float, f13EC, 0x13ec);
    GT_MEMBER(float[1], f13F0, 0x13f0);
    GT_MEMBER(float, f13F4, 0x13f4);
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
    GT_MEMBER(Object_0894F1C8, f1430, 0x1430);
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

GT_STRUCT(Wheel, 0x118) {
    GT_STRUCT_BEGIN(Wheel, 0x118)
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
    GT_MEMBER(u8, f51, 0x51);
    GT_MEMBER(u8, f52, 0x52);
    GT_MEMBER(u8, f53, 0x53);
    GT_MEMBER(float, load, 0x54);
    GT_MEMBER(float, f58, 0x58);
    GT_MEMBER(float, f5C, 0x5c);
    GT_MEMBER(float, f64, 0x64);
    GT_MEMBER(float, f68, 0x68);
    GT_MEMBER(float, f6C, 0x6c);
    GT_MEMBER(float, f70, 0x70);
    GT_MEMBER(float, f74, 0x74);
    GT_MEMBER(u32, f78, 0x78);
    GT_MEMBER(float, f7C, 0x7c);
    GT_MEMBER(float, f80, 0x80);
    GT_MEMBER(float, f84, 0x84);
    GT_MEMBER(float, f88, 0x88);
    GT_MEMBER(float, f8C, 0x8c);
    GT_MEMBER(float, f90, 0x90);
    GT_MEMBER(float, f94, 0x94);
    GT_MEMBER(float, f98, 0x98);
    GT_MEMBER(float, f9C, 0x9c);
    GT_MEMBER(float, fA0, 0xa0);
    GT_MEMBER(float, fA4, 0xa4);
    GT_MEMBER(float, fA8, 0xa8);
    GT_MEMBER(float, fAC, 0xac);
    GT_MEMBER(float, fB0, 0xb0);
    GT_MEMBER(float, fB4, 0xb4);
    GT_MEMBER(u8, fB8, 0xb8);
    GT_MEMBER(u8, fB9, 0xb9);
    GT_MEMBER(float, fBC, 0xbc);
    GT_MEMBER(float, fC0, 0xc0);
    GT_MEMBER(float, fC4, 0xc4);
    GT_MEMBER(float, fC8, 0xc8);
    GT_MEMBER(float, fCC, 0xcc);
    GT_MEMBER(float, fD0, 0xd0);
    GT_MEMBER(float, fD4, 0xd4);
    GT_MEMBER(float, fD8, 0xd8);
    GT_MEMBER(float, fDC, 0xdc);
    GT_MEMBER(float, fE0, 0xe0);
    GT_MEMBER(float, fE4, 0xe4);
    GT_MEMBER(u8, fE8, 0xe8);
    GT_MEMBER(u8, fE9, 0xe9);
    GT_MEMBER(u8, fEA, 0xea);
    GT_MEMBER(u8, fEB, 0xeb);
    GT_MEMBER(u8, fEC, 0xec);
    GT_MEMBER(u8, fED, 0xed);
    GT_MEMBER(float, fF0, 0xf0);
    GT_MEMBER(float, fF4, 0xf4);
    GT_MEMBER(float, fF8, 0xf8);
    GT_MEMBER(u32, fFC, 0xfc);
    GT_MEMBER(float, f100, 0x100);
    GT_MEMBER(float, f104, 0x104);
    GT_MEMBER(float, f108, 0x108);
    GT_MEMBER(u8, f10C, 0x10c);
};

GT_STRUCT(Object_089582F8, 0x18) {
    GT_STRUCT_BEGIN(Object_089582F8, 0x18)
    GT_MEMBER(u32[5], f0, 0x0);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_0893EEC4_record, 0x14) {
    GT_STRUCT_BEGIN(Object_0893EEC4_record, 0x14)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(float[1], fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
};

GT_STRUCT(Object_089551B0_result_C8, 0xc) {
    GT_STRUCT_BEGIN(Object_089551B0_result_C8, 0xc)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_089551B0_result, 0x110) {
    GT_STRUCT_BEGIN(Object_089551B0_result, 0x110)
    GT_MEMBER(u32[7], f0, 0x0);
    GT_MEMBER(u32[6], f1C, 0x1c);
    GT_MEMBER(u32[3], f34, 0x34);
    GT_MEMBER(u32[2], f40, 0x40);
    GT_MEMBER(float[4], f48, 0x48);
    GT_MEMBER(float[4], f58, 0x58);
    GT_MEMBER(u32[4], f68, 0x68);
    GT_MEMBER(u32[4], f78, 0x78);
    GT_MEMBER(float, f88, 0x88);
    GT_MEMBER(float[4], f98, 0x98);
    GT_MEMBER(u32[4], fA8, 0xa8);
    GT_MEMBER(u32[4], fB8, 0xb8);
    GT_MEMBER(Object_089551B0_result_C8[4], fC8, 0xc8);
    GT_MEMBER(float[4], fF8, 0xf8);
    GT_MEMBER(u32, f108, 0x108);
    GT_MEMBER(float, f10C, 0x10c);
};

GT_STRUCT(CarState, 0x990) {
    GT_STRUCT_BEGIN(CarState, 0x990)
    GT_MEMBER(u8[1], f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(s8, f3, 0x3);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, f7, 0x7);
    GT_MEMBER(u8, fB, 0xb);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u8, fD, 0xd);
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(u8, fF, 0xf);
    GT_MEMBER(float[3], position, 0x10);
    GT_MEMBER(Vector3, f1C, 0x1c);
    GT_MEMBER(float[1], f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float[3], f34, 0x34);
    GT_MEMBER(float, f40, 0x40);
    GT_MEMBER(float, f44, 0x44);
    GT_MEMBER(float, f48, 0x48);
    GT_MEMBER(Vector3, f4C, 0x4c);
    GT_MEMBER(float[3], f58, 0x58);
    GT_MEMBER(float[3], f64, 0x64);
    GT_MEMBER(Wheel[4], wheels, 0x70);
    GT_MEMBER(Object_089582F8, f4D0, 0x4d0);
    GT_MEMBER(float, f4F0, 0x4f0);
    GT_MEMBER(float, f4F4, 0x4f4);
    GT_MEMBER(float, f4F8, 0x4f8);
    GT_MEMBER(float, f4FC, 0x4fc);
    GT_MEMBER(u16, f500, 0x500);
    GT_MEMBER(u16, f502, 0x502);
    GT_MEMBER(u16, f504, 0x504);
    GT_MEMBER(u16, f506, 0x506);
    GT_MEMBER(u16, f508, 0x508);
    GT_MEMBER(u8, f50A, 0x50a);
    GT_MEMBER(u8, f50B, 0x50b);
    GT_MEMBER(u8, f50C, 0x50c);
    GT_MEMBER(u8, f50D, 0x50d);
    GT_MEMBER(u8, f50E, 0x50e);
    GT_MEMBER(u8, f50F, 0x50f);
    GT_MEMBER(s8, f510, 0x510);
    GT_MEMBER(s8, f511, 0x511);
    GT_MEMBER(u8, f512, 0x512);
    GT_MEMBER(float, f518, 0x518);
    GT_MEMBER(float, f51C, 0x51c);
    GT_MEMBER(float, f520, 0x520);
    GT_MEMBER(float, f524, 0x524);
    GT_MEMBER(float, f528, 0x528);
    GT_MEMBER(float, f52C, 0x52c);
    GT_MEMBER(float, throttle, 0x530);
    GT_MEMBER(float, f534, 0x534);
    GT_MEMBER(float, brake, 0x538);
    GT_MEMBER(float, f53C, 0x53c);
    GT_MEMBER(u8[1], f540, 0x540);
    GT_MEMBER(s8, f541, 0x541);
    GT_MEMBER(float, f550, 0x550);
    GT_MEMBER(float, f554, 0x554);
    GT_MEMBER(float, f558, 0x558);
    GT_MEMBER(float, f55C, 0x55c);
    GT_MEMBER(float, f560, 0x560);
    GT_MEMBER(float, f564, 0x564);
    GT_MEMBER(float, f568, 0x568);
    GT_MEMBER(float, f56C, 0x56c);
    GT_MEMBER(float, f570, 0x570);
    GT_MEMBER(float, f574, 0x574);
    GT_MEMBER(u8, f578, 0x578);
    GT_MEMBER(u8, f579, 0x579);
    GT_MEMBER(u8, f57A, 0x57a);
    GT_MEMBER(u8, f57B, 0x57b);
    GT_MEMBER(float, f57C, 0x57c);
    GT_MEMBER(float, f580, 0x580);
    GT_MEMBER(float, f584, 0x584);
    GT_MEMBER(u16[2], f588, 0x588);
    GT_MEMBER(u16, f58C, 0x58c);
    GT_MEMBER(s16, f58E, 0x58e);
    GT_MEMBER(float, f590, 0x590);
    GT_MEMBER(float, f594, 0x594);
    GT_MEMBER(float, f598, 0x598);
    GT_MEMBER(float, f59C, 0x59c);
    GT_MEMBER(float, f5A0, 0x5a0);
    GT_MEMBER(float, f5A4, 0x5a4);
    GT_MEMBER(float, f5A8, 0x5a8);
    GT_MEMBER(float, f5AC, 0x5ac);
    GT_MEMBER(float, f5B0, 0x5b0);
    GT_MEMBER(u32, f5B8, 0x5b8);
    GT_MEMBER(float, f5BC, 0x5bc);
    GT_MEMBER(u8, f5C0, 0x5c0);
    GT_MEMBER(u8, f5C1, 0x5c1);
    GT_MEMBER(u16, f5C2, 0x5c2);
    GT_MEMBER(float, f5C4, 0x5c4);
    GT_MEMBER(float, f5C8, 0x5c8);
    GT_MEMBER(float, f5CC, 0x5cc);
    GT_MEMBER(float, f5D0, 0x5d0);
    GT_MEMBER(float, f5D4, 0x5d4);
    GT_MEMBER(float, f5D8, 0x5d8);
    GT_MEMBER(float, mass, 0x5dc);
    GT_MEMBER(float, f5E0, 0x5e0);
    GT_MEMBER(float, f5E4, 0x5e4);
    GT_MEMBER(float, f5E8, 0x5e8);
    GT_MEMBER(float, f5EC, 0x5ec);
    GT_MEMBER(float, f5F0, 0x5f0);
    GT_MEMBER(float, f5F4, 0x5f4);
    GT_MEMBER(u8, f5F8, 0x5f8);
    GT_MEMBER(u8, f5F9, 0x5f9);
    GT_MEMBER(u8, f5FA, 0x5fa);
    GT_MEMBER(float, f5FC, 0x5fc);
    GT_MEMBER(float[2], f604, 0x604);
    GT_MEMBER(u8[2], f60C, 0x60c);
    GT_MEMBER(u8, f60E, 0x60e);
    GT_MEMBER(float, f610, 0x610);
    GT_MEMBER(u32, f614, 0x614);
    GT_MEMBER(float, f67C, 0x67c);
    GT_MEMBER(float, f680, 0x680);
    GT_MEMBER(float, f684, 0x684);
    GT_MEMBER(float[2], f688, 0x688);
    GT_MEMBER(u32, f690, 0x690);
    GT_MEMBER(u32, f694, 0x694);
    GT_MEMBER(float, f698, 0x698);
    GT_MEMBER(u8, f69C, 0x69c);
    GT_MEMBER(u8, f69D, 0x69d);
    GT_MEMBER(u8, f69E, 0x69e);
    GT_MEMBER(float, f6A0, 0x6a0);
    GT_MEMBER(float, f6A4, 0x6a4);
    GT_MEMBER(float, f6A8, 0x6a8);
    GT_MEMBER(float, f6AC, 0x6ac);
    GT_MEMBER(float, f6B0, 0x6b0);
    GT_MEMBER(float, f6B4, 0x6b4);
    GT_MEMBER(float, f6B8, 0x6b8);
    GT_MEMBER(u32, f6BC, 0x6bc);
    GT_MEMBER(float, f6C0, 0x6c0);
    GT_MEMBER(float, speed, 0x6c4);
    GT_MEMBER(float, f6C8, 0x6c8);
    GT_MEMBER(float[3], velocity, 0x6cc);
    GT_MEMBER(float, f6D8, 0x6d8);
    GT_MEMBER(float, f6DC, 0x6dc);
    GT_MEMBER(float, f6E0, 0x6e0);
    GT_MEMBER(float, f6E4, 0x6e4);
    GT_MEMBER(float, f6E8, 0x6e8);
    GT_MEMBER(u32, f6EC, 0x6ec);
    GT_MEMBER(float, f6F0, 0x6f0);
    GT_MEMBER(float, f6F4, 0x6f4);
    GT_MEMBER(float, f6F8, 0x6f8);
    GT_MEMBER(u32[1], f6FC, 0x6fc);
    GT_MEMBER(float, f700, 0x700);
    GT_MEMBER(float, f704, 0x704);
    GT_MEMBER(u32[1], f708, 0x708);
    GT_MEMBER(float, f70C, 0x70c);
    GT_MEMBER(float, f714, 0x714);
    GT_MEMBER(float, f718, 0x718);
    GT_MEMBER(float, f71C, 0x71c);
    GT_MEMBER(float, f720, 0x720);
    GT_MEMBER(float, f724, 0x724);
    GT_MEMBER(u32, f728, 0x728);
    GT_MEMBER(u32, f72C, 0x72c);
    GT_MEMBER(u8, f730, 0x730);
    GT_MEMBER(u8, f731, 0x731);
    GT_MEMBER(u8, f732, 0x732);
    GT_MEMBER(u8, f733, 0x733);
    GT_MEMBER(u8, f734, 0x734);
    GT_MEMBER(u8, f735, 0x735);
    GT_MEMBER(u8, f736, 0x736);
    GT_MEMBER(u8, f737, 0x737);
    GT_MEMBER(float, f738, 0x738);
    GT_MEMBER(float, f73C, 0x73c);
    GT_MEMBER(u32, f740, 0x740);
    GT_MEMBER(float, f744, 0x744);
    GT_MEMBER(s8, f748, 0x748);
    GT_MEMBER(u8, f749, 0x749);
    GT_MEMBER(u8, f74A, 0x74a);
    GT_MEMBER(u8, f74B, 0x74b);
    GT_MEMBER(u8, f74F, 0x74f);
    GT_MEMBER(float, f750, 0x750);
    GT_MEMBER(float, f754, 0x754);
    GT_MEMBER(float, f758, 0x758);
    GT_MEMBER(float, f75C, 0x75c);
    GT_MEMBER(float, f760, 0x760);
    GT_MEMBER(float, f764, 0x764);
    GT_MEMBER(float, f768, 0x768);
    GT_MEMBER(float, f76C, 0x76c);
    GT_MEMBER(u32, f770, 0x770);
    GT_MEMBER(u32, f774, 0x774);
    GT_MEMBER(Object_0893EEC4_record, f778, 0x778);
    GT_MEMBER(Object_089551B0_result, f880, 0x880);
};

GT_STRUCT(Object_08938018, 0x8) {
    GT_STRUCT_BEGIN(Object_08938018, 0x8)
    GT_MEMBER(Ptr<Object_08938018_table>, f4, 0x4);
};

GT_STRUCT(Object_08938018_table_10, 0x8) {
    GT_STRUCT_BEGIN(Object_08938018_table_10, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08938018_table, 0x18) {
    GT_STRUCT_BEGIN(Object_08938018_table, 0x18)
    GT_MEMBER(s32, f4, 0x4);
    GT_MEMBER(Object_08938018_table_10[1], f10, 0x10);
};

GT_STRUCT(Object_08938088, 0x8) {
    GT_STRUCT_BEGIN(Object_08938088, 0x8)
    GT_MEMBER(Ptr<Object_08938088_table>, f4, 0x4);
};

GT_STRUCT(Object_08938088_table_14, 0x8) {
    GT_STRUCT_BEGIN(Object_08938088_table_14, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08938088_table, 0x1c) {
    GT_STRUCT_BEGIN(Object_08938088_table, 0x1c)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08938088_table_14[1], f14, 0x14);
};

GT_STRUCT(Object_089382B0, 0x1c) {
    GT_STRUCT_BEGIN(Object_089382B0, 0x1c)
    GT_MEMBER(Ptr<Object_089382B0_header>, f10, 0x10);
    GT_MEMBER(Ptr<Object_089383E4_entry>, f14, 0x14);
    GT_MEMBER(Ptr<Object_089382B0_row>, f18, 0x18);
};

GT_STRUCT(Object_089382B0_header, 0x8) {
    GT_STRUCT_BEGIN(Object_089382B0_header, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089382B0_row, 0x8) {
    GT_STRUCT_BEGIN(Object_089382B0_row, 0x8)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_089383E4_entry, 0x2) {
    GT_STRUCT_BEGIN(Object_089383E4_entry, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08939F4C, 0x14) {
    GT_STRUCT_BEGIN(Object_08939F4C, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08938428, 0xb4) {
    GT_STRUCT_BEGIN(Object_08938428, 0xb4)
    GT_MEMBER(Ptr<Object_08938684_table>, f4, 0x4);
    GT_MEMBER(Ptr<Object_08938EF0_answer>, f8, 0x8);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(Object_08939F4C, f28, 0x28);
    GT_MEMBER(Object_08939F4C, fA0, 0xa0);
};

GT_STRUCT(Object_08938428_1, 0x1) {
    GT_STRUCT_BEGIN(Object_08938428_1, 0x1)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_089384F8, 0x3c) {
    GT_STRUCT_BEGIN(Object_089384F8, 0x3c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(Object_08939F4C, f28, 0x28);
};

GT_STRUCT(Object_08938684_table_10, 0x8) {
    GT_STRUCT_BEGIN(Object_08938684_table_10, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08938684_table, 0x1c) {
    GT_STRUCT_BEGIN(Object_08938684_table, 0x1c)
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Object_08938684_table_10[1], f10, 0x10);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08938808_1, 0x1) {
    GT_STRUCT_BEGIN(Object_08938808_1, 0x1)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_08938AA4, 0x3c) {
    GT_STRUCT_BEGIN(Object_08938AA4, 0x3c)
    GT_MEMBER(Ptr<Object_08938AA4_1>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08938AA4_base>, fC, 0xc);
    GT_MEMBER(Ptr<Object_08938AA4_answer>, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(Ptr<Object_08938AA4_answer>, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(Ptr<Object_08938AA4_answer>, f24, 0x24);
    GT_MEMBER(Object_08939F4C, f28, 0x28);
};

GT_STRUCT(Object_08938AA4_answer, 0x8) {
    GT_STRUCT_BEGIN(Object_08938AA4_answer, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08938AA4_base, 0x8) {
    GT_STRUCT_BEGIN(Object_08938AA4_base, 0x8)
    GT_MEMBER(Object_08938AA4_answer[1], f0, 0x0);
};

GT_STRUCT(Object_08938AA4_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08938AA4_1, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Object_08938AA4_base, f10, 0x10);
};

GT_STRUCT(Object_08938E50, 0xb4) {
    GT_STRUCT_BEGIN(Object_08938E50, 0xb4)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u8, f20, 0x20);
    GT_MEMBER(Object_08939F4C, fA0, 0xa0);
};

GT_STRUCT(Object_08938EF0_answer, 0x8) {
    GT_STRUCT_BEGIN(Object_08938EF0_answer, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08938EF0_result, 0xc) {
    GT_STRUCT_BEGIN(Object_08938EF0_result, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08938F00, 0x1c) {
    GT_STRUCT_BEGIN(Object_08938F00, 0x1c)
    GT_MEMBER(Ptr<Object_08938F00_object>, f18, 0x18);
};

GT_STRUCT(Object_08938F00_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08938F00_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08938F0C, 0x1c) {
    GT_STRUCT_BEGIN(Object_08938F0C, 0x1c)
    GT_MEMBER(Ptr<Object_08938F0C_object>, f18, 0x18);
};

GT_STRUCT(Object_08938F0C_object, 0x8) {
    GT_STRUCT_BEGIN(Object_08938F0C_object, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08939044, 0xb4) {
    GT_STRUCT_BEGIN(Object_08939044, 0xb4)
    GT_MEMBER(Ptr<Object_08939044_2>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(Ptr<Object_08939044_2>, f1C, 0x1c);
    GT_MEMBER(u8, f20, 0x20);
    GT_MEMBER(Object_08939F4C, fA0, 0xa0);
};

GT_STRUCT(Object_08939044_2, 0x1c) {
    GT_STRUCT_BEGIN(Object_08939044_2, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_0893923C, 0x14) {
    GT_STRUCT_BEGIN(Object_0893923C, 0x14)
    GT_MEMBER(Ptr<Object_08939370_entry>, f10, 0x10);
};

GT_STRUCT(Object_08939370_entry, 0x2) {
    GT_STRUCT_BEGIN(Object_08939370_entry, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_089395C0, 0x20) {
    GT_STRUCT_BEGIN(Object_089395C0, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_0893A0D0_result, 0x4) {
    GT_STRUCT_BEGIN(Object_0893A0D0_result, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0893A104_result, 0x4) {
    GT_STRUCT_BEGIN(Object_0893A104_result, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0893A808, 0x10) {
    GT_STRUCT_BEGIN(Object_0893A808, 0x10)
    GT_MEMBER(Ptr<Object_0893A808_inner>, fC, 0xc);
};

GT_STRUCT(Object_0893A808_inner, 0x146f) {
    GT_STRUCT_BEGIN(Object_0893A808_inner, 0x146f)
    GT_MEMBER(u8, f146E, 0x146e);
};

GT_STRUCT(Object_0893A854, 0x2c) {
    GT_STRUCT_BEGIN(Object_0893A854, 0x2c)
    GT_MEMBER(u32[4], f0, 0x0);
    GT_MEMBER(u32[4], f10, 0x10);
    GT_MEMBER(Object_0894161C, f20, 0x20);
};

GT_STRUCT(Object_0893A854_1, 0x9) {
    GT_STRUCT_BEGIN(Object_0893A854_1, 0x9)
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8[4], f4, 0x4);
    GT_MEMBER(u8[1], f8, 0x8);
};

GT_STRUCT(Object_0893A8D8, 0x78) {
    GT_STRUCT_BEGIN(Object_0893A8D8, 0x78)
    GT_MEMBER(u32[8], f2C, 0x2c);
    GT_MEMBER(u32[8], f4C, 0x4c);
    GT_MEMBER(Object_0894161C, f6C, 0x6c);
};

GT_STRUCT(Object_0893A8D8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0893A8D8_1, 0x4)
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
};

GT_STRUCT(Object_0893A9CC, 0x84) {
    GT_STRUCT_BEGIN(Object_0893A9CC, 0x84)
    GT_MEMBER(float, f78, 0x78);
    GT_MEMBER(float, f7C, 0x7c);
    GT_MEMBER(float, f80, 0x80);
};

GT_STRUCT(Object_0893A9CC_1, 0x23) {
    GT_STRUCT_BEGIN(Object_0893A9CC_1, 0x23)
    GT_MEMBER(u8, f20, 0x20);
    GT_MEMBER(u8, f21, 0x21);
    GT_MEMBER(u8, f22, 0x22);
};

GT_STRUCT(Object_0893AA4C, 0x3e) {
    GT_STRUCT_BEGIN(Object_0893AA4C, 0x3e)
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
    GT_MEMBER(u8, fD, 0xd);
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(u8, fF, 0xf);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8, f11, 0x11);
    GT_MEMBER(u8, f12, 0x12);
    GT_MEMBER(u8, f13, 0x13);
    GT_MEMBER(u8, f14, 0x14);
    GT_MEMBER(u8, f15, 0x15);
    GT_MEMBER(u8, f16, 0x16);
    GT_MEMBER(u8, f17, 0x17);
    GT_MEMBER(u8, f19, 0x19);
    GT_MEMBER(u8, f1A, 0x1a);
    GT_MEMBER(u8, f1B, 0x1b);
    GT_MEMBER(u8, f1C, 0x1c);
    GT_MEMBER(u8, f1D, 0x1d);
    GT_MEMBER(u8, f1E, 0x1e);
    GT_MEMBER(u8, f30, 0x30);
    GT_MEMBER(u8, f31, 0x31);
    GT_MEMBER(u8, f32, 0x32);
    GT_MEMBER(u8, f33, 0x33);
    GT_MEMBER(u8, f3A, 0x3a);
    GT_MEMBER(u8, f3C, 0x3c);
    GT_MEMBER(u8, f3D, 0x3d);
};

GT_STRUCT(Object_0893AD74, 0xc) {
    GT_STRUCT_BEGIN(Object_0893AD74, 0xc)
    GT_MEMBER(Ptr<Object_0893AD74_inner>, f8, 0x8);
};

GT_STRUCT(Object_0893AD74_inner, 0x74f) {
    GT_STRUCT_BEGIN(Object_0893AD74_inner, 0x74f)
    GT_MEMBER(u8, f74E, 0x74e);
};

GT_STRUCT(Object_0893AD80, 0xc) {
    GT_STRUCT_BEGIN(Object_0893AD80, 0xc)
    GT_MEMBER(Ptr<Object_0893AD80_state>, f8, 0x8);
};

GT_STRUCT(Object_0893AD80_2, 0x4) {
    GT_STRUCT_BEGIN(Object_0893AD80_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0893AD80_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0893AD80_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0893AD80_state, 0x5b0) {
    GT_STRUCT_BEGIN(Object_0893AD80_state, 0x5b0)
    GT_MEMBER(float, f57C, 0x57c);
    GT_MEMBER(float, f580, 0x580);
    GT_MEMBER(float, f594, 0x594);
    GT_MEMBER(u32, f5A8, 0x5a8);
    GT_MEMBER(float, f5AC, 0x5ac);
};

GT_STRUCT(Object_0893AE60, 0xc) {
    GT_STRUCT_BEGIN(Object_0893AE60, 0xc)
    GT_MEMBER(Ptr<Object_0893AE60_owner>, f8, 0x8);
};

GT_STRUCT(Object_0893AE60_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0893AE60_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0893AE60_owner, 0x74c) {
    GT_STRUCT_BEGIN(Object_0893AE60_owner, 0x74c)
    GT_MEMBER(float, f740, 0x740);
    GT_MEMBER(s8, f748, 0x748);
    GT_MEMBER(s8, f749, 0x749);
};

GT_STRUCT(Object_0893AF20, 0x10) {
    GT_STRUCT_BEGIN(Object_0893AF20, 0x10)
    GT_MEMBER(Ptr<Object_0893AF20_state>, f8, 0x8);
    GT_MEMBER(Ptr<Object_0893AF20_C>, fC, 0xc);
};

GT_STRUCT(Object_0893AF20_C, 0x1400) {
    GT_STRUCT_BEGIN(Object_0893AF20_C, 0x1400)
    GT_MEMBER(float, f13FC, 0x13fc);
};

GT_STRUCT(Object_0893AF20_row, 0x1c) {
    GT_STRUCT_BEGIN(Object_0893AF20_row, 0x1c)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
};

GT_STRUCT(Object_0893AF20_state, 0x6c8) {
    GT_STRUCT_BEGIN(Object_0893AF20_state, 0x6c8)
    GT_MEMBER(float, f67C, 0x67c);
    GT_MEMBER(float, f6C4, 0x6c4);
};

GT_STRUCT(Object_0893B058, 0x10) {
    GT_STRUCT_BEGIN(Object_0893B058, 0x10)
    GT_MEMBER(Ptr<Object_0893B058_state>, f8, 0x8);
    GT_MEMBER(Ptr<Object_0893B058_C>, fC, 0xc);
};

GT_STRUCT(Object_0893B058_C, 0x1400) {
    GT_STRUCT_BEGIN(Object_0893B058_C, 0x1400)
    GT_MEMBER(float, f13FC, 0x13fc);
};

GT_STRUCT(Object_0893B058_row, 0x34) {
    GT_STRUCT_BEGIN(Object_0893B058_row, 0x34)
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
};

GT_STRUCT(Object_0893B058_state, 0x6c8) {
    GT_STRUCT_BEGIN(Object_0893B058_state, 0x6c8)
    GT_MEMBER(float, f680, 0x680);
    GT_MEMBER(float, f6C4, 0x6c4);
};

GT_STRUCT(Object_0893B160_curve, 0x54) {
    GT_STRUCT_BEGIN(Object_0893B160_curve, 0x54)
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(float, f40, 0x40);
    GT_MEMBER(float, f44, 0x44);
    GT_MEMBER(float, f48, 0x48);
    GT_MEMBER(float, f4C, 0x4c);
    GT_MEMBER(float, f50, 0x50);
};

GT_STRUCT(Object_0893B494, 0x10) {
    GT_STRUCT_BEGIN(Object_0893B494, 0x10)
    GT_MEMBER(Ptr<Object_0893B494_record>, f8, 0x8);
    GT_MEMBER(Ptr<Object_0893B494_source>, fC, 0xc);
};

GT_STRUCT(Object_0893B494_record, 0x738) {
    GT_STRUCT_BEGIN(Object_0893B494_record, 0x738)
    GT_MEMBER(float, f57C, 0x57c);
    GT_MEMBER(float, f580, 0x580);
    GT_MEMBER(float, f584, 0x584);
    GT_MEMBER(float, f590, 0x590);
    GT_MEMBER(float, f5A0, 0x5a0);
    GT_MEMBER(u8, f5F9, 0x5f9);
    GT_MEMBER(u8, f734, 0x734);
    GT_MEMBER(u8, f735, 0x735);
    GT_MEMBER(u8, f736, 0x736);
};

GT_STRUCT(Object_0893B494_source, 0x360) {
    GT_STRUCT_BEGIN(Object_0893B494_source, 0x360)
    GT_MEMBER(u16, f23E, 0x23e);
    GT_MEMBER(Object_0893EB08, f270, 0x270);
};

GT_STRUCT(Object_0893B494_table, 0x78) {
    GT_STRUCT_BEGIN(Object_0893B494_table, 0x78)
    GT_MEMBER(float, f68, 0x68);
    GT_MEMBER(float, f6C, 0x6c);
    GT_MEMBER(float, f70, 0x70);
    GT_MEMBER(float, f74, 0x74);
};

GT_STRUCT(Object_0893B6EC, 0x10) {
    GT_STRUCT_BEGIN(Object_0893B6EC, 0x10)
    GT_MEMBER(Ptr<World>, f0, 0x0);
    GT_MEMBER(Ptr<Object_0893B6EC_state>, f8, 0x8);
    GT_MEMBER(Ptr<Object_0893B6EC_C>, fC, 0xc);
};

GT_STRUCT(Object_0893B6EC_C, 0x6c) {
    GT_STRUCT_BEGIN(Object_0893B6EC_C, 0x6c)
    GT_MEMBER(float, f68, 0x68);
};

GT_STRUCT(Object_0893B6EC_state, 0x750) {
    GT_STRUCT_BEGIN(Object_0893B6EC_state, 0x750)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(s8, f3, 0x3);
    GT_MEMBER(float, f740, 0x740);
    GT_MEMBER(float, f744, 0x744);
    GT_MEMBER(u8, f748, 0x748);
    GT_MEMBER(u8, f749, 0x749);
    GT_MEMBER(u8, f74A, 0x74a);
    GT_MEMBER(u8, f74E, 0x74e);
};

GT_STRUCT(Object_0893BA0C_r, 0xc) {
    GT_STRUCT_BEGIN(Object_0893BA0C_r, 0xc)
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(u8, fA, 0xa);
    GT_MEMBER(u8, fB, 0xb);
};

GT_STRUCT(Object_0893BCDC, 0x58) {
    GT_STRUCT_BEGIN(Object_0893BCDC, 0x58)
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f54, 0x54);
};

GT_STRUCT(Object_0893BCDC_result, 0x14) {
    GT_STRUCT_BEGIN(Object_0893BCDC_result, 0x14)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
};

GT_STRUCT(Object_0893BE10, 0xc) {
    GT_STRUCT_BEGIN(Object_0893BE10, 0xc)
    GT_MEMBER(Ptr<Object_0893BE10_8>, f8, 0x8);
};

GT_STRUCT(Object_0893BE10_8, 0x73c) {
    GT_STRUCT_BEGIN(Object_0893BE10_8, 0x73c)
    GT_MEMBER(float, f738, 0x738);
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
    GT_MEMBER(u8[5], f50, 0x50);
    GT_MEMBER(u8[1], f55, 0x55);
    GT_MEMBER(u8[6], f56, 0x56);
    GT_MEMBER(u8[4], f5C, 0x5c);
    GT_MEMBER(u8[4], f60, 0x60);
    GT_MEMBER(u8[10], f64, 0x64);
    GT_MEMBER(u8[5], f6E, 0x6e);
    GT_MEMBER(u8, f73, 0x73);
    GT_MEMBER(u8, f78, 0x78);
    GT_MEMBER(u8, f79, 0x79);
    GT_MEMBER(u8, f7A, 0x7a);
    GT_MEMBER(u8[8], f94, 0x94);
    GT_MEMBER(u8[1], f9C, 0x9c);
};

GT_STRUCT(Object_0893C2C0, 0x510) {
    GT_STRUCT_BEGIN(Object_0893C2C0, 0x510)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(s8, f6, 0x6);
    GT_MEMBER(u8, f7, 0x7);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, fA, 0xa);
    GT_MEMBER(u8, fB, 0xb);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u16, f10, 0x10);
    GT_MEMBER(u16, f12, 0x12);
    GT_MEMBER(u16, f14, 0x14);
    GT_MEMBER(s16, f16, 0x16);
    GT_MEMBER(s16, f18, 0x18);
    GT_MEMBER(s16, f1A, 0x1a);
    GT_MEMBER(s16, f1C, 0x1c);
    GT_MEMBER(s16, f1E, 0x1e);
    GT_MEMBER(u16, f20, 0x20);
    GT_MEMBER(u8, f22, 0x22);
    GT_MEMBER(u8, f23, 0x23);
    GT_MEMBER(u8, f24, 0x24);
    GT_MEMBER(u8, f27, 0x27);
    GT_MEMBER(u8, f28, 0x28);
    GT_MEMBER(u8, f29, 0x29);
    GT_MEMBER(u8, f2A, 0x2a);
    GT_MEMBER(u8, f2B, 0x2b);
    GT_MEMBER(u8, f2C, 0x2c);
    GT_MEMBER(s8, f2D, 0x2d);
    GT_MEMBER(s16[2], f30, 0x30);
    GT_MEMBER(u8, f38, 0x38);
    GT_MEMBER(u8, f39, 0x39);
    GT_MEMBER(s16, f3A, 0x3a);
    GT_MEMBER(u8, f3C, 0x3c);
    GT_MEMBER(s16, f40, 0x40);
    GT_MEMBER(u8, f42, 0x42);
    GT_MEMBER(u8, f43, 0x43);
    GT_MEMBER(u8, f44, 0x44);
    GT_MEMBER(u8, f4C, 0x4c);
    GT_MEMBER(u8, f4D, 0x4d);
    GT_MEMBER(u8, f4E, 0x4e);
    GT_MEMBER(u8, f4F, 0x4f);
    GT_MEMBER(u8, f50, 0x50);
    GT_MEMBER(Object_08941978_1[2], f58, 0x58);
    GT_MEMBER(u8, f8C, 0x8c);
    GT_MEMBER(u8, f8D, 0x8d);
    GT_MEMBER(u8, f92, 0x92);
    GT_MEMBER(u8, f93, 0x93);
    GT_MEMBER(u8, f94, 0x94);
    GT_MEMBER(u8, f95, 0x95);
    GT_MEMBER(s8, f96, 0x96);
    GT_MEMBER(s8, f97, 0x97);
    GT_MEMBER(u16, f9A, 0x9a);
    GT_MEMBER(u16, f9C, 0x9c);
    GT_MEMBER(u8, f9E, 0x9e);
    GT_MEMBER(u8, fA8, 0xa8);
    GT_MEMBER(u16, fB8, 0xb8);
    GT_MEMBER(u16, fBA, 0xba);
    GT_MEMBER(u8, fBC, 0xbc);
    GT_MEMBER(u8, fBD, 0xbd);
    GT_MEMBER(u8, fBE, 0xbe);
    GT_MEMBER(u8, fBF, 0xbf);
    GT_MEMBER(u8[20], fC0, 0xc0);
    GT_MEMBER(u16[2], fD4, 0xd4);
    GT_MEMBER(s16, fD8, 0xd8);
    GT_MEMBER(u16, f108, 0x108);
    GT_MEMBER(u16, f10A, 0x10a);
    GT_MEMBER(u16, f10C, 0x10c);
    GT_MEMBER(u8, f110, 0x110);
    GT_MEMBER(u8, f111, 0x111);
    GT_MEMBER(u8, f112, 0x112);
    GT_MEMBER(u8, f113, 0x113);
    GT_MEMBER(u8, f114, 0x114);
    GT_MEMBER(u8, f115, 0x115);
    GT_MEMBER(u8, f116, 0x116);
    GT_MEMBER(u8, f117, 0x117);
    GT_MEMBER(u8, f118, 0x118);
    GT_MEMBER(u8, f119, 0x119);
    GT_MEMBER(u8, f11A, 0x11a);
    GT_MEMBER(u8, f11B, 0x11b);
    GT_MEMBER(u8, f11C, 0x11c);
    GT_MEMBER(u8, f11D, 0x11d);
    GT_MEMBER(s16, f11E, 0x11e);
    GT_MEMBER(s16, f120, 0x120);
    GT_MEMBER(u8, f122, 0x122);
    GT_MEMBER(u8, f128, 0x128);
    GT_MEMBER(u8, f129, 0x129);
    GT_MEMBER(u8, f12A, 0x12a);
    GT_MEMBER(u8, f12B, 0x12b);
    GT_MEMBER(u8, f12C, 0x12c);
    GT_MEMBER(u8, f12D, 0x12d);
    GT_MEMBER(s16[10], f138, 0x138);
    GT_MEMBER(u16, f150, 0x150);
    GT_MEMBER(s16, f152, 0x152);
    GT_MEMBER(u8, f154, 0x154);
    GT_MEMBER(u8, f155, 0x155);
    GT_MEMBER(u8, f156, 0x156);
    GT_MEMBER(u8, f157, 0x157);
    GT_MEMBER(u8, f158, 0x158);
    GT_MEMBER(u8, f15A, 0x15a);
    GT_MEMBER(u8, f160, 0x160);
    GT_MEMBER(s16[2], f164, 0x164);
    GT_MEMBER(s8[2], f168, 0x168);
    GT_MEMBER(u8[2], f16A, 0x16a);
    GT_MEMBER(u8[2], f16C, 0x16c);
    GT_MEMBER(u8[2], f16E, 0x16e);
    GT_MEMBER(s16[2], f174, 0x174);
    GT_MEMBER(u8[2], f178, 0x178);
    GT_MEMBER(u8, f17A, 0x17a);
    GT_MEMBER(u8, f180, 0x180);
    GT_MEMBER(u8, f181, 0x181);
    GT_MEMBER(u8, f182, 0x182);
    GT_MEMBER(u8, f184, 0x184);
    GT_MEMBER(u8, f18A, 0x18a);
    GT_MEMBER(u8, f190, 0x190);
    GT_MEMBER(u8, f195, 0x195);
    GT_MEMBER(u8, f196, 0x196);
    GT_MEMBER(u8, f19C, 0x19c);
    GT_MEMBER(u8, f1A2, 0x1a2);
    GT_MEMBER(u8[2], f1A8, 0x1a8);
    GT_MEMBER(u8[2], f1AA, 0x1aa);
    GT_MEMBER(s8, f1AC, 0x1ac);
    GT_MEMBER(s8, f1AD, 0x1ad);
    GT_MEMBER(s8, f1AE, 0x1ae);
    GT_MEMBER(u8, f1B8, 0x1b8);
    GT_MEMBER(u8, f1BA, 0x1ba);
    GT_MEMBER(u8, f1BB, 0x1bb);
    GT_MEMBER(u8, f1BC, 0x1bc);
    GT_MEMBER(u8, f1BD, 0x1bd);
    GT_MEMBER(u8, f1BE, 0x1be);
    GT_MEMBER(u8, f1BF, 0x1bf);
    GT_MEMBER(u8, f1C0, 0x1c0);
    GT_MEMBER(u8, f1C1, 0x1c1);
    GT_MEMBER(u8, f1C2, 0x1c2);
    GT_MEMBER(u8, f1C3, 0x1c3);
    GT_MEMBER(s8, f1C4, 0x1c4);
    GT_MEMBER(u8[2], f1CE, 0x1ce);
    GT_MEMBER(u8[2], f1D0, 0x1d0);
    GT_MEMBER(u8[2], f1D8, 0x1d8);
    GT_MEMBER(u8, f1E0, 0x1e0);
    GT_MEMBER(u8[2], f1E4, 0x1e4);
    GT_MEMBER(u8[24], f1F0, 0x1f0);
    GT_MEMBER(Object_08941D74_1, f210, 0x210);
    GT_MEMBER(Object_08941D74_1, f450, 0x450);
};

GT_STRUCT(Object_0893C2C0_279, 0xc0) {
    GT_STRUCT_BEGIN(Object_0893C2C0_279, 0xc0)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, fA, 0xa);
};

GT_STRUCT(Object_0893C320, 0x10) {
    GT_STRUCT_BEGIN(Object_0893C320, 0x10)
    GT_MEMBER(Ptr<Object_0893C320_record>, fC, 0xc);
};

GT_STRUCT(Object_0893C320_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0893C320_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0893C320_4, 0x4) {
    GT_STRUCT_BEGIN(Object_0893C320_4, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0893C320_record, 0x1410) {
    GT_STRUCT_BEGIN(Object_0893C320_record, 0x1410)
    GT_MEMBER(float, f1360, 0x1360);
    GT_MEMBER(u8, f140C, 0x140c);
    GT_MEMBER(u8, f140D, 0x140d);
};

GT_STRUCT(Object_0893C80C_slot, 0x38) {
    GT_STRUCT_BEGIN(Object_0893C80C_slot, 0x38)
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f34, 0x34);
};

GT_STRUCT(Object_0893C91C_record, 0x14) {
    GT_STRUCT_BEGIN(Object_0893C91C_record, 0x14)
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
};

GT_STRUCT(Object_0893C91C_row, 0x334) {
    GT_STRUCT_BEGIN(Object_0893C91C_row, 0x334)
    GT_MEMBER(float, f318, 0x318);
    GT_MEMBER(float, f330, 0x330);
};

GT_STRUCT(Object_0893D188_surfaces, 0x284) {
    GT_STRUCT_BEGIN(Object_0893D188_surfaces, 0x284)
    GT_MEMBER(float, f4C, 0x4c);
    GT_MEMBER(float[2], f58, 0x58);
    GT_MEMBER(float[3], f60, 0x60);
    GT_MEMBER(float, f6C, 0x6c);
    GT_MEMBER(float, f70, 0x70);
    GT_MEMBER(float[24], f74, 0x74);
    GT_MEMBER(float[24], fD4, 0xd4);
    GT_MEMBER(float, f134, 0x134);
    GT_MEMBER(float, f138, 0x138);
    GT_MEMBER(float, f13C, 0x13c);
    GT_MEMBER(float, f140, 0x140);
    GT_MEMBER(float[24], f148, 0x148);
    GT_MEMBER(float[24], f1A8, 0x1a8);
    GT_MEMBER(float[30], f208, 0x208);
    GT_MEMBER(u8[1], f280, 0x280);
};

GT_STRUCT(Object_0893D6A4_offset, 0x8cf2a44) {
    GT_STRUCT_BEGIN(Object_0893D6A4_offset, 0x8cf2a44)
    GT_MEMBER(float, f8CF2A38, 0x8cf2a38);
    GT_MEMBER(float, f8CF2A40, 0x8cf2a40);
};

GT_STRUCT(Object_0893E0FC_settings, 0x187) {
    GT_STRUCT_BEGIN(Object_0893E0FC_settings, 0x187)
    GT_MEMBER(u8, f160, 0x160);
    GT_MEMBER(u8, f185, 0x185);
    GT_MEMBER(u8, f186, 0x186);
};

GT_STRUCT(Object_0893EEC4_offset, 0x8cf2a84) {
    GT_STRUCT_BEGIN(Object_0893EEC4_offset, 0x8cf2a84)
    GT_MEMBER(float, f8CF2A50, 0x8cf2a50);
    GT_MEMBER(float, f8CF2A80, 0x8cf2a80);
};

GT_STRUCT(Object_0893F010_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0893F010_1, 0x4)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
};

GT_STRUCT(Object_08940218_1, 0xe) {
    GT_STRUCT_BEGIN(Object_08940218_1, 0xe)
    GT_MEMBER(s8, f1, 0x1);
    GT_MEMBER(s8, f2, 0x2);
    GT_MEMBER(s8, f3, 0x3);
    GT_MEMBER(s8, f4, 0x4);
    GT_MEMBER(s8, f5, 0x5);
    GT_MEMBER(s8, f6, 0x6);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(s8, fA, 0xa);
    GT_MEMBER(s8, fB, 0xb);
    GT_MEMBER(u8, fD, 0xd);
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

GT_STRUCT(Object_0894106C_listener, 0x4) {
    GT_STRUCT_BEGIN(Object_0894106C_listener, 0x4)
    GT_MEMBER(Ptr<Object_0894106C_listener_0>, f0, 0x0);
};

GT_STRUCT(Object_0894106C_listener_0, 0xc) {
    GT_STRUCT_BEGIN(Object_0894106C_listener_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08941D74_index, 0x8cde614) {
    GT_STRUCT_BEGIN(Object_08941D74_index, 0x8cde614)
    GT_MEMBER(u8[1], f8CDE613, 0x8cde613);
};

GT_STRUCT(Object_089426C4_gear_entry, 0x84) {
    GT_STRUCT_BEGIN(Object_089426C4_gear_entry, 0x84)
    GT_MEMBER(float[1], f80, 0x80);
};

GT_STRUCT(Object_089426C4_gearbox, 0x4a) {
    GT_STRUCT_BEGIN(Object_089426C4_gearbox, 0x4a)
    GT_MEMBER(u16, f36, 0x36);
    GT_MEMBER(u16, f48, 0x48);
};

GT_STRUCT(Object_089426C4_settings, 0x1a1) {
    GT_STRUCT_BEGIN(Object_089426C4_settings, 0x1a1)
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f7, 0x7);
    GT_MEMBER(u8, fA, 0xa);
    GT_MEMBER(u8, f108, 0x108);
    GT_MEMBER(u8, f109, 0x109);
    GT_MEMBER(u8, f15F, 0x15f);
    GT_MEMBER(u8, f164, 0x164);
    GT_MEMBER(u8, f165, 0x165);
    GT_MEMBER(u8, f19A, 0x19a);
    GT_MEMBER(u8, f19B, 0x19b);
    GT_MEMBER(u8, f19C, 0x19c);
    GT_MEMBER(u8, f19D, 0x19d);
    GT_MEMBER(u8, f19E, 0x19e);
    GT_MEMBER(u8, f19F, 0x19f);
    GT_MEMBER(u8, f1A0, 0x1a0);
};

GT_STRUCT(Object_089426C4_source, 0x99) {
    GT_STRUCT_BEGIN(Object_089426C4_source, 0x99)
    GT_MEMBER(u8, f88, 0x88);
    GT_MEMBER(s8, f8E, 0x8e);
    GT_MEMBER(s8, f90, 0x90);
    GT_MEMBER(u8, f98, 0x98);
};

GT_STRUCT(Object_089426C4_torque_curve, 0x14c) {
    GT_STRUCT_BEGIN(Object_089426C4_torque_curve, 0x14c)
    GT_MEMBER(Object_0894161C, f0, 0x0);
    GT_MEMBER(float, f148, 0x148);
};

GT_STRUCT(Object_0894419C_index, 0x8cf2af1) {
    GT_STRUCT_BEGIN(Object_0894419C_index, 0x8cf2af1)
    GT_MEMBER(u8[1], f8CF2AF0, 0x8cf2af0);
};

GT_STRUCT(Object_08944484_i, 0x8cf2af1) {
    GT_STRUCT_BEGIN(Object_08944484_i, 0x8cf2af1)
    GT_MEMBER(s8[8], f8CF2AE8, 0x8cf2ae8);
    GT_MEMBER(s8[1], f8CF2AF0, 0x8cf2af0);
};

GT_STRUCT(Object_089444F8_i, 0x8cf2af1) {
    GT_STRUCT_BEGIN(Object_089444F8_i, 0x8cf2af1)
    GT_MEMBER(s8[147793320], f540, 0x540);
    GT_MEMBER(s8, f8CF2AE8, 0x8cf2ae8);
    GT_MEMBER(s8, f8CF2AF0, 0x8cf2af0);
};

GT_STRUCT(Object_0894499C_cell, 0x541) {
    GT_STRUCT_BEGIN(Object_0894499C_cell, 0x541)
    GT_MEMBER(s8, f540, 0x540);
};

GT_STRUCT(Object_0894499C_index, 0x8cf2af1) {
    GT_STRUCT_BEGIN(Object_0894499C_index, 0x8cf2af1)
    GT_MEMBER(s8, f8CF2AE0, 0x8cf2ae0);
    GT_MEMBER(s8, f8CF2AE8, 0x8cf2ae8);
    GT_MEMBER(s8, f8CF2AF0, 0x8cf2af0);
};

GT_STRUCT(Object_08945630, 0x30) {
    GT_STRUCT_BEGIN(Object_08945630, 0x30)
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
};

GT_STRUCT(Object_08945EF8, 0xc) {
    GT_STRUCT_BEGIN(Object_08945EF8, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08945EF8_object, 0x72c) {
    GT_STRUCT_BEGIN(Object_08945EF8_object, 0x72c)
    GT_MEMBER(float, f724, 0x724);
    GT_MEMBER(float, f728, 0x728);
};

GT_STRUCT(Object_089571E0, 0x14) {
    GT_STRUCT_BEGIN(Object_089571E0, 0x14)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
};

GT_STRUCT(Object_089466A0, 0x2b0) {
    GT_STRUCT_BEGIN(Object_089466A0, 0x2b0)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(Object_089571E0, f29C, 0x29c);
};

GT_STRUCT(Object_089468C0_i, 0x0) {
    GT_STRUCT_BEGIN(Object_089468C0_i, 0x0)
};

GT_STRUCT(Object_08946A28, 0xc) {
    GT_STRUCT_BEGIN(Object_08946A28, 0xc)
    GT_MEMBER(s16, f0, 0x0);
    GT_MEMBER(Ptr<float>, f4, 0x4);
    GT_MEMBER(Ptr<float>, f8, 0x8);
};

GT_STRUCT(Object_08946B38, 0xc) {
    GT_STRUCT_BEGIN(Object_08946B38, 0xc)
    GT_MEMBER(s16, f0, 0x0);
    GT_MEMBER(Ptr<float>, f4, 0x4);
    GT_MEMBER(Ptr<float>, f8, 0x8);
};

GT_STRUCT(Object_08947AB8, 0xc) {
    GT_STRUCT_BEGIN(Object_08947AB8, 0xc)
    GT_MEMBER(Ptr<Object_08947AB8_object>, f8, 0x8);
};

GT_STRUCT(Object_08947AB8_object, 0x77e) {
    GT_STRUCT_BEGIN(Object_08947AB8_object, 0x77e)
    GT_MEMBER(s8, f77D, 0x77d);
};

GT_STRUCT(Object_08948AE4, 0x8) {
    GT_STRUCT_BEGIN(Object_08948AE4, 0x8)
    GT_MEMBER(u8[4], f0, 0x0);
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, f7, 0x7);
};

GT_STRUCT(Object_08948B54, 0x18) {
    GT_STRUCT_BEGIN(Object_08948B54, 0x18)
    GT_MEMBER(s8, f3, 0x3);
    GT_MEMBER(u8, f16, 0x16);
    GT_MEMBER(u8, f17, 0x17);
};

GT_STRUCT(Object_08948CD4, 0x14) {
    GT_STRUCT_BEGIN(Object_08948CD4, 0x14)
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, f7, 0x7);
    GT_MEMBER(u16, f8, 0x8);
    GT_MEMBER(u16, fA, 0xa);
    GT_MEMBER(u16, fC, 0xc);
    GT_MEMBER(u16, fE, 0xe);
    GT_MEMBER(u16, f10, 0x10);
    GT_MEMBER(u8, f12, 0x12);
    GT_MEMBER(u8, f13, 0x13);
};

GT_STRUCT(Object_08948D04_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08948D04_1, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08949960, 0x10) {
    GT_STRUCT_BEGIN(Object_08949960, 0x10)
    GT_MEMBER(Ptr<Object_08949960_C>, fC, 0xc);
};

GT_STRUCT(Object_08949960_C, 0x1478) {
    GT_STRUCT_BEGIN(Object_08949960_C, 0x1478)
    GT_MEMBER(float, f1474, 0x1474);
};

GT_STRUCT(Object_0894996C, 0xc) {
    GT_STRUCT_BEGIN(Object_0894996C, 0xc)
    GT_MEMBER(Ptr<Object_0894996C_8>, f8, 0x8);
};

GT_STRUCT(Object_0894996C_8, 0x5bc) {
    GT_STRUCT_BEGIN(Object_0894996C_8, 0x5bc)
    GT_MEMBER(float, f5B8, 0x5b8);
};

GT_STRUCT(Object_08949978, 0xc) {
    GT_STRUCT_BEGIN(Object_08949978, 0xc)
    GT_MEMBER(Ptr<Object_08949978_8>, f8, 0x8);
};

GT_STRUCT(Object_08949978_8, 0x5c0) {
    GT_STRUCT_BEGIN(Object_08949978_8, 0x5c0)
    GT_MEMBER(float, f5BC, 0x5bc);
};

GT_STRUCT(Object_08949AC4, 0x10) {
    GT_STRUCT_BEGIN(Object_08949AC4, 0x10)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, fC, 0xc);
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(u8, fF, 0xf);
};

GT_STRUCT(Object_08949B04_record, 0x107) {
    GT_STRUCT_BEGIN(Object_08949B04_record, 0x107)
    GT_MEMBER(u8, f102, 0x102);
    GT_MEMBER(u8, f104, 0x104);
    GT_MEMBER(u8, f106, 0x106);
};

GT_STRUCT(Object_08949B04, 0x8cde60f) {
    GT_STRUCT_BEGIN(Object_08949B04, 0x8cde60f)
    GT_MEMBER(Object_08949B04_record, f8CDE508, 0x8cde508);
};

GT_STRUCT(Object_08949C24, 0x268) {
    GT_STRUCT_BEGIN(Object_08949C24, 0x268)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float[24], f8, 0x8);
    GT_MEMBER(float, f68, 0x68);
    GT_MEMBER(Object_0894161C, f6C, 0x6c);
    GT_MEMBER(float[8], f78, 0x78);
    GT_MEMBER(float[8], f98, 0x98);
    GT_MEMBER(float, fB8, 0xb8);
    GT_MEMBER(Object_0894161C, fBC, 0xbc);
    GT_MEMBER(float[6], fC8, 0xc8);
    GT_MEMBER(float[6], fE0, 0xe0);
    GT_MEMBER(Object_0894161C, fF8, 0xf8);
    GT_MEMBER(float, f104, 0x104);
    GT_MEMBER(float[1], f130, 0x130);
    GT_MEMBER(float, f134, 0x134);
    GT_MEMBER(float, f164, 0x164);
    GT_MEMBER(float, f168, 0x168);
    GT_MEMBER(float, f16C, 0x16c);
    GT_MEMBER(Object_0894161C, f170, 0x170);
    GT_MEMBER(float, f17C, 0x17c);
    GT_MEMBER(Object_0894161C, f1AC, 0x1ac);
    GT_MEMBER(float[8], f1C4, 0x1c4);
    GT_MEMBER(float[16], f1E4, 0x1e4);
    GT_MEMBER(Object_0894161C, f224, 0x224);
    GT_MEMBER(float[4], f230, 0x230);
    GT_MEMBER(float[4], f240, 0x240);
    GT_MEMBER(u8, f250, 0x250);
    GT_MEMBER(u8, f251, 0x251);
    GT_MEMBER(u8, f253, 0x253);
    GT_MEMBER(float, f254, 0x254);
    GT_MEMBER(float, f258, 0x258);
    GT_MEMBER(float, f25C, 0x25c);
    GT_MEMBER(float, f260, 0x260);
    GT_MEMBER(float, f264, 0x264);
};

GT_STRUCT(Object_0894CA04_1, 0xa4) {
    GT_STRUCT_BEGIN(Object_0894CA04_1, 0xa4)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u16, f8, 0x8);
    GT_MEMBER(u16, fA, 0xa);
    GT_MEMBER(u16, fC, 0xc);
    GT_MEMBER(u16[1], fE, 0xe);
    GT_MEMBER(u16, f10, 0x10);
    GT_MEMBER(float[24], f40, 0x40);
    GT_MEMBER(float[1], fA0, 0xa0);
};

GT_STRUCT(Object_0894CA04_truncated, 0x0) {
    GT_STRUCT_BEGIN(Object_0894CA04_truncated, 0x0)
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

GT_STRUCT(Object_0894CCC4, 0xe4) {
    GT_STRUCT_BEGIN(Object_0894CCC4, 0xe4)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_0894CE2C_array>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(Object_0895E63C, f64, 0x64);
    GT_MEMBER(u32, fDC, 0xdc);
    GT_MEMBER(u8, fE0, 0xe0);
};

GT_STRUCT(Object_0894CD28, 0xc) {
    GT_STRUCT_BEGIN(Object_0894CD28, 0xc)
    GT_MEMBER(Ptr<Object_0894CD28_element>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089545BC, 0x38) {
    GT_STRUCT_BEGIN(Object_089545BC, 0x38)
    GT_MEMBER(u8[32], f0, 0x0);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u16, f28, 0x28);
    GT_MEMBER(u16, f2A, 0x2a);
    GT_MEMBER(u8, f2F, 0x2f);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_0894CD28_element, 0x2100) {
    GT_STRUCT_BEGIN(Object_0894CD28_element, 0x2100)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_089582F8, f19B0, 0x19b0);
    GT_MEMBER(Object_089545BC[4], f1E70, 0x1e70);
    GT_MEMBER(Object_08949AC4, f2000, 0x2000);
};

GT_STRUCT(Object_0894CD28_block, 0x2108) {
    GT_STRUCT_BEGIN(Object_0894CD28_block, 0x2108)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_0894CD28_element, f8, 0x8);
};

GT_STRUCT(Object_0894CE2C_array, 0x2100) {
    GT_STRUCT_BEGIN(Object_0894CE2C_array, 0x2100)
    GT_MEMBER(Ptr<u32>, f0, 0x0);
};

GT_STRUCT(WheelContact, 0x38) {
    GT_STRUCT_BEGIN(WheelContact, 0x38)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(u8, f2C, 0x2c);
    GT_MEMBER(u8, f2D, 0x2d);
    GT_MEMBER(u8, f2E, 0x2e);
    GT_MEMBER(u8, f2F, 0x2f);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_089554A8_result, 0x24) {
    GT_STRUCT_BEGIN(Object_089554A8_result, 0x24)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(u8, f20, 0x20);
    GT_MEMBER(u8, f21, 0x21);
};

GT_STRUCT(Object_0894CFD8_result, 0xb0) {
    GT_STRUCT_BEGIN(Object_0894CFD8_result, 0xb0)
    GT_MEMBER(u32[2], f0, 0x0);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32[3], f14, 0x14);
    GT_MEMBER(Object_089554A8_result[4], f20, 0x20);
};

GT_STRUCT(Object_08959704_2, 0x34) {
    GT_STRUCT_BEGIN(Object_08959704_2, 0x34)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, f7, 0x7);
    GT_MEMBER(float[2], f8, 0x8);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float[2], f14, 0x14);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(u16[2], f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_089593B8, 0xd4) {
    GT_STRUCT_BEGIN(Object_089593B8, 0xd4)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08959704_2, f4, 0x4);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(Object_08959704_2, f3C, 0x3c);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(u8, f74, 0x74);
    GT_MEMBER(u8, f75, 0x75);
    GT_MEMBER(u8, f76, 0x76);
    GT_MEMBER(u8, f77, 0x77);
    GT_MEMBER(u8, f78, 0x78);
    GT_MEMBER(float[3], f7C, 0x7c);
    GT_MEMBER(float[3], f8C, 0x8c);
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
};

GT_STRUCT(Object_0894CF40_result, 0x2100) {
    GT_STRUCT_BEGIN(Object_0894CF40_result, 0x2100)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(CarRecord, fC, 0xc);
    GT_MEMBER(CarState, f14E0, 0x14e0);
    GT_MEMBER(WheelContact, f1E70, 0x1e70);
    GT_MEMBER(Object_0894CFD8_result, f1F50, 0x1f50);
    GT_MEMBER(Object_08949AC4, f2000, 0x2000);
    GT_MEMBER(Car, f2010, 0x2010);
    GT_MEMBER(Object_089593B8, f2028, 0x2028);
};

GT_STRUCT(Object_0894D040, 0xd) {
    GT_STRUCT_BEGIN(Object_0894D040, 0xd)
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_0894D084, 0xe0) {
    GT_STRUCT_BEGIN(Object_0894D084, 0xe0)
    GT_MEMBER(u32, fDC, 0xdc);
};

GT_STRUCT(Object_0894D484_3, 0x8) {
    GT_STRUCT_BEGIN(Object_0894D484_3, 0x8)
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_0894D6D0_entry, 0x30) {
    GT_STRUCT_BEGIN(Object_0894D6D0_entry, 0x30)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_0894D6D0_record, 0x38) {
    GT_STRUCT_BEGIN(Object_0894D6D0_record, 0x38)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_0894DB6C_source, 0x30) {
    GT_STRUCT_BEGIN(Object_0894DB6C_source, 0x30)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_0894DB6C_target, 0x30) {
    GT_STRUCT_BEGIN(Object_0894DB6C_target, 0x30)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_0894DD9C_active, 0x4) {
    GT_STRUCT_BEGIN(Object_0894DD9C_active, 0x4)
    GT_MEMBER(Ptr<Object_0894DD9C_active_0>, f0, 0x0);
};

GT_STRUCT(Object_0894DD9C_active_0, 0x34) {
    GT_STRUCT_BEGIN(Object_0894DD9C_active_0, 0x34)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_0894DD9C_record, 0x3c) {
    GT_STRUCT_BEGIN(Object_0894DD9C_record, 0x3c)
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
};

GT_STRUCT(Object_0894E678_base, 0x13b) {
    GT_STRUCT_BEGIN(Object_0894E678_base, 0x13b)
    GT_MEMBER(u8, f139, 0x139);
    GT_MEMBER(u8, f13A, 0x13a);
};

GT_STRUCT(Object_0894E678_state, 0x8) {
    GT_STRUCT_BEGIN(Object_0894E678_state, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0894E9C0_entry, 0x1c) {
    GT_STRUCT_BEGIN(Object_0894E9C0_entry, 0x1c)
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f18, 0x18);
};

GT_STRUCT(Object_0894E9C0_pair_value, 0x8cf2f28) {
    GT_STRUCT_BEGIN(Object_0894E9C0_pair_value, 0x8cf2f28)
    GT_MEMBER(Object_0894E9C0_entry, f8CF2F0C, 0x8cf2f0c);
};

GT_STRUCT(Object_0894F438_table, 0x1c2) {
    GT_STRUCT_BEGIN(Object_0894F438_table, 0x1c2)
    GT_MEMBER(u8, f1B8, 0x1b8);
    GT_MEMBER(u8, f1BB, 0x1bb);
    GT_MEMBER(u8, f1BE, 0x1be);
    GT_MEMBER(u8, f1C1, 0x1c1);
};

GT_STRUCT(Object_0895064C_index, 0x8cde0a1) {
    GT_STRUCT_BEGIN(Object_0895064C_index, 0x8cde0a1)
    GT_MEMBER(s8[1], f8CDE0A0, 0x8cde0a0);
};

GT_STRUCT(Object_089506D8, 0x16a) {
    GT_STRUCT_BEGIN(Object_089506D8, 0x16a)
    GT_MEMBER(u8[2], f168, 0x168);
};

GT_STRUCT(Object_089506D8_value, 0x8cde0a1) {
    GT_STRUCT_BEGIN(Object_089506D8_value, 0x8cde0a1)
    GT_MEMBER(u8, f8CDE0A0, 0x8cde0a0);
};

GT_STRUCT(Object_08950714_1, 0x2) {
    GT_STRUCT_BEGIN(Object_08950714_1, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_0895077C_2, 0xd0) {
    GT_STRUCT_BEGIN(Object_0895077C_2, 0xd0)
    GT_MEMBER(u16, fCE, 0xce);
};

GT_STRUCT(Object_089511BC, 0x84) {
    GT_STRUCT_BEGIN(Object_089511BC, 0x84)
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u16[7], f36, 0x36);
    GT_MEMBER(u16[30], f44, 0x44);
    GT_MEMBER(float[1], f80, 0x80);
};

GT_STRUCT(Object_089511BC_1, 0xce) {
    GT_STRUCT_BEGIN(Object_089511BC_1, 0xce)
    GT_MEMBER(u16, fCC, 0xcc);
};

GT_STRUCT(Object_089511BC_2, 0x58) {
    GT_STRUCT_BEGIN(Object_089511BC_2, 0x58)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u16[10], f4, 0x4);
    GT_MEMBER(u16[10], f18, 0x18);
    GT_MEMBER(float[10], f2C, 0x2c);
    GT_MEMBER(float[1], f54, 0x54);
};

GT_STRUCT(Object_089514A4_entry, 0x1e5) {
    GT_STRUCT_BEGIN(Object_089514A4_entry, 0x1e5)
    GT_MEMBER(u8, f1C8, 0x1c8);
    GT_MEMBER(u8, f1CA, 0x1ca);
    GT_MEMBER(u8, f1CC, 0x1cc);
    GT_MEMBER(s8, f1E2, 0x1e2);
    GT_MEMBER(u8, f1E4, 0x1e4);
};

GT_STRUCT(Object_089515C4_six, 0x8cde0e5) {
    GT_STRUCT_BEGIN(Object_089515C4_six, 0x8cde0e5)
    GT_MEMBER(u8, f8CDE0E0, 0x8cde0e0);
    GT_MEMBER(u8, f8CDE0E4, 0x8cde0e4);
};

GT_STRUCT(Object_08951904, 0x4) {
    GT_STRUCT_BEGIN(Object_08951904, 0x4)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_0895190C, 0x4) {
    GT_STRUCT_BEGIN(Object_0895190C, 0x4)
    GT_MEMBER(u16, f2, 0x2);
};

GT_STRUCT(Object_08951944, 0x110) {
    GT_STRUCT_BEGIN(Object_08951944, 0x110)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(float[1], f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(u8, f40, 0x40);
    GT_MEMBER(float, f44, 0x44);
    GT_MEMBER(float, f48, 0x48);
    GT_MEMBER(float, f4C, 0x4c);
    GT_MEMBER(u8, f50, 0x50);
    GT_MEMBER(float, f54, 0x54);
    GT_MEMBER(float, f58, 0x58);
    GT_MEMBER(float, f5C, 0x5c);
    GT_MEMBER(float, f60, 0x60);
    GT_MEMBER(u8, f64, 0x64);
    GT_MEMBER(float, f68, 0x68);
    GT_MEMBER(float, f6C, 0x6c);
    GT_MEMBER(float[2], f70, 0x70);
    GT_MEMBER(float[2], f78, 0x78);
    GT_MEMBER(float[2], f80, 0x80);
    GT_MEMBER(float[2], f88, 0x88);
    GT_MEMBER(float[2], f90, 0x90);
    GT_MEMBER(float[2], f98, 0x98);
    GT_MEMBER(u32, fA0, 0xa0);
    GT_MEMBER(float, fA4, 0xa4);
    GT_MEMBER(u8, fA8, 0xa8);
    GT_MEMBER(u8, fA9, 0xa9);
    GT_MEMBER(u8[2], fFC, 0xfc);
    GT_MEMBER(float[2], f100, 0x100);
    GT_MEMBER(float[2], f108, 0x108);
};

GT_STRUCT(Object_08951944_1, 0x54) {
    GT_STRUCT_BEGIN(Object_08951944_1, 0x54)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u8[3], f6, 0x6);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u8, fA, 0xa);
    GT_MEMBER(u8, fB, 0xb);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(u8, fD, 0xd);
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8, f11, 0x11);
    GT_MEMBER(u8, f2E, 0x2e);
    GT_MEMBER(u8, f2F, 0x2f);
    GT_MEMBER(u8, f30, 0x30);
    GT_MEMBER(u8, f31, 0x31);
    GT_MEMBER(u8, f32, 0x32);
    GT_MEMBER(u8, f33, 0x33);
    GT_MEMBER(u8, f34, 0x34);
    GT_MEMBER(u8, f35, 0x35);
    GT_MEMBER(u8, f3A, 0x3a);
    GT_MEMBER(u8, f3B, 0x3b);
    GT_MEMBER(s16[2], f3C, 0x3c);
    GT_MEMBER(s16[2], f40, 0x40);
    GT_MEMBER(s16[2], f44, 0x44);
    GT_MEMBER(s16[2], f48, 0x48);
    GT_MEMBER(s16[2], f4C, 0x4c);
    GT_MEMBER(s16[2], f50, 0x50);
};

GT_STRUCT(Object_08951944_source, 0x2b) {
    GT_STRUCT_BEGIN(Object_08951944_source, 0x2b)
    GT_MEMBER(u8, f28, 0x28);
    GT_MEMBER(u8, f2A, 0x2a);
};

GT_STRUCT(Object_089525C0, 0xc) {
    GT_STRUCT_BEGIN(Object_089525C0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089525E0, 0xc) {
    GT_STRUCT_BEGIN(Object_089525E0, 0xc)
    GT_MEMBER(Ptr<Object_089525E0_object>, f8, 0x8);
};

GT_STRUCT(Object_089525E0_object, 0x6) {
    GT_STRUCT_BEGIN(Object_089525E0_object, 0x6)
    GT_MEMBER(s8, f5, 0x5);
};

GT_STRUCT(Object_08952A5C_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08952A5C_1, 0x14)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08952B68_params, 0x100) {
    GT_STRUCT_BEGIN(Object_08952B68_params, 0x100)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(float[2], f4, 0x4);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(u8, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(float, f2C, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(u8, f40, 0x40);
    GT_MEMBER(float, f44, 0x44);
    GT_MEMBER(float, f48, 0x48);
    GT_MEMBER(float, f4C, 0x4c);
    GT_MEMBER(u8, f50, 0x50);
    GT_MEMBER(float, f54, 0x54);
    GT_MEMBER(float, f58, 0x58);
    GT_MEMBER(float, f5C, 0x5c);
    GT_MEMBER(float, f60, 0x60);
    GT_MEMBER(u8, f64, 0x64);
    GT_MEMBER(float, f68, 0x68);
    GT_MEMBER(float, f6C, 0x6c);
    GT_MEMBER(u32, fA0, 0xa0);
    GT_MEMBER(float, fA4, 0xa4);
    GT_MEMBER(u8, fA8, 0xa8);
    GT_MEMBER(u8, fA9, 0xa9);
    GT_MEMBER(u8[1], fFC, 0xfc);
};

GT_STRUCT(Object_08952B68_row, 0x10c) {
    GT_STRUCT_BEGIN(Object_08952B68_row, 0x10c)
    GT_MEMBER(float, fAC, 0xac);
    GT_MEMBER(float, fB4, 0xb4);
    GT_MEMBER(float, fBC, 0xbc);
    GT_MEMBER(float, fC4, 0xc4);
    GT_MEMBER(float, fCC, 0xcc);
    GT_MEMBER(float, fD4, 0xd4);
    GT_MEMBER(float, fDC, 0xdc);
    GT_MEMBER(float, fE4, 0xe4);
    GT_MEMBER(float, fEC, 0xec);
    GT_MEMBER(float, fF4, 0xf4);
    GT_MEMBER(float, f100, 0x100);
    GT_MEMBER(float, f108, 0x108);
};

GT_STRUCT(Object_08954560, 0x38) {
    GT_STRUCT_BEGIN(Object_08954560, 0x38)
    GT_MEMBER(u8[32], f0, 0x0);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u16, f28, 0x28);
    GT_MEMBER(u16, f2A, 0x2a);
    GT_MEMBER(u8, f2F, 0x2f);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_08954688_1, 0x8cde131) {
    GT_STRUCT_BEGIN(Object_08954688_1, 0x8cde131)
    GT_MEMBER(u8, f8CDE130, 0x8cde130);
};

GT_STRUCT(Object_08954898_in, 0x8) {
    GT_STRUCT_BEGIN(Object_08954898_in, 0x8)
    GT_MEMBER(u8[1], f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
};

GT_STRUCT(Object_08954AEC_row, 0x1c) {
    GT_STRUCT_BEGIN(Object_08954AEC_row, 0x1c)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08954AEC_table, 0x74) {
    GT_STRUCT_BEGIN(Object_08954AEC_table, 0x74)
    GT_MEMBER(Object_08954AEC_row[2], f0, 0x0);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float, f70, 0x70);
};

GT_STRUCT(Object_08954E5C, 0x10) {
    GT_STRUCT_BEGIN(Object_08954E5C, 0x10)
    GT_MEMBER(Ptr<Object_08954E5C_object>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08957930_table>, fC, 0xc);
};

GT_STRUCT(Object_08954E5C_object, 0x784) {
    GT_STRUCT_BEGIN(Object_08954E5C_object, 0x784)
    GT_MEMBER(float[1], f610, 0x610);
    GT_MEMBER(float, f614, 0x614);
    GT_MEMBER(float, f77C, 0x77c);
    GT_MEMBER(float, f780, 0x780);
};

GT_STRUCT(Object_08954E80_row, 0xdc) {
    GT_STRUCT_BEGIN(Object_08954E80_row, 0xdc)
    GT_MEMBER(float, fBC, 0xbc);
    GT_MEMBER(float, fCC, 0xcc);
    GT_MEMBER(float, fD8, 0xd8);
};

GT_STRUCT(Object_08954F2C_table, 0xfc) {
    GT_STRUCT_BEGIN(Object_08954F2C_table, 0xfc)
    GT_MEMBER(u8, fF8, 0xf8);
    GT_MEMBER(u8, fF9, 0xf9);
    GT_MEMBER(u8, fFA, 0xfa);
    GT_MEMBER(u8, fFB, 0xfb);
};

GT_STRUCT(Object_089551E0, 0x18) {
    GT_STRUCT_BEGIN(Object_089551E0, 0x18)
    GT_MEMBER(Ptr<Object_089551E0_14>, f14, 0x14);
};

GT_STRUCT(Object_089551E0_1, 0xc) {
    GT_STRUCT_BEGIN(Object_089551E0_1, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089551E0_v, 0xc) {
    GT_STRUCT_BEGIN(Object_089551E0_v, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089551E0_14, 0x20) {
    GT_STRUCT_BEGIN(Object_089551E0_14, 0x20)
    GT_MEMBER(Object_089551E0_v, f14, 0x14);
};

GT_STRUCT(Object_08955208, 0x10) {
    GT_STRUCT_BEGIN(Object_08955208, 0x10)
    GT_MEMBER(Ptr<Object_08955208_object>, fC, 0xc);
};

GT_STRUCT(Object_08955208_object, 0x270) {
    GT_STRUCT_BEGIN(Object_08955208_object, 0x270)
    GT_MEMBER(float, f26C, 0x26c);
};

GT_STRUCT(Object_0895523C, 0x10) {
    GT_STRUCT_BEGIN(Object_0895523C, 0x10)
    GT_MEMBER(Ptr<float>, fC, 0xc);
};

GT_STRUCT(Object_08955248, 0x10) {
    GT_STRUCT_BEGIN(Object_08955248, 0x10)
    GT_MEMBER(Ptr<Object_08955248_object>, fC, 0xc);
};

GT_STRUCT(Object_08955248_object, 0x8) {
    GT_STRUCT_BEGIN(Object_08955248_object, 0x8)
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08955254, 0x10) {
    GT_STRUCT_BEGIN(Object_08955254, 0x10)
    GT_MEMBER(Ptr<Object_08955254_object>, fC, 0xc);
};

GT_STRUCT(Object_08955254_object, 0xc) {
    GT_STRUCT_BEGIN(Object_08955254_object, 0xc)
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_08955260, 0x10) {
    GT_STRUCT_BEGIN(Object_08955260, 0x10)
    GT_MEMBER(Ptr<Object_08955260_object>, fC, 0xc);
};

GT_STRUCT(Object_08955260_object, 0x6c) {
    GT_STRUCT_BEGIN(Object_08955260_object, 0x6c)
    GT_MEMBER(float, f68, 0x68);
};

GT_STRUCT(Object_0895526C, 0x10) {
    GT_STRUCT_BEGIN(Object_0895526C, 0x10)
    GT_MEMBER(Ptr<Object_0895526C_object>, fC, 0xc);
};

GT_STRUCT(Object_0895526C_object, 0x144) {
    GT_STRUCT_BEGIN(Object_0895526C_object, 0x144)
    GT_MEMBER(float, f140, 0x140);
};

GT_STRUCT(Object_08955278, 0x10) {
    GT_STRUCT_BEGIN(Object_08955278, 0x10)
    GT_MEMBER(Ptr<Object_08955278_C>, fC, 0xc);
};

GT_STRUCT(Object_08955278_C, 0x148) {
    GT_STRUCT_BEGIN(Object_08955278_C, 0x148)
    GT_MEMBER(float, f144, 0x144);
};

GT_STRUCT(Object_08955284, 0x10) {
    GT_STRUCT_BEGIN(Object_08955284, 0x10)
    GT_MEMBER(Ptr<Object_08955284_object>, fC, 0xc);
};

GT_STRUCT(Object_08955284_object, 0x14c) {
    GT_STRUCT_BEGIN(Object_08955284_object, 0x14c)
    GT_MEMBER(float, f148, 0x148);
};

GT_STRUCT(Object_08955290, 0x10) {
    GT_STRUCT_BEGIN(Object_08955290, 0x10)
    GT_MEMBER(Ptr<Object_08955290_object>, fC, 0xc);
};

GT_STRUCT(Object_08955290_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08955290_1, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08955290_object, 0x78) {
    GT_STRUCT_BEGIN(Object_08955290_object, 0x78)
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(u32, f74, 0x74);
};

GT_STRUCT(Object_089552B4, 0x10) {
    GT_STRUCT_BEGIN(Object_089552B4, 0x10)
    GT_MEMBER(Ptr<Object_089552B4_q>, fC, 0xc);
};

GT_STRUCT(Object_089552B4_q, 0x74) {
    GT_STRUCT_BEGIN(Object_089552B4_q, 0x74)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f70, 0x70);
};

GT_STRUCT(Object_089552C8, 0x10) {
    GT_STRUCT_BEGIN(Object_089552C8, 0x10)
    GT_MEMBER(Ptr<Object_089552C8_q>, fC, 0xc);
};

GT_STRUCT(Object_089552C8_q, 0x74) {
    GT_STRUCT_BEGIN(Object_089552C8_q, 0x74)
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f70, 0x70);
};

GT_STRUCT(Object_089552DC, 0x10) {
    GT_STRUCT_BEGIN(Object_089552DC, 0x10)
    GT_MEMBER(Ptr<Object_089552DC_object>, fC, 0xc);
};

GT_STRUCT(Object_089552DC_object, 0xc) {
    GT_STRUCT_BEGIN(Object_089552DC_object, 0xc)
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_089552E8, 0x10) {
    GT_STRUCT_BEGIN(Object_089552E8, 0x10)
    GT_MEMBER(Ptr<Object_089552E8_object>, fC, 0xc);
};

GT_STRUCT(Object_089552E8_object, 0x10) {
    GT_STRUCT_BEGIN(Object_089552E8_object, 0x10)
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_08955324, 0xc) {
    GT_STRUCT_BEGIN(Object_08955324, 0xc)
    GT_MEMBER(Ptr<Object_08955324_object>, f8, 0x8);
};

GT_STRUCT(Object_08955324_object, 0x698) {
    GT_STRUCT_BEGIN(Object_08955324_object, 0x698)
    GT_MEMBER(u32, f690, 0x690);
    GT_MEMBER(u32, f694, 0x694);
};

GT_STRUCT(Object_08955334, 0xc) {
    GT_STRUCT_BEGIN(Object_08955334, 0xc)
    GT_MEMBER(Ptr<Object_08955334_object>, f8, 0x8);
};

GT_STRUCT(Object_08955334_object, 0x718) {
    GT_STRUCT_BEGIN(Object_08955334_object, 0x718)
    GT_MEMBER(float, f714, 0x714);
};

GT_STRUCT(Object_08955340, 0xc) {
    GT_STRUCT_BEGIN(Object_08955340, 0xc)
    GT_MEMBER(Ptr<Object_08955340_8>, f8, 0x8);
};

GT_STRUCT(Object_08955340_8, 0x71c) {
    GT_STRUCT_BEGIN(Object_08955340_8, 0x71c)
    GT_MEMBER(float, f718, 0x718);
};

GT_STRUCT(Object_08955358, 0xc) {
    GT_STRUCT_BEGIN(Object_08955358, 0xc)
    GT_MEMBER(Ptr<Object_08955358_8>, f8, 0x8);
};

GT_STRUCT(Object_08955358_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08955358_1, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08955358_result, 0xc) {
    GT_STRUCT_BEGIN(Object_08955358_result, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08955358_8, 0x6d8) {
    GT_STRUCT_BEGIN(Object_08955358_8, 0x6d8)
    GT_MEMBER(Object_08955358_result, f6CC, 0x6cc);
};

GT_STRUCT(Object_08955390, 0xc) {
    GT_STRUCT_BEGIN(Object_08955390, 0xc)
    GT_MEMBER(Ptr<Object_08955390_inner>, f8, 0x8);
};

GT_STRUCT(Object_08955390_inner, 0x69e) {
    GT_STRUCT_BEGIN(Object_08955390_inner, 0x69e)
    GT_MEMBER(u8, f69D, 0x69d);
};

GT_STRUCT(Object_0895539C, 0xc) {
    GT_STRUCT_BEGIN(Object_0895539C, 0xc)
    GT_MEMBER(Ptr<Object_0895539C_inner>, f8, 0x8);
};

GT_STRUCT(Object_0895539C_inner, 0x69f) {
    GT_STRUCT_BEGIN(Object_0895539C_inner, 0x69f)
    GT_MEMBER(u8, f69E, 0x69e);
};

GT_STRUCT(Object_089553A8, 0x10) {
    GT_STRUCT_BEGIN(Object_089553A8, 0x10)
    GT_MEMBER(Ptr<Object_089553A8_inner>, f8, 0x8);
    GT_MEMBER(Ptr<Object_089553A8_C>, fC, 0xc);
};

GT_STRUCT(Object_089553A8_C, 0x360) {
    GT_STRUCT_BEGIN(Object_089553A8_C, 0x360)
    GT_MEMBER(Object_0893EB08, f270, 0x270);
};

GT_STRUCT(Object_089553A8_inner, 0x733) {
    GT_STRUCT_BEGIN(Object_089553A8_inner, 0x733)
    GT_MEMBER(u8, f732, 0x732);
};

GT_STRUCT(Object_08955428, 0x10) {
    GT_STRUCT_BEGIN(Object_08955428, 0x10)
    GT_MEMBER(Ptr<Object_08955428_owner>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08955428_other>, fC, 0xc);
};

GT_STRUCT(Object_08955428_other, 0x2a8) {
    GT_STRUCT_BEGIN(Object_08955428_other, 0x2a8)
    GT_MEMBER(u16, f2A6, 0x2a6);
};

GT_STRUCT(Object_08955428_owner, 0x590) {
    GT_STRUCT_BEGIN(Object_08955428_owner, 0x590)
    GT_MEMBER(u8, f579, 0x579);
    GT_MEMBER(s16, f58E, 0x58e);
};

GT_STRUCT(Object_089554C8, 0x10) {
    GT_STRUCT_BEGIN(Object_089554C8, 0x10)
    GT_MEMBER(Ptr<Object_089554C8_8>, f8, 0x8);
    GT_MEMBER(Ptr<Object_089554C8_C>, fC, 0xc);
};

GT_STRUCT(Object_089554C8_8, 0x5f9) {
    GT_STRUCT_BEGIN(Object_089554C8_8, 0x5f9)
    GT_MEMBER(u8, f5F8, 0x5f8);
};

GT_STRUCT(Object_089554C8_C, 0x360) {
    GT_STRUCT_BEGIN(Object_089554C8_C, 0x360)
    GT_MEMBER(Object_0893EB08, f270, 0x270);
};

GT_STRUCT(Object_08955540, 0x10) {
    GT_STRUCT_BEGIN(Object_08955540, 0x10)
    GT_MEMBER(Ptr<Object_08955540_8>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08955540_C>, fC, 0xc);
};

GT_STRUCT(Object_08955540_8, 0x733) {
    GT_STRUCT_BEGIN(Object_08955540_8, 0x733)
    GT_MEMBER(u8, f732, 0x732);
};

GT_STRUCT(Object_08955540_C, 0x360) {
    GT_STRUCT_BEGIN(Object_08955540_C, 0x360)
    GT_MEMBER(Object_0893EB08, f270, 0x270);
};

GT_STRUCT(Object_08955730, 0xc) {
    GT_STRUCT_BEGIN(Object_08955730, 0xc)
    GT_MEMBER(Ptr<Object_08955730_member>, f8, 0x8);
};

GT_STRUCT(Object_08955730_member, 0x4) {
    GT_STRUCT_BEGIN(Object_08955730_member, 0x4)
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(s8, f3, 0x3);
};

GT_STRUCT(Object_08955774, 0xc) {
    GT_STRUCT_BEGIN(Object_08955774, 0xc)
    GT_MEMBER(Ptr<Object_08955774_q>, f8, 0x8);
};

GT_STRUCT(Object_08955774_q, 0x74e) {
    GT_STRUCT_BEGIN(Object_08955774_q, 0x74e)
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(s16, f74C, 0x74c);
};

GT_STRUCT(Object_0895579C, 0xc) {
    GT_STRUCT_BEGIN(Object_0895579C, 0xc)
    GT_MEMBER(Ptr<Object_0895579C_owner>, f8, 0x8);
};

GT_STRUCT(Object_0895579C_owner, 0x74c) {
    GT_STRUCT_BEGIN(Object_0895579C_owner, 0x74c)
    GT_MEMBER(u8, f74B, 0x74b);
};

GT_STRUCT(Object_089557E4, 0xc) {
    GT_STRUCT_BEGIN(Object_089557E4, 0xc)
    GT_MEMBER(Ptr<Object_089557E4_record>, f8, 0x8);
};

GT_STRUCT(Object_089557E4_record, 0x74e) {
    GT_STRUCT_BEGIN(Object_089557E4_record, 0x74e)
    GT_MEMBER(u8, f74B, 0x74b);
    GT_MEMBER(s16, f74C, 0x74c);
};

GT_STRUCT(Object_08955830, 0xc) {
    GT_STRUCT_BEGIN(Object_08955830, 0xc)
    GT_MEMBER(Ptr<Object_08955830_object>, f8, 0x8);
};

GT_STRUCT(Object_08955830_object, 0x710) {
    GT_STRUCT_BEGIN(Object_08955830_object, 0x710)
    GT_MEMBER(float, f700, 0x700);
    GT_MEMBER(float, f70C, 0x70c);
};

GT_STRUCT(Object_0895589C, 0xc) {
    GT_STRUCT_BEGIN(Object_0895589C, 0xc)
    GT_MEMBER(Ptr<Object_0895589C_object>, f8, 0x8);
};

GT_STRUCT(Object_0895589C_object, 0x540) {
    GT_STRUCT_BEGIN(Object_0895589C_object, 0x540)
    GT_MEMBER(float, f53C, 0x53c);
};

GT_STRUCT(Object_089558C8, 0xc) {
    GT_STRUCT_BEGIN(Object_089558C8, 0xc)
    GT_MEMBER(Ptr<Object_089558C8_owner>, f8, 0x8);
};

GT_STRUCT(Object_089558C8_owner, 0x75c) {
    GT_STRUCT_BEGIN(Object_089558C8_owner, 0x75c)
    GT_MEMBER(s8, f3, 0x3);
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(s16, f508, 0x508);
    GT_MEMBER(u8, f50C, 0x50c);
    GT_MEMBER(float, f758, 0x758);
};

GT_STRUCT(Object_08955978, 0xc) {
    GT_STRUCT_BEGIN(Object_08955978, 0xc)
    GT_MEMBER(Ptr<Object_08955978_object>, f8, 0x8);
};

GT_STRUCT(Object_08955978_object, 0x538) {
    GT_STRUCT_BEGIN(Object_08955978_object, 0x538)
    GT_MEMBER(float, f534, 0x534);
};

GT_STRUCT(Object_08955984, 0xc) {
    GT_STRUCT_BEGIN(Object_08955984, 0xc)
    GT_MEMBER(Ptr<Object_08955984_object>, f8, 0x8);
};

GT_STRUCT(Object_08955984_object, 0x5a8) {
    GT_STRUCT_BEGIN(Object_08955984_object, 0x5a8)
    GT_MEMBER(float, f5A4, 0x5a4);
};

GT_STRUCT(Object_089564F0, 0xc) {
    GT_STRUCT_BEGIN(Object_089564F0, 0xc)
    GT_MEMBER(Ptr<Object_089564F0_object>, f8, 0x8);
};

GT_STRUCT(Object_089564F0_object, 0x6c0) {
    GT_STRUCT_BEGIN(Object_089564F0_object, 0x6c0)
    GT_MEMBER(float, f6BC, 0x6bc);
};

GT_STRUCT(Object_089564FC, 0xc) {
    GT_STRUCT_BEGIN(Object_089564FC, 0xc)
    GT_MEMBER(Ptr<Object_089564FC_object>, f8, 0x8);
};

GT_STRUCT(Object_089564FC_object, 0x724) {
    GT_STRUCT_BEGIN(Object_089564FC_object, 0x724)
    GT_MEMBER(float, f720, 0x720);
};

GT_STRUCT(Object_08956508, 0xc) {
    GT_STRUCT_BEGIN(Object_08956508, 0xc)
    GT_MEMBER(Ptr<Object_08956508_record>, f8, 0x8);
};

GT_STRUCT(Object_08956508_record, 0xf) {
    GT_STRUCT_BEGIN(Object_08956508_record, 0xf)
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(u8, fE, 0xe);
};

GT_STRUCT(Object_08956530, 0xc) {
    GT_STRUCT_BEGIN(Object_08956530, 0xc)
    GT_MEMBER(Ptr<Object_08956530_8>, f8, 0x8);
};

GT_STRUCT(Object_08956530_8, 0x3) {
    GT_STRUCT_BEGIN(Object_08956530_8, 0x3)
    GT_MEMBER(u8, f2, 0x2);
};

GT_STRUCT(Object_08956740, 0x10) {
    GT_STRUCT_BEGIN(Object_08956740, 0x10)
    GT_MEMBER(Ptr<Object_08956740_table>, fC, 0xc);
};

GT_STRUCT(Object_08956740_table, 0x334) {
    GT_STRUCT_BEGIN(Object_08956740_table, 0x334)
    GT_MEMBER(float[1], f330, 0x330);
};

GT_STRUCT(Object_08956E6C, 0x10) {
    GT_STRUCT_BEGIN(Object_08956E6C, 0x10)
    GT_MEMBER(Ptr<Object_08956E6C_table>, fC, 0xc);
};

GT_STRUCT(Object_08956E6C_table, 0x31c) {
    GT_STRUCT_BEGIN(Object_08956E6C_table, 0x31c)
    GT_MEMBER(float[1], f318, 0x318);
};

GT_STRUCT(Object_08956E84, 0x10) {
    GT_STRUCT_BEGIN(Object_08956E84, 0x10)
    GT_MEMBER(Ptr<Object_08956E84_table>, fC, 0xc);
};

GT_STRUCT(Object_08956E84_table, 0x32c) {
    GT_STRUCT_BEGIN(Object_08956E84_table, 0x32c)
    GT_MEMBER(float[1], f328, 0x328);
};

GT_STRUCT(Object_08956E9C, 0xc) {
    GT_STRUCT_BEGIN(Object_08956E9C, 0xc)
    GT_MEMBER(Ptr<Object_08956E9C_0>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08956E9C_state>, f8, 0x8);
};

GT_STRUCT(Object_08956E9C_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08956E9C_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08956E9C_state, 0x74e) {
    GT_STRUCT_BEGIN(Object_08956E9C_state, 0x74e)
    GT_MEMBER(u8, f74B, 0x74b);
    GT_MEMBER(s16, f74C, 0x74c);
};

GT_STRUCT(Object_08957044_entry, 0x2) {
    GT_STRUCT_BEGIN(Object_08957044_entry, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_0895711C, 0x10) {
    GT_STRUCT_BEGIN(Object_0895711C, 0x10)
    GT_MEMBER(Ptr<Object_0895711C_q>, f8, 0x8);
    GT_MEMBER(Ptr<Object_0895711C_C>, fC, 0xc);
};

GT_STRUCT(Object_0895711C_C, 0x147c) {
    GT_STRUCT_BEGIN(Object_0895711C_C, 0x147c)
    GT_MEMBER(float, f1478, 0x1478);
};

GT_STRUCT(Object_0895711C_q, 0x738) {
    GT_STRUCT_BEGIN(Object_0895711C_q, 0x738)
    GT_MEMBER(s8, f737, 0x737);
};

GT_STRUCT(Object_089571E0_table, 0x7) {
    GT_STRUCT_BEGIN(Object_089571E0_table, 0x7)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u8, f6, 0x6);
};

GT_STRUCT(Object_089572C4_params, 0xc) {
    GT_STRUCT_BEGIN(Object_089572C4_params, 0xc)
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_08957478_offset, 0x8cde1ad) {
    GT_STRUCT_BEGIN(Object_08957478_offset, 0x8cde1ad)
    GT_MEMBER(u8[8], f8CDE1A4, 0x8cde1a4);
    GT_MEMBER(u8[1], f8CDE1AC, 0x8cde1ac);
};

GT_STRUCT(Object_08957924, 0x120) {
    GT_STRUCT_BEGIN(Object_08957924, 0x120)
    GT_MEMBER(u8, f11D, 0x11d);
    GT_MEMBER(u16, f11E, 0x11e);
};

GT_STRUCT(Object_08957930_table, 0x1410) {
    GT_STRUCT_BEGIN(Object_08957930_table, 0x1410)
    GT_MEMBER(u8, f52, 0x52);
    GT_MEMBER(u8, f140F, 0x140f);
};

GT_STRUCT(Object_08958354_source, 0x6) {
    GT_STRUCT_BEGIN(Object_08958354_source, 0x6)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
};

GT_STRUCT(Object_08958410_record, 0x18) {
    GT_STRUCT_BEGIN(Object_08958410_record, 0x18)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_089584F4_table, 0xc) {
    GT_STRUCT_BEGIN(Object_089584F4_table, 0xc)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_08958974_table, 0x70) {
    GT_STRUCT_BEGIN(Object_08958974_table, 0x70)
    GT_MEMBER(float, f50, 0x50);
    GT_MEMBER(float, f54, 0x54);
    GT_MEMBER(float, f58, 0x58);
    GT_MEMBER(float, f5C, 0x5c);
    GT_MEMBER(float, f60, 0x60);
    GT_MEMBER(float, f64, 0x64);
    GT_MEMBER(float, f68, 0x68);
    GT_MEMBER(float, f6C, 0x6c);
};

GT_STRUCT(Object_08958D50_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08958D50_object, 0x4)
    GT_MEMBER(Ptr<Object_089590A4_table>, f0, 0x0);
};

GT_STRUCT(Object_089590A4_table, 0xc) {
    GT_STRUCT_BEGIN(Object_089590A4_table, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_089592BC_3, 0x4) {
    GT_STRUCT_BEGIN(Object_089592BC_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089592BC_4, 0x4) {
    GT_STRUCT_BEGIN(Object_089592BC_4, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089594D8_base, 0x24) {
    GT_STRUCT_BEGIN(Object_089594D8_base, 0x24)
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u8, fB, 0xb);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8, f11, 0x11);
    GT_MEMBER(u8, f1C, 0x1c);
    GT_MEMBER(u8, f1D, 0x1d);
    GT_MEMBER(u8, f1E, 0x1e);
    GT_MEMBER(u8, f1F, 0x1f);
    GT_MEMBER(u8, f20, 0x20);
    GT_MEMBER(u8, f21, 0x21);
    GT_MEMBER(u8, f22, 0x22);
    GT_MEMBER(u8, f23, 0x23);
};

GT_STRUCT(Object_089594D8_i, 0x8cde221) {
    GT_STRUCT_BEGIN(Object_089594D8_i, 0x8cde221)
    GT_MEMBER(u8[8], f8CDE218, 0x8cde218);
    GT_MEMBER(u8[1], f8CDE220, 0x8cde220);
};

GT_STRUCT(Object_08959704_1, 0x34) {
    GT_STRUCT_BEGIN(Object_08959704_1, 0x34)
    GT_MEMBER(float[2], f8, 0x8);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float[2], f14, 0x14);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08959C9C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08959C9C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0895A2F8_base, 0x1408) {
    GT_STRUCT_BEGIN(Object_0895A2F8_base, 0x1408)
    GT_MEMBER(float, f13D8, 0x13d8);
    GT_MEMBER(float, f1404, 0x1404);
};

GT_STRUCT(Object_0895B8C4_table, 0x4c) {
    GT_STRUCT_BEGIN(Object_0895B8C4_table, 0x4c)
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(float, f44, 0x44);
    GT_MEMBER(float, f48, 0x48);
};

GT_STRUCT(Object_0895C394_kind, 0x8cf2f85) {
    GT_STRUCT_BEGIN(Object_0895C394_kind, 0x8cf2f85)
    GT_MEMBER(u8, f8CDE0C8, 0x8cde0c8);
    GT_MEMBER(u8, f8CDE0CC, 0x8cde0cc);
    GT_MEMBER(u8, f8CF2F84, 0x8cf2f84);
};

GT_STRUCT(Object_0895D7CC_entry_cursor, 0x15) {
    GT_STRUCT_BEGIN(Object_0895D7CC_entry_cursor, 0x15)
    GT_MEMBER(u8[1], f14, 0x14);
};

GT_STRUCT(Object_0895D7CC_record, 0xa0) {
    GT_STRUCT_BEGIN(Object_0895D7CC_record, 0xa0)
    GT_MEMBER(float, f90, 0x90);
    GT_MEMBER(float, f9C, 0x9c);
};

GT_STRUCT(Object_0895D7CC_scale_base, 0xd4) {
    GT_STRUCT_BEGIN(Object_0895D7CC_scale_base, 0xd4)
    GT_MEMBER(float[2], f1C, 0x1c);
    GT_MEMBER(float[2], f24, 0x24);
    GT_MEMBER(float[31], f2C, 0x2c);
    GT_MEMBER(float[10], fA8, 0xa8);
    GT_MEMBER(float[1], fD0, 0xd0);
};

GT_STRUCT(Object_0895DC78, 0xc) {
    GT_STRUCT_BEGIN(Object_0895DC78, 0xc)
    GT_MEMBER(Ptr<Object_0895DC78_member>, f8, 0x8);
};

GT_STRUCT(Object_0895DC78_member, 0x5) {
    GT_STRUCT_BEGIN(Object_0895DC78_member, 0x5)
    GT_MEMBER(u8, f4, 0x4);
};

GT_STRUCT(Object_0895DCB8_1, 0x0) {
    GT_STRUCT_BEGIN(Object_0895DCB8_1, 0x0)
};

GT_STRUCT(Object_0895E3F4_item, 0x0) {
    GT_STRUCT_BEGIN(Object_0895E3F4_item, 0x0)
};

GT_STRUCT(Object_0895E6A8_1, 0x9) {
    GT_STRUCT_BEGIN(Object_0895E6A8_1, 0x9)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, f7, 0x7);
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_0895E6A8_table, 0x110) {
    GT_STRUCT_BEGIN(Object_0895E6A8_table, 0x110)
    GT_MEMBER(u8, f10A, 0x10a);
    GT_MEMBER(u8, f10E, 0x10e);
    GT_MEMBER(u8, f10F, 0x10f);
};

GT_STRUCT(Object_0895EA38, 0x6c) {
    GT_STRUCT_BEGIN(Object_0895EA38, 0x6c)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f50, 0x50);
    GT_MEMBER(float, f54, 0x54);
    GT_MEMBER(float, f58, 0x58);
    GT_MEMBER(float, f5C, 0x5c);
    GT_MEMBER(float, f60, 0x60);
    GT_MEMBER(float, f64, 0x64);
    GT_MEMBER(u8, f68, 0x68);
    GT_MEMBER(u8, f69, 0x69);
};

GT_STRUCT(Object_0895EEF8, 0x60) {
    GT_STRUCT_BEGIN(Object_0895EEF8, 0x60)
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(Object_0894161C, f24, 0x24);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(float, f3C, 0x3c);
    GT_MEMBER(Object_0894161C, f40, 0x40);
    GT_MEMBER(float, f4C, 0x4c);
    GT_MEMBER(float, f50, 0x50);
    GT_MEMBER(Object_0894161C, f54, 0x54);
};

GT_STRUCT(Object_0895EEF8_1, 0xc) {
    GT_STRUCT_BEGIN(Object_0895EEF8_1, 0xc)
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(s16, f4, 0x4);
    GT_MEMBER(s16, f6, 0x6);
    GT_MEMBER(u8, f8, 0x8);
    GT_MEMBER(u8, f9, 0x9);
    GT_MEMBER(u8, fA, 0xa);
    GT_MEMBER(u8, fB, 0xb);
};

GT_STRUCT(World, 0x3b4) {
    GT_STRUCT_BEGIN(World, 0x3b4)
    GT_MEMBER(Ptr<Object_0894CF40_result>, f4, 0x4);
    GT_MEMBER(Ptr<Car>, f8, 0x8);
    GT_MEMBER(u8, fC, 0xc);
    GT_MEMBER(Ptr<Object_0894DD9C_active>, f10, 0x10);
    GT_MEMBER(Ptr<Object_0894106C_listener>, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(Ptr<Object_08958D50_object>, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32[1], f2C, 0x2c);
    GT_MEMBER(u32[11], f30, 0x30);
    GT_MEMBER(u32, f5C, 0x5c);
    GT_MEMBER(Object_0895EA38, f64, 0x64);
    GT_MEMBER(u32, fDC, 0xdc);
    GT_MEMBER(Object_0893D188_surfaces, fE4, 0xe4);
    GT_MEMBER(Object_089572C4_params, f37C, 0x37c);
    GT_MEMBER(float, f3A8, 0x3a8);
    GT_MEMBER(float, f3AC, 0x3ac);
    GT_MEMBER(float, f3B0, 0x3b0);
};

}  // namespace gt::game
