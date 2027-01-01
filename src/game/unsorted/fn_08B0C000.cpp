// Functions from 08B0C000 on, in address order.
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08B0C1D8u, func_08B0C1D8, Word, (Game &game, Ptr<Object_08B0C1D8> self)) {
    self->method_table = methods_08CD7B50;
    return methods_08CD7B50;
}

GT_FUNCTION(0x08B0C1E8u, Class_08CD7B50_destroy, Word, (Game &game, Ptr<Object_08B0C1D8> self)) {
    self->method_table = methods_08CD7B50;
    return methods_08CD7B50;
}

GT_FUNCTION(0x08B0C1F8u, Class_08CD7B50_destroy_and_free, Void, (Game &game, Ptr<Object_08B0C1D8> self)) {
    self->method_table = methods_08CD7B50;
    operator_delete(game, self);
}

// 0x08B0C208: set the flag byte at +0x14, clear +0x15/+0x16, and clear the words at +0x04/+0x08/+0x0C/+0x10/+0x18/+0x1C.
GT_FUNCTION(0x08B0C208u, Class_08CD7B50_reset_fields, Word, (Game &game, Ptr<Object_08B0C1D8> self)) {
    self->f14 = 1u;
    self->f18 = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    self->f10 = 0u;
    self->f15 = 0u;
    self->f16 = 0u;
    self->f1C = 0u;
    return 1u;
}

GT_FUNCTION(0x08B0C234u, func_08B0C234, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B0C23Cu, func_08B0C23C, Word, (Game &game, Ptr<Object_08B0C23C> self)) {
    self->method_table = methods_08CD7B68;
    return func_08B0C1D8(game, pointer_cast<Object_08B0C1D8>(self));
}

GT_FUNCTION(0x08B0C24Cu, Class_08CD7B68_destroy, Word, (Game &game, Ptr<Object_08B0C23C> self)) {
    self->method_table = methods_08CD7B68;
    return func_08B0C1D8(game, pointer_cast<Object_08B0C1D8>(self));
}

GT_FUNCTION(0x08B0C25Cu, Class_08CD7B68_destroy_and_free, Void, (Game &game, Ptr<Object_08B0C23C> self)) {
    self->method_table = methods_08CD7B68;
    {
        GT_FRAME(0x10u);
        func_08B0C1D8(game, pointer_cast<Object_08B0C1D8>(self));
    }
    operator_delete(game, self);
}

// Class_08CD7B68_construct(this): constructor — base Class_08CD7B50_reset_fields, callback 0x08B0C9B8 at +0x18, the rest cleared.
GT_FUNCTION(0x08B0C304u, Class_08CD7B68_construct, Void, (Game &game, Ptr<Object_08B0C23C> self)) {
    {
        GT_FRAME(0x10u);
        (void)Class_08CD7B50_reset_fields(game, pointer_cast<Object_08B0C1D8>(self));
    }
    self->f18 = 0x08B0C9B8u;
    for (const u32 at : {32u, 36u, 44u, 40u, 28u}) put(game, self + at, 0u);
}

GT_FUNCTION(0x08B0C350u, func_08B0C350, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08B0C378u, func_08B0C378, Void, (Game &)) {
}

// Runs the optional callback and records its non-negative result in the output record.
GT_FUNCTION(0x08B0C3DCu, run_callback_and_record_result_2, Word, (Game &game, Ptr<Object_08B0C3DC> self, Ptr<Object_08B0C3DC_1> out)) {
    GT_FRAME(0x10u);
    const u32 callback = self->callback;
    self->output = out;
    if (callback != 0u) {
        low_word_before(game, self.address + 0x18u);
        const u32 result = call_address(game, callback, {self->f1C, self}).v0;
        if (static_cast<s32>(result) >= 0) {
            out->fB8 = result;
            out->result_high = static_cast<u32>(static_cast<s32>(result) >> 31);
        }
    }
    const u32 value = self->f4;
    out->fA8 = value;
    return value;
}

GT_FUNCTION(0x08B0C43Cu, func_08B0C43C, Word, (Game &game, Ptr<Object_08B0C43C> handle)) {
    const u32 value = handle->f8;
    if (value != 0u) return word(game, value + 0x38u);
    return 0u;
}

// 0x08B0C71C (a0 = an object): with the byte at +0x16 zero it answers -1; otherwise it clears the byte, 0x08B0C43C(object)
// and, when that answers non-null, a tail call through its vtable slot 0x78 with (object, object).
GT_FUNCTION(0x08B0C71Cu, close_open_file_through_device, Word, (Game &game, Ptr<Object_08AC0290_1> self)) {
    Ptr<Object_08B0C71C_member> member = 0u;
    u32 target = 0u;
    {
        GT_FRAME(0x10u);
        if (self->f16 == 0u) {
            return 0xFFFFFFFFu;
        }
        self->f16 = 0u;
        member = func_08B0C43C(game, pointer_cast<Object_08B0C43C>(self));
        if (member == 0u) {
            low_word_before(game, 0xFFFFFFFFu); return 0xFFFFFFFFu;
        }
        target = member->f0->f78;
    }
    return call_pointer(game, target, {member, self}).v0;
}

// close_and_release_file(this) -> close_open_file_through_device(this) (-1 when +0x8 is clear), then detach_and_release_object(this).
GT_FUNCTION(0x08B0C778u, close_and_release_file, Word, (Game &game, Ptr<Object_08AC0290_1> self)) {
    if (self->stream == 0u) {
        return 0xFFFFFFFFu;
    }
    GT_FRAME(0x10u);
    const u32 result = close_open_file_through_device(game, self);
    (void)detach_and_release_object(game, self);
    return result;
}

GT_FUNCTION(0x08B0C808u, Class_08CD7B80_destroy, Word, (Game &game, Ptr<Object_08AC0290_1> self)) {
    constexpr u32 kVtable7B80 = methods_08CD7B80;
    self->method_table = kVtable7B80;
    {
        GT_FRAME(0x10u);
        (void)close_and_release_file(game, self);
        (void)Class_08CD7C38_destroy(game, address_of(self->archive_data));
    }
    return func_08B0C1D8(game, pointer_cast<Object_08B0C1D8>(self));
}

