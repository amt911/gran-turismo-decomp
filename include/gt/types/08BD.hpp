// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08BD0310, 0x8) {
    GT_STRUCT_BEGIN(Object_08BD0310, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BC0DA8_block>, control, 0x4);
};

GT_STRUCT(Object_08BD0364, 0x38) {
    GT_STRUCT_BEGIN(Object_08BD0364, 0x38)
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, base, 0x28);
    GT_MEMBER(u32, holder, 0x2c);
    GT_MEMBER(u32, entry, 0x30);
    GT_MEMBER(u32, flags, 0x34);
};

GT_STRUCT(Object_08BD0364_this_ptr, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD0364_this_ptr, 0x4)
    GT_MEMBER(u32, base, 0x0);
};

GT_STRUCT(Object_08BD0B30, 0x16c) {
    GT_STRUCT_BEGIN(Object_08BD0B30, 0x16c)
    GT_MEMBER(Ptr<Object_08BD5EFC_table>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08BD5E84_result>, target, 0x8);
    GT_MEMBER(u32, callback, 0x10);
    GT_MEMBER(Ptr<Object_08BD0B30>, self, 0x14);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(Ptr<Object_08BD0B30_2C>, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(Ptr<Object_08873ADC_node>, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(Ptr<Object_088737EC_result>, f44, 0x44);
    GT_MEMBER(Ptr<Object_08873ADC_node>, f48, 0x48);
    GT_MEMBER(u32, f4C, 0x4c);
    GT_MEMBER(Ptr<Object_08873ADC_node>, f50, 0x50);
    GT_MEMBER(Object_08B93CD8, f54, 0x54);
    GT_MEMBER(u32, f58, 0x58);
    GT_MEMBER(Object_0890AD68, f5C, 0x5c);
    GT_MEMBER(Ptr<Object_0890AD68>, f68, 0x68);
    GT_MEMBER(Object_0890AD68_1, f6C, 0x6c);
    GT_MEMBER(Ptr<Object_08873ADC_node>, f144, 0x144);
    GT_MEMBER(Ptr<Object_08873ADC_node>, f14C, 0x14c);
    GT_MEMBER(Ptr<Object_08873ADC_node>, f154, 0x154);
    GT_MEMBER(Ptr<Object_08873ADC_node>, f160, 0x160);
    GT_MEMBER(Ptr<Object_08873ADC_node>, f168, 0x168);
};

GT_STRUCT(Object_08BD0B30_2C, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD0B30_2C, 0x4)
    GT_MEMBER(Ptr<Object_08BD0B30_2C_0>, f0, 0x0);
};

GT_STRUCT(Object_08BD0B30_2C_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08BD0B30_2C_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BD25E4, 0x8) {
    GT_STRUCT_BEGIN(Object_08BD25E4, 0x8)
    GT_MEMBER(Ptr<Object_08BCF958_2>, f0, 0x0);
    GT_MEMBER(Object_08BCF958, pair, 0x4);
};

GT_STRUCT(Object_08BD25E4_4, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD25E4_4, 0x4)
    GT_MEMBER(Ptr<Object_08BD25E4_owner>, owner, 0x0);
};

GT_STRUCT(Object_08BD25E4_owner, 0xf0) {
    GT_STRUCT_BEGIN(Object_08BD25E4_owner, 0xf0)
    GT_MEMBER(Object_08ACD404_1, lock, 0x0);
};

GT_STRUCT(Object_08BD2A58_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD2A58_1, 0x4)
    GT_MEMBER(Ptr<Vector3>, vector, 0x0);
};

GT_STRUCT(Object_08BD2A80_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD2A80_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BD2BF0, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD2BF0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BD2C08, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD2C08, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BD2C68, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD2C68, 0x4)
    GT_MEMBER(Ptr<Object_088853F0_1>, f0, 0x0);
};

GT_STRUCT(Object_08BD2C94, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD2C94, 0x4)
    GT_MEMBER(Ptr<Object_0890815C>, resource_pointer, 0x0);
};

GT_STRUCT(Object_08BD2CB8, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD2CB8, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BD2CDC, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD2CDC, 0x4)
    GT_MEMBER(Ptr<Object_08909CB4>, f0, 0x0);
};

GT_STRUCT(Object_08BD2D00, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD2D00, 0x4)
    GT_MEMBER(Ptr<Object_08903958>, f0, 0x0);
};

GT_STRUCT(Object_08BD343C, 0x2c) {
    GT_STRUCT_BEGIN(Object_08BD343C, 0x2c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08AF7FF8_1>, holder, 0x4);
    GT_MEMBER(Object_089099A0, list, 0xc);
    GT_MEMBER(u32, kind, 0x20);
    GT_MEMBER(u32, flags, 0x24);
    GT_MEMBER(float, weight, 0x28);
};

GT_STRUCT(Object_08BD2DF4, 0x1c) {
    GT_STRUCT_BEGIN(Object_08BD2DF4, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08AF7FF8_1>, holder, 0x4);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, kind, 0x10);
    GT_MEMBER(u32, flags, 0x14);
    GT_MEMBER(float, weight, 0x18);
};

