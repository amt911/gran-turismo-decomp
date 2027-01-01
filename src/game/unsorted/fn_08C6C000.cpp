// Functions from 08C6C000 on, in address order.
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/shared.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/08C6.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/stream_failure.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08C6C51Cu, NumGet_do_get_unsigned_int, Word, (Game &game, Ptr<Object_08C59B3C> self, Ptr<Object_08C6C51C_1> first, Ptr<Object_08C6C51C_2> second, Ptr<Object_08C6B8FC_3> io, u32 error, u32 value)) {
    GT_FRAME(0x40u);
    const u32 sp = frame.at(0u);
    put(game, sp + 0x10u, first->f0);
    put(game, sp + 0x14u, first->f4);
    put(game, sp + 8u, second->f0);
    put(game, sp + 0xCu, second->f4);
    return static_cast<u32>(parse_unsigned_number(game, self, sp + 0x10u, sp + 8u, io, error, value));
}

GT_FUNCTION(0x08C6D258u, NumGet_do_get_unsigned_long, Word, (Game &game, Ptr<Object_08C59B3C> self, Ptr<Object_08C6D258_1> first, Ptr<Object_08C6D258_2> second, Ptr<Object_08C6B8FC_3> io, u32 error, u32 value)) {
    GT_FRAME(0x40u);
    const u32 sp = frame.at(0u);
    put(game, sp + 0x10u, first->f0);
    put(game, sp + 0x14u, first->f4);
    put(game, sp + 8u, second->f0);
    put(game, sp + 0xCu, second->f4);
    return static_cast<u32>(parse_unsigned_number_2(game, self, sp + 0x10u, sp + 8u, io, error, value));
}

GT_FUNCTION(0x08C6E03Cu, NumGet_do_get_long_long, Word, (Game &game, Ptr<Object_08C59B3C> self, Ptr<Object_08C6E03C_1> first, Ptr<Object_08C6E03C_2> second, Ptr<Object_08C6D2A8_3> third, u32 fourth, Ptr<Object_08C6D2A8_5> fifth)) {
    GT_FRAME(0x40u);
    const u32 sp = frame.at(0u);
    put(game, sp + 0x10u, first->f0);
    put(game, sp + 0x14u, first->f4);
    put(game, sp + 8u, second->f0);
    put(game, sp + 0xCu, second->f4);
    return static_cast<u32>(extract_long_long(game, self, sp + 0x10u, sp + 8u, third, fourth, fifth));
}

// Builds in the string at `output` the result of formatting each NUL-separated piece of a pattern (made from [begin, end)) with `source`,
// keeping the NULs between the pieces. The text buffers are taken from the stack. Returns `output`.
GT_FUNCTION(0x08C6F004u, Collate_do_transform, Word, (Game &game, Ptr<Object_08C6F004> output, u32 source, Ptr<u8> begin, u32 end)) {
    constexpr u32 kEmptyRep = &g_empty_string_rep;
    GT_FRAME(0x50u);
    const u32 base = frame.at(0u);
    const SavedAndReloaded saved(game, frame, {{30u, 0x40u}, {20u, 0x30u}, {19u, 0x2Cu}, {18u, 0x28u}, {16u, 0x20u},
                                               {31u, 0x44u}, {23u, 0x3Cu}, {22u, 0x38u}, {21u, 0x34u}, {17u, 0x24u}});
    VariableFrame stack(game, 0u);  // the text buffers below the frame
    construct_string_for_collation(game, base + 4u, begin, end, base + 2u);
    Ptr<u8> pattern = word(game, base + 4u);
    const u32 pattern_length = word(game, pattern - 0xCu);
    const u32 fill = g_text_terminator;
    output->empty_rep = kEmptyRep + 0xCu;
    const u32 pattern_end = pattern + pattern_length;
    u32 span = (end - begin) << 1;
    for (;;) {
        Ptr<u8> buffer = stack.alloca_bytes(span, 0x1Eu, 4u);
        u32 written = func_08B60890(game, source, buffer, pattern, span);
        if (!(written < span)) {
            span = written + 1u;
            buffer = stack.alloca_bytes(written, 0x1Fu, 4u);
            written = func_08B60890(game, source, buffer, pattern, span);
        }
        func_08C75AF8(game, output, buffer, written);
        const Ptr<Object_08C6F004_piece_end> piece_end = pattern + gt_libc_strlen(game, pattern);
        if (pattern_end == piece_end) break;
        Ptr<u8> data = output->empty_rep;
        const u32 length = word(game, data - 0xCu);
        const u32 capacity = word(game, data - 8u);
        const u32 grown = length + 1u;
        pattern = address_of(piece_end->f1);
        if (capacity < grown || s32_at(game, data - 4u) > 0) {
            reserve_string_capacity_2(game, pointer_cast<Object_08C75840>(output), grown);
            data = output->empty_rep;
        }
        const u32 current = word(game, data - 0xCu);
        put8(game, data + current, 0u);
        const Ptr<u8> text = output->empty_rep;
        put(game, text - 4u, 0u);
        put(game, text - 0xCu, grown);
        text[grown] = fill;
    }
    const u32 pieces = word(game, base + 4u);
    const u32 rep = pieces - 0xCu;
    if (rep != kEmptyRep && static_cast<s32>(exchange_and_add(game, pieces - 4u, 0xFFFFFFFFu)) <= 0) {
        func_08C74884(game, rep);
    }
    return output;
}

