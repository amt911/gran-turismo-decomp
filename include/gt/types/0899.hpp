// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_0899000C, 0x4c4) {
    GT_STRUCT_BEGIN(Object_0899000C, 0x4c4)
    GT_MEMBER(u32, flags, 0xe0);
    GT_MEMBER(u32, f120, 0x120);
    GT_MEMBER(u8, f166, 0x166);
    GT_MEMBER(u8, f168, 0x168);
    GT_MEMBER(u32, f16C, 0x16c);
    GT_MEMBER(u8, f1F4, 0x1f4);
    GT_MEMBER(u32, f220, 0x220);
    GT_MEMBER(u32, f224, 0x224);
    GT_MEMBER(u32, f228, 0x228);
    GT_MEMBER(u32, f4A8, 0x4a8);
    GT_MEMBER(u32, f4AC, 0x4ac);
    GT_MEMBER(u32, f4B0, 0x4b0);
    GT_MEMBER(u32, f4B4, 0x4b4);
    GT_MEMBER(u32, f4B8, 0x4b8);
    GT_MEMBER(u32, f4BC, 0x4bc);
    GT_MEMBER(u8, f4C0, 0x4c0);
};

GT_STRUCT(Object_089905CC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089905CC_object, 0x4)
    GT_MEMBER(Ptr<Object_089905CC_table>, f0, 0x0);
};

GT_STRUCT(Object_089905CC_record, 0x170) {
    GT_STRUCT_BEGIN(Object_089905CC_record, 0x170)
    GT_MEMBER(u32, f160, 0x160);
};

GT_STRUCT(Object_089905CC_record_v2, 0x1f8) {
    GT_STRUCT_BEGIN(Object_089905CC_record_v2, 0x1f8)
    GT_MEMBER(u32, f160, 0x160);
    GT_MEMBER(u8, f1F4, 0x1f4);
};

GT_STRUCT(Object_089905CC_table, 0x10) {
    GT_STRUCT_BEGIN(Object_089905CC_table, 0x10)
    GT_MEMBER(u32, method, 0xc);
};

GT_STRUCT(Object_08990D6C_game_global, 0x4) {
    GT_STRUCT_BEGIN(Object_08990D6C_game_global, 0x4)
    GT_MEMBER(Ptr<Object_08990D6C_global>, f0, 0x0);
};

GT_STRUCT(Object_08990D6C_global, 0x6c) {
    GT_STRUCT_BEGIN(Object_08990D6C_global, 0x6c)
    GT_MEMBER(float, scale, 0x24);
    GT_MEMBER(float, f68, 0x68);
};

GT_STRUCT(Object_089916A4, 0x1c) {
    GT_STRUCT_BEGIN(Object_089916A4, 0x1c)
    GT_MEMBER(float, timer, 0x14);
    GT_MEMBER(u8, f18, 0x18);
};

GT_STRUCT(Object_089916D0, 0x19) {
    GT_STRUCT_BEGIN(Object_089916D0, 0x19)
    GT_MEMBER(u8, f18, 0x18);
};

GT_STRUCT(Object_089916D8, 0x1c) {
    GT_STRUCT_BEGIN(Object_089916D8, 0x1c)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u8, f18, 0x18);
};

GT_STRUCT(Object_08991794, 0x3c) {
    GT_STRUCT_BEGIN(Object_08991794, 0x3c)
    GT_MEMBER(Ptr<Object_08991794_0>, f0, 0x0);
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08991794_0, 0x10c) {
    GT_STRUCT_BEGIN(Object_08991794_0, 0x10c)
    GT_MEMBER(u32, f108, 0x108);
};

GT_STRUCT(Object_08991888_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08991888_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08991C34_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08991C34_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08991E44_area, 0x14) {
    GT_STRUCT_BEGIN(Object_08991E44_area, 0x14)
    GT_MEMBER(Ptr<Object_08991E44_result>, head, 0xc);
    GT_MEMBER(Ptr<Object_08991E44_result>, f10, 0x10);
};

GT_STRUCT(Object_08991E44_result, 0x64) {
    GT_STRUCT_BEGIN(Object_08991E44_result, 0x64)
    GT_MEMBER(Ptr<Object_08991E44_table>, table, 0x0);
    GT_MEMBER(Ptr<Object_08991E44_result>, next, 0x54);
    GT_MEMBER(u32, flags, 0x60);
};

GT_STRUCT(Object_08991E44_table, 0x1a0) {
    GT_STRUCT_BEGIN(Object_08991E44_table, 0x1a0)
    GT_MEMBER(u32, f19C, 0x19c);
};

GT_STRUCT(Object_08991EC4_object_method, 0x4) {
    GT_STRUCT_BEGIN(Object_08991EC4_object_method, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0899261C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0899261C_1, 0x4)
    GT_MEMBER(Ptr<Object_0899261C_1_0>, method_table, 0x0);
};

GT_STRUCT(Object_0899261C_1_0, 0x170) {
    GT_STRUCT_BEGIN(Object_0899261C_1_0, 0x170)
    GT_MEMBER(u32, f16C, 0x16c);
};

GT_STRUCT(Object_089926E8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089926E8_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08992754_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08992754_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089929EC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089929EC_1, 0x4)
    GT_MEMBER(Ptr<Object_089929EC_1_0>, f0, 0x0);
};