GT_STRUCT(Object_08BD2D60, 0x15c) {
    GT_STRUCT_BEGIN(Object_08BD2D60, 0x15c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Ptr<Object_08BD5600_shared>, shared_a, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Ptr<Object_08BD5600_shared>, shared_b, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Ptr<Object_08BD5600_shared>, shared_c, 0x18);
    GT_MEMBER(Object_08BD343C, f1C, 0x1c);
    GT_MEMBER(Object_08BD2DF4, f48, 0x48);
    GT_MEMBER(Object_08BD2DF4, f64, 0x64);
    GT_MEMBER(Object_08BD2DF4, f80, 0x80);
    GT_MEMBER(Object_08BD343C, f9C, 0x9c);
    GT_MEMBER(Object_08BD2DF4, fC8, 0xc8);
    GT_MEMBER(Object_08BD343C, fE4, 0xe4);
    GT_MEMBER(Object_08BD343C, f110, 0x110);
    GT_MEMBER(Ptr<Object_0890153C>, helper, 0x13c);
    GT_MEMBER(Ptr<Object_08BD5600_shared>, f140, 0x140);
    GT_MEMBER(Object_08909D98, resources, 0x144);
    GT_MEMBER(u8, f158, 0x158);
};

GT_STRUCT(Object_08BD2D88, 0x18) {
    GT_STRUCT_BEGIN(Object_08BD2D88, 0x18)
    GT_MEMBER(Ptr<Object_08BD2D88_target>, target, 0x8);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(Ptr<Object_08BD2D88>, callback_context, 0x14);
};

GT_STRUCT(Object_08BD2D88_target, 0x7c) {
    GT_STRUCT_BEGIN(Object_08BD2D88_target, 0x7c)
    GT_MEMBER(u32, callback, 0x6c);
    GT_MEMBER(u32, callback_context, 0x70);
    GT_MEMBER(u32, second_callback, 0x74);
    GT_MEMBER(Ptr<Object_08BD2D88>, f78, 0x78);
};

GT_STRUCT(Object_08BD2DF4_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08BD2DF4_1, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08BD2EB4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD2EB4_1, 0x4)
    GT_MEMBER(u32, index, 0x0);
};

GT_STRUCT(Object_08BD2F04, 0xc) {
    GT_STRUCT_BEGIN(Object_08BD2F04, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08BD2DF4>, owner, 0x4);
    GT_MEMBER(u16, f8, 0x8);
};

GT_STRUCT(Object_08BD2F48, 0xc) {
    GT_STRUCT_BEGIN(Object_08BD2F48, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08BD2DF4>, owner, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08BD2F8C, 0x8) {
    GT_STRUCT_BEGIN(Object_08BD2F8C, 0x8)
    GT_MEMBER(Ptr<Object_08AF7FF8_1>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BD2F8C_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08BD2F8C_3, 0x8)
    GT_MEMBER(Ptr<Object_08AF7FF8_1>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BD3088, 0xc) {
    GT_STRUCT_BEGIN(Object_08BD3088, 0xc)
    GT_MEMBER(u32, base, 0x0);
    GT_MEMBER(Ptr<Object_08AF7FF8_1>, inner, 0x4);
    GT_MEMBER(u8, scale, 0x8);
};

GT_STRUCT(Object_08BD3088_3, 0xc) {
    GT_STRUCT_BEGIN(Object_08BD3088_3, 0xc)
    GT_MEMBER(u32, base, 0x0);
    GT_MEMBER(Ptr<Object_08AF7FF8_1>, inner, 0x4);
    GT_MEMBER(u8, scale, 0x8);
};

GT_STRUCT(Object_08BD31AC_1, 0x6c) {
    GT_STRUCT_BEGIN(Object_08BD31AC_1, 0x6c)
    GT_MEMBER(Ptr<Object_08BD31AC_answer>, answer, 0x68);
};

GT_STRUCT(Object_08BD31AC_answer, 0x2c) {
    GT_STRUCT_BEGIN(Object_08BD31AC_answer, 0x2c)
    GT_MEMBER(u32, flags, 0x28);
};

GT_STRUCT(Object_08BD3210, 0x8) {
    GT_STRUCT_BEGIN(Object_08BD3210, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BD3210_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08BD3210_2, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08BD32F8, 0x14) {
    GT_STRUCT_BEGIN(Object_08BD32F8, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BD2DF4>, f4, 0x4);
    GT_MEMBER(u32, filter, 0x8);
    GT_MEMBER(Ptr<Object_088853F0_1>, table, 0xc);
    GT_MEMBER(Ptr<Vector4>, f10, 0x10);
};

GT_STRUCT(Object_08BD32F8_3, 0x14) {
    GT_STRUCT_BEGIN(Object_08BD32F8_3, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BD2DF4>, f4, 0x4);
    GT_MEMBER(u32, filter, 0x8);
    GT_MEMBER(Ptr<Object_088853F0_1>, table, 0xc);
    GT_MEMBER(Ptr<Vector4>, f10, 0x10);
};

GT_STRUCT(Object_08BD343C_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08BD343C_1, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08BD344C, 0x14) {
    GT_STRUCT_BEGIN(Object_08BD344C, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BD2DF4>, f4, 0x4);
    GT_MEMBER(u32, filter, 0x8);
    GT_MEMBER(Ptr<Object_088853F0_1>, table, 0xc);
    GT_MEMBER(Ptr<Vector4>, f10, 0x10);
};

GT_STRUCT(Object_08BD344C_3, 0x14) {
    GT_STRUCT_BEGIN(Object_08BD344C_3, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BD2DF4>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_088853F0_1>, table, 0xc);
    GT_MEMBER(Ptr<Vector4>, f10, 0x10);
};

GT_STRUCT(Object_08BD35B4, 0xc) {
    GT_STRUCT_BEGIN(Object_08BD35B4, 0xc)
    GT_MEMBER(Ptr<Object_08BD35B4_result>, f8, 0x8);
};

GT_STRUCT(Object_08BD35B4_result, 0x7c) {
    GT_STRUCT_BEGIN(Object_08BD35B4_result, 0x7c)
    GT_MEMBER(u32, callback, 0x6c);
    GT_MEMBER(Ptr<Object_08BD35B4>, callback_context, 0x70);
    GT_MEMBER(u32, f74, 0x74);
    GT_MEMBER(Ptr<Object_08BD35B4>, f78, 0x78);
};

GT_STRUCT(Object_08BD3608, 0x14) {
    GT_STRUCT_BEGIN(Object_08BD3608, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BD3608_result>, child, 0xc);
    GT_MEMBER(Ptr<Object_08BD5108_holder>, holder, 0x10);
};

GT_STRUCT(Object_08BD3608_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD3608_result, 0x4)
    GT_MEMBER(Ptr<Object_08BD3608_table>, method_table, 0x0);
};

GT_STRUCT(Object_08BD3608_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08BD3608_table, 0x8)
    GT_MEMBER(u32, method, 0x4);
};

GT_STRUCT(Object_08BD362C, 0x10) {
    GT_STRUCT_BEGIN(Object_08BD362C, 0x10)
    GT_MEMBER(Ptr<Object_08BD362C_result>, child, 0xc);
};

GT_STRUCT(Object_08BD362C_answer, 0x8) {
    GT_STRUCT_BEGIN(Object_08BD362C_answer, 0x8)
    GT_MEMBER(u32, method_address, 0x4);
};

GT_STRUCT(Object_08BD362C_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD362C_result, 0x4)
    GT_MEMBER(Ptr<Object_08BD362C_answer>, answer, 0x0);
};