// 0x08C6F4DC (a0 = object, a1 = an argument): 0x08C5477C(a0 + word(*a0 - 0xC), 0xA) then the tail call
// 0x08B5F7EC(a0, a1, that result).
GT_FUNCTION(0x08C6F4DCu, read_line_to_newline, Word, (Game &game, Ptr<u32> self, Ptr<Object_08B5F7EC_1> argument_value)) {
    GT_FRAME(0x10u);
    const u32 adjust = word(game, *self - 0xCu);
    const u32 answer = func_08C5477C(game, self + adjust, 0xAu);
    frame.close();
    return read_line_until_delimiter(game, self, argument_value, answer);
}

GT_FUNCTION(0x08C6F528u, func_08C6F528, Word, (Game &game, Ptr<Object_08C6F528> self)) {
    return self->f20;
}

GT_FUNCTION(0x08C6F55Cu, StdioSyncFilebuf_sync, Word, (Game &game, Ptr<Object_08C6F458> self)) {
    return flush_stream_2(game, self->stream);
}

GT_FUNCTION(0x08C6F628u, StdioSyncFilebuf_destroy_and_free, Void, (Game &game, Ptr<Object_08C6F458> self)) {
    self->method_table[0u] = methods_08CDBDF0;
    {
        GT_FRAME(0x10u);
        release_reference_3(game, address_of(self->reference));
    }
    operator_delete(game, self);
}

// 0x08C6F78C: a1 is the index to use, or -1 to take the one at a0+0x24 (and if that is -1 too the call is skipped and v0 = v1 = -1).
// Otherwise 0x08B7EF8C(index, a0+0x20) runs and its v0 comes back in v0 and in v1; a0+0x24 is then set to -1.
GT_FUNCTION(0x08C6F78Cu, StdioSyncFilebuf_pbackfail, Word, (Game &game, Ptr<Object_08C6F458> object, u32 index)) {
    GT_FRAME(0x10u);
    if (index == 0xFFFFFFFFu) {
        index = object->current_char;
        if (index == 0xFFFFFFFFu) {
            object->current_char = 0xFFFFFFFFu;
            return 0xFFFFFFFFu;
        }
    }
    const u32 result = push_back_character_3(game, index, object->stream);
    object->current_char = 0xFFFFFFFFu;
    return result;
}

