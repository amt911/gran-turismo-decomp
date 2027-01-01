// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08A4064C_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A4064C_1, 0x1c)
    GT_MEMBER(u32, format_function, 0x14);
    GT_MEMBER(u16, f1A, 0x1a);
};

GT_STRUCT(Object_08A4094C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A4094C_1, 0x4)
    GT_MEMBER(Ptr<Object_08A6BFFC>, record, 0x0);
};

GT_STRUCT(Object_08A40BF8, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A40BF8, 0x1c)
    GT_MEMBER(Ptr<u32>, begin, 0x14);
    GT_MEMBER(u32, end, 0x18);
};

GT_STRUCT(Object_08A40C4C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A40C4C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A40D78_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A40D78_1, 0x4)
    GT_MEMBER(u32, record, 0x0);
};

GT_STRUCT(Object_08A40DE4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A40DE4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A40F10_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A40F10_1, 0x4)
    GT_MEMBER(u32, record, 0x0);
};

GT_STRUCT(Object_08A40F7C, 0x44) {
    GT_STRUCT_BEGIN(Object_08A40F7C, 0x44)
    GT_MEMBER(Object_08C1B84C, attributes, 0x2c);
};

GT_STRUCT(Object_08A40F7C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A40F7C_1, 0x4)
    GT_MEMBER(Ptr<Object_08838DA8_1>, f0, 0x0);
};

GT_STRUCT(Object_08A40FB0_1, 0x54) {
    GT_STRUCT_BEGIN(Object_08A40FB0_1, 0x54)
    GT_MEMBER(Object_0896BF44, map, 0x14);
    GT_MEMBER(u32, f44, 0x44);
};

GT_STRUCT(Object_08A4101C_end, 0x24) {
    GT_STRUCT_BEGIN(Object_08A4101C_end, 0x24)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A41088_tail, 0xc) {
    GT_STRUCT_BEGIN(Object_08A41088_tail, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A411A8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A411A8_1, 0x4)
    GT_MEMBER(Ptr<Object_08A411A8_holder>, holder, 0x0);
};

GT_STRUCT(Object_08A411A8_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_08A411A8_holder, 0x4)
    GT_MEMBER(Ptr<Object_08A411A8_holder_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A411A8_holder_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08A411A8_holder_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08A412C4_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A412C4_2, 0x4)
    GT_MEMBER(Ptr<Object_08A412C4_object>, f0, 0x0);
};

GT_STRUCT(Object_08A412C4_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A412C4_object, 0x4)
    GT_MEMBER(Ptr<Object_08A412C4_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A412C4_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08A412C4_object_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08A413B0, 0x20) {
    GT_STRUCT_BEGIN(Object_08A413B0, 0x20)
    GT_MEMBER(Object_08C1ABE0, list, 0x14);
};

GT_STRUCT(Object_08A41554_node, 0x20) {
    GT_STRUCT_BEGIN(Object_08A41554_node, 0x20)
    GT_MEMBER(u32, name, 0x10);
};

GT_STRUCT(Object_08A416BC_node, 0x20) {
    GT_STRUCT_BEGIN(Object_08A416BC_node, 0x20)
    GT_MEMBER(u32, key, 0x10);
};

GT_STRUCT(Object_08A41824_target, 0x54) {
    GT_STRUCT_BEGIN(Object_08A41824_target, 0x54)
    GT_MEMBER(u32, text, 0x44);
};

GT_STRUCT(Object_08A418CC_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A418CC_2, 0x4)
    GT_MEMBER(Ptr<Object_08A418CC_object>, f0, 0x0);
};

GT_STRUCT(Object_08A418CC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A418CC_object, 0x4)
    GT_MEMBER(Ptr<Object_08A418CC_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A418CC_object_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A418CC_object_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A419E0, 0x4) {
    GT_STRUCT_BEGIN(Object_08A419E0, 0x4)
    GT_MEMBER(Ptr<Object_08A419E0_result>, f0, 0x0);
};

