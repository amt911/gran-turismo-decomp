// Functions from 08A88000 on, in address order.
#include "gt/globals/08CB1.hpp"
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CBB.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08CD3.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D07.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A88004u, func_08A88004, Word, (Game &game, Ptr<hFloat> self)) {
    self->method_table = pointer_cast<Object_08A876C8_0>(methods_of_hFloat);
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A88014u, hFloat_destroy, Word, (Game &game, Ptr<hFloat> self)) {
    self->method_table = pointer_cast<Object_08A876C8_0>(methods_of_hFloat);
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A88024u, hFloat_destroy_and_free, Void, (Game &game, Ptr<hFloat> self)) {
    self->method_table = pointer_cast<Object_08A876C8_0>(methods_of_hFloat);
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08A88060u, add_float_2, Void, (Game &game, Ptr<Object_08A88060> self, u32 out, u32, Ptr<Object_08A88060_3> other_holder)) {
    char op = '+';
    const Ptr<Object_08A88060_object> object = other_holder->f0;
    const float mine = self->f14;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    const float other = call_pointer(game, object->method_table->f54, {object}).f0;
    const float result = op == '*' ? hot::psp_mul(mine, other) : op == '+' ? mine + other : mine - other;
    (void)adhoc_new_float_object(game, address_of(local_0), result);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A880E0u, subtract_float, Void, (Game &game, Ptr<Object_08A880E0> self, u32 out, u32, Ptr<Object_08A880E0_3> other_holder)) {
    char op = '-';
    const Ptr<Object_08A880E0_object> object = other_holder->f0;
    const float mine = self->f14;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    const float other = call_pointer(game, object->f0->f54, {object}).f0;
    const float result = op == '*' ? hot::psp_mul(mine, other) : op == '+' ? mine + other : mine - other;
    (void)adhoc_new_float_object(game, address_of(local_0), result);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    gt_core_holder_destroy(game, &local_0);
}

// Float value operators (float_value_op): multiply_float_2 (product), add_float_2 (sum), subtract_float
// (difference).
GT_FUNCTION(0x08A88160u, multiply_float_2, Void, (Game &game, Ptr<Object_08A88160> self, u32 out, u32, Ptr<Object_08A88160_3> other_holder)) {
    char op = '*';
    const Ptr<Object_08A88160_object> object = other_holder->f0;
    const float mine = self->f14;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    const float other = call_pointer(game, object->method_table->f54, {object}).f0;
    const float result = op == '*' ? hot::psp_mul(mine, other) : op == '+' ? mine + other : mine - other;
    (void)adhoc_new_float_object(game, address_of(local_0), result);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    gt_core_holder_destroy(game, &local_0);
}

// divide_float(this, out, _, holder): out = a float value (adhoc_new_float_object) of this +0x14 over what the held
// object's virtual +0x54 returns (asked twice).
GT_FUNCTION(0x08A881E0u, divide_float, Void, (Game &game, Ptr<Object_08A881E0> self, u32 out, u32, Ptr<Object_08A881E0_3> holder)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    Ptr<Object_08A881E0_object> object = holder->f0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    (void)call_address(game, object->f0->f54, {object});
    object = holder->f0;
    const float mine = self->f14;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const float other = call_pointer(game, object->f0->f54, {object}).f0;
    (void)adhoc_new_float_object(game, address_of(local_0), mine / other);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    gt_core_holder_destroy(game, &local_0);
}

// raise_float_to_power(this, holder *out, _, holder): out = a float value (adhoc_new_float_object) of raise_to_power_checked(this's
// +0x14, the held object's virtual +0x54).
GT_FUNCTION(0x08A8836Cu, raise_float_to_power, Void, (Game &game, Ptr<Object_08A8836C> self, u32 out, u32, Ptr<Object_08A8836C_3> object)) {
    const Ptr<Object_08A8836C_held> held = object->held_object;
    const float mine = self->f14;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    if (held == 0u) (void)gt_core_null_object_check(game);
    const float theirs = call_pointer(game, held->method_table->f54, {held}).f0;
    (void)adhoc_new_float_object(game, address_of(local_0), raise_to_power_checked(game, mine, theirs));
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A883F8u, float_equal_holder, Void, (Game &game, Ptr<Object_08A883F8> self, u32 out, u32, Ptr<Object_08A883F8_3> other_holder)) {
    char mode = '=';
    const Ptr<Object_08A883F8_object> object = other_holder->f0;
    const float mine = self->f14;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    const float other = call_pointer(game, object->method_table->f54, {object}).f0;
    const bool flag = mode == '=' ? mine == other : mode == 'g' ? mine < other : other < mine;
    (void)adhoc_new_bool_object(game, address_of(local_0), flag ? 1u : 0u);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    gt_core_holder_destroy(game, &local_0);
}

// compare_float_virtual_not_equal(this, holder *out, _, holder): out = a bool value (adhoc_new_bool_object): whether this's float +0x14
// differs from the held object's virtual +0x54 (true for NaN).
GT_FUNCTION(0x08A88488u, compare_float_virtual_not_equal, Void, (Game &game, Ptr<Object_08A88488> self, u32 out, u32, Ptr<Object_08A88488_3> other_holder)) {
    const Ptr<Object_08A88488_object> object = other_holder->f0;
    const float mine = self->f14;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    const float other = call_pointer(game, object->method_table->f54, {object}).f0;
    (void)adhoc_new_bool_object(game, address_of(local_0), mine == other ? 0u : 1u);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    gt_core_holder_destroy(game, &local_0);
}