// Stream output of the string `text` to the stream `self`, padded to the field width when that is larger than the string.
// A short write sets the stream's bad bit; the flush-each-output flag (0x2000) is honoured at the end. Returns self.
GT_FUNCTION(0x08C6F818u, write_string_to_stream, Word, (Game &game, Ptr<u32> self, Ptr<Object_08C6F818_1> text)) {
    GT_FRAME(0x40u);
    const Saved saved(game, frame, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {20u, 0x30u}, {21u, 0x34u}, {30u, 0x38u}, {31u, 0x3Cu}});
    VariableFrame padding(game, 0u);  // the padded copy of the string is allocated below the frame
    construct_stream_sentry(game, frame.at(0u), self);  // the sentry: {ok byte, stream}
    if (u8_at(game, frame.at(0u)) != 0u) {
        Ptr<u8> source = text->source;
        u32 length = word(game, source - 0xCu);
        const Ptr<Object_08B659B4> record = self + word(game, *self - 0xCu);
        const u32 width = record->width;
        if (signed_of(length) < signed_of(width)) {
            const u32 has_fill = record->has_fill;
            const Ptr<u8> buffer = padding.alloca_bytes(width, 0x1Eu, 4u);
            if (has_fill == 0u) {
                record->fill_char = func_08C5477C(game, record, 0x20u);
                record->has_fill = 1u;
            }
            const u32 fill = static_cast<u32>(record->fill_char);
            write_padded_number(game, record, fill, buffer, source, width, length, 0u);
            source = buffer;
            length = width;
        }
        const Ptr<Object_08C6F818_info> info = self + word(game, *self - 0xCu);
        const u32 sink = info->f78;
        if (call_virtual(game, sink, 0x30u, {sink, source, length}).v0 != length) {
            const Ptr<Object_08C6F818_bad> bad = self + word(game, *self - 0xCu);
            Ios_clear(game, pointer_cast<Object_08C54CFC>(bad), bad->f14 | 1u);
        }
        put(game, self + word(game, *self - 0xCu) + 8u, 0u);
    }
    const Ptr<u32> stream = word(game, frame.at(4u));
    const Ptr<Object_08C6F818_state> state = stream + word(game, *stream - 0xCu);
    if ((state->flags & 0x2000u) != 0u && has_uncaught_exception(game) == 0u) {
        const Ptr<u32> holder = word(game, frame.at(4u));
        const Ptr<Object_08C6F818_info_v2> info = holder + word(game, *holder - 0xCu);
        const u32 sink = info->f78;
        if (sink != 0u && call_virtual(game, sink, 0x18u, {sink}).v0 == 0xFFFFFFFFu) {
            const Ptr<u32> again = word(game, frame.at(4u));
            const Ptr<Object_08C6F818_bad_v2> bad = again + word(game, *again - 0xCu);
            Ios_clear(game, pointer_cast<Object_08C54CFC>(bad), bad->f14 | 1u);
        }
    }
    return self;
}

