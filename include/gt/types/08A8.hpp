// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08A80468_1, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A80468_1, 0x1c)
    GT_MEMBER(u32, item, 0x18);
};

GT_STRUCT(Object_08A806D0_answer, 0x3c) {
    GT_STRUCT_BEGIN(Object_08A806D0_answer, 0x3c)
    GT_MEMBER(u32, alternate_method, 0x34);
    GT_MEMBER(u32, method, 0x38);
};

GT_STRUCT(Object_08A806D0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A806D0_object, 0x4)
    GT_MEMBER(Ptr<Object_08A806D0_answer>, target, 0x0);
};

GT_STRUCT(Object_08A80AA0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A80AA0_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A80BEC_object, 0x18) {
    GT_STRUCT_BEGIN(Object_08A80BEC_object, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A80F84, 0x38) {
    GT_STRUCT_BEGIN(Object_08A80F84, 0x38)
    GT_MEMBER(Ptr<Object_08A80F84_0>, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Object_08C28648, root, 0x14);
};

GT_STRUCT(Object_08A80F84_0, 0xa4) {
    GT_STRUCT_BEGIN(Object_08A80F84_0, 0xa4)
    GT_MEMBER(u32, fA0, 0xa0);
};

GT_STRUCT(Object_08A80FAC_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08A80FAC_1, 0x24)
    GT_MEMBER(Ptr<Object_08A80FAC_shared>, shared, 0x20);
};

GT_STRUCT(Object_08A80FAC_shared, 0x18) {
    GT_STRUCT_BEGIN(Object_08A80FAC_shared, 0x18)
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A81048_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A81048_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A81174_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A81174_1, 0x4)
    GT_MEMBER(u32, record, 0x0);
};

GT_STRUCT(Object_08A81548_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A81548_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A815B8_object, 0x2c) {
    GT_STRUCT_BEGIN(Object_08A815B8_object, 0x2c)
    GT_MEMBER(u32, size, 0x28);
};

GT_STRUCT(Object_08A8163C_object, 0x2c) {
    GT_STRUCT_BEGIN(Object_08A8163C_object, 0x2c)
    GT_MEMBER(u32, size, 0x28);
};

GT_STRUCT(Object_08A816C4, 0x24) {
    GT_STRUCT_BEGIN(Object_08A816C4, 0x24)
    GT_MEMBER(Ptr<Object_08A816C4_node>, node, 0x20);
};

GT_STRUCT(Object_08A816C4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A816C4_1, 0x4)
    GT_MEMBER(Ptr<Object_08A816C4_receiver>, receiver, 0x0);
};

GT_STRUCT(Object_08A816C4_node, 0x18) {
    GT_STRUCT_BEGIN(Object_08A816C4_node, 0x18)
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A816C4_receiver, 0x4) {
    GT_STRUCT_BEGIN(Object_08A816C4_receiver, 0x4)
    GT_MEMBER(Ptr<Object_08A816C4_table>, table, 0x0);
};

GT_STRUCT(Object_08A816C4_table, 0xd0) {
    GT_STRUCT_BEGIN(Object_08A816C4_table, 0xd0)
    GT_MEMBER(u32, fCC, 0xcc);
};

GT_STRUCT(Object_08A818A0_next, 0x4) {
    GT_STRUCT_BEGIN(Object_08A818A0_next, 0x4)
    GT_MEMBER(Ptr<Object_08A818A0_next_table>, f0, 0x0);
};

GT_STRUCT(Object_08A818A0_next_table, 0x6c) {
    GT_STRUCT_BEGIN(Object_08A818A0_next_table, 0x6c)
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, write, 0x68);
};

GT_STRUCT(Object_08A819B4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A819B4_1, 0x4)
    GT_MEMBER(u32, iterable, 0x0);
};

GT_STRUCT(Object_08A819B4_holder, 0x18) {
    GT_STRUCT_BEGIN(Object_08A819B4_holder, 0x18)
    GT_MEMBER(Ptr<Object_08A819B4_inner>, inner, 0x14);
};

GT_STRUCT(Object_08A819B4_inner, 0x14) {
    GT_STRUCT_BEGIN(Object_08A819B4_inner, 0x14)
    GT_MEMBER(Ptr<Object_08A819B4_inner_0>, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A819B4_inner_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A819B4_inner_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A819B4_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A819B4_object, 0x4)
    GT_MEMBER(Ptr<Object_08A819B4_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A819B4_object_0, 0x88) {
    GT_STRUCT_BEGIN(Object_08A819B4_object_0, 0x88)
    GT_MEMBER(u32, f84, 0x84);
};

GT_STRUCT(Object_08A81B74_entry, 0x24) {
    GT_STRUCT_BEGIN(Object_08A81B74_entry, 0x24)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A81C60_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A81C60_1, 0x4)
    GT_MEMBER(Ptr<Object_08A81C60_collection>, collection, 0x0);
};

GT_STRUCT(Object_08A81C60_collection, 0x18) {
    GT_STRUCT_BEGIN(Object_08A81C60_collection, 0x18)
    GT_MEMBER(Ptr<Object_08A81C60_iterator>, iterator, 0x14);
};