GT_STRUCT(Object_08A419E0_entry, 0x54) {
    GT_STRUCT_BEGIN(Object_08A419E0_entry, 0x54)
    GT_MEMBER(u32, f44, 0x44);
};

GT_STRUCT(Object_08A419E0_node, 0x20) {
    GT_STRUCT_BEGIN(Object_08A419E0_node, 0x20)
    GT_MEMBER(u32, name, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A419E0_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08A419E0_result, 0x4)
    GT_MEMBER(Ptr<Object_08A419E0_result_0>, f0, 0x0);
};

GT_STRUCT(Object_08A419E0_result_0, 0xa4) {
    GT_STRUCT_BEGIN(Object_08A419E0_result_0, 0xa4)
    GT_MEMBER(u32, fA0, 0xa0);
};

GT_STRUCT(Object_08A41BA8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A41BA8_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A41CB0_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08A41CB0_3, 0x8)
    GT_MEMBER(u32, held_value, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A41CB0_found, 0x54) {
    GT_STRUCT_BEGIN(Object_08A41CB0_found, 0x54)
    GT_MEMBER(u32, f44, 0x44);
};

GT_STRUCT(Object_08A41F4C_object, 0x54) {
    GT_STRUCT_BEGIN(Object_08A41F4C_object, 0x54)
    GT_MEMBER(u32, f44, 0x44);
};

GT_STRUCT(Object_08A42370, 0x4) {
    GT_STRUCT_BEGIN(Object_08A42370, 0x4)
    GT_MEMBER(u32, string, 0x0);
};

GT_STRUCT(Object_08A42370_sentinel, 0x0) {
    GT_STRUCT_BEGIN(Object_08A42370_sentinel, 0x0)
};

GT_STRUCT(Object_08A424A0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A424A0_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A425E4_list, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A425E4_list, 0x1c)
    GT_MEMBER(u32, begin, 0x14);
    GT_MEMBER(u32, end, 0x18);
};

GT_STRUCT(Object_08A425E4_value, 0x54) {
    GT_STRUCT_BEGIN(Object_08A425E4_value, 0x54)
    GT_MEMBER(u32, text, 0x44);
};

GT_STRUCT(Object_08A42E10_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A42E10_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A42F54_it, 0x18) {
    GT_STRUCT_BEGIN(Object_08A42F54_it, 0x18)
    GT_MEMBER(Ptr<Object_08A413B0>, f14, 0x14);
};

GT_STRUCT(Object_08A430A8, 0x50) {
    GT_STRUCT_BEGIN(Object_08A430A8, 0x50)
    GT_MEMBER(Object_0896BF44, list, 0x2c);
};

GT_STRUCT(Object_08A43288, 0x50) {
    GT_STRUCT_BEGIN(Object_08A43288, 0x50)
    GT_MEMBER(Object_0896BF44, attributes, 0x2c);
};

GT_STRUCT(Object_08A43288_object, 0x54) {
    GT_STRUCT_BEGIN(Object_08A43288_object, 0x54)
    GT_MEMBER(u32, f44, 0x44);
};

GT_STRUCT(Object_08A43398_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08A43398_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A436A0_object, 0x54) {
    GT_STRUCT_BEGIN(Object_08A436A0_object, 0x54)
    GT_MEMBER(u32, string_value, 0x44);
};

GT_STRUCT(Object_08A43724_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08A43724_3, 0x8)
    GT_MEMBER(Ptr<Object_08A43724_first>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08A43724_next>, f4, 0x4);
};

