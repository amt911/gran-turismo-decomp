// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08A90034_found, 0x24) {
    GT_STRUCT_BEGIN(Object_08A90034_found, 0x24)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A90034_item, 0x3c) {
    GT_STRUCT_BEGIN(Object_08A90034_item, 0x3c)
    GT_MEMBER(Object_08C2B010, f24, 0x24);
};

GT_STRUCT(Object_08A90034_node, 0x20) {
    GT_STRUCT_BEGIN(Object_08A90034_node, 0x20)
    GT_MEMBER(u32, key, 0x10);
};

GT_STRUCT(Object_08A903FC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A903FC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A90488_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A90488_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A905B4, 0x34) {
    GT_STRUCT_BEGIN(Object_08A905B4, 0x34)
    GT_MEMBER(Object_08A62DC8_parameters, f18, 0x18);
    GT_MEMBER(Ptr<Object_08A61DD4_object>, code_object, 0x30);
};

GT_STRUCT(Object_08A905B4_node, 0x8) {
    GT_STRUCT_BEGIN(Object_08A905B4_node, 0x8)
    GT_MEMBER(u32, key, 0x4);
};

GT_STRUCT(Object_08A90644, 0x34) {
    GT_STRUCT_BEGIN(Object_08A90644, 0x34)
    GT_MEMBER(Ptr<Object_08A90644_owner>, owner, 0x30);
};

GT_STRUCT(Object_08A90644_old, 0x8) {
    GT_STRUCT_BEGIN(Object_08A90644_old, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A90644_owner, 0x20) {
    GT_STRUCT_BEGIN(Object_08A90644_owner, 0x20)
    GT_MEMBER(Ptr<Object_08A90644_slot>, f1C, 0x1c);
};

GT_STRUCT(Object_08A90644_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08A90644_slot, 0x4)
    GT_MEMBER(Ptr<Object_08A6167C>, entry, 0x0);
};

GT_STRUCT(Object_08A907CC_object, 0x38) {
    GT_STRUCT_BEGIN(Object_08A907CC_object, 0x38)
    GT_MEMBER(Object_08C2ABE4, f1C, 0x1c);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_08A90BF4, 0x34) {
    GT_STRUCT_BEGIN(Object_08A90BF4, 0x34)
    GT_MEMBER(u32, weak_pointer, 0x14);
    GT_MEMBER(Ptr<Object_08A9C1C0_list_owner>, list_owner, 0x30);
};

GT_STRUCT(Object_08A90D6C_from, 0x8) {
    GT_STRUCT_BEGIN(Object_08A90D6C_from, 0x8)
    GT_MEMBER(Ptr<u32>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A90D6C_from_v2, 0x8) {
    GT_STRUCT_BEGIN(Object_08A90D6C_from_v2, 0x8)
    GT_MEMBER(Ptr<u32>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A9109C_from, 0x18) {
    GT_STRUCT_BEGIN(Object_08A9109C_from, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A9109C_object, 0x39) {
    GT_STRUCT_BEGIN(Object_08A9109C_object, 0x39)
    GT_MEMBER(u8, f38, 0x38);
};

GT_STRUCT(Object_08A9109C_object_v2, 0x38) {
    GT_STRUCT_BEGIN(Object_08A9109C_object_v2, 0x38)
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_08A9109C_object_v3, 0x3c) {
    GT_STRUCT_BEGIN(Object_08A9109C_object_v3, 0x3c)
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u8, f38, 0x38);
};

GT_STRUCT(Object_08A9109C_object_v4, 0x3a) {
    GT_STRUCT_BEGIN(Object_08A9109C_object_v4, 0x3a)
    GT_MEMBER(u8, f39, 0x39);
};

GT_STRUCT(Object_08A9109C_target, 0x38) {
    GT_STRUCT_BEGIN(Object_08A9109C_target, 0x38)
    GT_MEMBER(u32, chars, 0x28);
};

GT_STRUCT(Object_08A9109C_to, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A9109C_to, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08A91914, 0x24) {
    GT_STRUCT_BEGIN(Object_08A91914, 0x24)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, held_class, 0x14);
};

GT_STRUCT(Object_08A91AEC_current, 0x14) {
    GT_STRUCT_BEGIN(Object_08A91AEC_current, 0x14)
    GT_MEMBER(Ptr<Object_08A91AEC_owner>, owner, 0x10);
};

GT_STRUCT(Object_08A91AEC_node, 0x18) {
    GT_STRUCT_BEGIN(Object_08A91AEC_node, 0x18)
    GT_MEMBER(Ptr<Object_08A91AEC_current>, member, 0x14);
};

GT_STRUCT(Object_08A91AEC_owner, 0x8) {
    GT_STRUCT_BEGIN(Object_08A91AEC_owner, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A91F88_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08A91F88_1, 0x18)
    GT_MEMBER(u32, member, 0x14);
};

GT_STRUCT(Object_08A920E0, 0x14) {
    GT_STRUCT_BEGIN(Object_08A920E0, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08A9223C_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9223C_slot, 0x4)
    GT_MEMBER(u32[1], reference, 0x0);
};

GT_STRUCT(Object_08A922DC_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A922DC_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A92348_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A92348_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A92588_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A92588_1, 0x4)
    GT_MEMBER(u32, existing, 0x0);
};

GT_STRUCT(Object_08A92588_found, 0x4) {
    GT_STRUCT_BEGIN(Object_08A92588_found, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A928E8, 0x4) {
    GT_STRUCT_BEGIN(Object_08A928E8, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A92A9C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A92A9C_3, 0x4)
    GT_MEMBER(Ptr<Object_08A92A9C_current>, node, 0x0);
};

GT_STRUCT(Object_08A92A9C_current, 0x18) {
    GT_STRUCT_BEGIN(Object_08A92A9C_current, 0x18)
    GT_MEMBER(Object_089613A8, f0, 0x0);
};

GT_STRUCT(Object_08A92A9C_entry, 0x14) {
    GT_STRUCT_BEGIN(Object_08A92A9C_entry, 0x14)
    GT_MEMBER(u32, key, 0x10);
};

GT_STRUCT(Object_08A92A9C_shortest, 0x4) {
    GT_STRUCT_BEGIN(Object_08A92A9C_shortest, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A92F60_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A92F60_3, 0x4)
    GT_MEMBER(Ptr<Object_08A92F60_object>, f0, 0x0);
};

GT_STRUCT(Object_08A92F60_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A92F60_object, 0x4)
    GT_MEMBER(Ptr<Object_08A92F60_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A92F60_object_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A92F60_object_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A92F60_owner, 0x3c) {
    GT_STRUCT_BEGIN(Object_08A92F60_owner, 0x3c)
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08A92F60_table, 0x10c) {
    GT_STRUCT_BEGIN(Object_08A92F60_table, 0x10c)
    GT_MEMBER(u32, f108, 0x108);
};

GT_STRUCT(Object_08A92F60_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08A92F60_target, 0x4)
    GT_MEMBER(Ptr<Object_08A92F60_table>, table, 0x0);
};

GT_STRUCT(Object_08A930E8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A930E8_3, 0x4)
    GT_MEMBER(Ptr<Object_08A930E8_front>, front, 0x0);
};

GT_STRUCT(Object_08A930E8_found, 0x14) {
    GT_STRUCT_BEGIN(Object_08A930E8_found, 0x14)
    GT_MEMBER(u32, key, 0x10);
};