GT_STRUCT(Object_08A81C60_iterator, 0x14) {
    GT_STRUCT_BEGIN(Object_08A81C60_iterator, 0x14)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A8207C_entry, 0x18) {
    GT_STRUCT_BEGIN(Object_08A8207C_entry, 0x18)
    GT_MEMBER(u32, key, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A8207C_target, 0x30) {
    GT_STRUCT_BEGIN(Object_08A8207C_target, 0x30)
    GT_MEMBER(u32, f2C, 0x2c);
};

GT_STRUCT(Object_08A82594_tail, 0x18) {
    GT_STRUCT_BEGIN(Object_08A82594_tail, 0x18)
    GT_MEMBER(Ptr<Object_08A82594_node>, node, 0xc);
    GT_MEMBER(u32, size, 0x14);
};

GT_STRUCT(Object_08A82594_1, 0x2c) {
    GT_STRUCT_BEGIN(Object_08A82594_1, 0x2c)
    GT_MEMBER(Ptr<Object_08A82594_1_0>, method_table, 0x0);
    GT_MEMBER(Object_08A82594_tail, f14, 0x14);
};

GT_STRUCT(Object_08A82594_1_0, 0x28) {
    GT_STRUCT_BEGIN(Object_08A82594_1_0, 0x28)
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_08A82594_holder_release, 0x4) {
    GT_STRUCT_BEGIN(Object_08A82594_holder_release, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A82594_key, 0x4) {
    GT_STRUCT_BEGIN(Object_08A82594_key, 0x4)
    GT_MEMBER(Ptr<Object_08A82594_key_0>, f0, 0x0);
};

GT_STRUCT(Object_08A82594_key_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A82594_key_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A82594_node, 0x18) {
    GT_STRUCT_BEGIN(Object_08A82594_node, 0x18)
    GT_MEMBER(Ptr<Object_08A82594_key>, key, 0x10);
    GT_MEMBER(Ptr<Object_08A82594_value>, f14, 0x14);
};

GT_STRUCT(Object_08A82594_value, 0x4) {
    GT_STRUCT_BEGIN(Object_08A82594_value, 0x4)
    GT_MEMBER(Ptr<Object_08A82594_value_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A82594_value_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A82594_value_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A82864_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A82864_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A82864_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A82864_object, 0x4)
    GT_MEMBER(Ptr<Object_08C295D0_member_class>, member_class, 0x0);
};

GT_STRUCT(Object_08A82AA0_0, 0xdc) {
    GT_STRUCT_BEGIN(Object_08A82AA0_0, 0xdc)
    GT_MEMBER(u32, fD8, 0xd8);
};

GT_STRUCT(Object_08A82C24, 0x20) {
    GT_STRUCT_BEGIN(Object_08A82C24, 0x20)
    GT_MEMBER(u32, low_word, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A82C38, 0x20) {
    GT_STRUCT_BEGIN(Object_08A82C38, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A82FB0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A82FB0_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A83248_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08A83248_1, 0x20)
    GT_MEMBER(u32, low_word, 0x18);
    GT_MEMBER(u32, high_word, 0x1c);
};

GT_STRUCT(Object_08A833DC, 0x20) {
    GT_STRUCT_BEGIN(Object_08A833DC, 0x20)
    GT_MEMBER(u32, low_word, 0x18);
    GT_MEMBER(u32, high_word, 0x1c);
};

GT_STRUCT(Object_08A833DC_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A833DC_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A83474, 0x20) {
    GT_STRUCT_BEGIN(Object_08A83474, 0x20)
    GT_MEMBER(u32, low_word, 0x18);
    GT_MEMBER(u32, high_word, 0x1c);
};

GT_STRUCT(Object_08A83474_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A83474_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A8350C, 0x20) {
    GT_STRUCT_BEGIN(Object_08A8350C, 0x20)
    GT_MEMBER(u32, low_factor, 0x18);
    GT_MEMBER(u32, high_factor, 0x1c);
};

GT_STRUCT(Object_08A8350C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8350C_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A835B0, 0x20) {
    GT_STRUCT_BEGIN(Object_08A835B0, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A835B0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A835B0_3, 0x4)
    GT_MEMBER(Ptr<Object_08A835B0_3_0>, f0, 0x0);
};

GT_STRUCT(Object_08A835B0_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08A835B0_3_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A83684, 0x20) {
    GT_STRUCT_BEGIN(Object_08A83684, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A83684_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A83684_3, 0x4)
    GT_MEMBER(Ptr<Object_08A83684_3_0>, f0, 0x0);
};

GT_STRUCT(Object_08A83684_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08A83684_3_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A83758, 0x20) {
    GT_STRUCT_BEGIN(Object_08A83758, 0x20)
    GT_MEMBER(u32, low_word, 0x18);
    GT_MEMBER(u32, high_word, 0x1c);
};

GT_STRUCT(Object_08A83758_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A83758_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A83824, 0x20) {
    GT_STRUCT_BEGIN(Object_08A83824, 0x20)
    GT_MEMBER(u32, low_word, 0x18);
    GT_MEMBER(u32, high_word, 0x1c);
};

GT_STRUCT(Object_08A83824_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A83824_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A838C0, 0x20) {
    GT_STRUCT_BEGIN(Object_08A838C0, 0x20)
    GT_MEMBER(u32, low_word, 0x18);
    GT_MEMBER(u32, high_word, 0x1c);
};

GT_STRUCT(Object_08A838C0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A838C0_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A83960, 0x20) {
    GT_STRUCT_BEGIN(Object_08A83960, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A83960_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A83960_3, 0x4)
    GT_MEMBER(Ptr<Object_08A83960_3_0>, f0, 0x0);
};

GT_STRUCT(Object_08A83960_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08A83960_3_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A83A10, 0x20) {
    GT_STRUCT_BEGIN(Object_08A83A10, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A83A10_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A83A10_3, 0x4)
    GT_MEMBER(Ptr<Object_08A83A10_3_0>, f0, 0x0);
};

GT_STRUCT(Object_08A83A10_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08A83A10_3_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A83AC0, 0x20) {
    GT_STRUCT_BEGIN(Object_08A83AC0, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A83AC0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A83AC0_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A83B70, 0x20) {
    GT_STRUCT_BEGIN(Object_08A83B70, 0x20)
    GT_MEMBER(u32, low_word, 0x18);
    GT_MEMBER(u32, high_word, 0x1c);
};

GT_STRUCT(Object_08A83B70_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A83B70_3, 0x4)
    GT_MEMBER(Ptr<Object_08A83B70_object>, f0, 0x0);
};

GT_STRUCT(Object_08A83B70_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A83B70_object, 0x4)
    GT_MEMBER(Ptr<Object_08A83B70_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08A83B70_vtable, 0x44) {
    GT_STRUCT_BEGIN(Object_08A83B70_vtable, 0x44)
    GT_MEMBER(u32, method, 0x40);
};

GT_STRUCT(Object_08A83C20, 0x20) {
    GT_STRUCT_BEGIN(Object_08A83C20, 0x20)
    GT_MEMBER(u32, low_word, 0x18);
    GT_MEMBER(u32, high_word, 0x1c);
};

GT_STRUCT(Object_08A83C70, 0x20) {
    GT_STRUCT_BEGIN(Object_08A83C70, 0x20)
    GT_MEMBER(u32, low_word, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A83CC8, 0x20) {
    GT_STRUCT_BEGIN(Object_08A83CC8, 0x20)
    GT_MEMBER(u32, low_word, 0x18);
    GT_MEMBER(u32, high_word, 0x1c);
};

GT_STRUCT(Object_08A83D10, 0x20) {
    GT_STRUCT_BEGIN(Object_08A83D10, 0x20)
    GT_MEMBER(u32, low_word, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A83D70, 0x20) {
    GT_STRUCT_BEGIN(Object_08A83D70, 0x20)
    GT_MEMBER(u32, low_word, 0x18);
    GT_MEMBER(u32, high_word, 0x1c);
};

GT_STRUCT(Object_08A83DD4, 0x20) {
    GT_STRUCT_BEGIN(Object_08A83DD4, 0x20)
    GT_MEMBER(u32, low_word, 0x18);
    GT_MEMBER(u32, high_word, 0x1c);
};

GT_STRUCT(Object_08A83E34, 0x20) {
    GT_STRUCT_BEGIN(Object_08A83E34, 0x20)
    GT_MEMBER(u32, low_word, 0x18);
    GT_MEMBER(u32, high_word, 0x1c);
};

GT_STRUCT(Object_08A83E98, 0x20) {
    GT_STRUCT_BEGIN(Object_08A83E98, 0x20)
    GT_MEMBER(u32, low_mask, 0x18);
    GT_MEMBER(u32, high_mask, 0x1c);
};

GT_STRUCT(Object_08A83E98_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A83E98_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A83F28, 0x20) {
    GT_STRUCT_BEGIN(Object_08A83F28, 0x20)
    GT_MEMBER(u32, low_mask, 0x18);
    GT_MEMBER(u32, high_mask, 0x1c);
};

GT_STRUCT(Object_08A83F28_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A83F28_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A83FB8, 0x20) {
    GT_STRUCT_BEGIN(Object_08A83FB8, 0x20)
    GT_MEMBER(u32, low_word, 0x18);
    GT_MEMBER(u32, high_word, 0x1c);
};

GT_STRUCT(Object_08A83FB8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A83FB8_3, 0x4)
    GT_MEMBER(Ptr<Object_08A83FB8_object>, f0, 0x0);
};

GT_STRUCT(Object_08A83FB8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A83FB8_object, 0x4)
    GT_MEMBER(Ptr<Object_08A83FB8_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A83FB8_object_0, 0x54) {
    GT_STRUCT_BEGIN(Object_08A83FB8_object_0, 0x54)
    GT_MEMBER(u32, f50, 0x50);
};

GT_STRUCT(Object_08A84048, 0x20) {
    GT_STRUCT_BEGIN(Object_08A84048, 0x20)
    GT_MEMBER(u32, low_word, 0x18);
    GT_MEMBER(u32, high_word, 0x1c);
};

GT_STRUCT(Object_08A84048_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A84048_3, 0x4)
    GT_MEMBER(Ptr<Object_08A84048_target>, target_object, 0x0);
};

GT_STRUCT(Object_08A84048_target, 0x4) {
    GT_STRUCT_BEGIN(Object_08A84048_target, 0x4)
    GT_MEMBER(Ptr<Object_08A84048_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08A84048_vtable, 0x50) {
    GT_STRUCT_BEGIN(Object_08A84048_vtable, 0x50)
    GT_MEMBER(u32, count_method, 0x4c);
};

GT_STRUCT(Object_08A840F4, 0x20) {
    GT_STRUCT_BEGIN(Object_08A840F4, 0x20)
    GT_MEMBER(u32, low_word, 0x18);
    GT_MEMBER(u32, high_word, 0x1c);
};

GT_STRUCT(Object_08A840F4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A840F4_3, 0x4)
    GT_MEMBER(Ptr<Object_08A840F4_holder>, holder_object, 0x0);
};

GT_STRUCT(Object_08A840F4_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_08A840F4_holder, 0x4)
    GT_MEMBER(Ptr<Object_08A840F4_holder_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A840F4_holder_0, 0x50) {
    GT_STRUCT_BEGIN(Object_08A840F4_holder_0, 0x50)
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_08A841A4, 0x20) {
    GT_STRUCT_BEGIN(Object_08A841A4, 0x20)
    GT_MEMBER(u32, low_word, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A843A0_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08A843A0_1, 0x20)
    GT_MEMBER(u32, low_word, 0x18);
    GT_MEMBER(u32, high_word, 0x1c);
};

GT_STRUCT(Object_08A84440_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A84440_1, 0x4)
    GT_MEMBER(Ptr<Object_08A84440_1_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A84440_1_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A84440_1_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A84770_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A84770_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A847DC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A847DC_object, 0x4)
    GT_MEMBER(Ptr<Object_08A847DC_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A847DC_object_0, 0xcc) {
    GT_STRUCT_BEGIN(Object_08A847DC_object_0, 0xcc)
    GT_MEMBER(u32, fC8, 0xc8);
};

GT_STRUCT(Object_08A84910_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08A84910_1, 0xc)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A849B0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A849B0_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A84B28, 0x3c) {
    GT_STRUCT_BEGIN(Object_08A84B28, 0x3c)
    GT_MEMBER(Ptr<Object_08A84B28_0>, method_table, 0x0);
    GT_MEMBER(u32, f38, 0x38);
};

GT_STRUCT(Object_08A84B28_0, 0x10c) {
    GT_STRUCT_BEGIN(Object_08A84B28_0, 0x10c)
    GT_MEMBER(u32, f108, 0x108);
};

GT_STRUCT(Object_08A84CD0_0, 0xc4) {
    GT_STRUCT_BEGIN(Object_08A84CD0_0, 0xc4)
    GT_MEMBER(u32, fC0, 0xc0);
};

GT_STRUCT(Object_08A84CD0_1, 0x14) {
    GT_STRUCT_BEGIN(Object_08A84CD0_1, 0x14)
    GT_MEMBER(Ptr<Object_08A84CD0_1_0>, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A84CD0_1_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A84CD0_1_0, 0x10)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A84F30_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A84F30_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A84F9C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A84F9C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A850C8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A850C8_1, 0x4)
    GT_MEMBER(Ptr<Object_08A61584>, f0, 0x0);
};

GT_STRUCT(Object_08A85320_again, 0x4) {
    GT_STRUCT_BEGIN(Object_08A85320_again, 0x4)
    GT_MEMBER(Ptr<Object_08A85320_again_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A85320_again_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A85320_again_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A85320_object, 0x18) {
    GT_STRUCT_BEGIN(Object_08A85320_object, 0x18)
    GT_MEMBER(Ptr<Object_08A85320_again>, member_object, 0x14);
};

GT_STRUCT(Object_08A8548C_0, 0xdc) {
    GT_STRUCT_BEGIN(Object_08A8548C_0, 0xdc)
    GT_MEMBER(u32, fD8, 0xd8);
};

GT_STRUCT(Object_08A854CC, 0x18) {
    GT_STRUCT_BEGIN(Object_08A854CC, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A855D8, 0x18) {
    GT_STRUCT_BEGIN(Object_08A855D8, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A85890_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A85890_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A85A50_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A85A50_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A85B7C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A85B7C_2, 0x4)
    GT_MEMBER(Ptr<Object_08A85B7C_object>, f0, 0x0);
};

GT_STRUCT(Object_08A85B7C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A85B7C_object, 0x4)
    GT_MEMBER(Ptr<Object_08A85B7C_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A85B7C_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08A85B7C_object_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08A85BF0_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08A85BF0_1, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A85D78, 0x18) {
    GT_STRUCT_BEGIN(Object_08A85D78, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A85D78_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A85D78_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A86078, 0x18) {
    GT_STRUCT_BEGIN(Object_08A86078, 0x18)
    GT_MEMBER(s32, integer_value, 0x14);
};

GT_STRUCT(Object_08A86078_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A86078_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A86110, 0x18) {
    GT_STRUCT_BEGIN(Object_08A86110, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A86110_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A86110_3, 0x4)
    GT_MEMBER(Ptr<Object_08A86110_object>, f0, 0x0);
};

GT_STRUCT(Object_08A86110_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A86110_object, 0x4)
    GT_MEMBER(Ptr<Object_08A86110_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A86110_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08A86110_object_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08A8631C, 0x18) {
    GT_STRUCT_BEGIN(Object_08A8631C, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A8631C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8631C_3, 0x4)
    GT_MEMBER(Ptr<Object_08A8631C_object>, limit_object, 0x0);
};

GT_STRUCT(Object_08A8631C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8631C_object, 0x4)
    GT_MEMBER(Ptr<Object_08A8631C_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A8631C_object_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08A8631C_object_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08A86420, 0x18) {
    GT_STRUCT_BEGIN(Object_08A86420, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A86468, 0x18) {
    GT_STRUCT_BEGIN(Object_08A86468, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A864B0, 0x18) {
    GT_STRUCT_BEGIN(Object_08A864B0, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A864F8, 0x18) {
    GT_STRUCT_BEGIN(Object_08A864F8, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A8654C, 0x18) {
    GT_STRUCT_BEGIN(Object_08A8654C, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A865A0, 0x18) {
    GT_STRUCT_BEGIN(Object_08A865A0, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A865F4, 0x18) {
    GT_STRUCT_BEGIN(Object_08A865F4, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A86748_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A86748_3, 0x4)
    GT_MEMBER(Ptr<Object_08A86748_box>, box_object, 0x0);
};

GT_STRUCT(Object_08A86748_box, 0x4) {
    GT_STRUCT_BEGIN(Object_08A86748_box, 0x4)
    GT_MEMBER(Ptr<Object_08A86748_box_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A86748_box_0, 0x50) {
    GT_STRUCT_BEGIN(Object_08A86748_box_0, 0x50)
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_08A86848_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A86848_3, 0x4)
    GT_MEMBER(Ptr<Object_08A86848_box>, box_object, 0x0);
};

GT_STRUCT(Object_08A86848_box, 0x4) {
    GT_STRUCT_BEGIN(Object_08A86848_box, 0x4)
    GT_MEMBER(Ptr<Object_08A86848_box_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A86848_box_0, 0x50) {
    GT_STRUCT_BEGIN(Object_08A86848_box_0, 0x50)
    GT_MEMBER(u32, f4C, 0x4c);
};

GT_STRUCT(Object_08A868C8, 0x18) {
    GT_STRUCT_BEGIN(Object_08A868C8, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A86ABC_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08A86ABC_1, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A86B58_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A86B58_1, 0x4)
    GT_MEMBER(Ptr<Object_08A86B58_1_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A86B58_1_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A86B58_1_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A86E20, 0x18) {
    GT_STRUCT_BEGIN(Object_08A86E20, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A86E20_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A86E20_1, 0x4)
    GT_MEMBER(Ptr<Object_08A86E20_other>, f0, 0x0);
};

GT_STRUCT(Object_08A86E20_other, 0x18) {
    GT_STRUCT_BEGIN(Object_08A86E20_other, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A86E70_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08A86E70_1, 0x18)
    GT_MEMBER(u32, member, 0x14);
};

GT_STRUCT(Object_08A86F58, 0x18) {
    GT_STRUCT_BEGIN(Object_08A86F58, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A86F58_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A86F58_1, 0x4)
    GT_MEMBER(Ptr<Object_08A86F58_object>, f0, 0x0);
};

GT_STRUCT(Object_08A86F58_object, 0x18) {
    GT_STRUCT_BEGIN(Object_08A86F58_object, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A870C8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A870C8_object, 0x4)
    GT_MEMBER(Ptr<Object_08A873C0_answer>, f0, 0x0);
};

GT_STRUCT(Object_08A87274_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A87274_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A873C0_answer, 0x3c) {
    GT_STRUCT_BEGIN(Object_08A873C0_answer, 0x3c)
    GT_MEMBER(u32, target_function, 0x34);
    GT_MEMBER(u32, slot_function, 0x38);
};

GT_STRUCT(Object_08A876C8_0, 0xdc) {
    GT_STRUCT_BEGIN(Object_08A876C8_0, 0xdc)
    GT_MEMBER(u32, fD8, 0xd8);
};

GT_STRUCT(Object_08A87708, 0x18) {
    GT_STRUCT_BEGIN(Object_08A87708, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A877D0, 0x18) {
    GT_STRUCT_BEGIN(Object_08A877D0, 0x18)
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_08A877D0_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08A877D0_1, 0x18)
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_08A87814, 0x18) {
    GT_STRUCT_BEGIN(Object_08A87814, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A87824, 0x18) {
    GT_STRUCT_BEGIN(Object_08A87824, 0x18)
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_08A879A8_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08A879A8_1, 0x18)
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_08A87B50_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08A87B50_1, 0x18)
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_08A87BD4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A87BD4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A87D58_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A87D58_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A87DC4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A87DC4_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A87F4C_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A87F4C_2, 0x4)
    GT_MEMBER(Ptr<Object_08A87F4C_object>, f0, 0x0);
};

GT_STRUCT(Object_08A87F4C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A87F4C_object, 0x4)
    GT_MEMBER(Ptr<Object_08A87F4C_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A87F4C_object_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08A87F4C_object_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08A87FC0_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08A87FC0_1, 0x18)
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_08A88060, 0x18) {
    GT_STRUCT_BEGIN(Object_08A88060, 0x18)
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_08A88060_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A88060_3, 0x4)
    GT_MEMBER(Ptr<Object_08A88060_object>, f0, 0x0);
};

GT_STRUCT(Object_08A88060_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A88060_object, 0x4)
    GT_MEMBER(Ptr<Object_08A88060_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A88060_object_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08A88060_object_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08A880E0, 0x18) {
    GT_STRUCT_BEGIN(Object_08A880E0, 0x18)
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_08A880E0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A880E0_3, 0x4)
    GT_MEMBER(Ptr<Object_08A880E0_object>, f0, 0x0);
};

GT_STRUCT(Object_08A880E0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A880E0_object, 0x4)
    GT_MEMBER(Ptr<Object_08A880E0_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A880E0_object_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08A880E0_object_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08A88160, 0x18) {
    GT_STRUCT_BEGIN(Object_08A88160, 0x18)
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_08A88160_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A88160_3, 0x4)
    GT_MEMBER(Ptr<Object_08A88160_object>, f0, 0x0);
};

GT_STRUCT(Object_08A88160_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A88160_object, 0x4)
    GT_MEMBER(Ptr<Object_08A88160_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A88160_object_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08A88160_object_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08A881E0, 0x18) {
    GT_STRUCT_BEGIN(Object_08A881E0, 0x18)
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_08A881E0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A881E0_3, 0x4)
    GT_MEMBER(Ptr<Object_08A881E0_object>, f0, 0x0);
};

GT_STRUCT(Object_08A881E0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A881E0_object, 0x4)
    GT_MEMBER(Ptr<Object_08A881E0_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A881E0_object_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08A881E0_object_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08A882A0, 0x18) {
    GT_STRUCT_BEGIN(Object_08A882A0, 0x18)
    GT_MEMBER(float, base_value, 0x14);
};

GT_STRUCT(Object_08A882A0_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A882A0_3, 0x4)
    GT_MEMBER(Ptr<Object_08A882A0_object>, f0, 0x0);
};

GT_STRUCT(Object_08A882A0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A882A0_object, 0x4)
    GT_MEMBER(Ptr<Object_08A882A0_table>, method_table, 0x0);
};

GT_STRUCT(Object_08A882A0_table, 0x58) {
    GT_STRUCT_BEGIN(Object_08A882A0_table, 0x58)
    GT_MEMBER(u32, method, 0x54);
};

GT_STRUCT(Object_08A8836C, 0x18) {
    GT_STRUCT_BEGIN(Object_08A8836C, 0x18)
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_08A8836C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8836C_3, 0x4)
    GT_MEMBER(Ptr<Object_08A8836C_held>, held_object, 0x0);
};

GT_STRUCT(Object_08A8836C_held, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8836C_held, 0x4)
    GT_MEMBER(Ptr<Object_08A8836C_held_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A8836C_held_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08A8836C_held_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08A883F8, 0x18) {
    GT_STRUCT_BEGIN(Object_08A883F8, 0x18)
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_08A883F8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A883F8_3, 0x4)
    GT_MEMBER(Ptr<Object_08A883F8_object>, f0, 0x0);
};

GT_STRUCT(Object_08A883F8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A883F8_object, 0x4)
    GT_MEMBER(Ptr<Object_08A883F8_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A883F8_object_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08A883F8_object_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08A88488, 0x18) {
    GT_STRUCT_BEGIN(Object_08A88488, 0x18)
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_08A88488_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A88488_3, 0x4)
    GT_MEMBER(Ptr<Object_08A88488_object>, f0, 0x0);
};