GT_STRUCT(Object_08A43724_first, 0x4) {
    GT_STRUCT_BEGIN(Object_08A43724_first, 0x4)
    GT_MEMBER(Ptr<Object_08A43724_first_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A43724_first_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A43724_first_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A43724_next, 0x4) {
    GT_STRUCT_BEGIN(Object_08A43724_next, 0x4)
    GT_MEMBER(Ptr<Object_08A43724_next_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A43724_next_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A43724_next_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A43958_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A43958_1, 0x4)
    GT_MEMBER(u32, source, 0x0);
};

GT_STRUCT(Object_08A43958_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A43958_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A43D90_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A43D90_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A43F60_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08A43F60_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A43F60_current, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A43F60_current, 0x1c)
    GT_MEMBER(Ptr<Object_08B2A680>, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08A43F60_factory, 0x4) {
    GT_STRUCT_BEGIN(Object_08A43F60_factory, 0x4)
    GT_MEMBER(Ptr<Object_08A43F60_factory_table>, factory_table, 0x0);
};

GT_STRUCT(Object_08A43F60_factory_table, 0xe4) {
    GT_STRUCT_BEGIN(Object_08A43F60_factory_table, 0xe4)
    GT_MEMBER(u32, create, 0xe0);
};

GT_STRUCT(Object_08A4412C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08A4412C_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A44710, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A44710, 0x1c)
    GT_MEMBER(Ptr<u8>, f14, 0x14);
    GT_MEMBER(u32, capacity, 0x18);
};

GT_STRUCT(Object_08A44734_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A44734_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A447A0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A447A0_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A4484C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A4484C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A449F8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A449F8_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A449F8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A449F8_object, 0x4)
    GT_MEMBER(Ptr<Object_08A449F8_table>, f0, 0x0);
};

GT_STRUCT(Object_08A449F8_table, 0xe4) {
    GT_STRUCT_BEGIN(Object_08A449F8_table, 0xe4)
    GT_MEMBER(u32, method, 0xe0);
};

GT_STRUCT(Object_08A44ADC_object, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A44ADC_object, 0x1c)
    GT_MEMBER(u32, size, 0x18);
};

GT_STRUCT(Object_08A44B64_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A44B64_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A44C28_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A44C28_1, 0x1c)
    GT_MEMBER(u32, handle, 0x14);
    GT_MEMBER(u32, length, 0x18);
};

GT_STRUCT(Object_08A4646C, 0x4) {
    GT_STRUCT_BEGIN(Object_08A4646C, 0x4)
    GT_MEMBER(Ptr<Object_08808D54>, f0, 0x0);
};

GT_STRUCT(Object_08A4646C_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_08A4646C_entry, 0x8)
    GT_MEMBER(u32, name, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A46598, 0x4) {
    GT_STRUCT_BEGIN(Object_08A46598, 0x4)
    GT_MEMBER(Ptr<Object_08808D54>, f0, 0x0);
};

GT_STRUCT(Object_08A466C4, 0x4) {
    GT_STRUCT_BEGIN(Object_08A466C4, 0x4)
    GT_MEMBER(Ptr<Object_08808D54>, f0, 0x0);
};

GT_STRUCT(Object_08A467F0, 0x4) {
    GT_STRUCT_BEGIN(Object_08A467F0, 0x4)
    GT_MEMBER(Ptr<Object_08808D54>, member, 0x0);
};

GT_STRUCT(Object_08A467F0_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_08A467F0_entry, 0x8)
    GT_MEMBER(u32, name, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A46F64_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A46F64_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A470A8_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A470A8_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A471A0_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A471A0_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A47294_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A47294_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A47638_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A47638_2, 0x4)
    GT_MEMBER(Ptr<Object_08A47638_object>, f0, 0x0);
};

GT_STRUCT(Object_08A47638_greater, 0x2) {
    GT_STRUCT_BEGIN(Object_08A47638_greater, 0x2)
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08A47638_less, 0x1) {
    GT_STRUCT_BEGIN(Object_08A47638_less, 0x1)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_08A47638_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A47638_object, 0x4)
    GT_MEMBER(Ptr<Object_08A47638_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A47638_object_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A47638_object_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A4A2EC_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A4A2EC_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A4A350_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A4A350_2, 0x4)
    GT_MEMBER(Ptr<Object_08A4A350_object>, f0, 0x0);
};