// open_file_through_device(this) -> the device's (func_08B0C43C) virtual +0x7C(this), -1 without one; success sets the
// open flag +0x16.
GT_FUNCTION(0x08B0C880u, open_file_through_device, Word, (Game &game, Ptr<Object_08AC0290_1> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B0C880_device> device = func_08B0C43C(game, pointer_cast<Object_08B0C43C>(self));
    if (device == 0u) return 0xFFFFFFFFu;
    const u32 result = call_pointer(game, device->method_table->f7C, {device, self}).v0;
    if (static_cast<s32>(result) >= 0) self->f16 = 1u;
    return result;
}

// 0x08B0C8D8 with its last two fields zero.
GT_FUNCTION(0x08B0C9ACu, func_08B0C9AC, Word, (Game &game, Ptr<Object_08AC0290_1> object, u32 name, Ptr<Object_08AC04B4_4> mode)) {
    return open_with_pool_block(game, object, name, mode, 0u, 0u);
}

// Starts or continues a transfer request on a stream; returns the transferred amount or -1 with the error in request+4.
GT_FUNCTION(0x08B0C9B8u, process_transfer_request, Word, (Game &game, u32, Ptr<Object_08AC0290_1> request)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32[2], local_0, 0u);
    const Ptr<Object_08AC0248_1> stream = request->stream;
    const u32 offset_high = request->archive_data.recursive_lock.waiters;
    const u32 offset_low = request->archive_data.method_table;
    u32 length = request->archive_data.recursive_lock.head;
    const u32 size_low = word(game, stream + 0xB8u);
    const u32 size_high = word(game, stream + 0xBCu);
    const Ptr<Object_08B0C9B8_buffer> buffer = pointer_cast<Object_08B0C9B8_buffer>(request->archive_data.recursive_lock.f4);
    u32 result = 0u;
    bool in_range = static_cast<s32>(offset_high) >= 0;
    if (in_range && !(offset_high < size_high)) in_range = offset_high == size_high && offset_low < size_low;
    if (!in_range) {
        request->f4 = 0xFu;
        result = 0xFFFFFFFFu;
    } else {
        const u32 left_low = size_low - offset_low;
        const u32 borrow = size_low < left_low ? 1u : 0u;
        const u32 left_high = size_high - offset_high;
        if (left_high - borrow == 0u && left_low < length) length = left_low;
        result = open_file_through_device(game, request);
        if (static_cast<s32>(result) >= 0) {
            bool ready = true;
            if ((offset_low | offset_high) != 0u) {
                result = static_cast<u32>(seek_file(game, request, 0u, offset_low, offset_high));
                if (static_cast<s32>(result) < 0) {
                    ready = false;
                } else {
                    const u64 both = call_handle_virtual_doubleword(game, request);
                    const u32 position = static_cast<u32>(both);
                    if (position != offset_low || static_cast<u32>(both >> 32) != offset_high) {
                        close_open_file_through_device(game, request);
                        close_open_file_through_device(game, request);
                        request->f4 = 0xFu;
                        result = 0xFFFFFFFFu;
                        ready = false;
                    }
                }
            }
            if (ready) {
                const u32 mode = word(game, stream + 0x7Cu);
                put(game, stream + 0xC8u, buffer);
                if (mode == 0u) {
                    put(game, frame.at(0x8u), buffer);
                    put(game, frame.at(0xCu), length);
                    result = forward_value_with_flag(game, request, frame.at(0x8u));
                } else if (mode == 1u) {
                    local_0[1] = length;
                    local_0[0] = buffer;
                    result = call_handle_virtual_with_value(game, request, address_of(local_0[0]));
                    const u32 saved_error = request->f4;
                    const u32 status = forward_request_to_device(game, request);
                    const u32 error = request->f4;
                    request->f4 = saved_error;
                    if (static_cast<s32>(result) >= 0 && static_cast<s32>(status) < 0 && error != 2u) {
                        result = status;
                        request->f4 = error;
                    }
                } else {
                    request->f4 = 2u;
                    result = 0xFFFFFFFFu;
                }
                const u32 closed = close_open_file_through_device(game, request);
                if (static_cast<s32>(closed) < 0 && static_cast<s32>(result) >= 0) result = closed;
            }
        }
    }
    return result;
}

// Class_08CD7B50_construct_2 with other constants:
GT_FUNCTION(0x08B0CB94u, Class_08CD7B50_construct, Word, (Game &game, Ptr<Object_08B0CB94> self)) {
    const u32 vtable = methods_08CD7B50;
    self->method_table = vtable;
    self->f14 = 1u;
    self->f1C = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    self->f10 = 0u;
    self->f15 = 0u;
    self->f16 = 0u;
    self->f18 = 0u;
    return vtable;
}

// Initialises the object at a0: vtable 08CD7B50, byte 1 at +0x14, zero words at +0x4, +0x8, +0xC, +0x10, +0x18, +0x1C, zero bytes at +0x15 and +0x16. Returns 1.
GT_FUNCTION(0x08B0CBCCu, Class_08CD7B50_construct_2, Void, (Game &game, Ptr<Object_08B0CBCC> self)) {
    const u32 vtable = methods_08CD7B50;
    self->method_table = vtable;
    self->f14 = 1u;
    self->f1C = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    self->f10 = 0u;
    self->f15 = 0u;
    self->f16 = 0u;
    self->f18 = 0u;
}

// Class_08CD7B80_construct(this): Class_08CD7B50_construct_2(this), the vtable, then Class_08CD7C38_construct_2(this + 0x20);
// Class_08CD7B80_destroy(this): the vtable, close_and_release_file(this), Class_08CD7C38_destroy(this + 0x20), then func_08B0C1D8(this).
GT_FUNCTION(0x08B0CC04u, Class_08CD7B80_construct, Word, (Game &game, Ptr<Object_08AC0290_1> self)) {
    constexpr u32 kVtable7B80 = methods_08CD7B80;
    {
        GT_FRAME(0x10u);
        (void)Class_08CD7B50_construct_2(game, pointer_cast<Object_08B0CBCC>(self));
    }
    self->method_table = kVtable7B80;
    return Class_08CD7C38_construct_2(game, address_of(self->archive_data));
}