GT_STRUCT(Object_089929EC_1_0, 0x170) {
    GT_STRUCT_BEGIN(Object_089929EC_1_0, 0x170)
    GT_MEMBER(u32, f16C, 0x16c);
};

GT_STRUCT(Object_08993278_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08993278_1, 0xc)
    GT_MEMBER(u32, offset, 0x4);
    GT_MEMBER(u32, packed, 0x8);
};

GT_STRUCT(Object_08993278_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08993278_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08993278_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08993278_slot, 0x4)
    GT_MEMBER(u32, method, 0x0);
};

GT_STRUCT(Object_089932B4, 0x138) {
    GT_STRUCT_BEGIN(Object_089932B4, 0x138)
    GT_MEMBER(u8, f124, 0x124);
    GT_MEMBER(u32, f128, 0x128);
    GT_MEMBER(u32, f134, 0x134);
};

GT_STRUCT(Object_089932B4_1, 0x138) {
    GT_STRUCT_BEGIN(Object_089932B4_1, 0x138)
    GT_MEMBER(u8, f124, 0x124);
    GT_MEMBER(u32, f128, 0x128);
    GT_MEMBER(u32, f134, 0x134);
};

GT_STRUCT(Object_08993304_source_add_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_08993304_source_add_entry, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08993668_result, 0x20) {
    GT_STRUCT_BEGIN(Object_08993668_result, 0x20)
    GT_MEMBER(u8[4], f0, 0x0);
    GT_MEMBER(u32, is_valid, 0x4);
    GT_MEMBER(float, width_ratio, 0x14);
    GT_MEMBER(float, height_ratio, 0x18);
    GT_MEMBER(u8, end_active, 0x1c);
    GT_MEMBER(u8, other_row_active, 0x1d);
};

GT_STRUCT(Object_08993928_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08993928_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089939D4, 0x144) {
    GT_STRUCT_BEGIN(Object_089939D4, 0x144)
    GT_MEMBER(Ptr<Object_08808D54>, entry, 0xf4);
    GT_MEMBER(u32, f120, 0x120);
    GT_MEMBER(Ptr<Object_08808D54>, f138, 0x138);
    GT_MEMBER(Ptr<Object_08808D54>, f13C, 0x13c);
    GT_MEMBER(Ptr<Object_08808D54>, f140, 0x140);
};

GT_STRUCT(Object_089941F0_answer, 0x18) {
    GT_STRUCT_BEGIN(Object_089941F0_answer, 0x18)
    GT_MEMBER(u32, property_map, 0x14);
};

GT_STRUCT(Object_08994294, 0x138) {
    GT_STRUCT_BEGIN(Object_08994294, 0x138)
    GT_MEMBER(u32, f134, 0x134);
};

GT_STRUCT(Object_08994718_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08994718_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089947C4, 0x11c) {
    GT_STRUCT_BEGIN(Object_089947C4, 0x11c)
    GT_MEMBER(u32, h_adjustment, 0x118);
};

GT_STRUCT(Object_0899485C, 0x120) {
    GT_STRUCT_BEGIN(Object_0899485C, 0x120)
    GT_MEMBER(u32, v_adjustment, 0x11c);
};

GT_STRUCT(Object_089950FC_1, 0xc) {
    GT_STRUCT_BEGIN(Object_089950FC_1, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, packed, 0x8);
};

GT_STRUCT(Object_089950FC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089950FC_object, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_089950FC_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_089950FC_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089952BC, 0x124) {
    GT_STRUCT_BEGIN(Object_089952BC, 0x124)
    GT_MEMBER(u32, oriented_adjustment, 0x120);
};

GT_STRUCT(Object_08995310_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08995310_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089953B4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089953B4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089959D4_answer, 0x18) {
    GT_STRUCT_BEGIN(Object_089959D4_answer, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08995CB0, 0x24) {
    GT_STRUCT_BEGIN(Object_08995CB0, 0x24)
    GT_MEMBER(float, curve_length, 0x20);
};

GT_STRUCT(Object_08995CB8, 0x148) {
    GT_STRUCT_BEGIN(Object_08995CB8, 0x148)
    GT_MEMBER(float, f134, 0x134);
    GT_MEMBER(float, f144, 0x144);
};

GT_STRUCT(Object_08995D30, 0x14c) {
    GT_STRUCT_BEGIN(Object_08995D30, 0x14c)
    GT_MEMBER(float, f138, 0x138);
    GT_MEMBER(float, bound_y, 0x148);
};

GT_STRUCT(Object_08995DA8_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08995DA8_result, 0x4)
    GT_MEMBER(u32, holder, 0x0);
};

GT_STRUCT(Object_08995DA8, 0x184) {
    GT_STRUCT_BEGIN(Object_08995DA8, 0x184)
    GT_MEMBER(Object_08995DA8_result, f180, 0x180);
};

GT_STRUCT(Object_08995EA0_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08995EA0_1, 0xc)
    GT_MEMBER(u32, offset, 0x4);
    GT_MEMBER(u32, packed, 0x8);
};

GT_STRUCT(Object_08995EA0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08995EA0_object, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08995EA0_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08995EA0_slot, 0x4)
    GT_MEMBER(u32, method, 0x0);
};

