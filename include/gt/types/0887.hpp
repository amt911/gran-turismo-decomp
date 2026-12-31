// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08870218_child, 0x4) {
    GT_STRUCT_BEGIN(Object_08870218_child, 0x4)
    GT_MEMBER(Ptr<Object_088702AC_table>, table, 0x0);
};

GT_STRUCT(Object_088702AC_table, 0x2c) {
    GT_STRUCT_BEGIN(Object_088702AC_table, 0x2c)
    GT_MEMBER(u32, attach_method, 0x8);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_088703AC, 0x10) {
    GT_STRUCT_BEGIN(Object_088703AC, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088703B4, 0x10) {
    GT_STRUCT_BEGIN(Object_088703B4, 0x10)
    GT_MEMBER(Ptr<u32>, word_buffer, 0xc);
};

GT_STRUCT(Object_088703BC, 0x10) {
    GT_STRUCT_BEGIN(Object_088703BC, 0x10)
    GT_MEMBER(Ptr<Object_088703BC_C>, inner, 0xc);
};

GT_STRUCT(Object_088703BC_C, 0x88) {
    GT_STRUCT_BEGIN(Object_088703BC_C, 0x88)
    GT_MEMBER(float, f84, 0x84);
};

GT_STRUCT(Object_088703C8, 0x10) {
    GT_STRUCT_BEGIN(Object_088703C8, 0x10)
    GT_MEMBER(Ptr<Object_088703C8_result>, inner, 0xc);
};

GT_STRUCT(Object_088703C8_result, 0x88) {
    GT_STRUCT_BEGIN(Object_088703C8_result, 0x88)
    GT_MEMBER(float, f84, 0x84);
};

GT_STRUCT(Object_088703D4, 0x10) {
    GT_STRUCT_BEGIN(Object_088703D4, 0x10)
    GT_MEMBER(Ptr<Object_08B4DBC4>, body, 0xc);
};

GT_STRUCT(Object_08870448, 0x10) {
    GT_STRUCT_BEGIN(Object_08870448, 0x10)
    GT_MEMBER(Ptr<Object_08870448_holder>, holder, 0xc);
};

GT_STRUCT(Object_08870448_holder, 0x3c) {
    GT_STRUCT_BEGIN(Object_08870448_holder, 0x3c)
    GT_MEMBER(float, f30, 0x30);
    GT_MEMBER(float, f34, 0x34);
    GT_MEMBER(float, f38, 0x38);
};

GT_STRUCT(Object_08870488, 0x10) {
    GT_STRUCT_BEGIN(Object_08870488, 0x10)
    GT_MEMBER(Ptr<Object_08870488_first>, fC, 0xc);
};

GT_STRUCT(Object_08870488_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08870488_1, 0xc)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, z, 0x8);
};

GT_STRUCT(Object_08870488_first, 0x3c) {
    GT_STRUCT_BEGIN(Object_08870488_first, 0x3c)
    GT_MEMBER(u32, x, 0x30);
    GT_MEMBER(u32, y, 0x34);
    GT_MEMBER(u32, z, 0x38);
};

GT_STRUCT(Object_088704B0, 0x10) {
    GT_STRUCT_BEGIN(Object_088704B0, 0x10)
    GT_MEMBER(Ptr<Object_088704B0_source>, source, 0xc);
};

GT_STRUCT(Object_088704B0_1, 0xad8) {
    GT_STRUCT_BEGIN(Object_088704B0_1, 0xad8)
    GT_MEMBER(Object_0888233C_1, matrix, 0x0);
};

GT_STRUCT(Object_088704B0_source, 0x40) {
    GT_STRUCT_BEGIN(Object_088704B0_source, 0x40)
    GT_MEMBER(float, x, 0x30);
    GT_MEMBER(float, y, 0x34);
    GT_MEMBER(float, z, 0x38);
    GT_MEMBER(float, w, 0x3c);
};

GT_STRUCT(Object_088704F4, 0x10) {
    GT_STRUCT_BEGIN(Object_088704F4, 0x10)
    GT_MEMBER(Ptr<Object_088704F4_object>, fC, 0xc);
};

GT_STRUCT(Object_088704F4_1, 0x10) {
    GT_STRUCT_BEGIN(Object_088704F4_1, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088704F4_object, 0x40) {
    GT_STRUCT_BEGIN(Object_088704F4_object, 0x40)
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_0887051C, 0x10) {
    GT_STRUCT_BEGIN(Object_0887051C, 0x10)
    GT_MEMBER(Ptr<Object_0886CBE8_1>, fC, 0xc);
};

GT_STRUCT(Object_088705D4, 0x10) {
    GT_STRUCT_BEGIN(Object_088705D4, 0x10)
    GT_MEMBER(Ptr<Object_0886AF24>, owner, 0x8);
    GT_MEMBER(Ptr<Object_0886CBE8_1>, record, 0xc);
};

GT_STRUCT(Object_088705D4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_088705D4_1, 0x4)
    GT_MEMBER(Ptr<Object_088705D4_1_0>, method_table, 0x0);
};

GT_STRUCT(Object_088705D4_1_0, 0x20) {
    GT_STRUCT_BEGIN(Object_088705D4_1_0, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_088705D4_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_088705D4_holder, 0x4)
    GT_MEMBER(Ptr<Object_0886CBE8_1>, current, 0x0);
};

GT_STRUCT(Object_08870870, 0x10) {
    GT_STRUCT_BEGIN(Object_08870870, 0x10)
    GT_MEMBER(Ptr<Object_08870870_object>, fC, 0xc);
};

GT_STRUCT(Object_08870870_object, 0x98) {
    GT_STRUCT_BEGIN(Object_08870870_object, 0x98)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(u32, frame_word, 0x90);
    GT_MEMBER(float, f94, 0x94);
};

GT_STRUCT(Object_08870FBC_second_obj, 0x4) {
    GT_STRUCT_BEGIN(Object_08870FBC_second_obj, 0x4)
    GT_MEMBER(Ptr<u32>, method_table, 0x0);
};

GT_STRUCT(Object_088712FC, 0x10) {
    GT_STRUCT_BEGIN(Object_088712FC, 0x10)
    GT_MEMBER(Ptr<Object_088712FC_C>, fC, 0xc);
};

GT_STRUCT(Object_088712FC_base, 0x24) {
    GT_STRUCT_BEGIN(Object_088712FC_base, 0x24)
    GT_MEMBER(float, start_value, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(float, target_value, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, current_value, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(u32, flags, 0x20);
};

GT_STRUCT(Object_088712FC_C, 0x70) {
    GT_STRUCT_BEGIN(Object_088712FC_C, 0x70)
    GT_MEMBER(Object_088712FC_base, f4C, 0x4c);
};

GT_STRUCT(Object_088738E8, 0x14) {
    GT_STRUCT_BEGIN(Object_088738E8, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_0886AF24>, f8, 0x8);
    GT_MEMBER(Ptr<Object_088737EC>, held_object, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08871338, 0x3c) {
    GT_STRUCT_BEGIN(Object_08871338, 0x3c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Ptr<Object_088713A4_bound_holder>, bound_holder, 0xc);
    GT_MEMBER(Ptr<u32>, shared_object, 0x10);
    GT_MEMBER(Object_0886AAA4_1, f14, 0x14);
    GT_MEMBER(Object_088738E8, f28, 0x28);
};

GT_STRUCT(Object_088713A4_attached, 0x4) {
    GT_STRUCT_BEGIN(Object_088713A4_attached, 0x4)
    GT_MEMBER(Ptr<Object_088713A4_table>, table, 0x0);
};

GT_STRUCT(Object_08871794_a2, 0x24) {
    GT_STRUCT_BEGIN(Object_08871794_a2, 0x24)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, flags, 0x20);
};

GT_STRUCT(Object_08871794_a1, 0x24) {
    GT_STRUCT_BEGIN(Object_08871794_a1, 0x24)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, flags, 0x20);
};

GT_STRUCT(Object_08871794_a3, 0x24) {
    GT_STRUCT_BEGIN(Object_08871794_a3, 0x24)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, flags, 0x20);
};

GT_STRUCT(Object_088713A4_bound_holder, 0x70) {
    GT_STRUCT_BEGIN(Object_088713A4_bound_holder, 0x70)
    GT_MEMBER(Ptr<Object_088713A4_attached>, child, 0x0);
    GT_MEMBER(Object_08871794_a2, first_part, 0x4);
    GT_MEMBER(Object_08871794_a1, second_part, 0x28);
    GT_MEMBER(Object_08871794_a3, third_part, 0x4c);
};

GT_STRUCT(Object_088713A4_table, 0x2c) {
    GT_STRUCT_BEGIN(Object_088713A4_table, 0x2c)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, target, 0x28);
};

GT_STRUCT(Object_088714BC, 0x10) {
    GT_STRUCT_BEGIN(Object_088714BC, 0x10)
    GT_MEMBER(Ptr<Object_088714BC_C>, fC, 0xc);
};