GT_STRUCT(Object_08A930E8_front, 0x18) {
    GT_STRUCT_BEGIN(Object_08A930E8_front, 0x18)
    GT_MEMBER(Object_089613A8, f0, 0x0);
};

GT_STRUCT(Object_08A930E8_shorter, 0x4) {
    GT_STRUCT_BEGIN(Object_08A930E8_shorter, 0x4)
    GT_MEMBER(u32, length, 0x0);
};

GT_STRUCT(Object_08A93444, 0xc) {
    GT_STRUCT_BEGIN(Object_08A93444, 0xc)
    GT_MEMBER(Ptr<Object_08A72758>, f8, 0x8);
};

GT_STRUCT(Object_08A9344C, 0xc) {
    GT_STRUCT_BEGIN(Object_08A9344C, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A93454, 0xc) {
    GT_STRUCT_BEGIN(Object_08A93454, 0xc)
    GT_MEMBER(Ptr<Object_08A72790>, f8, 0x8);
};

GT_STRUCT(Object_08A9345C, 0xc) {
    GT_STRUCT_BEGIN(Object_08A9345C, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A93464, 0xc) {
    GT_STRUCT_BEGIN(Object_08A93464, 0xc)
    GT_MEMBER(Ptr<Object_08A727B0>, f8, 0x8);
};

GT_STRUCT(Object_08A9346C, 0xc) {
    GT_STRUCT_BEGIN(Object_08A9346C, 0xc)
    GT_MEMBER(Ptr<Object_08A72798>, f8, 0x8);
};

GT_STRUCT(Object_08A93474, 0xc) {
    GT_STRUCT_BEGIN(Object_08A93474, 0xc)
    GT_MEMBER(Ptr<Object_08A93474_4>, owner, 0x4);
    GT_MEMBER(u32, target, 0x8);
};

GT_STRUCT(Object_08A93474_4, 0x34) {
    GT_STRUCT_BEGIN(Object_08A93474_4, 0x34)
    GT_MEMBER(Ptr<Object_08A93474_record>, f30, 0x30);
};

GT_STRUCT(Object_08A93474_record, 0x10) {
    GT_STRUCT_BEGIN(Object_08A93474_record, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A934C4, 0x8) {
    GT_STRUCT_BEGIN(Object_08A934C4, 0x8)
    GT_MEMBER(Ptr<Object_08A934C4_4>, f4, 0x4);
};

GT_STRUCT(Object_08A934C4_4, 0x34) {
    GT_STRUCT_BEGIN(Object_08A934C4_4, 0x34)
    GT_MEMBER(Ptr<Object_08A934C4_member>, f30, 0x30);
};

GT_STRUCT(Object_08A934C4_member, 0x34) {
    GT_STRUCT_BEGIN(Object_08A934C4_member, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08A93500_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08A93500_1, 0x8)
    GT_MEMBER(Ptr<Object_08A93500_1_4>, object_holder, 0x4);
};

GT_STRUCT(Object_08A93500_1_4, 0x34) {
    GT_STRUCT_BEGIN(Object_08A93500_1_4, 0x34)
    GT_MEMBER(Ptr<Object_08A93500_object>, f30, 0x30);
};

GT_STRUCT(Object_08A93500_object, 0x38) {
    GT_STRUCT_BEGIN(Object_08A93500_object, 0x38)
    GT_MEMBER(u32, string_value, 0x28);
};

GT_STRUCT(Object_08A93578_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08A93578_1, 0x8)
    GT_MEMBER(Ptr<Object_08A93578_p>, entry_holder, 0x4);
};

GT_STRUCT(Object_08A93578_node, 0x8) {
    GT_STRUCT_BEGIN(Object_08A93578_node, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A93578_p, 0x34) {
    GT_STRUCT_BEGIN(Object_08A93578_p, 0x34)
    GT_MEMBER(Ptr<Object_08A93578_node>, node, 0x14);
    GT_MEMBER(Ptr<Object_08A93578_s0>, f30, 0x30);
};

GT_STRUCT(Object_08A93578_s0, 0x3c) {
    GT_STRUCT_BEGIN(Object_08A93578_s0, 0x3c)
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_08A93698_0, 0x120) {
    GT_STRUCT_BEGIN(Object_08A93698_0, 0x120)
    GT_MEMBER(u32, f11C, 0x11c);
};

GT_STRUCT(Object_08A93794_answer, 0xe4) {
    GT_STRUCT_BEGIN(Object_08A93794_answer, 0xe4)
    GT_MEMBER(u32, fD8, 0xd8);
    GT_MEMBER(u32, callback, 0xe0);
};

GT_STRUCT(Object_08A939F4_table, 0x5b0) {
    GT_STRUCT_BEGIN(Object_08A939F4_table, 0x5b0)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, fD8, 0xd8);
    GT_MEMBER(u32, read_bytes_method, 0xdc);
    GT_MEMBER(u32, f5AC, 0x5ac);
};

GT_STRUCT(Object_08A93CC8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A93CC8_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A94758, 0x24) {
    GT_STRUCT_BEGIN(Object_08A94758, 0x24)
    GT_MEMBER(Ptr<Object_0880D054_2>, f14, 0x14);
    GT_MEMBER(u32, size, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, alignment, 0x20);
};

GT_STRUCT(Object_08A948DC_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08A948DC_1, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A94B24_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A94B24_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A94B90_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A94B90_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A94BE8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A94BE8_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A94CF4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A94CF4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A94DE0_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08A94DE0_3, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A94DE0_slot_target_of, 0x4) {
    GT_STRUCT_BEGIN(Object_08A94DE0_slot_target_of, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A94DE0_target_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A94DE0_target_v2, 0x4)
    GT_MEMBER(Ptr<Object_08A94DE0_target_v2_0>, f0, 0x0);
};

GT_STRUCT(Object_08A94DE0_target_v2_0, 0xe4) {
    GT_STRUCT_BEGIN(Object_08A94DE0_target_v2_0, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08A94DE0_target_v3, 0x24) {
    GT_STRUCT_BEGIN(Object_08A94DE0_target_v3, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08A94FEC_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A94FEC_2, 0x4)
    GT_MEMBER(Ptr<s8>, f0, 0x0);
};

GT_STRUCT(Object_08A95220, 0x4) {
    GT_STRUCT_BEGIN(Object_08A95220, 0x4)
    GT_MEMBER(Ptr<Object_08A95220_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08A95220_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A95220_3, 0x4)
    GT_MEMBER(Ptr<Object_08A95220_object>, f0, 0x0);
};

GT_STRUCT(Object_08A95220_again, 0x4) {
    GT_STRUCT_BEGIN(Object_08A95220_again, 0x4)
    GT_MEMBER(Ptr<Object_08A95220_again_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A95220_again_0, 0xe4) {
    GT_STRUCT_BEGIN(Object_08A95220_again_0, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08A95220_holder, 0xe4) {
    GT_STRUCT_BEGIN(Object_08A95220_holder, 0xe4)
    GT_MEMBER(u32, fE0, 0xe0);
};

GT_STRUCT(Object_08A95220_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A95220_object, 0x4)
    GT_MEMBER(Ptr<Object_08A95220_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A95220_object_0, 0xe0) {
    GT_STRUCT_BEGIN(Object_08A95220_object_0, 0xe0)
    GT_MEMBER(u32, fD8, 0xd8);
    GT_MEMBER(u32, fDC, 0xdc);
};

GT_STRUCT(Object_08A95220_temporary, 0x4) {
    GT_STRUCT_BEGIN(Object_08A95220_temporary, 0x4)
    GT_MEMBER(Ptr<Object_08A95220_holder>, holder, 0x0);
};

GT_STRUCT(Object_08A95220_vtable, 0xe0) {
    GT_STRUCT_BEGIN(Object_08A95220_vtable, 0xe0)
    GT_MEMBER(u32, fD8, 0xd8);
    GT_MEMBER(u32, fDC, 0xdc);
};

GT_STRUCT(Object_08A95378_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A95378_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A954B8, 0x4) {
    GT_STRUCT_BEGIN(Object_08A954B8, 0x4)
    GT_MEMBER(Ptr<Object_08A954B8_vtable_v2>, method_table, 0x0);
};

GT_STRUCT(Object_08A954B8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A954B8_3, 0x4)
    GT_MEMBER(Ptr<Object_08A954B8_object>, f0, 0x0);
};

GT_STRUCT(Object_08A954B8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A954B8_object, 0x4)
    GT_MEMBER(Ptr<Object_08A954B8_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08A954B8_vtable, 0xe0) {
    GT_STRUCT_BEGIN(Object_08A954B8_vtable, 0xe0)
    GT_MEMBER(u32, fD8, 0xd8);
    GT_MEMBER(u32, fDC, 0xdc);
};

GT_STRUCT(Object_08A954B8_vtable_v2, 0xe0) {
    GT_STRUCT_BEGIN(Object_08A954B8_vtable_v2, 0xe0)
    GT_MEMBER(u32, fD8, 0xd8);
    GT_MEMBER(u32, fDC, 0xdc);
};

GT_STRUCT(Object_08A95718_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08A95718_1, 0x20)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, extra, 0x1c);
};

GT_STRUCT(Object_08A95718_sentinel, 0xf0) {
    GT_STRUCT_BEGIN(Object_08A95718_sentinel, 0xf0)
    GT_MEMBER(Object_08A93794_answer, method_table, 0xc);
};

GT_STRUCT(Object_08A95A6C_0, 0xdc) {
    GT_STRUCT_BEGIN(Object_08A95A6C_0, 0xdc)
    GT_MEMBER(u32, fD8, 0xd8);
};

GT_STRUCT(Object_08A95B74, 0x15) {
    GT_STRUCT_BEGIN(Object_08A95B74, 0x15)
    GT_MEMBER(u8, f14, 0x14);
};

GT_STRUCT(Object_08A95B74_1, 0x15) {
    GT_STRUCT_BEGIN(Object_08A95B74_1, 0x15)
    GT_MEMBER(u8, f14, 0x14);
};

GT_STRUCT(Object_08A95BB8, 0x15) {
    GT_STRUCT_BEGIN(Object_08A95BB8, 0x15)
    GT_MEMBER(u8, f14, 0x14);
};

GT_STRUCT(Object_08A95BC8, 0x15) {
    GT_STRUCT_BEGIN(Object_08A95BC8, 0x15)
    GT_MEMBER(u8, f14, 0x14);
};

GT_STRUCT(Object_08A95DE0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A95DE0_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A95E4C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A95E4C_1, 0x4)
    GT_MEMBER(Ptr<Object_08A95E4C_object>, f0, 0x0);
};

GT_STRUCT(Object_08A95E4C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A95E4C_object, 0x4)
    GT_MEMBER(Ptr<Object_08A95E4C_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A95E4C_object_0, 0x38) {
    GT_STRUCT_BEGIN(Object_08A95E4C_object_0, 0x38)
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_08A9600C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9600C_1, 0x4)
    GT_MEMBER(Ptr<Object_08A9600C_object>, f0, 0x0);
};

