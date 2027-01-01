// Functions from 08AA0000 on, in address order.
#include "gt/globals/08C8F.hpp"
#include "gt/globals/08CB2.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/shared.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08AA.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// 0x08AA03C0 (a0 = an object, f12 = a value): f12 goes to a local float at sp, 0x08AA027C(&local, object, f12) runs and
// f0 is the float the callee left in that local.
GT_FUNCTION(0x08AA03C0u, get_float_global_or_default, Float, (Game &game, u32 self, float value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    local_0 = value;
    get_float_global_by_name(game, &local_0, self);
    return local_0;
}

GT_FUNCTION(0x08AA0668u, get_int_global_or_default, Word, (Game &game, u32 text_arg, u32 value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08AA0528, local_0, 0u);
    local_0.f0 = value;
    if (false) {
        read_int_global_by_name(game, &local_0, text_arg);
    } else {
        read_int_global_by_name(game, &local_0, text_arg);
    }
    return local_0.f0;
}

GT_FUNCTION(0x08AA0690u, query_named_global_with_keys, Word, (Game &game, u32 event, u32 name, u32 argument2, u32 argument3)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08A69B3C, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&local_8), name, frame.at(0x1u));
    const u32 found = forward_to_global_object(game, &local_8);
    const u32 text = local_8;
    if (text - 0xCu != &g_empty_string_sentinel) {
        if (static_cast<s32>(exchange_and_add(game, text - 0x4u, 0xFFFFFFFFu)) <= 0)
            String_free_block(game, text - 0xCu);
    }
    u32 invoked = 0u;
    if (found != 0u) {
        acquire_initialized_instance(game, address_of(local_C));
        Holder_copy(game, &local_10, &g_empty_holder);
        const u32 owner = local_C;
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 handler = Ptr<Object_08AA0690_given>(get_third_member_after_lock_2(game, owner))->f0;
        if (handler == 0u) gt_core_null_object_check(game);
        Symbol_from_text(game, &local_4, name);
        lookup_named_value_by_key(game, handler, address_of(local_10), address_of(local_4));
        Symbol_release(game, &local_4.symbol);
        const u32 target = local_10;
        if (target != 0u) {
            invoked = 1u;
            call_slot(game, target, 0xCCu, {target, event, argument2, argument3});
        }
        gt_core_holder_destroy(game, &local_10);
        gt_core_holder_destroy(game, &local_C);
    }
    return invoked;
}

// read_keyed_global_float gets `value` in a frame slot; returns what the slot holds afterwards.
GT_FUNCTION(0x08AA0950u, get_keyed_global_float_or_default, Float, (Game &game, u32 first, u32 second, u32 third, float value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, slot, 0u);
    slot = value;
    read_keyed_global_float(game, &slot, first, second, third);
    return slot;
}

GT_FUNCTION(0x08AA0A18u, get_keyed_global_int_or_default, Word, (Game &game, u32 first, u32 initial, u32 second, u32 third)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08AA0984, result, 0u);
    result.f0 = initial;
    read_keyed_global_int(game, &result, first, second, third);
    return result.f0;
}

// 0x08AA0A40: a result from 0x08AA0690 on a local-prepared record, released with 0x08A5B9EC; v0 = the result.
GT_FUNCTION(0x08AA0A40u, has_keyed_global_value, Word, (Game &game, u32 self, u32 arg1, u32 arg2)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    make_zero_int_holder(game, &local_0);
    const u32 result = query_named_global_with_keys(game, address_of(local_0), self, arg1, arg2);
    gt_core_holder_destroy(game, &local_0);
    return result;
}

GT_FUNCTION(0x08AA0C74u, func_08AA0C74, Void, (Game &)) {
}

GT_FUNCTION(0x08AA0C7Cu, func_08AA0C7C, Void, (Game &)) {
}

GT_FUNCTION(0x08AA0C84u, func_08AA0C84, Void, (Game &)) {
}

GT_FUNCTION(0x08AA0C8Cu, adhoc_init_29CDAC_getMemoryDebugPoolWork, Void, (Game &)) {
}