GT_STRUCT(Object_08A88488_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A88488_object, 0x4)
    GT_MEMBER(Ptr<Object_08A88488_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A88488_object_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08A88488_object_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08A88518, 0x18) {
    GT_STRUCT_BEGIN(Object_08A88518, 0x18)
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_08A88518_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A88518_3, 0x4)
    GT_MEMBER(Ptr<Object_08A88518_object>, f0, 0x0);
};

GT_STRUCT(Object_08A88518_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A88518_object, 0x4)
    GT_MEMBER(Ptr<Object_08A88518_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A88518_object_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08A88518_object_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08A885A8, 0x18) {
    GT_STRUCT_BEGIN(Object_08A885A8, 0x18)
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_08A885A8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A885A8_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A88638, 0x18) {
    GT_STRUCT_BEGIN(Object_08A88638, 0x18)
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_08A88638_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A88638_3, 0x4)
    GT_MEMBER(Ptr<Object_08A88638_object>, f0, 0x0);
};

GT_STRUCT(Object_08A88638_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A88638_object, 0x4)
    GT_MEMBER(Ptr<Object_08A88638_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A88638_object_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08A88638_object_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(Object_08A886C8, 0x18) {
    GT_STRUCT_BEGIN(Object_08A886C8, 0x18)
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_08A886C8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A886C8_3, 0x4)
    GT_MEMBER(Ptr<Object_08A886C8_object>, f0, 0x0);
};