GT_STRUCT(Object_08A9600C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9600C_object, 0x4)
    GT_MEMBER(Ptr<Object_08A9600C_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A9600C_object_0, 0x38) {
    GT_STRUCT_BEGIN(Object_08A9600C_object_0, 0x38)
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_08A96120_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A96120_2, 0x4)
    GT_MEMBER(Ptr<Object_08A96120_object>, f0, 0x0);
};

GT_STRUCT(Object_08A96120_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A96120_object, 0x4)
    GT_MEMBER(Ptr<Object_08A96120_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A96120_object_0, 0x38) {
    GT_STRUCT_BEGIN(Object_08A96120_object_0, 0x38)
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_08A96194_1, 0x15) {
    GT_STRUCT_BEGIN(Object_08A96194_1, 0x15)
    GT_MEMBER(s8, f14, 0x14);
};

GT_STRUCT(Object_08A9631C, 0x15) {
    GT_STRUCT_BEGIN(Object_08A9631C, 0x15)
    GT_MEMBER(u8, f14, 0x14);
};

GT_STRUCT(Object_08A9639C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9639C_3, 0x4)
    GT_MEMBER(Ptr<Object_08A9639C_box>, box, 0x0);
};

GT_STRUCT(Object_08A9639C_box, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9639C_box, 0x4)
    GT_MEMBER(Ptr<Object_08A9639C_box_0>, f0, 0x0);
};

GT_STRUCT(Object_08A9639C_box_0, 0x38) {
    GT_STRUCT_BEGIN(Object_08A9639C_box_0, 0x38)
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_08A9661C, 0x15) {
    GT_STRUCT_BEGIN(Object_08A9661C, 0x15)
    GT_MEMBER(s8, f14, 0x14);
};

GT_STRUCT(Object_08A9661C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9661C_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A966B8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A966B8_3, 0x4)
    GT_MEMBER(Ptr<Object_08A966B8_3_0>, f0, 0x0);
};

GT_STRUCT(Object_08A966B8_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08A966B8_3_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A967C0, 0x15) {
    GT_STRUCT_BEGIN(Object_08A967C0, 0x15)
    GT_MEMBER(s8, f14, 0x14);
};

GT_STRUCT(Object_08A968C4, 0x15) {
    GT_STRUCT_BEGIN(Object_08A968C4, 0x15)
    GT_MEMBER(s8, f14, 0x14);
};

GT_STRUCT(Object_08A968C4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A968C4_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A969C8, 0x15) {
    GT_STRUCT_BEGIN(Object_08A969C8, 0x15)
    GT_MEMBER(s8, f14, 0x14);
};

GT_STRUCT(Object_08A96A10, 0x15) {
    GT_STRUCT_BEGIN(Object_08A96A10, 0x15)
    GT_MEMBER(s8, f14, 0x14);
};

GT_STRUCT(Object_08A96A58, 0x15) {
    GT_STRUCT_BEGIN(Object_08A96A58, 0x15)
    GT_MEMBER(s8, f14, 0x14);
};

GT_STRUCT(Object_08A96AA0, 0x16) {
    GT_STRUCT_BEGIN(Object_08A96AA0, 0x16)
    GT_MEMBER(u16, f14, 0x14);
};

GT_STRUCT(Object_08A96AF8, 0x16) {
    GT_STRUCT_BEGIN(Object_08A96AF8, 0x16)
    GT_MEMBER(u16, f14, 0x14);
};

GT_STRUCT(Object_08A96B50, 0x15) {
    GT_STRUCT_BEGIN(Object_08A96B50, 0x15)
    GT_MEMBER(s8, f14, 0x14);
};

GT_STRUCT(Object_08A96BA4, 0x18) {
    GT_STRUCT_BEGIN(Object_08A96BA4, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A96CF8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A96CF8_3, 0x4)
    GT_MEMBER(Ptr<Object_08A96CF8_box>, box, 0x0);
};