GT_FUNCTION(0x08AA0C94u, adhoc_init_29CDAC_getMemoryDebugPoolCode, Void, (Game &)) {
}

GT_FUNCTION(0x08AA0C9Cu, adhoc_init_29CDAC_SetDebugLevel, Void, (Game &)) {
}

GT_FUNCTION(0x08AA0CA4u, adhoc_init_29CDAC_MemoryBlockDump, Void, (Game &)) {
}

// Forwards the word at the third argument unless it is the object itself.
GT_FUNCTION(0x08AA0D94u, adhoc_init_29CDAC_sym_id, Void, (Game &game, u32 self, u32, Ptr<Object_08AA0D94_2> source)) {
    if (self == source) return;
    gt_core_holder_reset(game, self, source->f0);
}

// Builds a menu item's text from a resource and two virtual calls, and stores it in the destination string.
GT_FUNCTION(0x08AA15C0u, adhoc_init_29CDAC_DumpBuiltinModule, Word, (Game &game, u32 destination)) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(Object_089E8408_current, local_20, 0x20u);
    GT_LOCAL(Object_08A76764, local_2C, 0x2Cu);
    GT_LOCAL(u32, local_34, 0x34u);
    const Ptr<Object_08A8BFFC> memory = allocate_memory(game, 0x7Cu, 4u);
    hCompiler_construct(game, memory);
    local_10 = memory;
    func_08A8C1D4(game, &local_14, address_of(local_10));
    String_from_text(game, pointer_cast<Object_08B85EB8>(&local_C), table_08C8FBD8, frame.at(3));
    hStringStream_new_object_for(game, address_of(local_18), address_of(local_C));
    u32 text = local_C;
    u32 rep = text - 0xCu;
    if (rep != &g_empty_string_sentinel) {
        const s32 left = static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
        if (left <= 0) String_free_block(game, rep);
    }
    hTextWriter_new_object_for_2(game, address_of(local_1C), address_of(local_18));
    func_08A76764(game, &local_2C, address_of(local_1C));
    const Ptr<Object_08A192D4_1> window = local_14;
    if (window == 0u) gt_core_null_object_check(game);
    String_from_text(game, frame.at(8), text_08CB2A58, frame.at(2));
    func_08A76724(game, &local_20, frame.at(8));
    assign_value_to_path(game, window, address_of(local_2C), address_of(local_20));
    destroy_symbol_vector(game, &local_20.f0[0]);
    text = word(game, frame.at(8));
    rep = text - 0xCu;
    if (rep != &g_empty_string_sentinel) {
        const s32 left = static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
        if (left <= 0) String_free_block(game, rep);
    }
    u32 object = local_18;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<u8> first = call_pointer(game, Ptr<Object_08AA15C0_object>(object)->f0->fDC, {object, 0u}).v0;
    object = local_18;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 second = call_pointer(game, Ptr<Object_08AA15C0_object_v2>(object)->f0->fD8, {object}).v0;
    GT_LOCAL(u32, result, 4u);
    make_holder_from_source(game, address_of(result), first, second, 0x10u);
    if (destination != address_of(result)) gt_core_holder_reset(game, destination, result);
    gt_core_holder_destroy(game, &result);
    gt_core_holder_destroy(game, &local_34);
    gt_core_holder_destroy(game, &local_1C);
    gt_core_holder_destroy(game, &local_18);
    return gt_core_holder_destroy(game, &local_14);
}

GT_FUNCTION(0x08AA18F0u, write_byte_through_vtable, Void, (Game &game, Ptr<Object_08AA18F0> self, u32 byte_value)) {
    GT_FRAME(0x20u);
    {
        u32 slot = frame.at(0x0u);
        const Ptr<Object_08AA18F0_vtable> vtable = self->method_table;
        put8(game, slot, byte_value);
        call_pointer(game, vtable->write_byte_method, {self, slot, 1u});
    }
}