GT_STRUCT(Object_08A4A350_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A4A350_object, 0x4)
    GT_MEMBER(Ptr<Object_08A4A350_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A4A350_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08A4A350_object_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08A4ABE4_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A4ABE4_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A4AE9C_source, 0x4) {
    GT_STRUCT_BEGIN(Object_08A4AE9C_source, 0x4)
    GT_MEMBER(Ptr<Object_08A4AE9C_source_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A4AE9C_source_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A4AE9C_source_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A4AFB4_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A4AFB4_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A4B700_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08A4B700_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A4BA50_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A4BA50_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A4BA50_length, 0x0) {
    GT_STRUCT_BEGIN(Object_08A4BA50_length, 0x0)
};

GT_STRUCT(Object_08A4BBC0_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A4BBC0_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A4BCF0_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A4BCF0_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A4BCF0_entry, 0x40) {
    GT_STRUCT_BEGIN(Object_08A4BCF0_entry, 0x40)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, first_number, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A4BCF0_holder, 0x28) {
    GT_STRUCT_BEGIN(Object_08A4BCF0_holder, 0x28)
    GT_MEMBER(Object_08B8A03C, f14, 0x14);
};

GT_STRUCT(Object_08A4C1E0_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A4C1E0_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A4C2AC_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A4C2AC_2, 0x4)
    GT_MEMBER(Ptr<Object_08A4C2AC_object>, f0, 0x0);
};

GT_STRUCT(Object_08A4C2AC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A4C2AC_object, 0x4)
    GT_MEMBER(Ptr<Object_08A4C2AC_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A4C2AC_object_0, 0xe0) {
    GT_STRUCT_BEGIN(Object_08A4C2AC_object_0, 0xe0)
    GT_MEMBER(u32, fD8, 0xd8);
    GT_MEMBER(u32, fDC, 0xdc);
};

GT_STRUCT(Object_08A4C40C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A4C40C_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A4C8D8_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A4C8D8_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A4C9A4_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08A4C9A4_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A4CD1C, 0xa8) {
    GT_STRUCT_BEGIN(Object_08A4CD1C, 0xa8)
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
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, f44, 0x44);
    GT_MEMBER(float, f48, 0x48);
    GT_MEMBER(float, f4C, 0x4c);
    GT_MEMBER(float, f50, 0x50);
    GT_MEMBER(float, f54, 0x54);
    GT_MEMBER(u32, flags, 0x58);
    GT_MEMBER(Ptr<Object_08A50400>, font_resources, 0x78);
    GT_MEMBER(float, f7C, 0x7c);
    GT_MEMBER(float, f80, 0x80);
    GT_MEMBER(u16, f94, 0x94);
    GT_MEMBER(u32, buffer, 0x98);
    GT_MEMBER(u32, f9C, 0x9c);
    GT_MEMBER(float, fA0, 0xa0);
    GT_MEMBER(Ptr<Object_08A4DD6C>, record_table, 0xa4);
};

GT_STRUCT(Object_08A4CD7C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A4CD7C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A4EE1C_row, 0x6) {
    GT_STRUCT_BEGIN(Object_08A4EE1C_row, 0x6)
    GT_MEMBER(u16, row_kind, 0x0);
    GT_MEMBER(u16, f4, 0x4);
};