GT_STRUCT(Object_08A96CF8_box, 0x4) {
    GT_STRUCT_BEGIN(Object_08A96CF8_box, 0x4)
    GT_MEMBER(Ptr<Object_08A96CF8_box_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A96CF8_box_0, 0x50) {
    GT_STRUCT_BEGIN(Object_08A96CF8_box_0, 0x50)
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_08A96D78_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A96D78_3, 0x4)
    GT_MEMBER(Ptr<Object_08A96D78_box>, box, 0x0);
};

GT_STRUCT(Object_08A96D78_box, 0x4) {
    GT_STRUCT_BEGIN(Object_08A96D78_box, 0x4)
    GT_MEMBER(Ptr<Object_08A96D78_box_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A96D78_box_0, 0x50) {
    GT_STRUCT_BEGIN(Object_08A96D78_box_0, 0x50)
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_08A96DF8, 0x15) {
    GT_STRUCT_BEGIN(Object_08A96DF8, 0x15)
    GT_MEMBER(s8, f14, 0x14);
};

GT_STRUCT(Object_08A96E78, 0x15) {
    GT_STRUCT_BEGIN(Object_08A96E78, 0x15)
    GT_MEMBER(s8, f14, 0x14);
};

GT_STRUCT(Object_08A9706C_1, 0x15) {
    GT_STRUCT_BEGIN(Object_08A9706C_1, 0x15)
    GT_MEMBER(s8, f14, 0x14);
};

GT_STRUCT(Object_08A97108_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A97108_1, 0x4)
    GT_MEMBER(Ptr<Object_08A97108_1_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A97108_1_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A97108_1_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A9718C, 0x18) {
    GT_STRUCT_BEGIN(Object_08A9718C, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, callback, 0x14);
};

GT_STRUCT(Object_08A971B4, 0x4) {
    GT_STRUCT_BEGIN(Object_08A971B4, 0x4)
    GT_MEMBER(Ptr<Object_08A971B4_0>, f0, 0x0);
};

GT_STRUCT(Object_08A971B4_0, 0x3c) {
    GT_STRUCT_BEGIN(Object_08A971B4_0, 0x3c)
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08A971B4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A971B4_1, 0x4)
    GT_MEMBER(Ptr<Object_08A61584>, target, 0x0);
};

GT_STRUCT(Object_08A9728C, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9728C, 0x4)
    GT_MEMBER(Ptr<Object_08A9728C_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A9728C_0, 0x3c) {
    GT_STRUCT_BEGIN(Object_08A9728C_0, 0x3c)
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08A9728C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9728C_1, 0x4)
    GT_MEMBER(Ptr<Object_08A61584>, target, 0x0);
};

GT_STRUCT(Object_08A9737C_0, 0xdc) {
    GT_STRUCT_BEGIN(Object_08A9737C_0, 0xdc)
    GT_MEMBER(u32, fD8, 0xd8);
};

GT_STRUCT(Object_08A973BC, 0x18) {
    GT_STRUCT_BEGIN(Object_08A973BC, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u8, f14, 0x14);
};

GT_STRUCT(Object_08A976E0_1, 0x15) {
    GT_STRUCT_BEGIN(Object_08A976E0_1, 0x15)
    GT_MEMBER(u8, f14, 0x14);
};

GT_STRUCT(Object_08A97728_1, 0x15) {
    GT_STRUCT_BEGIN(Object_08A97728_1, 0x15)
    GT_MEMBER(u8, f14, 0x14);
};

GT_STRUCT(Object_08A977E4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A977E4_1, 0x4)
    GT_MEMBER(Ptr<Object_08A977E4_object>, f0, 0x0);
};

GT_STRUCT(Object_08A977E4_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A977E4_object, 0x4)
    GT_MEMBER(Ptr<Object_08A977E4_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A977E4_object_0, 0x34) {
    GT_STRUCT_BEGIN(Object_08A977E4_object_0, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08A978D4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A978D4_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A978D4_handle, 0x15) {
    GT_STRUCT_BEGIN(Object_08A978D4_handle, 0x15)
    GT_MEMBER(u8, f14, 0x14);
};

GT_STRUCT(Object_08A97ACC_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A97ACC_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A97B40_1, 0x15) {
    GT_STRUCT_BEGIN(Object_08A97B40_1, 0x15)
    GT_MEMBER(u8, f14, 0x14);
};

GT_STRUCT(Object_08A97C70, 0x15) {
    GT_STRUCT_BEGIN(Object_08A97C70, 0x15)
    GT_MEMBER(u8, f14, 0x14);
};

GT_STRUCT(Object_08A97C70_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A97C70_3, 0x4)
    GT_MEMBER(Ptr<Object_08A97C70_object>, f0, 0x0);
};

GT_STRUCT(Object_08A97C70_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A97C70_object, 0x4)
    GT_MEMBER(Ptr<Object_08A97C70_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A97C70_object_0, 0x34) {
    GT_STRUCT_BEGIN(Object_08A97C70_object_0, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08A97CF8, 0x15) {
    GT_STRUCT_BEGIN(Object_08A97CF8, 0x15)
    GT_MEMBER(u8, f14, 0x14);
};

GT_STRUCT(Object_08A97CF8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A97CF8_3, 0x4)
    GT_MEMBER(Ptr<Object_08A97CF8_object>, f0, 0x0);
};

GT_STRUCT(Object_08A97CF8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A97CF8_object, 0x4)
    GT_MEMBER(Ptr<Object_08A97CF8_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A97CF8_object_0, 0x34) {
    GT_STRUCT_BEGIN(Object_08A97CF8_object_0, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08A97D80, 0x15) {
    GT_STRUCT_BEGIN(Object_08A97D80, 0x15)
    GT_MEMBER(u8, f14, 0x14);
};

GT_STRUCT(Object_08A97DC8, 0x15) {
    GT_STRUCT_BEGIN(Object_08A97DC8, 0x15)
    GT_MEMBER(u8, f14, 0x14);
};

GT_STRUCT(Object_08A97F54, 0x15) {
    GT_STRUCT_BEGIN(Object_08A97F54, 0x15)
    GT_MEMBER(u8, f14, 0x14);
};

GT_STRUCT(Object_08A97FF8_entry, 0xc) {
    GT_STRUCT_BEGIN(Object_08A97FF8_entry, 0xc)
    GT_MEMBER(u32, symbol, 0x0);
    GT_MEMBER(Object_08C2DB60_2, method_pair, 0x4);
};

GT_STRUCT(Object_08A98194_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A98194_1, 0x4)
    GT_MEMBER(Ptr<Object_08A98194_1_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A98194_1_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A98194_1_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A983F0_range, 0x8) {
    GT_STRUCT_BEGIN(Object_08A983F0_range, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<u32>, f4, 0x4);
};

GT_STRUCT(Object_08A983F0_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A983F0_1, 0x1c)
    GT_MEMBER(Object_08A983F0_range, f14, 0x14);
};

GT_STRUCT(Object_08A984F8_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A984F8_2, 0x4)
    GT_MEMBER(Ptr<s8>, cursor, 0x0);
};

GT_STRUCT(Object_08A985C8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A985C8_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A986F4, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A986F4, 0x1c)
    GT_MEMBER(Ptr<u32>, begin, 0x14);
    GT_MEMBER(u32, end, 0x18);
};