// ---------------------------------------------------------------------------------------------------
// 0x08C6FA80 (a0 = string object, a1 = sink): decode the object's stream into the sink in 0x80-byte writes.
// 0x08C55FDC(frame) probes the object; a zero byte returns early with the +0x14 flag or-ed with 4. Otherwise
// 0x08C74B68(sink, 0, object's most-derived offset, 0) resets the sink and the object's header (self + the offset
// word at -0xC of its first word) gives the byte limit at +8 (below one becomes 0x3FFFFFFC) and the conversion
// table through 0x08B5C450 / 0x08B64C80 / 0x08B5D34C. Codes come from the stream at word(header+0x78): its buffer
// [word(+8), word(+0xC)) answers `lbu`, a run-out asks its virtual 0x24 (and 0x28 when the read byte's cursor runs
// out). A code the table marks with bit 3 stops the run; codes are collected in the 0x80-byte buffer and written
// with 0x08C75AF8 when full or at the end. The last code read (0xFFFFFFFF at the end) then picks the tail flag
// (2 when the stream ended, 0 otherwise) that 0x08C54CFC sets on +0x14 — with 4 as well when nothing was consumed.
// v0 = the object.
GT_FUNCTION(0x08C6FA80u, read_word_into_string, Word, (Game &game, Ptr<u32> self, Ptr<u32> sink)) {
    GT_FRAME(0xC0u);
    GT_LOCAL(u8, local_0, 0u);
    GT_LOCAL(Object_08B5C450, local_4, 4u);
    const u32 buffer = frame.at(8u);
    forward_locale_digit_step(game, &local_0, pointer_cast<Object_08C55FDC_1>(self), 0u);
    if (local_0 == 0u) {
        const Ptr<Object_08C6FA80_early> early = self + word(game, *self - 0xCu);
        Ios_clear(game, pointer_cast<Object_08C54CFC>(early), early->flags | 4u);
        return self;
    }
    u32 consumed = 0u;
    return catching(game, [&]() -> Ptr<u32> {
        replace_with_gap(game, pointer_cast<Object_08C74B68>(sink), 0u, word(game, *sink - 0xCu), 0u);
        const Ptr<Object_08C6FA80_header> header = self + word(game, *self - 0xCu);
        const s32 declared = signed_of(header->f8);
        const u32 limit = declared < 1 ? 0x3FFFFFFCu : static_cast<u32>(declared);
        copy_shared_reference(game, &local_4, address_of(header->shared_reference));
        const Ptr<Object_08C6FA80_table> table = [&] {
            const OnException leave([&] { release_reference_3(game, &local_4); });
            return Ptr<Object_08C6FA80_table>(get_entry_for_locale_id(game, pointer_cast<Object_08B64C80>(&local_4)));
        }();
        release_reference_3(game, &local_4);
        const Ptr<Object_08C6FA80_stream> stream = word(game, self + word(game, *self - 0xCu) + 0x78u);
        const auto marked = [&](u32 code) { return (u8_at(game, table->table_base + (code & 0xFFu)) & 8u) != 0u; };
        const auto next_code = [&](u32 slot) {
            const Ptr<Object_08C6FA80_cursor> cursor = stream->cursor;
            return cursor < stream->end ? u32(cursor->character) : call_virtual(game, stream, slot, {stream}).v0;
        };
        u32 code = next_code(0x24u);
        u32 stored = 0u;
        if (limit != 0u && code != 0xFFFFFFFFu && !marked(code)) {
            put8(game, buffer, code);
            stored = 1u;
            for (;;) {
                // One code: the cursor advances (the byte just read decides which path answered) and the next code is
                // peeked; a run-out asks the stream's virtual 0x28 first.
                const Ptr<Object_08C6FA80_cursor> cursor = stream->cursor;
                if (cursor < stream->end) {
                    ++consumed;
                    const u32 byte = cursor->character;
                    stream->cursor = cursor + 1u;
                    code = byte + 1u != 0u ? next_code(0x24u) : 0xFFFFFFFFu;
                } else {
                    code = call_virtual(game, stream, 0x28u, {stream}).v0 + 1u != 0u
                               ? next_code(0x24u)
                               : 0xFFFFFFFFu;
                }
                if (consumed >= limit) break;
                if (code == 0xFFFFFFFFu) break;
                if (marked(code)) break;
                if (stored == 0x80u) {
                    func_08C75AF8(game, sink, buffer, 0x80u);
                    stored = 0u;
                }
                put8(game, buffer + stored, code);
                ++stored;
            }
        }
        func_08C75AF8(game, sink, buffer, stored);
        const u32 flag = ~code != 0u ? 0u : 2u;
        const Ptr<Object_08C6FA80_tail> tail = self + word(game, *self - 0xCu);
        tail->f8 = 0u;
        if (consumed == 0u) (void)Ios_clear(game, pointer_cast<Object_08C54CFC>(tail), tail->flags | (flag | 4u));
        else if (flag != 0u) (void)Ios_clear(game, pointer_cast<Object_08C54CFC>(tail), tail->flags | flag);
        return self;
    }, [&](u32 exception) -> Ptr<u32> {
        mark_stream(game, self, exception);
        if (consumed == 0u) {
            const Ptr<Object_08C6FA80_early> early = self + word(game, *self - 0xCu);
            Ios_clear(game, pointer_cast<Object_08C54CFC>(early), early->flags | 4u);
        }
        return self;
    });
}

