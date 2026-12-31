// Written by tools/types_header.py from config/types.tsv; do not edit it. Where the names come from: config/types_by_hand.tsv.
#pragma once

#include "gt/types/shared.hpp"

namespace gt::game {

GT_STRUCT(Object_08A10154_found, 0x18) {
    GT_STRUCT_BEGIN(Object_08A10154_found, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A10358_object, 0x58) {
    GT_STRUCT_BEGIN(Object_08A10358_object, 0x58)
    GT_MEMBER(u32, next_actor, 0x54);
};

GT_STRUCT(Object_08A103E0_object, 0x54) {
    GT_STRUCT_BEGIN(Object_08A103E0_object, 0x54)
    GT_MEMBER(u32, prev_actor, 0x50);
};

GT_STRUCT(Object_08A10468_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A10468_3, 0x4)
    GT_MEMBER(u32, pause_request, 0x0);
};

GT_STRUCT(Object_08A10468_object, 0x64) {
    GT_STRUCT_BEGIN(Object_08A10468_object, 0x64)
    GT_MEMBER(u32, flags, 0x60);
};

GT_STRUCT(Object_08A105B8, 0x78) {
    GT_STRUCT_BEGIN(Object_08A105B8, 0x78)
    GT_MEMBER(u32, flags, 0x60);
    GT_MEMBER(u32, child, 0x74);
};

GT_STRUCT(Object_08A106C0_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A106C0_1, 0x4)
    GT_MEMBER(u32, on_effect_start, 0x0);
};

GT_STRUCT(Object_08A10718_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A10718_1, 0x4)
    GT_MEMBER(u32, on_effect_end, 0x0);
};

GT_STRUCT(Object_08A10770_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A10770_1, 0x4)
    GT_MEMBER(u32, rt_effect_start, 0x0);
};

GT_STRUCT(Object_08A107C8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A107C8_1, 0x4)
    GT_MEMBER(u32, rt_effect_end, 0x0);
};

GT_STRUCT(Object_08A10A88, 0x78) {
    GT_STRUCT_BEGIN(Object_08A10A88, 0x78)
    GT_MEMBER(u32, flags, 0x60);
    GT_MEMBER(Ptr<Object_08809BB0_1>, child, 0x74);
};

GT_STRUCT(Object_08A10F4C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A10F4C_1, 0x4)
    GT_MEMBER(Ptr<Object_08A10F4C_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08A10F4C_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_08A10F4C_vtable, 0xc)
    GT_MEMBER(u32, load_playing, 0x8);
};

GT_STRUCT(Object_08A110C4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A110C4_1, 0x4)
    GT_MEMBER(Ptr<Object_08A110C4_vtable>, method_table, 0x0);
};

GT_STRUCT(Object_08A110C4_vtable, 0xc) {
    GT_STRUCT_BEGIN(Object_08A110C4_vtable, 0xc)
    GT_MEMBER(u32, load_pause, 0x8);
};

GT_STRUCT(Object_08A1180C_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A1180C_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A11878_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A11878_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A11A98_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08A11A98_3, 0x8)
    GT_MEMBER(Object_0880B184_2, weak_handle, 0x4);
};

GT_STRUCT(Object_08A11A98_target, 0x20) {
    GT_STRUCT_BEGIN(Object_08A11A98_target, 0x20)
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A11A98_target_v2, 0x24) {
    GT_STRUCT_BEGIN(Object_08A11A98_target_v2, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08A11F0C, 0x24) {
    GT_STRUCT_BEGIN(Object_08A11F0C, 0x24)
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u8, f1C, 0x1c);
    GT_MEMBER(u8, f1D, 0x1d);
    GT_MEMBER(u8, f1E, 0x1e);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08A11F30, 0x20) {
    GT_STRUCT_BEGIN(Object_08A11F30, 0x20)
    GT_MEMBER(u32, limit, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u8, f1C, 0x1c);
    GT_MEMBER(u8, f1D, 0x1d);
    GT_MEMBER(u8, f1E, 0x1e);
};

GT_STRUCT(Object_08A12000_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A12000_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A120A4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A120A4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A122E0_object, 0x1f) {
    GT_STRUCT_BEGIN(Object_08A122E0_object, 0x1f)
    GT_MEMBER(u8, f1E, 0x1e);
};

GT_STRUCT(Object_08A12364_object, 0x1e) {
    GT_STRUCT_BEGIN(Object_08A12364_object, 0x1e)
    GT_MEMBER(u8, repeat, 0x1d);
};

GT_STRUCT(Object_08A1256C, 0x28) {
    GT_STRUCT_BEGIN(Object_08A1256C, 0x28)
    GT_MEMBER(Ptr<Object_08A1256C_0>, method_table, 0x0);
    GT_MEMBER(Ptr<Object_0880BEB0_1>, archive, 0xc);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8, f11, 0x11);
    GT_MEMBER(u16, f12, 0x12);
    GT_MEMBER(u16, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(Ptr<Object_0890153C>, track, 0x20);
    GT_MEMBER(u8, owned, 0x24);
};

GT_STRUCT(Object_08A1256C_0, 0x24) {
    GT_STRUCT_BEGIN(Object_08A1256C_0, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08A125D0_answer, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A125D0_answer, 0x1c)
    GT_MEMBER(Ptr<Object_08AF6CE0>, texture, 0x18);
};

GT_STRUCT(Object_08A128E0, 0x14) {
    GT_STRUCT_BEGIN(Object_08A128E0, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, limit, 0x10);
};

GT_STRUCT(Object_08A12944, 0x14) {
    GT_STRUCT_BEGIN(Object_08A12944, 0x14)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08A12980, 0x14) {
    GT_STRUCT_BEGIN(Object_08A12980, 0x14)
    GT_MEMBER(u32, high_part, 0x4);
    GT_MEMBER(u32, low_part, 0x8);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08A12AE0, 0x7a4) {
    GT_STRUCT_BEGIN(Object_08A12AE0, 0x7a4)
    GT_MEMBER(Ptr<Object_08A12AE0_0>, method_table, 0x0);
    GT_MEMBER(u32, state, 0xc);
    GT_MEMBER(Object_08ACD404_1, lock, 0x10);
    GT_MEMBER(Object_0897D5D0, f140, 0x140);
    GT_MEMBER(Object_08ACCB50, stream_control, 0x240);
};