GT_STRUCT(Object_08A986F4_5, 0x0) {
    GT_STRUCT_BEGIN(Object_08A986F4_5, 0x0)
};

GT_STRUCT(Object_08A98CDC, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A98CDC, 0x1c)
    GT_MEMBER(Ptr<u32>, f14, 0x14);
    GT_MEMBER(u32, last, 0x18);
};

GT_STRUCT(Object_08A98CDC_3, 0x0) {
    GT_STRUCT_BEGIN(Object_08A98CDC_3, 0x0)
};

GT_STRUCT(Object_08A98CDC_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08A98CDC_entry, 0x4)
    GT_MEMBER(Ptr<Object_08A98CDC_entry_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A98CDC_entry_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A98CDC_entry_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A98E14, 0x18) {
    GT_STRUCT_BEGIN(Object_08A98E14, 0x18)
    GT_MEMBER(Ptr<u32>, f14, 0x14);
};

GT_STRUCT(Object_08A99050_record, 0x8) {
    GT_STRUCT_BEGIN(Object_08A99050_record, 0x8)
    GT_MEMBER(Ptr<Object_08C2E0AC_1>, begin, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A99050_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A99050_1, 0x1c)
    GT_MEMBER(Object_08A99050_record, record, 0x14);
};

GT_STRUCT(Object_08A990D4, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A990D4, 0x1c)
    GT_MEMBER(Ptr<Object_08A990D4_begin>, begin, 0x14);
    GT_MEMBER(u32, end, 0x18);
};

GT_STRUCT(Object_08A990D4_begin, 0x14) {
    GT_STRUCT_BEGIN(Object_08A990D4_begin, 0x14)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A990D4_element, 0x4) {
    GT_STRUCT_BEGIN(Object_08A990D4_element, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A993B4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A993B4_1, 0x4)
    GT_MEMBER(u32, target, 0x0);
};

GT_STRUCT(Object_08A993B4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A993B4_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A993B4_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08A993B4_target, 0x4)
    GT_MEMBER(Ptr<Object_08A993B4_target_0>, f0, 0x0);
};

GT_STRUCT(Object_08A993B4_target_0, 0x8c) {
    GT_STRUCT_BEGIN(Object_08A993B4_target_0, 0x8c)
    GT_MEMBER(u32, f88, 0x88);
};

GT_STRUCT(Object_08A993B4_target_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A993B4_target_v2, 0x4)
    GT_MEMBER(Ptr<Object_08A993B4_target_v2_0>, f0, 0x0);
};

GT_STRUCT(Object_08A993B4_target_v2_0, 0x8c) {
    GT_STRUCT_BEGIN(Object_08A993B4_target_v2_0, 0x8c)
    GT_MEMBER(u32, f88, 0x88);
};

GT_STRUCT(Object_08A993B4_target_v3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A993B4_target_v3, 0x4)
    GT_MEMBER(Ptr<Object_08A993B4_target_v3_0>, f0, 0x0);
};

GT_STRUCT(Object_08A993B4_target_v3_0, 0x8c) {
    GT_STRUCT_BEGIN(Object_08A993B4_target_v3_0, 0x8c)
    GT_MEMBER(u32, f88, 0x88);
};

GT_STRUCT(Object_08A99680, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A99680, 0x1c)
    GT_MEMBER(Ptr<u32>, begin, 0x14);
    GT_MEMBER(u32, end, 0x18);
};

GT_STRUCT(Object_08A99728_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08A99728_target, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A997D0, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A997D0, 0x1c)
    GT_MEMBER(Ptr<Object_08C2E7C4>, f14, 0x14);
    GT_MEMBER(Ptr<u32>, end, 0x18);
};

GT_STRUCT(Object_08A997D0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A997D0_1, 0x4)
    GT_MEMBER(Ptr<Object_08C2E724_table>, table, 0x0);
};

GT_STRUCT(Object_08A9997C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9997C_1, 0x4)
    GT_MEMBER(Ptr<Object_08A9997C_1_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A9997C_1_0, 0x88) {
    GT_STRUCT_BEGIN(Object_08A9997C_1_0, 0x88)
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(Object_08A9997C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9997C_2, 0x4)
    GT_MEMBER(Ptr<Object_08A9997C_object>, f0, 0x0);
};

GT_STRUCT(Object_08A9997C_inner, 0x8c) {
    GT_STRUCT_BEGIN(Object_08A9997C_inner, 0x8c)
    GT_MEMBER(Ptr<Object_08A9997C_inner_0>, f0, 0x0);
    GT_MEMBER(u32, f84, 0x84);
    GT_MEMBER(u32, f88, 0x88);
};

GT_STRUCT(Object_08A9997C_inner_0, 0x64) {
    GT_STRUCT_BEGIN(Object_08A9997C_inner_0, 0x64)
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f60, 0x60);
};

GT_STRUCT(Object_08A9997C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9997C_object, 0x4)
    GT_MEMBER(Ptr<Object_08A9997C_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A9997C_object_0, 0x50) {
    GT_STRUCT_BEGIN(Object_08A9997C_object_0, 0x50)
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_08A99B64_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A99B64_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A99B64_item, 0x4) {
    GT_STRUCT_BEGIN(Object_08A99B64_item, 0x4)
    GT_MEMBER(Ptr<Object_08A99B64_item_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A99B64_item_0, 0x2c) {
    GT_STRUCT_BEGIN(Object_08A99B64_item_0, 0x2c)
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08A99B64_key_source, 0x4) {
    GT_STRUCT_BEGIN(Object_08A99B64_key_source, 0x4)
    GT_MEMBER(Ptr<Object_08A99B64_key_source_0>, f0, 0x0);
};

GT_STRUCT(Object_08A99B64_key_source_0, 0x50) {
    GT_STRUCT_BEGIN(Object_08A99B64_key_source_0, 0x50)
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_08A99B64_key_source_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A99B64_key_source_v2, 0x4)
    GT_MEMBER(Ptr<Object_08A99B64_key_source_v2_0>, f0, 0x0);
};

GT_STRUCT(Object_08A99B64_key_source_v2_0, 0x50) {
    GT_STRUCT_BEGIN(Object_08A99B64_key_source_v2_0, 0x50)
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_08A99B64_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08A99B64_target, 0x4)
    GT_MEMBER(Ptr<Object_08A99B64_target_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A99B64_target_0, 0x68) {
    GT_STRUCT_BEGIN(Object_08A99B64_target_0, 0x68)
    GT_MEMBER(u32, f64, 0x64);
};

GT_STRUCT(Object_08A99CB0, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A99CB0, 0x1c)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08A9A048_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9A048_2, 0x4)
    GT_MEMBER(u32, key_value, 0x0);
};

GT_STRUCT(Object_08A9A1A0_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A9A1A0_1, 0x1c)
    GT_MEMBER(Ptr<u32>, begin, 0x14);
    GT_MEMBER(u32, end, 0x18);
};

GT_STRUCT(Object_08A9A414_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08A9A414_1, 0x18)
    GT_MEMBER(u32, items, 0x14);
};

GT_STRUCT(Object_08A9A448_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9A448_object, 0x4)
    GT_MEMBER(Ptr<Object_08A9A448_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A9A448_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08A9A448_object_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08A9A704_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A9A704_1, 0x1c)
    GT_MEMBER(Ptr<Object_08A9A704_1_0>, method_table, 0x0);
    GT_MEMBER(Ptr<u32>, begin, 0x14);
    GT_MEMBER(u32, end, 0x18);
};