// Float comparisons (float_compare_value): compare_float_virtual_greater (other < mine), float_equal_holder (equal).
GT_FUNCTION(0x08A88518u, compare_float_virtual_greater, Void, (Game &game, Ptr<Object_08A88518> self, u32 out, u32, Ptr<Object_08A88518_3> other_holder)) {
    char mode = 'l';
    const Ptr<Object_08A88518_object> object = other_holder->f0;
    const float mine = self->f14;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    const float other = call_pointer(game, object->method_table->f54, {object}).f0;
    const bool flag = mode == '=' ? mine == other : mode == 'g' ? mine < other : other < mine;
    (void)adhoc_new_bool_object(game, address_of(local_0), flag ? 1u : 0u);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    gt_core_holder_destroy(game, &local_0);
}

// Float comparisons (float_compare_value): compare_float_virtual_less (mine < other).
GT_FUNCTION(0x08A88638u, compare_float_virtual_less, Void, (Game &game, Ptr<Object_08A88638> self, u32 out, u32, Ptr<Object_08A88638_3> other_holder)) {
    char mode = 'g';
    const Ptr<Object_08A88638_object> object = other_holder->f0;
    const float mine = self->f14;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    const float other = call_pointer(game, object->f0->f54, {object}).f0;
    const bool flag = mode == '=' ? mine == other : mode == 'g' ? mine < other : other < mine;
    (void)adhoc_new_bool_object(game, address_of(local_0), flag ? 1u : 0u);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A88758u, make_logical_not, Word, (Game &game, Ptr<Object_08A88758> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 value = call_pointer(game, self->method_table->f30, {self}).v0;
    adhoc_new_bool_object(game, address_of(slot), (value ^ 1u) & 0xFFu);
    {
        if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
        return gt_core_holder_destroy(game, &slot);
    }
}

// negate_float(self, target): adhoc_new_float_object(temp, -self->+0x14 as a float) builds a value object that goes to target.
GT_FUNCTION(0x08A887ACu, negate_float, Word, (Game &game, Ptr<Object_08A887AC> self, u32 target)) {
    const float value = -self->f14;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temporary, 0u);
    adhoc_new_float_object(game, address_of(temporary), value);
    {
        if (target != address_of(temporary)) gt_core_holder_reset(game, target, temporary);
        return gt_core_holder_destroy(game, &temporary);
    }
}

// Assigns a temporary made with 0.0f to the a0 object, then releases it.
GT_FUNCTION(0x08A889A0u, assign_zero_float, Void, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    adhoc_new_float_object(game, address_of(local_0), 0.0f);
    if (self != address_of(local_0)) {
        gt_core_holder_reset(game, self, local_0);
    }
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A88C04u, hFileStream_the_class, Word, (Game &game)) {
    return g_file_stream_class_handle;
}

GT_FUNCTION(0x08A88C10u, hFileStream_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_file_stream_class_handle = result;
    return result;
}

GT_FUNCTION(0x08A88C34u, hFileStream_forget_class, Word, (Game &game)) {
    g_file_stream_class_handle = 0u;
    return ((data_h_file_stream_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A88C40u, hFileStream_holder_class, Word, (Game &game)) {
    return hFileStream_the_class(game);
}

// Copies a buffer through a 4 KiB ring, flushing through the virtual at +0x120 each time it fills; returns the length.
GT_FUNCTION(0x08A88C48u, hFileStream_write_buffered, Word, (Game &game, Ptr<Object_08A88C48> self, u32 source, u32 length)) {
    GT_FRAME(0x20u);
    u32 done = 0u;
    if (length != 0u) {
        do {
            const u32 position = word(game, self + 0x140u);
            u32 chunk = length - done;
            const Ptr<u8> buffer = self->buffer.archive_data.file_request.method_table;
            if (!(chunk + position < 0x1000u)) chunk = 0x1000u - position;
            gt_libc_memcpy(game, buffer + position, source + done, chunk);
            const u32 filled = chunk + word(game, self + 0x140u);
            done += chunk;
            put(game, self + 0x140u, filled);
            if (!(filled < 0x1000u)) {
                const Ptr<Object_08A88C48_table> table = self->method_table;
                const u32 flush = table->flush;
                low_word_before(game, table); call_address(game, flush, {self});
            }
        } while (done < length);
    }
    return done;
}

// hFileStream_flush_write_buffer(this): when bit 1 of +0x18 is set: call_handle_virtual_with_value(this + 0x20, &{+0x138, +0x140}) when
// +0x140 is set, then clears +0x13C / +0x140.
GT_FUNCTION(0x08A88D50u, hFileStream_flush_write_buffer, Void, (Game &game, Ptr<Object_08A88C48> self)) {
    const u32 answer = self->flags & 2u;
    if (answer == 0u) return;
    if (const u32 handle = word(game, self + 0x140u); handle != 0u) {
        GT_FRAME(0x20u);
        put(game, frame.at(4u), handle);
        put(game, frame.at(0u), self->buffer.archive_data.file_request.method_table);
        call_handle_virtual_with_value(game, address_of(self->buffer), frame.at(0u));
    }
    self->buffer.archive_data.file_request.f4 = 0u;
    put(game, self + 0x140u, 0u);
}

GT_FUNCTION(0x08A88DE8u, func_08A88DE8, Word, (Game &game, Ptr<Object_08A88C48> self)) {
    return close_file_stream_state(game, self);
}

GT_FUNCTION(0x08A88DF0u, hFileStream_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_class_record_file_stream, text_08CB19E4, 0x148u, 0x08A88C10u, 0x08A89744u, 0x08A88C34u);
    }
    return 0xFFFFu;
}

