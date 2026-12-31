// Functions from 08AB0000 on, in address order.
#include "gt/globals/08CB3.hpp"
#include "gt/globals/08CD3.hpp"
#include "gt/globals/08CD5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D07.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08AB0068u, convert_to_new_ushort_holder, Void, (Game &game, Ptr<u32> out, Ptr<Object_08AA2508_1> source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    convert_to_ushort_holder(game, out, source);
}

GT_FUNCTION(0x08AB00A8u, init_and_convert_to_ushort, Word, (Game &game, Ptr<u32> self, Ptr<Object_08AA2508_1> arg)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    return convert_to_ushort_holder(game, self, arg);
}

// 0x08AB01CC: allocate 0x18, construct with arg_word & 0xFFFF, sink 0x08A76AB4.
GT_FUNCTION(0x08AB01CCu, make_ushort_from_low_halfword, Word, (Game &game, Ptr<u32> self, u32 arg_word)) {
    u32 arg = arg_word & 0xFFFFu;
    GT_FRAME(0x20u);
    const Ptr<hUShort> block = allocate_memory(game, 0x18u, 4u);
    hUShort_construct(game, block, arg);
    put(game, frame.at(0u), block);
    return Holder_copy(game, self, frame.at(0u));
}

GT_FUNCTION(0x08AB028Cu, hUShort_converted, Word, (Game &game, Ptr<hUShort> self, u32, Ptr<Object_08AB028C_2> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08AB028C_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, object->method_table->f48, {object}).v0;
    assign_ushort_from_low_halfword(game, &local_0, value);
    Holder_copy_3(game, self, &local_0);
    gt_core_holder_destroy(game, &local_0);
    return self;
}

GT_FUNCTION(0x08AB0300u, hUShort_copy_of_value, Word, (Game &game, Ptr<hUShort> value, Ptr<Object_08AB0300_1> object)) {
    GT_FRAME(0x20u);
    {
        u32 slot = frame.at(0x0u);
        u32 key = object->f14;
        const Ptr<hUShort> self = value;
        assign_ushort_from_low_halfword(game, slot, key);
        Holder_copy_3(game, self, slot);
        gt_core_holder_destroy(game, slot);
        return self;
    }
}

// 0x08AB0344: the same allocation shape, with 0x08AAFBF8 as the constructor.
GT_FUNCTION(0x08AB0344u, make_zero_ushort_value, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    const Ptr<hUShort> allocated = allocate_memory(game, 0x18u, 4u);
    hUShort_construct(game, allocated, 0u);
    put(game, frame.at(0u), allocated);
    return Holder_copy(game, self, frame.at(0u));
}

GT_FUNCTION(0x08AB0398u, assign_zero_ushort_to_holder, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const u32 slot = frame.at(0x0u);
    const Ptr<hUShort> node = allocate_memory(game, 0x18u, 4u);
    hUShort_construct(game, node, 0u);
    put(game, slot, node);
    Holder_copy(game, out, slot);
}

