// Functions from 08A94000 on, in address order.
#include "gt/globals/08CB2.hpp"
#include "gt/globals/08CBC.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CD2.hpp"
#include "gt/globals/08CD3.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D07.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x08A94074 (72 B): vtable, two sub-objects, zero +0x24, then tail-calls 0x08A93DD4(a0).
GT_FUNCTION(0x08A94074u, hByteStream_construct_4, Word, (Game &game, Ptr<hByteStream> self)) {
    GT_FRAME(0x10u);
    hStream_construct(game, pointer_cast<Object_08A719F0>(self));
    self->method_table = pointer_cast<Object_08A93698_0>(methods_of_hByteStream);
    Holder_make_empty(game, self + 0x1Cu);
    func_08A94CE8(game, self + 0x20u);
    self->cursor = 0u;
    frame.close();
    return open_empty_buffer(game, self);
}

// A new 0x28-byte object (allocate_memory(0x28, 4), constructed by hByteStream_construct(it, a1)) handed to
// func_08A71E10(self, &it).
GT_FUNCTION(0x08A9411Cu, hByteStream_new_object_for_2, Void, (Game &game, u32 self, u32 argument)) {
    GT_FRAME(0x20u);
    const Ptr<hByteStream> object = allocate_memory(game, 0x28u, 4u);
    hByteStream_construct(game, object, argument);
    put(game, frame.at(0u), object);
    func_08A71E10(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A9417Cu, hByteStream_new_object, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    const Ptr<hByteStream> block = allocate_memory(game, 0x28u, 4u);
    hByteStream_construct_2(game, block);
    put(game, frame.at(0u), block);
    const u32 result = func_08A71E10(game, self, frame.at(0u));
    return result;
}

GT_FUNCTION(0x08A941CCu, hByteStream_new_object_2, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<hByteStream> object = allocate_memory(game, 0x28u, 0x4u);
    hByteStream_construct_2(game, object);
    put(game, frame.at(0u), object);
    func_08A71E10(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A9421Cu, hByteStream_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    hByteStream_new_object_2(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// hByteStream_destroy_and_free(this): vtable 0x08CD3B28, reset_stream_state(this), the holders +0x20 and +0x1C released (gt_core_holder_destroy),
// func_08A72308(this), then free_memory(this, 40, 4) (tail call).
GT_FUNCTION(0x08A942E4u, hByteStream_destroy_and_free, Void, (Game &game, Ptr<hByteStream> self)) {
    self->method_table = pointer_cast<Object_08A93698_0>(methods_of_hByteStream);
    {
        GT_FRAME(0x10u);
        (void)reset_stream_state(game, self);
        (void)gt_core_holder_destroy(game, self + 32u);
        (void)gt_core_holder_destroy(game, address_of(self->holder));
        (void)func_08A72308(game, pointer_cast<hStream>(self));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08A94454u, hByteData_the_class, Word, (Game &game)) {
    return g_byte_data_class_handle;
}

GT_FUNCTION(0x08A94460u, hByteData_holder_class, Word, (Game &game)) {
    return hByteData_the_class(game);
}

GT_FUNCTION(0x08A94468u, hByteData_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_byte_data_class_handle = result;
    return result;
}

GT_FUNCTION(0x08A9448Cu, hByteData_forget_class, Word, (Game &game)) {
    g_byte_data_class_handle = 0u;
    return ((data_h_byte_data_class) & 0xFFFF0000u);
}

// hByteData_construct_2(this = a0, first = a1, count = a2, pointer = a3): 0x08A76ACC, vtable 0x08CBE0E0, +0x14 = 0,
// +0x18 = +0x1C = count, +0x20 = pointer; nothing more when count is 0 (v0 = the vtable). Otherwise
// 0x08B35840(pointer, count) copies into +0x14 and the object tail-calls 0x08B79A88(buffer, first, count) when
// first is set, else 0x08B36018(buffer, 0, count).
GT_FUNCTION(0x08A94498u, hByteData_construct_2, Word, (Game &game, Ptr<hByteData> self, Ptr<u8> first, u32 count, u32 pointer)) {
    Ptr<Object_0880D054_2> buffer = 0u;
    {
        GT_FRAME(0x20u);
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
        self->method_table = pointer_cast<Object_08A93794_answer>(methods_of_hByteData);
        self->buffer = 0u;
        self->capacity = count;
        self->size = count;
        self->align = pointer;
        if (count == 0u) {
            return methods_of_hByteData;
        }
        buffer = static_cast<u32>(gt_libc_memalign(game, pointer, count));
        self->buffer = buffer;
    }
    if (first != 0u) {
        return gt_libc_memcpy(game, buffer, first, count);
    }
    return gt_libc_memset(game, address_of(buffer->buffer[0u]), 0u, count);
}

// hByteData_set_size(this, n): resize_buffer(this, n), then +0x1C = n.
GT_FUNCTION(0x08A948A8u, hByteData_set_size, Word, (Game &game, Ptr<hByteData> self, u32 n)) {
    u32 result = 0u;
    {
        GT_FRAME(0x10u);
        (void)(result = resize_buffer(game, self, n));
    }
    self->size = n;
    return result;
}

// mBlob_byte_address with other constants:
GT_FUNCTION(0x08A94928u, hByteData_byte_address, Word, (Game &game, Ptr<hByteData> self, u32 index)) {
    u32 address = 0u;
    if (index < self->size) address = self->buffer + index;
    return address;
}

// hByteData_copy_bytes(buffer, offset, const void *data, length): grows the buffer (+0x14 storage via gt_libc_memalign
// of +0x20, +0x18 capacity, +0x1C used; the old contents copied and freed) to offset + length, then copies
// data in.
GT_FUNCTION(0x08A94948u, hByteData_copy_bytes, Void, (Game &game, Ptr<hByteData> buffer, u32 offset, Ptr<u8> data, u32 length)) {
    const u32 needed = offset + length;
    {
        GT_FRAME(0x20u);
        if (buffer->capacity < needed) {
            buffer->capacity = needed;
            if (needed != 0u) {
                const Ptr<Object_0880D054_2> old = buffer->buffer;
                const Ptr<Object_0880D054_2> storage = static_cast<u32>(gt_libc_memalign(game, buffer->align, needed));
                buffer->buffer = storage;
                if (old != 0u) {
                    u32 size = buffer->capacity;
                    if (const u32 used = buffer->size; !(size < used)) size = used;
                    (void)gt_libc_memcpy(game, storage, address_of(old->buffer[0u]), size);
                    (void)gt_libc_free(game, old);
                }
                buffer->size = buffer->capacity;
            }
        }
        if (data == 0u || length == 0u) return;
    }
    gt_libc_memcpy(game, buffer->buffer + offset, data, length);
}

// append_bytes(buffer, data, length): appends `length` bytes, doubling the capacity (from 1) until
// they fit. Buffer: +0x14 bytes, +0x18 capacity, +0x1C size.
GT_FUNCTION(0x08A94A28u, append_bytes, Void, (Game &game, Ptr<hByteData> buffer, Ptr<u8> data, u32 length)) {
    GT_FRAME(0x10u);
    const u32 needed = buffer->size + length;
    u32 capacity = buffer->capacity;
    if (capacity < needed) {
        if (capacity == 0u) capacity = 1u;
        while (capacity < needed) capacity <<= 1;
        (void)resize_buffer(game, buffer, capacity);
    }
    (void)gt_libc_memcpy(game, buffer->buffer + buffer->size, data, length);
    buffer->size = length + buffer->size;
}

GT_FUNCTION(0x08A94AC8u, hByteData_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_class_record_byte_data, text_08CB2124, 0x24u, 0x08A94468u, 0x08A95A1Cu, 0x08A9448Cu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A94B24u, hByteData_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08A94B24_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = hByteData_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

// 0x08A94B90 (a0 = a container, byte_offset = a byte offset, a2 = pointer to an object): stores the object's virtual getter's
// byte result at *(container + 0x14 + byte_offset); a null object asserts with 0x08CB211C.
GT_FUNCTION(0x08A94B90u, hByteData_set_element, Word, (Game &game, Ptr<hByteData> container, u32 byte_offset, Ptr<Object_08A94B90_2> holder)) {
    GT_FRAME(0x10u);
    const Ptr<u8> target = container->buffer + byte_offset;
    const u32 object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 result = call_virtual(game, object, 0x3Cu, {object}).v0;
    *target = result;
    return result;
}

GT_FUNCTION(0x08A94CBCu, func_08A94CBC, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A94CC4u, func_08A94CC4, Void, (Game &game, Ptr<u32> target, u32 source)) {
    Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A94CCCu, func_08A94CCC, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A94CD4u, func_08A94CD4, Void, (Game &game, u32 target, u32 source)) {
    Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A94CDCu, func_08A94CDC, Word, (Game &game, Ptr<u32> target)) {
    return Holder_copy(game, target, &g_empty_holder);
}

GT_FUNCTION(0x08A94CE8u, func_08A94CE8, Void, (Game &game, Ptr<u32> target)) {
    constexpr u32 kLookupTable = &g_empty_holder; Holder_copy(game, target, kLookupTable); }

GT_FUNCTION(0x08A94CF4u, hByteData_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_08A94CF4_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = hByteData_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x08A94DA0u, hByteData_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    hByteData_take_or_empty(game, out, source);
}

// 0x08A94FAC: jal 0x08A76AB4(target, 0x08CF6ED8); then tail 0x08A94CF4(target, source).
GT_FUNCTION(0x08A94FACu, hByteData_holder_from_2, Word, (Game &game, Ptr<u32> target, u32 source)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, target, &g_empty_holder);
    }
    return hByteData_take_or_empty(game, target, source);
}

GT_FUNCTION(0x08A95050u, make_byte_data_from_source, Word, (Game &game, Ptr<u32> self, Ptr<u8> source, u32 size, u32 extra)) {
    GT_FRAME(0x30u);
    const Ptr<hByteData> record = allocate_memory(game, 0x24u, 4u);
    hByteData_construct(game, record, source, size, extra);
    put(game, frame.at(0u), record);
    return Holder_copy(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A951B8u, store_new_sized_holder, Void, (Game &game, Ptr<u32> self, u32 x)) {
    GT_FRAME(0x20u);
    const Ptr<hByteData> object = allocate_memory(game, 36u, 4u);
    (void)hByteData_construct(game, object, 0u, x, 16u);
    put(game, frame.at(0u), object);
    (void)Holder_copy(game, self, frame.at(0u));
}

// at vtable+0xD8 / +0xDC / +0xE0, then assigns the temporary to a1 and releases it.
GT_FUNCTION(0x08A95220u, concatenate_data, Word, (Game &game, Ptr<Object_08A95220> self, u32 destination, u32, Ptr<Object_08A95220_3> other)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 own = call_pointer(game, self->method_table->fD8, {self}).v0;
    const Ptr<Object_08A95220_object> object = other->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 object_size = call_pointer(game, object->method_table->fD8, {object}).v0;
    // The delay slot of `jal 0x08A951B8` copies v0 (object_size) into s5 before the call; the helper's result is
    // never read, so the value passed on below is object_size.
    store_new_sized_holder(game, &local_0, own + object_size);
    const Ptr<Object_08A95220_temporary> temporary = local_0;
    if (temporary == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A95220_holder> holder = temporary->holder;
    const Ptr<Object_08A95220_vtable> vtable = self->method_table;
    const u32 swap = holder->fE0;
    const u32 value = call_pointer(game, vtable->fDC, {self, 0u}).v0;
    call_pointer(game, swap, {temporary, 0u, value, own});
    const Ptr<Object_08A95220_again> again = local_0;
    if (again == 0u) gt_core_null_object_check(game);
    const u32 source = again->method_table->fE0;
    const Ptr<Object_08A95220_object> target = other->f0;
    if (target == 0u) gt_core_null_object_check(game);
    const u32 value2 = call_pointer(game, target->method_table->fDC, {target, 0u, value, own}).v0;
    call_pointer(game, source, {again, own, value2, object_size});
    if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
    const u32 released = gt_core_holder_destroy(game, &local_0);
    return released;
}

// store_is_data_not_equal(this, out, a2, args): a = the virtual slot 0xD8 of this[0] called with (this); o = args[0] (null: gt_core_null_object_check(D_08CB211C) first); b = the virtual slot 0xD8 of o[0] with (o). a != b: adhoc_new_bool_object(sp, 1), the holder sp copied to `out` with gt_core_holder_reset(out, sp[0]) unless it is `out`, gt_core_holder_destroy(sp).
// a == b: x = the slot 0xDC of this[0] with (this, 0); o again (args[0], null: gt_core_null_object_check(D_08CB211C) first) with its slot 0xDC as (o, 0) gives y; z = the slot 0xD8 of this[0] with (this); r = gt_libc_memcmp(x, y, z); adhoc_new_bool_object(sp + 4, r != 0); the holder sp + 4 is copied to `out` with gt_core_holder_reset(out, sp[4]) unless it is `out`; gt_core_holder_destroy(sp + 4).
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, then checked against the asm by hand, reading the branch TARGETS): the null checks of args[0] (0x08A954F4, 0x08A95538; D_08CB211C) and the unequal answers (0x08A95518 bne taken: adhoc_new_bool_object(sp, 1) and the copy of sp) never occurred, `out` equal to sp + 4 (0x08A95594) never either, and gt_libc_memcmp always returned non-zero (a1 = 1).
GT_FUNCTION(0x08A954B8u, store_is_data_not_equal, Word, (Game &game, Ptr<Object_08A954B8> self, u32 out, u32 a2, Ptr<Object_08A954B8_3> args)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, p0, 0u);
    GT_LOCAL(u32, p4, 4u);
    u32 vtable = self->method_table;
    u32 slot = Ptr<Object_08A954B8_vtable_v2>(vtable)->fD8;
    const u32 first = call_pointer(game, slot, {self, out, a2}).v0;
    Ptr<Object_08A954B8_object> object = args->f0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    vtable = object->method_table;
    slot = Ptr<Object_08A954B8_vtable>(vtable)->fD8;
      // the delay slot of the jalr
    const u32 second = call_pointer(game, slot, {object}).v0;
      // the delay slot of the bne
    if (first != second) {
        adhoc_new_bool_object(game, address_of(p0), 1u);
          // the delay slot of the beq
        if (out != address_of(p0)) (void)gt_core_holder_reset(game, out, p0);
        return gt_core_holder_destroy(game, &p0);
    }
    vtable = self->method_table;
    slot = Ptr<Object_08A954B8_vtable_v2>(vtable)->fDC;
      // the delay slot of the jalr
    const Ptr<Object_08838DA8_1> x = call_pointer(game, slot, {self, 0u}).v0;
    object = args->f0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    vtable = object->method_table;
    slot = Ptr<Object_08A954B8_vtable>(vtable)->fDC;
    const Ptr<Object_08838DA8_1> y = call_pointer(game, slot, {object, 0u}).v0;
    vtable = self->method_table;
    slot = Ptr<Object_08A954B8_vtable_v2>(vtable)->fD8;
      // the delay slot of the jalr
    const u32 z = call_pointer(game, slot, {self}).v0;
    const u32 order = gt_libc_memcmp(game, x, y, z);
      // the delay slot of the jal
    adhoc_new_bool_object(game, address_of(p4), order != 0u ? 1u : 0u);
      // the delay slot of the beq
    if (out != address_of(p4)) (void)gt_core_holder_reset(game, out, p4);
    return gt_core_holder_destroy(game, &p4);
}

GT_FUNCTION(0x08A955F8u, make_empty_sized_value, Word, (Game &game, u32 value)) {
    GT_FRAME(0x20u);
    {
        u32 out = value;
        u32 slot = frame.at(0x0u);
        store_new_sized_holder(game, slot, 0u);
        if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
        return gt_core_holder_destroy(game, slot);
    }
}

// ---- 0x08A9563C: vtable 0x08CBE0E0; when this->+0x14 exists, 0x08B35254(it); tail 0x08A780B0(this). ----
GT_FUNCTION(0x08A9563Cu, hByteData_destroy_2, Word, (Game &game, Ptr<hByteData> self)) {
    const Ptr<Object_0880D054_2> inner = self->buffer;
    {
        GT_FRAME(0x10u);
        self->method_table = pointer_cast<Object_08A93794_answer>(methods_of_hByteData);
        if (inner != 0u) gt_libc_free(game, inner);
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

// hByteData_destroy_and_free(this): deleting destructor — vtable 0x08CBE0E0, the block +0x14 freed (gt_libc_free), base
// SlotObject_destroy, 36 bytes.
GT_FUNCTION(0x08A956C4u, hByteData_destroy_and_free, Void, (Game &game, Ptr<hByteData> self)) {
    self->method_table = pointer_cast<Object_08A93794_answer>(methods_of_hByteData);
    {
        GT_FRAME(0x10u);
        if (const Ptr<Object_0880D054_2> block = self->buffer; block != 0u) (void)gt_libc_free(game, block);
        SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08A95A28u, hByte_the_class, Word, (Game &game)) {
    return g_byte_class_handle;
}

GT_FUNCTION(0x08A95A34u, hByte_holder_class, Word, (Game &game)) {
    return hByte_the_class(game);
}

GT_FUNCTION(0x08A95A3Cu, hByte_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_byte_class_handle = result;
    return result;
}

GT_FUNCTION(0x08A95A60u, hByte_forget_class, Word, (Game &game)) {
    g_byte_class_handle = 0u;
    return ((data_h_byte_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A95AACu, hByte_construct, Void, (Game &game, Ptr<hByte> self, u32 value)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->f14 = static_cast<u8>(value);
    self->method_table = pointer_cast<Object_08A95A6C_0>(methods_of_hByte);
}

// ---- 0x08A95B74: as 0x08A5F4C0 with the unsigned byte at +0x14. ----
GT_FUNCTION(0x08A95B74u, assign_unsigned_byte_object, Word, (Game &game, Ptr<Object_08A95B74> self, Ptr<Object_08A95B74_1> other)) {
    GT_FRAME(0x10u);
    if (self != other) {
        assign_tree(game, pointer_cast<Object_08A5B8B0>(self), pointer_cast<Object_08A5D888_1>(other));
        self->f14 = other->f14;
    }
    return self;
}

GT_FUNCTION(0x08A95BB8u, func_08A95BB8, Void, (Game &game, Ptr<Object_08A95BB8> self, u32 value)) {
    self->f14 = value;
}

GT_FUNCTION(0x08A95BC0u, hByte_value, Void, (Game &)) {
}

// Whether the byte at +0x14 is set.
GT_FUNCTION(0x08A95BD0u, hByte_to_bool, Word, (Game &game, Ptr<hByte> self)) {
    return self->f14 != 0u ? 1u : 0u;
}

// Signed field as a 64-bit result.
GT_FUNCTION(0x08A95BF4u, hByte_to_int64, DoubleWord, (Game &game, Ptr<hByte> self)) {
    const s32 value = s8(self->f14);
    return pair(static_cast<u32>(value), static_cast<u32>(value >> 31));
}

GT_FUNCTION(0x08A95C04u, hByte_to_uint8, Word, (Game &game, Ptr<hByte> self)) {
    return self->f14;
}

GT_FUNCTION(0x08A95C0Cu, hByte_to_uint16, Word, (Game &game, Ptr<hByte> self)) {
    return self->f14;
}

GT_FUNCTION(0x08A95C14u, hByte_to_uint32, Word, (Game &game, Ptr<hByte> self)) {
    return self->f14;
}

// Byte field, zero-extended to 64 bits.
GT_FUNCTION(0x08A95C1Cu, hByte_to_uint64, DoubleWord, (Game &game, Ptr<hByte> self)) {
    const u32 value = self->f14;
    return pair(value, 0u);
}

// Integer field converted to float.
GT_FUNCTION(0x08A95C2Cu, hByte_to_float, Float, (Game &game, Ptr<hByte> self)) {
    const s32 value = s8(self->f14);
    return static_cast<float>(value);
}

GT_FUNCTION(0x08A95C3Cu, hByte_to_double, Word, (Game &game, Ptr<hByte> self)) {
    GT_FRAME(0x10u);
    return static_cast<u32>(convert_int_to_double(game, static_cast<u32>(static_cast<s32>(static_cast<s8>(self->f14)))));
}

GT_FUNCTION(0x08A95C58u, hByte_byte_address, Word, (Game &game, Ptr<hByte> self, u32 index)) {
    u32 count;
    {
        GT_FRAME(0x10u);
        count = call_pointer(game, self->method_table->fD8, {self, index}).v0;
    }
    const u32 value = index < count ? self + 20u + index : 0u;
    return value;
}

GT_FUNCTION(0x08A95D64u, hByte_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_class_record_byte, text_08CB21F0, 0x18u, 0x08A95A3Cu, 0x08A97060u, 0x08A95A60u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A95DC0u, func_08A95DC0, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A95DC8u, func_08A95DC8, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A95DD0u, func_08A95DD0, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A95DD8u, func_08A95DD8, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A95DE0u, hByte_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08A95DE0_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = hByte_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A95E4Cu, convert_to_byte_object, Word, (Game &game, Ptr<u32> out, Ptr<Object_08A95E4C_1> source)) {
    const Ptr<Object_08A95E4C_object> object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = hByte_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    convert_to_byte_value(game, address_of(made), source);
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x08A95EFCu, convert_source_to_byte_holder, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    convert_to_byte_object(game, out, source);
}

GT_FUNCTION(0x08A95F3Cu, convert_argument_to_byte_holder, Word, (Game &game, Ptr<u32> self, u32 argument_value)) {
    constexpr u32 kTableArgument = &g_empty_holder;
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, kTableArgument);
    }
    return convert_to_byte_object(game, self, argument_value);
}

// hByte_assign_value(this, holder): the byte +0x14 = the virtual +0x34 of the object *holder (gt_core_null_object_check(message) when
// null).
GT_FUNCTION(0x08A9600Cu, hByte_assign_value, Void, (Game &game, Ptr<hByte> self, Ptr<Object_08A9600C_1> holder)) {
    const Ptr<Object_08A9600C_object> object = holder->f0;
    GT_FRAME(0x10u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 result = call_pointer(game, object->method_table->f34, {object}).v0;
    self->f14 = result;
}

GT_FUNCTION(0x08A960C0u, store_new_byte_holder, Void, (Game &game, Ptr<u32> self, u32 byte_value)) {
    const u32 x = true ? static_cast<u32>(static_cast<s32>(static_cast<s8>(byte_value))) : byte_value;
    GT_FRAME(0x20u);
    const Ptr<hByte> object = allocate_memory(game, 24u, 4u);
    (void)hByte_construct(game, object, x);
    put(game, frame.at(0u), object);
    Holder_copy(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A96120u, hByte_converted, Word, (Game &game, Ptr<hByte> self, u32, Ptr<Object_08A96120_2> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A96120_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, object->method_table->f34, {object}).v0;
    store_new_byte_holder(game, &local_0, value);
    Holder_copy_3(game, self, &local_0);
    gt_core_holder_destroy(game, &local_0);
    return self;
}

// hByte_copy_of_value(out, const source *s) -> out, given (Holder_copy_3) the value store_new_byte_holder makes of the
// signed byte +0x14.
GT_FUNCTION(0x08A96194u, hByte_copy_of_value, Word, (Game &game, Ptr<hByte> out, Ptr<Object_08A96194_1> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)store_new_byte_holder(game, &local_0, static_cast<u32>(source->f14));
    (void)Holder_copy_3(game, out, &local_0);
    (void)gt_core_holder_destroy(game, &local_0);
    return out;
}

// 0x08A961D8: the same allocation shape, with 0x08A95AAC as the constructor.
GT_FUNCTION(0x08A961D8u, make_zero_holder, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    const Ptr<hByte> allocated = allocate_memory(game, 0x18u, 4u);
    hByte_construct(game, allocated, 0u);
    put(game, frame.at(0u), allocated);
    return Holder_copy(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A9622Cu, store_new_zero_holder, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const u32 slot = frame.at(0x0u);
    const Ptr<hByte> node = allocate_memory(game, 0x18u, 4u);
    hByte_construct(game, node, 0u);
    put(game, slot, node);
    Holder_copy(game, out, slot);
}

GT_FUNCTION(0x08A96280u, make_zero_value, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    store_new_zero_holder(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08A962C0u, func_08A962C0, Word, (Game &game, Ptr<hByte> self)) {
    self->method_table = pointer_cast<Object_08A95A6C_0>(methods_of_hByte);
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A962D0u, hByte_destroy, Word, (Game &game, Ptr<hByte> self)) {
    self->method_table = pointer_cast<Object_08A95A6C_0>(methods_of_hByte);
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A962E0u, hByte_destroy_and_free, Void, (Game &game, Ptr<hByte> self)) {
    self->method_table = pointer_cast<Object_08A95A6C_0>(methods_of_hByte);
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    free_memory(game, self);
}

// is_zero_4(this, holder *out): out = a bool value (adhoc_new_bool_object): whether the byte +0x14 is
// zero (sltiu 1 of the sign-extended byte).
GT_FUNCTION(0x08A969C8u, is_zero_4, Void, (Game &game, Ptr<Object_08A969C8> self, u32 out)) {
    const auto value = s32(self->f14);
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)adhoc_new_bool_object(game, address_of(local_0), value == 0 ? 1u : 0u);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A96AA0u, increment_signed_byte_prefix, Word, (Game &game, Ptr<Object_08A96AA0> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 mask = 1u == 2u ? 0xFFFFu : 0xFFu;
    u32 value = ((1u == 2u ? u32(self->f14) : u8_at(game, self + 0x14u)) + 1u) & mask;
    if (true) value = 1u == 2u ? static_cast<u32>(static_cast<s16>(value)) : static_cast<u32>(static_cast<s8>(value));
    if (1u == 2u) self->f14 = value;
    else put8(game, self + 0x14u, value);
    adhoc_new_integer_object(game, address_of(slot), value);
    {
        if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
        return gt_core_holder_destroy(game, &slot);
    }
}

GT_FUNCTION(0x08A96AF8u, decrement_signed_byte_prefix, Word, (Game &game, Ptr<Object_08A96AF8> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 mask = 1u == 2u ? 0xFFFFu : 0xFFu;
    u32 value = ((1u == 2u ? u32(self->f14) : u8_at(game, self + 0x14u)) + 0xFFFFFFFFu) & mask;
    if (true) value = 1u == 2u ? static_cast<u32>(static_cast<s16>(value)) : static_cast<u32>(static_cast<s8>(value));
    if (1u == 2u) self->f14 = value;
    else put8(game, self + 0x14u, value);
    adhoc_new_integer_object(game, address_of(slot), value);
    {
        if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
        return gt_core_holder_destroy(game, &slot);
    }
}

GT_FUNCTION(0x08A96BA4u, decrement_signed_byte_postfix, Word, (Game &game, Ptr<Object_08A96BA4> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 old = 1u == 4u ? self->f14
                  : 1u == 2u ? static_cast<u32>(s16_at(game, self + 0x14u))
                                : static_cast<u32>(static_cast<s8>(u8_at(game, self + 0x14u)));
    const u32 stepped = old + 0xFFFFFFFFu;
    if (1u == 4u) self->f14 = stepped;
    else if (1u == 2u) put16(game, self + 0x14u, stepped);
    else put8(game, self + 0x14u, stepped);
    adhoc_new_integer_object(game, address_of(slot), false ? stepped : old);
    {
        if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
        return gt_core_holder_destroy(game, &slot);
    }
}

GT_FUNCTION(0x08A9706Cu, hByte_to_string, Word, (Game &game, Ptr<hByte> result, Ptr<Object_08A9706C_1> source)) {
    // Formats a field of `source` through a stream on the stack and assigns the text to `result`.
    GT_FRAME(0x20u);
    GT_LOCAL(u32, stream, 4u);
    func_08AAB5DC(game, &stream);
    append_signed_byte(game, address_of(stream), static_cast<u32>(source->f14));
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

// holder_virtual56 users: build_and_apply_three_args (three arguments, message 0x08CB2268), build_and_apply_two_args (two,
// 0x08CB2284).
GT_FUNCTION(0x08A971B4u, build_and_apply_three_args, Void, (Game &game, Ptr<Object_08A971B4> self, Ptr<Object_08A971B4_1> holder, u32 x, u32 y, u32 z)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A61584_1, local_0, 0u);
    (void)Holder_make_empty(game, address_of(local_0));
    const u32 build = self->f0->f38;
    if (true) (void)call_address(game, build, {self, address_of(local_0), x, y, z});
    else (void)call_address(game, build, {self, address_of(local_0), x, y});
    const Ptr<Object_08A61584> target = holder->target;
    if (target == 0u) (void)gt_core_null_object_check(game);
    (void)func_08A61584(game, target, &local_0);
    gt_core_holder_destroy(game, &local_0.holder);
}

GT_FUNCTION(0x08A97258u, func_08A97258, Word, (Game &game, u32 target, u32 source)) {
    return func_08A86D08(game, target, source);
}

GT_FUNCTION(0x08A97284u, func_08A97284, Void, (Game &)) {
}

GT_FUNCTION(0x08A9728Cu, build_and_apply_two_args, Void, (Game &game, Ptr<Object_08A9728C> self, Ptr<Object_08A9728C_1> holder, u32 x, u32 y)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A61584_1, local_0, 0u);
    (void)Holder_make_empty(game, address_of(local_0));
    const u32 build = self->method_table->f38;
    if (false) (void)call_address(game, build, {self, address_of(local_0), x, y});
    else (void)call_address(game, build, {self, address_of(local_0), x, y});
    const Ptr<Object_08A61584> target = holder->target;
    if (target == 0u) (void)gt_core_null_object_check(game);
    (void)func_08A61584(game, target, &local_0);
    gt_core_holder_destroy(game, &local_0.holder);
}

GT_FUNCTION(0x08A97320u, func_08A97320, Word, (Game &game, u32 target, u32 source)) {
    return func_08A86D08(game, target, source);
}

GT_FUNCTION(0x08A97328u, func_08A97328, Word, (Game &game, u32 target, u32 source)) {
    return func_08A86CF8(game, target, source);
}

GT_FUNCTION(0x08A97330u, func_08A97330, Word, (Game &game, u32 target, u32 source)) {
    return func_08A86CF8(game, target, source);
}

GT_FUNCTION(0x08A97338u, hBool_the_class, Word, (Game &game)) {
    return g_bool_class_handle;
}

GT_FUNCTION(0x08A97344u, hBool_holder_class, Word, (Game &game)) {
    return hBool_the_class(game);
}

GT_FUNCTION(0x08A9734Cu, hBool_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_bool_class_handle = result;
    return result;
}

GT_FUNCTION(0x08A97370u, hBool_forget_class, Word, (Game &game)) {
    g_bool_class_handle = 0u;
    return ((data_h_bool_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A974C8u, hBool_value, Void, (Game &)) {
}

// func_08950770 with other constants:
GT_FUNCTION(0x08A974D0u, hBool_to_bool, Word, (Game &game, Ptr<hBool> self)) {
    return self->f14 != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08A974E4u, hBool_to_int16, Word, (Game &game, Ptr<hBool> self)) {
    return self->f14;
}

GT_FUNCTION(0x08A974ECu, hBool_to_int32, Word, (Game &game, Ptr<hBool> self)) {
    return self->f14;
}

// The byte at +0x14 as a 64-bit value.
GT_FUNCTION(0x08A974F4u, hBool_to_int64, DoubleWord, (Game &game, Ptr<hBool> self)) {
    return pair(self->f14, 0x0u);
}

GT_FUNCTION(0x08A97500u, hBool_to_uint8, Word, (Game &game, Ptr<hBool> self)) {
    return self->f14;
}

GT_FUNCTION(0x08A97508u, hBool_to_uint16, Word, (Game &game, Ptr<hBool> self)) {
    return self->f14;
}

GT_FUNCTION(0x08A97510u, hBool_to_uint32, Word, (Game &game, Ptr<hBool> self)) {
    return self->f14;
}

// hBool_to_int64 with other constants:
GT_FUNCTION(0x08A97518u, hBool_to_uint64, DoubleWord, (Game &game, Ptr<hBool> self)) {
    return pair(self->f14, 0x0u);
}

// Integer field converted to float.
GT_FUNCTION(0x08A97524u, hBool_to_float, Float, (Game &game, Ptr<hBool> self)) {
    const s32 value = self->f14;
    return static_cast<float>(value);
}

GT_FUNCTION(0x08A97578u, hBool_byte_address, Word, (Game &game, Ptr<hBool> self, u32 index)) {
    u32 count;
    {
        GT_FRAME(0x10u);
        count = call_pointer(game, self->method_table->fD8, {self, index}).v0;
    }
    const u32 value = index < count ? self + 20u + index : 0u;
    return value;
}

GT_FUNCTION(0x08A97684u, hBool_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_class_record_bool, text_08CB22A0, 0x18u, 0x08A9734Cu, 0x08A98188u, 0x08A97370u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A97770u, func_08A97770, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A97778u, func_08A97778, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A97780u, func_08A97780, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A97788u, func_08A97788, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A977E4u, convert_to_bool, Word, (Game &game, Ptr<u32> out, Ptr<Object_08A977E4_1> source)) {
    const Ptr<Object_08A977E4_object> object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = hBool_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    assign_bool_from_holder(game, address_of(made), source);
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x08A97894u, make_bool_value, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    convert_to_bool(game, out, source);
}

GT_FUNCTION(0x08A97960u, construct_as_bool, Word, (Game &game, Ptr<u32> self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    return convert_to_bool(game, self, argument_value);
}

// 0x08A97A0C: allocate 0x18, construct with arg_word & 0xFF, sink 0x08A76AB4.
GT_FUNCTION(0x08A97A0Cu, create_from_value, Word, (Game &game, Ptr<u32> self, u32 arg_word)) {
    u32 arg = arg_word & 0xFFu;
    GT_FRAME(0x20u);
    const Ptr<Object_08A973BC> block = allocate_memory(game, 0x18u, 4u);
    adhoc_construct_bool(game, block, arg);
    put(game, frame.at(0u), block);
    return Holder_copy(game, self, frame.at(0u));
}

// 0x08A97B88: the same allocation shape, with 0x08A973BC as the constructor.
GT_FUNCTION(0x08A97B88u, create_false, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A973BC> allocated = allocate_memory(game, 0x18u, 4u);
    adhoc_construct_bool(game, allocated, 0u);
    put(game, frame.at(0u), allocated);
    return Holder_copy(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A97BDCu, make_false_value, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const u32 slot = frame.at(0x0u);
    const Ptr<Object_08A973BC> node = allocate_memory(game, 0x18u, 4u);
    adhoc_construct_bool(game, node, 0u);
    put(game, slot, node);
    Holder_copy(game, out, slot);
}

GT_FUNCTION(0x08A97C30u, make_false_value_2, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    make_false_value(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// equals_flag_with_virtual_result(this, out, _, x): the holder byte flag (+0x14 > 0) xor the virtual +0x30 of the object *x (gt_core_null_object_check(message) when
// null) -> whether that is 0 goes to adhoc_new_bool_object(&local, .), the local assigned to out and released.
GT_FUNCTION(0x08A97C70u, equals_flag_with_virtual_result, Void, (Game &game, Ptr<Object_08A97C70> self, u32 out, u32, Ptr<Object_08A97C70_3> x)) {
    const u32 flag = self->f14 != 0u ? 1u : 0u;
    const Ptr<Object_08A97C70_object> object = x->f0;
    GT_FRAME(0x20u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 result = call_pointer(game, object->method_table->f30, {object}).v0;
    (void)adhoc_new_bool_object(game, frame.at(0u), (flag ^ result) < 1u ? 1u : 0u);
    {
        u32 source = frame.at(0u);
        if (out != source) (void)gt_core_holder_reset(game, out, word(game, source));
        (void)gt_core_holder_destroy(game, source);
    }
}

// not_equals_flag_with_virtual_result(this, holder *out, _, holder): out = a bool value (adhoc_new_bool_object) of whether this's flag
// (+0x14) differs from the held object's (virtual +0x30).
GT_FUNCTION(0x08A97CF8u, not_equals_flag_with_virtual_result, Void, (Game &game, Ptr<Object_08A97CF8> self, u32 out, u32, Ptr<Object_08A97CF8_3> holder)) {
    const Ptr<Object_08A97CF8_object> object = holder->f0;
    const u32 mine = self->f14 != 0u ? 1u : 0u;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 theirs = call_pointer(game, object->f0->f30, {object}).v0;
    (void)adhoc_new_bool_object(game, address_of(local_0), (mine ^ theirs) != 0u ? 1u : 0u);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    gt_core_holder_destroy(game, &local_0);
}

// logical_not(this, out): builds a value with adhoc_new_bool_object(&t, whether the byte at +0x14 is clear)
// and hands it to gt_core_holder_reset(out, t).
GT_FUNCTION(0x08A97D80u, logical_not, Void, (Game &game, Ptr<Object_08A97D80> self, u32 out)) {
    const u32 clear = self->f14 == 0u ? 1u : 0u;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)adhoc_new_bool_object(game, address_of(local_0), clear);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A97F9Cu, func_08A97F9C, Word, (Game &game, Ptr<hBool> self)) {
    self->method_table = pointer_cast<Object_08A9737C_0>(methods_of_hBool);
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A97FACu, hBool_destroy, Word, (Game &game, Ptr<hBool> self)) {
    self->method_table = pointer_cast<Object_08A9737C_0>(methods_of_hBool);
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A97FBCu, hBool_destroy_and_free, Void, (Game &game, Ptr<hBool> self)) {
    self->method_table = pointer_cast<Object_08A9737C_0>(methods_of_hBool);
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    free_memory(game, self);
}

} // namespace gt::game