GT_STRUCT(Object_08A886C8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A886C8_object, 0x4)
    GT_MEMBER(Ptr<Object_08A886C8_table>, method_table, 0x0);
};

GT_STRUCT(Object_08A886C8_table, 0x58) {
    GT_STRUCT_BEGIN(Object_08A886C8_table, 0x58)
    GT_MEMBER(u32, method, 0x54);
};

GT_STRUCT(Object_08A88758, 0x4) {
    GT_STRUCT_BEGIN(Object_08A88758, 0x4)
    GT_MEMBER(Ptr<Object_08A88758_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A88758_0, 0x34) {
    GT_STRUCT_BEGIN(Object_08A88758_0, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08A887AC, 0x18) {
    GT_STRUCT_BEGIN(Object_08A887AC, 0x18)
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_08A887F4, 0x18) {
    GT_STRUCT_BEGIN(Object_08A887F4, 0x18)
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_08A88838, 0x18) {
    GT_STRUCT_BEGIN(Object_08A88838, 0x18)
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_08A88894, 0x18) {
    GT_STRUCT_BEGIN(Object_08A88894, 0x18)
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_08A888F0, 0x18) {
    GT_STRUCT_BEGIN(Object_08A888F0, 0x18)
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_08A88948, 0x18) {
    GT_STRUCT_BEGIN(Object_08A88948, 0x18)
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(Object_08A88B80_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A88B80_1, 0x4)
    GT_MEMBER(Ptr<Object_08A88B80_1_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A88B80_1_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A88B80_1_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A88C48, 0x170) {
    GT_STRUCT_BEGIN(Object_08A88C48, 0x170)
    GT_MEMBER(Ptr<Object_08A88C48_table>, method_table, 0x0);
    GT_MEMBER(u32, type_id, 0xc);
    GT_MEMBER(u32, mode, 0x14);
    GT_MEMBER(u32, flags, 0x18);
    GT_MEMBER(u32, text, 0x1c);
    GT_MEMBER(Object_08AC0290_1, buffer, 0x20);
};

GT_STRUCT(Object_08A88C48_table, 0x124) {
    GT_STRUCT_BEGIN(Object_08A88C48_table, 0x124)
    GT_MEMBER(u32, flush, 0x120);
};

GT_STRUCT(Object_08A88FC4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A88FC4_1, 0x4)
    GT_MEMBER(u32, record, 0x0);
};

GT_STRUCT(Object_08A89030_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A89030_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A8917C, 0x2c) {
    GT_STRUCT_BEGIN(Object_08A8917C, 0x2c)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, flags, 0x18);
    GT_MEMBER(u32, path, 0x1c);
};

GT_STRUCT(Object_08A89750_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08A89750_3, 0x8)
    GT_MEMBER(Ptr<Object_08A89750_object>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08A89750_object_v2>, f4, 0x4);
};