GT_STRUCT(Object_08A4CDD8, 0xa8) {
    GT_STRUCT_BEGIN(Object_08A4CDD8, 0xa8)
    GT_MEMBER(float, origin_x, 0x0);
    GT_MEMBER(float, view_y, 0x4);
    GT_MEMBER(float, right_bound, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float, x0, 0x10);
    GT_MEMBER(float, x1, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(float, x_scale, 0x20);
    GT_MEMBER(float, y_scale, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, y_position, 0x2c);
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, max_width, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(u32, colour, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, f44, 0x44);
    GT_MEMBER(float, base_y, 0x48);
    GT_MEMBER(float, view_top, 0x4c);
    GT_MEMBER(float, high_y, 0x50);
    GT_MEMBER(float, f54, 0x54);
    GT_MEMBER(u32, flags, 0x58);
    GT_MEMBER(float, f5C, 0x5c);
    GT_MEMBER(float, f60, 0x60);
    GT_MEMBER(float, extra_width, 0x64);
    GT_MEMBER(float, line_height, 0x68);
    GT_MEMBER(u32, f6C, 0x6c);
    GT_MEMBER(u32, next_index, 0x70);
    GT_MEMBER(u32, draw_level, 0x74);
    GT_MEMBER(Ptr<Object_08A50288>, font_table, 0x78);
    GT_MEMBER(float, width, 0x7c);
    GT_MEMBER(float, height, 0x80);
    GT_MEMBER(u32, first_palette, 0x84);
    GT_MEMBER(u32, second_palette, 0x88);
    GT_MEMBER(u32, previous_palette, 0x8c);
    GT_MEMBER(Object_08A4EE1C_row, row, 0x90);
    GT_MEMBER(Ptr<Object_08A4EE1C_entry>, entries, 0x98);
    GT_MEMBER(u32, entry_count, 0x9c);
    GT_MEMBER(float, fA0, 0xa0);
    GT_MEMBER(Ptr<Object_08A4DC8C>, fA4, 0xa4);
};

GT_STRUCT(Object_08A4CE38, 0x40) {
    GT_STRUCT_BEGIN(Object_08A4CE38, 0x40)
    GT_MEMBER(u32, first_colour, 0x3c);
};

GT_STRUCT(Object_08A4CE60, 0x44) {
    GT_STRUCT_BEGIN(Object_08A4CE60, 0x44)
    GT_MEMBER(u32, second_colour, 0x40);
};

GT_STRUCT(Object_08A4CE88, 0x48) {
    GT_STRUCT_BEGIN(Object_08A4CE88, 0x48)
    GT_MEMBER(u32, f44, 0x44);
};

GT_STRUCT(Object_08A4CEB4, 0x48) {
    GT_STRUCT_BEGIN(Object_08A4CEB4, 0x48)
    GT_MEMBER(u32, third_colour, 0x44);
};

GT_STRUCT(Object_08A4CEDC, 0x54) {
    GT_STRUCT_BEGIN(Object_08A4CEDC, 0x54)
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, progress, 0x28);
    GT_MEMBER(float, offset_x, 0x48);
    GT_MEMBER(float, width, 0x50);
};

GT_STRUCT(Object_08A4CFAC, 0x6c) {
    GT_STRUCT_BEGIN(Object_08A4CFAC, 0x6c)
    GT_MEMBER(u32, flags, 0x58);
    GT_MEMBER(u32, f64, 0x64);
    GT_MEMBER(u32, f68, 0x68);
};

GT_STRUCT(Object_08A4D0E8_locals, 0x54) {
    GT_STRUCT_BEGIN(Object_08A4D0E8_locals, 0x54)
    GT_MEMBER(u32, line_count, 0x0);
    GT_MEMBER(u32, measure_flag, 0x4);
    GT_MEMBER(float, f50, 0x50);
};

GT_STRUCT(Object_08A4D2D4, 0x7c) {
    GT_STRUCT_BEGIN(Object_08A4D2D4, 0x7c)
    GT_MEMBER(Ptr<Object_08A50758>, font_list, 0x78);
};

GT_STRUCT(Object_08A4D2F0, 0x7c) {
    GT_STRUCT_BEGIN(Object_08A4D2F0, 0x7c)
    GT_MEMBER(Ptr<Object_08A508E0>, font_list, 0x78);
};

GT_STRUCT(Object_08A4D2F8, 0x7c) {
    GT_STRUCT_BEGIN(Object_08A4D2F8, 0x7c)
    GT_MEMBER(Ptr<Object_08A503C8>, font_list, 0x78);
};

GT_STRUCT(Object_08A4D300, 0x7c) {
    GT_STRUCT_BEGIN(Object_08A4D300, 0x7c)
    GT_MEMBER(Ptr<Object_08A503E4>, member, 0x78);
};