// write_int8(this, byte): the byte is stored on the frame and this's virtual slot 0x10C runs as (this, &byte, 1). v0 / v1 / f0 are the call's.
// Branches: none, the function is straight-line.
GT_FUNCTION(0x08AA195Cu, write_int8, Void, (Game &game, Ptr<Object_08AA195C> self, u32 byte_value)) {
    GT_FRAME(0x20u);
    put8(game, frame.at(0u), static_cast<u8>(byte_value));
    call_pointer(game, self->method_table->f10C, {self, frame.at(0u), 1u});
}

GT_FUNCTION(0x08AA199Cu, write_byte_via_vtable, Void, (Game &game, Ptr<Object_08AA199C> self, u32 byte_value)) {
    GT_FRAME(0x20u);
    {
        u32 slot = frame.at(0x0u);
        const Ptr<Object_08AA199C_vtable> vtable = self->method_table;
        put8(game, slot, byte_value);
        call_pointer(game, vtable->write_byte_method, {self, slot, 1u});
    }
}

// 0x08AA1A8C: value_word's low 16 bits are split big-endian into the two bytes at sp+0 and sp+1, and the object's vtable
// entry at +0x10C is called with self = the object, value_word = that buffer, a2 = 2 (v0 is its result).
GT_FUNCTION(0x08AA1A8Cu, write_uint16_big_endian, Void, (Game &game, Ptr<Object_08AA1A8C> self, u32 value_word)) {
    GT_FRAME(0x20u);
    const u32 value = value_word & 0xFFFFu;
    put8(game, frame.at(0x0u), value >> 8);
    put8(game, frame.at(0x1u), value);
    call_pointer(game, self->method_table->f10C, {self, frame.at(0x0u), 2u});
}

// write_int32_big_endian(this, value) -> the virtual +0x10C (this, value as 4 big-endian bytes, 4).
GT_FUNCTION(0x08AA1B3Cu, write_int32_big_endian, Void, (Game &game, Ptr<Object_08AA1B3C> self, u32 value)) {
    GT_FRAME(0x20u);
    for (u32 i = 0; i < 4u; ++i)
        put8(game, frame.at(i), static_cast<u8>(static_cast<s32>(value) >> (24u - 8u * i)));
    call_pointer(game, self->method_table->f10C, {self, frame.at(0u), 4u});
}

// write_uint32_big_endian(this, value) -> the virtual +0x10C (this, value as 4 big-endian bytes, 4) — the
// unsigned twin of write_int32_big_endian.
GT_FUNCTION(0x08AA1BE4u, write_uint32_big_endian, Void, (Game &game, Ptr<Object_08A71B00> self, u32 value)) {
    GT_FRAME(0x20u);
    for (u32 i = 0; i < 4u; ++i) put8(game, frame.at(i), static_cast<u8>(value >> (24u - 8u * i)));
    call_pointer(game, self->f0->f10C, {self, frame.at(0u), 4u});
}

// 0x08AA1C8C (a0 = the object, a2 = the low word, a3 = the high word): the eight bytes at sp hold the 64-bit pair (a3 << 32 | a2), most
// significant byte first (the bit index runs from 0x38 down to 0); the bytes beyond 32 bits come from a3 arithmetically shifted, the others from
// a2 (a logical shift; the ORed `a3 << 1` term shifted up by the complement only sets bits the byte store drops). The object's virtual +0x10C is
// then called with (object, sp, 8).
GT_FUNCTION(0x08AA1C8Cu, write_int64_big_endian, Void, (Game &game, Ptr<Object_08AA1C8C> object, Ptr<Object_08AA1C8C_1>, u32 low_word, u32 high_word)) {
    GT_FRAME(0x20u);
    const u32 bytes = frame.at(0u);
    const u32 doubled = high_word << 1;
    for (u32 index = 0; index < 8u; ++index) {
        const u32 bit = 0x38u - 0x8u * index;
        u32 packed = (doubled << (~bit & 31u)) | (low_word >> (bit & 31u));
        if ((bit & 0x20u) != 0u) packed = static_cast<u32>(static_cast<s32>(high_word) >> (bit & 31u));
        put8(game, bytes + index, packed);
    }
    const u32 handler = object->method_table->f10C;
    call_pointer(game, handler, {object, bytes, 0x8u});
}