GT_STRUCT(Object_08BD3924_1, 0xac) {
    GT_STRUCT_BEGIN(Object_08BD3924_1, 0xac)
    GT_MEMBER(u32, fA8, 0xa8);
};

GT_STRUCT(Object_08BD3C3C, 0x8) {
    GT_STRUCT_BEGIN(Object_08BD3C3C, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BC0DA8_block>, block, 0x4);
};

GT_STRUCT(Object_08BD3DE4, 0x38) {
    GT_STRUCT_BEGIN(Object_08BD3DE4, 0x38)
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, base, 0x28);
    GT_MEMBER(u32, block, 0x2c);
    GT_MEMBER(u32, method_offset, 0x30);
    GT_MEMBER(u32, selector, 0x34);
};

GT_STRUCT(Object_08BD3DE4_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD3DE4_target, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08BD3F30_4, 0x14) {
    GT_STRUCT_BEGIN(Object_08BD3F30_4, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BD3FC4, 0x88) {
    GT_STRUCT_BEGIN(Object_08BD3FC4, 0x88)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, block, 0x2c);
    GT_MEMBER(u32, second_block, 0x84);
};

GT_STRUCT(Object_08BD4654_2, 0x7338) {
    GT_STRUCT_BEGIN(Object_08BD4654_2, 0x7338)
    GT_MEMBER(u32, f7334, 0x7334);
};

GT_STRUCT(Object_08BD4724_end, 0x30) {
    GT_STRUCT_BEGIN(Object_08BD4724_end, 0x30)
    GT_MEMBER(Object_08885790_position, position, 0x4);
};

GT_STRUCT(Object_08BD4A8C_found, 0x8) {
    GT_STRUCT_BEGIN(Object_08BD4A8C_found, 0x8)
    GT_MEMBER(Ptr<Object_08BBD3B4>, record, 0x0);
    GT_MEMBER(Ptr<Object_088AFBA4_owner_v2>, member, 0x4);
};

GT_STRUCT(Object_08BD4A8C_manager, 0x52c) {
    GT_STRUCT_BEGIN(Object_08BD4A8C_manager, 0x52c)
    GT_MEMBER(Ptr<Object_0890153C>, f0, 0x0);
    GT_MEMBER(Ptr<Object_0890153C>, f4, 0x4);
    GT_MEMBER(Object_089624F4, f8, 0x8);
    GT_MEMBER(Object_08BAEF98, fC, 0xc);
    GT_MEMBER(Object_089624F4, f10, 0x10);
    GT_MEMBER(Ptr<Object_0890153C>, f18, 0x18);
    GT_MEMBER(Object_08BAEF98, f1C, 0x1c);
    GT_MEMBER(Object_08898918_1, f20, 0x20);
    GT_MEMBER(Ptr<Object_0890153C>, f13C, 0x13c);
    GT_MEMBER(Object_08BAEF98, f140, 0x140);
    GT_MEMBER(Object_08910C7C, f528, 0x528);
};