// Constructor: stores vtable 0x08CDBDF0, zeroes +4..+0x18, calls 0x08B5E0EC on a0 + 0x1C, then sets vtable 0x08CDBD28,
// the word at +0x24 to -1 and the word at +0x20 to a1.
GT_FUNCTION(0x08C6FD74u, func_08C6FD74, Void, (Game &game, Ptr<Object_08C6F458> self, Ptr<Object_08B6197C_1> arg)) {
    GT_FRAME(0x10u);
    self->method_table[0u] = methods_08CDBDF0;
    self->method_table[1u] = 0u;
    self->method_table[2u] = 0u;
    self->method_table[3u] = 0u;
    self->method_table[4u] = 0u;
    self->method_table[5u] = 0u;
    self->method_table[6u] = 0u;
    retain_global_object_reference(game, address_of(self->reference));
    self->current_char = 0xFFFFFFFFu;
    self->method_table[0u] = methods_08CDBD28;
    self->stream = arg;
}

// func_08C6FDE4: the record at a0 is set up (vtable, zeroed words), a base call on a0+0x1C, then its vtable and fields.
GT_FUNCTION(0x08C6FDE4u, func_08C6FDE4, Word, (Game &game, Ptr<Object_08C6F458> self, Ptr<Object_08B6197C_1> value)) {
    GT_FRAME(0x10u);
    self->method_table[0u] = methods_08CDBDF0;
    self->method_table[1u] = 0u;
    self->method_table[2u] = 0u;
    self->method_table[3u] = 0u;
    self->method_table[4u] = 0u;
    self->method_table[5u] = 0u;
    self->method_table[6u] = 0u;
    retain_global_object_reference(game, address_of(self->reference));
    self->current_char = 0xFFFFFFFFu;
    self->method_table[0u] = methods_08CDBD28;
    self->stream = value;
    return methods_08CDBD28;
}

GT_FUNCTION(0x08C6FE54u, StdioSyncFilebuf_destroy, Void, (Game &game, Ptr<Object_08C6F458> self)) {
    self->method_table[0u] = methods_08CDBDF0;
    release_reference_3(game, address_of(self->reference));
}

GT_FUNCTION(0x08C6FE74u, apply_manipulator_2, Word, (Game &game, Ptr<Object_08C6FE74> self, u32 function)) {
    {
        GT_FRAME(0x10u);
        const u32 table = self->table;
        low_word_before(game, table); call_address(game, function, {self + word(game, table - 0xCu)});
    }
    return self;
}

GT_FUNCTION(0x08C6FEDCu, func_08C6FEDC, Word, (Game &game, Ptr<u8> self)) {
    return *self;
}

// Stores value at +4 of the base at a0 plus the vtable offset -0xC; returns a0.
GT_FUNCTION(0x08C6FF50u, func_08C6FF50, Word, (Game &game, Ptr<Object_08C6FF50> self, u32 value)) {
    const u32 table = self->method_table;
    const Ptr<Object_08C6FF50_base> base = self + word(game, table + 0xFFFFFFF4u);
    base->f4 = value;
    return self;
}

// Stores value at +8 of the base at a0 plus the vtable offset -0xC; returns a0.
GT_FUNCTION(0x08C6FF68u, func_08C6FF68, Word, (Game &game, Ptr<Object_08C6FF68> self, u32 value)) {
    const u32 table = self->method_table;
    const Ptr<Object_08C6FF68_base> base = self + word(game, table + 0xFFFFFFF4u);
    base->f8 = value;
    return self;
}

// set_numeric_base with other constants:
GT_FUNCTION(0x08C6FFE8u, set_numeric_base_2, Word, (Game &game, Ptr<u32> stream, u32 base)) {
    const Ptr<Object_08C6FFE8_ios> ios = stream + word(game, *stream - 0xCu);
    u32 bits = 0x40u;
    if (base != 8u) {
        if (base == 0xAu) bits = 2u;
        else bits = base == 0x10u ? 8u : 0u;
    }
    ios->flags = (ios->flags & 0xFFFFFFB5u) | bits;
    return stream;
}

} // namespace gt::game