GT_STRUCT(Object_08A12AE0_0, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A12AE0_0, 0x1c)
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08A19728, 0x38) {
    GT_STRUCT_BEGIN(Object_08A19728, 0x38)
    GT_MEMBER(u32, text, 0x4);
    GT_MEMBER(u8, f15, 0x15);
    GT_MEMBER(float, f18, 0x18);
    GT_MEMBER(u8, use_default_extra, 0x34);
};

GT_STRUCT(Object_08A13604, 0x2f0) {
    GT_STRUCT_BEGIN(Object_08A13604, 0x2f0)
    GT_MEMBER(u32, state, 0xc);
    GT_MEMBER(Object_08ACD404_1, lock, 0x10);
    GT_MEMBER(Object_08A13784_1, f140, 0x140);
    GT_MEMBER(Object_08A19728, request, 0x178);
    GT_MEMBER(u8, first_status_flag, 0x1f4);
    GT_MEMBER(u8, f1F5, 0x1f5);
    GT_MEMBER(u8, third_status_flag, 0x1f6);
    GT_MEMBER(u8, running, 0x1f9);
    GT_MEMBER(Object_08ACD404_1, signal, 0x200);
};

GT_STRUCT(Object_08A13B34_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A13B34_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A141F0, 0x198) {
    GT_STRUCT_BEGIN(Object_08A141F0, 0x198)
    GT_MEMBER(Object_08A1A8C0, resource, 0x18);
};

GT_STRUCT(Object_08A142B8, 0x10e) {
    GT_STRUCT_BEGIN(Object_08A142B8, 0x10e)
    GT_MEMBER(u8, name_buffer, 0x10d);
};

GT_STRUCT(Object_08A142B8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A142B8_1, 0x4)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
};

GT_STRUCT(Object_08A142C8, 0x19c) {
    GT_STRUCT_BEGIN(Object_08A142C8, 0x19c)
    GT_MEMBER(Object_08ACD404_1, fAC, 0xac);
};

GT_STRUCT(Object_08A142C8_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A142C8_1, 0x4)
    GT_MEMBER(Ptr<u8>, name, 0x0);
};

GT_STRUCT(Object_08A142C8_counter, 0x4) {
    GT_STRUCT_BEGIN(Object_08A142C8_counter, 0x4)
    GT_MEMBER(u32, expected_value, 0x0);
};

GT_STRUCT(Object_08A1AA24, 0xf4) {
    GT_STRUCT_BEGIN(Object_08A1AA24, 0xf4)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(Object_08ACD404_1, lock, 0x4);
};

GT_STRUCT(Object_08A14374, 0x10c) {
    GT_STRUCT_BEGIN(Object_08A14374, 0x10c)
    GT_MEMBER(Object_08A1AA24, f18, 0x18);
};

GT_STRUCT(Object_08A14418, 0x10c) {
    GT_STRUCT_BEGIN(Object_08A14418, 0x10c)
    GT_MEMBER(Object_08A1AA24, f18, 0x18);
};

GT_STRUCT(Object_08A14418_manager, 0x1b8) {
    GT_STRUCT_BEGIN(Object_08A14418_manager, 0x1b8)
    GT_MEMBER(Ptr<Object_08A14418_manager_0>, method_table, 0x0);
    GT_MEMBER(u8, shutdown_flag, 0x1b4);
};

GT_STRUCT(Object_08A14418_manager_0, 0x12c) {
    GT_STRUCT_BEGIN(Object_08A14418_manager_0, 0x12c)
    GT_MEMBER(u32, f128, 0x128);
};

GT_STRUCT(Object_08A14564_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A14564_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A14650_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A14650_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A14B14, 0x19c) {
    GT_STRUCT_BEGIN(Object_08A14B14, 0x19c)
    GT_MEMBER(Object_08ACD404_1, lock, 0xac);
};

GT_STRUCT(Object_08A14B14_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A14B14_object, 0x4)
    GT_MEMBER(Ptr<Object_08A14B14_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A14B14_object_0, 0x160) {
    GT_STRUCT_BEGIN(Object_08A14B14_object_0, 0x160)
    GT_MEMBER(u32, f158, 0x158);
    GT_MEMBER(u32, f15C, 0x15c);
};

GT_STRUCT(Object_08A14D94, 0x110) {
    GT_STRUCT_BEGIN(Object_08A14D94, 0x110)
    GT_MEMBER(Object_08A1AA24, slot_object, 0x18);
    GT_MEMBER(u8, f10D, 0x10d);
};

GT_STRUCT(Object_08A14D94_entry, 0x4) {
    GT_STRUCT_BEGIN(Object_08A14D94_entry, 0x4)
    GT_MEMBER(Ptr<Object_08A14D94_entry_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A14D94_entry_0, 0x128) {
    GT_STRUCT_BEGIN(Object_08A14D94_entry_0, 0x128)
    GT_MEMBER(u32, f124, 0x124);
};

GT_STRUCT(Object_08A1503C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A1503C_3, 0x4)
    GT_MEMBER(u32, source, 0x0);
};

GT_STRUCT(Object_08A1511C_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A1511C_3, 0x4)
    GT_MEMBER(Ptr<Object_08A1511C_source>, source, 0x0);
};

GT_STRUCT(Object_08A1511C_source, 0x4) {
    GT_STRUCT_BEGIN(Object_08A1511C_source, 0x4)
    GT_MEMBER(Ptr<Object_08A1511C_source_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A1511C_source_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A1511C_source_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A151FC_table, 0x20) {
    GT_STRUCT_BEGIN(Object_08A151FC_table, 0x20)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A15534, 0x4c) {
    GT_STRUCT_BEGIN(Object_08A15534, 0x4c)
    GT_MEMBER(Vector3, rotation, 0x0);
    GT_MEMBER(float, angle_limit, 0xc);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8, f11, 0x11);
    GT_MEMBER(float, low_limit, 0x14);
    GT_MEMBER(float, limit, 0x18);
    GT_MEMBER(float, high_limit, 0x1c);
    GT_MEMBER(float, upper_limit, 0x20);
    GT_MEMBER(Ptr<Object_08808D54>, focused_node, 0x34);
    GT_MEMBER(Ptr<Object_08808D54>, node, 0x38);
    GT_MEMBER(Object_08C16984, entry_list, 0x3c);
    GT_MEMBER(u32, f48, 0x48);
};