GT_STRUCT(Object_08BD5108_holder, 0xf0) {
    GT_STRUCT_BEGIN(Object_08BD5108_holder, 0xf0)
    GT_MEMBER(Object_08ACD404_1, recursive_lock, 0x0);
};

GT_STRUCT(Object_08BD5600_shared, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD5600_shared, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BD5870_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BD5870_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BD5600_shared>, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08BD5600_shared>, counted_b, 0xc);
};

GT_STRUCT(Object_08BD5B54_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD5B54_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BD5D54_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD5D54_1, 0x4)
    GT_MEMBER(Ptr<Object_08838DA8_1>, key, 0x0);
};

GT_STRUCT(Object_08BD5E00, 0xc) {
    GT_STRUCT_BEGIN(Object_08BD5E00, 0xc)
    GT_MEMBER(Ptr<Object_08BD5E00_result>, f8, 0x8);
};

GT_STRUCT(Object_08BD5E00_result, 0x7c) {
    GT_STRUCT_BEGIN(Object_08BD5E00_result, 0x7c)
    GT_MEMBER(u32, f6C, 0x6c);
    GT_MEMBER(Ptr<Object_08BD5E00>, callback_context, 0x70);
    GT_MEMBER(u32, f74, 0x74);
    GT_MEMBER(Ptr<Object_08BD5E00>, second_context, 0x78);
};

GT_STRUCT(Object_08BD5E54, 0x18) {
    GT_STRUCT_BEGIN(Object_08BD5E54, 0x18)
    GT_MEMBER(Ptr<Object_08BD5E54_target>, target, 0x8);
    GT_MEMBER(u32, callback, 0x10);
    GT_MEMBER(Ptr<Object_08BD5E54>, f14, 0x14);
};

GT_STRUCT(Object_08BD5E54_target, 0x7c) {
    GT_STRUCT_BEGIN(Object_08BD5E54_target, 0x7c)
    GT_MEMBER(u32, f6C, 0x6c);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(u32, f74, 0x74);
    GT_MEMBER(Ptr<Object_08BD5E54>, callback_context, 0x78);
};

GT_STRUCT(Object_08BD5E84_result, 0x7c) {
    GT_STRUCT_BEGIN(Object_08BD5E84_result, 0x7c)
    GT_MEMBER(u32, f6C, 0x6c);
    GT_MEMBER(Ptr<Object_08BD0B30>, f70, 0x70);
    GT_MEMBER(u32, f74, 0x74);
    GT_MEMBER(Ptr<Object_08BD0B30>, f78, 0x78);
};

GT_STRUCT(Object_08BD5ED8, 0x14) {
    GT_STRUCT_BEGIN(Object_08BD5ED8, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08BD668C_2>, child, 0xc);
    GT_MEMBER(Ptr<Object_0890A188_user>, state, 0x10);
};

GT_STRUCT(Object_08BD5ED8_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08BD5ED8_table, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BD5EFC, 0x14) {
    GT_STRUCT_BEGIN(Object_08BD5EFC, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08BD0B30>, fC, 0xc);
    GT_MEMBER(Ptr<Object_0890A188_user>, f10, 0x10);
};

GT_STRUCT(Object_08BD5EFC_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08BD5EFC_table, 0x8)
    GT_MEMBER(u32, method, 0x4);
};

GT_STRUCT(Object_08BD5F20_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08BD5F20_2, 0x8)
    GT_MEMBER(u32, function_field, 0x0);
    GT_MEMBER(u32, selector, 0x4);
};

GT_STRUCT(Object_08BD5F20_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD5F20_target, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08BD6054, 0x14) {
    GT_STRUCT_BEGIN(Object_08BD6054, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BD6054>, f4, 0x4);
    GT_MEMBER(Ptr<Object_088AFBA4>, f8, 0x8);
    GT_MEMBER(u32, function_field, 0xc);
    GT_MEMBER(u32, selector, 0x10);
};

GT_STRUCT(Object_08BD64D4_object, 0x8) {
    GT_STRUCT_BEGIN(Object_08BD64D4_object, 0x8)
    GT_MEMBER(u32, owner, 0x4);
};

GT_STRUCT(Object_08BD668C_2, 0x14c) {
    GT_STRUCT_BEGIN(Object_08BD668C_2, 0x14c)
    GT_MEMBER(Ptr<Object_08BD5ED8_table>, method_table, 0x0);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, pair_block, 0x38);
    GT_MEMBER(u32, body, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(Object_0890A78C_fields, f44, 0x44);
    GT_MEMBER(Object_08B93CD8, built_string, 0x54);
    GT_MEMBER(Object_0890AD68, entry, 0x58);
    GT_MEMBER(Ptr<Object_0890AD68>, f64, 0x64);
    GT_MEMBER(Object_0890AD68_1, f68, 0x68);
    GT_MEMBER(u32, f13C, 0x13c);
    GT_MEMBER(u32, f140, 0x140);
    GT_MEMBER(u32, f144, 0x144);
    GT_MEMBER(u32, f148, 0x148);
};

