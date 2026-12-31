// Functions from 08A70000 on, in address order.
#include "gt/globals/08C8E.hpp"
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08CD3.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D07.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A701B8u, hStreamWriter_the_class, Word, (Game &game)) {
    return g_hstreamwriter_class;
}

GT_FUNCTION(0x08A701C4u, hStreamWriter_holder_class, Word, (Game &game)) {
    return hStreamWriter_the_class(game);
}

GT_FUNCTION(0x08A701CCu, hStreamWriter_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_hstreamwriter_class = result;
    return result;
}

GT_FUNCTION(0x08A701F0u, hStreamWriter_forget_class, Word, (Game &game)) {
    g_hstreamwriter_class = 0u;
    return ((data_stream_writer_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A701FCu, hStreamWriter_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_h_stream_writer_class_record, text_08CB08EC, 0x1Cu, 0x08A701CCu, 0x08A70934u, 0x08A701F0u);
    }
    return 0xFFFFu;
}

// Sets a field of the linked object, when there is one.
GT_FUNCTION(0x08A70258u, func_08A70258, Word, (Game &game, Ptr<Object_08A70258> self, u32 value)) {
    const Ptr<Object_08A70258_result> linked = self->f14;
    if (linked != 0u) linked->f14 = value;
    return linked;
}

GT_FUNCTION(0x08A7026Cu, func_08A7026C, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A70274u, func_08A70274, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A7027Cu, func_08A7027C, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A70284u, func_08A70284, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A7028Cu, hStreamWriter_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_08A7028C_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = hStreamWriter_holder_class(game);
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

GT_FUNCTION(0x08A70338u, hStreamWriter_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    hStreamWriter_take_or_empty(game, out, source);
}

// 0x08A70378: call 0x08A76AB4(a0, 0x08CF6ED8); tail 0x08A7028C(a0, a1).
GT_FUNCTION(0x08A70378u, hStreamWriter_holder_from_2, Word, (Game &game, Ptr<u32> self, u32 other)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    return hStreamWriter_take_or_empty(game, self, other);
}

GT_FUNCTION(0x08A703B8u, hStreamWriter_take_if_class, Word, (Game &game, u32 self, Ptr<Object_08A703B8_1> arg)) {
    GT_FRAME(0x10u);
    const u32 record = arg->f0;
    u32 result = 0u;
    if (record != 0u) {
        const u32 found = hStreamWriter_holder_class(game);
        if (gt_game_isInstanceOf(game, record, found) != 0u) {
            gt_core_holder_reset(game, self, arg->f0);
            result = 1u;
        }
    }
    return result;
}

GT_FUNCTION(0x08A70424u, func_08A70424, Word, (Game &game, Ptr<Object_08A70424> self)) {
    const Ptr<Object_08A70424_object> object = self->owner;
    return object == 0u ? 4u : u32(object->f14);
}

GT_FUNCTION(0x08A704C8u, adhoc_init_26C820_close, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, sp, 0u);
    hStreamWriter_holder_from(game, &sp, source);
    const Ptr<Object_08A704C8_object> object = sp;
    if (object == 0u) gt_core_null_object_check(game);
    call_pointer(game, object->f0->f10C, {object});
    return gt_core_holder_destroy(game, &sp);
}

// 0x08A705F8 (a0 = the destination string slot, a1 = a pass-through argument, a2 = the mode, a3 = the pair object): only mode 3 does anything (v0 = 3 otherwise).
// 0x08A76ABC(frame + 8, pair) builds a temporary; the pair holds two objects (+4 and +8) whose virtual +0x3C gives a first and a second length; the temporary's virtual
// +0xD8 gives its size, and when the first length is below it the second length is cut to the size left (or left alone while the size covers the sum). With
// 0x08A71E70(frame + 4, argument) a result is built through the pair's virtual +0xDC(temporary, first length) and the +0x10C handler of the new object (object, that,
// second length); a size not above the first length gives 0. Every null object calls the error function 0x08A5BB7C (0x08CB08E4, or 0x08CB08FC for the new object)
// before it is read. At the end 0x08A85B1C(frame, result) fills the frame result, which goes through 0x08A5BAD8(destination, frame word) unless the destination is the
// frame itself, then both temporaries are 0x08A5B9EC'd. v0 = the last callee's.
GT_FUNCTION(0x08A705F8u, adhoc_init_26C820_write, Word, (Game &game, u32 destination, u32 argument_value, u32 mode, Ptr<Object_08A705F8_3> pair_value)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    if (mode != 3u) return 3u;
    // A pointer read after the error call that guards it (the call never returns in practice, but the read happens as in the original).
    const auto checked = [&](u32 pointer, u32 message) {
        if (pointer == 0u) gt_core_null_object_check(game);
        return pointer;
    };
    GT_LOCAL(u32, temporary, 8u);
    Holder_copy_3(game, address_of(temporary), pointer_cast<u32>(pair_value));
    const Ptr<Object_08A705F8_first_object> first_object = checked(pair_value->f4, text_08CB08E4);
    const u32 first_length = call_pointer(game, first_object->f0->f3C, {first_object}).v0;
    const Ptr<Object_08A705F8_second_object> second_object = checked(pair_value->f8, text_08CB08E4);
    u32 second_length = call_pointer(game, second_object->method_table->f3C, {second_object}).v0;
    u32 result = 0u;
    Ptr<Object_08A705F8_holder> holder = checked(temporary, text_08CB08E4);
    u32 size = call_pointer(game, holder->method_table->fD8, {holder}).v0;
    if (first_length < size) {
        const u32 sum = first_length + second_length;
        holder = checked(temporary, text_08CB08E4);
        size = call_pointer(game, holder->method_table->fD8, {holder}).v0;
        if (size < sum) {
            holder = checked(temporary, text_08CB08E4);
            size = call_pointer(game, holder->method_table->fD8, {holder}).v0;
            second_length = size - first_length;
        }
        GT_LOCAL(u32, built, 4u);
        hStream_holder_from_2(game, &built, argument_value);
        const Ptr<Object_08A705F8_object> object = checked(built, text_08CB08FC);
        const u32 handler = object->method_table->f10C;
        holder = checked(temporary, text_08CB08E4);
        const u32 piece = call_pointer(game, holder->method_table->fDC, {holder, first_length}).v0;
        result = call_address(game, handler, {object, piece, second_length}).v0;
        gt_core_holder_destroy(game, &built);
    }
    adhoc_new_integer_object(game, address_of(local_0), result);
    if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
    gt_core_holder_destroy(game, &local_0);
    return gt_core_holder_destroy(game, &temporary);
}