GT_STRUCT(Object_08A89750_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A89750_object, 0x4)
    GT_MEMBER(Ptr<Object_08A89750_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A89750_object_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A89750_object_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A89750_object_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A89750_object_v2, 0x4)
    GT_MEMBER(Ptr<Object_08A89750_object_v2_0>, f0, 0x0);
};

GT_STRUCT(Object_08A89750_object_v2_0, 0x40) {
    GT_STRUCT_BEGIN(Object_08A89750_object_v2_0, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08A89968_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A89968_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A899F4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A899F4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A89B20_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08A89B20_1, 0x24)
    GT_MEMBER(u32, string, 0x14);
};

GT_STRUCT(Object_08A89B4C_1, 0x24) {
    GT_STRUCT_BEGIN(Object_08A89B4C_1, 0x24)
    GT_MEMBER(u32, string, 0x14);
};

GT_STRUCT(Object_08A89C9C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A89C9C_1, 0x4)
    GT_MEMBER(Ptr<Object_08A89C9C_object>, f0, 0x0);
};

GT_STRUCT(Object_08A89C9C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A89C9C_object, 0x4)
    GT_MEMBER(Ptr<Object_08A89C9C_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A89C9C_object_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A89C9C_object_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A89F54, 0x24) {
    GT_STRUCT_BEGIN(Object_08A89F54, 0x24)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A89F5C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A89F5C_3, 0x4)
    GT_MEMBER(Ptr<Object_08A89F5C_object>, f0, 0x0);
};

GT_STRUCT(Object_08A89F5C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A89F5C_object, 0x4)
    GT_MEMBER(Ptr<Object_08A89F5C_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A89F5C_object_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A89F5C_object_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A8A034_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8A034_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A8A464_child, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8A464_child, 0x4)
    GT_MEMBER(Ptr<Object_08A8A4E0_answer>, f0, 0x0);
};

GT_STRUCT(Object_08A8A4E0_answer, 0x78) {
    GT_STRUCT_BEGIN(Object_08A8A4E0_answer, 0x78)
    GT_MEMBER(u32, function, 0x74);
};

GT_STRUCT(Object_08A8A838_0, 0xdc) {
    GT_STRUCT_BEGIN(Object_08A8A838_0, 0xdc)
    GT_MEMBER(u32, fD8, 0xd8);
};

GT_STRUCT(Object_08A8A9BC, 0x20) {
    GT_STRUCT_BEGIN(Object_08A8A9BC, 0x20)
    GT_MEMBER(u32, low, 0x18);
    GT_MEMBER(u32, high, 0x1c);
};

GT_STRUCT(Object_08A8A9D0, 0x20) {
    GT_STRUCT_BEGIN(Object_08A8A9D0, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, high, 0x1c);
};

GT_STRUCT(Object_08A8ACEC_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08A8ACEC_1, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, high, 0x1c);
};

GT_STRUCT(Object_08A8ADC0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8ADC0_1, 0x4)
    GT_MEMBER(Ptr<Object_08A8ADC0_object>, f0, 0x0);
};

GT_STRUCT(Object_08A8ADC0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8ADC0_object, 0x4)
    GT_MEMBER(Ptr<Object_08AA2244_table>, f0, 0x0);
};

GT_STRUCT(Object_08A8AF5C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8AF5C_3, 0x4)
    GT_MEMBER(Ptr<Object_08A8AF5C_provider>, f0, 0x0);
};

GT_STRUCT(Object_08A8AF5C_provider, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8AF5C_provider, 0x4)
    GT_MEMBER(Ptr<Object_08A8AF5C_table>, method_table, 0x0);
};

GT_STRUCT(Object_08A8AF5C_table, 0x5c) {
    GT_STRUCT_BEGIN(Object_08A8AF5C_table, 0x5c)
    GT_MEMBER(u32, method, 0x58);
};

GT_STRUCT(Object_08A8B108_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8B108_2, 0x4)
    GT_MEMBER(Ptr<Object_08A8B108_helper>, helper, 0x0);
};

GT_STRUCT(Object_08A8B108_helper, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8B108_helper, 0x4)
    GT_MEMBER(Ptr<Object_08A8B108_table>, f0, 0x0);
};

GT_STRUCT(Object_08A8B108_table, 0x5c) {
    GT_STRUCT_BEGIN(Object_08A8B108_table, 0x5c)
    GT_MEMBER(u32, method, 0x58);
};

GT_STRUCT(Object_08A8B180_1, 0x20) {
    GT_STRUCT_BEGIN(Object_08A8B180_1, 0x20)
    GT_MEMBER(u32, low, 0x18);
    GT_MEMBER(u32, high, 0x1c);
};

GT_STRUCT(Object_08A8B224, 0x20) {
    GT_STRUCT_BEGIN(Object_08A8B224, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, high, 0x1c);
};

GT_STRUCT(Object_08A8B224_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8B224_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A8B2C8, 0x20) {
    GT_STRUCT_BEGIN(Object_08A8B2C8, 0x20)
    GT_MEMBER(u32, low, 0x18);
    GT_MEMBER(u32, high, 0x1c);
};

GT_STRUCT(Object_08A8B2C8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8B2C8_3, 0x4)
    GT_MEMBER(Ptr<Object_08A8B2C8_object>, f0, 0x0);
};

GT_STRUCT(Object_08A8B2C8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8B2C8_object, 0x4)
    GT_MEMBER(Ptr<Object_08A8B2C8_table>, method_table, 0x0);
};

GT_STRUCT(Object_08A8B2C8_table, 0x5c) {
    GT_STRUCT_BEGIN(Object_08A8B2C8_table, 0x5c)
    GT_MEMBER(u32, method, 0x58);
};

GT_STRUCT(Object_08A8B36C, 0x20) {
    GT_STRUCT_BEGIN(Object_08A8B36C, 0x20)
    GT_MEMBER(u32, low, 0x18);
    GT_MEMBER(u32, high, 0x1c);
};

GT_STRUCT(Object_08A8B36C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8B36C_3, 0x4)
    GT_MEMBER(Ptr<Object_08A8B36C_object>, f0, 0x0);
};

GT_STRUCT(Object_08A8B36C_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8B36C_object, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A8B4E4, 0x20) {
    GT_STRUCT_BEGIN(Object_08A8B4E4, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, high, 0x1c);
};

GT_STRUCT(Object_08A8B4E4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8B4E4_3, 0x4)
    GT_MEMBER(Ptr<Object_08A8B4E4_source>, source, 0x0);
};

GT_STRUCT(Object_08A8B4E4_source, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8B4E4_source, 0x4)
    GT_MEMBER(Ptr<Object_08A8B4E4_table>, method_table, 0x0);
};

GT_STRUCT(Object_08A8B4E4_table, 0x5c) {
    GT_STRUCT_BEGIN(Object_08A8B4E4_table, 0x5c)
    GT_MEMBER(u32, method, 0x58);
};