GT_STRUCT(Object_08A9A704_1_0, 0x28) {
    GT_STRUCT_BEGIN(Object_08A9A704_1_0, 0x28)
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08A9A704_element, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9A704_element, 0x4)
    GT_MEMBER(Ptr<Object_08A9A704_element_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A9A704_element_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A9A704_element_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A9A948_1, 0x28) {
    GT_STRUCT_BEGIN(Object_08A9A948_1, 0x28)
    GT_MEMBER(Object_08B8A03C, items, 0x14);
};

GT_STRUCT(Object_08A9AA30_owner, 0x28) {
    GT_STRUCT_BEGIN(Object_08A9AA30_owner, 0x28)
    GT_MEMBER(Object_08B8A03C, f14, 0x14);
};

GT_STRUCT(Object_08A9AAD4_begin, 0x8) {
    GT_STRUCT_BEGIN(Object_08A9AAD4_begin, 0x8)
    GT_MEMBER(Ptr<Object_08C2E0AC_1>, f0, 0x0);
    GT_MEMBER(u32, last, 0x4);
};

GT_STRUCT(Object_08A9AAD4, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A9AAD4, 0x1c)
    GT_MEMBER(Object_08A9AAD4_begin, items, 0x14);
};

GT_STRUCT(Object_08A9ABA0, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A9ABA0, 0x1c)
    GT_MEMBER(u32, begin, 0x14);
    GT_MEMBER(u32, end, 0x18);
};

GT_STRUCT(Object_08A9ABA0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9ABA0_1, 0x4)
    GT_MEMBER(Ptr<Object_08A9ABA0_element>, element, 0x0);
};

GT_STRUCT(Object_08A9ABA0_element, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9ABA0_element, 0x4)
    GT_MEMBER(Ptr<Object_08A9ABA0_element_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A9ABA0_element_0, 0xd0) {
    GT_STRUCT_BEGIN(Object_08A9ABA0_element_0, 0xd0)
    GT_MEMBER(u32, fCC, 0xcc);
};

GT_STRUCT(Object_08A9ACC8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9ACC8_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A9AE0C_items, 0x8) {
    GT_STRUCT_BEGIN(Object_08A9AE0C_items, 0x8)
    GT_MEMBER(Ptr<Object_08A9AE0C_from>, begin, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_08A9AE0C_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A9AE0C_1, 0x1c)
    GT_MEMBER(Object_08A9AE0C_items, f14, 0x14);
};

GT_STRUCT(Object_08A9AE0C_from, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9AE0C_from, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A9AF28_1, 0x0) {
    GT_STRUCT_BEGIN(Object_08A9AF28_1, 0x0)
};

GT_STRUCT(Object_08A9AFD4_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9AFD4_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A9B05C_elements, 0x8) {
    GT_STRUCT_BEGIN(Object_08A9B05C_elements, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A9B05C_elements_v2, 0x8) {
    GT_STRUCT_BEGIN(Object_08A9B05C_elements_v2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<u32>, f4, 0x4);
};

GT_STRUCT(Object_08A9B1C4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9B1C4_3, 0x4)
    GT_MEMBER(Ptr<Object_08A9B1C4_item>, f0, 0x0);
};

GT_STRUCT(Object_08A9B1C4_item, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9B1C4_item, 0x4)
    GT_MEMBER(Ptr<Object_08A9B1C4_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08A9B1C4_list, 0x8) {
    GT_STRUCT_BEGIN(Object_08A9B1C4_list, 0x8)
    GT_MEMBER(Ptr<u32>, end, 0x4);
};

GT_STRUCT(Object_08A9B1C4_owner, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A9B1C4_owner, 0x1c)
    GT_MEMBER(Object_08A9B1C4_list, f14, 0x14);
};

GT_STRUCT(Object_08A9B1C4_vtable, 0x40) {
    GT_STRUCT_BEGIN(Object_08A9B1C4_vtable, 0x40)
    GT_MEMBER(u32, method, 0x3c);
};

GT_STRUCT(Object_08A9B2C0_source_vector, 0x8) {
    GT_STRUCT_BEGIN(Object_08A9B2C0_source_vector, 0x8)
    GT_MEMBER(u32, begin, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_08A9B2C0_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A9B2C0_1, 0x1c)
    GT_MEMBER(Object_08A9B2C0_source_vector, items, 0x14);
};

GT_STRUCT(Object_08A9BACC, 0x3c) {
    GT_STRUCT_BEGIN(Object_08A9BACC, 0x3c)
    GT_MEMBER(Object_089613A8, list_head, 0x24);
};

GT_STRUCT(Object_08A9BACC_node, 0xc) {
    GT_STRUCT_BEGIN(Object_08A9BACC_node, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A9BB40_1, 0x0) {
    GT_STRUCT_BEGIN(Object_08A9BB40_1, 0x0)
};

GT_STRUCT(Object_08A9BB98_1, 0x0) {
    GT_STRUCT_BEGIN(Object_08A9BB98_1, 0x0)
};

GT_STRUCT(Object_08A9BBF0, 0x0) {
    GT_STRUCT_BEGIN(Object_08A9BBF0, 0x0)
};

GT_STRUCT(Object_08A9BC30, 0x0) {
    GT_STRUCT_BEGIN(Object_08A9BC30, 0x0)
};

GT_STRUCT(Object_08A9BC70, 0x0) {
    GT_STRUCT_BEGIN(Object_08A9BC70, 0x0)
};

GT_STRUCT(Object_08A9BCB0, 0x0) {
    GT_STRUCT_BEGIN(Object_08A9BCB0, 0x0)
};

GT_STRUCT(Object_08A9BCF0, 0x0) {
    GT_STRUCT_BEGIN(Object_08A9BCF0, 0x0)
};

GT_STRUCT(Object_08A9BD30, 0x0) {
    GT_STRUCT_BEGIN(Object_08A9BD30, 0x0)
};

GT_STRUCT(Object_08A9BD70, 0x0) {
    GT_STRUCT_BEGIN(Object_08A9BD70, 0x0)
};

GT_STRUCT(Object_08A9BDB0, 0x54) {
    GT_STRUCT_BEGIN(Object_08A9BDB0, 0x54)
    GT_MEMBER(u32, f44, 0x44);
};

GT_STRUCT(Object_08A9BE00, 0x58) {
    GT_STRUCT_BEGIN(Object_08A9BE00, 0x58)
    GT_MEMBER(u32, f48, 0x48);
};

GT_STRUCT(Object_08A9BE40_1, 0x0) {
    GT_STRUCT_BEGIN(Object_08A9BE40_1, 0x0)
};

GT_STRUCT(Object_08A9BED4, 0x3c) {
    GT_STRUCT_BEGIN(Object_08A9BED4, 0x3c)
    GT_MEMBER(u32, attached_object, 0x34);
    GT_MEMBER(Ptr<Object_08808D54>, named_values, 0x38);
};

GT_STRUCT(Object_08A9BED4_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9BED4_2, 0x4)
    GT_MEMBER(Ptr<Object_08808D54>, f0, 0x0);
};

GT_STRUCT(Object_08A9BFAC, 0x3c) {
    GT_STRUCT_BEGIN(Object_08A9BFAC, 0x3c)
    GT_MEMBER(Ptr<Object_08808D54>, f38, 0x38);
};