GT_STRUCT(Object_08BD6718, 0x18) {
    GT_STRUCT_BEGIN(Object_08BD6718, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08909D98>, held_object, 0xc);
    GT_MEMBER(Ptr<Object_08BBD3B4>, owner, 0x10);
    GT_MEMBER(Ptr<Object_08BC789C_shared>, block, 0x14);
};

GT_STRUCT(Object_08BD6A6C_1, 0xac) {
    GT_STRUCT_BEGIN(Object_08BD6A6C_1, 0xac)
    GT_MEMBER(u32, fA8, 0xa8);
};

GT_STRUCT(Object_08BD7388_member, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD7388_member, 0x4)
    GT_MEMBER(Ptr<Object_08BD7388_member_0>, f0, 0x0);
};

GT_STRUCT(Object_08BD7388_member_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08BD7388_member_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BD7468, 0x8) {
    GT_STRUCT_BEGIN(Object_08BD7468, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BAF680_control>, control, 0x4);
};

GT_STRUCT(Object_08BD74BC, 0x38) {
    GT_STRUCT_BEGIN(Object_08BD74BC, 0x38)
    GT_MEMBER(u8, fE, 0xe);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(Ptr<Object_08BD74BC_2C>, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_08BD74BC_2C, 0xc) {
    GT_STRUCT_BEGIN(Object_08BD74BC_2C, 0xc)
    GT_MEMBER(Ptr<Object_08BD74BC_2C_0>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08BD74BC_2C_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08BD74BC_2C_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BD75B4_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08BD75B4_slot, 0x4)
    GT_MEMBER(Ptr<Object_08BAED0C>, f0, 0x0);
};

GT_STRUCT(Object_08BD75B4, 0x8) {
    GT_STRUCT_BEGIN(Object_08BD75B4, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08BD75B4_slot, f4, 0x4);
};

GT_STRUCT(Object_08BD75B4_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BD75B4_1, 0x8)
    GT_MEMBER(Ptr<Object_089625E0>, f0, 0x0);
    GT_MEMBER(u32, shared, 0x4);
};

GT_STRUCT(Object_08BD7828, 0x8) {
    GT_STRUCT_BEGIN(Object_08BD7828, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BAF680_control>, control, 0x4);
};

GT_STRUCT(Object_08BD7974_store, 0x8) {
    GT_STRUCT_BEGIN(Object_08BD7974_store, 0x8)
    GT_MEMBER(Ptr<Object_08BBD3B4>, pool, 0x0);
    GT_MEMBER(Ptr<Object_088AFBA4_owner_v2>, owner_control, 0x4);
};

GT_STRUCT(Object_08BD7974_target, 0xc8) {
    GT_STRUCT_BEGIN(Object_08BD7974_target, 0xc8)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u32, fC4, 0xc4);
};

GT_STRUCT(Object_08BD837C, 0x8) {
    GT_STRUCT_BEGIN(Object_08BD837C, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BD8780_box, 0x8) {
    GT_STRUCT_BEGIN(Object_08BD8780_box, 0x8)
    GT_MEMBER(Ptr<Object_08BBD3B4>, f0, 0x0);
    GT_MEMBER(Ptr<Object_088AFBA4_owner_v2>, control, 0x4);
};

GT_STRUCT(Object_08BD8780_to_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08BD8780_to_0, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BD8780_to, 0xc8) {
    GT_STRUCT_BEGIN(Object_08BD8780_to, 0xc8)
    GT_MEMBER(Object_08BD8780_to_0[12], f0, 0x0);
    GT_MEMBER(u32, fC4, 0xc4);
};

GT_STRUCT(Object_08BDA464_result, 0x8) {
    GT_STRUCT_BEGIN(Object_08BDA464_result, 0x8)
    GT_MEMBER(u32, bit_index, 0x4);
};

GT_STRUCT(Object_08BDA574_to, 0x8) {
    GT_STRUCT_BEGIN(Object_08BDA574_to, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BDA4F0, 0x10) {
    GT_STRUCT_BEGIN(Object_08BDA4F0, 0x10)
    GT_MEMBER(Ptr<u8>, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
    GT_MEMBER(Object_08BDA574_to[1], f8, 0x8);
};

GT_STRUCT(Object_08BDA4F0_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BDA4F0_1, 0x8)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BDA574, 0x90) {
    GT_STRUCT_BEGIN(Object_08BDA574, 0x90)
    GT_MEMBER(Ptr<u8>, head, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08BDA4F0, pairs, 0x8);
    GT_MEMBER(Object_08BDA4F0, f80, 0x80);
};

GT_STRUCT(Object_08BDA6D8, 0x8) {
    GT_STRUCT_BEGIN(Object_08BDA6D8, 0x8)
    GT_MEMBER(u32, key, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BDA6D8_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08BDA6D8_2, 0x4)
    GT_MEMBER(Ptr<u8>, key, 0x0);
};

GT_STRUCT(Object_08BDA784, 0x8) {
    GT_STRUCT_BEGIN(Object_08BDA784, 0x8)
    GT_MEMBER(Ptr<u8>, key, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BDA784_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08BDA784_3, 0x8)
    GT_MEMBER(Ptr<u8>, key, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BDA87C_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08BDA87C_3, 0x8)
    GT_MEMBER(u32, key, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BDABCC, 0x8) {
    GT_STRUCT_BEGIN(Object_08BDABCC, 0x8)
    GT_MEMBER(Ptr<u8>, key, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BDADAC_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08BDADAC_1, 0xc)
    GT_MEMBER(u32, method_table, 0x8);
};

GT_STRUCT(Object_08BDADF8, 0x18) {
    GT_STRUCT_BEGIN(Object_08BDADF8, 0x18)
    GT_MEMBER(Ptr<Object_08BDADF8_child>, child, 0x14);
};

GT_STRUCT(Object_08BDADF8_child, 0x4) {
    GT_STRUCT_BEGIN(Object_08BDADF8_child, 0x4)
    GT_MEMBER(Ptr<Object_08BDADF8_child_0>, method_table, 0x0);
};

GT_STRUCT(Object_08BDADF8_child_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08BDADF8_child_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08BDAE2C, 0x18) {
    GT_STRUCT_BEGIN(Object_08BDAE2C, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, source, 0xc);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08BDAEBC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08BDAEBC_1, 0x4)
    GT_MEMBER(Ptr<Object_08BDAEBC_table>, method_table, 0x0);
};

GT_STRUCT(Object_08BDAEBC_table, 0xc) {
    GT_STRUCT_BEGIN(Object_08BDAEBC_table, 0xc)
    GT_MEMBER(u32, method_address, 0x8);
};

GT_STRUCT(Object_08BDAF18_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BDAF18_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, holder, 0x4);
};

GT_STRUCT(Object_08BDAFB4, 0x14) {
    GT_STRUCT_BEGIN(Object_08BDAFB4, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u8, extended_flag, 0x10);
};

GT_STRUCT(Object_08BDB1CC, 0x10) {
    GT_STRUCT_BEGIN(Object_08BDB1CC, 0x10)
    GT_MEMBER(Ptr<Object_08BDB1CC_result>, child, 0xc);
};

GT_STRUCT(Object_08BDB1CC_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08BDB1CC_result, 0x4)
    GT_MEMBER(Ptr<Object_08BDB1CC_table>, method_table, 0x0);
};