GT_STRUCT(Object_08A4D37C_singleton, 0x4) {
    GT_STRUCT_BEGIN(Object_08A4D37C_singleton, 0x4)
    GT_MEMBER(Ptr<Object_08A4CD1C>, instance, 0x0);
};

GT_STRUCT(Object_08A4D508_singleton, 0x4) {
    GT_STRUCT_BEGIN(Object_08A4D508_singleton, 0x4)
    GT_MEMBER(Ptr<Object_08A4CD1C>, f0, 0x0);
};

GT_STRUCT(Object_08A4D57C_1, 0x2) {
    GT_STRUCT_BEGIN(Object_08A4D57C_1, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08A4D6C8, 0x40) {
    GT_STRUCT_BEGIN(Object_08A4D6C8, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08A4D6F4, 0x44) {
    GT_STRUCT_BEGIN(Object_08A4D6F4, 0x44)
    GT_MEMBER(u32, f40, 0x40);
};

GT_STRUCT(Object_08A4D720, 0x5c) {
    GT_STRUCT_BEGIN(Object_08A4D720, 0x5c)
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, position_y, 0x2c);
    GT_MEMBER(u32, flags, 0x58);
};

GT_STRUCT(Object_08A4D9EC, 0x3c) {
    GT_STRUCT_BEGIN(Object_08A4D9EC, 0x3c)
    GT_MEMBER(float, end_x, 0x34);
    GT_MEMBER(float, end_y, 0x38);
};

GT_STRUCT(Object_08A4DBA4, 0xa8) {
    GT_STRUCT_BEGIN(Object_08A4DBA4, 0xa8)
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
    GT_MEMBER(u32, first_colour, 0x3c);
    GT_MEMBER(u32, second_colour, 0x40);
    GT_MEMBER(u32, third_colour, 0x44);
    GT_MEMBER(float, f48, 0x48);
    GT_MEMBER(float, f4C, 0x4c);
    GT_MEMBER(float, f50, 0x50);
    GT_MEMBER(float, f54, 0x54);
    GT_MEMBER(u32, flags, 0x58);
    GT_MEMBER(float, f7C, 0x7c);
    GT_MEMBER(float, f80, 0x80);
    GT_MEMBER(u16, f94, 0x94);
    GT_MEMBER(u32, f98, 0x98);
    GT_MEMBER(u32, f9C, 0x9c);
    GT_MEMBER(float, fA0, 0xa0);
    GT_MEMBER(u32, fA4, 0xa4);
};

GT_STRUCT(Object_08A4DC8C, 0x10) {
    GT_STRUCT_BEGIN(Object_08A4DC8C, 0x10)
    GT_MEMBER(s8, record_count, 0x7);
    GT_MEMBER(Ptr<Object_08A4DD0C_answer>, answer, 0x8);
    GT_MEMBER(Ptr<Object_08A4DC8C_record>, record_table, 0xc);
};

GT_STRUCT(Object_08A4DC8C_record, 0xa) {
    GT_STRUCT_BEGIN(Object_08A4DC8C_record, 0xa)
    GT_MEMBER(s16, key, 0x0);
};

GT_STRUCT(Object_08A4DD0C_answer, 0x20) {
    GT_STRUCT_BEGIN(Object_08A4DD0C_answer, 0x20)
    GT_MEMBER(Ptr<Object_08AF6CE0>, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A4DD6C, 0x10) {
    GT_STRUCT_BEGIN(Object_08A4DD6C, 0x10)
    GT_MEMBER(Ptr<Object_0890153C>, record_offset, 0x8);
    GT_MEMBER(u32, end_offset, 0xc);
};

GT_STRUCT(Object_08A4DE78, 0x28) {
    GT_STRUCT_BEGIN(Object_08A4DE78, 0x28)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08A4CDD8>, layout_target, 0x20);
    GT_MEMBER(u8, f24, 0x24);
};

GT_STRUCT(Object_08A4DF6C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A4DF6C_1, 0x4)
    GT_MEMBER(u32, position, 0x0);
};