GT_FUNCTION(0x08AB03ECu, reset_holder_with_zero_ushort, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    assign_zero_ushort_to_holder(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08AB042Cu, func_08AB042C, Word, (Game &game, Ptr<hUShort> self)) {
    self->method_table = pointer_cast<Object_08AAFBB8_0>(methods_of_hUShort);
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08AB043Cu, hUShort_destroy, Word, (Game &game, Ptr<hUShort> self)) {
    self->method_table = pointer_cast<Object_08AAFBB8_0>(methods_of_hUShort);
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08AB044Cu, hUShort_destroy_and_free, Void, (Game &game, Ptr<hUShort> self)) {
    self->method_table = pointer_cast<Object_08AAFBB8_0>(methods_of_hUShort);
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08AB0588u, multiply_unsigned_halfword_field, Word, (Game &game, Ptr<Object_08AB0588> self, u32 result_holder, u32, Ptr<Object_08AB0588_3> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08AB0588_object> object = source->f0;
    const u32 field = self->f14;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 count = call_pointer(game, object->method_table->f48, {object}).v0;
    adhoc_new_integer_object(game, address_of(local_0), field * count);
    if (result_holder != address_of(local_0)) (void)gt_core_holder_reset(game, result_holder, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08AB0BC4u, get_value_as_integer, Word, (Game &game, Ptr<Object_08AB0BC4> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    adhoc_new_integer_object(game, address_of(slot), self->f14);
    if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
    return gt_core_holder_destroy(game, &slot);
}

GT_FUNCTION(0x08AB0C0Cu, pre_increment_unsigned_halfword, Word, (Game &game, Ptr<Object_08AB0C0C> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 mask = 2u == 2u ? 0xFFFFu : 0xFFu;
    u32 value = ((2u == 2u ? u32(self->f14) : u8_at(game, self + 0x14u)) + 1u) & mask;
    if (false) value = 2u == 2u ? static_cast<u32>(static_cast<s16>(value)) : static_cast<u32>(static_cast<s8>(value));
    if (2u == 2u) self->f14 = value;
    else put8(game, self + 0x14u, value);
    adhoc_new_integer_object(game, address_of(slot), value);
    {
        if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
        return gt_core_holder_destroy(game, &slot);
    }
}

GT_FUNCTION(0x08AB0C64u, pre_decrement_unsigned_halfword, Word, (Game &game, Ptr<Object_08AB0C64> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 mask = 2u == 2u ? 0xFFFFu : 0xFFu;
    u32 value = ((2u == 2u ? u32(self->f14) : u8_at(game, self + 0x14u)) + 0xFFFFFFFFu) & mask;
    if (false) value = 2u == 2u ? static_cast<u32>(static_cast<s16>(value)) : static_cast<u32>(static_cast<s8>(value));
    if (2u == 2u) self->f14 = value;
    else put8(game, self + 0x14u, value);
    adhoc_new_integer_object(game, address_of(slot), value);
    {
        if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
        return gt_core_holder_destroy(game, &slot);
    }
}

GT_FUNCTION(0x08AB0FE4u, bitwise_not_unsigned_halfword, Word, (Game &game, Ptr<Object_08AB0FE4> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    adhoc_new_integer_object(game, address_of(slot), ~u32(self->f14));
    if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
    return gt_core_holder_destroy(game, &slot);
}

GT_FUNCTION(0x08AB11D8u, hUShort_to_string, Word, (Game &game, Ptr<hUShort> result, Ptr<Object_08AB11D8_1> source)) {
    // Formats a field of `source` through a stream on the stack and assigns the text to `result`.
    GT_FRAME(0x20u);
    GT_LOCAL(u32, stream, 4u);
    func_08AAB5DC(game, &stream);
    append_unsigned_short(game, address_of(stream), source->f14);
    const Ptr<u32> text = func_08AAB540(game, &stream);
    String_copy(game, pointer_cast<Object_08B88F44>(result), text);
    const u32 data = stream;
    const u32 header = data - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const u32 count = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) String_free_block(game, header);
    }
    return result;
}

GT_FUNCTION(0x08AB12F8u, hUByte_the_class, Word, (Game &game)) {
    return g_ubyte_class_handle;
}

GT_FUNCTION(0x08AB1304u, hUByte_holder_class, Word, (Game &game)) {
    return hUByte_the_class(game);
}

GT_FUNCTION(0x08AB130Cu, hUByte_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_ubyte_class_handle = result;
    return result;
}

GT_FUNCTION(0x08AB1330u, hUByte_forget_class, Word, (Game &game)) {
    g_ubyte_class_handle = 0u;
    return ((data_h_u_byte_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x08AB137Cu, hUByte_construct, Void, (Game &game, Ptr<hUByte> object, u32 value_word)) {
    GT_FRAME(0x10u);
    {
        u32 value = value_word & 0xFFu;
        const Ptr<hUByte> self = object;
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
        if (1u == 2u) put16(game, self + 0x14u, static_cast<u16>(value));
        else self->f14 = static_cast<u8>(value);
        self->method_table = pointer_cast<Object_08AB133C_0>(methods_of_hUByte);
    }
}

// ---- 0x08AB1444: as 0x08AAFCC0 with the byte at +0x14 (lbu / sb). ----
GT_FUNCTION(0x08AB1444u, assign_tree_and_byte, Word, (Game &game, Ptr<Object_08AB1444> self, Ptr<Object_08AB1444_1> other)) {
    GT_FRAME(0x10u);
    if (self != other) {
        assign_tree(game, pointer_cast<Object_08A5B8B0>(self), pointer_cast<Object_08A5D888_1>(other));
        self->f14 = other->f14;
    }
    return self;
}

GT_FUNCTION(0x08AB1488u, func_08AB1488, Void, (Game &game, Ptr<Object_08AB1488> self, u32 value)) {
    self->f14 = value;
}

GT_FUNCTION(0x08AB1490u, hUByte_value, Void, (Game &)) {
}

GT_FUNCTION(0x08AB1498u, func_08AB1498, Word, (Game &game, Ptr<Object_08AB1498> self)) {
    return self->f14;
}

GT_FUNCTION(0x08AB14A0u, hUByte_to_bool, Word, (Game &game, Ptr<hUByte> self)) {
    return self->f14 != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08AB14B4u, hUByte_to_int16, Word, (Game &game, Ptr<hUByte> self)) {
    return self->f14;
}

GT_FUNCTION(0x08AB14BCu, hUByte_to_int32, Word, (Game &game, Ptr<hUByte> self)) {
    return self->f14;
}

GT_FUNCTION(0x08AB14C4u, hUByte_to_int64, DoubleWord, (Game &game, Ptr<hUByte> self)) {
    return pair(self->f14, 0x0u);
}

GT_FUNCTION(0x08AB14D0u, hUByte_to_uint8, Word, (Game &game, Ptr<hUByte> self)) {
    return self->f14;
}

GT_FUNCTION(0x08AB14D8u, hUByte_to_uint16, Word, (Game &game, Ptr<hUByte> self)) {
    return self->f14;
}

GT_FUNCTION(0x08AB14E0u, hUByte_to_uint32, Word, (Game &game, Ptr<hUByte> self)) {
    return self->f14;
}

GT_FUNCTION(0x08AB14E8u, hUByte_to_uint64, DoubleWord, (Game &game, Ptr<hUByte> self)) {
    return pair(self->f14, 0x0u);
}

// hBool_to_float with other constants:
GT_FUNCTION(0x08AB14F4u, hUByte_to_float, Float, (Game &game, Ptr<hUByte> self)) {
    const s32 value = self->f14;
    return static_cast<float>(value);
}

GT_FUNCTION(0x08AB1548u, hUByte_byte_address, Word, (Game &game, Ptr<hUByte> self, u32 index)) {
    u32 count;
    {
        GT_FRAME(0x10u);
        count = call_pointer(game, self->method_table->fD8, {self, index}).v0;
    }
    const u32 value = index < count ? self + 20u + index : 0u;
    return value;
}

GT_FUNCTION(0x08AB1654u, hUByte_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_class_record_ubyte, text_08CB3AF8, 0x18u, 0x08AB130Cu, 0x08AB2978u, 0x08AB1330u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08AB16B0u, func_08AB16B0, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08AB16B8u, func_08AB16B8, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08AB16C0u, func_08AB16C0, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08AB16C8u, func_08AB16C8, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08AB16D0u, hUByte_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08AB16D0_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = hUByte_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08AB17ECu, reset_and_assign, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    assign_or_insert_3(game, out, source);
}

// 0x08AB182C (a0, a1 = object): 0x08A76AB4(a0, 0x08CF6ED8); tail 0x08AB173C(a0, a1).
GT_FUNCTION(0x08AB182Cu, reset_and_assign_2, Word, (Game &game, Ptr<u32> object, u32 second)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, object, &g_empty_holder);
    }
    return assign_or_insert_3(game, object, second);
}

// 0x08AB1950: allocate 0x18, construct with arg_word & 0xFF, sink 0x08A76AB4.
GT_FUNCTION(0x08AB1950u, assign_new_byte_from_arg, Word, (Game &game, Ptr<u32> self, u32 arg_word)) {
    u32 arg = arg_word & 0xFFu;
    GT_FRAME(0x20u);
    const Ptr<hUByte> block = allocate_memory(game, 0x18u, 4u);
    hUByte_construct(game, block, arg);
    put(game, frame.at(0u), block);
    return Holder_copy(game, self, frame.at(0u));
}

GT_FUNCTION(0x08AB1A10u, hUByte_converted, Word, (Game &game, Ptr<hUByte> self, u32, Ptr<Object_08AB1A10_2> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08AB1A10_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, object->method_table->f44, {object}).v0;
    construct_byte_value_holder(game, &local_0, value);
    Holder_copy_3(game, self, &local_0);
    gt_core_holder_destroy(game, &local_0);
    return self;
}

GT_FUNCTION(0x08AB1A84u, hUByte_copy_of_value, Word, (Game &game, Ptr<hUByte> value, Ptr<Object_08AB1A84_1> object)) {
    GT_FRAME(0x20u);
    {
        u32 slot = frame.at(0x0u);
        u32 key = object->f14;
        const Ptr<hUByte> self = value;
        construct_byte_value_holder(game, slot, key);
        Holder_copy_3(game, self, slot);
        gt_core_holder_destroy(game, slot);
        return self;
    }
}

// 0x08AB1AC8: the same allocation shape, with 0x08AB137C as the constructor.
GT_FUNCTION(0x08AB1AC8u, assign_new_zero_byte_object, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    const Ptr<hUByte> allocated = allocate_memory(game, 0x18u, 4u);
    hUByte_construct(game, allocated, 0u);
    put(game, frame.at(0u), allocated);
    return Holder_copy(game, self, frame.at(0u));
}

GT_FUNCTION(0x08AB1B1Cu, construct_zero_byte_holder, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const u32 slot = frame.at(0x0u);
    const Ptr<hUByte> node = allocate_memory(game, 0x18u, 4u);
    hUByte_construct(game, node, 0u);
    put(game, slot, node);
    Holder_copy(game, out, slot);
}

GT_FUNCTION(0x08AB1B70u, reset_holder_to_zero_byte, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    construct_zero_byte_holder(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08AB1BB0u, func_08AB1BB0, Word, (Game &game, Ptr<hUByte> self)) {
    self->method_table = pointer_cast<Object_08AB133C_0>(methods_of_hUByte);
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08AB1BC0u, hUByte_destroy, Word, (Game &game, Ptr<hUByte> self)) {
    self->method_table = pointer_cast<Object_08AB133C_0>(methods_of_hUByte);
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08AB1BD0u, hUByte_destroy_and_free, Void, (Game &game, Ptr<hUByte> self)) {
    self->method_table = pointer_cast<Object_08AB133C_0>(methods_of_hUByte);
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08AB22E0u, logical_not_unsigned_byte, Word, (Game &game, Ptr<Object_08AB22E0> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    adhoc_new_bool_object(game, address_of(slot), self->f14 < 1u ? 1u : 0u);
    if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
    return gt_core_holder_destroy(game, &slot);
}

GT_FUNCTION(0x08AB2328u, negate_byte_field, Word, (Game &game, Ptr<Object_08AB2328> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    adhoc_new_integer_object(game, address_of(slot), 0u - self->f14);
    if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
    return gt_core_holder_destroy(game, &slot);
}

GT_FUNCTION(0x08AB2370u, get_value_as_integer_object, Word, (Game &game, Ptr<Object_08AB2370> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    adhoc_new_integer_object(game, address_of(slot), self->f14);
    if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
    return gt_core_holder_destroy(game, &slot);
}

GT_FUNCTION(0x08AB23B8u, pre_increment_byte_value, Word, (Game &game, Ptr<Object_08AB23B8> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 mask = 1u == 2u ? 0xFFFFu : 0xFFu;
    u32 value = ((1u == 2u ? u32(self->f14) : u8_at(game, self + 0x14u)) + 1u) & mask;
    if (false) value = 1u == 2u ? static_cast<u32>(static_cast<s16>(value)) : static_cast<u32>(static_cast<s8>(value));
    if (1u == 2u) self->f14 = value;
    else put8(game, self + 0x14u, value);
    adhoc_new_integer_object(game, address_of(slot), value);
    {
        if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
        return gt_core_holder_destroy(game, &slot);
    }
}

GT_FUNCTION(0x08AB2410u, pre_decrement_byte_value, Word, (Game &game, Ptr<Object_08AB2410> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 mask = 1u == 2u ? 0xFFFFu : 0xFFu;
    u32 value = ((1u == 2u ? u32(self->f14) : u8_at(game, self + 0x14u)) + 0xFFFFFFFFu) & mask;
    if (false) value = 1u == 2u ? static_cast<u32>(static_cast<s16>(value)) : static_cast<u32>(static_cast<s8>(value));
    if (1u == 2u) self->f14 = value;
    else put8(game, self + 0x14u, value);
    adhoc_new_integer_object(game, address_of(slot), value);
    {
        if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
        return gt_core_holder_destroy(game, &slot);
    }
}

GT_FUNCTION(0x08AB2790u, bitwise_not_value_2, Word, (Game &game, Ptr<Object_08AB2790> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    adhoc_new_integer_object(game, address_of(slot), ~u32(self->f14));
    if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
    return gt_core_holder_destroy(game, &slot);
}

GT_FUNCTION(0x08AB2984u, hUByte_to_string, Word, (Game &game, Ptr<hUByte> result, Ptr<Object_08AB2984_1> source)) {
    // Formats a field of `source` through a stream on the stack and assigns the text to `result`.
    GT_FRAME(0x20u);
    GT_LOCAL(u32, stream, 4u);
    func_08AAB5DC(game, &stream);
    append_unsigned_byte(game, address_of(stream), source->f14);
    const Ptr<u32> text = func_08AAB540(game, &stream);
    String_copy(game, pointer_cast<Object_08B88F44>(result), text);
    const u32 data = stream;
    const u32 header = data - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const u32 count = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) String_free_block(game, header);
    }
    return result;
}

GT_FUNCTION(0x08AB2AA4u, hTextReader_the_class, Word, (Game &game)) {
    return g_text_reader_class_handle;
}

GT_FUNCTION(0x08AB2AB0u, hTextReader_holder_class, Word, (Game &game)) {
    return hTextReader_the_class(game);
}

GT_FUNCTION(0x08AB2AB8u, hTextReader_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_text_reader_class_handle = result;
    return result;
}

GT_FUNCTION(0x08AB2ADCu, hTextReader_forget_class, Word, (Game &game)) {
    g_text_reader_class_handle = 0u;
    return ((data_h_text_reader_class) & 0xFFFF0000u);
}

// 0x08AB2AE8: base constructor, vtable 0x08CD5010 at +0, zero at +0x24; v0 = the vtable.
GT_FUNCTION(0x08AB2AE8u, hTextReader_construct_2, Word, (Game &game, Ptr<hTextReader> self, u32 source)) {
    GT_FRAME(0x10u);
    hStreamReader_construct_2(game, pointer_cast<hStreamReader>(self), source);
    self->method_table = methods_of_hTextReader;
    self->f24 = 0u;
    return methods_of_hTextReader;
}

GT_FUNCTION(0x08AB2B1Cu, hTextReader_construct, Void, (Game &game, Ptr<hTextReader> self, u32 source)) {
    GT_FRAME(0x10u);
    {
        hStreamReader_construct_2(game, pointer_cast<hStreamReader>(self), source);
        self->method_table = methods_of_hTextReader;
    }
    self->f24 = 0u;
}

// Counts down on message 10, then jumps to the common handler.
GT_FUNCTION(0x08AB2BECu, unread_char, Word, (Game &game, Ptr<Object_08A70D40> self, u32 value_word)) {
    if (value_word == 10u) {
        const u32 count = self->line_count - 1u;
        self->line_count = count;
    }
    return append_byte_2(game, self, value_word);
}

GT_FUNCTION(0x08AB2C0Cu, hTextReader_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_class_record_text_reader, text_08CB3B68, 0x28u, 0x08AB2AB8u, 0x08AB315Cu, 0x08AB2ADCu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08AB2C68u, hTextReader_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08AB2C68_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = hTextReader_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08AB2CD4u, hTextReader_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_08AB2CD4_1> source)) {
    const u32 object = source->text_reader;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = hTextReader_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->text_reader);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x08AB2E00u, func_08AB2E00, Word, (Game &game, u32 target, u32 source)) {
    return func_08A70ED8(game, target, source);
}

GT_FUNCTION(0x08AB2E08u, func_08AB2E08, Word, (Game &game, u32 target, u32 source)) {
    return func_08A70ED8(game, target, source);
}

GT_FUNCTION(0x08AB2E10u, func_08AB2E10, Word, (Game &game, u32 target, u32 source)) {
    return func_08A70EC8(game, target, source);
}

GT_FUNCTION(0x08AB2E18u, func_08AB2E18, Word, (Game &game, u32 target, u32 source)) {
    return func_08A70EC8(game, target, source);
}

// 0x08AB2EB0: allocate 0x28, construct with a1, sink 0x08A70EC8.
GT_FUNCTION(0x08AB2EB0u, hTextReader_new_object_for, Word, (Game &game, u32 self, u32 arg)) {
    GT_FRAME(0x20u);
    const Ptr<hTextReader> block = allocate_memory(game, 0x28u, 4u);
    hTextReader_construct(game, block, arg);
    put(game, frame.at(0u), block);
    return func_08A70EC8(game, self, frame.at(0u));
}

GT_FUNCTION(0x08AB2F70u, create_text_reader_object, Word, (Game &game, u32 object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, second, 4u);
    func_08A71E18(game, &local_0, &g_empty_holder);
    hTextReader_new_object_for_2(game, address_of(second), address_of(local_0));
    if (object != address_of(second)) gt_core_holder_reset(game, object, second);
    gt_core_holder_destroy(game, &second);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08AB2FD8u, func_08AB2FD8, Word, (Game &game, Ptr<hTextReader> self)) {
    self->method_table = methods_of_hTextReader;
    return hStreamReader_destroy_2(game, pointer_cast<hStreamReader>(self));
}

GT_FUNCTION(0x08AB2FE8u, hTextReader_destroy, Word, (Game &game, Ptr<hTextReader> self)) {
    self->method_table = methods_of_hTextReader;
    return hStreamReader_destroy_2(game, pointer_cast<hStreamReader>(self));
}

GT_FUNCTION(0x08AB2FF8u, hTextReader_destroy_and_free, Void, (Game &game, Ptr<hTextReader> self)) {
    self->method_table = methods_of_hTextReader;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A7171Cu, {self});
    }
    free_memory(game, self);
}

// Runs func_08A9E820 on the object, sets its vtable to 0x08CD5768, stores the three arguments at +0x20..+0x28 and 0 at +0x2C; returns the vtable word.
GT_FUNCTION(0x08AB34FCu, Class_08CD5768_construct, Word, (Game &game, Ptr<Object_08AB34FC> self, u32 first, u32 second, Ptr<u32> third)) {
    GT_FRAME(0x20u);
    func_08A9E820(game, pointer_cast<Object_08A9E820>(self));
    self->method_table = methods_08CD5768;
    self->target_string = first;
    self->item_count = second;
    self->items = third;
    self->index = 0u;
    return methods_08CD5768;
}

GT_FUNCTION(0x08AB35C4u, func_08AB35C4, Word, (Game &game, Ptr<Object_08AB34FC> self)) {
    self->method_table = methods_08CD5768;
    return func_08A9E848(game, address_of(self->method_table));
}

GT_FUNCTION(0x08AB35D4u, Class_08CD5768_destroy, Word, (Game &game, Ptr<Object_08AB34FC> self)) {
    self->method_table = methods_08CD5768;
    return func_08A9E848(game, address_of(self->method_table));
}

GT_FUNCTION(0x08AB35E4u, Class_08CD5768_destroy_and_free, Void, (Game &game, Ptr<Object_08AB34FC> self)) {
    self->method_table = methods_08CD5768;
    {
        GT_FRAME(0x10u);
        func_08A9E848(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08AB3618u, func_08AB3618, Word, (Game &)) {
    return 1u;
}

// Class_08CD5768_read_next_item_word(this) -> the next item of the cursor (+0x2C into the +0x28 array, +0x24 items): its virtual
// +0x3C, or 0 past the end or at a null; the cursor advances either way.
GT_FUNCTION(0x08AB3620u, Class_08CD5768_read_next_item_word, Word, (Game &game, Ptr<Object_08AB34FC> self)) {
    u32 index = self->index;
    u32 result = 0u;
    const Ptr<Object_08AB3620_item> item = self->items[index];
    if (item != 0u && static_cast<s32>(index) < static_cast<s32>(self->item_count)) {
        GT_FRAME(0x10u);
        result = call_pointer(game, item->method_table->f3C, {item}).v0;
        index = self->index;
    }
    self->index = index + 1u;
    return result;
}

// Class_08CD5768_append_text_to_target(this, a, x) -> x, after String_append_text(the word at +0x20, a, x).
GT_FUNCTION(0x08AB3D1Cu, Class_08CD5768_append_text_to_target, Word, (Game &game, Ptr<Object_08AB34FC> self, Ptr<u8> text, u32 x)) {
    {
        GT_FRAME(0x10u);
        (void)String_append_text(game, self->target_string, text, x);
    }
    return x;
}

GT_FUNCTION(0x08AB3D48u, hRegexp_the_class, Word, (Game &game)) {
    return g_regexp_class_handle;
}

GT_FUNCTION(0x08AB3D54u, hRegexp_holder_class, Word, (Game &game)) {
    return hRegexp_the_class(game);
}

GT_FUNCTION(0x08AB3D5Cu, hRegexp_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_regexp_class_handle = result;
    return result;
}

GT_FUNCTION(0x08AB3D80u, hRegexp_forget_class, Word, (Game &game)) {
    g_regexp_class_handle = 0u;
    return ((data_h_regexp_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x08AB3D8Cu, hRegexp_set_item, Void, (Game &)) {
}

GT_FUNCTION(0x08AB3D94u, hRegexp_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_class_record_regexp, text_08CB3D14, 0x28u, 0x08AB3D5Cu, 0x08AB43A8u, 0x08AB3D80u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08AB3DF0u, func_08AB3DF0, Word, (Game &game, Ptr<Object_08AB3DF0> self)) {
    return self->f18;
}

GT_FUNCTION(0x08AB3DF8u, func_08AB3DF8, Void, (Game &game, Ptr<Object_08AB3DF8> first, Ptr<Object_08AB3DF8_1> second)) {
    (void)first;
    (void)second;
    rebuild_target_and_entry_table(game, address_of(first->target), second->entry_table);
}

// ---- 0x08AB3E04: 0x08B855E0(this + 0x24); v0 = 0x08B1EA48(this + 0x14, *a1) & 0xFF. ----
GT_FUNCTION(0x08AB3E04u, assign_text_and_match, Word, (Game &game, Ptr<Object_08AB3E04> self, Ptr<u32> arg)) {
    GT_FRAME(0x10u);
    String_assign(game, address_of(self->text), arg);
    const u32 result = search_text_for_match(game, address_of(self->match), *arg);
    return result & 0xFFu;
}

GT_FUNCTION(0x08AB3EB4u, hRegexp_take_or_empty, Void, (Game &game, Ptr<u32> out, Ptr<Object_08AB3EB4_1> source)) {
    const u32 object = source->regexp;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return;
    }
    const u32 type = hRegexp_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->regexp);
        return;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
    }
    gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08AB3F60u, func_08AB3F60, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08AB3F68u, func_08AB3F68, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08AB3F70u, func_08AB3F70, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08AB3F78u, func_08AB3F78, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08AB3F80u, hRegexp_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    hRegexp_take_or_empty(game, out, source);
}

} // namespace gt::game