// 0x08A78BE8: the object at *a1 (null-checked) answers its virtual at slot 0x24, func_08A924F0 converts that into the slot at sp+4,
// which is assigned to the output object unless it is that slot, then destroyed.
// 0x08AA1CF8: the virtual at slot 0x110 of *object fills eight bytes; they are assembled big-endian into the 64-bit value stored at a1.
GT_FUNCTION(0x08AA1CF8u, read_int64_big_endian, Void, (Game &game, u32 object, Ptr<Object_08AA1CF8_1> out)) {
    GT_FRAME(0x20u);
    call_virtual(game, object, 0x110u, {object, frame.at(0), 8u});
    out->f0 = 0u;
    out->f4 = 0u;
    u32 low = 0u;
    u32 high = 0u;
    for (u32 index = 0u; index < 8u; ++index) {
        const u32 next_high = (low >> 24) | (high << 8);
        const u32 next_low = (low << 8) | u8_at(game, frame.at(index));
        low = next_low;
        high = next_high;
    }
    out->f0 = low;
    out->f4 = high;
}

// write_uint64_big_endian(stream = a0, value = a2 (low word), a3 (high word)): writes the 64-bit value big-endian: byte i (0..7) = bits 56 - 8 i .. 63 - 8 i of a3:a2 (the original builds each with a funnel shift (a2 >> n) | ((a3 << 1) << (31 - n)), or a3 >> n for n >= 32), into 8 bytes at sp, then stream->vtable[0x10C](stream, sp, 8); v0 is that call's.
GT_FUNCTION(0x08AA1D7Cu, write_uint64_big_endian, Void, (Game &game, u32 stream, u32, u32 low, u32 high)) {
    GT_FRAME(0x20u);
    u32 at = 0u;
    for (s32 shift = 0x38; shift != -8; shift -= 8) {
        const u32 n = static_cast<u32>(shift) & 31u;
        u32 part = (low >> n) | ((high << 1) << (~static_cast<u32>(shift) & 31u));
        if ((static_cast<u32>(shift) & 0x20u) != 0u) part = high >> n;
        put8(game, frame.at(at), part);
        ++at;
    }
    call_virtual(game, stream, 0x10Cu, {stream, frame.at(0u), 8u});
}

GT_FUNCTION(0x08AA1E6Cu, func_08AA1E6C, Void, (Game &game, Ptr<Object_08A71B00> self, float value)) {
    // `mfc1 a1, f12`: the float's bits
    write_uint32_big_endian(game, self, std::bit_cast<u32>(value));
}

GT_FUNCTION(0x08AA1EA4u, func_08AA1EA4, Void, (Game &game, u32 stream, Ptr<Object_08AA1EA4_1> object, u32 low, u32 high)) {
    write_uint64_big_endian(game, stream, object, low, high);
}

// write_string(this, const string *s): write_variable_length_integer(this, s's length), then this's virtual +0x10C(data,
// length).
GT_FUNCTION(0x08AA1EE4u, write_string, Void, (Game &game, Ptr<Object_08A71B00> self, Ptr<u32> text)) {
    const u32 length = word(game, *text - 12u);
    {
        GT_FRAME(0x10u);
        (void)write_variable_length_integer(game, self, length);
    }
    call_pointer(game, self->f0->f10C, {self, *text, length});
}

GT_FUNCTION(0x08AA1FE8u, make_long_value, Void, (Game &game, u32 self, u32 argument, u32 first, u32 second)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, holder, 0u);
    (void)new_long_holder_from_words(game, &holder, argument, first, second);
    (void)Holder_copy_3(game, self, &holder);
    gt_core_holder_destroy(game, &holder);
}