GT_STRUCT(Object_089961B4, 0x24) {
    GT_STRUCT_BEGIN(Object_089961B4, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_089961CC, 0x24) {
    GT_STRUCT_BEGIN(Object_089961CC, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_089961E4_2, 0x8) {
    GT_STRUCT_BEGIN(Object_089961E4_2, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_089961E4_next_a0, 0x8) {
    GT_STRUCT_BEGIN(Object_089961E4_next_a0, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08996200, 0x130) {
    GT_STRUCT_BEGIN(Object_08996200, 0x130)
    GT_MEMBER(u32, mode_bits, 0x12c);
};

GT_STRUCT(Object_08996250_1, 0x124) {
    GT_STRUCT_BEGIN(Object_08996250_1, 0x124)
    GT_MEMBER(u32, scroll_mode_key, 0x120);
};

GT_STRUCT(Object_089962B8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089962B8_1, 0x4)
    GT_MEMBER(Ptr<u8>, scroll_mode_name, 0x0);
};

GT_STRUCT(Object_0899639C, 0x130) {
    GT_STRUCT_BEGIN(Object_0899639C, 0x130)
    GT_MEMBER(u32, mode_bits, 0x12c);
};

GT_STRUCT(Object_08996438_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08996438_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089964C4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_089964C4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_089965F0, 0x14c) {
    GT_STRUCT_BEGIN(Object_089965F0, 0x14c)
    GT_MEMBER(Ptr<Object_08808D54>, f130, 0x130);
    GT_MEMBER(float, f134, 0x134);
    GT_MEMBER(float, f138, 0x138);
    GT_MEMBER(float, inner_width, 0x144);
    GT_MEMBER(float, f148, 0x148);
};

GT_STRUCT(Object_08996DF4, 0x4) {
    GT_STRUCT_BEGIN(Object_08996DF4, 0x4)
    GT_MEMBER(Ptr<Object_08996DF4_first>, f0, 0x0);
};

GT_STRUCT(Object_08996DF4_first, 0x4) {
    GT_STRUCT_BEGIN(Object_08996DF4_first, 0x4)
    GT_MEMBER(Ptr<Object_08996DF4_first_table>, method_table, 0x0);
};

GT_STRUCT(Object_08996DF4_first_table, 0x8c) {
    GT_STRUCT_BEGIN(Object_08996DF4_first_table, 0x8c)
    GT_MEMBER(u32, first_method, 0x88);
};

GT_STRUCT(Object_08996F50, 0x0) {
    GT_STRUCT_BEGIN(Object_08996F50, 0x0)
};

GT_STRUCT(Object_08996F50_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08996F50_1, 0x4)
    GT_MEMBER(u32, held_reference, 0x0);
};

GT_STRUCT(Object_08997034_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08997034_1, 0x8)
    GT_MEMBER(Ptr<Object_08997034_container>, container, 0x0);
    GT_MEMBER(Ptr<Object_089976AC_object>, follow_path_object, 0x4);
};

GT_STRUCT(Object_08997034_again, 0x4) {
    GT_STRUCT_BEGIN(Object_08997034_again, 0x4)
    GT_MEMBER(Ptr<Object_08997034_again_0>, method_table, 0x0);
};

GT_STRUCT(Object_08997034_again_0, 0x88) {
    GT_STRUCT_BEGIN(Object_08997034_again_0, 0x88)
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(Object_08997034_base, 0x8) {
    GT_STRUCT_BEGIN(Object_08997034_base, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08997034_base_v3, 0xc) {
    GT_STRUCT_BEGIN(Object_08997034_base_v3, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08997034_container, 0x4) {
    GT_STRUCT_BEGIN(Object_08997034_container, 0x4)
    GT_MEMBER(Ptr<Object_08997034_container_0>, method_table, 0x0);
};

GT_STRUCT(Object_08997034_container_0, 0x88) {
    GT_STRUCT_BEGIN(Object_08997034_container_0, 0x88)
    GT_MEMBER(u32, f7C, 0x7c);
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(Object_08997034_first, 0x4) {
    GT_STRUCT_BEGIN(Object_08997034_first, 0x4)
    GT_MEMBER(Ptr<Object_08997034_first_0>, method_table, 0x0);
};

GT_STRUCT(Object_08997034_first_0, 0x88) {
    GT_STRUCT_BEGIN(Object_08997034_first_0, 0x88)
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(Object_08997034_object_158, 0xc) {
    GT_STRUCT_BEGIN(Object_08997034_object_158, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08997034_object, 0x164) {
    GT_STRUCT_BEGIN(Object_08997034_object, 0x164)
    GT_MEMBER(u32, f12C, 0x12c);
    GT_MEMBER(Object_08997034_object_158[1], f158, 0x158);
};

GT_STRUCT(Object_08997034_object_v2, 0x15c) {
    GT_STRUCT_BEGIN(Object_08997034_object_v2, 0x15c)
    GT_MEMBER(u32, f12C, 0x12c);
    GT_MEMBER(Object_08997034_base_v3[1], f150, 0x150);
};

GT_STRUCT(Object_08997034_part, 0x4) {
    GT_STRUCT_BEGIN(Object_08997034_part, 0x4)
    GT_MEMBER(Ptr<Object_08997034_part_0>, method_table, 0x0);
};

GT_STRUCT(Object_08997034_part2, 0x4) {
    GT_STRUCT_BEGIN(Object_08997034_part2, 0x4)
    GT_MEMBER(Ptr<Object_08997034_part2_0>, method_table, 0x0);
};

GT_STRUCT(Object_08997034_part2_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08997034_part2_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08997034_part_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08997034_part_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08997034_source, 0x8) {
    GT_STRUCT_BEGIN(Object_08997034_source, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08997034_tail, 0x8) {
    GT_STRUCT_BEGIN(Object_08997034_tail, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, high, 0x4);
};

GT_STRUCT(Object_089976AC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_089976AC_object, 0x4)
    GT_MEMBER(Ptr<Object_089976AC_table>, method_table, 0x0);
};

GT_STRUCT(Object_089976AC_table, 0x34) {
    GT_STRUCT_BEGIN(Object_089976AC_table, 0x34)
    GT_MEMBER(u32, method, 0x30);
};

GT_STRUCT(Object_08997794_node, 0x10) {
    GT_STRUCT_BEGIN(Object_08997794_node, 0x10)
    GT_MEMBER(u32, text_id, 0x0);
    GT_MEMBER(Ptr<Object_08997794_node>, next, 0xc);
};

GT_STRUCT(Object_089978C8_answer, 0x18) {
    GT_STRUCT_BEGIN(Object_089978C8_answer, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_0899796C_record, 0xc) {
    GT_STRUCT_BEGIN(Object_0899796C_record, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08997D38_answer, 0xe4) {
    GT_STRUCT_BEGIN(Object_08997D38_answer, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08997D38_answer_2, 0x10) {
    GT_STRUCT_BEGIN(Object_08997D38_answer_2, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08997D38_focus, 0x13c) {
    GT_STRUCT_BEGIN(Object_08997D38_focus, 0x13c)
    GT_MEMBER(u32, flags, 0x138);
};

GT_STRUCT(Object_08997D38_list, 0x10) {
    GT_STRUCT_BEGIN(Object_08997D38_list, 0x10)
    GT_MEMBER(Ptr<Object_08995CB0>, begin, 0x8);
    GT_MEMBER(u32, end, 0xc);
};

GT_STRUCT(Object_08998560_global, 0x8) {
    GT_STRUCT_BEGIN(Object_08998560_global, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0899865C_pair_value, 0x8) {
    GT_STRUCT_BEGIN(Object_0899865C_pair_value, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08998838_entry, 0x7c) {
    GT_STRUCT_BEGIN(Object_08998838_entry, 0x7c)
    GT_MEMBER(Ptr<Object_08998838_entry>, next, 0x54);
    GT_MEMBER(Ptr<Object_08838DA8_1>, f78, 0x78);
};

GT_STRUCT(Object_08999214, 0x130) {
    GT_STRUCT_BEGIN(Object_08999214, 0x130)
    GT_MEMBER(u32, flags, 0x12c);
};

GT_STRUCT(Object_08999214_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08999214_1, 0x4)
    GT_MEMBER(Ptr<Object_08999214_vtable>, f0, 0x0);
};

GT_STRUCT(Object_08999214_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_08999214_vtable, 0xc)
    GT_MEMBER(u32, method, 0x8);
};

GT_STRUCT(Object_08999370_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08999370_1, 0x4)
    GT_MEMBER(Ptr<Object_08999370_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08999370_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_08999370_vtable, 0xc)
    GT_MEMBER(u32, method, 0x8);
};

GT_STRUCT(Object_089996B8, 0x128) {
    GT_STRUCT_BEGIN(Object_089996B8, 0x128)
    GT_MEMBER(Ptr<Object_08808D54>, f124, 0x124);
};

GT_STRUCT(Object_089996B8_entry, 0x1c) {
    GT_STRUCT_BEGIN(Object_089996B8_entry, 0x1c)
    GT_MEMBER(float, f18, 0x18);
};

GT_STRUCT(Object_08999708_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08999708_1, 0xc)
    GT_MEMBER(u32, offset, 0x4);
    GT_MEMBER(u32, packed, 0x8);
};

GT_STRUCT(Object_08999708_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08999708_object, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08999708_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08999708_slot, 0x4)
    GT_MEMBER(u32, method, 0x0);
};

GT_STRUCT(Object_08999898_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08999898_slot, 0x4)
    GT_MEMBER(u32, held_object, 0x0);
};

GT_STRUCT(Object_089999CC, 0x13c) {
    GT_STRUCT_BEGIN(Object_089999CC, 0x13c)
    GT_MEMBER(Ptr<Object_089999CC_result>, node, 0x138);
};

GT_STRUCT(Object_089999CC_result, 0x8) {
    GT_STRUCT_BEGIN(Object_089999CC_result, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08999A28_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08999A28_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0899A048_record, 0x20) {
    GT_STRUCT_BEGIN(Object_0899A048_record, 0x20)
    GT_MEMBER(float, low, 0x14);
    GT_MEMBER(float, high, 0x18);
    GT_MEMBER(u8, f1C, 0x1c);
    GT_MEMBER(u8, first_widget_active, 0x1d);
};

GT_STRUCT(Object_0899A660_node, 0x10) {
    GT_STRUCT_BEGIN(Object_0899A660_node, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_0899A660_node>, next, 0xc);
};

GT_STRUCT(Object_0899A794_state, 0x18) {
    GT_STRUCT_BEGIN(Object_0899A794_state, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_0899A838, 0x124) {
    GT_STRUCT_BEGIN(Object_0899A838, 0x124)
    GT_MEMBER(u32, property_value, 0x120);
};

GT_STRUCT(Object_0899AA2C_1, 0xc) {
    GT_STRUCT_BEGIN(Object_0899AA2C_1, 0xc)
    GT_MEMBER(u32, offset, 0x4);
    GT_MEMBER(u32, packed, 0x8);
};

GT_STRUCT(Object_0899AA2C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0899AA2C_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0899AA2C_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_0899AA2C_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0899AAD0_entry, 0x8) {
    GT_STRUCT_BEGIN(Object_0899AAD0_entry, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_0899AC9C, 0x128) {
    GT_STRUCT_BEGIN(Object_0899AC9C, 0x128)
    GT_MEMBER(u32, flags, 0xe4);
    GT_MEMBER(s16[4], halfwords, 0x120);
};

GT_STRUCT(Object_0899AD34, 0xf8) {
    GT_STRUCT_BEGIN(Object_0899AD34, 0xf8)
    GT_MEMBER(Ptr<Object_08808D54>, first_child, 0xf4);
};

GT_STRUCT(Object_0899AE34_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0899AE34_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0899AEA0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0899AEA0_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0899B180_state, 0x18) {
    GT_STRUCT_BEGIN(Object_0899B180_state, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_0899B224, 0x3c) {
    GT_STRUCT_BEGIN(Object_0899B224, 0x3c)
    GT_MEMBER(Ptr<Object_0899B224_table>, method_table, 0x0);
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_0899B224_table, 0x10c) {
    GT_STRUCT_BEGIN(Object_0899B224_table, 0x10c)
    GT_MEMBER(u32, method, 0x108);
};

GT_STRUCT(Object_0899B49C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0899B49C_1, 0x4)
    GT_MEMBER(Ptr<Object_0899B49C_table>, method_table, 0x0);
};

GT_STRUCT(Object_0899B49C_table, 0xc) {
    GT_STRUCT_BEGIN(Object_0899B49C_table, 0xc)
    GT_MEMBER(u32, method, 0x8);
};

GT_STRUCT(Object_0899B7F8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0899B7F8_1, 0x4)
    GT_MEMBER(Ptr<Object_0899B7F8_table>, method_table, 0x0);
};

GT_STRUCT(Object_0899B7F8_table, 0xc) {
    GT_STRUCT_BEGIN(Object_0899B7F8_table, 0xc)
    GT_MEMBER(u32, method, 0x8);
};

GT_STRUCT(Object_0899B94C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0899B94C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0899B9D8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0899B9D8_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0899BB04, 0x0) {
    GT_STRUCT_BEGIN(Object_0899BB04, 0x0)
};

GT_STRUCT(Object_0899BB04_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0899BB04_1, 0x4)
    GT_MEMBER(u32, held_reference, 0x0);
};

GT_STRUCT(Object_0899BD6C_3, 0x14) {
    GT_STRUCT_BEGIN(Object_0899BD6C_3, 0x14)
    GT_MEMBER(u32, holder, 0x4);
};

GT_STRUCT(Object_0899BEC0_from, 0x4) {
    GT_STRUCT_BEGIN(Object_0899BEC0_from, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0899C2B0, 0x0) {
    GT_STRUCT_BEGIN(Object_0899C2B0, 0x0)
};

GT_STRUCT(Object_0899C2B0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0899C2B0_1, 0x4)
    GT_MEMBER(u32, held_reference, 0x0);
};

GT_STRUCT(Object_0899C33C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0899C33C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0899CB44_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0899CB44_object, 0x4)
    GT_MEMBER(Ptr<Object_0899CB44_table>, method_table, 0x0);
};

GT_STRUCT(Object_0899CB44_table, 0xd0) {
    GT_STRUCT_BEGIN(Object_0899CB44_table, 0xd0)
    GT_MEMBER(u32, fCC, 0xcc);
};

GT_STRUCT(Object_0899CE20_3, 0x10) {
    GT_STRUCT_BEGIN(Object_0899CE20_3, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_0881E0AC_3, fC, 0xc);
};

GT_STRUCT(Object_0899CE20_unit, 0x20) {
    GT_STRUCT_BEGIN(Object_0899CE20_unit, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_0899CE20_unit_v2, 0x24) {
    GT_STRUCT_BEGIN(Object_0899CE20_unit_v2, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_0899D064, 0x124) {
    GT_STRUCT_BEGIN(Object_0899D064, 0x124)
    GT_MEMBER(float, f120, 0x120);
};

GT_STRUCT(Object_0899D06C, 0x168) {
    GT_STRUCT_BEGIN(Object_0899D06C, 0x168)
    GT_MEMBER(float, position, 0x120);
    GT_MEMBER(float, high, 0x124);
    GT_MEMBER(float, f128, 0x128);
    GT_MEMBER(u32, flags, 0x13c);
    GT_MEMBER(u32, position_bits, 0x148);
    GT_MEMBER(float, f14C, 0x14c);
    GT_MEMBER(float, target_value, 0x150);
    GT_MEMBER(Ptr<Object_0899FD68_has_listener>, listener, 0x164);
};

GT_STRUCT(Object_0899D0A8, 0x12c) {
    GT_STRUCT_BEGIN(Object_0899D0A8, 0x12c)
    GT_MEMBER(float, f124, 0x124);
    GT_MEMBER(float, f128, 0x128);
};

GT_STRUCT(Object_0899D0B0, 0x140) {
    GT_STRUCT_BEGIN(Object_0899D0B0, 0x140)
    GT_MEMBER(u32, f124, 0x124);
    GT_MEMBER(u32, f128, 0x128);
    GT_MEMBER(u32, f12C, 0x12c);
    GT_MEMBER(u32, f130, 0x130);
    GT_MEMBER(u32, f13C, 0x13c);
};

GT_STRUCT(Object_0899D0C8, 0x14c) {
    GT_STRUCT_BEGIN(Object_0899D0C8, 0x14c)
    GT_MEMBER(float, f148, 0x148);
};

GT_STRUCT(Object_0899D164, 0x138) {
    GT_STRUCT_BEGIN(Object_0899D164, 0x138)
    GT_MEMBER(float, f134, 0x134);
};

GT_STRUCT(Object_0899D16C, 0x138) {
    GT_STRUCT_BEGIN(Object_0899D16C, 0x138)
    GT_MEMBER(u32, number, 0x134);
};

GT_STRUCT(Object_0899D174, 0x138) {
    GT_STRUCT_BEGIN(Object_0899D174, 0x138)
    GT_MEMBER(float, base, 0x120);
    GT_MEMBER(float, divisor, 0x134);
};

GT_STRUCT(Object_0899D214, 0x138) {
    GT_STRUCT_BEGIN(Object_0899D214, 0x138)
    GT_MEMBER(float, base, 0x120);
    GT_MEMBER(float, f134, 0x134);
};

GT_STRUCT(Object_0899D540_2, 0x2c) {
    GT_STRUCT_BEGIN(Object_0899D540_2, 0x2c)
    GT_MEMBER(u32, item, 0x28);
};

GT_STRUCT(Object_0899D5D4_1, 0xc) {
    GT_STRUCT_BEGIN(Object_0899D5D4_1, 0xc)
    GT_MEMBER(u32, offset, 0x4);
    GT_MEMBER(u32, packed, 0x8);
};

GT_STRUCT(Object_0899D5D4_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0899D5D4_object, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_0899D5D4_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_0899D5D4_slot, 0x4)
    GT_MEMBER(u32, method, 0x0);
};

GT_STRUCT(Object_0899DCB4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0899DCB4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0899DDA0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0899DDA0_3, 0x4)
    GT_MEMBER(Ptr<Object_0899DDA0_3_0>, f0, 0x0);
};

GT_STRUCT(Object_0899DDA0_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_0899DDA0_3_0, 0x4)
    GT_MEMBER(Ptr<Object_0899DDA0_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_0899DDA0_3_0_0, 0x58) {
    GT_STRUCT_BEGIN(Object_0899DDA0_3_0_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_0899DF68_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0899DF68_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0899E1A8_answer, 0x18) {
    GT_STRUCT_BEGIN(Object_0899E1A8_answer, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_0899E6A8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0899E6A8_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0899E7A8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0899E7A8_3, 0x4)
    GT_MEMBER(Ptr<Object_0899E7A8_3_0>, f0, 0x0);
};

GT_STRUCT(Object_0899E7A8_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_0899E7A8_3_0, 0x4)
    GT_MEMBER(Ptr<Object_0899E7A8_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_0899E7A8_3_0_0, 0x58) {
    GT_STRUCT_BEGIN(Object_0899E7A8_3_0_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_0899E9A8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0899E9A8_3, 0x4)
    GT_MEMBER(Ptr<Object_0899E9A8_held>, held_object, 0x0);
};

GT_STRUCT(Object_0899E9A8_held, 0x4) {
    GT_STRUCT_BEGIN(Object_0899E9A8_held, 0x4)
    GT_MEMBER(Ptr<Object_0899E9A8_held_0>, method_table, 0x0);
};

GT_STRUCT(Object_0899E9A8_held_0, 0x58) {
    GT_STRUCT_BEGIN(Object_0899E9A8_held_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_0899EC14_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0899EC14_3, 0x4)
    GT_MEMBER(Ptr<Object_0899EC14_3_0>, f0, 0x0);
};

GT_STRUCT(Object_0899EC14_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_0899EC14_3_0, 0x4)
    GT_MEMBER(Ptr<Object_0899EC14_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_0899EC14_3_0_0, 0x58) {
    GT_STRUCT_BEGIN(Object_0899EC14_3_0_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_0899EF08_object, 0x134) {
    GT_STRUCT_BEGIN(Object_0899EF08_object, 0x134)
    GT_MEMBER(float, f130, 0x130);
};

GT_STRUCT(Object_0899EF08_object_v2, 0x134) {
    GT_STRUCT_BEGIN(Object_0899EF08_object_v2, 0x134)
    GT_MEMBER(float, f130, 0x130);
};

GT_STRUCT(Object_0899EFFC_holder, 0x28) {
    GT_STRUCT_BEGIN(Object_0899EFFC_holder, 0x28)
    GT_MEMBER(Object_08B8A03C, f14, 0x14);
};

GT_STRUCT(Object_0899EFFC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0899EFFC_object, 0x4)
    GT_MEMBER(Ptr<Object_0899EFFC_table>, f0, 0x0);
};

GT_STRUCT(Object_0899EFFC_table, 0x88) {
    GT_STRUCT_BEGIN(Object_0899EFFC_table, 0x88)
    GT_MEMBER(u32, method, 0x84);
};

GT_STRUCT(Object_0899EFFC_temporary_read_float, 0x4) {
    GT_STRUCT_BEGIN(Object_0899EFFC_temporary_read_float, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0899F3D4_object, 0x13c) {
    GT_STRUCT_BEGIN(Object_0899F3D4_object, 0x13c)
    GT_MEMBER(float, f138, 0x138);
};

GT_STRUCT(Object_0899F3D4_object_v2, 0x13c) {
    GT_STRUCT_BEGIN(Object_0899F3D4_object_v2, 0x13c)
    GT_MEMBER(float, f138, 0x138);
};

GT_STRUCT(Object_0899F4C8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_0899F4C8_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0899F4C8_object, 0x140) {
    GT_STRUCT_BEGIN(Object_0899F4C8_object, 0x140)
    GT_MEMBER(u32, f13C, 0x13c);
};

GT_STRUCT(Object_0899F4C8_object_v2, 0x140) {
    GT_STRUCT_BEGIN(Object_0899F4C8_object_v2, 0x140)
    GT_MEMBER(u32, f13C, 0x13c);
};

GT_STRUCT(Object_0899F5CC_object, 0x140) {
    GT_STRUCT_BEGIN(Object_0899F5CC_object, 0x140)
    GT_MEMBER(u32, flags, 0x13c);
};

GT_STRUCT(Object_0899FD68_has_listener, 0x4) {
    GT_STRUCT_BEGIN(Object_0899FD68_has_listener, 0x4)
    GT_MEMBER(Ptr<Object_0899FD68_table>, f0, 0x0);
};

GT_STRUCT(Object_0899FD68_table, 0xd0) {
    GT_STRUCT_BEGIN(Object_0899FD68_table, 0xd0)
    GT_MEMBER(u32, method, 0xcc);
};

GT_STRUCT(Object_0899FED4_2, 0x40) {
    GT_STRUCT_BEGIN(Object_0899FED4_2, 0x40)
    GT_MEMBER(u32, key, 0x28);
    GT_MEMBER(u8, f3C, 0x3c);
};

GT_STRUCT(mIconBox, 0x1f0) {
    GT_STRUCT_BEGIN(mIconBox, 0x1f0)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, secondary_method_table, 0x38);
    GT_MEMBER(u32, fE0, 0xe0);
    GT_MEMBER(Object_089B8F38, attached_object, 0xe8);
    GT_MEMBER(u32[2], step_min, 0x12c);
    GT_MEMBER(float, interpolate_ratio, 0x134);
    GT_MEMBER(float, h_magnify, 0x138);
    GT_MEMBER(float, v_magnify, 0x13c);
    GT_MEMBER(float, x_scroll_point, 0x140);
    GT_MEMBER(float, y_scroll_point, 0x144);
    GT_MEMBER(u32, x_alignment, 0x148);
    GT_MEMBER(u32, y_alignment, 0x14c);
    GT_MEMBER(u32, flags, 0x150);
    GT_MEMBER(u32, column_count, 0x154);
    GT_MEMBER(u32, row_count, 0x158);
    GT_MEMBER(u32, holder, 0x15c);
    GT_MEMBER(float, f160, 0x160);
    GT_MEMBER(float, f164, 0x164);
    GT_MEMBER(Object_089E67FC_cursor, cursor, 0x180);
    GT_MEMBER(u32, f18C, 0x18c);
    GT_MEMBER(u32, preferred_object, 0x190);
    GT_MEMBER(u32, f194, 0x194);
    GT_MEMBER(u32, f198, 0x198);
    GT_MEMBER(u32, first_row, 0x1c0);
    GT_MEMBER(u32, last_row, 0x1c4);
    GT_MEMBER(u32, f1C8, 0x1c8);
    GT_MEMBER(u32, f1CC, 0x1cc);
    GT_MEMBER(u32, f1D0, 0x1d0);
    GT_MEMBER(u32, f1D4, 0x1d4);
    GT_MEMBER(u32, state, 0x1d8);
    GT_MEMBER(u8, needs_update, 0x1dc);
    GT_MEMBER(u32, text, 0x1e0);
};

GT_STRUCT(mScaleBar, 0x170) {
    GT_STRUCT_BEGIN(mScaleBar, 0x170)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, secondary_method_table, 0x38);
    GT_MEMBER(u32, style_flags, 0xe0);
    GT_MEMBER(u32, options, 0x110);
    GT_MEMBER(float, position, 0x120);
    GT_MEMBER(float, f124, 0x124);
    GT_MEMBER(float, f128, 0x128);
    GT_MEMBER(float, low_value, 0x12c);
    GT_MEMBER(float, high_value, 0x130);
    GT_MEMBER(float, base_step, 0x134);
    GT_MEMBER(float, step_scale, 0x138);
    GT_MEMBER(u32, flags, 0x13c);
    GT_MEMBER(Object_08B29034, motion, 0x140);
    GT_MEMBER(float, f14C, 0x14c);
    GT_MEMBER(float, f150, 0x150);
    GT_MEMBER(Ptr<mScaleBar>, main_bar, 0x154);
    GT_MEMBER(Ptr<mScaleBar>, track_bar, 0x158);
    GT_MEMBER(Ptr<mScaleBar>, last_bar, 0x15c);
    GT_MEMBER(u32, holder, 0x160);
};

GT_STRUCT(mScriptEvent, 0x2c) {
    GT_STRUCT_BEGIN(mScriptEvent, 0x2c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(Ptr<Object_08B88858_result>, f20, 0x20);
    GT_MEMBER(u32, holder, 0x24);
};

GT_STRUCT(mScriptWatcher, 0x48) {
    GT_STRUCT_BEGIN(mScriptWatcher, 0x48)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(Object_089E8408_current, watched_state, 0x2c);
    GT_MEMBER(u32, holder, 0x38);
    GT_MEMBER(u32, count, 0x40);
};

GT_STRUCT(mScrollArea, 0x130) {
    GT_STRUCT_BEGIN(mScrollArea, 0x130)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, second_method_table, 0x38);
    GT_MEMBER(u16, inner_pad_left, 0x120);
    GT_MEMBER(u16, inner_pad_right, 0x122);
    GT_MEMBER(u16, inner_pad_top, 0x124);
    GT_MEMBER(u16, inner_pad_bottom, 0x126);
    GT_MEMBER(u16, h_scacing, 0x128);
    GT_MEMBER(u16, v_scacing, 0x12a);
};

GT_STRUCT(mScrollBox, 0x140) {
    GT_STRUCT_BEGIN(mScrollBox, 0x140)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, second_method_table, 0x38);
    GT_MEMBER(Ptr<Object_08808D54>, child_list, 0xf4);
    GT_MEMBER(u32, kind, 0x120);
    GT_MEMBER(Ptr<Object_08808D54>, holder, 0x124);
    GT_MEMBER(Ptr<Object_08808D54>, second_child, 0x128);
    GT_MEMBER(Ptr<Object_08808D54>, f12C, 0x12c);
    GT_MEMBER(Ptr<Object_08808D54>, first_widget, 0x130);
    GT_MEMBER(Ptr<Object_08808D54>, second_widget, 0x134);
    GT_MEMBER(Object_08999898_slot, weak_slot, 0x138);
};

GT_STRUCT(mScrollClip, 0x190) {
    GT_STRUCT_BEGIN(mScrollClip, 0x190)
    GT_MEMBER(u32, scroll_mode, 0x120);
    GT_MEMBER(float, interpolate_ratio, 0x124);
    GT_MEMBER(float, interpolate_unit, 0x128);
    GT_MEMBER(u32, flags, 0x12c);
    GT_MEMBER(float, manual_target_x, 0x134);
    GT_MEMBER(float, manual_target_y, 0x138);
    GT_MEMBER(float, manual_target_w, 0x13c);
    GT_MEMBER(float, manual_target_h, 0x140);
    GT_MEMBER(float, follow_path_position, 0x178);
};

GT_STRUCT(mScrollRange, 0x130) {
    GT_STRUCT_BEGIN(mScrollRange, 0x130)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, method_table_2, 0x38);
    GT_MEMBER(u32, f120, 0x120);
    GT_MEMBER(float, minimum, 0x124);
    GT_MEMBER(float, maximum, 0x128);
};

GT_STRUCT(mScrollable, 0x120) {
    GT_STRUCT_BEGIN(mScrollable, 0x120)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, second_method_table, 0x38);
    GT_MEMBER(u32, holder, 0x118);
};

GT_STRUCT(mScrollbar, 0x150) {
    GT_STRUCT_BEGIN(mScrollbar, 0x150)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, second_method_table, 0x38);
    GT_MEMBER(Object_08A17B10, f120, 0x120);
    GT_MEMBER(u32, f134, 0x134);
    GT_MEMBER(u32, f138, 0x138);
    GT_MEMBER(u32, f13C, 0x13c);
    GT_MEMBER(u32, f140, 0x140);
    GT_MEMBER(u32, f144, 0x144);
    GT_MEMBER(u32, f148, 0x148);
    GT_MEMBER(u32, f14C, 0x14c);
};

GT_STRUCT(mSequenceActor, 0xa4) {
    GT_STRUCT_BEGIN(mSequenceActor, 0xa4)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, type_id, 0xc);
    GT_MEMBER(u32, secondary_method_table, 0x38);
    GT_MEMBER(u32, flags, 0x60);
    GT_MEMBER(Object_08991E44_area, area, 0x78);
    GT_MEMBER(u32, loop_count, 0x94);
    GT_MEMBER(Ptr<Object_08991E44_result>, current_child, 0x9c);
    GT_MEMBER(u32, current_index, 0xa0);
};

GT_STRUCT(mSyncTimer, 0x1c) {
    GT_STRUCT_BEGIN(mSyncTimer, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u8, f18, 0x18);
};

}  // namespace gt::game