// 0x08B0CC38: base constructor, vtable 0x08CD7B80 at +0, tail Class_08CD7C38_construct_2(this + 0x20).
GT_FUNCTION(0x08B0CC38u, Class_08CD7B80_construct_2, Word, (Game &game, Ptr<Object_08AC0290_1> self)) {
    GT_FRAME(0x10u);
    Class_08CD7B50_construct_2(game, pointer_cast<Object_08B0CBCC>(self));
    self->method_table = methods_08CD7B80;
    frame.close();
    return Class_08CD7C38_construct_2(game, address_of(self->archive_data));
}

// Class_08CD7B68_construct_3(this): constructor — base Class_08CD7B50_construct_2, callback 0x08B0C9B8 at +0x18, vtable 0x08CD7B68,
// the rest cleared.
GT_FUNCTION(0x08B0CDC8u, Class_08CD7B68_construct_3, Void, (Game &game, Ptr<Object_08B0C23C> self)) {
    {
        GT_FRAME(0x10u);
        (void)Class_08CD7B50_construct_2(game, pointer_cast<Object_08B0CBCC>(self));
    }
    self->f18 = 0x08B0C9B8u;
    self->f20 = 0u;
    self->f24 = 0u;
    self->method_table = methods_08CD7B68;
    self->f28 = 0u;
    self->f2C = 0u;
    self->f30 = 0u;
    self->f1C = 0u;
}

// Zeroes a 0x24-byte object at a0 and tail-calls 0x08B17E84 with a0 = the object + 0x24.
GT_FUNCTION(0x08B0CE24u, clear_fields_and_records, Word, (Game &game, Ptr<Object_08B0CE24> self)) {
    self->method_table = 0u;
    self->f10 = 0u;
    self->lock.f4 = 0u;
    self->lock.waiters = 0u;
    self->lock.head = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    self->lock.tail = 0u;
    return clear_three_records_and_return(game, self + 0x24u);
}

GT_FUNCTION(0x08B0CE58u, reset_fields_and_records, Word, (Game &game, Ptr<Object_08B0CE58> self)) {
    for (const u32 offset : {0x0u, 0x10u, 0x18u, 0x14u, 0x1Cu, 0x4u, 0x8u, 0x20u}) put(game, self + offset, 0u);
    return clear_three_records_and_return(game, address_of(self->records));
}

GT_FUNCTION(0x08B0CEB4u, func_08B0CEB4, Void, (Game &game, Ptr<Object_08B0CE8C> self)) {
    self->method_table = pointer_cast<Object_08B0D01C_table>(methods_08CD7B98);
}

GT_FUNCTION(0x08B0CEC4u, Class_08CD7B98_destroy, Word, (Game &game, Ptr<Object_08B0CE8C> self)) {
    self->method_table = pointer_cast<Object_08B0D01C_table>(methods_08CD7B98);
    return methods_08CD7B98;
}

GT_FUNCTION(0x08B0CED4u, Class_08CD7B98_destroy_and_free, Void, (Game &game, Ptr<Object_08B0CE8C> self)) {
    self->method_table = pointer_cast<Object_08B0D01C_table>(methods_08CD7B98);
    operator_delete(game, self);
}

GT_FUNCTION(0x08B0CEE4u, func_08B0CEE4, Void, (Game &)) {
}

GT_FUNCTION(0x08B0CEECu, func_08B0CEEC, Void, (Game &)) {
}

GT_FUNCTION(0x08B0CEF4u, func_08B0CEF4, Void, (Game &)) {
}

// Signed value for the object 0x08B0B34C returns (0 for none): when 0x08B0B104 answers 0 it is the word at the frame slot,
// otherwise the negated word of the object's bytes +4..+7.
// Calls 0x08B0C43C on value; when it returns an object, tail-calls the object's virtual at +0x94 with value = the object and
// a1 = value of this call; otherwise v0 = -1.
GT_FUNCTION(0x08B0CEFCu, try_primary_then_fallback, Word, (Game &game, Ptr<Object_08B0CEFC> value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08B0CEFC> self = value;
        u32 result = 1u;
        if (call_pointer(game, self->method_table->f34, {self}).v0 == 0u)
            result = call_pointer(game, self->method_table->f54, {self}).v0;
        return result;
    }
}

GT_FUNCTION(0x08B0CF4Cu, try_primary_then_fallback_2, Word, (Game &game, Ptr<Object_08B0CF4C> value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08B0CF4C> self = value;
        u32 result = 1u;
        if (call_pointer(game, self->f0->f38, {self}).v0 == 0u)
            result = call_pointer(game, self->f0->f58, {self}).v0;
        return result;
    }
}

GT_FUNCTION(0x08B0CF9Cu, try_primary_then_fallback_3, Word, (Game &game, Ptr<Object_08B0CF9C> value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08B0CF9C> self = value;
        u32 result = 1u;
        if (call_pointer(game, self->f0->f3C, {self}).v0 == 0u)
            result = call_pointer(game, self->f0->f5C, {self}).v0;
        return result;
    }
}

GT_FUNCTION(0x08B0CFECu, func_08B0CFEC, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B0CFF4u, func_08B0CFF4, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B0CFFCu, func_08B0CFFC, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B0D004u, func_08B0D004, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B0D00Cu, func_08B0D00C, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B0D014u, func_08B0D014, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B0D068u, func_08B0D068, Void, (Game &)) {
}

GT_FUNCTION(0x08B0D070u, func_08B0D070, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B0D078u, func_08B0D078, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B0D080u, func_08B0D080, Word, (Game &)) {
    return 0u;
}