// Stores vtable 0x08CBE0E0 at self, calls 0x08B35254 on the pointer at self+0x14 when it is set, then tail-calls 0x08A780B0 on self.
GT_FUNCTION(0x08AA2028u, make_short_value, Void, (Game &game, u32 value, u32 key_value)) {
    GT_FRAME(0x20u);
    {
        u32 slot = frame.at(0x0u);
        u32 key = static_cast<u32>(static_cast<s32>(static_cast<s16>((key_value))));
        const u32 self = value;
        make_short_object_2(game, slot, key);
        Holder_copy_3(game, self, slot);
        gt_core_holder_destroy(game, slot);
    }
}

GT_FUNCTION(0x08AA206Cu, store_signed_byte_holder, Void, (Game &game, u32 self, u32 value)) {
    GT_FRAME(0x20u);
    const u32 holder = frame.at(0x0u);
    const u32 signed_byte = static_cast<u32>(static_cast<s32>(static_cast<s8>(value)));
    store_new_byte_holder(game, holder, signed_byte);
    Holder_copy_3(game, self, holder);
    gt_core_holder_destroy(game, holder);
}

// assign_integer_object(this) -> this, with a temporary built by adhoc_new_integer_object (as assign_float_object).
GT_FUNCTION(0x08AA20F4u, assign_integer_object, Void, (Game &game, u32 self, u32 value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)adhoc_new_integer_object(game, address_of(local_0), value);
    (void)Holder_copy_3(game, self, &local_0);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08AA2508u, convert_object_to_ushort_holder, Void, (Game &game, u32 self, Ptr<Object_08AA2508_1> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08AA2508_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, object->method_table->f48, {object}).v0;
    assign_ushort_from_low_halfword(game, &local_0, value);
    Holder_copy_3(game, self, &local_0);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08AA257Cu, convert_to_short_value, Void, (Game &game, u32 self, Ptr<Object_08AA257C_1> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08AA257C_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, object->method_table->f38, {object}).v0;
    make_short_object_2(game, &local_0, value);
    Holder_copy_3(game, self, &local_0);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08AA25F0u, func_08AA25F0, Void, (Game &game, u32 self, Ptr<Object_08AA25F0_1> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08AA25F0_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, object->method_table->f44, {object}).v0;
    construct_byte_value_holder(game, &local_0, value);
    Holder_copy_3(game, self, &local_0);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08AA2664u, convert_to_byte_value, Void, (Game &game, u32 self, Ptr<Object_08A95E4C_1> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A95E4C_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, object->method_table->f34, {object}).v0;
    store_new_byte_holder(game, &local_0, value);
    Holder_copy_3(game, self, &local_0);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08AA26D8u, assign_bool_from_holder, Void, (Game &game, u32 self, Ptr<Object_08A977E4_1> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A977E4_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, object->method_table->f30, {object}).v0;
    adhoc_new_bool_object(game, address_of(local_0), value);
    Holder_copy_3(game, self, &local_0);
    gt_core_holder_destroy(game, &local_0);
}

// The slot at a1 holds an object (gt_core_null_object_check asserts when it is empty); the object's vtable slot 0x5C is called with
// (this, object). The result is this.
GT_FUNCTION(0x08AA274Cu, get_held_symbol, Word, (Game &game, u32 value, Ptr<Object_08AA274C_1> slot)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08AA274C_obj> obj = slot->f0;
        if (obj == 0u) gt_core_null_object_check(game);
        const u32 fn = obj->f0->f5C;
        call_pointer(game, fn, {value, obj});
    }
    return value;
}

// Same as get_held_symbol with vtable slot 0x0C.
GT_FUNCTION(0x08AA27FCu, copy_held_string, Word, (Game &game, u32 value, Ptr<Object_08AA27FC_1> slot)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08AA27FC_obj> obj = slot->f0;
        if (obj == 0u) gt_core_null_object_check(game);
        const u32 fn = obj->f0->fC;
        call_pointer(game, fn, {value, obj});
    }
    return value;
}