GT_STRUCT(Object_08A8B5D4, 0x20) {
    GT_STRUCT_BEGIN(Object_08A8B5D4, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A8B5D4_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8B5D4_3, 0x4)
    GT_MEMBER(Ptr<Object_08A8B5D4_3_0>, f0, 0x0);
};

GT_STRUCT(Object_08A8B5D4_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8B5D4_3_0, 0x4)
    GT_MEMBER(Ptr<Object_08A8B5D4_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_08A8B5D4_3_0_0, 0x5c) {
    GT_STRUCT_BEGIN(Object_08A8B5D4_3_0_0, 0x5c)
    GT_MEMBER(u32, f58, 0x58);
};

GT_STRUCT(Object_08A8B678, 0x20) {
    GT_STRUCT_BEGIN(Object_08A8B678, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A8B678_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8B678_3, 0x4)
    GT_MEMBER(Ptr<Object_08A8B678_3_0>, f0, 0x0);
};

GT_STRUCT(Object_08A8B678_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8B678_3_0, 0x4)
    GT_MEMBER(Ptr<Object_08A8B678_3_0_0>, f0, 0x0);
};

GT_STRUCT(Object_08A8B678_3_0_0, 0x5c) {
    GT_STRUCT_BEGIN(Object_08A8B678_3_0_0, 0x5c)
    GT_MEMBER(u32, f58, 0x58);
};

GT_STRUCT(Object_08A8B718, 0x20) {
    GT_STRUCT_BEGIN(Object_08A8B718, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A8B718_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8B718_3, 0x4)
    GT_MEMBER(Ptr<Object_08A8B718_3_0>, f0, 0x0);
};

GT_STRUCT(Object_08A8B718_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8B718_3_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A8B7B8, 0x20) {
    GT_STRUCT_BEGIN(Object_08A8B7B8, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A8B7B8_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8B7B8_3, 0x4)
    GT_MEMBER(Ptr<Object_08A8B7B8_3_0>, f0, 0x0);
};

GT_STRUCT(Object_08A8B7B8_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8B7B8_3_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A8B858, 0x20) {
    GT_STRUCT_BEGIN(Object_08A8B858, 0x20)
    GT_MEMBER(u32, low, 0x18);
    GT_MEMBER(u32, high, 0x1c);
};

GT_STRUCT(Object_08A8B858_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8B858_3, 0x4)
    GT_MEMBER(Ptr<Object_08A8B858_callable>, callable, 0x0);
};

GT_STRUCT(Object_08A8B858_callable, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8B858_callable, 0x4)
    GT_MEMBER(Ptr<Object_08A8B858_vtable>, f0, 0x0);
};

GT_STRUCT(Object_08A8B858_vtable, 0x5c) {
    GT_STRUCT_BEGIN(Object_08A8B858_vtable, 0x5c)
    GT_MEMBER(u32, method, 0x58);
};

GT_STRUCT(Object_08A8B8FC, 0x20) {
    GT_STRUCT_BEGIN(Object_08A8B8FC, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A8B8FC_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8B8FC_3, 0x4)
    GT_MEMBER(Ptr<Object_08A8B8FC_3_0>, f0, 0x0);
};