// The source pointer is a member: object = object + 0x18 / + 0x14.
GT_FUNCTION(0x08A707F4u, copy_member_string, Word, (Game &game, u32 self, Ptr<Object_08A707F4_1> object)) {
    Ptr<u32> argument1 = address_of(object->f18);
    GT_FRAME(0x10u);
    String_copy(game, self, argument1);
    return self;
}

// 0x08A70AC4 (a0 = object, a1 = member source): base 0x08A76ACC, vtable at +0, 0x08A71E28(+0x14, a1), then the second
// vtable at +0x18. v0 = that vtable constant.
GT_FUNCTION(0x08A70AC4u, hStreamWriter_construct, Word, (Game &game, Ptr<hStreamWriter> self, u32 other)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_hStreamWriter;
    func_08A71E28(game, address_of(self->f14), other);
    self->f18 = &g_empty_string_table;
    return &g_empty_string_table;
}

GT_FUNCTION(0x08A70B1Cu, hStreamWriter_construct_2, Void, (Game &game, Ptr<hStreamWriter> self, u32 source)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_hStreamWriter;
    func_08A71E28(game, address_of(self->f14), source);
    self->f18 = &g_empty_string_table;
}

GT_FUNCTION(0x08A70B74u, func_08A70B74, Word, (Game &game, Ptr<Object_08A70B74> self, Ptr<u32> a1)) {
    return String_assign(game, address_of(self->text), a1);
}

// Notifies the object at +0x14 and replaces it with a new one, then resets the string at +0x18.
GT_FUNCTION(0x08A70B7Cu, hStreamWriter_reset_target_and_string, Void, (Game &game, Ptr<Object_08A70B7C> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const u32 held = self + 0x14u;
    const Ptr<Object_08A70B7C_old> old = self->target;
    if (old != 0u) {
        const Ptr<Object_08A70B7C_table> table = old->method_table;
        const u32 method = table->method;
        call_address(game, method, {old});
    }
    func_08A71E18(game, &local_8, &g_empty_holder);
    if (held != address_of(local_8)) gt_core_holder_reset(game, held, local_8);
    gt_core_holder_destroy(game, &local_8);
    local_4 = &g_empty_string_table;
    String_assign(game, address_of(self->text), &local_4);
    const u32 text = local_4;
    const u32 header = text - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const u32 references = exchange_and_add(game, text - 0x4u, 0xFFFFFFFFu);
        if (static_cast<s32>(references) <= 0) String_free_block(game, header);
    }
}

GT_FUNCTION(0x08A70C44u, hStreamReader_the_class, Word, (Game &game)) {
    return g_hstreamreader_class;
}

GT_FUNCTION(0x08A70C50u, hStreamReader_holder_class, Word, (Game &game)) {
    return hStreamReader_the_class(game);
}

GT_FUNCTION(0x08A70C58u, hStreamReader_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_hstreamreader_class = result;
    return result;
}

GT_FUNCTION(0x08A70C7Cu, hStreamReader_forget_class, Word, (Game &game)) {
    g_hstreamreader_class = 0u;
    return ((data_stream_reader_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A70C88u, hStreamReader_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_h_stream_reader_class_record, text_08CB0994, 0x24u, 0x08A70C58u, 0x08A719A0u, 0x08A70C7Cu);
    }
    return 0xFFFFu;
}

// Asks object's source (virtual +0x108) to fill the result at a0, or default-constructs it.
GT_FUNCTION(0x08A70CE4u, get_source_text_or_default, Word, (Game &game, u32 self, Ptr<Object_08A70CE4_1> object)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A70CE4_source> source = object->source;
    if (source == 0u) {
        String_from_text(game, self, table_source_text, frame.at(0u));
    } else {
        call_pointer(game, source->method_table->f108, {self, source, frame.at(0u)});
    }
    return self;
}

// 0x08A70D40: appends value_word's low byte to the byte queue at self+0x18. When its word at +4 equals the one at +8 (or, after
// the same check for a null +4, which stores 1) 0x08C24AEC(queue, +4 word, &byte, queue) grows it; otherwise the byte
// is stored at the pointer and the pointer advanced by 1. v0 is the queue's word at +8 (the grow call's result there).
GT_FUNCTION(0x08A70D40u, append_byte_2, Word, (Game &game, Ptr<Object_08A70D40> self, u32 value_word)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u8, local_0, 0u);
    const Ptr<Object_08C24AEC> queue = address_of(self->buffer);
    const u32 value = value_word & 0xFFu;
    local_0 = value;
    const Ptr<Object_08A70D40_begin> begin = queue->end;
    const u32 capacity = queue->capacity;
    if (begin == capacity) {
        return insert_byte(game, queue, address_of(begin->f0), &local_0);
    }
    if (begin == 0u) {
        queue->end = 1u;
        return capacity;
    }
    begin->f0 = value;
    queue->end = queue->end + 1u;
    return capacity;
}

// If *(self+0x14) is non-null, stores value there.
GT_FUNCTION(0x08A70D9Cu, func_08A70D9C, Word, (Game &game, Ptr<Object_08A70D9C> self, u32 value)) {
    const Ptr<Object_08A70D9C_result> target = self->f14;
    if (target != 0u) target->f14 = value;
    return target;
}