// ---- 0x08AA2B40: obj = this->+0 (0x08A5BB7C(0x08CB2B50) when null); v0 = seb(vtable[0xF] of obj)(obj). ----
GT_FUNCTION(0x08AA2B40u, get_held_int8, Word, (Game &game, Ptr<Object_08AA2B40> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AA2B40_object> object = self->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08AA2B40_vtable> vtable = object->method_table;
    const u32 answer = call_pointer(game, vtable->f3C, {object}).v0;
    return static_cast<u32>(static_cast<s32>(static_cast<s8>(answer)));
}

GT_FUNCTION(0x08AA2B88u, make_unsigned_byte_value, Void, (Game &game, u32 value, u32 key_word)) {
    GT_FRAME(0x20u);
    {
        u32 slot = frame.at(0x0u);
        u32 key = key_word & 0xFFu;
        const u32 self = value;
        construct_byte_value_holder(game, slot, key);
        Holder_copy_3(game, self, slot);
        gt_core_holder_destroy(game, slot);
    }
}

GT_FUNCTION(0x08AA2BCCu, make_unsigned_short_value, Word, (Game &game, u32 value, u32 key_word)) {
    GT_FRAME(0x20u);
    {
        u32 slot = frame.at(0x0u);
        u32 key = key_word & 0xFFFFu;
        const u32 self = value;
        assign_ushort_from_low_halfword(game, slot, key);
        Holder_copy_3(game, self, slot);
        gt_core_holder_destroy(game, slot);
        return self;
    }
}

// assign_uint_object(this) -> this, with a temporary built by hUInt_new_object_for_2 (as assign_float_object).
GT_FUNCTION(0x08AA2C10u, assign_uint_object, Void, (Game &game, u32 self, u32 value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)hUInt_new_object_for_2(game, &local_0, value);
    (void)Holder_copy_3(game, self, &local_0);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08AA2C50u, assign_long_object, Word, (Game &game, u32 self, u32 argument, u32 low, u32 high)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, holder, 0u);
    (void)adhoc_new_long_object(game, &holder, argument, low, high);
    (void)Holder_copy_3(game, self, &holder);
    gt_core_holder_destroy(game, &holder);
    return self;
}

GT_FUNCTION(0x08AA2C90u, assign_float_object, Void, (Game &game, u32 self, float value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)adhoc_new_float_object(game, address_of(local_0), value);
    (void)Holder_copy_3(game, self, &local_0);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08AA2CD0u, assign_double_value, Void, (Game &game, u32 self, u32 argument, u32 first, u32 second)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, holder, 0u);
    (void)construct_double_holder_in_place(game, &holder, argument, first, second);
    (void)Holder_copy_3(game, self, &holder);
    gt_core_holder_destroy(game, &holder);
}

// assign_new_string(this) -> this, with a temporary built by StringObject_make and filled by
// Holder_copy_3(this, &local).
GT_FUNCTION(0x08AA2D50u, assign_new_string, Void, (Game &game, u32 self, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)StringObject_make(game, &local_0, source);
    (void)Holder_copy_3(game, self, &local_0);
    gt_core_holder_destroy(game, &local_0);
}

// assign_symbol_object: an object of 0x18 bytes is built at a fresh block, its vtable set, then used and freed; v0 = a0.
GT_FUNCTION(0x08AA2D90u, assign_symbol_object, Word, (Game &game, u32 result, Ptr<u32> source)) {
    GT_FRAME(0x30u);
    const u32 sp = frame.at(0u);
    const Ptr<u32> slot = sp + 4u;
    const Ptr<hSymbol> object = allocate_memory(game, 0x18u, 4u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(object));
    object->method_table = pointer_cast<u8>(methods_of_hSymbol);
    Symbol_copy(game, address_of(object->symbol_value), source);
    put(game, sp, object);
    Holder_copy(game, slot, sp);
    Holder_copy_3(game, result, slot);
    gt_core_holder_destroy(game, slot);
    return result;
}