// hObject_to_int64 with other constants:
GT_FUNCTION(0x08B0D088u, func_08B0D088, DoubleWord, (Game &)) {
    return pair(0u, 0u);
}

GT_FUNCTION(0x08B0D094u, func_08B0D094, DoubleWord, (Game &)) {
    return pair(0u, 0u);
}

GT_FUNCTION(0x08B0D0A0u, func_08B0D0A0, DoubleWord, (Game &)) {
    return pair(0u, 0u);
}

GT_FUNCTION(0x08B0D0ACu, func_08B0D0AC, DoubleWord, (Game &)) {
    return pair(0u, 0u);
}

GT_FUNCTION(0x08B0D0B8u, func_08B0D0B8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B0D0C0u, func_08B0D0C0, Word, (Game &)) {
    return 1u;
}

// 0x08B0D120 (no arguments): walks the list at 0x08D7734C; each item's virtual at +0x3C must answer nonzero for every item; v0 = 1 when
// all answer nonzero (or the list is empty), else the first 0 answer.
GT_FUNCTION(0x08B0D120u, check_all_list_items_nonzero, Word, (Game &game)) {
    GT_FRAME(0x10u);
    Ptr<Object_08B0D120_node> node = g_item_list_head;
    while (node != 0u) {
        const Ptr<Object_08B0D120_item> item = node->item;
        const u32 answer = call_pointer(game, item->method_table->f3C, {item}).v0;
        if (answer == 0u) return answer;
        node = node->next;
    }
    return 1u;
}

GT_FUNCTION(0x08B0D210u, clear_all_items, Word, (Game &game)) {
    constexpr u32 kHi0x08D7 = 0x08D70000u;
    GT_FRAME(0x10u);
    u32 result = kHi0x08D7;
    {
        Ptr<Object_08B0D210_head> head = g_item_list_head;
        for (Ptr<Object_08B0D210_head> node = head; node != 0u; node = node->f0) {
            const Ptr<Object_08B0D210_object> object = node->f4;
            result = call_pointer(game, object->method_table->f10, {object}).v0;
        }
    }
    return result;
}

// 0x08B0D414 (no arguments): the same walk as 0x08B0D120 over the list at 0x08D7734C, with the virtual at +0x1C.
GT_FUNCTION(0x08B0D414u, func_08B0D414, Word, (Game &game)) {
    GT_FRAME(0x10u);
    Ptr<Object_08B0D414_node> node = g_item_list_head;
    while (node != 0u) {
        const Ptr<Object_08B0D414_item> item = node->item;
        const u32 answer = call_pointer(game, item->method_table->f1C, {item}).v0;
        if (answer == 0u) return answer;
        node = node->next;
    }
    return 1u;
}

GT_FUNCTION(0x08B0D46Cu, call_method_on_all_items_2, Word, (Game &game)) {
    GT_FRAME(0x10u);
    low_word_before(game, 0x08D70000u);
    u32 result = 0x08D70000u;
    Ptr<Object_08B0D46C_node> node = g_item_list_head;
    while (node != 0u) {
        const Ptr<Object_08B0D46C_obj> obj = node->f4;
        const Ptr<Object_08B0D46C_vtable> vtable = obj->method_table;
        result = call_pointer(game, vtable->method, {obj}).v0;
        node = node->next;
    }
    return result;
}

GT_FUNCTION(0x08B0D4B8u, find_first_nonzero_answer, Word, (Game &game)) {
    GT_FRAME(0x10u);
    u32 result = 0u;
    for (Ptr<Object_08B0D4B8_node> node = g_item_list_head; node != 0u; node = node->next) {
        const Ptr<Object_08B0D4B8_object> object = node->f4;
        if ((result = call_pointer(game, object->method_table->f30, {object}).v0) != 0u) break;
    }
    return result;
}

GT_FUNCTION(0x08B0D828u, call_method_on_all_items_3, Void, (Game &game)) {
    GT_FRAME(0x10u);
    {
        for (Ptr<Object_08B0D828_node> node = g_item_list_head; node != 0u; node = node->next) {
            const Ptr<Object_08B0D828_object> object = node->f4;
            call_pointer(game, object->method_table->f20, {object});
        }
    }
}

GT_FUNCTION(0x08B0D874u, clear_all_items_2, Word, (Game &game)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    {
        result = ((0x08D7734Cu + 0x8000u) & 0xFFFF0000u);
        for (Ptr<Object_08B0D874_node> node = g_item_list_head; node != 0u; node = node->next) {
            const Ptr<Object_08B0D874_object> object = node->f4;
            result = call_pointer(game, object->method_table->f10, {object}).v0;
        }
    }
    return result;
}

// 0x08B0D8C0: the global list at 0x08D7734C (object at +4, next at +0), the virtual at +0xC.
GT_FUNCTION(0x08B0D8C0u, end_all_items_2, Word, (Game &game)) {
    GT_FRAME(0x10u);
    u32 result = ((0x08D7734Cu + 0x8000u) & 0xFFFF0000u);
    for (Ptr<Object_08B0D8C0_next> node = g_item_list_head; node != 0u;) {
        const Ptr<Object_08B0D8C0_object> object = node->f4;
        const Ptr<Object_08B0D8C0_table> table = object->method_table;
        result = call_pointer(game, table->method, {object}).v0;
        const Ptr<Object_08B0D8C0_next> next = node->next;
        node = next;
    }
    return result;
}

// 0x08B0D90C: the same list with the virtual at +8.
GT_FUNCTION(0x08B0D90Cu, begin_all_patches, Word, (Game &game)) {
    GT_FRAME(0x10u);
    u32 result = ((0x08D7734Cu + 0x8000u) & 0xFFFF0000u);
    for (Ptr<Object_08B0D90C_next> node = g_item_list_head; node != 0u;) {
        const Ptr<Object_08B0D90C_object> object = node->f4;
        const Ptr<Object_08B0D90C_table> table = object->method_table;
        result = call_pointer(game, table->f8, {object}).v0;
        const Ptr<Object_08B0D90C_next> next = node->next;
        node = next;
    }
    return result;
}