GT_STRUCT(Object_08A9C0A8, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9C0A8, 0x4)
    GT_MEMBER(Ptr<Object_08A9C0A8_held>, f0, 0x0);
};

GT_STRUCT(Object_08A9C0A8_1, 0x44) {
    GT_STRUCT_BEGIN(Object_08A9C0A8_1, 0x44)
    GT_MEMBER(Object_089613A8, list_head, 0x2c);
};

GT_STRUCT(Object_08A9C0A8_held, 0x10) {
    GT_STRUCT_BEGIN(Object_08A9C0A8_held, 0x10)
    GT_MEMBER(u32, class_handle, 0xc);
};

GT_STRUCT(Object_08A9C0A8_node, 0x18) {
    GT_STRUCT_BEGIN(Object_08A9C0A8_node, 0x18)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A9C1C0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9C1C0_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A9C1C0_list_owner, 0x24) {
    GT_STRUCT_BEGIN(Object_08A9C1C0_list_owner, 0x24)
    GT_MEMBER(u32, list_begin, 0x1c);
    GT_MEMBER(u32, list_end, 0x20);
};

GT_STRUCT(Object_08A9C340, 0x80) {
    GT_STRUCT_BEGIN(Object_08A9C340, 0x80)
    GT_MEMBER(u32, attached_object, 0x34);
    GT_MEMBER(u32, requirement, 0x38);
    GT_MEMBER(u8, is_ready, 0x7c);
};

GT_STRUCT(Object_08A9C340_list, 0x14) {
    GT_STRUCT_BEGIN(Object_08A9C340_list, 0x14)
    GT_MEMBER(u32, callback, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08A9C340_list>, f10, 0x10);
};

GT_STRUCT(Object_08A9C4C4, 0x7c) {
    GT_STRUCT_BEGIN(Object_08A9C4C4, 0x7c)
    GT_MEMBER(Ptr<Object_08A9C4C4_p>, second_list, 0x78);
};

GT_STRUCT(Object_08A9C4C4_p, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A9C4C4_p, 0x1c)
    GT_MEMBER(u32, begin, 0x14);
    GT_MEMBER(u32, end, 0x18);
};

GT_STRUCT(Object_08A9C52C, 0x78) {
    GT_STRUCT_BEGIN(Object_08A9C52C, 0x78)
    GT_MEMBER(Ptr<Object_08A9C52C_p>, first_list, 0x74);
};

GT_STRUCT(Object_08A9C52C_p, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A9C52C_p, 0x1c)
    GT_MEMBER(u32, begin, 0x14);
    GT_MEMBER(u32, end, 0x18);
};

GT_STRUCT(Object_08A9C594, 0x7c) {
    GT_STRUCT_BEGIN(Object_08A9C594, 0x7c)
    GT_MEMBER(Ptr<Object_08A9C594_field>, f78, 0x78);
};

GT_STRUCT(Object_08A9C594_field, 0x28) {
    GT_STRUCT_BEGIN(Object_08A9C594_field, 0x28)
    GT_MEMBER(Object_08B8A03C, strings, 0x14);
};

GT_STRUCT(Object_08A9C650, 0x78) {
    GT_STRUCT_BEGIN(Object_08A9C650, 0x78)
    GT_MEMBER(Ptr<Object_08A9C650_list>, list, 0x74);
};

GT_STRUCT(Object_08A9C650_list, 0x28) {
    GT_STRUCT_BEGIN(Object_08A9C650_list, 0x28)
    GT_MEMBER(Object_08B8A03C, f14, 0x14);
};

GT_STRUCT(Object_08A9C7B8_handle2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9C7B8_handle2, 0x4)
    GT_MEMBER(Ptr<Object_08A9C7B8_handle2_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A9C7B8_handle2_0, 0x120) {
    GT_STRUCT_BEGIN(Object_08A9C7B8_handle2_0, 0x120)
    GT_MEMBER(u32, f11C, 0x11c);
};

GT_STRUCT(Object_08A9C998_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9C998_1, 0x4)
    GT_MEMBER(Ptr<hCode>, f0, 0x0);
};

GT_STRUCT(Object_08A9C998_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9C998_object, 0x4)
    GT_MEMBER(Ptr<Object_08A9C998_vtable>, f0, 0x0);
};

GT_STRUCT(Object_08A9C998_vtable, 0x120) {
    GT_STRUCT_BEGIN(Object_08A9C998_vtable, 0x120)
    GT_MEMBER(u32, method, 0x11c);
};

GT_STRUCT(Object_08A9CB38, 0x30) {
    GT_STRUCT_BEGIN(Object_08A9CB38, 0x30)
    GT_MEMBER(Object_0896BF44, entries, 0xc);
};

GT_STRUCT(Object_08A9CB38_shorter, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9CB38_shorter, 0x4)
    GT_MEMBER(Ptr<Object_08A9CB38_shorter>, next, 0x0);
};

GT_STRUCT(Object_08A9CC80, 0x58) {
    GT_STRUCT_BEGIN(Object_08A9CC80, 0x58)
    GT_MEMBER(u32, holder_b, 0x48);
};

GT_STRUCT(Object_08A9CEFC, 0x164) {
    GT_STRUCT_BEGIN(Object_08A9CEFC, 0x164)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08C301B0, string_tree, 0xc);
    GT_MEMBER(Object_08C2F9A4, list_head, 0x24);
    GT_MEMBER(u32, core_holder, 0x34);
    GT_MEMBER(Object_08ACD7F4_1, mutex, 0x4c);
};

GT_STRUCT(Object_08A9CEFC_end, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9CEFC_end, 0x4)
    GT_MEMBER(Ptr<Object_08A9CEFC_end>, f0, 0x0);
};

GT_STRUCT(Object_08A9D0D4_shorter, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9D0D4_shorter, 0x4)
    GT_MEMBER(u32, length, 0x0);
};

GT_STRUCT(Object_08A9D2D8_entries, 0x24) {
    GT_STRUCT_BEGIN(Object_08A9D2D8_entries, 0x24)
    GT_MEMBER(u32, begin, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08A9D2D8_pick, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9D2D8_pick, 0x4)
    GT_MEMBER(u32, length, 0x0);
};

GT_STRUCT(Object_08A9D2D8_resolved, 0x34) {
    GT_STRUCT_BEGIN(Object_08A9D2D8_resolved, 0x34)
    GT_MEMBER(Ptr<Object_08A9D2D8_entries>, entries, 0x30);
};

GT_STRUCT(Object_08A9D2D8_slash, 0x0) {
    GT_STRUCT_BEGIN(Object_08A9D2D8_slash, 0x0)
};

GT_STRUCT(Object_08A9D2D8_slot_release_temp, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9D2D8_slot_release_temp, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A9D93C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9D93C_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A9DD14_object, 0x7d) {
    GT_STRUCT_BEGIN(Object_08A9DD14_object, 0x7d)
    GT_MEMBER(u8, is_initialized, 0x7c);
};

GT_STRUCT(Object_08A9DD70_probe, 0x7d) {
    GT_STRUCT_BEGIN(Object_08A9DD70_probe, 0x7d)
    GT_MEMBER(u8, is_initialized, 0x7c);
};

GT_STRUCT(Object_08A9E0F4, 0x28) {
    GT_STRUCT_BEGIN(Object_08A9E0F4, 0x28)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<u32>, text_buffer, 0x20);
    GT_MEMBER(Ptr<Object_08A9E17C_cursor>, cursor, 0x24);
};