GT_STRUCT(Object_08BDB1CC_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08BDB1CC_table, 0x8)
    GT_MEMBER(u32, method, 0x4);
};

GT_STRUCT(Object_08BDB1F0, 0x10) {
    GT_STRUCT_BEGIN(Object_08BDB1F0, 0x10)
    GT_MEMBER(Ptr<Object_08BDB1F0_result>, child, 0xc);
};

GT_STRUCT(Object_08BDB1F0_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08BDB1F0_result, 0x4)
    GT_MEMBER(Ptr<Object_08BDB1F0_table>, method_table, 0x0);
};

GT_STRUCT(Object_08BDB1F0_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08BDB1F0_table, 0x8)
    GT_MEMBER(u32, method, 0x4);
};

GT_STRUCT(Object_08BDB214, 0x10) {
    GT_STRUCT_BEGIN(Object_08BDB214, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08AF219C>, child, 0xc);
};

GT_STRUCT(Object_08BDB214_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08BDB214_table, 0x8)
    GT_MEMBER(u32, method, 0x4);
};

GT_STRUCT(Object_08BDB238, 0x10) {
    GT_STRUCT_BEGIN(Object_08BDB238, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08AF22A4>, child, 0xc);
};

GT_STRUCT(Object_08BDB238_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08BDB238_table, 0x8)
    GT_MEMBER(u32, method, 0x4);
};

GT_STRUCT(Object_08BDB25C, 0x10) {
    GT_STRUCT_BEGIN(Object_08BDB25C, 0x10)
    GT_MEMBER(Ptr<Object_08BDB25C_result>, child, 0xc);
};

GT_STRUCT(Object_08BDB25C_result, 0x4) {
    GT_STRUCT_BEGIN(Object_08BDB25C_result, 0x4)
    GT_MEMBER(Ptr<Object_08BDB25C_table>, table, 0x0);
};

GT_STRUCT(Object_08BDB25C_table, 0x8) {
    GT_STRUCT_BEGIN(Object_08BDB25C_table, 0x8)
    GT_MEMBER(u32, method, 0x4);
};

GT_STRUCT(Object_08BDB2C0, 0x8) {
    GT_STRUCT_BEGIN(Object_08BDB2C0, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BDB2C0_counted>, f4, 0x4);
};

GT_STRUCT(Object_08BDB2C0_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BDB2C0_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BDB2C0_counted>, counted, 0x4);
};

GT_STRUCT(Object_08BDB2C0_counted, 0x8) {
    GT_STRUCT_BEGIN(Object_08BDB2C0_counted, 0x8)
    GT_MEMBER(u32, reference_count, 0x4);
};