// Reads `size` bytes through the object's 0x1000-byte buffer; returns the number copied.
GT_FUNCTION(0x08A88E4Cu, hFileStream_read_bytes, Word, (Game &game, Ptr<Object_08A88C48> self, u32 destination, u32 size)) {
    GT_FRAME(0x30u);
    u32 total = 0u;
    if (size != 0u) {
        u32 position = word(game, self + 0x140u);
        do {
            u32 filled = self->buffer.archive_data.file_request.f4;
            const u32 wanted = size - total;
            u32 chunk;
            for (;;) {
                if (!(position < filled)) {
                    const Ptr<u8> buffer = self->buffer.archive_data.file_request.method_table;
                    put(game, frame.at(4u), 0x1000u);
                    put(game, frame.at(0u), buffer);
                    filled = forward_value_with_flag(game, self + 0x20u, frame.at(0u));
                    self->buffer.archive_data.file_request.f4 = filled;
                    position = 0u;
                    put(game, self + 0x140u, 0u);
                }
                chunk = filled < position + wanted ? filled - position : wanted;
                if (chunk != 0u) break;
                if (filled < 0x1000u) {
                    self->mode = 1u;
                    return total;
                }
            }
            gt_libc_memcpy(game, destination + total, self->buffer.archive_data.file_request.method_table + position, chunk);
            position = word(game, self + 0x140u);
            total += chunk;
            position += chunk;
            put(game, self + 0x140u, position);
        } while (total < size);
    }
    return total;
}

GT_FUNCTION(0x08A88FC4u, hFileStream_take_if_class, Word, (Game &game, u32 self, Ptr<Object_08A88FC4_1> arg)) {
    GT_FRAME(0x10u);
    const u32 record = arg->record;
    u32 result = 0u;
    if (record != 0u) {
        const u32 found = hFileStream_holder_class(game);
        if (gt_game_isInstanceOf(game, record, found) != 0u) {
            gt_core_holder_reset(game, self, arg->record);
            result = 1u;
        }
    }
    return result;
}

GT_FUNCTION(0x08A89030u, hFileStream_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_08A89030_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = hFileStream_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->f0);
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

GT_FUNCTION(0x08A890DCu, hFileStream_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_08A71E10(game, out, &g_empty_holder);  // a holder that holds nothing
    hFileStream_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A8911Cu, hFileStream_holder_from_2, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        func_08A71E10(game, self, &g_empty_holder);
    }
    return hFileStream_take_or_empty(game, self, argument_value);
}

GT_FUNCTION(0x08A8915Cu, func_08A8915C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A71E20(game, target, source);
}

GT_FUNCTION(0x08A89164u, func_08A89164, Word, (Game &game, u32 target, u32 source)) {
    return func_08A71E20(game, target, source);
}

GT_FUNCTION(0x08A8916Cu, func_08A8916C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A71E10(game, target, source);
}

GT_FUNCTION(0x08A89174u, func_08A89174, Word, (Game &game, u32 target, u32 source)) {
    return func_08A71E10(game, target, source);
}

// open_file_stream_from_path(this, const string *path, flags) -> whether the file opened: virtual +0x11C first; an empty
// path fails; func_08B0C99C(+0x20, path, write, write ? 5 : 0) (write from flags bits 1-2), a failure
// leaving +0x14 = 2; a writer also gets seek_file(+0x20, 2, 0, 0); then +0x18 = flags, +0x14 = 0 and
// the path kept (+0x1C).
GT_FUNCTION(0x08A8917Cu, open_file_stream_from_path, Word, (Game &game, Ptr<Object_08A8917C> self, Ptr<u32> path, u32 flags)) {
    GT_FRAME(0x20u);
    (void)call_slot(game, self, 0x11Cu, {self, path, flags});
    const Ptr<Object_08A8220C> text = *path;
    if (word(game, text - 12u) == 0u) return 0u;
    const bool writing = (flags & 6u) != 0u;
    const u32 create = (flags & 2u) != 0u ? 5u : 0u;
    if (static_cast<s32>(func_08B0C99C(game, self + 32u, text, writing ? 1u : 0u, create)) < 0) {
        self->f14 = 2u;
        return 0u;
    }
    if (writing) (void)seek_file(game, self + 32u, 2u, 0u, 0u);
    self->flags = flags;
    self->f14 = 0u;
    (void)String_assign(game, address_of(self->path), path);
    return 1u;
}