GT_STRUCT(Object_08A8B8FC_3_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8B8FC_3_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A8B99C, 0x20) {
    GT_STRUCT_BEGIN(Object_08A8B99C, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A8B99C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8B99C_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A8BA3C, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8BA3C, 0x4)
    GT_MEMBER(Ptr<Object_08A8BA3C_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A8BA3C_0, 0x34) {
    GT_STRUCT_BEGIN(Object_08A8BA3C_0, 0x34)
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_08A8BA90, 0x20) {
    GT_STRUCT_BEGIN(Object_08A8BA90, 0x20)
    GT_MEMBER(u32, low, 0x18);
    GT_MEMBER(u32, high, 0x1c);
};

GT_STRUCT(Object_08A8BAE4, 0x20) {
    GT_STRUCT_BEGIN(Object_08A8BAE4, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, high, 0x1c);
};

GT_STRUCT(Object_08A8BB2C, 0x20) {
    GT_STRUCT_BEGIN(Object_08A8BB2C, 0x20)
    GT_MEMBER(u32, low, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A8BB9C, 0x20) {
    GT_STRUCT_BEGIN(Object_08A8BB9C, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, high, 0x1c);
};

GT_STRUCT(Object_08A8BC0C, 0x20) {
    GT_STRUCT_BEGIN(Object_08A8BC0C, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A8BF00_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8BF00_1, 0x4)
    GT_MEMBER(Ptr<Object_08A8BF00_1_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A8BF00_1_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A8BF00_1_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A8DFC8_stack, 0x8) {
    GT_STRUCT_BEGIN(Object_08A8DFC8_stack, 0x8)
    GT_MEMBER(u32, begin, 0x0);
    GT_MEMBER(u32, top, 0x4);
};

GT_STRUCT(Object_08A8BFE8, 0x64) {
    GT_STRUCT_BEGIN(Object_08A8BFE8, 0x64)
    GT_MEMBER(Object_08A8DFC8_stack, stack, 0x44);
    GT_MEMBER(Ptr<Object_08A8BFE8_kept_v1>, kept_item, 0x50);
    GT_MEMBER(u32, top_node, 0x58);
    GT_MEMBER(Ptr<Object_08A8DFC8_owner>, owner, 0x60);
};

GT_STRUCT(Object_08A8BFE8_kept_v1, 0x24) {
    GT_STRUCT_BEGIN(Object_08A8BFE8_kept_v1, 0x24)
    GT_MEMBER(Ptr<Object_08B5F174>, symbol_subtree, 0x8);
    GT_MEMBER(u8, f20, 0x20);
};

GT_STRUCT(Object_08A8BFFC, 0x84) {
    GT_STRUCT_BEGIN(Object_08A8BFFC, 0x84)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Ptr<u32>, holder_array, 0x14);
    GT_MEMBER(u32, holder_count, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, first_holder, 0x20);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, second_holder, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(Object_08C2AB98, f54, 0x54);
    GT_MEMBER(Object_089613A8, list, 0x6c);
};

GT_STRUCT(Object_08A8C004, 0x74) {
    GT_STRUCT_BEGIN(Object_08A8C004, 0x74)
    GT_MEMBER(Ptr<Object_08A8C004_object>, f70, 0x70);
};

GT_STRUCT(Object_08A8C004_object, 0x9) {
    GT_STRUCT_BEGIN(Object_08A8C004_object, 0x9)
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08A8C06C, 0x74) {
    GT_STRUCT_BEGIN(Object_08A8C06C, 0x74)
    GT_MEMBER(u32, member, 0x70);
};

GT_STRUCT(Object_08A8C0A0, 0x64) {
    GT_STRUCT_BEGIN(Object_08A8C0A0, 0x64)
    GT_MEMBER(Ptr<Object_08A8C0A0_shared>, shared, 0x60);
};

GT_STRUCT(Object_08A8C0A0_shared, 0xc) {
    GT_STRUCT_BEGIN(Object_08A8C0A0_shared, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A8C0B4, 0x84) {
    GT_STRUCT_BEGIN(Object_08A8C0B4, 0x84)
    GT_MEMBER(Object_089613A8, list_node, 0x6c);
};

GT_STRUCT(Object_08A8C0B4_block, 0x9) {
    GT_STRUCT_BEGIN(Object_08A8C0B4_block, 0x9)
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08A8C104, 0x84) {
    GT_STRUCT_BEGIN(Object_08A8C104, 0x84)
    GT_MEMBER(u32, string, 0x74);
    GT_MEMBER(u32, f78, 0x78);
};

GT_STRUCT(Object_08A8C104_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8C104_1, 0x4)
    GT_MEMBER(Ptr<Object_08A8C104_node>, node, 0x0);
};

GT_STRUCT(Object_08A8C104_node, 0x20) {
    GT_STRUCT_BEGIN(Object_08A8C104_node, 0x20)
    GT_MEMBER(u32, string, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A8C160, 0x64) {
    GT_STRUCT_BEGIN(Object_08A8C160, 0x64)
    GT_MEMBER(Ptr<Object_08A8C160_object>, f60, 0x60);
};

GT_STRUCT(Object_08A8C160_object, 0xc) {
    GT_STRUCT_BEGIN(Object_08A8C160_object, 0xc)
    GT_MEMBER(u32, next, 0x8);
};

GT_STRUCT(Object_08A8C174_last, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8C174_last, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A8C318_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8C318_1, 0x4)
    GT_MEMBER(u32, record, 0x0);
};

GT_STRUCT(Object_08A8C384_first, 0x34) {
    GT_STRUCT_BEGIN(Object_08A8C384_first, 0x34)
    GT_MEMBER(u32, stamp, 0x14);
    GT_MEMBER(u32, count, 0x18);
    GT_MEMBER(Object_08C2B7F0, f24, 0x24);
    GT_MEMBER(Ptr<Object_08A8C384_first>, next, 0x30);
};

GT_STRUCT(Object_08A8C4F8, 0x54) {
    GT_STRUCT_BEGIN(Object_08A8C4F8, 0x54)
    GT_MEMBER(Ptr<Object_08A8C4F8_s0>, node, 0x30);
    GT_MEMBER(Ptr<Object_08A8C4F8_obj>, f50, 0x50);
};

GT_STRUCT(Object_08A8C4F8_obj, 0x24) {
    GT_STRUCT_BEGIN(Object_08A8C4F8_obj, 0x24)
    GT_MEMBER(u32, counter, 0x18);
    GT_MEMBER(u8, f20, 0x20);
};

GT_STRUCT(Object_08A8C4F8_s0, 0x34) {
    GT_STRUCT_BEGIN(Object_08A8C4F8_s0, 0x34)
    GT_MEMBER(u32, peak, 0x10);
    GT_MEMBER(Ptr<Object_08A8C4F8_s0>, next, 0x30);
};

GT_STRUCT(Object_08A8C72C_s5, 0x8) {
    GT_STRUCT_BEGIN(Object_08A8C72C_s5, 0x8)
    GT_MEMBER(Ptr<Object_08A8C72C_obj>, f4, 0x4);
};

GT_STRUCT(Object_08A8C5D0, 0x3c) {
    GT_STRUCT_BEGIN(Object_08A8C5D0, 0x3c)
    GT_MEMBER(Ptr<Object_08A90644>, f30, 0x30);
    GT_MEMBER(Object_08A8C72C_s5, list, 0x34);
};

GT_STRUCT(Object_08A8C628, 0x84) {
    GT_STRUCT_BEGIN(Object_08A8C628, 0x84)
    GT_MEMBER(Ptr<Object_08A8C628_0>, f0, 0x0);
    GT_MEMBER(Ptr<hCode>, next, 0x30);
    GT_MEMBER(u32, text, 0x74);
    GT_MEMBER(u32, f78, 0x78);
};

GT_STRUCT(Object_08A8C628_0, 0x10c) {
    GT_STRUCT_BEGIN(Object_08A8C628_0, 0x10c)
    GT_MEMBER(u32, f108, 0x108);
};

GT_STRUCT(Object_08A8C688, 0x34) {
    GT_STRUCT_BEGIN(Object_08A8C688, 0x34)
    GT_MEMBER(Ptr<Object_08A8C688_parent>, f30, 0x30);
};

GT_STRUCT(Object_08A8C688_parent, 0x34) {
    GT_STRUCT_BEGIN(Object_08A8C688_parent, 0x34)
    GT_MEMBER(u32, grandparent, 0x30);
};

GT_STRUCT(Object_08A8C72C_begin, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8C72C_begin, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A8C72C_list, 0x8) {
    GT_STRUCT_BEGIN(Object_08A8C72C_list, 0x8)
    GT_MEMBER(Ptr<Object_08A8C72C_begin>, begin, 0x0);
    GT_MEMBER(u32, end, 0x4);
};

GT_STRUCT(Object_08A8C72C_obj, 0x18) {
    GT_STRUCT_BEGIN(Object_08A8C72C_obj, 0x18)
    GT_MEMBER(u32, symbol, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A8CE2C, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8CE2C, 0x4)
    GT_MEMBER(Ptr<Object_08A8CE2C_current>, f0, 0x0);
};

GT_STRUCT(Object_08A8CE2C_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08A8CE2C_2, 0x8)
    GT_MEMBER(u32, begin, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A8CE2C_current, 0x18) {
    GT_STRUCT_BEGIN(Object_08A8CE2C_current, 0x18)
    GT_MEMBER(Ptr<Object_08A8CE2C_current_0>, method_table, 0x0);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A8CE2C_current_0, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A8CE2C_current_0, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08A8CE2C_element, 0x3c) {
    GT_STRUCT_BEGIN(Object_08A8CE2C_element, 0x3c)
    GT_MEMBER(Object_08C2B010, f24, 0x24);
};

GT_STRUCT(Object_08A8CE2C_found, 0x18) {
    GT_STRUCT_BEGIN(Object_08A8CE2C_found, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A8CE2C_found_v2, 0x18) {
    GT_STRUCT_BEGIN(Object_08A8CE2C_found_v2, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A8CE2C_output, 0x3c) {
    GT_STRUCT_BEGIN(Object_08A8CE2C_output, 0x3c)
    GT_MEMBER(Object_08C2B010, f24, 0x24);
};

GT_STRUCT(Object_08A8D14C_record, 0x0) {
    GT_STRUCT_BEGIN(Object_08A8D14C_record, 0x0)
};

GT_STRUCT(Object_08A8D308_found, 0x24) {
    GT_STRUCT_BEGIN(Object_08A8D308_found, 0x24)
    GT_MEMBER(u32, node, 0x14);
};

GT_STRUCT(Object_08A8D308_node, 0x18) {
    GT_STRUCT_BEGIN(Object_08A8D308_node, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A8D574_1, 0x8) {
    GT_STRUCT_BEGIN(Object_08A8D574_1, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A8D574_source_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8D574_source_v2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A8D574_entry, 0x18) {
    GT_STRUCT_BEGIN(Object_08A8D574_entry, 0x18)
    GT_MEMBER(Object_08A8D574_source_v2, f14, 0x14);
};

GT_STRUCT(Object_08A8D574_source_v3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8D574_source_v3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A8D574_entry_v2, 0x18) {
    GT_STRUCT_BEGIN(Object_08A8D574_entry_v2, 0x18)
    GT_MEMBER(Object_08A8D574_source_v3, f14, 0x14);
};

GT_STRUCT(Object_08A8D574_held, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8D574_held, 0x4)
    GT_MEMBER(Ptr<Object_08A8D574_held_0>, f0, 0x0);
};

GT_STRUCT(Object_08A8D574_held_0, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A8D574_held_0, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08A8D574_held_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8D574_held_v2, 0x4)
    GT_MEMBER(Ptr<Object_08A8D574_held_v2_0>, f0, 0x0);
};

GT_STRUCT(Object_08A8D574_held_v2_0, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A8D574_held_v2_0, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08A8D574_scope_v2, 0x3c) {
    GT_STRUCT_BEGIN(Object_08A8D574_scope_v2, 0x3c)
    GT_MEMBER(Object_08C2B010, f24, 0x24);
};

GT_STRUCT(Object_08A8D574_step, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8D574_step, 0x4)
    GT_MEMBER(Ptr<Object_08A8D574_step_0>, f0, 0x0);
};

GT_STRUCT(Object_08A8D574_step_0, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A8D574_step_0, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08A8DCB8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8DCB8_1, 0x4)
    GT_MEMBER(Ptr<Object_08A8DCB8_object>, present, 0x0);
};

GT_STRUCT(Object_08A8DCB8_object, 0x20) {
    GT_STRUCT_BEGIN(Object_08A8DCB8_object, 0x20)
    GT_MEMBER(u32, text, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A8DCB8_shorter, 0x4) {
    GT_STRUCT_BEGIN(Object_08A8DCB8_shorter, 0x4)
    GT_MEMBER(u32, length, 0x0);
};

GT_STRUCT(Object_08A8DE58_s2, 0x8) {
    GT_STRUCT_BEGIN(Object_08A8DE58_s2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_08A8DE58_e>, f4, 0x4);
};

GT_STRUCT(Object_08A8DE58_1, 0x6c) {
    GT_STRUCT_BEGIN(Object_08A8DE58_1, 0x6c)
    GT_MEMBER(Object_08A8DE58_s2, list, 0x28);
    GT_MEMBER(u32, f44, 0x44);
    GT_MEMBER(u32, size, 0x48);
    GT_MEMBER(Ptr<Object_08A8DE58_c>, symbol_subtree, 0x50);
    GT_MEMBER(u32, f58, 0x58);
    GT_MEMBER(u32, f60, 0x60);
    GT_MEMBER(u32, f68, 0x68);
};

GT_STRUCT(Object_08A8DE58_c, 0xc) {
    GT_STRUCT_BEGIN(Object_08A8DE58_c, 0xc)
    GT_MEMBER(Ptr<Object_08B5F174>, f8, 0x8);
};

GT_STRUCT(Object_08A8DE58_e, 0x18) {
    GT_STRUCT_BEGIN(Object_08A8DE58_e, 0x18)
    GT_MEMBER(u32, holder, 0x8);
};

GT_STRUCT(Object_08A8DFC8_owner, 0xc) {
    GT_STRUCT_BEGIN(Object_08A8DFC8_owner, 0xc)
    GT_MEMBER(u32, stack_top, 0x8);
};

GT_STRUCT(Object_08A8E0E8, 0x6c) {
    GT_STRUCT_BEGIN(Object_08A8E0E8, 0x6c)
    GT_MEMBER(Object_08C2ABE4, list, 0x44);
    GT_MEMBER(Ptr<Object_08A8E0E8_last>, last, 0x50);
    GT_MEMBER(Object_089613A8, list_node, 0x54);
};

GT_STRUCT(Object_08A8E0E8_last, 0x20) {
    GT_STRUCT_BEGIN(Object_08A8E0E8_last, 0x20)
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A8E0E8_record, 0x24) {
    GT_STRUCT_BEGIN(Object_08A8E0E8_record, 0x24)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u8, key, 0x20);
    GT_MEMBER(u8, f21, 0x21);
};

GT_STRUCT(Object_08A8E1A4_block, 0xc) {
    GT_STRUCT_BEGIN(Object_08A8E1A4_block, 0xc)
    GT_MEMBER(Ptr<Object_08A8E0E8_last>, last, 0x8);
};

GT_STRUCT(Object_08A8E1A4_holder, 0xc) {
    GT_STRUCT_BEGIN(Object_08A8E1A4_holder, 0xc)
    GT_MEMBER(u32, count, 0x8);
};

GT_STRUCT(Object_08A8E20C, 0x6c) {
    GT_STRUCT_BEGIN(Object_08A8E20C, 0x6c)
    GT_MEMBER(Object_089613A8, object_node, 0x28);
    GT_MEMBER(Object_08C2ABE4, records, 0x44);
    GT_MEMBER(Object_089613A8, record_node, 0x54);
};

GT_STRUCT(Object_08A8E20C_n, 0x30) {
    GT_STRUCT_BEGIN(Object_08A8E20C_n, 0x30)
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Object_08C2B54C, head_list, 0x24);
};

GT_STRUCT(Object_08A8E20C_q, 0x18) {
    GT_STRUCT_BEGIN(Object_08A8E20C_q, 0x18)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A8E20C_q2, 0xc) {
    GT_STRUCT_BEGIN(Object_08A8E20C_q2, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A8E20C_q3, 0xc) {
    GT_STRUCT_BEGIN(Object_08A8E20C_q3, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A8E20C_q4, 0xc) {
    GT_STRUCT_BEGIN(Object_08A8E20C_q4, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A8E20C_t, 0xc) {
    GT_STRUCT_BEGIN(Object_08A8E20C_t, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A8E640_footer, 0x9) {
    GT_STRUCT_BEGIN(Object_08A8E640_footer, 0x9)
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08A8E85C_footer, 0x9) {
    GT_STRUCT_BEGIN(Object_08A8E85C_footer, 0x9)
    GT_MEMBER(u8, f8, 0x8);
};

GT_STRUCT(Object_08A8EF38_again, 0x22) {
    GT_STRUCT_BEGIN(Object_08A8EF38_again, 0x22)
    GT_MEMBER(u8, is_different, 0x21);
};

GT_STRUCT(Object_08A8EF38_node_v2, 0x8) {
    GT_STRUCT_BEGIN(Object_08A8EF38_node_v2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A8EF38_answer, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A8EF38_answer, 0x1c)
    GT_MEMBER(Object_08A8EF38_node_v2, node, 0x14);
};

GT_STRUCT(Object_08A8EF38_control, 0x9) {
    GT_STRUCT_BEGIN(Object_08A8EF38_control, 0x9)
    GT_MEMBER(u8, enabled, 0x8);
};

GT_STRUCT(Object_08A8EF38_node, 0x18) {
    GT_STRUCT_BEGIN(Object_08A8EF38_node, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A8FA4C_changed, 0x28) {
    GT_STRUCT_BEGIN(Object_08A8FA4C_changed, 0x28)
    GT_MEMBER(u32, text, 0x18);
    GT_MEMBER(u32, label, 0x1c);
};

GT_STRUCT(Object_08A8FA4C_entry_tree, 0x3c) {
    GT_STRUCT_BEGIN(Object_08A8FA4C_entry_tree, 0x3c)
    GT_MEMBER(Object_08C2B010, f24, 0x24);
};

GT_STRUCT(Object_08A8FA4C_found, 0x24) {
    GT_STRUCT_BEGIN(Object_08A8FA4C_found, 0x24)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A8FA4C_node, 0x2c) {
    GT_STRUCT_BEGIN(Object_08A8FA4C_node, 0x2c)
    GT_MEMBER(u32, kind, 0x18);
    GT_MEMBER(u32, text, 0x1c);
};

GT_STRUCT(hDouble, 0x20) {
    GT_STRUCT_BEGIN(hDouble, 0x20)
    GT_MEMBER(Ptr<Object_08A8A838_0>, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Ptr<u32>, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(hElementVariable, 0x20) {
    GT_STRUCT_BEGIN(hElementVariable, 0x20)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(hException, 0x18) {
    GT_STRUCT_BEGIN(hException, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(hFloat, 0x18) {
    GT_STRUCT_BEGIN(hFloat, 0x18)
    GT_MEMBER(Ptr<Object_08A876C8_0>, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(float, f14, 0x14);
};

GT_STRUCT(hFunctionObject, 0x18) {
    GT_STRUCT_BEGIN(hFunctionObject, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, target, 0x14);
};

GT_STRUCT(hInt, 0x18) {
    GT_STRUCT_BEGIN(hInt, 0x18)
    GT_MEMBER(Ptr<Object_08A8548C_0>, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Ptr<u8>, f14, 0x14);
};

GT_STRUCT(hIterator, 0x18) {
    GT_STRUCT_BEGIN(hIterator, 0x18)
    GT_MEMBER(Ptr<Object_08A84CD0_0>, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Ptr<Object_08A84CD0_1>, held_object, 0x14);
};

GT_STRUCT(hLocalVariable, 0x20) {
    GT_STRUCT_BEGIN(hLocalVariable, 0x20)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, value_holder, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(hLong, 0x20) {
    GT_STRUCT_BEGIN(hLong, 0x20)
    GT_MEMBER(Ptr<Object_08A82AA0_0>, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Ptr<u32>, low_word, 0x18);
    GT_MEMBER(u32, high_word, 0x1c);
};

GT_STRUCT(hMethodObject, 0x1c) {
    GT_STRUCT_BEGIN(hMethodObject, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, type_id, 0xc);
    GT_MEMBER(u32, held_object, 0x14);
    GT_MEMBER(u32, bound_object, 0x18);
};

}  // namespace gt::game