// 0x08AA2E28 (a0 = self, a1 = count): runs 0x08AABA8C twice per element (the first only after the first element), feeds the
// second answer and the index to 0x08AAB8A0, then ends the list with 0x08AAB540 and 0x08B88F44(self, list); it drains the
// temporary list at sp+4 and returns self in v0.
GT_FUNCTION(0x08AA2E28u, build_numbered_list_string, Word, (Game &game, u32 self, s32 count)) {
    const u32 sentinel = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, slot, 4u);
    func_08AAB5DC(game, &slot);
    for (s32 i = 0; i < count; ++i) {
        if (i > 0) {
            append_c_string_3(game, address_of(slot), text_08CB2B58);
        }
        const u32 answer = append_c_string_3(game, address_of(slot), text_08CB2B5C);
        append_signed_int(game, answer, static_cast<u32>(i));
    }
    const Ptr<u32> list = func_08AAB540(game, &slot);
    String_copy(game, self, list);
    const u32 head = slot;
    const u32 node = head - 0xCu;
    if (node != sentinel) {
        const s32 r = static_cast<s32>(exchange_and_add(game, head - 4u, 0xFFFFFFFFu));
        if (r <= 0) {
            String_free_block(game, node);
        }
    }
    return self;
}

// 0x08AA2F1C (a0 = a result object, a1 = pointer to a holder): the holder (null asserts with 0x08CB2B50) fills a frame
// string through its vtable slot 0xC, 0x08A6D2D4 / 0x08A76ABC turn it into the result, the frame strings are released and
// the shared-string header is dropped through 0x08B8542C; v0 = the result object.
GT_FUNCTION(0x08AA2F1Cu, assign_string_from_holder, Void, (Game &game, u32 result, Ptr<Object_08A6C360_1> holder_pointer)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const u32 holder = holder_pointer->string;
    if (holder == 0u) gt_core_null_object_check(game);
    call_virtual(game, holder, 0xCu, {address_of(local_4), holder});
    StringObject_make(game, &local_8, &local_4);
    Holder_copy_3(game, result, &local_8);
    gt_core_holder_destroy(game, &local_8);
    const u32 text = local_4;
    const u32 header = text - 0xCu;
    if (header != &g_empty_string_sentinel) {
        if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0)
            String_free_block(game, header);
    }
}

// Appends a node to the list (head at +0, tail at +4).
GT_FUNCTION(0x08AA2FE4u, append_list_node_2, Word, (Game &game, Ptr<Object_08AA2FE4> list, Ptr<Object_08AA2FE4_1> node)) {
    if (list->head == 0u) list->head = node;
    const Ptr<Object_08AA2FE4_1> last = list->last;
    if (last != 0u) last->f4 = node;
    list->last = node;
    return last;
}

// Initialises the object and forwards with swapped arguments.
GT_FUNCTION(0x08AA3010u, func_08AA3010, Word, (Game &game, Ptr<Object_08AA3010> self, u32 list, u32 value)) {
    self->f0 = value;
    self->f4 = 0u;
    return append_list_node_2(game, list, pointer_cast<Object_08AA2FE4_1>(self));
}

GT_FUNCTION(0x08AA3028u, func_08AA3028, Void, (Game &game, Ptr<Object_08AA3028> self)) {
    self->f4 = 0u;
    self->f0 = 0u;
}

// func_08AA3034(this): +0x4 = +0x0 = 0.
GT_FUNCTION(0x08AA3034u, func_08AA3034, Void, (Game &game, Ptr<Object_08AA3034> entry)) {
    entry->f4 = 0u;
    entry->f0 = 0u;
}

// call_chained_callbacks(list, x): calls each function pointer (+0x0) of the chain {fn, next} from the pointer *list with x.
GT_FUNCTION(0x08AA3040u, call_chained_callbacks, Void, (Game &game, Ptr<Object_08AA3040> self, u32 x)) {
    GT_FRAME(0x10u);
    for (Ptr<Object_08AA3040_node> node = self->head; node != 0u; node = node->f4) (void)call_pointer(game, node->f0, {x});
}