GT_FUNCTION(0x08A70E1Cu, hStreamReader_take_or_empty, Void, (Game &game, Ptr<u32> out, Ptr<Object_08A70E1C_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return;
    }
    const u32 type = hStreamReader_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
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

GT_FUNCTION(0x08A70EC8u, func_08A70EC8, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A70ED0u, func_08A70ED0, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A70ED8u, func_08A70ED8, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A70EE0u, func_08A70EE0, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A70EE8u, hStreamReader_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    hStreamReader_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A70F28u, hStreamReader_holder_from_2, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    hStreamReader_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A70F68u, func_08A70F68, Word, (Game &game, Ptr<u32> target)) {
    return Holder_copy(game, target, &g_empty_holder);
}

GT_FUNCTION(0x08A70F74u, func_08A70F74, Word, (Game &game, Ptr<u32> target)) {
    return Holder_copy(game, target, &g_empty_holder);
}

// adhoc_init_26C820_close with other constants:
GT_FUNCTION(0x08A70F80u, adhoc_init_26D844_close, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, sp, 0u);
    hStreamReader_holder_from_2(game, &sp, source);
    const Ptr<Object_08A70F80_object> object = sp;
    if (object == 0u) gt_core_null_object_check(game);
    call_pointer(game, object->f0->f10C, {object});
    return gt_core_holder_destroy(game, &sp);
}

GT_FUNCTION(0x08A71064u, func_08A71064, Word, (Game &game, Ptr<Object_08A70D40> self)) {
    const Ptr<Object_08A71064_object> object = self->node;
    return object == 0u ? 4u : u32(object->f14);
}

// 0x08A7107C: 0x08A71064(self) decides: non-zero returns -1; zero calls the vtable entry +0x108 with (self, &flag, 1, -1) and returns
// the flag byte when that call returns exactly 1, else -1.
GT_FUNCTION(0x08A7107Cu, read_byte, Word, (Game &game, Ptr<Object_08A70D40> self)) {
    GT_FRAME(0x20u);
    u32 result = 0xFFFFFFFFu;
    if (func_08A71064(game, self) == 0u) {
        const u32 entry = self->f0->f108;
        put8(game, frame.at(0u), 0u);
        if (call_pointer(game, entry, {self, frame.at(0u), 1u, 0xFFFFFFFFu}).v0 == 1u) result = u8_at(game, frame.at(0u));
    }
    return result;
}

GT_FUNCTION(0x08A710DCu, read_and_append_byte, Word, (Game &game, Ptr<Object_08A70D40> self)) {
    GT_FRAME(0x10u);
    const u32 handle = read_byte(game, self);
    append_byte_2(game, self, handle);
    return handle;
}