GT_STRUCT(Object_08A155B8_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08A155B8_1, 0xc)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f8, 0x8);
};

GT_STRUCT(Object_08A15F08_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08A15F08_1, 0xc)
    GT_MEMBER(Ptr<Object_08A15800_1>, begin, 0x0);
    GT_MEMBER(Ptr<Object_08A15800_1>, end, 0x4);
    GT_MEMBER(u32, capacity, 0x8);
};

GT_STRUCT(Object_08A165A0, 0x4c) {
    GT_STRUCT_BEGIN(Object_08A165A0, 0x4c)
    GT_MEMBER(u32, owner, 0x0);
    GT_MEMBER(float, direction_x, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8, f11, 0x11);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(u32, f48, 0x48);
};

GT_STRUCT(Object_08A16654, 0x4c) {
    GT_STRUCT_BEGIN(Object_08A16654, 0x4c)
    GT_MEMBER(u32, owner, 0x0);
    GT_MEMBER(float, direction_x, 0x4);
    GT_MEMBER(float, direction_y, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u8, f10, 0x10);
    GT_MEMBER(u8, f11, 0x11);
    GT_MEMBER(u32, f3C, 0x3c);
    GT_MEMBER(u32, f48, 0x48);
};

GT_STRUCT(Object_08A16CF0, 0x8) {
    GT_STRUCT_BEGIN(Object_08A16CF0, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A16CFC, 0x8) {
    GT_STRUCT_BEGIN(Object_08A16CFC, 0x8)
    GT_MEMBER(u32, width, 0x0);
    GT_MEMBER(u32, height, 0x4);
};

GT_STRUCT(Object_08A16D08, 0x8) {
    GT_STRUCT_BEGIN(Object_08A16D08, 0x8)
    GT_MEMBER(float, right, 0x0);
    GT_MEMBER(float, bottom, 0x4);
};

GT_STRUCT(Object_08A16DC0, 0x8) {
    GT_STRUCT_BEGIN(Object_08A16DC0, 0x8)
    GT_MEMBER(float, f0, 0x0);
    GT_MEMBER(float, f4, 0x4);
};

GT_STRUCT(Object_08A16E90, 0x10) {
    GT_STRUCT_BEGIN(Object_08A16E90, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A17428_1, 0xec) {
    GT_STRUCT_BEGIN(Object_08A17428_1, 0xec)
    GT_MEMBER(u32, fA8, 0xa8);
    GT_MEMBER(u32, fB8, 0xb8);
    GT_MEMBER(u32, fC8, 0xc8);
    GT_MEMBER(u8, busy, 0xe9);
};

GT_STRUCT(Object_08A17698_ring, 0x8) {
    GT_STRUCT_BEGIN(Object_08A17698_ring, 0x8)
    GT_MEMBER(Ptr<Object_08A17698_ring>, f4, 0x4);
};

GT_STRUCT(Object_08A17710_record, 0x10) {
    GT_STRUCT_BEGIN(Object_08A17710_record, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A17818_holder, 0x18) {
    GT_STRUCT_BEGIN(Object_08A17818_holder, 0x18)
    GT_MEMBER(u32, text, 0x8);
    GT_MEMBER(u32, incoming_value, 0xc);
};

GT_STRUCT(Object_08A17818_list, 0x4) {
    GT_STRUCT_BEGIN(Object_08A17818_list, 0x4)
    GT_MEMBER(Ptr<Object_08A17818_holder>, f0, 0x0);
};

GT_STRUCT(Object_08A17A28_second, 0x4) {
    GT_STRUCT_BEGIN(Object_08A17A28_second, 0x4)
    GT_MEMBER(Ptr<Object_08C18DDC_1>, node, 0x0);
};

GT_STRUCT(Object_08A17AF8, 0x14) {
    GT_STRUCT_BEGIN(Object_08A17AF8, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08A17B28, 0x4) {
    GT_STRUCT_BEGIN(Object_08A17B28, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A17B30, 0x4) {
    GT_STRUCT_BEGIN(Object_08A17B30, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A17B38, 0x18) {
    GT_STRUCT_BEGIN(Object_08A17B38, 0x18)
    GT_MEMBER(Ptr<Object_08A17D24_answer>, answer, 0x0);
    GT_MEMBER(float, width, 0x4);
    GT_MEMBER(float, near_edge, 0x8);
    GT_MEMBER(float, far_edge, 0xc);
    GT_MEMBER(float, top, 0x10);
    GT_MEMBER(float, bottom, 0x14);
};

GT_STRUCT(Object_08A17B68, 0x4) {
    GT_STRUCT_BEGIN(Object_08A17B68, 0x4)
    GT_MEMBER(Ptr<u32>, swapped_flag, 0x0);
};

GT_STRUCT(Object_08A17B90, 0x4) {
    GT_STRUCT_BEGIN(Object_08A17B90, 0x4)
    GT_MEMBER(Ptr<Object_08A17B90_result>, f0, 0x0);
};

GT_STRUCT(Object_08A17B90_result, 0x14) {
    GT_STRUCT_BEGIN(Object_08A17B90_result, 0x14)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08A17BD0, 0x4) {
    GT_STRUCT_BEGIN(Object_08A17BD0, 0x4)
    GT_MEMBER(Ptr<Object_08A17BD0_first>, f0, 0x0);
};

GT_STRUCT(Object_08A17BD0_first, 0x14) {
    GT_STRUCT_BEGIN(Object_08A17BD0_first, 0x14)
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
};

GT_STRUCT(Object_08A17C10, 0x18) {
    GT_STRUCT_BEGIN(Object_08A17C10, 0x18)
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A17C80, 0x18) {
    GT_STRUCT_BEGIN(Object_08A17C80, 0x18)
    GT_MEMBER(Ptr<Object_08A17C80_answer>, answer, 0x0);
    GT_MEMBER(float, step, 0x4);
    GT_MEMBER(float, left, 0x8);
    GT_MEMBER(float, right, 0xc);
    GT_MEMBER(float, top, 0x10);
    GT_MEMBER(float, bottom, 0x14);
};

GT_STRUCT(Object_08A17C80_answer, 0x10) {
    GT_STRUCT_BEGIN(Object_08A17C80_answer, 0x10)
    GT_MEMBER(u32, second_float_pair, 0x0);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A17CAC, 0x4) {
    GT_STRUCT_BEGIN(Object_08A17CAC, 0x4)
    GT_MEMBER(Ptr<Object_08A17CAC_answer>, answer, 0x0);
};

GT_STRUCT(Object_08A17CAC_answer, 0x4) {
    GT_STRUCT_BEGIN(Object_08A17CAC_answer, 0x4)
    GT_MEMBER(u32, size, 0x0);
};

GT_STRUCT(Object_08A17CD8, 0x4) {
    GT_STRUCT_BEGIN(Object_08A17CD8, 0x4)
    GT_MEMBER(Ptr<Object_08A17CD8_0>, padding, 0x0);
};

GT_STRUCT(Object_08A17CD8_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08A17CD8_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A17D24_answer, 0x14) {
    GT_STRUCT_BEGIN(Object_08A17D24_answer, 0x14)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u8, fixed_width, 0x4);
    GT_MEMBER(s32, f8, 0x8);
    GT_MEMBER(float, width, 0x10);
};

GT_STRUCT(Object_08A17D50, 0x4) {
    GT_STRUCT_BEGIN(Object_08A17D50, 0x4)
    GT_MEMBER(Ptr<Object_08A17D50_answer>, answer, 0x0);
};

GT_STRUCT(Object_08A17D50_answer, 0x4) {
    GT_STRUCT_BEGIN(Object_08A17D50_answer, 0x4)
    GT_MEMBER(u32, start_flags, 0x0);
};

GT_STRUCT(Object_08A17D7C, 0x10) {
    GT_STRUCT_BEGIN(Object_08A17D7C, 0x10)
    GT_MEMBER(Ptr<Object_08A17D7C_page>, page, 0x0);
    GT_MEMBER(float, width, 0x4);
    GT_MEMBER(float, height, 0x8);
    GT_MEMBER(u32, item_count, 0xc);
};

GT_STRUCT(Object_08A17D7C_page, 0x14) {
    GT_STRUCT_BEGIN(Object_08A17D7C_page, 0x14)
    GT_MEMBER(u32, item_count, 0xc);
    GT_MEMBER(float, current_width, 0x10);
};

GT_STRUCT(Object_08A17EBC, 0x4) {
    GT_STRUCT_BEGIN(Object_08A17EBC, 0x4)
    GT_MEMBER(Ptr<Object_08A17EBC_0>, rectangle, 0x0);
};

GT_STRUCT(Object_08A17EBC_0, 0x4) {
    GT_STRUCT_BEGIN(Object_08A17EBC_0, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A17F08, 0x10) {
    GT_STRUCT_BEGIN(Object_08A17F08, 0x10)
    GT_MEMBER(Ptr<Object_08A17F08_page>, page, 0x0);
    GT_MEMBER(float, total_length, 0x4);
    GT_MEMBER(float, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A17F08_page, 0x14) {
    GT_STRUCT_BEGIN(Object_08A17F08_page, 0x14)
    GT_MEMBER(u8, f4, 0x4);
    GT_MEMBER(u32, gap_size, 0x8);
    GT_MEMBER(float, item_size, 0x10);
};

GT_STRUCT(Object_08A18010, 0x4) {
    GT_STRUCT_BEGIN(Object_08A18010, 0x4)
    GT_MEMBER(Ptr<u32>, rectangle, 0x0);
};

GT_STRUCT(Object_08A18764, 0x290) {
    GT_STRUCT_BEGIN(Object_08A18764, 0x290)
    GT_MEMBER(Ptr<Object_089C69FC_table>, method_table, 0x0);
    GT_MEMBER(Object_0886B5A4, f34, 0x34);
    GT_MEMBER(Ptr<Object_08A189A8_inner>, inner, 0x60);
    GT_MEMBER(u32, header_pointer, 0x6c);
    GT_MEMBER(u16, header, 0x260);
    GT_MEMBER(u16, f262, 0x262);
    GT_MEMBER(u16, f264, 0x264);
    GT_MEMBER(u32, low, 0x280);
    GT_MEMBER(u32, high, 0x284);
    GT_MEMBER(u32, f288, 0x288);
    GT_MEMBER(u32, f28C, 0x28c);
};

GT_STRUCT(Object_08A18868, 0x64) {
    GT_STRUCT_BEGIN(Object_08A18868, 0x64)
    GT_MEMBER(Ptr<Object_08A18868_object>, f60, 0x60);
};

GT_STRUCT(Object_08A18868_object, 0xf8) {
    GT_STRUCT_BEGIN(Object_08A18868_object, 0xf8)
    GT_MEMBER(u32, fF4, 0xf4);
};

GT_STRUCT(Object_08A188E0, 0x290) {
    GT_STRUCT_BEGIN(Object_08A188E0, 0x290)
    GT_MEMBER(u32, red_index_low, 0x280);
    GT_MEMBER(u32, red_index_high, 0x284);
    GT_MEMBER(u32, green_byte, 0x288);
    GT_MEMBER(u32, f28C, 0x28c);
};

GT_STRUCT(Object_08A1899C, 0x64) {
    GT_STRUCT_BEGIN(Object_08A1899C, 0x64)
    GT_MEMBER(Ptr<Object_08A1899C_object>, f60, 0x60);
};

GT_STRUCT(Object_08A1899C_object, 0xf4) {
    GT_STRUCT_BEGIN(Object_08A1899C_object, 0xf4)
    GT_MEMBER(u32, fF0, 0xf0);
};

GT_STRUCT(Object_08A189A8_inner, 0xf8) {
    GT_STRUCT_BEGIN(Object_08A189A8_inner, 0xf8)
    GT_MEMBER(u32, fF0, 0xf0);
    GT_MEMBER(u32, fF4, 0xf4);
};

GT_STRUCT(Object_08A189C0, 0x14) {
    GT_STRUCT_BEGIN(Object_08A189C0, 0x14)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, text, 0x4);
    GT_MEMBER(u32, object_id, 0xc);
};

GT_STRUCT(Object_08A189C0_current, 0x64) {
    GT_STRUCT_BEGIN(Object_08A189C0_current, 0x64)
    GT_MEMBER(u32, flags, 0x60);
};

GT_STRUCT(Object_08A189C0_holder, 0x4) {
    GT_STRUCT_BEGIN(Object_08A189C0_holder, 0x4)
    GT_MEMBER(Ptr<Object_08A189C0_current>, current_object, 0x0);
};

GT_STRUCT(Object_08A189C0_shorter, 0x4) {
    GT_STRUCT_BEGIN(Object_08A189C0_shorter, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A189C0_shorter_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A189C0_shorter_v2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A18E28, 0x24) {
    GT_STRUCT_BEGIN(Object_08A18E28, 0x24)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, core_holder, 0x14);
};

GT_STRUCT(Object_08A1917C_1, 0x18) {
    GT_STRUCT_BEGIN(Object_08A1917C_1, 0x18)
    GT_MEMBER(u32, member, 0x14);
};

GT_STRUCT(Object_08A192D4_1, 0x84) {
    GT_STRUCT_BEGIN(Object_08A192D4_1, 0x84)
    GT_MEMBER(Object_08AAE4E4_1, f14, 0x14);
    GT_MEMBER(Object_08A8D308_2, path, 0x20);
    GT_MEMBER(Object_08A8D574_source, f24, 0x24);
    GT_MEMBER(Ptr<Object_08A8C384_first>, first_node, 0x30);
    GT_MEMBER(u32, begin, 0x44);
    GT_MEMBER(u32, end, 0x48);
    GT_MEMBER(Ptr<Object_08C2B064>, list, 0x50);
    GT_MEMBER(Ptr<Object_08A192D4_1_58>, f58, 0x58);
    GT_MEMBER(Ptr<Object_08A8EF38_control>, control, 0x70);
    GT_MEMBER(u32, f74, 0x74);
    GT_MEMBER(u32, label, 0x78);
};

GT_STRUCT(Object_08A192D4_1_58, 0xc) {
    GT_STRUCT_BEGIN(Object_08A192D4_1_58, 0xc)
    GT_MEMBER(Ptr<Object_08C2B064>, f8, 0x8);
};

GT_STRUCT(Object_08A192D4_member, 0x14) {
    GT_STRUCT_BEGIN(Object_08A192D4_member, 0x14)
    GT_MEMBER(Ptr<Object_08A192D4_table>, table, 0x0);
    GT_MEMBER(Ptr<Object_08A192D4_owner_pointer>, owner_pointer, 0x10);
};

GT_STRUCT(Object_08A192D4_node, 0x18) {
    GT_STRUCT_BEGIN(Object_08A192D4_node, 0x18)
    GT_MEMBER(Ptr<Object_08A192D4_member>, member, 0x14);
};

GT_STRUCT(Object_08A192D4_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A192D4_object, 0x4)
    GT_MEMBER(Ptr<Object_08A192D4_table_v2>, table, 0x0);
};

GT_STRUCT(Object_08A192D4_owner_pointer, 0x8) {
    GT_STRUCT_BEGIN(Object_08A192D4_owner_pointer, 0x8)
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A192D4_table, 0x2c) {
    GT_STRUCT_BEGIN(Object_08A192D4_table, 0x2c)
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08A192D4_table_v2, 0x2c) {
    GT_STRUCT_BEGIN(Object_08A192D4_table_v2, 0x2c)
    GT_MEMBER(u32, f28, 0x28);
};

GT_STRUCT(Object_08A19698_cache, 0x4) {
    GT_STRUCT_BEGIN(Object_08A19698_cache, 0x4)
    GT_MEMBER(u32, cached_path, 0x0);
};

GT_STRUCT(Object_08A19698_initial, 0x8) {
    GT_STRUCT_BEGIN(Object_08A19698_initial, 0x8)
    GT_MEMBER(u32, head, 0x0);
    GT_MEMBER(u16, f4, 0x4);
};

GT_STRUCT(Object_08A197F8_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08A197F8_1, 0xc)
    GT_MEMBER(u32, offset, 0x4);
    GT_MEMBER(u32, packed, 0x8);
};

GT_STRUCT(Object_08A197F8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A197F8_object, 0x4)
    GT_MEMBER(u32, base_address, 0x0);
};

GT_STRUCT(Object_08A197F8_slot, 0x4) {
    GT_STRUCT_BEGIN(Object_08A197F8_slot, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A19834_source_add, 0x8) {
    GT_STRUCT_BEGIN(Object_08A19834_source_add, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A19BA0_first, 0x20) {
    GT_STRUCT_BEGIN(Object_08A19BA0_first, 0x20)
    GT_MEMBER(u32, answer, 0x1c);
};

GT_STRUCT(Object_08A19EE4_state, 0x18) {
    GT_STRUCT_BEGIN(Object_08A19EE4_state, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A1A28C, 0x24) {
    GT_STRUCT_BEGIN(Object_08A1A28C, 0x24)
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08A1A720, 0x1c) {
    GT_STRUCT_BEGIN(Object_08A1A720, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
};

GT_STRUCT(Object_08A1AAB8_block, 0xf4) {
    GT_STRUCT_BEGIN(Object_08A1AAB8_block, 0xf4)
    GT_MEMBER(s32, ticks, 0xf0);
};

GT_STRUCT(Object_08A1AAB8_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A1AAB8_object, 0x4)
    GT_MEMBER(Ptr<Object_08A1AAB8_table>, table, 0x0);
};

GT_STRUCT(Object_08A1AAB8_table, 0x124) {
    GT_STRUCT_BEGIN(Object_08A1AAB8_table, 0x124)
    GT_MEMBER(u32, target, 0x120);
};

GT_STRUCT(Object_08A1B320, 0xc) {
    GT_STRUCT_BEGIN(Object_08A1B320, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A1B34C, 0xc) {
    GT_STRUCT_BEGIN(Object_08A1B34C, 0xc)
    GT_MEMBER(u32, f8, 0x8);
};

GT_STRUCT(Object_08A1B388, 0xc) {
    GT_STRUCT_BEGIN(Object_08A1B388, 0xc)
    GT_MEMBER(u32, module_id, 0x0);
    GT_MEMBER(Ptr<u32>, f8, 0x8);
};

GT_STRUCT(Object_08A1B390, 0xc) {
    GT_STRUCT_BEGIN(Object_08A1B390, 0xc)
    GT_MEMBER(u32, module_id, 0x0);
    GT_MEMBER(Ptr<u32>, f8, 0x8);
};

GT_STRUCT(Object_08A1B398, 0xc) {
    GT_STRUCT_BEGIN(Object_08A1B398, 0xc)
    GT_MEMBER(u32, module_id, 0x0);
    GT_MEMBER(Ptr<Object_08ACA460>, f8, 0x8);
};

GT_STRUCT(Object_08A1B3A0, 0xc) {
    GT_STRUCT_BEGIN(Object_08A1B3A0, 0xc)
    GT_MEMBER(u32, module_id, 0x0);
    GT_MEMBER(Ptr<Object_08ACA584_1>, f8, 0x8);
};

GT_STRUCT(Object_08A1B3A8, 0xc) {
    GT_STRUCT_BEGIN(Object_08A1B3A8, 0xc)
    GT_MEMBER(u32, module_id, 0x0);
    GT_MEMBER(Ptr<Object_08ACA5D4_1>, f8, 0x8);
};

GT_STRUCT(Object_08A1B3B0, 0xc) {
    GT_STRUCT_BEGIN(Object_08A1B3B0, 0xc)
    GT_MEMBER(u32, module_id, 0x0);
    GT_MEMBER(Ptr<Object_08ACA624_1>, f8, 0x8);
};

GT_STRUCT(Object_08A1B3B8, 0xc) {
    GT_STRUCT_BEGIN(Object_08A1B3B8, 0xc)
    GT_MEMBER(u32, module_id, 0x0);
    GT_MEMBER(Ptr<Object_08ACA674_1>, f8, 0x8);
};

GT_STRUCT(Object_08A1B3B8_1, 0xc) {
    GT_STRUCT_BEGIN(Object_08A1B3B8_1, 0xc)
    GT_MEMBER(u32, buffer, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(Object_08ACA880_4, f8, 0x8);
};

GT_STRUCT(Object_08A1B3C4, 0xc) {
    GT_STRUCT_BEGIN(Object_08A1B3C4, 0xc)
    GT_MEMBER(u32, module_id, 0x0);
    GT_MEMBER(Ptr<Object_08ACAD3C_1>, handle, 0x8);
};

GT_STRUCT(Object_08A1B3CC, 0x18) {
    GT_STRUCT_BEGIN(Object_08A1B3CC, 0x18)
    GT_MEMBER(Ptr<Object_08A1B3B8>, f14, 0x14);
};

GT_STRUCT(Object_08A1B430, 0x18) {
    GT_STRUCT_BEGIN(Object_08A1B430, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A1B458_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A1B458_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A1B4C4_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A1B4C4_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A1BF20_handle, 0x8) {
    GT_STRUCT_BEGIN(Object_08A1BF20_handle, 0x8)
    GT_MEMBER(u32, member, 0x0);
    GT_MEMBER(Ptr<u32>, f4, 0x4);
};

GT_STRUCT(Object_08A1C0F4, 0x18) {
    GT_STRUCT_BEGIN(Object_08A1C0F4, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A1C1F0, 0x18) {
    GT_STRUCT_BEGIN(Object_08A1C1F0, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A1C264_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A1C264_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A1C704_3, 0x8) {
    GT_STRUCT_BEGIN(Object_08A1C704_3, 0x8)
    GT_MEMBER(Ptr<Object_08A1C704_object>, f0, 0x0);
    GT_MEMBER(Ptr<Object_08A1C704_object_v2>, f4, 0x4);
};

GT_STRUCT(Object_08A1C704_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A1C704_object, 0x4)
    GT_MEMBER(Ptr<Object_08A1C704_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A1C704_object_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A1C704_object_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A1C704_object_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A1C704_object_v2, 0x4)
    GT_MEMBER(Ptr<Object_08A1C704_object_v2_0>, f0, 0x0);
};

GT_STRUCT(Object_08A1C704_object_v2_0, 0xe0) {
    GT_STRUCT_BEGIN(Object_08A1C704_object_v2_0, 0xe0)
    GT_MEMBER(u32, fD8, 0xd8);
    GT_MEMBER(u32, fDC, 0xdc);
};

GT_STRUCT(Object_08A1CB14, 0x18) {
    GT_STRUCT_BEGIN(Object_08A1CB14, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A1CDBC, 0x5f0) {
    GT_STRUCT_BEGIN(Object_08A1CDBC, 0x5f0)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, kind, 0x4);
    GT_MEMBER(u32, first_priority, 0xc);
    GT_MEMBER(u32, second_priority, 0x10);
    GT_MEMBER(u32, third_priority, 0x14);
    GT_MEMBER(u32, fourth_priority, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, f30, 0x30);
    GT_MEMBER(u32, flags, 0x34);
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u8, f3C, 0x3c);
    GT_MEMBER(u8, f4C, 0x4c);
    GT_MEMBER(Ptr<Object_08A1CECC_3>, f60, 0x60);
    GT_MEMBER(u8, third_name, 0x64);
    GT_MEMBER(u32, f74, 0x74);
    GT_MEMBER(u32, f78, 0x78);
    GT_MEMBER(u32, answer, 0x7c);
    GT_MEMBER(u8, title, 0x80);
    GT_MEMBER(u8, path, 0x100);
    GT_MEMBER(u8, f180, 0x180);
    GT_MEMBER(u8, f580, 0x580);
    GT_MEMBER(u8, f581, 0x581);
    GT_MEMBER(u32, f584, 0x584);
    GT_MEMBER(u32, f588, 0x588);
    GT_MEMBER(u32, f58C, 0x58c);
    GT_MEMBER(u32, f594, 0x594);
    GT_MEMBER(u32, f598, 0x598);
    GT_MEMBER(u32, f59C, 0x59c);
    GT_MEMBER(u32, f5A4, 0x5a4);
    GT_MEMBER(u32, f5A8, 0x5a8);
    GT_MEMBER(u32, f5AC, 0x5ac);
    GT_MEMBER(u32, f5B4, 0x5b4);
    GT_MEMBER(u32, f5B8, 0x5b8);
    GT_MEMBER(u32, f5BC, 0x5bc);
    GT_MEMBER(u32, f5C4, 0x5c4);
    GT_MEMBER(u32, f5D0, 0x5d0);
    GT_MEMBER(u32, f5D4, 0x5d4);
    GT_MEMBER(u32, f5D8, 0x5d8);
    GT_MEMBER(u32, f5EC, 0x5ec);
};

GT_STRUCT(Object_08A1CB1C, 0x60c) {
    GT_STRUCT_BEGIN(Object_08A1CB1C, 0x60c)
    GT_MEMBER(Ptr<Object_08ACB484>, inner, 0x0);
    GT_MEMBER(Ptr<Object_08ACB500_object>, f4, 0x4);
    GT_MEMBER(Object_08A1CDBC, request, 0x8);
    GT_MEMBER(u32, f608, 0x608);
};

GT_STRUCT(Object_08A1CECC_2, 0x14) {
    GT_STRUCT_BEGIN(Object_08A1CECC_2, 0x14)
    GT_MEMBER(Ptr<u8>, text_a, 0x0);
    GT_MEMBER(Ptr<u8>, text_b, 0x4);
    GT_MEMBER(Ptr<u8>, text_c, 0x8);
    GT_MEMBER(u32, extra_a, 0xc);
    GT_MEMBER(u32, extra_b, 0x10);
};

GT_STRUCT(Object_08A1CECC_3, 0x14) {
    GT_STRUCT_BEGIN(Object_08A1CECC_3, 0x14)
    GT_MEMBER(u8, f0, 0x0);
};

GT_STRUCT(Object_08A1D07C_2, 0x24) {
    GT_STRUCT_BEGIN(Object_08A1D07C_2, 0x24)
    GT_MEMBER(u32, first_name, 0x0);
    GT_MEMBER(u32, second_name, 0x4);
    GT_MEMBER(Ptr<u8>, f8, 0x8);
    GT_MEMBER(Ptr<u8>, fC, 0xc);
    GT_MEMBER(Ptr<u8>, path, 0x10);
    GT_MEMBER(u32, long_text, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
    GT_MEMBER(u32, extra, 0x20);
};

GT_STRUCT(Object_08A1D07C_3, 0x20) {
    GT_STRUCT_BEGIN(Object_08A1D07C_3, 0x20)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
    GT_MEMBER(u32, f8, 0x8);
    GT_MEMBER(u32, fC, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u32, f1C, 0x1c);
};

GT_STRUCT(Object_08A1D398_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08A1D398_2, 0x8)
    GT_MEMBER(Ptr<u8>, f0, 0x0);
    GT_MEMBER(Ptr<u8>, f4, 0x4);
};

GT_STRUCT(Object_08A1D438, 0x18) {
    GT_STRUCT_BEGIN(Object_08A1D438, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A1D460_1, 0x4) {
    GT_STRUCT_BEGIN(Object_08A1D460_1, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A1D910_4, 0x24) {
    GT_STRUCT_BEGIN(Object_08A1D910_4, 0x24)
    GT_MEMBER(u32[6], f0, 0x0);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08A1D910_cursor, 0x14) {
    GT_STRUCT_BEGIN(Object_08A1D910_cursor, 0x14)
    GT_MEMBER(u8, buffer, 0x0);
};

GT_STRUCT(Object_08A1D910_destination_read_field, 0x8) {
    GT_STRUCT_BEGIN(Object_08A1D910_destination_read_field, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A1E0BC_4, 0xc) {
    GT_STRUCT_BEGIN(Object_08A1E0BC_4, 0xc)
    GT_MEMBER(u32[2], f0, 0x0);
    GT_MEMBER(u32, name_list, 0x8);
};

GT_STRUCT(Object_08A1E4B4_4, 0x18) {
    GT_STRUCT_BEGIN(Object_08A1E4B4_4, 0x18)
    GT_MEMBER(u32[3], f0, 0x0);
    GT_MEMBER(u32, switch_object, 0xc);
    GT_MEMBER(u32, f10, 0x10);
    GT_MEMBER(u32, array, 0x14);
};

GT_STRUCT(Object_08A1E4B4_table, 0x18) {
    GT_STRUCT_BEGIN(Object_08A1E4B4_table, 0x18)
    GT_MEMBER(u32, f14, 0x14);
};

GT_STRUCT(Object_08A1E4B4_table_v2, 0x18) {
    GT_STRUCT_BEGIN(Object_08A1E4B4_table_v2, 0x18)
    GT_MEMBER(Ptr<Object_08A1E4B4_table_v2_14>, f14, 0x14);
};

GT_STRUCT(Object_08A1E4B4_table_v2_14, 0x0) {
    GT_STRUCT_BEGIN(Object_08A1E4B4_table_v2_14, 0x0)
};

GT_STRUCT(Object_08A1EC18, 0x24) {
    GT_STRUCT_BEGIN(Object_08A1EC18, 0x24)
    GT_MEMBER(u8[32], f0, 0x0);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(Object_08A1EC18_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A1EC18_2, 0x4)
    GT_MEMBER(Ptr<Object_0880D054_2>, f0, 0x0);
};

GT_STRUCT(Object_08A1EC18_3, 0x4) {
    GT_STRUCT_BEGIN(Object_08A1EC18_3, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A1EC18_4, 0x4) {
    GT_STRUCT_BEGIN(Object_08A1EC18_4, 0x4)
    GT_MEMBER(Ptr<Object_0880D054_2>, f0, 0x0);
};

GT_STRUCT(Object_08A1EC18_5, 0x4) {
    GT_STRUCT_BEGIN(Object_08A1EC18_5, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A1ED00_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A1ED00_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A1F174_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A1F174_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A1F174_first_source, 0x4) {
    GT_STRUCT_BEGIN(Object_08A1F174_first_source, 0x4)
    GT_MEMBER(u32, reset_value, 0x0);
};

GT_STRUCT(Object_08A1F174_second_source, 0x4) {
    GT_STRUCT_BEGIN(Object_08A1F174_second_source, 0x4)
    GT_MEMBER(u32, reset_value, 0x0);
};

GT_STRUCT(Object_08A1F328_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A1F328_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A1F328_object_handle, 0x4) {
    GT_STRUCT_BEGIN(Object_08A1F328_object_handle, 0x4)
    GT_MEMBER(Ptr<Object_08A1F328_object_handle_0>, f0, 0x0);
};

GT_STRUCT(Object_08A1F328_object_handle_0, 0xe0) {
    GT_STRUCT_BEGIN(Object_08A1F328_object_handle_0, 0xe0)
    GT_MEMBER(u32, fDC, 0xdc);
};

GT_STRUCT(Object_08A1F328_object_handle_v2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A1F328_object_handle_v2, 0x4)
    GT_MEMBER(Ptr<Object_08A1F328_object_handle_v2_0>, f0, 0x0);
};

GT_STRUCT(Object_08A1F328_object_handle_v2_0, 0xdc) {
    GT_STRUCT_BEGIN(Object_08A1F328_object_handle_v2_0, 0xdc)
    GT_MEMBER(u32, fD8, 0xd8);
};

GT_STRUCT(Object_08A1F520_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A1F520_2, 0x4)
    GT_MEMBER(Ptr<Object_08A1F520_object>, f0, 0x0);
};

GT_STRUCT(Object_08A1F520_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A1F520_object, 0x4)
    GT_MEMBER(Ptr<Object_08A1F520_object_0>, method_table, 0x0);
};

GT_STRUCT(Object_08A1F520_object_0, 0x10) {
    GT_STRUCT_BEGIN(Object_08A1F520_object_0, 0x10)
    GT_MEMBER(u32, fC, 0xc);
};

GT_STRUCT(Object_08A1F5D4_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08A1F5D4_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A1F7C0_2, 0x8) {
    GT_STRUCT_BEGIN(Object_08A1F7C0_2, 0x8)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(u32, f4, 0x4);
};

GT_STRUCT(Object_08A1F7C0_first, 0x4) {
    GT_STRUCT_BEGIN(Object_08A1F7C0_first, 0x4)
    GT_MEMBER(Ptr<Object_08A1F7C0_first_table>, method_table, 0x0);
};

GT_STRUCT(Object_08A1F7C0_first_table, 0x44) {
    GT_STRUCT_BEGIN(Object_08A1F7C0_first_table, 0x44)
    GT_MEMBER(u32, f40, 0x40);
};

GT_STRUCT(Object_08A1F7C0_second, 0x4) {
    GT_STRUCT_BEGIN(Object_08A1F7C0_second, 0x4)
    GT_MEMBER(Ptr<Object_08A1F7C0_second_table>, method_table, 0x0);
};

GT_STRUCT(Object_08A1F7C0_second_table, 0x40) {
    GT_STRUCT_BEGIN(Object_08A1F7C0_second_table, 0x40)
    GT_MEMBER(u32, f3C, 0x3c);
};

GT_STRUCT(Object_08A1F8FC_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A1F8FC_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A1FA54_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A1FA54_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A1FBA0_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A1FBA0_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A1FBA0_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A1FBA0_object, 0x4)
    GT_MEMBER(Ptr<Object_08A1FBA0_table>, method_table, 0x0);
};

GT_STRUCT(Object_08A1FBA0_table, 0x44) {
    GT_STRUCT_BEGIN(Object_08A1FBA0_table, 0x44)
    GT_MEMBER(u32, first_method, 0x3c);
    GT_MEMBER(u32, second_method, 0x40);
};

GT_STRUCT(Object_08A1FCEC_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A1FCEC_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A1FCEC_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A1FCEC_object, 0x4)
    GT_MEMBER(u32, method_table, 0x0);
};

GT_STRUCT(Object_08A1FE40_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A1FE40_2, 0x4)
    GT_MEMBER(u32, f0, 0x0);
};

GT_STRUCT(Object_08A1FF94_2, 0x4) {
    GT_STRUCT_BEGIN(Object_08A1FF94_2, 0x4)
    GT_MEMBER(Ptr<Object_08A1FF94_object>, f0, 0x0);
};

GT_STRUCT(Object_08A1FF94_object, 0x4) {
    GT_STRUCT_BEGIN(Object_08A1FF94_object, 0x4)
    GT_MEMBER(Ptr<Object_08A1FF94_object_0>, f0, 0x0);
};

GT_STRUCT(Object_08A1FF94_object_0, 0x58) {
    GT_STRUCT_BEGIN(Object_08A1FF94_object_0, 0x58)
    GT_MEMBER(u32, f54, 0x54);
};

GT_STRUCT(mActivateEvent, 0x24) {
    GT_STRUCT_BEGIN(mActivateEvent, 0x24)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
};

GT_STRUCT(mSaveDataUtilPSP, 0x1c) {
    GT_STRUCT_BEGIN(mSaveDataUtilPSP, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Ptr<Object_08ACB6A0>, member, 0x14);
    GT_MEMBER(Ptr<Object_08C1926C>, descriptor, 0x18);
};

GT_STRUCT(mStream, 0x24) {
    GT_STRUCT_BEGIN(mStream, 0x24)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(u32, f18, 0x18);
    GT_MEMBER(u8, f1C, 0x1c);
    GT_MEMBER(u8, f1D, 0x1d);
    GT_MEMBER(u8, f1E, 0x1e);
    GT_MEMBER(u32, f20, 0x20);
};

GT_STRUCT(mUsbPspCommPSP, 0x1c) {
    GT_STRUCT_BEGIN(mUsbPspCommPSP, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(u32, f14, 0x14);
    GT_MEMBER(Ptr<Object_08C1919C>, listener, 0x18);
};

GT_STRUCT(mVoucher, 0x1c) {
    GT_STRUCT_BEGIN(mVoucher, 0x1c)
    GT_MEMBER(u32, method_table, 0x0);
    GT_MEMBER(u32, class_id, 0xc);
    GT_MEMBER(Object_08A1BF20_handle, handle, 0x14);
};

}  // namespace gt::game