GT_FUNCTION(0x08A894C8u, hFileStream_new_object_for, Void, (Game &game, u32 self, u32 owner)) {
    const u32 x = false ? static_cast<u32>(static_cast<s32>(static_cast<s8>(owner))) : owner;
    GT_FRAME(0x20u);
    const Ptr<Object_08A88C48> object = allocate_memory(game, 328u, 4u);
    (void)hFileStream_construct(game, object, x);
    put(game, frame.at(0u), object);
    func_08A71E10(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A89528u, make_file_stream_object, Word, (Game &game, u32 value)) {
    GT_FRAME(0x20u);
    {
        u32 out = value;
        u32 slot = frame.at(0x0u);
        hFileStream_new_object_for(game, slot, 0u);
        if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
        return gt_core_holder_destroy(game, slot);
    }
}

GT_FUNCTION(0x08A895CCu, hFileStream_construct_2, Word, (Game &game, Ptr<Object_08A88C48> self, Ptr<u8> arg)) {
    GT_FRAME(0x10u);
    hStream_construct(game, pointer_cast<Object_08A719F0>(self));
    self->method_table = pointer_cast<Object_08A88C48_table>(methods_of_hFileStream);
    self->text = &g_empty_string_table;
    Ptr<u8> result = Class_08CD7B80_construct(game, address_of(self->buffer));
    self->buffer.archive_data.file_request.method_table = arg;
    self->buffer.archive_data.file_request.f4 = 0u;
    put(game, self + 0x140u, 0u);
    put8(game, self + 0x144u, 0u);
    if (arg == 0u) {
        const Ptr<u8> answer = static_cast<u32>(operator_new_array(game, 0x1000u)); result = answer;
        put8(game, self + 0x144u, 1u);
        self->buffer.archive_data.file_request.method_table = answer;
    }
    return result;
}

// Mode 2: builds a text from two argument objects; otherwise returns a default text.
GT_FUNCTION(0x08A89750u, adhoc_init_28564C_open, Word, (Game &game, u32 out, u32 source, u32 mode, Ptr<Object_08A89750_3> args)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    if (mode != 2u) {
        adhoc_new_bool_object(game, address_of(local_4), 0u);
        if (out != address_of(local_4)) gt_core_holder_reset(game, out, local_4);
        return gt_core_holder_destroy(game, &local_4);
    }
    hFileStream_holder_from(game, address_of(local_C), source);
    const Ptr<Object_08A8917C> owner = local_C;
    if (owner == 0u) gt_core_null_object_check(game);
    u32 object = args->f0;
    if (object == 0u) gt_core_null_object_check(game);
    call_pointer(game, Ptr<Object_08A89750_object>(object)->f0->fC, {address_of(local_8), object});
    object = args->f4;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, Ptr<Object_08A89750_object_v2>(object)->f0->f3C, {object}).v0;
    const u32 found = open_file_stream_from_path(game, owner, &local_8, value);
    adhoc_new_bool_object(game, address_of(local_10), found);
    if (out != address_of(local_10)) gt_core_holder_reset(game, out, local_10);
    gt_core_holder_destroy(game, &local_10);
    const u32 data = local_8;
    if (data - 0xCu != &g_empty_string_sentinel) {
        if (s32(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, data - 0xCu);
    }
    return gt_core_holder_destroy(game, &local_C);
}

GT_FUNCTION(0x08A898C8u, hException_the_class, Word, (Game &game)) {
    return g_exception_class_handle;
}

GT_FUNCTION(0x08A898D4u, hException_holder_class, Word, (Game &game)) {
    return hException_the_class(game);
}

GT_FUNCTION(0x08A898DCu, hException_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_exception_class_handle = result;
    return result;
}

GT_FUNCTION(0x08A89900u, hException_forget_class, Word, (Game &game)) {
    g_exception_class_handle = 0u;
    return ((data_h_exception_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A8990Cu, hException_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_class_record_exception, text_08CB1AA4, 0x18u, 0x08A898DCu, 0x08A89C90u, 0x08A89900u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A89968u, hException_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08A89968_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = hException_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A899D4u, func_08A899D4, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A899DCu, func_08A899DC, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A899E4u, func_08A899E4, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A899ECu, func_08A899EC, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A899F4u, hException_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_08A899F4_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = hException_holder_class(game);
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

GT_FUNCTION(0x08A89AE0u, hException_holder_from_2, Word, (Game &game, Ptr<u32> self, u32 argument_value)) {
    constexpr u32 kTableArgument = &g_empty_holder;
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, kTableArgument);
    }
    return hException_take_or_empty(game, self, argument_value);
}

GT_FUNCTION(0x08A89B20u, hException_to_string, Word, (Game &game, Ptr<hException> self, Ptr<Object_08A89B20_1> object)) {
    GT_FRAME(0x10u);
    String_copy(game, pointer_cast<Object_08B88F44>(self), address_of(object->string));
    return self;
}

GT_FUNCTION(0x08A89B4Cu, copy_member_string_2, Word, (Game &game, u32 self, Ptr<Object_08A89B4C_1> object)) {
    Ptr<u32> argument1 = address_of(object->string);
    GT_FRAME(0x10u);
    String_copy(game, self, argument1);
    return self;
}

// Assigns to a0 a string built from what the object in *a1 returns (virtual slot 0xC).
GT_FUNCTION(0x08A89C9Cu, hException_message, Void, (Game &game, u32 out, Ptr<Object_08A89C9C_1> holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const Ptr<Object_08A89C9C_object> object = holder->f0;
    if (object == 0) gt_core_null_object_check(game);
    call_pointer(game, object->method_table->fC, {address_of(local_4), object});
    StringObject_make(game, &local_8, &local_4);
    if (out != address_of(local_8)) gt_core_holder_reset(game, out, local_8);
    gt_core_holder_destroy(game, &local_8);
    const u32 text = local_4;
    const u32 representation = text - 0xCu;
    if (representation != &g_empty_string_sentinel) {
        const u32 references = exchange_and_add(game, text - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(references) <= 0) String_free_block(game, representation);
    }
}

GT_FUNCTION(0x08A89D64u, hException_construct, Void, (Game &game, Ptr<hException> self, Ptr<u32> argument_value)) {
    {
        GT_FRAME(0x10u);
        {
            SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
            self->method_table = methods_of_hException;
        }
    }
    String_copy(game, self + 0x14u, argument_value);
}

GT_FUNCTION(0x08A89DA8u, hException_new_object_for, Void, (Game &game, Ptr<u32> self, u32 second)) {
    GT_FRAME(0x20u);
    const Ptr<hException> allocated = allocate_memory(game, 0x18u, 4u);
    hException_construct(game, allocated, second);
    put(game, frame.at(0u), allocated);
    Holder_copy(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A89F54u, func_08A89F54, Void, (Game &game, Ptr<Object_08A89F54> self, Ptr<u32> a1)) {
    String_assign(game, address_of(self->f14), a1);
}

// set_movie_name_from_source with other constants:
GT_FUNCTION(0x08A89F5Cu, set_exception_message, Word, (Game &game, u32, u32 a1, u32, Ptr<Object_08A89F5C_3> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    hException_holder_from(game, &local_8, a1);
    const Ptr<Object_08A89F54> first = local_8;
    if (first == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A89F5C_object> object = source->f0;  // read after the first assert, as the original does
    if (object == 0u) gt_core_null_object_check(game);
    call_pointer(game, object->f0->fC, {address_of(local_4), object});
    func_08A89F54(game, first, &local_4);
    // The release is written out: a1 (-1 set before the branch, sp from the `bgtz` delay slot) is still live at the
    // final destroy on the two paths that skip the free.
    const u32 data = local_4;
    const u32 storage = data - 0xCu;
    if (storage == &g_empty_string_sentinel) {
        return gt_core_holder_destroy(game, &local_8);
    } else if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) > 0) {
        return gt_core_holder_destroy(game, &local_8);
    } else {
        String_free_block(game, storage);
        return gt_core_holder_destroy(game, &local_8);
    }
}

GT_FUNCTION(0x08A8A16Cu, hElementVariable_the_class, Word, (Game &game)) {
    return g_element_variable_class_handle;
}

GT_FUNCTION(0x08A8A178u, hElementVariable_holder_class, Word, (Game &game)) {
    return hElementVariable_the_class(game);
}

GT_FUNCTION(0x08A8A180u, hElementVariable_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_element_variable_class_handle = result;
    return result;
}

GT_FUNCTION(0x08A8A1A4u, hElementVariable_forget_class, Word, (Game &game)) {
    g_element_variable_class_handle = 0u;
    return ((data_h_element_variable_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A8A1B0u, func_08A8A1B0, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08A8A1B8u, hElementVariable_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_class_record_element_variable, text_08CB1B78, 0x20u, 0x08A8A180u, 0x08A8A7E8u, 0x08A8A1A4u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A8A2DCu, make_element_variable, Void, (Game &game, u32 self, u32 x, u32 y)) {
    GT_FRAME(0x30u);
    const Ptr<hElementVariable> object = allocate_memory(game, 32u, 4u);
    (void)hElementVariable_construct(game, object, x, y);
    put(game, frame.at(0u), object);
    func_08A5D190(game, self, frame.at(0u));
}

// hElementVariable_invoke_child_virtual_method(this, x) -> the virtual +0x74 of the object at +0x18 (object, this + 0x1C, x).
GT_FUNCTION(0x08A8A4E0u, hElementVariable_invoke_child_virtual_method, Word, (Game &game, Ptr<hElementVariable> self, u32 x)) {
    const Ptr<Object_08A8A464_child> object = self->f18;
    if (object == 0u) {
        GT_FRAME(0x10u);
        gt_core_null_object_check(game);
    }
    low_word_before(game, object->f0);
    const Ptr<Object_08A8A4E0_answer> answer = object->f0;
    low_word_before(game, answer);
    return call_address(game, answer->function, {object, self + 0x1Cu, x}).v0;
}

GT_FUNCTION(0x08A8A540u, func_08A8A540, Word, (Game &game, u32 target, u32 source)) {
    return func_08A5D190(game, target, source);
}

GT_FUNCTION(0x08A8A548u, func_08A8A548, Word, (Game &game, u32 target, u32 source)) {
    return func_08A5D190(game, target, source);
}

GT_FUNCTION(0x08A8A550u, func_08A8A550, Word, (Game &game, u32 target, u32 source)) {
    return func_08A5D1A0(game, target, source);
}

GT_FUNCTION(0x08A8A558u, func_08A8A558, Word, (Game &game, u32 target, u32 source)) {
    return func_08A5D1A0(game, target, source);
}

GT_FUNCTION(0x08A8A560u, hElementVariable_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_08A5D190(game, out, &g_empty_holder);  // a holder that holds nothing
    hElementVariable_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A8A5A0u, hElementVariable_holder_from_2, Word, (Game &game, u32 self, u32 argument_value)) {
    constexpr u32 kTableArgument = &g_empty_holder;
    {
        GT_FRAME(0x10u);
        func_08A5D190(game, self, kTableArgument);
    }
    return hElementVariable_take_or_empty(game, self, argument_value);
}

// 0x08A8A5E0 (a0 = self, value, a2): allocate 0x20, constructor 0x08A8A278 with value and a2, consumer 0x08A5D190.
GT_FUNCTION(0x08A8A5E0u, make_element_variable_2, Word, (Game &game, u32 self, u32 value, u32 a2)) {
    GT_FRAME(0x30u);
    const u32 sp = frame.at(0u);
    const Ptr<hElementVariable> block = allocate_memory(game, 0x20u, 4u);
    hElementVariable_construct(game, block, value, a2);
    put(game, sp, block);
    return func_08A5D190(game, self, sp);
}

GT_FUNCTION(0x08A8A6D0u, hElementVariable_destroy_and_free, Void, (Game &game, Ptr<hElementVariable> self)) {
    self->method_table = methods_of_hElementVariable;
    {
        GT_FRAME(0x10u);
        (void)gt_core_holder_destroy(game, self + 0x1Cu);
        (void)gt_core_holder_destroy(game, address_of(self->f18));
        hVariable_destroy_2(game, pointer_cast<hVariable>(self));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08A8A7F4u, hDouble_the_class, Word, (Game &game)) {
    return g_double_class_handle;
}

GT_FUNCTION(0x08A8A800u, hDouble_holder_class, Word, (Game &game)) {
    return hDouble_the_class(game);
}

GT_FUNCTION(0x08A8A808u, hDouble_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_double_class_handle = result;
    return result;
}

GT_FUNCTION(0x08A8A82Cu, hDouble_forget_class, Word, (Game &game)) {
    g_double_class_handle = 0u;
    return ((data_h_double_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A8A838u, hDouble_construct_2, Word, (Game &game, Ptr<hDouble> self, u32, Ptr<u32> second, u32 third)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->f18 = second;
    self->f1C = third;
    self->method_table = pointer_cast<Object_08A8A838_0>(methods_of_hDouble);
    return methods_of_hDouble;
}

// Calls 0x08A76ACC with the caller's a0-a3 (the object is a0); then the object gets the vtable 0x08CD3300 and the words a2 (+0x18) and a3 (+0x1C).
GT_FUNCTION(0x08A8A888u, hDouble_construct, Void, (Game &game, Ptr<hDouble> object, u32, Ptr<u32> first, u32 second)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(object));
    object->f18 = first;
    object->f1C = second;
    object->method_table = pointer_cast<Object_08A8A838_0>(methods_of_hDouble);
}

GT_FUNCTION(0x08A8A8D8u, hDouble_construct_3, Word, (Game &game, Ptr<hDouble> self, Ptr<Object_08A5D7F0_1> source)) {
    GT_FRAME(0x10u);
    hObject_construct_2(game, pointer_cast<Object_0881C378>(self), source);
    const Ptr<u32> first = source->f18;
    const u32 second = source->f1C;
    self->f18 = first;
    self->f1C = second;
    self->method_table = pointer_cast<Object_08A8A838_0>(methods_of_hDouble);
    return first;
}

GT_FUNCTION(0x08A8A924u, hDouble_construct_4, Word, (Game &game, Ptr<hDouble> self, Ptr<Object_08A5D7F0_1> source)) {
    GT_FRAME(0x10u);
    hObject_construct_2(game, pointer_cast<Object_0881C378>(self), source);
    const Ptr<u32> first = source->f18;
    const u32 second = source->f1C;
    self->f18 = first;
    self->f1C = second;
    self->method_table = pointer_cast<Object_08A8A838_0>(methods_of_hDouble);
    return first;
}

// 0x08A8A970 (a0 = destination, a1 = source): copies +0x18 and +0x1C of the source to the destination unless they are
// the same record; v0 = the destination.
GT_FUNCTION(0x08A8A970u, copy_record_word_pair, Word, (Game &game, Ptr<Object_08A5B8B0> dst, Ptr<Object_08A5D888_1> src)) {
    GT_FRAME(0x10u);
    if (dst != src) {
        assign_tree(game, dst, src);
        const u32 first = src->string_vector.source_end;
        const u32 second = word(game, src + 0x1Cu);
        dst->string_vector.end = first;
        dst->string_vector.capacity = second;
    }
    return dst;
}

GT_FUNCTION(0x08A8A9BCu, func_08A8A9BC, Void, (Game &game, Ptr<Object_08A8A9BC> self, u32, u32 low, u32 high)) {
    self->low = low;
    self->high = high;
}

GT_FUNCTION(0x08A8A9C8u, hDouble_value, Void, (Game &)) {
}

GT_FUNCTION(0x08A8A9D0u, func_08A8A9D0, DoubleWord, (Game &game, Ptr<Object_08A8A9D0> self)) {
    return pair(self->f18, self->high);
}

GT_FUNCTION(0x08A8AA48u, hDouble_to_int8, Word, (Game &game, Ptr<hDouble> self)) {
    GT_FRAME(0x10u);
    const u32 raw = convert_double_to_int(game, self->f18, self->f1C);
    return static_cast<u32>(static_cast<s32>(static_cast<s8>(raw)));
}

GT_FUNCTION(0x08A8AA6Cu, hDouble_to_int16, Word, (Game &game, Ptr<hDouble> self)) {
    GT_FRAME(0x10u);
    const u32 raw = convert_double_to_int(game, self->f18, self->f1C);
    return static_cast<u32>(static_cast<s32>(static_cast<s16>(raw)));
}

GT_FUNCTION(0x08A8AA90u, hDouble_to_int32, Word, (Game &game, Ptr<hDouble> self)) {
    GT_FRAME(0x10u);
    return convert_double_to_int(game, self->f18, self->f1C);
}

GT_FUNCTION(0x08A8AAB0u, hDouble_to_int64, Word, (Game &game, Ptr<hDouble> self)) {
    GT_FRAME(0x10u);
    return static_cast<u32>(convert_double_to_int64(game, self->f18, self->f1C));
}

GT_FUNCTION(0x08A8AAD0u, hDouble_to_uint8, Word, (Game &game, Ptr<hDouble> self)) {
    GT_FRAME(0x10u);
    const u32 raw = convert_double_to_uint32(game, self->f18, self->f1C);
    return raw & 0xFFu;
}

GT_FUNCTION(0x08A8AAF4u, hDouble_to_uint16, Word, (Game &game, Ptr<hDouble> self)) {
    GT_FRAME(0x10u);
    const u32 raw = convert_double_to_uint32(game, self->f18, self->f1C);
    return raw & 0xFFFFu;
}

GT_FUNCTION(0x08A8AB18u, hDouble_to_uint32, Word, (Game &game, Ptr<hDouble> self)) {
    GT_FRAME(0x10u);
    return convert_double_to_uint32(game, self->f18, self->f1C);
}

GT_FUNCTION(0x08A8AB38u, hDouble_to_uint64, Word, (Game &game, Ptr<hDouble> self)) {
    GT_FRAME(0x10u);
    return static_cast<u32>(convert_double_to_uint64(game, self->f18, self->f1C));
}

GT_FUNCTION(0x08A8AB78u, hDouble_to_double, DoubleWord, (Game &game, Ptr<hDouble> self)) {
    return pair(self->f18, self->f1C);
}

GT_FUNCTION(0x08A8AB84u, hDouble_byte_address, Word, (Game &game, Ptr<hDouble> self, u32 index)) {
    u32 count;
    {
        GT_FRAME(0x10u);
        count = call_pointer(game, self->method_table->fD8, {self, index}).v0;
    }
    const u32 value = index < count ? self + 24u + index : 0u;
    return value;
}

GT_FUNCTION(0x08A8AC90u, hDouble_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_class_record_double, text_08CB1BF0, 0x20u, 0x08A8A808u, 0x08A8BEF4u, 0x08A8A82Cu);
    }
    return 0xFFFFu;
}

// Formats the two words at a1+0x18 and builds the string a0 from the text.
GT_FUNCTION(0x08A8ACECu, hDouble_to_string, Word, (Game &game, Ptr<hDouble> out, Ptr<Object_08A8ACEC_1> source, u32, u32 extra, u32, u32, u32, u32)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u8, text, 1u);
    const u32 first = source->f18;
    const u32 second = source->high;
    gt_libc_snprintf(game, address_of(text), 0x40u, text_08CB1C48, extra, first, second);
    String_from_text(game, pointer_cast<Object_08B85EB8>(out), &text, frame.at(0u));
    return out;
}

GT_FUNCTION(0x08A8AD48u, func_08A8AD48, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A8AD50u, func_08A8AD50, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A8AD58u, func_08A8AD58, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A8AD60u, func_08A8AD60, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A8ADC0u, assign_as_double, Word, (Game &game, Ptr<u32> out, Ptr<Object_08A8ADC0_1> source)) {
    const Ptr<Object_08A8ADC0_object> object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = hDouble_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    convert_to_double_value(game, address_of(made), source);
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

// 0x08A8B028 (a0 = self, a2, a3): as 0x08A830F0 with constructor 0x08A8A888.
GT_FUNCTION(0x08A8B028u, construct_double_holder_returning_copy, Word, (Game &game, Ptr<u32> self, u32, u32 a2, u32 a3)) {
    GT_FRAME(0x30u);
    const u32 sp = frame.at(0u);
    const Ptr<hDouble> block = allocate_memory(game, 0x20u, 4u);
    hDouble_construct(game, block, 4u, a2, a3);
    put(game, sp, block);
    return Holder_copy(game, self, sp);
}

// 0x08A8B098(slot, a1, word(a1 + 0x18), word(a1 + 0x1C)) fills the frame slot, 0x08A76ABC(self, slot) builds self from
// it, the slot is released and self is returned.
GT_FUNCTION(0x08A8B180u, hDouble_copy_of_value, Word, (Game &game, Ptr<hDouble> self, Ptr<Object_08A8B180_1> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    construct_double_holder_in_place(game, &slot, source, source->low, source->high);
    Holder_copy_3(game, self, &slot);
    gt_core_holder_destroy(game, &slot);
    return self;
}

GT_FUNCTION(0x08A8B1C8u, func_08A8B1C8, Word, (Game &game, Ptr<hDouble> self)) {
    self->method_table = pointer_cast<Object_08A8A838_0>(methods_of_hDouble);
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A8B1D8u, hDouble_destroy, Word, (Game &game, Ptr<hDouble> self)) {
    self->method_table = pointer_cast<Object_08A8A838_0>(methods_of_hDouble);
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A8B1E8u, hDouble_destroy_and_free, Void, (Game &game, Ptr<hDouble> self)) {
    self->method_table = pointer_cast<Object_08A8A838_0>(methods_of_hDouble);
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    free_memory(game, self);
}

// 0x08A8B858: the same up to the compare, but its answer is a signed status: slti (answer < 0) then xori 1 -> answer >= 0,
// and that byte goes to 0x08A97A6C instead of the 0x08A8B098 predicate.
GT_FUNCTION(0x08A8B858u, evaluate_greater_or_equal, Word, (Game &game, Ptr<Object_08A8B858> self, u32 destination, u32, Ptr<Object_08A8B858_3> object)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 first = self->low;
    const u32 second = self->high;
    const Ptr<Object_08A8B858_callable> callable = object->callable;
    if (callable == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A8B858_vtable> vtable = callable->f0;
    const u32 slot = vtable->method;
    low_word_before(game, vtable);
    const GuestResult both = call_address(game, slot, {callable, slot});
    const u32 answer = both.v0;
    const u32 left_v1 = both.v1;
    const u32 compared = compare_doubles_2(game, first, second, answer, left_v1);
    adhoc_new_bool_object(game, address_of(local_0), static_cast<u32>(static_cast<s32>(compared) >= 0));
    if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A8BA3Cu, make_logical_not_2, Word, (Game &game, Ptr<Object_08A8BA3C> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 value = call_pointer(game, self->method_table->f30, {self}).v0;
    adhoc_new_bool_object(game, address_of(slot), (value ^ 1u) & 0xFFu);
    {
        if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
        return gt_core_holder_destroy(game, &slot);
    }
}

GT_FUNCTION(0x08A8BA90u, make_negated_value, Word, (Game &game, Ptr<Object_08A8BA90> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    construct_double_holder_in_place(game, &slot, out, self->low, self->high ^ 0x80000000u);
    {
        if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
        return gt_core_holder_destroy(game, &slot);
    }
}

// 0x08A8B098(slot, a1, word(self + 0x18), word(self + 0x1C)) fills the frame slot; then out is rebuilt from the slot
// (unless it is the slot) and the slot released.
GT_FUNCTION(0x08A8BAE4u, make_stored_double_value, Word, (Game &game, Ptr<Object_08A8BAE4> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    construct_double_holder_in_place(game, &slot, out, self->f18, self->high);
    if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
    return gt_core_holder_destroy(game, &slot);
}

// 0x08A8B098(slot, a1, 0, 0) fills the frame slot; then out is rebuilt from the slot (unless it is the slot) and the
// slot released.
GT_FUNCTION(0x08A8BD1Cu, make_zero_double_value, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    construct_double_holder_in_place(game, &slot, 0u, 0u, 0u);
    if (self != address_of(slot)) gt_core_holder_reset(game, self, slot);
    return gt_core_holder_destroy(game, &slot);
}

GT_FUNCTION(0x08A8BF84u, hCompiler_the_class, Word, (Game &game)) {
    return g_compiler_class_handle;
}

GT_FUNCTION(0x08A8BF90u, hCompiler_holder_class, Word, (Game &game)) {
    return hCompiler_the_class(game);
}

GT_FUNCTION(0x08A8BF98u, hCompiler_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_compiler_class_handle = result;
    return result;
}

GT_FUNCTION(0x08A8BFBCu, hCompiler_forget_class, Word, (Game &game)) {
    g_compiler_class_handle = 0u;
    return ((data_h_compiler_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A8BFC8u, func_08A8BFC8, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy_2(game, target, source);
}

GT_FUNCTION(0x08A8BFD0u, func_08A8BFD0, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy_2(game, target, source);
}

GT_FUNCTION(0x08A8BFD8u, func_08A8BFD8, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy(game, target, source);
}

GT_FUNCTION(0x08A8BFE0u, func_08A8BFE0, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy(game, target, source);
}

GT_FUNCTION(0x08A8BFE8u, func_08A8BFE8, Word, (Game &game, Ptr<Object_08A8BFE8> self)) {
    const Ptr<Object_08A8BFE8_kept_v1> inner = self->kept_item;
    return word(game, inner + 28u);
}

GT_FUNCTION(0x08A8BFF4u, func_08A8BFF4, Void, (Game &)) {
}

GT_FUNCTION(0x08A8BFFCu, func_08A8BFFC, Void, (Game &)) {
}

} // namespace gt::game