GT_FUNCTION(0x08B0D958u, post_process_all_patches, Word, (Game &game)) {
    GT_FRAME(0x10u);
    u32 result = 1u;
    for (Ptr<Object_08B0D958_node> node = g_item_list_head; node != 0u; node = node->next) {
        const Ptr<Object_08B0D958_object> object = node->f4;
        if ((result = call_pointer(game, object->f0->f50, {object}).v0) == 0u) break;
        result = 1u;
    }
    return result;
}

GT_FUNCTION(0x08B0D9B0u, check_all_slot_14, Word, (Game &game)) {
    GT_FRAME(0x10u);
    {
        u32 result = 1u;
        for (Ptr<Object_08B0D9B0_node> node = g_item_list_head; node != 0u; node = node->next) {
            const Ptr<Object_08B0D9B0_object> object = node->f4;
            if (call_pointer(game, object->method_table->f14, {object}).v0 == 0u) {
                result = 0u;
                break;
            }
        }
        return result;
    }
}

GT_FUNCTION(0x08B0DA08u, check_all_slot_18, Word, (Game &game)) {
    GT_FRAME(0x10u);
    {
        u32 result = 1u;
        for (Ptr<Object_08B0DA08_node> node = g_item_list_head; node != 0u; node = node->next) {
            const Ptr<Object_08B0DA08_object> object = node->f4;
            if (call_pointer(game, object->method_table->f18, {object}).v0 == 0u) {
                result = 0u;
                break;
            }
        }
        return result;
    }
}

// 0x08B0DA60: walks the global list at 0x08D7734C, asking each node's object at +4 for its vtable slot 0x3C; the first
// answer that is zero ends the walk with v0 = 0, a null node ends it with v0 = 1 (and so does an empty list).
GT_FUNCTION(0x08B0DA60u, are_all_patches_installed, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B0DA60_head> head = g_item_list_head;
    if (head == 0u) return 1u;
    Ptr<Object_08B0DA60_head> node = head;
    for (;;) {
        const u32 object = node->f4;
        if (call_virtual(game, object, 0x3Cu, {object}).v0 == 0u) {
            return 0u;
        }
        node = node->next;
        if (node == 0u) {
            return 1u;
        }
    }
}

// Class_08CD7C08_construct(this): the base Class_08CD7C38_construct, vtable 0x08CD7C08, Class_08CD7B68_construct_2(this + 0xF8), then init_pointer_and_callbacks(this)
// (tail call).
GT_FUNCTION(0x08B0DBF8u, Class_08CD7C08_construct, Void, (Game &game, Ptr<Object_08B0DBF8> self)) {
    {
        GT_FRAME(0x10u);
        (void)Class_08CD7C38_construct(game, pointer_cast<Object_08B0DC34>(self));
        self->method_table = methods_08CD7C08;
        (void)Class_08CD7B68_construct_2(game, address_of(self->fF8));
    }
    init_pointer_and_callbacks(game, pointer_cast<Object_08B0DBCC>(self));
}

GT_FUNCTION(0x08B0DC34u, Class_08CD7C08_construct_2, Word, (Game &game, Ptr<Object_08B0DC34> self)) {
    constexpr u32 kVtable7C08 = methods_08CD7C08;
    {
        GT_FRAME(0x10u);
        (void)Class_08CD7C38_construct(game, self);
        self->method_table = kVtable7C08;
        (void)Class_08CD7B68_construct_2(game, address_of(self->file_request));
    }
    return init_pointer_and_callbacks(game, pointer_cast<Object_08B0DBCC>(self));
}

GT_FUNCTION(0x08B0DC70u, destroy_08cd05c0_base, Void, (Game &game, Ptr<Object_08B0DBF8> self)) {
    self->method_table = methods_08CD7C08;
    {
        GT_FRAME(0x10u);
        Class_08CD7B68_destroy(game, address_of(self->fF8));
    }
    func_08B0DDDC(game, address_of(self->method_table));
}

GT_FUNCTION(0x08B0DCA8u, Class_08CD7C08_destroy, Void, (Game &game, Ptr<Object_08B0DBF8> self)) {
    self->method_table = methods_08CD7C08;
    {
        GT_FRAME(0x10u);
        Class_08CD7B68_destroy(game, address_of(self->fF8));
    }
    func_08B0DDDC(game, address_of(self->method_table));
}