GT_STRUCT(Object_08A9E17C_cursor, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9E17C_cursor, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A9E190_cursor, 0xc) {
    GT_STRUCT_BEGIN(Object_08A9E190_cursor, 0xc)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
    GT_MEMBER(Object_08A9E17C_cursor, next_cursor, 0x8);
};

GT_STRUCT(Object_08A9E1B0_entry, 0xc) {
    GT_STRUCT_BEGIN(Object_08A9E1B0_entry, 0xc)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
    GT_MEMBER(Object_08A9E17C_cursor, next_cursor, 0x8);
};

GT_STRUCT(Object_08A9E1E4_cursor, 0xc) {
    GT_STRUCT_BEGIN(Object_08A9E1E4_cursor, 0xc)
    GT_MEMBER(u32, low, 0x0);
    GT_MEMBER(u32, high, 0x4);
    GT_MEMBER(Object_08A9E17C_cursor, f8, 0x8);
};

GT_STRUCT(Object_08A9E20C, 0x28) {
    GT_STRUCT_BEGIN(Object_08A9E20C, 0x28)
    GT_MEMBER(Ptr<Object_08A9E20C_table>, table, 0x0);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08A9E20C_table, 0x24) {
    GT_STRUCT_BEGIN(Object_08A9E20C_table, 0x24)
    GT_MEMBER(u32, target, 0x20);
};

GT_STRUCT(Object_08A9E224, 0x28) {
    GT_STRUCT_BEGIN(Object_08A9E224, 0x28)
    GT_MEMBER(Ptr<Object_08A9E224_table>, f0, 0x0);
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08A9E224_table, 0x24) {
    GT_STRUCT_BEGIN(Object_08A9E224_table, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08A9E268_1, 0x28) {
    GT_STRUCT_BEGIN(Object_08A9E268_1, 0x28)
    GT_MEMBER(Ptr<Object_08A9E268_cursor>, cursor, 0x24);
};

GT_STRUCT(Object_08A9E268_cursor, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9E268_cursor, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A9E2A4, 0x24) {
    GT_STRUCT_BEGIN(Object_08A9E2A4, 0x24)
    GT_MEMBER(u32, owner, 0x20);
};

GT_STRUCT(Object_08A9E300, 0x24) {
    GT_STRUCT_BEGIN(Object_08A9E300, 0x24)
    GT_MEMBER(u32, text_buffer, 0x20);
};

GT_STRUCT(Object_08A9E358, 0x24) {
    GT_STRUCT_BEGIN(Object_08A9E358, 0x24)
    GT_MEMBER(Ptr<Object_08A9E358_string>, string_object, 0x20);
};

GT_STRUCT(Object_08A9E358_size, 0x0) {
    GT_STRUCT_BEGIN(Object_08A9E358_size, 0x0)
};

GT_STRUCT(Object_08A9E358_string, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9E358_string, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_08A9E3FC, 0x24) {
    GT_STRUCT_BEGIN(Object_08A9E3FC, 0x24)
    GT_MEMBER(u32, text_buffer, 0x20);
};

GT_STRUCT(Object_08A9E428, 0x24) {
    GT_STRUCT_BEGIN(Object_08A9E428, 0x24)
    GT_MEMBER(u32, owner, 0x20);
};

GT_STRUCT(Object_08A9E484, 0x24) {
    GT_STRUCT_BEGIN(Object_08A9E484, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08A9E4E0, 0x24) {
    GT_STRUCT_BEGIN(Object_08A9E4E0, 0x24)
    GT_MEMBER(u32, owner, 0x20);
};

GT_STRUCT(Object_08A9E53C, 0x24) {
    GT_STRUCT_BEGIN(Object_08A9E53C, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08A9E598, 0x24) {
    GT_STRUCT_BEGIN(Object_08A9E598, 0x24)
    GT_MEMBER(u32, owner, 0x20);
};

GT_STRUCT(Object_08A9E5F4, 0x24) {
    GT_STRUCT_BEGIN(Object_08A9E5F4, 0x24)
    GT_MEMBER(u32, owner, 0x20);
};

GT_STRUCT(Object_08A9E650, 0x24) {
    GT_STRUCT_BEGIN(Object_08A9E650, 0x24)
    GT_MEMBER(u32, member, 0x20);
};

GT_STRUCT(Object_08A9E6A8, 0x24) {
    GT_STRUCT_BEGIN(Object_08A9E6A8, 0x24)
    GT_MEMBER(u32, member, 0x20);
};

GT_STRUCT(Object_08A9E700, 0x24) {
    GT_STRUCT_BEGIN(Object_08A9E700, 0x24)
    GT_MEMBER(u32, member, 0x20);
};

GT_STRUCT(Object_08A9E768, 0x24) {
    GT_STRUCT_BEGIN(Object_08A9E768, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08A9E7CC, 0x24) {
    GT_STRUCT_BEGIN(Object_08A9E7CC, 0x24)
    GT_MEMBER(u32, member, 0x20);
};

GT_STRUCT(Object_08A9E820, 0x20) {
    GT_STRUCT_BEGIN(Object_08A9E820, 0x20)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A9E834, 0x20) {
    GT_STRUCT_BEGIN(Object_08A9E834, 0x20)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A9E880, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9E880, 0x4)
    GT_MEMBER(Ptr<u8>, cursor, 0x0);
};

GT_STRUCT(Object_08A9E8D8, 0xc) {
    GT_STRUCT_BEGIN(Object_08A9E8D8, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A9FE54_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08A9FE54_entry, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(hArray, 0x24) {
    GT_STRUCT_BEGIN(hArray, 0x24)
    GT_MEMBER(Ptr<Object_08A9997C_inner>, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Object_089E8408_current, elements, 0x14);
    GT_MEMBER(u8, f20, 0x20);
};

GT_STRUCT(hBool, 0x18) {
    GT_STRUCT_BEGIN(hBool, 0x18)
    GT_MEMBER(Ptr<Object_08A9737C_0>, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u8, f14, 0x14);
};

GT_STRUCT(hByte, 0x18) {
    GT_STRUCT_BEGIN(hByte, 0x18)
    GT_MEMBER(Ptr<Object_08A95A6C_0>, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u8, f14, 0x14);
};

GT_STRUCT(hByteData, 0x24) {
    GT_STRUCT_BEGIN(hByteData, 0x24)
    GT_MEMBER(Ptr<Object_08A93794_answer>, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Ptr<Object_0880D054_2>, buffer, 0x14);
    GT_MEMBER(u32, capacity, 0x18);
    GT_MEMBER(u32, size, 0x1c);
    GT_MEMBER(u32, align, 0x20);
};

GT_STRUCT(hByteStream, 0x28) {
    GT_STRUCT_BEGIN(hByteStream, 0x28)
    GT_MEMBER(Ptr<Object_08A93698_0>, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, mode, 0x18);
    GT_MEMBER(u32, holder, 0x1c);
    GT_MEMBER(u32, buffer, 0x20);
    GT_MEMBER(u32, cursor, 0x24);
};

GT_STRUCT(hCode, 0x34) {
    GT_STRUCT_BEGIN(hCode, 0x34)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, weak_reference, 0x14);
    GT_MEMBER(Object_08C2C1FC, f18, 0x18);
    GT_MEMBER(Object_08C2C1FC, f24, 0x24);
    GT_MEMBER(u32, holder, 0x30);
};

}  // namespace gt::game