GT_STRUCT(Object_08A4DFB4, 0x28) {
    GT_STRUCT_BEGIN(Object_08A4DFB4, 0x28)
    GT_MEMBER(u32, layout, 0x20);
    GT_MEMBER(u8, f24, 0x24);
};

GT_STRUCT(Object_08A4DFB4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A4DFB4_1, 0x4)
    GT_MEMBER(Ptr<u8>, cursor, 0x0);
};

GT_STRUCT(Object_08A4E01C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A4E01C_1, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_08A4E6F4_entry, 0x10) {
    GT_STRUCT_BEGIN(Object_08A4E6F4_entry, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u16, kind, 0xc);
};

GT_STRUCT(Object_08A4E6F4_info, 0xa) {
    GT_STRUCT_BEGIN(Object_08A4E6F4_info, 0xa)
    GT_MEMBER(s16, u_start, 0x2);
    GT_MEMBER(s16, v_start, 0x4);
    GT_MEMBER(s16, half_x, 0x6);
    GT_MEMBER(s16, half_y, 0x8);
};

GT_STRUCT(Object_08A4E6F4_placed, 0x8) {
    GT_STRUCT_BEGIN(Object_08A4E6F4_placed, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08A4E6F4_placed_v2, 0x8) {
    GT_STRUCT_BEGIN(Object_08A4E6F4_placed_v2, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08A4EE1C_1, 0x6) {
    GT_STRUCT_BEGIN(Object_08A4EE1C_1, 0x6)
    GT_MEMBER(u16, kind, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u16, f4, 0x4);
};

GT_STRUCT(Object_08A4EE1C_entry, 0x10) {
    GT_STRUCT_BEGIN(Object_08A4EE1C_entry, 0x10)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, y_position, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u16, fC, 0xc);
};

GT_STRUCT(Object_08A4EE1C_record, 0x8) {
    GT_STRUCT_BEGIN(Object_08A4EE1C_record, 0x8)
    GT_MEMBER(s16, f6, 0x6);
};

GT_STRUCT(Object_08A4EE1C_record_v2, 0x6) {
    GT_STRUCT_BEGIN(Object_08A4EE1C_record_v2, 0x6)
    GT_MEMBER(s8, f0, 0x0);
    GT_MEMBER(s8, f1, 0x1);
    GT_MEMBER(s8, f2, 0x2);
    GT_MEMBER(s16, f4, 0x4);
};

GT_STRUCT(Object_08A4F3CC, 0x98) {
    GT_STRUCT_BEGIN(Object_08A4F3CC, 0x98)
    GT_MEMBER(u32, flags, 0x58);
    GT_MEMBER(u32, f90, 0x90);
    GT_MEMBER(u16, f94, 0x94);
};

GT_STRUCT(Object_08A4F4A8, 0x4) {
    GT_STRUCT_BEGIN(Object_08A4F4A8, 0x4)
    GT_MEMBER(u16, start, 0x0);
    GT_MEMBER(u16, end, 0x2);
};

GT_STRUCT(Object_08A4F4A8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A4F4A8_1, 0x4)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, end, 0x2);
};

GT_STRUCT(Object_08A4F4D8_entry, 0x6) {
    GT_STRUCT_BEGIN(Object_08A4F4D8_entry, 0x6)
    GT_MEMBER(u16, start_offset, 0x0);
};

GT_STRUCT(Object_08A4F5C0_found, 0x6) {
    GT_STRUCT_BEGIN(Object_08A4F5C0_found, 0x6)
    GT_MEMBER(u16, source_base, 0x0);
    GT_MEMBER(u16, target_base, 0x4);
};

GT_STRUCT(Object_08A4F6EC, 0x10) {
    GT_STRUCT_BEGIN(Object_08A4F6EC, 0x10)
    GT_MEMBER(u32, next, 0x8);
    GT_MEMBER(u32, first_array, 0xc);
};

