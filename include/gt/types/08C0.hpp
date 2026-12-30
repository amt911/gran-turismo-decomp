// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08C00298_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C00298_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C00610, 0x2c) {
    GT_STRUCT_BEGIN(Object_08C00610, 0x2c)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08C00610_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C00610_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C00610_adjusted, 0x4) {
    GT_STRUCT_BEGIN(Object_08C00610_adjusted, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C00610_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08C00610_entry, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C00610_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C00610_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C00860, 0x24) {
    GT_STRUCT_BEGIN(Object_08C00860, 0x24)
    GT_MEMBER(Object_08B5F174, f4, 0x4);
};

GT_STRUCT(Object_08C008DC, 0x4) {
    GT_STRUCT_BEGIN(Object_08C008DC, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C00980, 0x8) {
    GT_STRUCT_BEGIN(Object_08C00980, 0x8)
    GT_MEMBER(Ptr<Object_08C00980>, f4, 0x4);
};

GT_STRUCT(Object_08C00B08_result, 0x24) {
    GT_STRUCT_BEGIN(Object_08C00B08_result, 0x24)
    GT_MEMBER(Ptr<Object_08C00B08_result>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08C00B08_result>, fC, 0xc);
    GT_MEMBER(Ptr<Object_08838DA8_1>, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C00DB4_result, 0x24) {
    GT_STRUCT_BEGIN(Object_08C00DB4_result, 0x24)
    GT_MEMBER(Ptr<Object_08C00DB4_result>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08C00DB4_result>, fC, 0xc);
    GT_MEMBER(Ptr<Object_08838DA8_1>, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C00EB8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C00EB8_1, 0x4)
    GT_MEMBER(Ptr<Object_08838DA8_1>, f0, 0x0);
};

GT_STRUCT(Object_08C00FC0_1, 0x2c) {
    GT_STRUCT_BEGIN(Object_08C00FC0_1, 0x2c)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08C01094, 0x18) {
    GT_STRUCT_BEGIN(Object_08C01094, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C01094_2, 0x14) {
    GT_STRUCT_BEGIN(Object_08C01094_2, 0x14)
    GT_MEMBER(Ptr<Object_08838DA8_1>, f10, 0x10);
};

GT_STRUCT(Object_08C01094_3, 0x10) {
    GT_STRUCT_BEGIN(Object_08C01094_3, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C01094_result, 0x18) {
    GT_STRUCT_BEGIN(Object_08C01094_result, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C013AC, 0x18) {
    GT_STRUCT_BEGIN(Object_08C013AC, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C013AC_2, 0x14) {
    GT_STRUCT_BEGIN(Object_08C013AC_2, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C013AC_3, 0x14) {
    GT_STRUCT_BEGIN(Object_08C013AC_3, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C013AC_result, 0x14) {
    GT_STRUCT_BEGIN(Object_08C013AC_result, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C016FC_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08C016FC_3, 0x4)
    GT_MEMBER(Ptr<Object_08838DA8_1>, f0, 0x0);
};

GT_STRUCT(Object_08C01C34_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08C01C34_1, 0x24)
    GT_MEMBER(Ptr<Object_08C01C34_1>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08C01C34_1>, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C01D9C, 0x10) {
    GT_STRUCT_BEGIN(Object_08C01D9C, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C01DC0_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C01DC0_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C0227C, 0x130) {
    GT_STRUCT_BEGIN(Object_08C0227C, 0x130)
    GT_MEMBER(u32, step_min, 0x12c);
};

GT_STRUCT(Object_08C02284, 0x130) {
    GT_STRUCT_BEGIN(Object_08C02284, 0x130)
    GT_MEMBER(u32, step_min, 0x12c);
};

GT_STRUCT(Object_08C0228C, 0x134) {
    GT_STRUCT_BEGIN(Object_08C0228C, 0x134)
    GT_MEMBER(u32, step_max, 0x130);
};

GT_STRUCT(Object_08C02294, 0x134) {
    GT_STRUCT_BEGIN(Object_08C02294, 0x134)
    GT_MEMBER(u32, step_max, 0x130);
};

GT_STRUCT(Object_08C0229C, 0x138) {
    GT_STRUCT_BEGIN(Object_08C0229C, 0x138)
    GT_MEMBER(float, interpolate_ratio, 0x134);
};

GT_STRUCT(Object_08C022A4, 0x138) {
    GT_STRUCT_BEGIN(Object_08C022A4, 0x138)
    GT_MEMBER(u32, interpolate_ratio, 0x134);
};

GT_STRUCT(Object_08C022AC, 0x13c) {
    GT_STRUCT_BEGIN(Object_08C022AC, 0x13c)
    GT_MEMBER(float, h_magnify, 0x138);
};

GT_STRUCT(Object_08C022B4, 0x13c) {
    GT_STRUCT_BEGIN(Object_08C022B4, 0x13c)
    GT_MEMBER(u32, h_magnify, 0x138);
};

GT_STRUCT(Object_08C022BC, 0x140) {
    GT_STRUCT_BEGIN(Object_08C022BC, 0x140)
    GT_MEMBER(float, v_magnify, 0x13c);
};

GT_STRUCT(Object_08C022C4, 0x140) {
    GT_STRUCT_BEGIN(Object_08C022C4, 0x140)
    GT_MEMBER(u32, v_magnify, 0x13c);
};

GT_STRUCT(Object_08C022CC, 0x144) {
    GT_STRUCT_BEGIN(Object_08C022CC, 0x144)
    GT_MEMBER(float, scroll_point, 0x140);
};

GT_STRUCT(Object_08C022D4, 0x144) {
    GT_STRUCT_BEGIN(Object_08C022D4, 0x144)
    GT_MEMBER(u32, scroll_point, 0x140);
};

GT_STRUCT(Object_08C02310, 0x148) {
    GT_STRUCT_BEGIN(Object_08C02310, 0x148)
    GT_MEMBER(float, x_alignment, 0x144);
};

GT_STRUCT(Object_08C02318, 0x148) {
    GT_STRUCT_BEGIN(Object_08C02318, 0x148)
    GT_MEMBER(u32, x_alignment, 0x144);
};

GT_STRUCT(Object_08C02320, 0x14c) {
    GT_STRUCT_BEGIN(Object_08C02320, 0x14c)
    GT_MEMBER(float, y_alignment, 0x148);
};

GT_STRUCT(Object_08C02328, 0x14c) {
    GT_STRUCT_BEGIN(Object_08C02328, 0x14c)
    GT_MEMBER(u32, y_alignment, 0x148);
};

GT_STRUCT(Object_08C02330, 0x150) {
    GT_STRUCT_BEGIN(Object_08C02330, 0x150)
    GT_MEMBER(u32, f14C, 0x14c);
};

GT_STRUCT(Object_08C0233C, 0x150) {
    GT_STRUCT_BEGIN(Object_08C0233C, 0x150)
    GT_MEMBER(u32, f14C, 0x14c);
};

GT_STRUCT(Object_08C02350, 0x150) {
    GT_STRUCT_BEGIN(Object_08C02350, 0x150)
    GT_MEMBER(u32, f14C, 0x14c);
};

GT_STRUCT(Object_08C0235C, 0x150) {
    GT_STRUCT_BEGIN(Object_08C0235C, 0x150)
    GT_MEMBER(u32, f14C, 0x14c);
};

GT_STRUCT(Object_08C02370, 0x150) {
    GT_STRUCT_BEGIN(Object_08C02370, 0x150)
    GT_MEMBER(u32, f14C, 0x14c);
};

GT_STRUCT(Object_08C0237C, 0x150) {
    GT_STRUCT_BEGIN(Object_08C0237C, 0x150)
    GT_MEMBER(u32, f14C, 0x14c);
};

GT_STRUCT(Object_08C02390, 0x150) {
    GT_STRUCT_BEGIN(Object_08C02390, 0x150)
    GT_MEMBER(u32, f14C, 0x14c);
};

GT_STRUCT(Object_08C0239C, 0x150) {
    GT_STRUCT_BEGIN(Object_08C0239C, 0x150)
    GT_MEMBER(u32, f14C, 0x14c);
};

GT_STRUCT(Object_08C023B0, 0x150) {
    GT_STRUCT_BEGIN(Object_08C023B0, 0x150)
    GT_MEMBER(u32, f14C, 0x14c);
};

GT_STRUCT(Object_08C023BC, 0x150) {
    GT_STRUCT_BEGIN(Object_08C023BC, 0x150)
    GT_MEMBER(u32, f14C, 0x14c);
};

GT_STRUCT(Object_08C023D0, 0x150) {
    GT_STRUCT_BEGIN(Object_08C023D0, 0x150)
    GT_MEMBER(u32, f14C, 0x14c);
};

GT_STRUCT(Object_08C023DC, 0x150) {
    GT_STRUCT_BEGIN(Object_08C023DC, 0x150)
    GT_MEMBER(u32, f14C, 0x14c);
};

GT_STRUCT(Object_08C023F0, 0x1a4) {
    GT_STRUCT_BEGIN(Object_08C023F0, 0x1a4)
    GT_MEMBER(u32, drag_index, 0x1a0);
};

GT_STRUCT(Object_08C023F8, 0x1a4) {
    GT_STRUCT_BEGIN(Object_08C023F8, 0x1a4)
    GT_MEMBER(u32, drag_index, 0x1a0);
};

GT_STRUCT(Object_08C02440, 0x20) {
    GT_STRUCT_BEGIN(Object_08C02440, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08C02440_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C02440_1, 0x4)
    GT_MEMBER(Ptr<Object_08C02440_table>, f0, 0x0);
};

GT_STRUCT(Object_08C02440_table, 0x118) {
    GT_STRUCT_BEGIN(Object_08C02440_table, 0x118)
    GT_MEMBER(u32, f114, 0x114);
};

GT_STRUCT(Object_08C024C0_receiver, 0x4) {
    GT_STRUCT_BEGIN(Object_08C024C0_receiver, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C0260C, 0x160) {
    GT_STRUCT_BEGIN(Object_08C0260C, 0x160)
    GT_MEMBER(u32, f150, 0x150);
};

GT_STRUCT(Object_08C02894_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C02894_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C029B8, 0x8) {
    GT_STRUCT_BEGIN(Object_08C029B8, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C02A20_1, 0x160) {
    GT_STRUCT_BEGIN(Object_08C02A20_1, 0x160)
    GT_MEMBER(u32, f150, 0x150);
};

GT_STRUCT(Object_08C0333C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C0333C_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C034DC_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C034DC_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C037D0, 0x24) {
    GT_STRUCT_BEGIN(Object_08C037D0, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C037D0_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C037D0_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C038E4, 0x2c) {
    GT_STRUCT_BEGIN(Object_08C038E4, 0x2c)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08C039F0_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08C039F0_1, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C04484, 0x10) {
    GT_STRUCT_BEGIN(Object_08C04484, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C044A0_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C044A0_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C04554, 0x8e) {
    GT_STRUCT_BEGIN(Object_08C04554, 0x8e)
    GT_MEMBER(u8, use_sync_timer, 0x8d);
};

GT_STRUCT(Object_08C0455C, 0xa0) {
    GT_STRUCT_BEGIN(Object_08C0455C, 0xa0)
    GT_MEMBER(float, total_time, 0x9c);
};

GT_STRUCT(Object_08C04564, 0x94) {
    GT_STRUCT_BEGIN(Object_08C04564, 0x94)
    GT_MEMBER(float, f90, 0x90);
};

GT_STRUCT(Object_08C0456C, 0xa0) {
    GT_STRUCT_BEGIN(Object_08C0456C, 0xa0)
    GT_MEMBER(float, f90, 0x90);
    GT_MEMBER(float, total_time, 0x9c);
};

GT_STRUCT(Object_08C0457C, 0x10) {
    GT_STRUCT_BEGIN(Object_08C0457C, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C045A0_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C045A0_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C04620, 0x2c) {
    GT_STRUCT_BEGIN(Object_08C04620, 0x2c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08C046E8, 0x8) {
    GT_STRUCT_BEGIN(Object_08C046E8, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C0491C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C0491C_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C04C5C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C04C5C_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C04C5C_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08C04C5C_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C04C5C_4, 0x8) {
    GT_STRUCT_BEGIN(Object_08C04C5C_4, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C05038_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C05038_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C05038_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08C05038_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C05038_4, 0x8) {
    GT_STRUCT_BEGIN(Object_08C05038_4, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C05354_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C05354_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C053E8, 0x24) {
    GT_STRUCT_BEGIN(Object_08C053E8, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C053E8_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C053E8_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C053E8_4, 0x0) {
    GT_STRUCT_BEGIN(Object_08C053E8_4, 0x0)
};

GT_STRUCT(Object_08C053E8_receiver, 0x4) {
    GT_STRUCT_BEGIN(Object_08C053E8_receiver, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C053E8_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08C053E8_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C054C4, 0x24) {
    GT_STRUCT_BEGIN(Object_08C054C4, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C054C4_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C054C4_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C054C4_next_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C054C4_next_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C054C4_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C054C4_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C054C4_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08C054C4_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C055B0, 0x24) {
    GT_STRUCT_BEGIN(Object_08C055B0, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C0567C, 0x1c) {
    GT_STRUCT_BEGIN(Object_08C0567C, 0x1c)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08C0567C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C0567C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C05924_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C05924_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C05BCC, 0x1c) {
    GT_STRUCT_BEGIN(Object_08C05BCC, 0x1c)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08C05BCC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C05BCC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C05DAC_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C05DAC_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C05EC0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C05EC0_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C06104, 0x24) {
    GT_STRUCT_BEGIN(Object_08C06104, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C06104_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C06104_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C0632C_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08C0632C_1, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C0632C_next_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C0632C_next_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C0632C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C0632C_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C06420, 0x1b4) {
    GT_STRUCT_BEGIN(Object_08C06420, 0x1b4)
    GT_MEMBER(u32, shadow_dx, 0x1b0);
};

GT_STRUCT(Object_08C06430, 0x1b8) {
    GT_STRUCT_BEGIN(Object_08C06430, 0x1b8)
    GT_MEMBER(u32, shadow_dy, 0x1b4);
};

GT_STRUCT(Object_08C064C8, 0x2c) {
    GT_STRUCT_BEGIN(Object_08C064C8, 0x2c)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08C064C8_receiver, 0x4) {
    GT_STRUCT_BEGIN(Object_08C064C8_receiver, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C066F4, 0x8) {
    GT_STRUCT_BEGIN(Object_08C066F4, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08C066F4_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C066F4_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C06928, 0x8) {
    GT_STRUCT_BEGIN(Object_08C06928, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C06A78_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C06A78_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C06C3C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C06C3C_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C06C3C_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08C06C3C_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C06C3C_4, 0x8) {
    GT_STRUCT_BEGIN(Object_08C06C3C_4, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C076C8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C076C8_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C07970_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C07970_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C07B50, 0x24) {
    GT_STRUCT_BEGIN(Object_08C07B50, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C07B50_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C07B50_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C07B50_second_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08C07B50_second_target, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C07B50_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08C07B50_target, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C07D78_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08C07D78_1, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C07FC8, 0x1e4) {
    GT_STRUCT_BEGIN(Object_08C07FC8, 0x1e4)
    GT_MEMBER(float, f1E0, 0x1e0);
};

GT_STRUCT(Object_08C07FD8, 0x1e8) {
    GT_STRUCT_BEGIN(Object_08C07FD8, 0x1e8)
    GT_MEMBER(float, tex_blur_y, 0x1e4);
};

GT_STRUCT(Object_08C0810C_sub, 0x14) {
    GT_STRUCT_BEGIN(Object_08C0810C_sub, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C0810C, 0x1d4) {
    GT_STRUCT_BEGIN(Object_08C0810C, 0x1d4)
    GT_MEMBER(Object_08C0810C_sub, tex_env_color, 0x1c0);
};

GT_STRUCT(Object_08C0810C_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08C0810C_1, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C08150, 0x8) {
    GT_STRUCT_BEGIN(Object_08C08150, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C08314_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C08314_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C08314_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08C08314_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C08314_4, 0x8) {
    GT_STRUCT_BEGIN(Object_08C08314_4, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C08714_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C08714_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C08958_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C08958_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C08C6C, 0x24) {
    GT_STRUCT_BEGIN(Object_08C08C6C, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C08C6C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C08C6C_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C08C6C_second_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08C08C6C_second_target, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C08C6C_selected, 0x14) {
    GT_STRUCT_BEGIN(Object_08C08C6C_selected, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C08C6C_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08C08C6C_target, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C08D5C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C08D5C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C08E1C, 0x14) {
    GT_STRUCT_BEGIN(Object_08C08E1C, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C08E1C_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08C08E1C_1, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C08F7C, 0x24) {
    GT_STRUCT_BEGIN(Object_08C08F7C, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C08F7C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C08F7C_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C08F7C_second_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08C08F7C_second_target, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C08F7C_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08C08F7C_target, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C09224, 0x10) {
    GT_STRUCT_BEGIN(Object_08C09224, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_089E8408_current>, fC, 0xc);
};

GT_STRUCT(Object_08C09520, 0x4) {
    GT_STRUCT_BEGIN(Object_08C09520, 0x4)
    GT_MEMBER(Ptr<Object_08C09520_0>, f0, 0x0);
};

GT_STRUCT(Object_08C09520_0, 0x24) {
    GT_STRUCT_BEGIN(Object_08C09520_0, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C09548, 0x130) {
    GT_STRUCT_BEGIN(Object_08C09548, 0x130)
    GT_MEMBER(u32, step_min, 0x12c);
};

GT_STRUCT(Object_08C09550, 0x130) {
    GT_STRUCT_BEGIN(Object_08C09550, 0x130)
    GT_MEMBER(u32, step_min, 0x12c);
};

GT_STRUCT(Object_08C09558, 0x134) {
    GT_STRUCT_BEGIN(Object_08C09558, 0x134)
    GT_MEMBER(u32, step_max, 0x130);
};

GT_STRUCT(Object_08C09560, 0x134) {
    GT_STRUCT_BEGIN(Object_08C09560, 0x134)
    GT_MEMBER(u32, step_max, 0x130);
};

GT_STRUCT(Object_08C09570, 0x138) {
    GT_STRUCT_BEGIN(Object_08C09570, 0x138)
    GT_MEMBER(u32, interpolate_ratio, 0x134);
};

GT_STRUCT(Object_08C09580, 0x13c) {
    GT_STRUCT_BEGIN(Object_08C09580, 0x13c)
    GT_MEMBER(u32, h_magnify, 0x138);
};

GT_STRUCT(Object_08C09590, 0x140) {
    GT_STRUCT_BEGIN(Object_08C09590, 0x140)
    GT_MEMBER(u32, v_magnify, 0x13c);
};

GT_STRUCT(Object_08C095A0, 0x144) {
    GT_STRUCT_BEGIN(Object_08C095A0, 0x144)
    GT_MEMBER(u32, x_scroll_point, 0x140);
};

GT_STRUCT(Object_08C095B0, 0x148) {
    GT_STRUCT_BEGIN(Object_08C095B0, 0x148)
    GT_MEMBER(u32, y_scroll_point, 0x144);
};

GT_STRUCT(Object_08C095B8, 0x14c) {
    GT_STRUCT_BEGIN(Object_08C095B8, 0x14c)
    GT_MEMBER(float, x_alignment, 0x148);
};

GT_STRUCT(Object_08C095C8, 0x150) {
    GT_STRUCT_BEGIN(Object_08C095C8, 0x150)
    GT_MEMBER(float, y_alignment, 0x14c);
};

GT_STRUCT(Object_08C09658, 0x1a0) {
    GT_STRUCT_BEGIN(Object_08C09658, 0x1a0)
    GT_MEMBER(u32, focus_index, 0x19c);
};

GT_STRUCT(Object_08C09660, 0x1a8) {
    GT_STRUCT_BEGIN(Object_08C09660, 0x1a8)
    GT_MEMBER(u32, drag_index, 0x1a4);
};

GT_STRUCT(Object_08C09668, 0x1a8) {
    GT_STRUCT_BEGIN(Object_08C09668, 0x1a8)
    GT_MEMBER(u32, drag_index, 0x1a4);
};

GT_STRUCT(Object_08C096B0, 0x20) {
    GT_STRUCT_BEGIN(Object_08C096B0, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08C096B0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C096B0_1, 0x4)
    GT_MEMBER(Ptr<Object_08C096B0_table>, f0, 0x0);
};

GT_STRUCT(Object_08C096B0_table, 0x118) {
    GT_STRUCT_BEGIN(Object_08C096B0_table, 0x118)
    GT_MEMBER(u32, f114, 0x114);
};

GT_STRUCT(Object_08C09730, 0xc) {
    GT_STRUCT_BEGIN(Object_08C09730, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C09730_target_this, 0x4) {
    GT_STRUCT_BEGIN(Object_08C09730_target_this, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C09864, 0x8) {
    GT_STRUCT_BEGIN(Object_08C09864, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C0A010_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C0A010_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C0A1B8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C0A1B8_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C0A460_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C0A460_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C0A860_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C0A860_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C0A8A0_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C0A8A0_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C0A8A0_end_of_head, 0x4) {
    GT_STRUCT_BEGIN(Object_08C0A8A0_end_of_head, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C0AA20, 0x24c) {
    GT_STRUCT_BEGIN(Object_08C0AA20, 0x24c)
    GT_MEMBER(float, f248, 0x248);
};

GT_STRUCT(Object_08C0AA28, 0x24c) {
    GT_STRUCT_BEGIN(Object_08C0AA28, 0x24c)
    GT_MEMBER(u32, f248, 0x248);
};

GT_STRUCT(Object_08C0AA30, 0x250) {
    GT_STRUCT_BEGIN(Object_08C0AA30, 0x250)
    GT_MEMBER(float, f24C, 0x24c);
};

GT_STRUCT(Object_08C0AA38, 0x250) {
    GT_STRUCT_BEGIN(Object_08C0AA38, 0x250)
    GT_MEMBER(u32, f24C, 0x24c);
};

GT_STRUCT(Object_08C0AA40, 0x254) {
    GT_STRUCT_BEGIN(Object_08C0AA40, 0x254)
    GT_MEMBER(float, f250, 0x250);
};

GT_STRUCT(Object_08C0AA48, 0x254) {
    GT_STRUCT_BEGIN(Object_08C0AA48, 0x254)
    GT_MEMBER(u32, f250, 0x250);
};

GT_STRUCT(Object_08C0AA50, 0x258) {
    GT_STRUCT_BEGIN(Object_08C0AA50, 0x258)
    GT_MEMBER(float, f254, 0x254);
};

GT_STRUCT(Object_08C0AA58, 0x258) {
    GT_STRUCT_BEGIN(Object_08C0AA58, 0x258)
    GT_MEMBER(u32, f254, 0x254);
};

GT_STRUCT(Object_08C0AA60, 0x261) {
    GT_STRUCT_BEGIN(Object_08C0AA60, 0x261)
    GT_MEMBER(u8, f260, 0x260);
};

GT_STRUCT(Object_08C0AA68, 0x261) {
    GT_STRUCT_BEGIN(Object_08C0AA68, 0x261)
    GT_MEMBER(u8, f260, 0x260);
};

GT_STRUCT(Object_08C0AA70, 0x262) {
    GT_STRUCT_BEGIN(Object_08C0AA70, 0x262)
    GT_MEMBER(u8, f261, 0x261);
};

GT_STRUCT(Object_08C0AA78, 0x262) {
    GT_STRUCT_BEGIN(Object_08C0AA78, 0x262)
    GT_MEMBER(u8, f261, 0x261);
};

GT_STRUCT(Object_08C0AA80, 0x263) {
    GT_STRUCT_BEGIN(Object_08C0AA80, 0x263)
    GT_MEMBER(u8, f262, 0x262);
};

GT_STRUCT(Object_08C0AA88, 0x263) {
    GT_STRUCT_BEGIN(Object_08C0AA88, 0x263)
    GT_MEMBER(u8, f262, 0x262);
};

GT_STRUCT(Object_08C0AA90, 0xe70) {
    GT_STRUCT_BEGIN(Object_08C0AA90, 0xe70)
    GT_MEMBER(u32, fE6C, 0xe6c);
};

GT_STRUCT(Object_08C0AA98, 0xe70) {
    GT_STRUCT_BEGIN(Object_08C0AA98, 0xe70)
    GT_MEMBER(u32, fE6C, 0xe6c);
};

GT_STRUCT(Object_08C0AAA0, 0x10) {
    GT_STRUCT_BEGIN(Object_08C0AAA0, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C0AAC4_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C0AAC4_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C0AF24_4, 0x8) {
    GT_STRUCT_BEGIN(Object_08C0AF24_4, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C0B3E8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C0B3E8_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C0B51C, 0x90) {
    GT_STRUCT_BEGIN(Object_08C0B51C, 0x90)
    GT_MEMBER(u32, slope, 0x8c);
};

GT_STRUCT(Object_08C0B52C, 0x94) {
    GT_STRUCT_BEGIN(Object_08C0B52C, 0x94)
    GT_MEMBER(u32, src_over, 0x90);
};

GT_STRUCT(Object_08C0B53C, 0x98) {
    GT_STRUCT_BEGIN(Object_08C0B53C, 0x98)
    GT_MEMBER(u32, dest_over, 0x94);
};

GT_STRUCT(Object_08C0B554, 0x98) {
    GT_STRUCT_BEGIN(Object_08C0B554, 0x98)
    GT_MEMBER(float, f90, 0x90);
    GT_MEMBER(float, f94, 0x94);
};

GT_STRUCT(Object_08C0B560, 0x10) {
    GT_STRUCT_BEGIN(Object_08C0B560, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C0B584_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C0B584_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C0B674, 0x8) {
    GT_STRUCT_BEGIN(Object_08C0B674, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C0BABC_adjusted, 0x4) {
    GT_STRUCT_BEGIN(Object_08C0BABC_adjusted, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C0BABC_receiver, 0x4) {
    GT_STRUCT_BEGIN(Object_08C0BABC_receiver, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C0BABC_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08C0BABC_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C0BC20_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C0BC20_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C0BCDC, 0x24) {
    GT_STRUCT_BEGIN(Object_08C0BCDC, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C0BCDC_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08C0BCDC_entry, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C0BCDC_second_self, 0x4) {
    GT_STRUCT_BEGIN(Object_08C0BCDC_second_self, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C0BCDC_self, 0x4) {
    GT_STRUCT_BEGIN(Object_08C0BCDC_self, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C0BECC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08C0BECC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C0C0E4_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C0C0E4_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C0C0E4_4, 0x8) {
    GT_STRUCT_BEGIN(Object_08C0C0E4_4, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C0C1EC_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08C0C1EC_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C0C30C, 0x10) {
    GT_STRUCT_BEGIN(Object_08C0C30C, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C0C330_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C0C330_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C0C34C, 0x10) {
    GT_STRUCT_BEGIN(Object_08C0C34C, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C0C368_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C0C368_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C0C3EC, 0x24) {
    GT_STRUCT_BEGIN(Object_08C0C3EC, 0x24)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C0C518_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C0C518_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C0C518_4, 0x8) {
    GT_STRUCT_BEGIN(Object_08C0C518_4, 0x8)
    GT_MEMBER(Object_089FA424_1, f4, 0x4);
};

GT_STRUCT(Object_08C0C518_next_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C0C518_next_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C0C518_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C0C518_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C0C518_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08C0C518_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C0C5F8, 0x8) {
    GT_STRUCT_BEGIN(Object_08C0C5F8, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C0C758_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C0C758_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C0C8F4_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C0C8F4_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C0C8F4_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08C0C8F4_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C0C9FC_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C0C9FC_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C0CA90_1_4, 0x40) {
    GT_STRUCT_BEGIN(Object_08C0CA90_1_4, 0x40)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
};

GT_STRUCT(Object_08C0CA90_1, 0x44) {
    GT_STRUCT_BEGIN(Object_08C0CA90_1, 0x44)
    GT_MEMBER(Object_08C0CA90_1_4[1], f4, 0x4);
};

GT_STRUCT(Object_08C0CA90_from, 0x40) {
    GT_STRUCT_BEGIN(Object_08C0CA90_from, 0x40)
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

GT_STRUCT(Object_08C0CE08, 0x40) {
    GT_STRUCT_BEGIN(Object_08C0CE08, 0x40)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(Object_089F7BD4_1, f20, 0x20);
    GT_MEMBER(Object_089F7BD4_1, f30, 0x30);
};

GT_STRUCT(Object_08C0CE08_2, 0x80) {
    GT_STRUCT_BEGIN(Object_08C0CE08_2, 0x80)
    GT_MEMBER(Object_08BE5988[1], f0, 0x0);
};

GT_STRUCT(Object_08C0CECC_other_begin, 0x40) {
    GT_STRUCT_BEGIN(Object_08C0CECC_other_begin, 0x40)
    GT_MEMBER(Object_08C0CE08[1], f0, 0x0);
};

GT_STRUCT(Object_08C0D100_constructed, 0x60) {
    GT_STRUCT_BEGIN(Object_08C0D100_constructed, 0x60)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_089F9B34, f20, 0x20);
};

GT_STRUCT(Object_08C0D100_last, 0x60) {
    GT_STRUCT_BEGIN(Object_08C0D100_last, 0x60)
    GT_MEMBER(Object_089F9B34, f20, 0x20);
};

GT_STRUCT(Object_08C0D100_source, 0x40) {
    GT_STRUCT_BEGIN(Object_08C0D100_source, 0x40)
    GT_MEMBER(Object_089F7BD4_1, f20, 0x20);
    GT_MEMBER(Object_089F7BD4_1, f30, 0x30);
};

GT_STRUCT(Object_08C0D100_target, 0x60) {
    GT_STRUCT_BEGIN(Object_08C0D100_target, 0x60)
    GT_MEMBER(Object_089F9B34, f20, 0x20);
};

GT_STRUCT(Object_08C0D538, 0x10) {
    GT_STRUCT_BEGIN(Object_08C0D538, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08BE5A78>, fC, 0xc);
};

GT_STRUCT(Object_08C0D7F8, 0x20) {
    GT_STRUCT_BEGIN(Object_08C0D7F8, 0x20)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C0D880, 0x20) {
    GT_STRUCT_BEGIN(Object_08C0D880, 0x20)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C0D880_2, 0x20) {
    GT_STRUCT_BEGIN(Object_08C0D880_2, 0x20)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C0D8F8, 0x20) {
    GT_STRUCT_BEGIN(Object_08C0D8F8, 0x20)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C0D8F8_2, 0x14) {
    GT_STRUCT_BEGIN(Object_08C0D8F8_2, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C0D968_2, 0x20) {
    GT_STRUCT_BEGIN(Object_08C0D968_2, 0x20)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C0D9E0, 0x20) {
    GT_STRUCT_BEGIN(Object_08C0D9E0, 0x20)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C0D9E0_2, 0x20) {
    GT_STRUCT_BEGIN(Object_08C0D9E0_2, 0x20)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C0DB4C_2, 0x14) {
    GT_STRUCT_BEGIN(Object_08C0DB4C_2, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C0DBBC, 0x8) {
    GT_STRUCT_BEGIN(Object_08C0DBBC, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C0DC90, 0xc) {
    GT_STRUCT_BEGIN(Object_08C0DC90, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C0DCF0, 0xc) {
    GT_STRUCT_BEGIN(Object_08C0DCF0, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C0DDF8, 0x18) {
    GT_STRUCT_BEGIN(Object_08C0DDF8, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08C0DDF8_2, 0x14) {
    GT_STRUCT_BEGIN(Object_08C0DDF8_2, 0x14)
    GT_MEMBER(Ptr<Object_08838DA8_1>, f10, 0x10);
};

GT_STRUCT(Object_08C0DDF8_3, 0x10) {
    GT_STRUCT_BEGIN(Object_08C0DDF8_3, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C0DDF8_part, 0x8) {
    GT_STRUCT_BEGIN(Object_08C0DDF8_part, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C0DDF8_result, 0x18) {
    GT_STRUCT_BEGIN(Object_08C0DDF8_result, 0x18)
    GT_MEMBER(Object_08C0DDF8_part, f10, 0x10);
};

GT_STRUCT(Object_08C0E0F8_result, 0xc) {
    GT_STRUCT_BEGIN(Object_08C0E0F8_result, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C0E1AC_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C0E1AC_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C0E3B8_3, 0x14) {
    GT_STRUCT_BEGIN(Object_08C0E3B8_3, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08C0E3B8_word_dest, 0x20) {
    GT_STRUCT_BEGIN(Object_08C0E3B8_word_dest, 0x20)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C0E3B8_word_source, 0x20) {
    GT_STRUCT_BEGIN(Object_08C0E3B8_word_source, 0x20)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C0E874, 0xc) {
    GT_STRUCT_BEGIN(Object_08C0E874, 0xc)
    GT_MEMBER(Ptr<Object_08C0DCF0>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08C0DCF0>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08C0ECAC, 0x10) {
    GT_STRUCT_BEGIN(Object_08C0ECAC, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C0ECD0_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C0ECD0_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C0ED84_node, 0x0) {
    GT_STRUCT_BEGIN(Object_08C0ED84_node, 0x0)
};

GT_STRUCT(Object_08C0F02C, 0x8) {
    GT_STRUCT_BEGIN(Object_08C0F02C, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C0F5BC, 0x10) {
    GT_STRUCT_BEGIN(Object_08C0F5BC, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08C0F5E0_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C0F5E0_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C0F6D0, 0x8) {
    GT_STRUCT_BEGIN(Object_08C0F6D0, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08C0F718, 0x24) {
    GT_STRUCT_BEGIN(Object_08C0F718, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C0F718_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C0F718_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C0F718_next_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C0F718_next_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C0F718_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C0F718_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C0FC84, 0x24) {
    GT_STRUCT_BEGIN(Object_08C0FC84, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08C0FC84_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08C0FC84_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C0FC84_adjusted, 0x4) {
    GT_STRUCT_BEGIN(Object_08C0FC84_adjusted, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C0FC84_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08C0FC84_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08C0FF04_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08C0FF04_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

}  // namespace gt::game