// ---- 0x08B0DCE0: vtable 0x08CD7C08; member 0x08B0C24C(this + 0xF8); 0x08B0DDDC(this); tail 0x08B64654(this). ----
GT_FUNCTION(0x08B0DCE0u, Class_08CD7C08_destroy_and_free, Void, (Game &game, Ptr<Object_08B0DBF8> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD7C08;
        Class_08CD7B68_destroy(game, address_of(self->fF8));
        func_08B0DDDC(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

// reset_request_and_members(this): reset_request(this), Class_08CD7B68_construct(this + 0xF8), then init_pointer_and_callbacks(this).
GT_FUNCTION(0x08B0DD20u, reset_request_and_members, Word, (Game &game, Ptr<Object_08B0DD20> self)) {
    {
        GT_FRAME(0x10u);
        (void)reset_request(game, pointer_cast<Object_08B0DF38>(self));
        (void)Class_08CD7B68_construct(game, address_of(self->request_member));
    }
    return init_pointer_and_callbacks(game, pointer_cast<Object_08B0DBCC>(self));
}

// 0x08B0DD50 (a0 = this, a1, a2): the object at this + 0x38's virtual +0x74, called with (object, this, a1, a2).
GT_FUNCTION(0x08B0DD50u, forward_to_member_virtual, Word, (Game &game, Ptr<Object_08AC0248_1> self, u32 first, u32 second)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B10C74> object = self->lock.node.f8.count;
    return call_pointer(game, object->f0->f74, {object, self, first, second}).v0;
}

// 0x08B0DD88 (a0 = object): under 0x08B34888 / 0x08B34B24 on the lock at +4, the flag byte at +0xE8 is replaced by 1
// and v0 = the previous byte taken with `xori 1` (the "was it off" answer).
GT_FUNCTION(0x08B0DD88u, test_and_set_flag, Word, (Game &game, Ptr<Object_08AC0248_1> self)) {
    GT_FRAME(0x10u);
    RecursiveLock_acquire(game, address_of(self->lock));
    const u32 previous = u8_at(game, self + 0xE8u);
    put8(game, self + 0xE8u, 1u);
    RecursiveLock_release(game, address_of(self->lock));
    return previous ^ 1u;
}

// Constructors: func_08B0DDDC (vtable, then func_08B28BE0(this + 4)), Class_08CC60B8_construct_2 (vtable, a short
// delay, then reset_camera_rig), func_08B24A0C (vtable).
GT_FUNCTION(0x08B0DDDCu, func_08B0DDDC, Void, (Game &game, Ptr<u32> object)) {
    constexpr u32 kVtable7C38 = methods_08CD7C38;
    {
        *object = kVtable7C38;
    }
    func_08B28BE0(game);
}

GT_FUNCTION(0x08B0DDF0u, Class_08CD7C38_destroy, Void, (Game &game, Ptr<Object_08B0DC34> self)) {
    self->method_table = methods_08CD7C38;
    func_08B28BE0(game);
}

GT_FUNCTION(0x08B0DE04u, Class_08CD7C38_destroy_and_free, Void, (Game &game, Ptr<Object_08B0DC34> self)) {
    self->method_table = methods_08CD7C38;
    {
        GT_FRAME(0x10u);
        func_08B28BE0(game);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08B0DE74u, func_08B0DE74, Float, (Game &)) {
    return 1.0f;
}

// 0x08B0DF0C: a1 = a0, a0 = *(a0 + 0x38); j 0x08B10C74.
GT_FUNCTION(0x08B0DF0Cu, func_08B0DF0C, Void, (Game &game, Ptr<Object_08AC0248_1> self)) {
    remove_node_locked_2(game, self->lock.node.f8.count, self);
}

// Class_08CD7C38_construct(this): constructor — vtable 0x08CD7C38, member +0x4 (RecursiveLock_reset), two lists (+0x3C, +0x5C;
// func_08C4C7E0), +0x7C = 4, +0x94 = 5, member +0xA8 (reset_fields_and_records), the rest cleared.
GT_FUNCTION(0x08B0E008u, Class_08CD7C38_construct, Void, (Game &game, Ptr<Object_08B0DC34> self)) {
    self->method_table = methods_08CD7C38;
    GT_FRAME(0x10u);
    (void)RecursiveLock_reset(game, address_of(self->recursive_lock));
    for (const u32 at : {48u, 52u, 56u}) put(game, self + at, 0u);
    (void)func_08C4C7E0(game, self + 60u, self);
    for (u32 at = 72u; at <= 88u; at += 4u) put(game, self + at, 0u);
    (void)func_08C4C7E0(game, self + 92u, self);
    put(game, self + 124u, 4u);
    put(game, self + 148u, 5u);
    put8(game, self + 104u, 0u);
    for (const u32 at : {108u, 112u, 116u, 120u, 140u, 144u, 152u, 156u, 160u, 164u}) put(game, self + at, 0u);
    (void)reset_fields_and_records(game, self + 168u);
    self->fF4 = 0u;
    put8(game, self + 232u, 0u);
    put8(game, self + 233u, 0u);
    put(game, self + 236u, 0u);
    put(game, self + 240u, 0u);
}

// dispatch_or_fail_request(this): under the lock at +0x4, an idle (+0xA4 clear) request goes to its target
// (move_to_second_list(+0x38, this)) or, without one, is marked failed (+0xA8 = 4) and finished by virtual +0x24.
GT_FUNCTION(0x08B0E190u, dispatch_or_fail_request, Void, (Game &game, Ptr<Object_08B0E190> self)) {
    bool finish = false;
    {
        GT_FRAME(0x10u);
        (void)RecursiveLock_acquire(game, address_of(self->lock));
        if (word(game, self + 0xA4u) == 0u) {
            if (const Ptr<Object_08B10DC4> target = self->lock.node.f8.count; target != 0u) {
                (void)move_to_second_list(game, target, self);
            } else {
                put(game, self + 0xA8u, 4u);
                finish = true;
            }
        }
        RecursiveLock_release(game, address_of(self->lock));
    }
    if (finish) call_slot(game, self, 0x24u, {self});
}

// wait_if_state_not_three(this): under the lock +0x4, wait_releasing_lock(+0x4) unless the state +0xA4 is 3.
GT_FUNCTION(0x08B0E234u, wait_if_state_not_three, Void, (Game &game, Ptr<Object_08B0E234> self)) {
    {
        GT_FRAME(0x10u);
        (void)RecursiveLock_acquire(game, address_of(self->recursive_lock));
        if (word(game, self + 164u) != 3u) (void)wait_releasing_lock(game, address_of(self->recursive_lock));
    }
    RecursiveLock_release(game, address_of(self->recursive_lock));
}

// detach_and_fire_callbacks(self): under the lock at self + 4 (RecursiveLock_acquire / RecursiveLock_release): self->+0xA4 becomes 3 (move_pending_nodes_to_list
// on the lock when it was not); detach_child(self->+0x58, self) when that is set. Then a tail jump to
// fire_and_clear_callbacks(self) when the byte self->+0x68 (read under the lock) is set.
GT_FUNCTION(0x08B0E284u, detach_and_fire_callbacks, Word, (Game &game, Ptr<Object_08AC0248_1> self)) {
    const Ptr<Object_08ACD404_1> lock = address_of(self->lock);
    GT_FRAME(0x10u);
    RecursiveLock_acquire(game, lock);
    if (word(game, self + 0xA4u) != 3u) {
        put(game, self + 0xA4u, 3u);
        move_pending_nodes_to_list(game, lock);
    }
    const Ptr<Object_08AC0248_1> other = word(game, self + 0x58u);
    if (other != 0u) detach_child(game, other, self);
    const u32 flag = u8_at(game, self + 0x68u);
    const u32 result = static_cast<u32>(RecursiveLock_release(game, lock));
    if (flag != 0u) { frame.close(); return fire_and_clear_callbacks(game, self); }
    return result;
}

// 0x08B0E560 (a0 = an object, a1 = another object): 0x08B34888(object + 4), other->+0x58 = object,
// 0x08B1FBEC(object + 0xF8, other + 0x5C), object->+0xA4 = 0, tail call 0x08B34B24(object + 4).
GT_FUNCTION(0x08B0E560u, attach_child, Word, (Game &game, Ptr<Object_08AC0248_1> self, Ptr<Object_08AC0248_1> other)) {
    const Ptr<Object_08ACD404_1> base = address_of(self->lock);
    {
        GT_FRAME(0x10u);
        RecursiveLock_acquire(game, base);
        put(game, other + 0x58u, self);
        append_node_to_doubly_linked_list(game, self + 0xF8u, other + 0x5Cu);
        put(game, self + 0xA4u, 0u);
    }
    return static_cast<u32>(RecursiveLock_release(game, base));
}

// 0x212 (0x08B0E6B0, a0 = object): under the 0x08B34888 lock on this+4, +0xEC / +0x104 / +0x108 are cleared and the list
// at +0xFC is walked (each node's object runs its virtual +8 and +0x104 counts the nodes); an empty list runs the
// object's own virtual +0x24 with the byte at +0x68 cleared instead and keeps that byte. When it was set the work goes
// on in 0x08B0DEB0(this).
GT_FUNCTION(0x08B0E6B0u, invoke_all_children, Word, (Game &game, Ptr<Object_08AC0248_1> self)) {
    u32 result = 0u;
    const Ptr<Object_08ACD404_1> lock = address_of(self->lock);
    u32 restored = 0u;
    {
        GT_FRAME(0x10u);
        RecursiveLock_acquire(game, lock);
        const Ptr<Object_08B0E6B0_list> list = self->child_list.f4;
        put(game, self + 0xECu, 0u);
        self->child_list.fC = 0u;
        self->child_list.f10 = 0u;
        if (list != 0u) {
            Ptr<Object_08B0E6B0_list> node = list;
            do {
                call_pointer(game, node->child->f0->f8, {node->child});
                self->child_list.fC += 1u;
                node = node->next;
            } while (node != 0u);
        } else {
            restored = u8_at(game, self + 0x68u);
            put8(game, self + 0x68u, 0u);
            call_pointer(game, self->method_table->method, {self});
        }
        result = static_cast<u32>(RecursiveLock_release(game, lock));
    }
    if (restored != 0u) return fire_and_clear_callbacks(game, self);
    return result;
}

// 0x08B0E784 (a0 = object, flag_word = a flag byte): under the 0x08B34888 lock, every node of the list at +0xFC has its
// object's virtual +0xC called with the flag; with an empty list and a set flag the object's own virtual +0x24 runs with
// the byte at +0x68 cleared. When that byte was set the work goes on in 0x08B0DEB0.
GT_FUNCTION(0x08B0E784u, notify_children_with_flag, Word, (Game &game, Ptr<Object_08AC0248_1> self, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x20u);
    RecursiveLock_acquire(game, address_of(self->lock));
    const Ptr<Object_08B0E6B0_list> list = self->child_list.f4;
    u32 restored = 0u;
    if (list != 0u) {
        Ptr<Object_08B0E6B0_list> node = list;
        do {
            call_pointer(game, node->child->f0->fC, {node->child, flag});
            node = node->next;
        } while (node != 0u);
    } else if (flag != 0u) {
        restored = u8_at(game, self + 0x68u);
        put8(game, self + 0x68u, 0u);
        call_pointer(game, self->method_table->method, {self});
    }
    const u32 result = static_cast<u32>(RecursiveLock_release(game, address_of(self->lock)));
    if (restored != 0u) { frame.close(); return fire_and_clear_callbacks(game, self); }
    return result;
}

// Class_08CD7C68_construct(this): the base Class_08CD7C38_construct, vtable 0x08CD7C68, Class_08CD7C98_construct(this + 0xF8), +0x108 = +0x104 = 0.
GT_FUNCTION(0x08B0E85Cu, Class_08CD7C68_construct, Void, (Game &game, Ptr<Object_08B0E85C> self)) {
    {
        GT_FRAME(0x10u);
        (void)Class_08CD7C38_construct(game, pointer_cast<Object_08B0DC34>(self));
        self->method_table = methods_08CD7C68;
        (void)Class_08CD7C98_construct(game, address_of(self->fF8.method_table));
    }
    self->f108 = 0u;
    self->f104 = 0u;
}

// vtable store, then the call (inside the frame) with this, a second call on this+0xF8, then zero words at +0x104 and +0x108.
GT_FUNCTION(0x08B0E89Cu, Class_08CD7C68_construct_2, Word, (Game &game, Ptr<Object_08B0E85C> self)) {
    u32 result = 0u;
    {
        GT_FRAME(0x10u);
        Class_08CD7C38_construct(game, pointer_cast<Object_08B0DC34>(self));
        self->method_table = methods_08CD7C68;
        result = Class_08CD7C98_construct(game, address_of(self->fF8.method_table));
    }
    self->f108 = 0u;
    self->f104 = 0u;
    return result;
}

GT_FUNCTION(0x08B0E9B0u, func_08B0E9B0, DoubleWord, (Game &game, u32 query)) {
    return find_first_result_for_query(game, query);
}

GT_FUNCTION(0x08B0E9B8u, func_08B0E9B8, DoubleWord, (Game &game, u32 selector)) {
    return get_greatest_or_selected_value(game, selector);
}

GT_FUNCTION(0x08B0E9C0u, get_accepting_entry_value, DoubleWord, (Game &game, u32 value)) {
    GT_FRAME(0x10u);
    return get_value_from_accepting_entry(game, value);
}

GT_FUNCTION(0x08B0E9DCu, poll_all_entries, Void, (Game &game)) {
    GT_FRAME(0x10u);
    poll_all_entries_for_any(game);
}

GT_FUNCTION(0x08B0E9F8u, func_08B0E9F8, Void, (Game &game)) {
    start_callback_thread(game);
}

GT_FUNCTION(0x08B0EA00u, func_08B0EA00, Word, (Game &game)) {
    return release_global_and_get_value(game);
}

GT_FUNCTION(0x08B0EA24u, func_08B0EA24, Float, (Game &game)) {
    return get_list_mean_value(game);
}

GT_FUNCTION(0x08B0EA2Cu, forward_call, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return func_08B10380(game);
}

GT_FUNCTION(0x08B0EA48u, func_08B0EA48, Word, (Game &game, u32 a0, u32 a1)) {
    return dispatch_to_accepting_entry(game, a1, a0);
}

GT_FUNCTION(0x08B0EA58u, func_08B0EA58, Word, (Game &game, Ptr<Object_08AC0248_1> self)) {
    return finish_and_fire_callbacks(game, self);
}

// ---- 0x08B0EBF0 ----
// Five initializers with the caller's a0, then 0x08B0E9DC(a0) finishes.
GT_FUNCTION(0x08B0EBF0u, initialize_threads_and_poll_entries, Void, (Game &game)) {
    GT_FRAME(0x10u);
    func_08B17F20(game);
    func_08B17EF0(game);
    initialize_threads_once(game);
    func_08B17EF8(game);
    func_08B17F28(game);
    frame.close();
    poll_all_entries(game);
}

// 0x08B0EC2C: as 0x08B0EBF0 with four initializers (0x08B17F10, 0x08B17F00, 0x08B10FE8, 0x08B17F08) and 0x08B17F18 finishing.
GT_FUNCTION(0x08B0EC2Cu, shut_down_global_lists_and_finalize, Void, (Game &game)) {
    GT_FRAME(0x10u);
    {
        func_08B17F10(game);
        func_08B17F00(game);
        shut_down_global_lists(game);
        func_08B17F08(game);
    }
    frame.close();
    func_08B17F18(game);
}

// 0x08B0F780 with 2 as its last argument.
GT_FUNCTION(0x08B0F824u, func_08B0F824, Word, (Game &game, u32 key, u32 field_98, u32 field_9C)) {
    return run_request_and_get_result(game, key, field_98, field_9C, 2u);
}

GT_FUNCTION(0x08B0F82Cu, func_08B0F82C, Word, (Game &game, u32 first)) {
    (void)first;
    return func_08B0F824(game, first, 0u, 0u);
}

// 0x08B0F780 with 3 as its last argument; the result is dropped.
GT_FUNCTION(0x08B0F838u, func_08B0F838, Void, (Game &game, u32 key, u32 field_98, u32 field_9C)) {
    run_request_and_get_result(game, key, field_98, field_9C, 3u);
}

// Copies the 8-byte value at `src` to bytes +8..+0xF of a zeroed local block and passes the block to 0x08B0F8F0 with the low
// byte of `flags`.
GT_FUNCTION(0x08B0FB90u, create_record_with_high_pair, Word, (Game &game, u32 first, u32 second, Ptr<Object_08B0FB90_2> src, u32 flags)) {
    GT_FRAME(0x20u);
    const u32 flags_byte = flags & 0xFFu;
    const u32 low = src->low;
    const u32 high = src->high;
    GT_LOCAL(Object_08B0F840_3, block, 0u);
    block.second_high = high;
    block.second_low = low;
    block.first_low = 0u;
    block.first_high = 0u;
    return create_record_with_zero_value(game, first, second, &block, flags_byte);
}

// Copies the 8-byte value at `src` to bytes +0..+7 of a zeroed local block and passes the block to 0x08B0F8F0 with the low
// byte of `flags`.
GT_FUNCTION(0x08B0FDECu, create_record_with_low_pair, Word, (Game &game, u32 first, u32 second, Ptr<Object_08B0FDEC_2> src, u32 flags)) {
    GT_FRAME(0x20u);
    const u32 flags_byte = flags & 0xFFu;
    const u32 low = src->low;
    const u32 high = src->high;
    GT_LOCAL(Object_08B0F840_3, block, 0u);
    block.first_low = low;
    block.first_high = high;
    block.second_low = 0u;
    block.second_high = 0u;
    return create_record_with_zero_value(game, first, second, &block, flags_byte);
}

// Copies the 8-byte record at `source` to the stack, has request_file_with_ranges build a 0x3C-byte block from it and copies that
// block to `dest`, which it returns.
GT_FUNCTION(0x08B0FE5Cu, request_file_with_first_range, Word, (Game &game, Ptr<Object_08B0FE5C> dest, u32 key, Ptr<Object_08B0FE5C_2> source, u32 option)) {
    const u32 option_byte = option & 0xFFu;
    GT_FRAME(0x60u);
    const u32 record = frame.at(0u);
    const u32 record_first = source->first_record;
    const u32 record_second = source->f4;
    put(game, record + 4u, record_second);
    put(game, record, record_first);
    put(game, record + 8u, 0u);
    put(game, record + 0xCu, 0u);
    request_file_with_ranges(game, record + 0x10u, key, record, option_byte);
    Ptr<Object_08B0FE5C_src> from = record + 0x10u;
    const u32 end = record + 0x40u;
    Ptr<Object_08B0FE5C> to = dest;
    while (from != end) {
        const u32 word_0 = from->f0;
        const u32 word_1 = from->f4;
        const u32 word_2 = from->f8;
        const u32 word_3 = from->fC;
        to->f0 = word_0;
        to->f4 = word_1;
        to->f8 = word_2;
        to->fC = word_3;
        ++from;
        ++to;
    }
    const u32 last_2 = from->f8;
    const u32 last_0 = from->f0;
    const u32 last_1 = from->f4;
    to->f8 = last_2;
    to->f0 = last_0;
    to->f4 = last_1;
    return dest;
}

} // namespace gt::game