// Block holder destructor: vtable 0x08CCD748, fill 0x08C249F8, free the block, release the member at + 0x14, base 0x08A780B0 (helper release_block_holder).
GT_FUNCTION(0x08A716A4u, hStreamReader_destroy, Word, (Game &game, Ptr<hStreamReader> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_of_hStreamReader;
    destroy_byte_range(game, self->byte_range_begin, self->byte_range_end);
    const u32 begin = self->byte_range_begin;
    if (begin != 0u) free_memory(game, begin);
    gt_core_holder_destroy(game, address_of(self->f14));
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

// Block holder destructor: vtable 0x08CCD748, fill 0x08C249F8, free the block, release the member at + 0x14, base 0x08A780B0 (helper release_block_holder).
GT_FUNCTION(0x08A7171Cu, hStreamReader_destroy_2, Word, (Game &game, Ptr<hStreamReader> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_of_hStreamReader;
    destroy_byte_range(game, self->byte_range_begin, self->byte_range_end);
    const u32 begin = self->byte_range_begin;
    if (begin != 0u) free_memory(game, begin);
    gt_core_holder_destroy(game, address_of(self->f14));
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

// 0x08A71794 (a0 = object, a1 = member source): base 0x08A76ACC, vtable at +0, 0x08A71E28(+0x14, a1), then three zero
// words at +0x18..+0x20. v0 = the address of that zero block (this + 0x18).
GT_FUNCTION(0x08A71794u, hStreamReader_construct, Word, (Game &game, Ptr<hStreamReader> self, u32 other)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_hStreamReader;
    func_08A71E28(game, address_of(self->f14), other);
    self->byte_range_begin = 0u;
    put(game, self + 0x18u + 8u, 0u);
    self->byte_range_end = 0u;
    return self + 0x18u;
}

GT_FUNCTION(0x08A717ECu, hStreamReader_construct_2, Void, (Game &game, Ptr<hStreamReader> self, u32 source)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_hStreamReader;
    func_08A71E28(game, address_of(self->f14), source);
    const Ptr<Object_08A71794_result> tail_block = self + 0x18u;
    self->byte_range_begin = 0u;
    tail_block->f8 = 0u;
    tail_block->f4 = 0u;
}

GT_FUNCTION(0x08A719ACu, hStream_the_class, Word, (Game &game)) {
    return g_hstream_class;
}

GT_FUNCTION(0x08A719B8u, hStream_holder_class, Word, (Game &game)) {
    return hStream_the_class(game);
}

GT_FUNCTION(0x08A719C0u, hStream_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_hstream_class = result;
    return result;
}

GT_FUNCTION(0x08A719E4u, hStream_forget_class, Word, (Game &game)) {
    g_hstream_class = 0u;
    return ((data_h_stream_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A719F0u, hStream_construct, Void, (Game &game, Ptr<Object_08A719F0> self)) {
    constexpr u32 kVtableD618 = methods_of_hStream;
    {
        GT_FRAME(0x10u);
        (void)SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    }
    self->method_table = kVtableD618;
    self->f14 = 2u;
    self->f18 = 0u;
}

// 0x08A71A2C: base 0x08A76ACC(this); vtable at this, +0x14 = 2, +0x18 = 0; v0 = vtable.
GT_FUNCTION(0x08A71A2Cu, hStream_construct_2, Word, (Game &game, Ptr<hStream> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_hStream;
    self->f14 = 2u;
    self->f18 = 0u;
    return methods_of_hStream;
}

// read_byte_2(this) -> the byte the virtual +0x110 reads (this, &byte, 1, -1) when it returns 1;
// -1 when it doesn't, or when +0x14 is set.
GT_FUNCTION(0x08A71A68u, read_byte_2, Word, (Game &game, Ptr<Object_08A71A68> self)) {
    u32 value = 0xFFFFFFFFu;
    if (self->status == 0u) {
        GT_FRAME(0x20u);
        put8(game, frame.at(0u), 0u);
        const u32 read = call_pointer(game, self->method_table->f110, {self, frame.at(0u), 1u, 0xFFFFFFFFu}).v0;
        if (read == 1u) value = u8_at(game, frame.at(0u));
    }
    return value;
}

// The byte argument goes into the frame slot and to the virtual at vtable +0x10C with a2 = 1; unless that returns 1,
// self +0x14 becomes 2 (v0 = 2 and v1 = 1 either way).
GT_FUNCTION(0x08A71AB8u, write_stream_byte_check_status, Void, (Game &game, Ptr<Object_08A71AB8> self, u32 byte_value)) {
    GT_FRAME(0x20u);
    const u32 slot = frame.at(0x0u);
    put8(game, slot, byte_value);
    const u32 answer = call_pointer(game, self->method_table->f10C, {self, slot, 1u}).v0;
    const bool accepted = answer == 1u;
    if (!accepted) self->status = 2u;
}

// write_variable_length_integer(stream, n): writes n as a 1-4 byte variable-length code (the high bits of the first byte
// give the length: 0, 10, 110, 1110) through the stream's virtual +0x10C(stream, bytes, length); n above
// 28 bits writes nothing.
GT_FUNCTION(0x08A71B00u, write_variable_length_integer, Void, (Game &game, Ptr<Object_08A71B00> stream, u32 n)) {
    GT_FRAME(0x20u);
    const u32 bytes = frame.at(0u);
    u32 length;
    if (n < 0x80u) {
        put8(game, bytes, static_cast<u8>(static_cast<u8>((n & 0x7Fu))));
        length = 1u;
    } else if (n < 0x4000u) {
        put8(game, bytes, static_cast<u8>(static_cast<u8>((((n >> 8) & 0x3Fu) | 0x80u))));
        put8(game, bytes + 1u, static_cast<u8>(static_cast<u8>(n)));
        length = 2u;
    } else if (n <= 0x1FFFFFu) {
        put8(game, bytes, static_cast<u8>(static_cast<u8>((((n >> 16) & 0x1Fu) | 0xC0u))));
        put8(game, bytes + 1u, static_cast<u8>(static_cast<u8>((n >> 8))));
        put8(game, bytes + 2u, static_cast<u8>(static_cast<u8>(n)));
        length = 3u;
    } else if (n <= 0x0FFFFFFFu) {
        put8(game, bytes, static_cast<u8>(static_cast<u8>((((n >> 24) & 0xFu) | 0xE0u))));
        put8(game, bytes + 1u, static_cast<u8>(static_cast<u8>((n >> 16))));
        put8(game, bytes + 2u, static_cast<u8>(static_cast<u8>((n >> 8))));
        put8(game, bytes + 3u, static_cast<u8>(static_cast<u8>(n)));
        length = 4u;
    } else {
        return;
    }
    call_pointer(game, stream->f0->f10C, {stream, bytes, length});
}

GT_FUNCTION(0x08A71C9Cu, hStream_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_h_stream_class_record, text_08CB0A68, 0x1Cu, 0x08A719C0u, 0x08A724A8u, 0x08A719E4u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A71CF8u, hStream_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08A71CF8_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = hStream_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A71E10u, func_08A71E10, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A71E18u, func_08A71E18, Void, (Game &game, Ptr<u32> target, u32 source)) {
    Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A71E20u, func_08A71E20, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A71E28u, func_08A71E28, Void, (Game &game, Ptr<u32> target, u32 source)) {
    Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A71E30u, hStream_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    hStream_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A71E70u, hStream_holder_from_2, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    hStream_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A71EB0u, func_08A71EB0, Word, (Game &game, Ptr<u32> target)) {
    return Holder_copy(game, target, &g_empty_holder);
}

GT_FUNCTION(0x08A71EBCu, func_08A71EBC, Word, (Game &game, Ptr<u32> target)) {
    return Holder_copy(game, target, &g_empty_holder);
}

GT_FUNCTION(0x08A71EC8u, adhoc_init_26E364_close, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, sp, 0u);
    hStream_holder_from_2(game, &sp, source);
    const Ptr<Object_08A71EC8_object> object = sp;
    if (object == 0u) gt_core_null_object_check(game);
    call_pointer(game, object->method_table->f11C, {object});
    return gt_core_holder_destroy(game, &sp);
}

GT_FUNCTION(0x08A71F1Cu, adhoc_init_26E364_flush, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, sp, 0u);
    hStream_holder_from_2(game, &sp, source);
    const Ptr<Object_08A71F1C_object> object = sp;
    if (object == 0u) gt_core_null_object_check(game);
    call_pointer(game, object->method_table->f120, {object});
    return gt_core_holder_destroy(game, &sp);
}

GT_FUNCTION(0x08A72308u, func_08A72308, Word, (Game &game, Ptr<hStream> self)) {
    self->method_table = methods_of_hStream;
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A72318u, hStream_destroy, Word, (Game &game, Ptr<hStream> self)) {
    self->method_table = methods_of_hStream;
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A72328u, hStream_destroy_and_free, Void, (Game &game, Ptr<hStream> self)) {
    self->method_table = methods_of_hStream;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    free_memory(game, self);
}

// Fetches a string through a virtual, converts it and assigns it to the output string.
GT_FUNCTION(0x08A724B4u, hStream_source, Word, (Game &game, u32 out, u32 source)) {
    GT_FRAME(0x30u);
    const u32 sp = frame.at(0u);
    hStream_holder_from_2(game, sp + 4u, source);
    const Ptr<Object_08A724B4_object> object = word(game, sp + 4u);
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A724B4_table> table = object->f0;
    call_pointer(game, table->source_method, {sp + 8u, object});
    StringObject_make(game, sp + 0xCu, sp + 8u);
    if (out != sp + 0xCu) gt_core_holder_reset(game, out, word(game, sp + 0xCu));
    gt_core_holder_destroy(game, sp + 0xCu);
    const u32 text = word(game, sp + 8u);
    const u32 rep = text - 0xCu;
    if (rep != &g_empty_string_sentinel) {
        const s32 left = static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
        if (left <= 0) String_free_block(game, rep);
    }
    return gt_core_holder_destroy(game, sp + 4u);
}

GT_FUNCTION(0x08A72598u, func_08A72598, Word, (Game &game, u32 target, u32 source)) {
    return func_08A5D41C(game, target, source);
}

GT_FUNCTION(0x08A725A0u, Class_08CD3990_construct, Void, (Game &game, Ptr<u32> self, u32 holder)) {
    GT_FRAME(0x10u);
    Class_08CD2578_construct(game, pointer_cast<Object_08A5D544>(self), holder);
    *self = methods_08CD3990;
}

// 0x08A725D0: base 0x08A5D5A0, vtable 0x08CD3990.
GT_FUNCTION(0x08A725D0u, Class_08CD3990_construct_2, Word, (Game &game, Ptr<u32> self, u32 holder)) {
    GT_FRAME(0x10u);
    Class_08CD2578_construct(game, pointer_cast<Object_08A5D544>(self), holder);
    *self = methods_08CD3990;
    return methods_08CD3990;
}

// 0x08A72600: func_08A5D444(a0, a1) then ensure_child_with_mode_six(a1, its answer).
GT_FUNCTION(0x08A72600u, ensure_resolved_child_mode_six, Word, (Game &game, u32 first, Ptr<Object_08A192D4_1> second)) {
    u32 answer;
    {
        GT_FRAME(0x10u);
        answer = func_08A5D444(game, first);
    }
    return ensure_child_with_mode_six(game, second, answer);
}

GT_FUNCTION(0x08A7262Cu, func_08A7262C, Void, (Game &)) {
}

GT_FUNCTION(0x08A72634u, func_08A72634, Void, (Game &)) {
}

GT_FUNCTION(0x08A7263Cu, func_08A7263C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A5D40C(game, target, source);
}

GT_FUNCTION(0x08A72644u, func_08A72644, Word, (Game &game, u32 target, u32 source)) {
    return func_08A5D40C(game, target, source);
}

GT_FUNCTION(0x08A7264Cu, func_08A7264C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A5D41C(game, target, source);
}

GT_FUNCTION(0x08A72654u, func_08A72654, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD3990;
    return destroy_holder_and_weak_reference(game, pointer_cast<Object_08A5D638>(self));
}

GT_FUNCTION(0x08A72664u, Class_08CD3990_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD3990;
    return destroy_holder_and_weak_reference(game, pointer_cast<Object_08A5D638>(self));
}

GT_FUNCTION(0x08A72674u, Class_08CD3990_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD3990;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A5D638u, {self});
    }
    free_memory(game, self);
}

// pop_item(stack) -> &items[--count] (items at +0, count at +0x1C).
GT_FUNCTION(0x08A72708u, pop_item, Word, (Game &game, Ptr<Object_08A726B0> self)) {
    const u32 count = self->count - 1u;
    self->count = count;
    return self->items + (count << 2);
}

// func_08A72724(stack) -> &items[top - 1] (the word stack of pop_items).
GT_FUNCTION(0x08A72724u, func_08A72724, Word, (Game &game, Ptr<Object_08A726B0> self)) {
    return self->items + (self->count << 2) - 4u;
}

// pop_items(stack, n) -> &items[top -= n]: pops n words (items at +0x0, top at +0x1C);
// func_08A6159C(this, n): pops from the stack at +0x3C when n > 0, else returns 0.
GT_FUNCTION(0x08A7273Cu, pop_items, Word, (Game &game, Ptr<Object_08A726B0> stack, u32 count)) {
    const u32 top = stack->count - count;
    stack->count = top;
    return stack->items + (top << 2);
}

// func_08B2080C with other constants:
GT_FUNCTION(0x08A72758u, func_08A72758, Word, (Game &game, Ptr<Object_08A72758> self)) {
    const u32 value = self->start;
    return self->f14 - value;
}

// func_08A72768(stack, i) -> &items[base + i] (base at +0xC).
GT_FUNCTION(0x08A72768u, func_08A72768, Word, (Game &game, Ptr<Object_08A72768> self, u32 index)) {
    return self->base + ((self->start_index + index) << 2);
}

GT_FUNCTION(0x08A72780u, func_08A72780, Word, (Game &game, Ptr<Object_08A72780> self, u32 index)) {
    return self->base + (index << 2);
}

GT_FUNCTION(0x08A72790u, func_08A72790, Word, (Game &game, Ptr<Object_08A72790> self)) {
    return self->f8;
}

// func_08A72768 with other constants:
GT_FUNCTION(0x08A72798u, func_08A72798, Word, (Game &game, Ptr<Object_08A72798> self, u32 index)) {
    return self->base + ((self->start_index + index) << 2);
}

GT_FUNCTION(0x08A727B0u, func_08A727B0, Word, (Game &game, Ptr<Object_08A727B0> self)) {
    const u32 value = self->start;
    return self->fC - value;
}

// create_with_groups(a, b, c, d) -> a new (a + b + c + d) * 4 + 32-byte object initialize_groups builds, or 0.
GT_FUNCTION(0x08A72818u, create_with_groups, Word, (Game &game, u32 a, u32 b, u32 c, u32 d)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A726B0> object = allocate_memory(game, ((a + b + c + d) << 2) + 32u, 4u);
    if (object != 0u) (void)initialize_groups(game, object, a, b, c, d);
    return object;
}

// push_value_3(this, value*): appends *value at slot +0x1C of the array at +0x0 (keeping the high
// mark at +0x18).
GT_FUNCTION(0x08A728A0u, push_value_3, Word, (Game &game, Ptr<Object_08A726B0> self, Ptr<Object_08A61584_1> value)) {
    u32 count = self->count;
    const u32 slot = self->items + (count << 2);
    if (slot != value) {
        {
            GT_FRAME(0x10u);
            (void)gt_core_holder_reset(game, slot, value->holder);
        }
        count = self->count;
    }
    const u32 result = static_cast<s32>(self->value_top) < static_cast<s32>(count) ? 1u : 0u;
    if (result != 0u) self->value_top = count;
    self->count = count + 1u;
    return result;
}

// pop_values_to_frame(stack, n): pops the value stack (data +0x0, top +0x18) down to the frame base +0x14 + n,
// clearing every popped slot to a fresh Holder_make_empty value.
GT_FUNCTION(0x08A728FCu, pop_values_to_frame, Void, (Game &game, Ptr<Object_08A726B0> self, u32 frame_offset)) {
    const u32 floor = self->floor_base + frame_offset;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    for (u32 top = self->value_top; !(static_cast<s32>(top) < static_cast<s32>(floor)); --top) {
        const u32 slot = self->items + (top << 2);
        (void)Holder_make_empty(game, address_of(local_0));
        if (slot != address_of(local_0)) (void)gt_core_holder_reset(game, slot, local_0);
        gt_core_holder_destroy(game, &local_0);
    }
    self->value_top = floor - 1u;
}

// set_frame_item(stack, i, const holder *h) -> &items[base + i] after storing *h there (and raising the
// high-water mark at +0x10 to base + i).
GT_FUNCTION(0x08A729A4u, set_frame_item, Word, (Game &game, Ptr<Object_08A726B0> stack, u32 local_index, Ptr<Object_08A729A4_2> source)) {
    const u32 index = stack->frame_base + local_index;
    if (static_cast<s32>(stack->index_top) < static_cast<s32>(index))
        stack->index_top = index;
    const u32 item = stack->items + (index << 2);
    if (item != source) {
        GT_FRAME(0x10u);
        (void)gt_core_holder_reset(game, item, source->f0);
    }
    return item;
}

// release_items_to_frame(stack, n): pops the value stack (data +0x0, top +0x10) down to the frame base +0xC + n;
// each non-empty slot is cleared and its old value's virtual +0x20 run (a destructor-like release).
GT_FUNCTION(0x08A729F8u, release_items_to_frame, Void, (Game &game, Ptr<Object_08A726B0> self, u32 frame_offset)) {
    const u32 floor = self->frame_base + frame_offset;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    for (u32 top = self->index_top; !(static_cast<s32>(top) < static_cast<s32>(floor)); --top) {
        const u32 offset = top << 2;
        const Ptr<u32> slot = self->items + offset;
        if (*slot == 0u) continue;
        (void)Holder_copy_3(game, address_of(local_4), slot);
        const u32 data = self->items;
        (void)Holder_make_empty(game, address_of(local_0));
        if (data + offset != address_of(local_0)) (void)gt_core_holder_reset(game, data + offset, local_0);
        (void)gt_core_holder_destroy(game, &local_0);
        const Ptr<Object_08A729F8_old> old = local_4;
        if (old == 0u) (void)gt_core_null_object_check(game);
        call_pointer(game, old->f0->f20, {old});
        gt_core_holder_destroy(game, &local_4);
    }
    self->index_top = floor - 1u;
}

// ---- 0x08A72AF4 (a0 = list): reset through 0x08A728FC / 0x08A729F8, then for every entry of the
// array the count at +0xC selects, build a temporary and assign it into the entry. ----
GT_FUNCTION(0x08A72AF4u, reset_and_empty_entries, Void, (Game &game, Ptr<Object_08A726B0> list)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    pop_values_to_frame(game, list, 0u);
    release_items_to_frame(game, list, 0u);
    u32 count = list->frame_base;
    if (static_cast<s32>(count) <= 0) {
        return;
    }
    u32 index = 0u;
    do {
        const u32 element = list->items + (index << 2);
        Holder_make_empty(game, address_of(local_0));
        if (element != address_of(local_0)) gt_core_holder_reset(game, element, local_0);
        gt_core_holder_destroy(game, &local_0);
        count = list->frame_base;
        ++index;
    } while (static_cast<s32>(index) < static_cast<s32>(count));
}

// reset_and_free_entries(this): reset_and_empty_entries(this), then frees the 32 + 4 * count bytes (count at +0x4).
GT_FUNCTION(0x08A72B94u, reset_and_free_entries, Void, (Game &game, Ptr<Object_08A726B0> self)) {
    {
        GT_FRAME(0x10u);
        reset_and_empty_entries(game, self);
    }
    free_memory(game, self);
}

// set_item_2(array, i, const holder *h) -> &items[i] after storing *h there (gt_core_holder_reset),
// unless it is h itself.
GT_FUNCTION(0x08A72BD8u, set_item_2, Word, (Game &game, Ptr<Object_08A726B0> registry, u32 key, Ptr<Object_08A72BD8_2> source)) {
    const u32 item = registry->items + (key << 2);
    if (item != source) {
        GT_FRAME(0x10u);
        (void)gt_core_holder_reset(game, item, source->f0);
    }
    return item;
}

// 0x08A72C14 (a0 = self): two setup calls, then for each of the `count` (+0xC, signed) entries of the array at
// +0 call 0x08A76AA0 on a temp, release the entry through 0x08A5BAD8 when it is not the temp's own end, and 0x08A5B9EC.
// v0 = 0 after a loop, else the count (a count <= 0 is returned as is).
GT_FUNCTION(0x08A72C14u, reset_and_empty_entries_2, Word, (Game &game, Ptr<Object_08A726B0> self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    pop_values_to_frame(game, self, 0u);
    release_items_to_frame(game, self, 0u);
    u32 count = self->frame_base;
    if (static_cast<s32>(count) > 0) {
        u32 index = 0u;
        do {
            const u32 slot = self->items + (index << 2);
            index += 1u;
            Holder_make_empty(game, address_of(local_0));
            if (slot != address_of(local_0)) gt_core_holder_reset(game, slot, local_0);
            gt_core_holder_destroy(game, &local_0);
            count = self->frame_base;
        } while (static_cast<s32>(index) < static_cast<s32>(count));
        return 0u;
    } else {
        return count;
    }
}

GT_FUNCTION(0x08A72CB4u, hShort_the_class, Word, (Game &game)) {
    return g_hshort_class;
}

GT_FUNCTION(0x08A72CC0u, hShort_holder_class, Word, (Game &game)) {
    return hShort_the_class(game);
}

GT_FUNCTION(0x08A72CC8u, hShort_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_hshort_class = result;
    return result;
}

GT_FUNCTION(0x08A72CECu, hShort_forget_class, Word, (Game &game)) {
    g_hshort_class = 0u;
    return ((data_h_short_class) & 0xFFFF0000u);
}

// 0x08A72CF8: func_272ACC(this, value); halfword this+0x14 = value (seh then sh: the low 16 bits); this+0 = 0x08CD1FB0; v0 = 0x08CD1FB0.
GT_FUNCTION(0x08A72CF8u, hShort_construct_2, Word, (Game &game, Ptr<hShort> self, u32 value)) {
    const u16 half = static_cast<u16>(value);
    {
        GT_FRAME(0x10u);
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    }
    self->f14 = half;
    self->method_table = pointer_cast<Object_08A72CF8_0>(methods_of_hShort);
    return methods_of_hShort;
}

GT_FUNCTION(0x08A72D38u, hShort_construct, Void, (Game &game, Ptr<hShort> object, u32 key)) {
    GT_FRAME(0x10u);
    {
        u32 value = static_cast<u32>(static_cast<s32>(static_cast<s16>(key)));
        const Ptr<hShort> self = object;
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
        if (2u == 2u) self->f14 = static_cast<u16>(value);
        else put8(game, self + 0x14u, static_cast<u8>(value));
        self->method_table = pointer_cast<Object_08A72CF8_0>(methods_of_hShort);
    }
}

GT_FUNCTION(0x08A72E44u, func_08A72E44, Void, (Game &game, Ptr<Object_08A72E44> self, u32 value)) {
    self->f14 = static_cast<u16>(value);
}

GT_FUNCTION(0x08A72E4Cu, hShort_value, Void, (Game &)) {
}

// Whether the halfword at +0x14 is set.
GT_FUNCTION(0x08A72E5Cu, hShort_to_bool, Word, (Game &game, Ptr<hShort> self)) {
    return self->f14 != 0u ? 1u : 0u;
}

// The signed halfword at self+0x14, sign-extended to 64 bits.
GT_FUNCTION(0x08A72E80u, hShort_to_int64, DoubleWord, (Game &game, Ptr<hShort> self)) {
    const s32 value = s16(self->f14);
    return pair(static_cast<u32>(value), static_cast<u32>(value >> 31));
}

GT_FUNCTION(0x08A72E90u, hShort_to_uint8, Word, (Game &game, Ptr<hShort> self)) {
    return u8_at(game, self + 20u);
}

GT_FUNCTION(0x08A72E98u, hShort_to_uint16, Word, (Game &game, Ptr<hShort> self)) {
    return self->f14;
}

GT_FUNCTION(0x08A72EA0u, hShort_to_uint32, Word, (Game &game, Ptr<hShort> self)) {
    return self->f14;
}

// The halfword at self+0x14, zero-extended to 64 bits.
GT_FUNCTION(0x08A72EA8u, hShort_to_uint64, DoubleWord, (Game &game, Ptr<hShort> self)) {
    const u32 value = self->f14;
    return pair(value & 0xFFFFu, 0u);
}

// The signed halfword at self+0x14 as a float.
GT_FUNCTION(0x08A72EB8u, hShort_to_float, Float, (Game &game, Ptr<hShort> self)) {
    const s32 value = s16(self->f14);
    return static_cast<float>(value);
}

GT_FUNCTION(0x08A72EC8u, hShort_to_double, Word, (Game &game, Ptr<hShort> self)) {
    GT_FRAME(0x10u);
    return static_cast<u32>(convert_int_to_double(game, static_cast<u32>(static_cast<s32>(static_cast<s16>(self->f14)))));
}

GT_FUNCTION(0x08A72EE4u, hShort_byte_address, Word, (Game &game, Ptr<hShort> self, u32 index)) {
    u32 count;
    {
        GT_FRAME(0x10u);
        count = call_pointer(game, self->method_table->fD8, {self, index}).v0;
    }
    const u32 value = index < count ? self + 20u + index : 0u;
    return value;
}

GT_FUNCTION(0x08A72FF0u, hShort_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_h_short_class_record, text_08CB0BB0, 0x18u, 0x08A72CC8u, 0x08A742ECu, 0x08A72CECu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A7304Cu, func_08A7304C, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A73054u, func_08A73054, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A7305Cu, func_08A7305C, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A73064u, func_08A73064, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A7306Cu, hShort_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08A7306C_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = hShort_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A73188u, construct_and_assign, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    assign_or_insert_2(game, out, source);
}

GT_FUNCTION(0x08A731C8u, construct_and_assign_2, Word, (Game &game, Ptr<u32> self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    return assign_or_insert_2(game, self, argument_value);
}

GT_FUNCTION(0x08A73298u, hShort_assign_value, Word, (Game &game, Ptr<hShort> self, Ptr<Object_08A73298_1> source)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    const Ptr<Object_08A73298_object> object = source->f0;
    if (object == 0u) gt_core_null_object_check(game);
    self->f14 = (result = call_pointer(game, object->method_table->f38, {object}).v0);
    return result;
}

// 08A732EC `seh $s1, $key`: the key is the sign-extended halfword of key.
GT_FUNCTION(0x08A732ECu, make_short_object, Word, (Game &game, Ptr<u32> self, u32 key)) {
    u32 argument_value = static_cast<u32>(static_cast<s16>(key));
    GT_FRAME(0x20u);
    const Ptr<hShort> block = allocate_memory(game, 0x18u, 4u);
    hShort_construct(game, block, argument_value);
    put(game, frame.at(0u), block);
    return Holder_copy(game, self, frame.at(0u));
}

// make_short_object_2(holder *out, short x): out = a new 24-byte hShort_construct(x) (Holder_copy).
GT_FUNCTION(0x08A7334Cu, make_short_object_2, Void, (Game &game, Ptr<u32> out, u32 short_value)) {
    const auto x = static_cast<u32>(static_cast<s32>(static_cast<s16>(short_value)));
    GT_FRAME(0x20u);
    const Ptr<hShort> object = allocate_memory(game, 24u, 4u);
    (void)hShort_construct(game, object, x);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A733ACu, hShort_converted, Word, (Game &game, Ptr<hShort> self, u32, Ptr<Object_08A733AC_2> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A733AC_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, object->method_table->f38, {object}).v0;
    make_short_object_2(game, &local_0, value);
    Holder_copy_3(game, self, &local_0);
    gt_core_holder_destroy(game, &local_0);
    return self;
}

GT_FUNCTION(0x08A73420u, hShort_copy_of_value, Word, (Game &game, Ptr<hShort> value, Ptr<Object_08A73420_1> object)) {
    GT_FRAME(0x20u);
    {
        u32 slot = frame.at(0x0u);
        u32 key = static_cast<u32>(static_cast<s32>(static_cast<s16>((object->f14))));
        const Ptr<hShort> self = value;
        make_short_object_2(game, slot, key);
        Holder_copy_3(game, self, slot);
        gt_core_holder_destroy(game, slot);
        return self;
    }
}

// 0x08A73464: the same allocation shape, with 0x08A72D38 as the constructor.
GT_FUNCTION(0x08A73464u, make_zero_short_object, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    const Ptr<hShort> allocated = allocate_memory(game, 0x18u, 4u);
    hShort_construct(game, allocated, 0u);
    put(game, frame.at(0u), allocated);
    return Holder_copy(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A734B8u, make_zero_short_object_2, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const u32 slot = frame.at(0x0u);
    const Ptr<hShort> node = allocate_memory(game, 0x18u, 4u);
    hShort_construct(game, node, 0u);
    put(game, slot, node);
    Holder_copy(game, out, slot);
}

GT_FUNCTION(0x08A7350Cu, assign_zero_short, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    make_zero_short_object_2(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08A7354Cu, func_08A7354C, Word, (Game &game, Ptr<hShort> self)) {
    self->method_table = pointer_cast<Object_08A72CF8_0>(methods_of_hShort);
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A7355Cu, hShort_destroy, Word, (Game &game, Ptr<hShort> self)) {
    self->method_table = pointer_cast<Object_08A72CF8_0>(methods_of_hShort);
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A7356Cu, hShort_destroy_and_free, Void, (Game &game, Ptr<hShort> self)) {
    self->method_table = pointer_cast<Object_08A72CF8_0>(methods_of_hShort);
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08A73D2Cu, pre_increment_signed_half, Word, (Game &game, Ptr<Object_08A73D2C> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 mask = 2u == 2u ? 0xFFFFu : 0xFFu;
    u32 value = ((2u == 2u ? u32(self->f14) : u8_at(game, self + 0x14u)) + 1u) & mask;
    if (true) value = 2u == 2u ? static_cast<u32>(static_cast<s16>(value)) : static_cast<u32>(static_cast<s8>(value));
    if (2u == 2u) self->f14 = value;
    else put8(game, self + 0x14u, value);
    adhoc_new_integer_object(game, address_of(slot), value);
    {
        if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
        return gt_core_holder_destroy(game, &slot);
    }
}

GT_FUNCTION(0x08A73D84u, pre_decrement_signed_half, Word, (Game &game, Ptr<Object_08A73D84> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 mask = 2u == 2u ? 0xFFFFu : 0xFFu;
    u32 value = ((2u == 2u ? u32(self->f14) : u8_at(game, self + 0x14u)) + 0xFFFFFFFFu) & mask;
    if (true) value = 2u == 2u ? static_cast<u32>(static_cast<s16>(value)) : static_cast<u32>(static_cast<s8>(value));
    if (2u == 2u) self->f14 = value;
    else put8(game, self + 0x14u, value);
    adhoc_new_integer_object(game, address_of(slot), value);
    {
        if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
        return gt_core_holder_destroy(game, &slot);
    }
}

GT_FUNCTION(0x08A73DDCu, post_increment_signed_half, Word, (Game &game, Ptr<Object_08A73DDC> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 old = 2u == 4u ? self->f14
                  : 2u == 2u ? static_cast<u32>(s16_at(game, self + 0x14u))
                                : static_cast<u32>(static_cast<s8>(u8_at(game, self + 0x14u)));
    const u32 stepped = old + 1u;
    if (2u == 4u) self->f14 = stepped;
    else if (2u == 2u) put16(game, self + 0x14u, stepped);
    else put8(game, self + 0x14u, stepped);
    adhoc_new_integer_object(game, address_of(slot), false ? stepped : old);
    {
        if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
        return gt_core_holder_destroy(game, &slot);
    }
}

GT_FUNCTION(0x08A73E30u, post_decrement_signed_half, Word, (Game &game, Ptr<Object_08A73E30> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 old = 2u == 4u ? self->f14
                  : 2u == 2u ? static_cast<u32>(s16_at(game, self + 0x14u))
                                : static_cast<u32>(static_cast<s8>(u8_at(game, self + 0x14u)));
    const u32 stepped = old + 0xFFFFFFFFu;
    if (2u == 4u) self->f14 = stepped;
    else if (2u == 2u) put16(game, self + 0x14u, stepped);
    else put8(game, self + 0x14u, stepped);
    adhoc_new_integer_object(game, address_of(slot), false ? stepped : old);
    {
        if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
        return gt_core_holder_destroy(game, &slot);
    }
}

} // namespace gt::game