GT_STRUCT(Object_08A4F73C, 0x14) {
    GT_STRUCT_BEGIN(Object_08A4F73C, 0x14)
    GT_MEMBER(Ptr<u8>, name, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u32, base, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u16, size, 0x12);
};

GT_STRUCT(Object_08A4F750_1, 0x6) {
    GT_STRUCT_BEGIN(Object_08A4F750_1, 0x6)
    GT_MEMBER(u16, index, 0x2);
    GT_MEMBER(u16, f4, 0x4);
};

GT_STRUCT(Object_08A4F76C, 0x14) {
    GT_STRUCT_BEGIN(Object_08A4F76C, 0x14)
    GT_MEMBER(Ptr<Object_08838DA8_1>, string_data, 0x0);
    GT_MEMBER(u8, flags, 0x4);
    GT_MEMBER(u8, kind, 0x5);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, f7, 0x7);
    GT_MEMBER(u32, entries, 0x8);
    GT_MEMBER(Ptr<Object_08A4F784_slot>, slots, 0xc);
    GT_MEMBER(u16, f10, 0x10);
    GT_MEMBER(u16, entry_size, 0x12);
};

GT_STRUCT(Object_08A4F784_slot, 0x8) {
    GT_STRUCT_BEGIN(Object_08A4F784_slot, 0x8)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
    GT_MEMBER(u8, f2, 0x2);
    GT_MEMBER(u8, f3, 0x3);
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(u16, f6, 0x6);
};

GT_STRUCT(Object_08A4F8B4_entry, 0x14) {
    GT_STRUCT_BEGIN(Object_08A4F8B4_entry, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, scale, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Ptr<Object_08838DA8_1>, key, 0x10);
};

GT_STRUCT(Object_08A4FA18_row, 0x6) {
    GT_STRUCT_BEGIN(Object_08A4FA18_row, 0x6)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, end_index, 0x2);
};

GT_STRUCT(Object_08A4FC60, 0x14) {
    GT_STRUCT_BEGIN(Object_08A4FC60, 0x14)
    GT_MEMBER(Ptr<u8>, name, 0x0);
    GT_MEMBER(u32, string, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08A4FCBC, 0x14) {
    GT_STRUCT_BEGIN(Object_08A4FCBC, 0x14)
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u8, f5, 0x5);
    GT_MEMBER(u8, f6, 0x6);
    GT_MEMBER(u8, f7, 0x7);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u16, total, 0x10);
    GT_MEMBER(u16, f12, 0x12);
};

GT_STRUCT(Object_08A4FD54, 0x4) {
    GT_STRUCT_BEGIN(Object_08A4FD54, 0x4)
    GT_MEMBER(u32, head, 0x0);
};

GT_STRUCT(Object_08A4FF28_result, 0xc) {
    GT_STRUCT_BEGIN(Object_08A4FF28_result, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A4FFF8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A4FFF8_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(mBlob, 0x20) {
    GT_STRUCT_BEGIN(mBlob, 0x20)
    GT_MEMBER(Ptr<Object_0880D054_2>, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Ptr<Object_0880D054_2>, buffer, 0x14);
    GT_MEMBER(u32, size, 0x18);
    GT_MEMBER(u8, ownership_flag, 0x1c);
};

GT_STRUCT(mCipher, 0x14) {
    GT_STRUCT_BEGIN(mCipher, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
};

GT_STRUCT(mDomNode, 0x48) {
    GT_STRUCT_BEGIN(mDomNode, 0x48)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Object_0896BF44, item_map, 0x14);
};

GT_STRUCT(mDomNodeList, 0x20) {
    GT_STRUCT_BEGIN(mDomNodeList, 0x20)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Object_08A41088_tail, f14, 0x14);
};

GT_STRUCT(mGamePort, 0x10c) {
    GT_STRUCT_BEGIN(mGamePort, 0x10c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f108, 0x108);
};

}  // namespace gt::game