GT_STRUCT(Object_088714BC_again, 0x24) {
    GT_STRUCT_BEGIN(Object_088714BC_again, 0x24)
    GT_MEMBER(float, start_value, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(float, target_value, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, current_value, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(u32, flags, 0x20);
};

GT_STRUCT(Object_088714BC_C, 0x28) {
    GT_STRUCT_BEGIN(Object_088714BC_C, 0x28)
    GT_MEMBER(Object_088714BC_again, f4, 0x4);
};

GT_STRUCT(Object_08871568, 0x10) {
    GT_STRUCT_BEGIN(Object_08871568, 0x10)
    GT_MEMBER(Ptr<Object_08871568_C>, fC, 0xc);
};

GT_STRUCT(Object_08871568_record, 0x24) {
    GT_STRUCT_BEGIN(Object_08871568_record, 0x24)
    GT_MEMBER(float, start_value, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(float, target_value, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, current_value, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(u32, flags, 0x20);
};

GT_STRUCT(Object_08871568_C, 0x28) {
    GT_STRUCT_BEGIN(Object_08871568_C, 0x28)
    GT_MEMBER(Object_08871568_record, f4, 0x4);
};

GT_STRUCT(Object_088715D8, 0x10) {
    GT_STRUCT_BEGIN(Object_088715D8, 0x10)
    GT_MEMBER(Ptr<Object_088715D8_C>, base_owner, 0xc);
};

GT_STRUCT(Object_088715D8_base, 0x24) {
    GT_STRUCT_BEGIN(Object_088715D8_base, 0x24)
    GT_MEMBER(float, start_value, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(float, target_value, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, current_value, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
    GT_MEMBER(u32, flags, 0x20);
};

GT_STRUCT(Object_088715D8_C, 0x4c) {
    GT_STRUCT_BEGIN(Object_088715D8_C, 0x4c)
    GT_MEMBER(Object_088715D8_base, f28, 0x28);
};

GT_STRUCT(Object_08871614_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08871614_1, 0xc)
    GT_MEMBER(Ptr<Object_088B0AA0>, begin, 0x0);
    GT_MEMBER(Ptr<Object_088B0AA0>, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_08871A7C_rig_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08871A7C_rig_slot, 0x4)
    GT_MEMBER(Ptr<Object_08871A7C_rig>, rig, 0x0);
};

GT_STRUCT(Object_08871A7C, 0x10) {
    GT_STRUCT_BEGIN(Object_08871A7C, 0x10)
    GT_MEMBER(u32, parent_id, 0x4);
    GT_MEMBER(u32, owner_id, 0x8);
    GT_MEMBER(Object_08871A7C_rig_slot, rig_slot, 0xc);
};

GT_STRUCT(Object_08871A7C_first, 0x20) {
    GT_STRUCT_BEGIN(Object_08871A7C_first, 0x20)
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, distance_offset, 0x18);
    GT_MEMBER(float, f1C, 0x1c);
};

GT_STRUCT(Object_08871A7C_owner, 0x0) {
    GT_STRUCT_BEGIN(Object_08871A7C_owner, 0x0)
};

GT_STRUCT(Object_08871A7C_rig, 0x70) {
    GT_STRUCT_BEGIN(Object_08871A7C_rig, 0x70)
    GT_MEMBER(Object_08871A7C_first, first_params, 0x4);
    GT_MEMBER(u32, f48, 0x48);
    GT_MEMBER(u32, second_flags, 0x6c);
};

GT_STRUCT(Object_08872054_block, 0x24) {
    GT_STRUCT_BEGIN(Object_08872054_block, 0x24)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, exponent, 0x4);
    GT_MEMBER(float, start_value, 0x8);
    GT_MEMBER(float, target_value, 0x10);
    GT_MEMBER(float, lower_bound, 0x14);
    GT_MEMBER(float, current_value, 0x18);
    GT_MEMBER(float, upper_bound, 0x1c);
    GT_MEMBER(u32, flags, 0x20);
};

GT_STRUCT(Object_08872054, 0x104) {
    GT_STRUCT_BEGIN(Object_08872054, 0x104)
    GT_MEMBER(Object_08872054_block, easing, 0x24);
    GT_MEMBER(float, eye, 0x48);
    GT_MEMBER(float, target, 0x54);
    GT_MEMBER(float, up, 0x60);
    GT_MEMBER(float, angle, 0x6c);
    GT_MEMBER(float, depth, 0x70);
    GT_MEMBER(u8, pending, 0x74);
    GT_MEMBER(u32, f100, 0x100);
};

GT_STRUCT(Object_088721DC_pair_slot, 0x8) {
    GT_STRUCT_BEGIN(Object_088721DC_pair_slot, 0x8)
    GT_MEMBER(Ptr<Object_08872548>, pair, 0x0);
    GT_MEMBER(Ptr<u32>, vtable, 0x4);
};

GT_STRUCT(Object_08872150, 0x144) {
    GT_STRUCT_BEGIN(Object_08872150, 0x144)
    GT_MEMBER(Vector3, position, 0x0);
    GT_MEMBER(Object_08872548_1, vectors, 0xc);
    GT_MEMBER(Object_088721DC_pair_slot, pair_slot, 0x5c);
    GT_MEMBER(Object_0886AAA4_1, f64, 0x64);
    GT_MEMBER(Ptr<Object_08872150>, f78, 0x78);
    GT_MEMBER(u8, f7C, 0x7c);
    GT_MEMBER(float, f80, 0x80);
    GT_MEMBER(float, f84, 0x84);
    GT_MEMBER(u32, method_table, 0x90);
    GT_MEMBER(u32, first_string, 0x130);
    GT_MEMBER(u32, second_string, 0x134);
    GT_MEMBER(u8, f138, 0x138);
    GT_MEMBER(u32, f13C, 0x13c);
    GT_MEMBER(u8, f140, 0x140);
};

GT_STRUCT(Object_088721DC_first, 0x4) {
    GT_STRUCT_BEGIN(Object_088721DC_first, 0x4)
    GT_MEMBER(Ptr<Object_088721DC_methods>, method_table, 0x0);
};

GT_STRUCT(Object_088721DC_last, 0x4) {
    GT_STRUCT_BEGIN(Object_088721DC_last, 0x4)
    GT_MEMBER(Ptr<Object_088721DC_table>, f0, 0x0);
};

GT_STRUCT(Object_088721DC_methods, 0x2c) {
    GT_STRUCT_BEGIN(Object_088721DC_methods, 0x2c)
    GT_MEMBER(u32, callback, 0x28);
};

GT_STRUCT(Object_088721DC_table, 0x2c) {
    GT_STRUCT_BEGIN(Object_088721DC_table, 0x2c)
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_088723B8, 0x60) {
    GT_STRUCT_BEGIN(Object_088723B8, 0x60)
    GT_MEMBER(Ptr<Object_088723B8_block>, block, 0x5c);
};

GT_STRUCT(Object_088723B8_base, 0xc) {
    GT_STRUCT_BEGIN(Object_088723B8_base, 0xc)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, z, 0x8);
};

GT_STRUCT(Object_088723B8_block, 0x24) {
    GT_STRUCT_BEGIN(Object_088723B8_block, 0x24)
    GT_MEMBER(Object_088723B8_base, vector, 0x18);
};

GT_STRUCT(Object_088723DC, 0x60) {
    GT_STRUCT_BEGIN(Object_088723DC, 0x60)
    GT_MEMBER(Ptr<Object_088723DC_inner>, inner, 0x5c);
};

GT_STRUCT(Object_088723DC_inner, 0x14) {
    GT_STRUCT_BEGIN(Object_088723DC_inner, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_088723E8, 0x60) {
    GT_STRUCT_BEGIN(Object_088723E8, 0x60)
    GT_MEMBER(Ptr<Object_088723E8_5C>, f5C, 0x5c);
};

GT_STRUCT(Object_088723E8_5C, 0x0) {
    GT_STRUCT_BEGIN(Object_088723E8_5C, 0x0)
};

GT_STRUCT(Object_088723F4, 0x1ec) {
    GT_STRUCT_BEGIN(Object_088723F4, 0x1ec)
    GT_MEMBER(u32, enabled, 0x100);
    GT_MEMBER(u32, f104, 0x104);
    GT_MEMBER(Object_0886CBE8_1, f130, 0x130);
};

GT_STRUCT(Object_08872470, 0x60) {
    GT_STRUCT_BEGIN(Object_08872470, 0x60)
    GT_MEMBER(Ptr<Object_0886AF24>, f8, 0x8);
    GT_MEMBER(Ptr<Object_088723F4>, f5C, 0x5c);
};

GT_STRUCT(Object_08872514, 0x60) {
    GT_STRUCT_BEGIN(Object_08872514, 0x60)
    GT_MEMBER(Ptr<Object_08872514_first>, f5C, 0x5c);
};

GT_STRUCT(Object_08872514_first, 0x130) {
    GT_STRUCT_BEGIN(Object_08872514_first, 0x130)
    GT_MEMBER(u32, f110, 0x110);
    GT_MEMBER(u32, f114, 0x114);
    GT_MEMBER(u32, f118, 0x118);
    GT_MEMBER(u32, f11C, 0x11c);
    GT_MEMBER(u32, f120, 0x120);
    GT_MEMBER(u32, f124, 0x124);
    GT_MEMBER(u32, f128, 0x128);
    GT_MEMBER(u32, f12C, 0x12c);
};

GT_STRUCT(Object_088725E4_packet, 0x24) {
    GT_STRUCT_BEGIN(Object_088725E4_packet, 0x24)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(float, first_x, 0x10);
    GT_MEMBER(float, first_y, 0x14);
    GT_MEMBER(float, second_x, 0x18);
    GT_MEMBER(float, second_y, 0x1c);
    GT_MEMBER(u32, flags, 0x20);
};

GT_STRUCT(Object_08872548, 0x130) {
    GT_STRUCT_BEGIN(Object_08872548, 0x130)
    GT_MEMBER(Ptr<Object_088721DC_first>, f0, 0x0);
    GT_MEMBER(Ptr<Object_088721DC_last>, last, 0x4);
    GT_MEMBER(Object_0890AFC0, settings, 0x8);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(Object_088725E4_packet, packet, 0x24);
    GT_MEMBER(Vector3, f48, 0x48);
    GT_MEMBER(Vector3, f54, 0x54);
    GT_MEMBER(Vector3, f60, 0x60);
    GT_MEMBER(float, f6C, 0x6c);
    GT_MEMBER(float, f70, 0x70);
    GT_MEMBER(u8, f74, 0x74);
    GT_MEMBER(u32, options, 0x100);
    GT_MEMBER(Object_089F09EC_1, name, 0x104);
    GT_MEMBER(u32, f110, 0x110);
    GT_MEMBER(u32, f114, 0x114);
    GT_MEMBER(u32, f118, 0x118);
    GT_MEMBER(u32, f11C, 0x11c);
    GT_MEMBER(Object_08AF43D0_1, f120, 0x120);
};

GT_STRUCT(Object_08872548_table, 0x1c) {
    GT_STRUCT_BEGIN(Object_08872548_table, 0x1c)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, method, 0x18);
};

GT_STRUCT(Object_088725E4, 0x60) {
    GT_STRUCT_BEGIN(Object_088725E4, 0x60)
    GT_MEMBER(Object_08872548_1, state, 0xc);
    GT_MEMBER(Ptr<Object_08872548>, source, 0x5c);
};

GT_STRUCT(Object_088726B8, 0x0) {
    GT_STRUCT_BEGIN(Object_088726B8, 0x0)
};

GT_STRUCT(Object_088726B8_1, 0xc) {
    GT_STRUCT_BEGIN(Object_088726B8_1, 0xc)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, z, 0x8);
};

GT_STRUCT(Object_08872834, 0x104) {
    GT_STRUCT_BEGIN(Object_08872834, 0x104)
    GT_MEMBER(u8, f74, 0x74);
    GT_MEMBER(u32, f100, 0x100);
};

GT_STRUCT(Object_08872940_1, 0x60) {
    GT_STRUCT_BEGIN(Object_08872940_1, 0x60)
    GT_MEMBER(Ptr<Object_0886B920>, item_list, 0x8);
    GT_MEMBER(u32, frame_x, 0x20);
    GT_MEMBER(u32, frame_y, 0x24);
    GT_MEMBER(u32, frame_z, 0x28);
    GT_MEMBER(Ptr<Object_0886E9FC_vtable>, position_x, 0x2c);
    GT_MEMBER(u32, position_y, 0x30);
    GT_MEMBER(u32, position_z, 0x34);
    GT_MEMBER(Ptr<Object_08872940_1_5C>, kind_source, 0x5c);
};

GT_STRUCT(Object_08872940_1_5C, 0x1c) {
    GT_STRUCT_BEGIN(Object_08872940_1_5C, 0x1c)
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(float, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
};

GT_STRUCT(Object_08872AC8_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08872AC8_2, 0x4)
    GT_MEMBER(Ptr<Object_08872AC8_2_0>, f0, 0x0);
};

GT_STRUCT(Object_08872AC8_2_0, 0xb4) {
    GT_STRUCT_BEGIN(Object_08872AC8_2_0, 0xb4)
    GT_MEMBER(u32, fAC, 0xac);
    GT_MEMBER(u32, fB0, 0xb0);
};

GT_STRUCT(Object_08872E18, 0x60) {
    GT_STRUCT_BEGIN(Object_08872E18, 0x60)
    GT_MEMBER(u32, parent_id, 0x4);
    GT_MEMBER(u32, scale_id, 0x8);
    GT_MEMBER(Object_08872548_1, block, 0xc);
    GT_MEMBER(Ptr<Object_08872054>, member, 0x5c);
};

GT_STRUCT(Object_088737EC, 0x171c) {
    GT_STRUCT_BEGIN(Object_088737EC, 0x171c)
    GT_MEMBER(Ptr<Object_088737EC_result>, held_object, 0x0);
    GT_MEMBER(Ptr<Object_08873ADC_node>, counted_node, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_08B98FB8, first_record, 0xc);
    GT_MEMBER(Object_08B98FB8, second_record, 0x14);
    GT_MEMBER(Ptr<Object_0889A5BC_nested>, nested_owner, 0x20);
    GT_MEMBER(Ptr<Object_08873ADC_node>, f24, 0x24);
    GT_MEMBER(Object_08909D98, f28, 0x28);
    GT_MEMBER(Object_08909D98, container, 0x38);
    GT_MEMBER(Object_08909D98, f48, 0x48);
    GT_MEMBER(Object_08909D98, second_node, 0x60);
    GT_MEMBER(Object_08BACF7C_record, f78, 0x78);
    GT_MEMBER(Object_089F09EC_1, string, 0x188);
    GT_MEMBER(u32[72], flag_bits, 0x198);
    GT_MEMBER(Object_0888619C_halves[16], halves, 0x2b8);
    GT_MEMBER(u8, f3C8, 0x3c8);
    GT_MEMBER(u32, f3CC, 0x3cc);
    GT_MEMBER(Object_08B4B114_1, transform, 0x460);
    GT_MEMBER(Object_0889A5BC_list, list, 0x8e0);
    GT_MEMBER(u8, f8EC, 0x8ec);
    GT_MEMBER(float, seconds, 0xafc);
    GT_MEMBER(u32, clock, 0xb00);
    GT_MEMBER(Ptr<Object_08899D84>, painter, 0xb04);
    GT_MEMBER(u8, fB08, 0xb08);
    GT_MEMBER(u8, fB09, 0xb09);
    GT_MEMBER(Object_0889AD18, fB0C, 0xb0c);
    GT_MEMBER(Object_0889966C, fB14, 0xb14);
    GT_MEMBER(Object_08BACF7C_v1_b20, fB20, 0xb20);
    GT_MEMBER(Object_08BACB08, fB30, 0xb30);
    GT_MEMBER(Object_08BACB08, fB40, 0xb40);
    GT_MEMBER(Object_08BACF7C_a1, fB58, 0xb58);
    GT_MEMBER(Object_08BACF7C_a3, fB68, 0xb68);
    GT_MEMBER(Object_08BACF7C_t0, fB74, 0xb74);
    GT_MEMBER(u32, fB80, 0xb80);
    GT_MEMBER(Ptr<Object_08885F78_1>, fB84, 0xb84);
    GT_MEMBER(Ptr<Object_08899AB0_1>, source, 0xb88);
    GT_MEMBER(u32, first_cached_value, 0xb8c);
    GT_MEMBER(u32, second_cached_value, 0xb90);
    GT_MEMBER(Object_0889FBA0, rotation, 0xc08);
    GT_MEMBER(u32, f16E0, 0x16e0);
    GT_MEMBER(Ptr<Object_08AF8590>, active_node, 0x16e4);
    GT_MEMBER(float, f16E8, 0x16e8);
    GT_MEMBER(u32, f16EC, 0x16ec);
    GT_MEMBER(u32, handle, 0x16f0);
    GT_MEMBER(u32, f16F4, 0x16f4);
    GT_MEMBER(float, angle, 0x16f8);
    GT_MEMBER(float[4], wheel_angles, 0x16fc);
    GT_MEMBER(float[4], wheel_offsets, 0x170c);
};

GT_STRUCT(Object_088737EC_1018, 0x24) {
    GT_STRUCT_BEGIN(Object_088737EC_1018, 0x24)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_088737EC_1060, 0x24) {
    GT_STRUCT_BEGIN(Object_088737EC_1060, 0x24)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_088737EC_9C, 0xc) {
    GT_STRUCT_BEGIN(Object_088737EC_9C, 0xc)
    GT_MEMBER(float, f0, 0x0);
};

GT_STRUCT(Object_088737EC_DA8, 0xb8) {
    GT_STRUCT_BEGIN(Object_088737EC_DA8, 0xb8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(u8, f1C, 0x1c);
};

GT_STRUCT(Object_088737EC_methods, 0x30) {
    GT_STRUCT_BEGIN(Object_088737EC_methods, 0x30)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, method_pointer, 0x2c);
};

GT_STRUCT(Object_088737EC_result, 0x4) {
    GT_STRUCT_BEGIN(Object_088737EC_result, 0x4)
    GT_MEMBER(Ptr<Object_088737EC_methods>, method_table, 0x0);
};

GT_STRUCT(Object_088738F0, 0x10) {
    GT_STRUCT_BEGIN(Object_088738F0, 0x10)
    GT_MEMBER(Ptr<Object_088738F0_result>, inner, 0xc);
};

GT_STRUCT(Object_088738F0_result, 0x8) {
    GT_STRUCT_BEGIN(Object_088738F0_result, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088738FC, 0x18) {
    GT_STRUCT_BEGIN(Object_088738FC, 0x18)
    GT_MEMBER(u32, buffer, 0x4);
    GT_MEMBER(u32, busy, 0x8);
    GT_MEMBER(Ptr<Object_088738FC_table>, sized_table, 0xc);
    GT_MEMBER(Ptr<Object_088738FC_table>, entry_table, 0x14);
};

GT_STRUCT(Object_088738FC_entry, 0xc) {
    GT_STRUCT_BEGIN(Object_088738FC_entry, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088738FC_entry_v2, 0x30) {
    GT_STRUCT_BEGIN(Object_088738FC_entry_v2, 0x30)
    GT_MEMBER(Ptr<Object_088738FC_entry_v2_8>, f8, 0x8);
    GT_MEMBER(u8, f2C, 0x2c);
};

GT_STRUCT(Object_088738FC_entry_v2_8, 0x10) {
    GT_STRUCT_BEGIN(Object_088738FC_entry_v2_8, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088738FC_sized, 0x30) {
    GT_STRUCT_BEGIN(Object_088738FC_sized, 0x30)
    GT_MEMBER(Ptr<Object_088738FC_sized_8>, size_source, 0x8);
    GT_MEMBER(u8, has_size, 0x2c);
};

GT_STRUCT(Object_088738FC_sized_8, 0x14) {
    GT_STRUCT_BEGIN(Object_088738FC_sized_8, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_088738FC_source, 0x30) {
    GT_STRUCT_BEGIN(Object_088738FC_source, 0x30)
    GT_MEMBER(u32, buffer, 0x10);
    GT_MEMBER(u8, has_buffer, 0x2c);
};

GT_STRUCT(Object_088738FC_table_14, 0x8) {
    GT_STRUCT_BEGIN(Object_088738FC_table_14, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088738FC_table, 0x28) {
    GT_STRUCT_BEGIN(Object_088738FC_table, 0x28)
    GT_MEMBER(Object_088738FC_table_14[2], f14, 0x14);
    GT_MEMBER(u8, f25, 0x25);
};

GT_STRUCT(Object_08873ADC_node, 0x28) {
    GT_STRUCT_BEGIN(Object_08873ADC_node, 0x28)
    GT_MEMBER(Ptr<Object_08873ADC_node_0>, record, 0x0);
    GT_MEMBER(u32, index, 0x4);
    GT_MEMBER(u32, handle, 0x8);
    GT_MEMBER(Object_089F09EC_1, second_name, 0xc);
    GT_MEMBER(u32, flags, 0x24);
};

GT_STRUCT(Object_08873ADC_node_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08873ADC_node_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08873ADC_node_14, 0x8) {
    GT_STRUCT_BEGIN(Object_08873ADC_node_14, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08873EA0, 0x1c) {
    GT_STRUCT_BEGIN(Object_08873EA0, 0x1c)
    GT_MEMBER(Ptr<Object_08873EA0_block>, block, 0x10);
    GT_MEMBER(u32, block_id, 0x18);
};

GT_STRUCT(Object_08873EA0_block, 0x4) {
    GT_STRUCT_BEGIN(Object_08873EA0_block, 0x4)
    GT_MEMBER(Ptr<Object_08873EA0_table>, method_table, 0x0);
};

GT_STRUCT(Object_08873EA0_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08873EA0_table, 0x10)
    GT_MEMBER(u32, method_pointer, 0xc);
};

GT_STRUCT(Object_08873FA4, 0x1c) {
    GT_STRUCT_BEGIN(Object_08873FA4, 0x1c)
    GT_MEMBER(Ptr<Object_08873FA4_block>, block, 0x10);
    GT_MEMBER(u32, block_id, 0x18);
};

GT_STRUCT(Object_08873FA4_block, 0x4) {
    GT_STRUCT_BEGIN(Object_08873FA4_block, 0x4)
    GT_MEMBER(Ptr<Object_08873FA4_table>, method_table, 0x0);
};

GT_STRUCT(Object_08873FA4_table, 0x10) {
    GT_STRUCT_BEGIN(Object_08873FA4_table, 0x10)
    GT_MEMBER(u32, target, 0xc);
};

GT_STRUCT(Object_08874338_second_slot, 0x8) {
    GT_STRUCT_BEGIN(Object_08874338_second_slot, 0x8)
    GT_MEMBER(Ptr<Object_08B973D0>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B977DC>, second_block, 0x4);
};

GT_STRUCT(Object_08874338, 0x1c) {
    GT_STRUCT_BEGIN(Object_08874338, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Ptr<Object_08B97374>, fC, 0xc);
    GT_MEMBER(Ptr<Object_08B977B8>, first_block, 0x10);
    GT_MEMBER(Object_08874338_second_slot, second_slot, 0x14);
};

GT_STRUCT(Object_0887465C_s3, 0x8) {
    GT_STRUCT_BEGIN(Object_0887465C_s3, 0x8)
    GT_MEMBER(Ptr<Object_08B97374>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08B977B8>, first_node, 0x4);
};

GT_STRUCT(Object_0887465C, 0x1c) {
    GT_STRUCT_BEGIN(Object_0887465C, 0x1c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_0887465C_s3, first_holder, 0xc);
    GT_MEMBER(Ptr<Object_08B973D0>, f14, 0x14);
    GT_MEMBER(Ptr<Object_08B977DC>, second_node, 0x18);
};

GT_STRUCT(Object_08874820_new_block, 0xc) {
    GT_STRUCT_BEGIN(Object_08874820_new_block, 0xc)
    GT_MEMBER(u32, strong_count, 0x4);
    GT_MEMBER(u32, weak_count, 0x8);
};

GT_STRUCT(Object_08874820_new_holder_14, 0x8) {
    GT_STRUCT_BEGIN(Object_08874820_new_holder_14, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08874820_new_holder, 0x28) {
    GT_STRUCT_BEGIN(Object_08874820_new_holder, 0x28)
    GT_MEMBER(Object_08874820_new_holder_14[2], f14, 0x14);
    GT_MEMBER(u8, f25, 0x25);
    GT_MEMBER(u16, f26, 0x26);
};

GT_STRUCT(Object_08874C04, 0x1c) {
    GT_STRUCT_BEGIN(Object_08874C04, 0x1c)
    GT_MEMBER(Object_08B99268, member, 0x14);
};

GT_STRUCT(Object_08874C04_entry, 0x28) {
    GT_STRUCT_BEGIN(Object_08874C04_entry, 0x28)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_089F09EC_1, text, 0xc);
    GT_MEMBER(u32, flags, 0x24);
};

GT_STRUCT(Object_08874FC4, 0x10) {
    GT_STRUCT_BEGIN(Object_08874FC4, 0x10)
    GT_MEMBER(Ptr<Object_0886AF24>, f8, 0x8);
    GT_MEMBER(Ptr<Object_08874C04>, fC, 0xc);
};

GT_STRUCT(Object_08874FE8, 0x4) {
    GT_STRUCT_BEGIN(Object_08874FE8, 0x4)
    GT_MEMBER(Ptr<Object_088765D4>, created_object, 0x0);
};

GT_STRUCT(Object_08875108_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08875108_1, 0x4)
    GT_MEMBER(Ptr<Object_08875108_1_0>, method_table, 0x0);
};

GT_STRUCT(Object_08875108_1_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08875108_1_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0887BE64, 0x18) {
    GT_STRUCT_BEGIN(Object_0887BE64, 0x18)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(float[4], f4, 0x4);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08875138_pair, 0x8) {
    GT_STRUCT_BEGIN(Object_08875138_pair, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08875138_object, 0x860) {
    GT_STRUCT_BEGIN(Object_08875138_object, 0x860)
    GT_MEMBER(Object_08AD0700, f10, 0x10);
    GT_MEMBER(Object_0887BE64, f814, 0x814);
    GT_MEMBER(Object_08875138_pair, f858, 0x858);
};

GT_STRUCT(Object_08875234, 0x4) {
    GT_STRUCT_BEGIN(Object_08875234, 0x4)
    GT_MEMBER(Ptr<Object_08875234_object>, f0, 0x0);
};

GT_STRUCT(Object_08875234_pair, 0x8) {
    GT_STRUCT_BEGIN(Object_08875234_pair, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08875234_object, 0x860) {
    GT_STRUCT_BEGIN(Object_08875234_object, 0x860)
    GT_MEMBER(Object_08AD0700, f10, 0x10);
    GT_MEMBER(Object_0887BE64, f814, 0x814);
    GT_MEMBER(Object_08875234_pair, f858, 0x858);
};

GT_STRUCT(Object_08875330_result, 0x14) {
    GT_STRUCT_BEGIN(Object_08875330_result, 0x14)
    GT_MEMBER(u32, name, 0x0);
    GT_MEMBER(u32, target, 0x4);
    GT_MEMBER(u32, encoded, 0x8);
};

GT_STRUCT(Object_08875418, 0x4) {
    GT_STRUCT_BEGIN(Object_08875418, 0x4)
    GT_MEMBER(u32, target, 0x0);
};

GT_STRUCT(Object_0887F458_member, 0x8) {
    GT_STRUCT_BEGIN(Object_0887F458_member, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<Object_0887F458_inner>, inner, 0x4);
};

GT_STRUCT(Object_08875418_1, 0x7c) {
    GT_STRUCT_BEGIN(Object_08875418_1, 0x7c)
    GT_MEMBER(Ptr<Object_08BA5388>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08BA53E8>, f4, 0x4);
    GT_MEMBER(Ptr<Object_0886AF24>, f1C, 0x1c);
    GT_MEMBER(u8, is_enabled, 0x20);
    GT_MEMBER(Object_0887C5A4, f64, 0x64);
    GT_MEMBER(u32, secondary_method_table, 0x70);
    GT_MEMBER(Object_0887F458_member, member_holder, 0x74);
};

GT_STRUCT(Object_08875418_object, 0x14) {
    GT_STRUCT_BEGIN(Object_08875418_object, 0x14)
    GT_MEMBER(u32, flags, 0xc);
    GT_MEMBER(u32, options, 0x10);
};

GT_STRUCT(Object_08875514, 0x0) {
    GT_STRUCT_BEGIN(Object_08875514, 0x0)
};

GT_STRUCT(Object_0887551C, 0x0) {
    GT_STRUCT_BEGIN(Object_0887551C, 0x0)
};

GT_STRUCT(Object_08875524, 0x4) {
    GT_STRUCT_BEGIN(Object_08875524, 0x4)
    GT_MEMBER(Ptr<Object_0886AF24>, owner, 0x0);
};

GT_STRUCT(Object_088755E4_2, 0x10) {
    GT_STRUCT_BEGIN(Object_088755E4_2, 0x10)
    GT_MEMBER(Ptr<Object_08AB8430_result>, cursor, 0x4);
    GT_MEMBER(u32, count, 0x8);
    GT_MEMBER(u8, fC, 0xc);
};

GT_STRUCT(Object_088756C8, 0x34) {
    GT_STRUCT_BEGIN(Object_088756C8, 0x34)
    GT_MEMBER(Ptr<Object_088756C8_kept_v1>, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, flags, 0x24);
    GT_MEMBER(u32, f30, 0x30);
};

GT_STRUCT(Object_088756C8_answer_2, 0x0) {
    GT_STRUCT_BEGIN(Object_088756C8_answer_2, 0x0)
};

GT_STRUCT(Object_088756C8_kept_v1, 0x8) {
    GT_STRUCT_BEGIN(Object_088756C8_kept_v1, 0x8)
    GT_MEMBER(u32, method, 0x4);
};

GT_STRUCT(Object_088756F0, 0x4) {
    GT_STRUCT_BEGIN(Object_088756F0, 0x4)
    GT_MEMBER(Ptr<Object_0886AF24>, owner, 0x0);
};

GT_STRUCT(Object_08875870, 0x4) {
    GT_STRUCT_BEGIN(Object_08875870, 0x4)
    GT_MEMBER(Ptr<Object_0886AF30>, f0, 0x0);
};

GT_STRUCT(Object_08875878, 0x4) {
    GT_STRUCT_BEGIN(Object_08875878, 0x4)
    GT_MEMBER(Ptr<Object_0886AF24>, bound_object, 0x0);
};

GT_STRUCT(Object_088758C0_slot, 0x8) {
    GT_STRUCT_BEGIN(Object_088758C0_slot, 0x8)
    GT_MEMBER(Ptr<Object_088758C0_entry>, entry, 0x4);
};

GT_STRUCT(Object_088758C0_18, 0x8) {
    GT_STRUCT_BEGIN(Object_088758C0_18, 0x8)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088758C0, 0x34) {
    GT_STRUCT_BEGIN(Object_088758C0, 0x34)
    GT_MEMBER(Object_088758C0_slot[1], slots, 0x10);
    GT_MEMBER(Object_088758C0_18[1], f18, 0x18);
    GT_MEMBER(u32, flags, 0x24);
    GT_MEMBER(Ptr<Object_088758C0_start>, start, 0x28);
    GT_MEMBER(u32, end, 0x2c);
    GT_MEMBER(Ptr<u8>, f30, 0x30);
};

GT_STRUCT(Object_088758C0_entry, 0xc) {
    GT_STRUCT_BEGIN(Object_088758C0_entry, 0xc)
    GT_MEMBER(u32, length, 0x4);
    GT_MEMBER(Ptr<Object_088758C0_start>, start, 0x8);
};

GT_STRUCT(Object_088758C0_start, 0x1) {
    GT_STRUCT_BEGIN(Object_088758C0_start, 0x1)
    GT_MEMBER(s8, f0, 0x0);
};

GT_STRUCT(Object_088758FC, 0x4) {
    GT_STRUCT_BEGIN(Object_088758FC, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08875F1C_entries, 0xc) {
    GT_STRUCT_BEGIN(Object_08875F1C_entries, 0xc)
    GT_MEMBER(u32, count, 0x0);
    GT_MEMBER(Object_08B9A258, f4, 0x4);
};

GT_STRUCT(Object_08875974, 0x838) {
    GT_STRUCT_BEGIN(Object_08875974, 0x838)
    GT_MEMBER(Ptr<Object_0886AF24>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08875108_1>, f4, 0x4);
    GT_MEMBER(Object_08875F1C_entries, entries, 0x82c);
};

GT_STRUCT(Object_088759BC, 0x2c) {
    GT_STRUCT_BEGIN(Object_088759BC, 0x2c)
    GT_MEMBER(Ptr<Object_08B995D0_answer>, method_table, 0x0);
    GT_MEMBER(u32, offset, 0x4);
    GT_MEMBER(Ptr<s8>, buffer, 0x8);
    GT_MEMBER(Ptr<Object_08B99ED0_block>, block, 0xc);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08875A18, 0x4) {
    GT_STRUCT_BEGIN(Object_08875A18, 0x4)
    GT_MEMBER(u32, owner_id, 0x0);
};

GT_STRUCT(Object_08875AD8_adjusted, 0x4) {
    GT_STRUCT_BEGIN(Object_08875AD8_adjusted, 0x4)
    GT_MEMBER(u32, table, 0x0);
};

GT_STRUCT(Object_08875CD0_source, 0x8) {
    GT_STRUCT_BEGIN(Object_08875CD0_source, 0x8)
    GT_MEMBER(Ptr<Object_08B6197C_1>, script, 0x4);
};

GT_STRUCT(Object_08875DB0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08875DB0_1, 0x4)
    GT_MEMBER(Ptr<Object_088758C0>, f0, 0x0);
};

GT_STRUCT(Object_08875F1C_link, 0x1c) {
    GT_STRUCT_BEGIN(Object_08875F1C_link, 0x1c)
    GT_MEMBER(u32, flags, 0x18);
};

GT_STRUCT(Object_08875F1C_other, 0x1c) {
    GT_STRUCT_BEGIN(Object_08875F1C_other, 0x1c)
    GT_MEMBER(u32, flags, 0x18);
};

GT_STRUCT(Object_088763E8_4, 0x8) {
    GT_STRUCT_BEGIN(Object_088763E8_4, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_088763E8, 0x2c) {
    GT_STRUCT_BEGIN(Object_088763E8, 0x2c)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_088763E8_4[5], f4, 0x4);
};

GT_STRUCT(Object_088763E8_held, 0xc) {
    GT_STRUCT_BEGIN(Object_088763E8_held, 0xc)
    GT_MEMBER(Ptr<Object_088763E8_held_0>, method_table, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_088763E8_held_0, 0x10) {
    GT_STRUCT_BEGIN(Object_088763E8_held_0, 0x10)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_088763E8_slot, 0x8) {
    GT_STRUCT_BEGIN(Object_088763E8_slot, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, held, 0x4);
};

GT_STRUCT(Object_088765D4, 0x858) {
    GT_STRUCT_BEGIN(Object_088765D4, 0x858)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_08AD07B8, members, 0x10);
    GT_MEMBER(Object_08AD04AC, settings, 0x3e0);
    GT_MEMBER(Object_0887BE64, f814, 0x814);
    GT_MEMBER(Object_088763E8, shared_entries, 0x82c);
};

GT_STRUCT(Object_0887661C, 0x858) {
    GT_STRUCT_BEGIN(Object_0887661C, 0x858)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_08AD07B8, members, 0x10);
    GT_MEMBER(Object_08AD04AC, settings, 0x3e0);
    GT_MEMBER(Object_0887BE64, f814, 0x814);
    GT_MEMBER(Object_088763E8, shared_entries, 0x82c);
};

GT_STRUCT(Object_08876664_pair_value, 0x8) {
    GT_STRUCT_BEGIN(Object_08876664_pair_value, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, control, 0x4);
};

GT_STRUCT(Object_08876664, 0xc) {
    GT_STRUCT_BEGIN(Object_08876664, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_08876664_pair_value, pair_values, 0x4);
};

GT_STRUCT(Object_08876664_old_control, 0x0) {
    GT_STRUCT_BEGIN(Object_08876664_old_control, 0x0)
};

GT_STRUCT(Object_08876850_first_target, 0x3c) {
    GT_STRUCT_BEGIN(Object_08876850_first_target, 0x3c)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_089F09EC_1, text, 0xc);
    GT_MEMBER(u32, flags, 0x24);
    GT_MEMBER(Object_089F09EC_1, f30, 0x30);
};

GT_STRUCT(Object_08876850_object, 0x28) {
    GT_STRUCT_BEGIN(Object_08876850_object, 0x28)
    GT_MEMBER(u16, flags, 0x26);
};

GT_STRUCT(Object_08876B84, 0x4) {
    GT_STRUCT_BEGIN(Object_08876B84, 0x4)
    GT_MEMBER(Ptr<Object_0886B1A0>, f0, 0x0);
};

GT_STRUCT(Object_08876B8C, 0x4) {
    GT_STRUCT_BEGIN(Object_08876B8C, 0x4)
    GT_MEMBER(u32, target_id, 0x0);
};

GT_STRUCT(Object_08876BAC, 0x4) {
    GT_STRUCT_BEGIN(Object_08876BAC, 0x4)
    GT_MEMBER(Ptr<Object_0886AF24>, bound_argument, 0x0);
};

GT_STRUCT(Object_08876C7C, 0x4) {
    GT_STRUCT_BEGIN(Object_08876C7C, 0x4)
    GT_MEMBER(Ptr<Object_0886B130>, target, 0x0);
};

GT_STRUCT(Object_08876D70, 0x4) {
    GT_STRUCT_BEGIN(Object_08876D70, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08876E04_item, 0x48) {
    GT_STRUCT_BEGIN(Object_08876E04_item, 0x48)
    GT_MEMBER(float, f44, 0x44);
};

GT_STRUCT(Object_088771CC_found, 0x1c) {
    GT_STRUCT_BEGIN(Object_088771CC_found, 0x1c)
    GT_MEMBER(Object_08AF4470, fC, 0xc);
};

GT_STRUCT(Object_08877290_found, 0x18) {
    GT_STRUCT_BEGIN(Object_08877290_found, 0x18)
    GT_MEMBER(Object_08AF4468, fC, 0xc);
};

GT_STRUCT(Object_08877354_found, 0x14) {
    GT_STRUCT_BEGIN(Object_08877354_found, 0x14)
    GT_MEMBER(Object_08AF4458, field_of_view, 0xc);
};

GT_STRUCT(Object_08877418_object, 0x44) {
    GT_STRUCT_BEGIN(Object_08877418_object, 0x44)
    GT_MEMBER(Object_08AF43EC, up_vector, 0xc);
};

GT_STRUCT(Object_088774D8_object, 0x5c) {
    GT_STRUCT_BEGIN(Object_088774D8_object, 0x5c)
    GT_MEMBER(Object_08872548_1, forward_vector, 0xc);
};

GT_STRUCT(Object_08877598_object, 0x2c) {
    GT_STRUCT_BEGIN(Object_08877598_object, 0x2c)
    GT_MEMBER(Object_08AF43B4, position, 0xc);
};

GT_STRUCT(Object_08877658_entry, 0x0) {
    GT_STRUCT_BEGIN(Object_08877658_entry, 0x0)
};

GT_STRUCT(Object_08877964, 0x4) {
    GT_STRUCT_BEGIN(Object_08877964, 0x4)
    GT_MEMBER(u32, target, 0x0);
};

GT_STRUCT(Object_08877B68, 0x4) {
    GT_STRUCT_BEGIN(Object_08877B68, 0x4)
    GT_MEMBER(u32, owner_id, 0x0);
};

GT_STRUCT(Object_0887CCA8, 0x8) {
    GT_STRUCT_BEGIN(Object_0887CCA8, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08877B68_owner, 0xc) {
    GT_STRUCT_BEGIN(Object_08877B68_owner, 0xc)
    GT_MEMBER(Object_0887CCA8, float_values, 0x4);
};

GT_STRUCT(Object_08877CCC, 0x4) {
    GT_STRUCT_BEGIN(Object_08877CCC, 0x4)
    GT_MEMBER(u32, answer_id, 0x0);
};

GT_STRUCT(Object_0887CB3C, 0x8) {
    GT_STRUCT_BEGIN(Object_0887CB3C, 0x8)
    GT_MEMBER(Ptr<Object_0887CB3C_answer>, answer, 0x4);
};

GT_STRUCT(Object_08877CCC_answer, 0xc) {
    GT_STRUCT_BEGIN(Object_08877CCC_answer, 0xc)
    GT_MEMBER(Object_0887CB3C, f4, 0x4);
};

GT_STRUCT(Object_08877D64, 0x4) {
    GT_STRUCT_BEGIN(Object_08877D64, 0x4)
    GT_MEMBER(u32, target_id, 0x0);
};

GT_STRUCT(Object_0887CAF0, 0x8) {
    GT_STRUCT_BEGIN(Object_0887CAF0, 0x8)
    GT_MEMBER(Ptr<Object_0887CAF0_4>, base, 0x4);
};

GT_STRUCT(Object_08877D64_object, 0xc) {
    GT_STRUCT_BEGIN(Object_08877D64_object, 0xc)
    GT_MEMBER(Object_0887CAF0, first_vector, 0x4);
};

GT_STRUCT(Object_08877E28, 0x4) {
    GT_STRUCT_BEGIN(Object_08877E28, 0x4)
    GT_MEMBER(u32, target_id, 0x0);
};

GT_STRUCT(Object_0887CAC8, 0x8) {
    GT_STRUCT_BEGIN(Object_0887CAC8, 0x8)
    GT_MEMBER(Ptr<Object_0887CAC8_4>, base, 0x4);
};

GT_STRUCT(Object_08877E28_object, 0xc) {
    GT_STRUCT_BEGIN(Object_08877E28_object, 0xc)
    GT_MEMBER(Object_0887CAC8, third_vector, 0x4);
};

GT_STRUCT(Object_08877EEC, 0x4) {
    GT_STRUCT_BEGIN(Object_08877EEC, 0x4)
    GT_MEMBER(u32, target_id, 0x0);
};

GT_STRUCT(Object_0887CAA0, 0x8) {
    GT_STRUCT_BEGIN(Object_0887CAA0, 0x8)
    GT_MEMBER(Ptr<Object_0887CAA0_4>, base, 0x4);
};

GT_STRUCT(Object_08877EEC_object, 0xc) {
    GT_STRUCT_BEGIN(Object_08877EEC_object, 0xc)
    GT_MEMBER(Object_0887CAA0, second_vector, 0x4);
};

GT_STRUCT(Object_08877FB0, 0x4) {
    GT_STRUCT_BEGIN(Object_08877FB0, 0x4)
    GT_MEMBER(u32, target, 0x0);
};

GT_STRUCT(Object_0887CA78, 0x8) {
    GT_STRUCT_BEGIN(Object_0887CA78, 0x8)
    GT_MEMBER(Ptr<Object_0887CA78_4>, f4, 0x4);
};

GT_STRUCT(Object_08877FB0_found, 0xc) {
    GT_STRUCT_BEGIN(Object_08877FB0_found, 0xc)
    GT_MEMBER(Object_0887CA78, direction, 0x4);
};

GT_STRUCT(Object_088781B4, 0x4) {
    GT_STRUCT_BEGIN(Object_088781B4, 0x4)
    GT_MEMBER(u32, target, 0x0);
};

GT_STRUCT(Object_08878248, 0x4) {
    GT_STRUCT_BEGIN(Object_08878248, 0x4)
    GT_MEMBER(u32, head_id, 0x0);
};

GT_STRUCT(Object_0887CB18, 0x8) {
    GT_STRUCT_BEGIN(Object_0887CB18, 0x8)
    GT_MEMBER(Ptr<Object_0887CB18_block>, block, 0x4);
};

GT_STRUCT(Object_08878248_head, 0xc) {
    GT_STRUCT_BEGIN(Object_08878248_head, 0xc)
    GT_MEMBER(Object_0887CB18, vector, 0x4);
};

GT_STRUCT(Object_088783D4, 0x4) {
    GT_STRUCT_BEGIN(Object_088783D4, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_088787F4, 0x4) {
    GT_STRUCT_BEGIN(Object_088787F4, 0x4)
    GT_MEMBER(Ptr<Object_0886CB54>, key_value_store, 0x0);
};

GT_STRUCT(Object_088788A4, 0x4) {
    GT_STRUCT_BEGIN(Object_088788A4, 0x4)
    GT_MEMBER(Ptr<Object_0886C44C>, string_entries, 0x0);
};

GT_STRUCT(Object_08878B68, 0x4) {
    GT_STRUCT_BEGIN(Object_08878B68, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08878C78, 0x4) {
    GT_STRUCT_BEGIN(Object_08878C78, 0x4)
    GT_MEMBER(Ptr<Object_0886B0EC>, f0, 0x0);
};

GT_STRUCT(Object_08878EEC, 0x4) {
    GT_STRUCT_BEGIN(Object_08878EEC, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08879190, 0x4) {
    GT_STRUCT_BEGIN(Object_08879190, 0x4)
    GT_MEMBER(u32, object_id, 0x0);
};

GT_STRUCT(Object_08879B00, 0x4) {
    GT_STRUCT_BEGIN(Object_08879B00, 0x4)
    GT_MEMBER(Ptr<Object_0886AF24>, f0, 0x0);
};

GT_STRUCT(Object_08879CB8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08879CB8_object, 0x4)
    GT_MEMBER(Ptr<Object_08879CB8_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08879CB8_object_0, 0xc) {
    GT_STRUCT_BEGIN(Object_08879CB8_object_0, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08879FC8, 0x4) {
    GT_STRUCT_BEGIN(Object_08879FC8, 0x4)
    GT_MEMBER(u32, match_id, 0x0);
};

GT_STRUCT(Object_0887A28C, 0x4) {
    GT_STRUCT_BEGIN(Object_0887A28C, 0x4)
    GT_MEMBER(Ptr<Object_0886AF24>, owner, 0x0);
};

GT_STRUCT(Object_0887A28C_part, 0x14) {
    GT_STRUCT_BEGIN(Object_0887A28C_part, 0x14)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, flags, 0x10);
};

GT_STRUCT(Object_0887A518, 0x4) {
    GT_STRUCT_BEGIN(Object_0887A518, 0x4)
    GT_MEMBER(Ptr<Object_0886AF24>, source, 0x0);
};

GT_STRUCT(Object_0887AE54_first, 0xc) {
    GT_STRUCT_BEGIN(Object_0887AE54_first, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0887AE54_second, 0xc) {
    GT_STRUCT_BEGIN(Object_0887AE54_second, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0887AA74_60, 0x38) {
    GT_STRUCT_BEGIN(Object_0887AA74_60, 0x38)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0887AA74, 0x5a4) {
    GT_STRUCT_BEGIN(Object_0887AA74, 0x5a4)
    GT_MEMBER(Object_0887AE54_first, fC, 0xc);
    GT_MEMBER(Object_0887AE54_second, f18, 0x18);
    GT_MEMBER(u32[1], bitmap, 0x28);
    GT_MEMBER(Object_0887AA74_60[23], slot_objects, 0x60);
    GT_MEMBER(Object_08B8ED98, entry_table_end, 0x56c);
};

GT_STRUCT(Object_0887AAB4_object, 0x0) {
    GT_STRUCT_BEGIN(Object_0887AAB4_object, 0x0)
};

GT_STRUCT(Object_0887ACDC_entry, 0x20) {
    GT_STRUCT_BEGIN(Object_0887ACDC_entry, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_0887ADE4_object, 0x4) {
    GT_STRUCT_BEGIN(Object_0887ADE4_object, 0x4)
    GT_MEMBER(Ptr<Object_0887ADE4_table>, table, 0x0);
};

GT_STRUCT(Object_0887ADE4_table, 0xc) {
    GT_STRUCT_BEGIN(Object_0887ADE4_table, 0xc)
    GT_MEMBER(u32, method, 0x8);
};

GT_STRUCT(Object_0887B980_slot_assign_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_0887B980_slot_assign_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0887B060, 0x38) {
    GT_STRUCT_BEGIN(Object_0887B060, 0x38)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Object_0887B980_slot_assign_slot, first_slot, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_0887B980_slot_assign_slot, second_slot, 0xc);
    GT_MEMBER(Object_08B9A958, pair_holder, 0x10);
    GT_MEMBER(u32, source, 0x2c);
    GT_MEMBER(u32, second_source, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_0887B1F4_child, 0x4) {
    GT_STRUCT_BEGIN(Object_0887B1F4_child, 0x4)
    GT_MEMBER(Ptr<Object_0887B1F4_table>, table, 0x0);
};

GT_STRUCT(Object_0887B1F4_table, 0xd4) {
    GT_STRUCT_BEGIN(Object_0887B1F4_table, 0xd4)
    GT_MEMBER(u32, fD0, 0xd0);
};

GT_STRUCT(Object_0887B1F4_table_v2, 0x8c) {
    GT_STRUCT_BEGIN(Object_0887B1F4_table_v2, 0x8c)
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, run_race_frame, 0x14);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, race_entry_setup, 0x30);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
    GT_MEMBER(u32, slot_speed_setup, 0x44);
    GT_MEMBER(u32, f54, 0x54);
    GT_MEMBER(u32, method, 0x60);
    GT_MEMBER(u32, f68, 0x68);
    GT_MEMBER(u32, slot, 0x70);
    GT_MEMBER(u32, f88, 0x88);
};

GT_STRUCT(Object_0887B40C_address, 0x4) {
    GT_STRUCT_BEGIN(Object_0887B40C_address, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0887B40C_address_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_0887B40C_address_v2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0887B40C_first_block, 0x8) {
    GT_STRUCT_BEGIN(Object_0887B40C_first_block, 0x8)
    GT_MEMBER(Object_0887B40C_address, position_entry, 0x4);
};

GT_STRUCT(Object_0887B40C_second_block, 0x8) {
    GT_STRUCT_BEGIN(Object_0887B40C_second_block, 0x8)
    GT_MEMBER(Object_0887B40C_address_v2, position_entry, 0x4);
};

GT_STRUCT(Object_0887B740_element, 0x64) {
    GT_STRUCT_BEGIN(Object_0887B740_element, 0x64)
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
    GT_MEMBER(Object_0887B060, position_entry, 0x2c);
};

GT_STRUCT(Object_0887BCCC, 0x8) {
    GT_STRUCT_BEGIN(Object_0887BCCC, 0x8)
    GT_MEMBER(Ptr<Object_0887AA74>, f4, 0x4);
};

GT_STRUCT(Object_0887BCD4_result, 0xc) {
    GT_STRUCT_BEGIN(Object_0887BCD4_result, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0887BCD4_second, 0xc) {
    GT_STRUCT_BEGIN(Object_0887BCD4_second, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0887BCD4_entry, 0x38) {
    GT_STRUCT_BEGIN(Object_0887BCD4_entry, 0x38)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(Object_08B9AB4C, f10, 0x10);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
};

GT_STRUCT(Object_0887BCD4, 0x64) {
    GT_STRUCT_BEGIN(Object_0887BCD4, 0x64)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_0887BCD4_result, fC, 0xc);
    GT_MEMBER(Object_0887BCD4_second, f18, 0x18);
    GT_MEMBER(u32, flags, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(Object_0887BCD4_entry, entries, 0x2c);
};

GT_STRUCT(Object_0887BDBC_table, 0x26) {
    GT_STRUCT_BEGIN(Object_0887BDBC_table, 0x26)
    GT_MEMBER(u16, f0, 0x0);
    GT_MEMBER(u16, f2, 0x2);
    GT_MEMBER(u16, f4, 0x4);
    GT_MEMBER(u16, f6, 0x6);
    GT_MEMBER(u16, f8, 0x8);
    GT_MEMBER(u16, fA, 0xa);
    GT_MEMBER(u16, fC, 0xc);
    GT_MEMBER(u16, fE, 0xe);
    GT_MEMBER(u16, f10, 0x10);
    GT_MEMBER(u16, f12, 0x12);
    GT_MEMBER(u16, f14, 0x14);
    GT_MEMBER(u16, f16, 0x16);
    GT_MEMBER(u16, f18, 0x18);
    GT_MEMBER(u16, f1A, 0x1a);
    GT_MEMBER(u16, f1C, 0x1c);
    GT_MEMBER(u16, f1E, 0x1e);
    GT_MEMBER(u16, f20, 0x20);
    GT_MEMBER(u16, f22, 0x22);
    GT_MEMBER(u16, f24, 0x24);
};

GT_STRUCT(Object_0887BEF4, 0x18) {
    GT_STRUCT_BEGIN(Object_0887BEF4, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_0887BEFC, 0x14) {
    GT_STRUCT_BEGIN(Object_0887BEFC, 0x14)
    GT_MEMBER(u32[4], floats, 0x4);
};

GT_STRUCT(Object_0887BFCC, 0x44) {
    GT_STRUCT_BEGIN(Object_0887BFCC, 0x44)
    GT_MEMBER(u32[6], f0, 0x0);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f20, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32, f28, 0x28);
    GT_MEMBER(u32, f2C, 0x2c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, f34, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(u32, f40, 0x40);
};

GT_STRUCT(Object_0887C048, 0x1c) {
    GT_STRUCT_BEGIN(Object_0887C048, 0x1c)
    GT_MEMBER(u32, flags, 0x18);
};

GT_STRUCT(Object_0887C060, 0x20) {
    GT_STRUCT_BEGIN(Object_0887C060, 0x20)
    GT_MEMBER(u32, flags, 0x1c);
};

GT_STRUCT(Object_0887C078, 0x24) {
    GT_STRUCT_BEGIN(Object_0887C078, 0x24)
    GT_MEMBER(u32, flags, 0x20);
};

GT_STRUCT(Object_0887C090, 0x28) {
    GT_STRUCT_BEGIN(Object_0887C090, 0x28)
    GT_MEMBER(u32, flags, 0x24);
};

GT_STRUCT(Object_0887C0A8_address, 0x4) {
    GT_STRUCT_BEGIN(Object_0887C0A8_address, 0x4)
    GT_MEMBER(u32, counter, 0x0);
};

GT_STRUCT(Object_0887C0A8, 0x38) {
    GT_STRUCT_BEGIN(Object_0887C0A8, 0x38)
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
    GT_MEMBER(float[2], f10, 0x10);
    GT_MEMBER(u32, previous_flags, 0x18);
    GT_MEMBER(u32, shared_flags, 0x1c);
    GT_MEMBER(u32, changed_flags, 0x20);
    GT_MEMBER(u32, f24, 0x24);
    GT_MEMBER(u32[3], f28, 0x28);
    GT_MEMBER(Object_0887C0A8_address[1], bit_counters, 0x34);
};

GT_STRUCT(Object_0887C0A8_1, 0x64) {
    GT_STRUCT_BEGIN(Object_0887C0A8_1, 0x64)
    GT_MEMBER(Ptr<Object_0887C0A8_1_60>, table_source, 0x60);
};

GT_STRUCT(Object_0887C0A8_1_60, 0xf8) {
    GT_STRUCT_BEGIN(Object_0887C0A8_1_60, 0xf8)
    GT_MEMBER(u32, fF0, 0xf0);
    GT_MEMBER(u32, fF4, 0xf4);
};

GT_STRUCT(Object_0887C6AC_slot, 0xc) {
    GT_STRUCT_BEGIN(Object_0887C6AC_slot, 0xc)
    GT_MEMBER(Object_08AC26A4, f8, 0x8);
};

GT_STRUCT(Object_0887C2BC_124, 0xc) {
    GT_STRUCT_BEGIN(Object_0887C2BC_124, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0887C2BC, 0x368) {
    GT_STRUCT_BEGIN(Object_0887C2BC, 0x368)
    GT_MEMBER(Ptr<Object_08854CAC>, owner, 0x0);
    GT_MEMBER(Object_0887C6AC_slot, f4, 0x4);
    GT_MEMBER(Object_0887C2BC_124[48], entries, 0x124);
    GT_MEMBER(u16, value_count, 0x364);
    GT_MEMBER(u16, object_count, 0x366);
};

GT_STRUCT(Object_0887C2BC_C, 0xc) {
    GT_STRUCT_BEGIN(Object_0887C2BC_C, 0xc)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_0887C2F8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0887C2F8_1, 0x4)
    GT_MEMBER(Ptr<Object_0887C2F8_1_0>, f0, 0x0);
};

GT_STRUCT(Object_0887C2F8_1_0, 0x14) {
    GT_STRUCT_BEGIN(Object_0887C2F8_1_0, 0x14)
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_0887C3AC_124, 0xc) {
    GT_STRUCT_BEGIN(Object_0887C3AC_124, 0xc)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0887C3AC, 0x368) {
    GT_STRUCT_BEGIN(Object_0887C3AC, 0x368)
    GT_MEMBER(Ptr<Object_0887C3AC_owner>, owner, 0x0);
    GT_MEMBER(Object_0887C3AC_124[48], f124, 0x124);
    GT_MEMBER(s16, entry_count, 0x364);
    GT_MEMBER(s16, span_count, 0x366);
};

GT_STRUCT(Object_0887C3AC_owner, 0x4) {
    GT_STRUCT_BEGIN(Object_0887C3AC_owner, 0x4)
    GT_MEMBER(Ptr<Object_0887C3AC_owner_0>, f0, 0x0);
};

GT_STRUCT(Object_0887C3AC_owner_0, 0x24) {
    GT_STRUCT_BEGIN(Object_0887C3AC_owner_0, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_0887C5AC_vtable, 0x2c) {
    GT_STRUCT_BEGIN(Object_0887C5AC_vtable, 0x2c)
    GT_MEMBER(u32, virtual_method, 0xc);
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_0887C6AC_slot_v2, 0xc) {
    GT_STRUCT_BEGIN(Object_0887C6AC_slot_v2, 0xc)
    GT_MEMBER(Object_08AC26A4, f8, 0x8);
};

GT_STRUCT(Object_0887C894, 0x400) {
    GT_STRUCT_BEGIN(Object_0887C894, 0x400)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(float, near_depth, 0x4);
    GT_MEMBER(float, power, 0x8);
    GT_MEMBER(float, far_depth, 0xc);
    GT_MEMBER(float, mesh_ambient, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(float, f20, 0x20);
    GT_MEMBER(float, f24, 0x24);
    GT_MEMBER(float, f28, 0x28);
    GT_MEMBER(float, fog_start, 0x30);
    GT_MEMBER(float, fog_end, 0x34);
    GT_MEMBER(float, f38, 0x38);
    GT_MEMBER(Object_0890E41C_s0, part, 0x3c);
    GT_MEMBER(float, f3DC, 0x3dc);
    GT_MEMBER(float, f3E0, 0x3e0);
    GT_MEMBER(float, f3E4, 0x3e4);
    GT_MEMBER(float, f3E8, 0x3e8);
    GT_MEMBER(float, f3EC, 0x3ec);
    GT_MEMBER(float, f3F0, 0x3f0);
    GT_MEMBER(float, f3F4, 0x3f4);
    GT_MEMBER(u8, f3F8, 0x3f8);
    GT_MEMBER(u32, f3FC, 0x3fc);
};

GT_STRUCT(Object_0887C900_4, 0x3f8) {
    GT_STRUCT_BEGIN(Object_0887C900_4, 0x3f8)
    GT_MEMBER(Vector3, f3EC, 0x3ec);
};

GT_STRUCT(Object_0887C924, 0x8) {
    GT_STRUCT_BEGIN(Object_0887C924, 0x8)
    GT_MEMBER(Ptr<Object_0887C924_4>, base, 0x4);
};

GT_STRUCT(Object_0887C924_4, 0x0) {
    GT_STRUCT_BEGIN(Object_0887C924_4, 0x0)
};

GT_STRUCT(Object_0887CA6C, 0x8) {
    GT_STRUCT_BEGIN(Object_0887CA6C, 0x8)
    GT_MEMBER(Ptr<Object_0887CA6C_inner>, inner, 0x4);
};

GT_STRUCT(Object_0887CA6C_inner, 0x3f9) {
    GT_STRUCT_BEGIN(Object_0887CA6C_inner, 0x3f9)
    GT_MEMBER(u8, f3F8, 0x3f8);
};

GT_STRUCT(Object_0887CA78_4, 0x48) {
    GT_STRUCT_BEGIN(Object_0887CA78_4, 0x48)
    GT_MEMBER(Object_08B9B6E0, f3C, 0x3c);
};

GT_STRUCT(Object_0887CAA0_4, 0x0) {
    GT_STRUCT_BEGIN(Object_0887CAA0_4, 0x0)
};

GT_STRUCT(Object_0887CAC8_4, 0x0) {
    GT_STRUCT_BEGIN(Object_0887CAC8_4, 0x0)
};

GT_STRUCT(Object_0887CAF0_4, 0x0) {
    GT_STRUCT_BEGIN(Object_0887CAF0_4, 0x0)
};

GT_STRUCT(Object_0887CB18_base, 0xc) {
    GT_STRUCT_BEGIN(Object_0887CB18_base, 0xc)
    GT_MEMBER(u32, x, 0x0);
    GT_MEMBER(u32, y, 0x4);
    GT_MEMBER(u32, z, 0x8);
};

GT_STRUCT(Object_0887CB18_block, 0x3f8) {
    GT_STRUCT_BEGIN(Object_0887CB18_block, 0x3f8)
    GT_MEMBER(Object_0887CB18_base, base, 0x3ec);
};

GT_STRUCT(Object_0887CB3C_answer, 0x3f9) {
    GT_STRUCT_BEGIN(Object_0887CB3C_answer, 0x3f9)
    GT_MEMBER(u8, registered, 0x3f8);
};

GT_STRUCT(Object_0887CB48, 0x4) {
    GT_STRUCT_BEGIN(Object_0887CB48, 0x4)
    GT_MEMBER(u32, allocation, 0x0);
};

GT_STRUCT(Object_0887CB50_object, 0xc) {
    GT_STRUCT_BEGIN(Object_0887CB50_object, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0887CB50_object_v2, 0xc) {
    GT_STRUCT_BEGIN(Object_0887CB50_object_v2, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0887CB50_object_v3, 0xc) {
    GT_STRUCT_BEGIN(Object_0887CB50_object_v3, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0887CB50_object_v4, 0xc) {
    GT_STRUCT_BEGIN(Object_0887CB50_object_v4, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0887CB50_object_v5, 0xc) {
    GT_STRUCT_BEGIN(Object_0887CB50_object_v5, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0887CC34, 0xc) {
    GT_STRUCT_BEGIN(Object_0887CC34, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_0887CC34_1, 0x4) {
    GT_STRUCT_BEGIN(Object_0887CC34_1, 0x4)
    GT_MEMBER(Ptr<Object_08B9CC90_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_0887CC50, 0x8) {
    GT_STRUCT_BEGIN(Object_0887CC50, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_0887CFC0, 0xc) {
    GT_STRUCT_BEGIN(Object_0887CFC0, 0xc)
    GT_MEMBER(Ptr<Object_0887CFC0_out>, output, 0x8);
};

GT_STRUCT(Object_0887CFC0_out, 0x10) {
    GT_STRUCT_BEGIN(Object_0887CFC0_out, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_0887D0A8, 0x8) {
    GT_STRUCT_BEGIN(Object_0887D0A8, 0x8)
    GT_MEMBER(Ptr<Object_0887C894>, f0, 0x0);
    GT_MEMBER(Ptr<Object_0887C894>, f4, 0x4);
};

GT_STRUCT(Object_0887D0F4_other, 0x10) {
    GT_STRUCT_BEGIN(Object_0887D0F4_other, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_0887D0F4_block, 0x10) {
    GT_STRUCT_BEGIN(Object_0887D0F4_block, 0x10)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_0887D0F4_quad, 0x10) {
    GT_STRUCT_BEGIN(Object_0887D0F4_quad, 0x10)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_0887D0F4_at_3dc, 0x10) {
    GT_STRUCT_BEGIN(Object_0887D0F4_at_3dc, 0x10)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(float, fC, 0xc);
};

GT_STRUCT(Object_0887D0F4, 0x3fc) {
    GT_STRUCT_BEGIN(Object_0887D0F4, 0x3fc)
    GT_MEMBER(u32, f0, 0x0);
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
    GT_MEMBER(Object_08BA3718, f3C, 0x3c);
    GT_MEMBER(Object_0887D0F4_other, f4C, 0x4c);
    GT_MEMBER(Object_0887D0F4_block, f5C, 0x5c);
    GT_MEMBER(Object_0887D0F4_quad, f6C, 0x6c);
    GT_MEMBER(Object_0887D0F4_at_3dc, f3DC, 0x3dc);
    GT_MEMBER(float, f3EC, 0x3ec);
    GT_MEMBER(float, f3F0, 0x3f0);
    GT_MEMBER(float, f3F4, 0x3f4);
    GT_MEMBER(u8, f3F8, 0x3f8);
};

GT_STRUCT(Object_0887D33C_child, 0x4) {
    GT_STRUCT_BEGIN(Object_0887D33C_child, 0x4)
    GT_MEMBER(Ptr<Object_0887D33C_child_0>, f0, 0x0);
};

GT_STRUCT(Object_0887D33C_child_0, 0x24) {
    GT_STRUCT_BEGIN(Object_0887D33C_child_0, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_0887D364_child, 0x4) {
    GT_STRUCT_BEGIN(Object_0887D364_child, 0x4)
    GT_MEMBER(Ptr<Object_0887D364_child_0>, f0, 0x0);
};

GT_STRUCT(Object_0887D364_child_0, 0x28) {
    GT_STRUCT_BEGIN(Object_0887D364_child_0, 0x28)
    GT_MEMBER(u32, f24, 0x24);
};

GT_STRUCT(Object_0887D398_answer, 0x38) {
    GT_STRUCT_BEGIN(Object_0887D398_answer, 0x38)
    GT_MEMBER(u32, method_address, 0x34);
};

GT_STRUCT(Object_0887D3BC_block, 0x28) {
    GT_STRUCT_BEGIN(Object_0887D3BC_block, 0x28)
    GT_MEMBER(Ptr<Object_0887D5F4_table>, table, 0x0);
    GT_MEMBER(Object_0886A9E0_table, f4, 0x4);
};

GT_STRUCT(Object_0887D3BC_entry, 0xc) {
    GT_STRUCT_BEGIN(Object_0887D3BC_entry, 0xc)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, held, 0x8);
};

GT_STRUCT(Object_0887D5F4_table, 0x10) {
    GT_STRUCT_BEGIN(Object_0887D5F4_table, 0x10)
    GT_MEMBER(u32, destroy, 0xc);
};

GT_STRUCT(Object_0887D990_chosen, 0x1c) {
    GT_STRUCT_BEGIN(Object_0887D990_chosen, 0x1c)
    GT_MEMBER(u32, flags, 0x18);
};

GT_STRUCT(Object_0887D990_current, 0x1c) {
    GT_STRUCT_BEGIN(Object_0887D990_current, 0x1c)
    GT_MEMBER(u32, flags, 0x18);
};

GT_STRUCT(Object_0887D990_entry, 0xc) {
    GT_STRUCT_BEGIN(Object_0887D990_entry, 0xc)
    GT_MEMBER(Ptr<Object_08AC1E18_1>, source, 0x8);
};

GT_STRUCT(Object_0887DD3C, 0x64) {
    GT_STRUCT_BEGIN(Object_0887DD3C, 0x64)
    GT_MEMBER(u32, f50, 0x50);
    GT_MEMBER(u32, f54, 0x54);
    GT_MEMBER(Ptr<Object_08BA3B84>, f58, 0x58);
    GT_MEMBER(Ptr<Object_08BA3C2C>, f5C, 0x5c);
    GT_MEMBER(u32, f60, 0x60);
};

GT_STRUCT(Object_0887DF4C_first_target, 0x28) {
    GT_STRUCT_BEGIN(Object_0887DF4C_first_target, 0x28)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(Object_089F09EC_1, name, 0xc);
    GT_MEMBER(u32, flags, 0x24);
};

GT_STRUCT(Object_0887E1B0, 0x54) {
    GT_STRUCT_BEGIN(Object_0887E1B0, 0x54)
    GT_MEMBER(Object_0886AAA4_1, f0, 0x0);
    GT_MEMBER(Object_0886AAA4_1, f14, 0x14);
    GT_MEMBER(Object_0886AAA4_1, f28, 0x28);
    GT_MEMBER(Object_0886AAA4_1, child, 0x3c);
    GT_MEMBER(u8, low_flag_byte, 0x50);
    GT_MEMBER(u8, high_flag_byte, 0x51);
};

GT_STRUCT(Object_0887E1F8, 0x78) {
    GT_STRUCT_BEGIN(Object_0887E1F8, 0x78)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(Ptr<Object_0887E630_handle>, handle, 0x74);
};

GT_STRUCT(Object_0887E218, 0x78) {
    GT_STRUCT_BEGIN(Object_0887E218, 0x78)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(Ptr<Object_0887E430_handle>, handle, 0x74);
};

GT_STRUCT(Object_0887E240, 0x78) {
    GT_STRUCT_BEGIN(Object_0887E240, 0x78)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08A3E4F8_inner, allocator, 0x70);
};

GT_STRUCT(Object_0887E268, 0x78) {
    GT_STRUCT_BEGIN(Object_0887E268, 0x78)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, f70, 0x70);
    GT_MEMBER(Ptr<Object_0887E7C0_handle>, handle, 0x74);
};

GT_STRUCT(Object_0887E360_allocator, 0x4) {
    GT_STRUCT_BEGIN(Object_0887E360_allocator, 0x4)
    GT_MEMBER(Ptr<u32>, vtable, 0x0);
};

GT_STRUCT(Object_0887E430_handle, 0x4) {
    GT_STRUCT_BEGIN(Object_0887E430_handle, 0x4)
    GT_MEMBER(Ptr<u32>, method_table, 0x0);
};

GT_STRUCT(Object_0887E630_handle, 0x4) {
    GT_STRUCT_BEGIN(Object_0887E630_handle, 0x4)
    GT_MEMBER(Ptr<u32>, method_table, 0x0);
};

GT_STRUCT(Object_0887E7C0_handle, 0x4) {
    GT_STRUCT_BEGIN(Object_0887E7C0_handle, 0x4)
    GT_MEMBER(Ptr<u32>, method_table, 0x0);
};

GT_STRUCT(Object_0887E8F0, 0x78) {
    GT_STRUCT_BEGIN(Object_0887E8F0, 0x78)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_0887C5A4, f64, 0x64);
    GT_MEMBER(Ptr<Object_0886AAA4_1>, member, 0x70);
    GT_MEMBER(Ptr<Object_08BA458C>, table, 0x74);
};

GT_STRUCT(Object_0887EC04_terminator, 0x2) {
    GT_STRUCT_BEGIN(Object_0887EC04_terminator, 0x2)
    GT_MEMBER(s8, end, 0x0);
    GT_MEMBER(u8, cursor, 0x1);
};

GT_STRUCT(Object_0887ED1C_1, 0x78) {
    GT_STRUCT_BEGIN(Object_0887ED1C_1, 0x78)
    GT_MEMBER(Ptr<Object_08882B20_1>, f74, 0x74);
};

GT_STRUCT(Object_0887F37C_1, 0x40) {
    GT_STRUCT_BEGIN(Object_0887F37C_1, 0x40)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_0887F458_inner, 0x4) {
    GT_STRUCT_BEGIN(Object_0887F458_inner, 0x4)
    GT_MEMBER(Ptr<u32>, method_table, 0x0);
};

GT_STRUCT(Object_0887F704_member_cell, 0x8) {
    GT_STRUCT_BEGIN(Object_0887F704_member_cell, 0x8)
    GT_MEMBER(Ptr<Object_0887F704_member_cell_0>, f0, 0x0);
    GT_MEMBER(Ptr<Object_0887F704_member>, member, 0x4);
};

GT_STRUCT(Object_0887F704, 0x7c) {
    GT_STRUCT_BEGIN(Object_0887F704, 0x7c)
    GT_MEMBER(Ptr<Object_08BA47E0>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_08BA49E4>, control, 0x4);
    GT_MEMBER(Ptr<Object_0886AF24>, context, 0x1c);
    GT_MEMBER(Object_0887C5A4, f64, 0x64);
    GT_MEMBER(u32, secondary_method_table, 0x70);
    GT_MEMBER(Object_0887F704_member_cell, member_cell, 0x74);
};

GT_STRUCT(Object_0887F704_member, 0x4) {
    GT_STRUCT_BEGIN(Object_0887F704_member, 0x4)
    GT_MEMBER(Ptr<u32>, method_table, 0x0);
};

GT_STRUCT(Object_0887F704_member_cell_0, 0x4c) {
    GT_STRUCT_BEGIN(Object_0887F704_member_cell_0, 0x4c)
    GT_MEMBER(Object_088703AC, f3C, 0x3c);
};

GT_STRUCT(Object_0887F7C8_member, 0x78) {
    GT_STRUCT_BEGIN(Object_0887F7C8_member, 0x78)
    GT_MEMBER(Ptr<Object_0887E268>, current_item, 0x0);
    GT_MEMBER(Object_0886AAA4_1, source, 0x4);
    GT_MEMBER(Object_0886AAA4_1, f28, 0x28);
    GT_MEMBER(Object_0886AAA4_1, f3C, 0x3c);
    GT_MEMBER(Object_0886AAA4_1, f50, 0x50);
    GT_MEMBER(Object_0886FDB0, f64, 0x64);
};

GT_STRUCT(Object_0887F89C_names, 0x4) {
    GT_STRUCT_BEGIN(Object_0887F89C_names, 0x4)
    GT_MEMBER(Ptr<Object_0887F89C_names_0>, method_table, 0x0);
};

GT_STRUCT(Object_0887F89C_names_0, 0x98) {
    GT_STRUCT_BEGIN(Object_0887F89C_names_0, 0x98)
    GT_MEMBER(u32, f54, 0x54);
    GT_MEMBER(u32, f94, 0x94);
};

GT_STRUCT(Object_0887FA54_1, 0x78) {
    GT_STRUCT_BEGIN(Object_0887FA54_1, 0x78)
    GT_MEMBER(Ptr<Object_0887FA54_1_74>, f74, 0x74);
};

GT_STRUCT(Object_0887FA54_1_74, 0x14) {
    GT_STRUCT_BEGIN(Object_0887FA54_1_74, 0x14)
    GT_MEMBER(Object_088854A8, f4, 0x4);
};

}  // namespace gt::game