GT_STRUCT(Object_08BDB52C, 0x8) {
    GT_STRUCT_BEGIN(Object_08BDB52C, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BDB970_cursor, 0x8) {
    GT_STRUCT_BEGIN(Object_08BDB970_cursor, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BDB52C_1, 0x88) {
    GT_STRUCT_BEGIN(Object_08BDB52C_1, 0x88)
    GT_MEMBER(Object_089101F0_cursor[1], f0, 0x0);
    GT_MEMBER(Object_08BDB52C, f8, 0x8);
    GT_MEMBER(Object_08BDB970_cursor, cursor, 0x80);
};

GT_STRUCT(Object_08BDB598, 0x8) {
    GT_STRUCT_BEGIN(Object_08BDB598, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, second_key, 0x4);
};

GT_STRUCT(Object_08BDB740, 0x8) {
    GT_STRUCT_BEGIN(Object_08BDB740, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08BDB740_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BDB740_1, 0x8)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
};

GT_STRUCT(Object_08BDB7D4, 0x8) {
    GT_STRUCT_BEGIN(Object_08BDB7D4, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BDBF9C, 0x10) {
    GT_STRUCT_BEGIN(Object_08BDBF9C, 0x10)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08916A50>, held_object, 0xc);
};

GT_STRUCT(Object_08BDBFE0, 0x8) {
    GT_STRUCT_BEGIN(Object_08BDBFE0, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, block, 0x4);
};

GT_STRUCT(Object_08BDBFE0_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08BDBFE0_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, block, 0x4);
};

GT_STRUCT(Object_08BDC080, 0x8) {
    GT_STRUCT_BEGIN(Object_08BDC080, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BDC080_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08BDC080_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BDC0D0, 0x8) {
    GT_STRUCT_BEGIN(Object_08BDC0D0, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BDC1D8, 0x8) {
    GT_STRUCT_BEGIN(Object_08BDC1D8, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BDC1D8_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08BDC1D8_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BDC228, 0x8) {
    GT_STRUCT_BEGIN(Object_08BDC228, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BDC228_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08BDC228_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, block, 0x4);
};

GT_STRUCT(Object_08BDC338_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08BDC338_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BDC338_3_4>, f4, 0x4);
};

GT_STRUCT(Object_08BDC338_3_4, 0x0) {
    GT_STRUCT_BEGIN(Object_08BDC338_3_4, 0x0)
};

GT_STRUCT(Object_08BDC6EC, 0x8) {
    GT_STRUCT_BEGIN(Object_08BDC6EC, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BDC6EC_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08BDC6EC_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BDC6EC_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08BDC6EC_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08BDC9FC, 0x0) {
    GT_STRUCT_BEGIN(Object_08BDC9FC, 0x0)
};

GT_STRUCT(Object_08BDCA1C, 0x8c) {
    GT_STRUCT_BEGIN(Object_08BDCA1C, 0x8c)
    GT_MEMBER(u32, f84, 0x84);
    GT_MEMBER(u32, f88, 0x88);
};

GT_STRUCT(Object_08BDCB58, 0xc) {
    GT_STRUCT_BEGIN(Object_08BDCB58, 0xc)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08BDD140_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08BDD140_slot, 0x4)
    GT_MEMBER(Ptr<u32>, f0, 0x0);
};

GT_STRUCT(Object_08BDD140_slot_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08BDD140_slot_v2, 0x4)
    GT_MEMBER(Ptr<u32>, f0, 0x0);
};

GT_STRUCT(Object_08BDD140_slot_v3, 0x4) {
    GT_STRUCT_BEGIN(Object_08BDD140_slot_v3, 0x4)
    GT_MEMBER(Ptr<u32>, f0, 0x0);
};

GT_STRUCT(Object_08BDD7D8_slot, 0x1c) {
    GT_STRUCT_BEGIN(Object_08BDD7D8_slot, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BDD7D8, 0x20) {
    GT_STRUCT_BEGIN(Object_08BDD7D8, 0x20)
    GT_MEMBER(Object_08BDD7D8_slot, f4, 0x4);
};

GT_STRUCT(Object_08BDF848, 0xc) {
    GT_STRUCT_BEGIN(Object_08BDF848, 0xc)
    GT_MEMBER(Ptr<Object_08BDF848_other_begin>, begin, 0x0);
    GT_MEMBER(Ptr<Object_08BDDCC8>, end, 0x4);
    GT_MEMBER(u32, capacity_end, 0x8);
};

GT_STRUCT(Object_08BDD878_1, 0x10) {
    GT_STRUCT_BEGIN(Object_08BDD878_1, 0x10)
    GT_MEMBER(u16, key, 0x0);
    GT_MEMBER(Object_08BDF848, record_vector, 0x4);
};

GT_STRUCT(Object_08BDD8D8, 0x2) {
    GT_STRUCT_BEGIN(Object_08BDD8D8, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08BDD8D8_2, 0x2) {
    GT_STRUCT_BEGIN(Object_08BDD8D8_2, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08BDD910, 0x2) {
    GT_STRUCT_BEGIN(Object_08BDD910, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08BDD910_2, 0x2) {
    GT_STRUCT_BEGIN(Object_08BDD910_2, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08BDD978, 0x2) {
    GT_STRUCT_BEGIN(Object_08BDD978, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08BDD978_2, 0x2) {
    GT_STRUCT_BEGIN(Object_08BDD978_2, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08BDD9DC, 0x2) {
    GT_STRUCT_BEGIN(Object_08BDD9DC, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08BDD9DC_2, 0x2) {
    GT_STRUCT_BEGIN(Object_08BDD9DC_2, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08BDDA10, 0x2) {
    GT_STRUCT_BEGIN(Object_08BDDA10, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08BDDA10_2, 0x2) {
    GT_STRUCT_BEGIN(Object_08BDDA10_2, 0x2)
    GT_MEMBER(u8, answer, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08BDDA3C, 0x2) {
    GT_STRUCT_BEGIN(Object_08BDDA3C, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08BDDA3C_2, 0x2) {
    GT_STRUCT_BEGIN(Object_08BDDA3C_2, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08BDDA74, 0x2) {
    GT_STRUCT_BEGIN(Object_08BDDA74, 0x2)
    GT_MEMBER(u8, answer, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08BDDA74_2, 0x2) {
    GT_STRUCT_BEGIN(Object_08BDDA74_2, 0x2)
    GT_MEMBER(u8, answer, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08BDDAA0, 0x2) {
    GT_STRUCT_BEGIN(Object_08BDDAA0, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08BDDAA0_2, 0x2) {
    GT_STRUCT_BEGIN(Object_08BDDAA0_2, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08BDDBA0_2, 0x2) {
    GT_STRUCT_BEGIN(Object_08BDDBA0_2, 0x2)
    GT_MEMBER(u8, f0, 0x0);
    GT_MEMBER(u8, f1, 0x1);
};

GT_STRUCT(Object_08BDDCC8_slot, 0x1c) {
    GT_STRUCT_BEGIN(Object_08BDDCC8_slot, 0x1c)
    GT_MEMBER(u32, lower, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, upper, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08BDDCC8, 0x20) {
    GT_STRUCT_BEGIN(Object_08BDDCC8, 0x20)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08BDDCC8_slot, slot, 0x4);
};

GT_STRUCT(Object_08BDDFDC, 0xc) {
    GT_STRUCT_BEGIN(Object_08BDDFDC, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08BDE18C_2, 0x1c) {
    GT_STRUCT_BEGIN(Object_08BDE18C_2, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BDE44C, 0x1c) {
    GT_STRUCT_BEGIN(Object_08BDE44C, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08BDDFDC, first_pair_vector, 0x4);
    GT_MEMBER(Object_08BDDFDC, second_pair_vector, 0x10);
};

GT_STRUCT(Object_08BDE44C_1, 0x0) {
    GT_STRUCT_BEGIN(Object_08BDE44C_1, 0x0)
};

GT_STRUCT(Object_08BDE44C_2, 0x1c) {
    GT_STRUCT_BEGIN(Object_08BDE44C_2, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BDD8D8_2>, f4, 0x4);
    GT_MEMBER(Ptr<Object_08BDD8D8_2>, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Ptr<Object_08BDD910_2>, f10, 0x10);
    GT_MEMBER(Ptr<Object_08BDD910_2>, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08BDE5B0, 0x1c) {
    GT_STRUCT_BEGIN(Object_08BDE5B0, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08BDE5B0_2, 0x18) {
    GT_STRUCT_BEGIN(Object_08BDE5B0_2, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BDD8D8>, source_begin, 0x4);
    GT_MEMBER(u32, source_end, 0x8);
    GT_MEMBER(Ptr<Object_08BDD910>, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08BDE70C, 0x1c) {
    GT_STRUCT_BEGIN(Object_08BDE70C, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, first_span_begin, 0x4);
    GT_MEMBER(u32, first_span_end, 0x8);
    GT_MEMBER(u32, second_span_begin, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08BDE70C_2, 0x1c) {
    GT_STRUCT_BEGIN(Object_08BDE70C_2, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08BDEDEC_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08BDEDEC_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BDF054_result, 0x10) {
    GT_STRUCT_BEGIN(Object_08BDF054_result, 0x10)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08BDF434_3, 0x18) {
    GT_STRUCT_BEGIN(Object_08BDF434_3, 0x18)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08BDD8D8>, f4, 0x4);
    GT_MEMBER(u32, first_span_end, 0x8);
    GT_MEMBER(Ptr<Object_08BDD910>, second_span_begin, 0x10);
    GT_MEMBER(u32, second_span_end, 0x14);
};

GT_STRUCT(Object_08BDF434_source, 0x1c) {
    GT_STRUCT_BEGIN(Object_08BDF434_source, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BDF848_other_begin, 0x1c) {
    GT_STRUCT_BEGIN(Object_08BDF848_other_begin, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08BDFB18_2, 0x10) {
    GT_STRUCT_BEGIN(Object_08BDFB18_2, 0x10)
    GT_MEMBER(u16, key, 0x0);
    GT_MEMBER(Object_08BDF848, f4, 0x4);
};

GT_STRUCT(Object_08BDFB84_destination, 0x10) {
    GT_STRUCT_BEGIN(Object_08BDFB84_destination, 0x10)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(Object_08BDF848, f4, 0x4);
};

GT_STRUCT(Object_08BDFB84_source, 0x10) {
    GT_STRUCT_BEGIN(Object_08BDFB84_source, 0x10)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(Object_08BDF848, f4, 0x4);
};

GT_STRUCT(Object_08BDFFD0_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08BDFFD0_1, 0xc)
    GT_MEMBER(Ptr<Object_08BDFFD0_1>, next, 0x0);
    GT_MEMBER(u32, f8, 0x8);
};

}  // namespace gt::game