// Wraps value as the head of a two-word record at a0 and tail-calls the handler with (list, record).
GT_FUNCTION(0x08AA3088u, func_08AA3088, Word, (Game &game, Ptr<Object_08AA3088> self, u32 list, u32 value)) {
    self->f0 = value;
    self->f4 = 0u;
    return append_list_node_2(game, list, pointer_cast<Object_08AA2FE4_1>(self));
}

// Assigns a temporary made with pi to the a0 object, then releases it.
GT_FUNCTION(0x08AA30A0u, assign_pi_float, Void, (Game &game, u32 self)) {
    const float pi = std::bit_cast<float>(0x40490FDBu);
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    adhoc_new_float_object(game, address_of(local_0), pi);
    if (self != address_of(local_0)) {
        gt_core_holder_reset(game, self, local_0);
    }
    gt_core_holder_destroy(game, &local_0);
}

// 0x08AA3568 (a0 = out, object = a holder): slot 0x54 of the holder's object answers a float, 0x08B66524 transforms it
// ($f12), 0x08A87EEC reports the answer into a stack temporary, 0x08A5BAD8 copies it to out (unless out is the
// temporary) and 0x08A5B9EC releases it; v0 is the last call's answer.
GT_FUNCTION(0x08AA3568u, Math_sin, Word, (Game &game, u32 out, u32, Ptr<Object_08AA3568_2> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 holder = object->holder;
    if (holder == 0u) gt_core_null_object_check(game);
    const float answer = call_virtual(game, holder, 0x54u, {holder}).f0;
      // the 0x08B66524u call's delay slot
    const float transformed = compute_sine_2(game, answer);
    adhoc_new_float_object(game, address_of(local_0), transformed);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// 0x08AA3758: the same as 0x08AA3568 with 0x08B66D54 in place of 0x08B66524.
GT_FUNCTION(0x08AA3758u, Math_acos, Word, (Game &game, u32 out, u32, Ptr<Object_08AA3758_2> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 holder = object->holder;
    if (holder == 0u) gt_core_null_object_check(game);
    const float answer = call_virtual(game, holder, 0x54u, {holder}).f0;
      // the 0x08B66D54u call's delay slot
    const float transformed = compute_arccosine_checked(game, answer);
    adhoc_new_float_object(game, address_of(local_0), transformed);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// 0x08AA37D4: the same as 0x08AA3568 with 0x08B65F0C in place of 0x08B66524.
GT_FUNCTION(0x08AA37D4u, Math_atan, Word, (Game &game, u32 out, u32, Ptr<Object_08AA37D4_2> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 holder = object->holder;
    if (holder == 0u) gt_core_null_object_check(game);
    const float answer = call_virtual(game, holder, 0x54u, {holder}).f0;
      // the 0x08B65F0Cu call's delay slot
    const float transformed = compute_arctangent_2(game, answer);
    adhoc_new_float_object(game, address_of(local_0), transformed);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// 0x08AA3CD8: the same as 0x08AA3568 with 0x08B6759C in place of 0x08B66524.
GT_FUNCTION(0x08AA3CD8u, Math_log10, Word, (Game &game, u32 out, u32, Ptr<Object_08AA3CD8_2> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 holder = object->holder;
    if (holder == 0u) gt_core_null_object_check(game);
    const float answer = call_virtual(game, holder, 0x54u, {holder}).f0;
      // the 0x08B6759Cu call's delay slot
    const float transformed = apply_constant_mode_2(game, answer);
    adhoc_new_float_object(game, address_of(local_0), transformed);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// 0x08AA3E4C: the same as 0x08AA3568 with 0x08B664A0 in place of 0x08B66524.
GT_FUNCTION(0x08AA3E4Cu, Math_round, Word, (Game &game, u32 out, u32, Ptr<Object_08AA3E4C_2> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 holder = object->holder;
    if (holder == 0u) gt_core_null_object_check(game);
    const float answer = call_virtual(game, holder, 0x54u, {holder}).f0;
      // the 0x08B664A0u call's delay slot
    const float transformed = round_float(game, answer);
    adhoc_new_float_object(game, address_of(local_0), transformed);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace gt::game
