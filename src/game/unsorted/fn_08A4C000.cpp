// Functions from 08A4C000 on, in address order.
#include "gt/globals/08C8E.hpp"
#include "gt/globals/08CAF.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/fonts.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A4C2ACu, pdistd_EncodeBase64, Void, (Game &game, u32 destination, s32 count, Ptr<Object_08A4C2AC_2> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    if (count <= 0) return;  // v0 stays as the caller left it
    Ptr<Object_08A4C2AC_object> object = source->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08C1C8F0_2> text = call_pointer(game, object->f0->fDC, {object, 0u}).v0;
    object = source->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 length = call_pointer(game, object->f0->fD8, {object}).v0;
    // one and a half times the length, never below 0x80
    const u32 scaled = ((length << 1) + length) >> 1;
    const Ptr<u8> buffer = allocate_with_retry(game, scaled < 0x80u ? 0x80u : scaled);
    const u32 written = encode_base64(game, frame.at(0x2u), buffer, text, length);
    if (static_cast<s32>(written) >= 0) {
        buffer[written] = 0u;
        String_from_text(game, pointer_cast<Object_08B85EB8>(&local_4), buffer, frame.at(0x1u));
        StringObject_make(game, &local_8, &local_4);
        if (destination != address_of(local_8)) gt_core_holder_reset(game, destination, local_8);
        gt_core_holder_destroy(game, &local_8);
        const u32 data = local_4;
        if (data - 0xCu != &g_empty_string_sentinel) {  // not the shared empty header
            if (static_cast<s32>(exchange_and_add(game, data - 0x4u, 0xFFFFFFFFu)) <= 0)
                String_free_block(game, data - 0xCu);
        }
        *buffer = 0x21u;
        buffer[1u] = 0u;
    }
    gt_libc_free(game, buffer);
}

GT_FUNCTION(0x08A4C538u, pdistd_CheckRights, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temporary, 0u);
    const u32 value = are_all_objects_passing(game);
    adhoc_new_integer_object(game, address_of(temporary), value);
    if (self != address_of(temporary)) gt_core_holder_reset(game, self, temporary);
    return gt_core_holder_destroy(game, &temporary);
}

// pdistd_GetSystemTimeMicroSecond(target): the 64-bit result of func_08B2E05C() goes to new_long_holder_from_words(temp, a1, low, high); the value object
// goes to target.
GT_FUNCTION(0x08A4C76Cu, pdistd_GetSystemTimeMicroSecond, Word, (Game &game, u32 target)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temporary, 0u);
    const u64 both = func_08B2E05C(game);
    new_long_holder_from_words(game, &temporary, 0u, static_cast<u32>(both), static_cast<u32>(both >> 32));
    {
        if (target != address_of(temporary)) gt_core_holder_reset(game, target, temporary);
        return gt_core_holder_destroy(game, &temporary);
    }
}

GT_FUNCTION(0x08A4C7B8u, pdistd_GetHeapFreeSize, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 value = func_08B35444(game);
    hUInt_new_object_for_2(game, &local_0, value);
    if (self != address_of(local_0)) gt_core_holder_reset(game, self, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A4C800u, pdistd_GetHeapAllocateMax, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temporary, 0u);
    const u32 value = get_available_memory_size(game);
    hUInt_new_object_for_2(game, &temporary, value);
    if (self != address_of(temporary)) gt_core_holder_reset(game, self, temporary);
    return gt_core_holder_destroy(game, &temporary);
}

// get_table_entry_or_default(-, i) -> table[i] for i 0..8, table[4] otherwise.
GT_FUNCTION(0x08A4CCE8u, get_table_entry_or_default, Word, (Game &game, u32, u32 index)) {
    constexpr u32 kSmallTable = table_small_table;
    const u32 i = index < 9u ? index : 4u;
    return word(game, kSmallTable + (i << 2));
}

GT_FUNCTION(0x08A4CD0Cu, func_08A4CD0C, Void, (Game &)) {
}

GT_FUNCTION(0x08A4CD14u, func_08A4CD14, Void, (Game &)) {
}

GT_FUNCTION(0x08A4CDD8u, select_entry_by_name_2, Void, (Game &game, Ptr<Object_08A4CDD8> destination, Ptr<u8> key)) {
    const Ptr<Object_08A50288> object = destination->font_table;
    GT_FRAME(0x10u);
    select_entry_by_name(game, object, key);
}

GT_FUNCTION(0x08A4CE38u, set_first_colour, Void, (Game &game, Ptr<Object_08A4CE38> object, float red, float green, float blue, float alpha)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08A4CE38> self = object;
        self->first_colour = pack_float_colour(game, red, green, blue, alpha);
    }
}

GT_FUNCTION(0x08A4CE60u, set_second_colour, Void, (Game &game, Ptr<Object_08A4CE60> object, float red, float green, float blue, float alpha)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08A4CE60> self = object;
        self->second_colour = pack_float_colour(game, red, green, blue, alpha);
    }
}

GT_FUNCTION(0x08A4CEB4u, set_third_colour, Void, (Game &game, Ptr<Object_08A4CEB4> object, float red, float green, float blue, float alpha)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08A4CEB4> self = object;
        self->third_colour = pack_float_colour(game, red, green, blue, alpha);
    }
}

GT_FUNCTION(0x08A4CF24u, advance_y_position, Void, (Game &game, Ptr<Object_08A4CDD8> self, float advance)) {
    float new_y = self->y_position;
    const float subtrahend = self->view_top;
    float difference = self->f54;
    new_y = new_y + advance;
    difference = difference - subtrahend;
    bits(self->y_position) = bits_of(new_y);
}

GT_FUNCTION(0x08A4CF58u, func_08A4CF58, Void, (Game &game, Ptr<Object_08A4CDD8> self, u32 flag)) {
    const u32 bit = flag & 1u;
    const u32 value = (self->flags & ~(1u << 8)) | (bit << 8);
    self->flags = value;
}

GT_FUNCTION(0x08A4CF6Cu, func_08A4CF6C, Void, (Game &game, Ptr<Object_08A4CDD8> object)) {
    const u32 answer = object->draw_level + 1u;
    object->draw_level = answer;
    begin_drawing(game, object);
}

GT_FUNCTION(0x08A4CF7Cu, end_drawing_level, Void, (Game &game, Ptr<Object_08A4CDD8> self)) {
    GT_FRAME(0x10u);
    end_drawing(game);
    const u32 answer = self->draw_level - 1u;
    self->draw_level = answer;
}

// Updates the flag word (bits 9 and 11 off, 10 on) and clears two counters.
GT_FUNCTION(0x08A4CFACu, reset_flags_and_counters, Word, (Game &game, Ptr<Object_08A4CFAC> self)) {
    u32 flags = self->flags;
    self->f64 = 0u;
    flags &= ~0x200u;
    flags |= 0x400u;
    flags &= ~0x800u;
    self->flags = flags;
    self->f68 = 0u;
    return flags;
}

// Lays out `lines` lines of `text` with `printer`: each line is copied to the stack, measured, aligned by the low bits
// of +0x58 and, unless `measure_only`, drawn at `scale`; `color` and `style` go to the drawing calls.
GT_FUNCTION(0x08A4D0E8u, print_text_lines, Void, (Game &game, Ptr<Object_08A4CDD8> printer, Ptr<u8> text, u32 color, u32 lines, u32 style, u32 measure_only, float scale)) {
    const s32 line_count = signed_of(lines);
    const u32 style_bits = style & 0xFFu;
    const u32 measure_flag = measure_only & 0xFFu;
    GT_FRAME(0x60u);
    VariableFrame buffers(game, 0u);  // the line buffers, one below the other
    const SavedAndReloaded callers(game, frame, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {20u, 0x30u},
                         {21u, 0x34u}, {22u, 0x38u}, {23u, 0x3Cu}, {30u, 0x40u}, {31u, 0x44u}});
    VisibleRegisters registers(game);
    save_floats(game, frame, 0x50u, 1u);  // the caller's f20
    const Ptr<Object_08A4D0E8_locals> locals = buffers.base();
    auto &context = (&game)->ctx;
    context.fpr[20] = scale;
    // Both stay in memory: the line buffers lie right below, and the original reloads them after each line.
    locals->line_count = static_cast<u32>(line_count);
    locals->measure_flag = measure_flag;
    if (line_count <= 0) {
        context.fpr[20] = locals->f50;
        return;
    }
    // The callees see the caller's s-registers.
    registers.set(0, printer);
    registers.set(4, text);
    registers.set(6, style_bits);
    registers.set(7, color);
    registers.set(8, locals);
    u32 line = 0u;
    do {
        registers.set(5, line);
        u32 length = 0u;
        if (text != 0u) {
            const s32 first = s8(*text);
            if (first != 0 && first != '\n') {
                u32 cursor = text + 1u;
                s32 character;
                do {
                    character = *Ptr<s8>{cursor};
                    ++cursor;
                    ++length;
                } while (character != 0 && character != '\n');
            }
        }
        registers.set(1, length);
        registers.set(3, length);
        const Ptr<u8> buffer = buffers.alloca_bytes(length + 1u, 0x1Eu, 4);
        libc_strncpy(game, buffer, text, length + 1u);
        printer->f28 = 0.0f;
        buffer[length] = 0u;
        text += length + 1u;
        registers.set(4, text);
        print_text_with_optional_value(game, printer, buffer, color, style_bits, 1u);
        registers.set(2, buffer);
        const float width = printer->f28;
        if (printer->max_width < width) printer->max_width = width;
        const u32 alignment = u8_at(game, printer + 0x58u) & 3u;
        const float room = printer->high_y - printer->base_y;
        if (alignment == 1u) {
            printer->f28 = (room - width) * 0.5f;
        } else if (alignment == 2u) {
            printer->f28 = room - width;
        }
        if (locals->measure_flag == 0u) print_text_with_optional_value(game, printer, buffer, color, style_bits, 0u);
        ++line;
        registers.set(5, line);
        advance_y_position(game, printer, scale);
    } while (locals->line_count != line);
    context.fpr[20] = locals->f50;
}

// 0x08A4D2D4: 0x08A50758(word(a0 + 0x78)).
GT_FUNCTION(0x08A4D2D4u, replace_own_font_entry, Word, (Game &game, Ptr<Object_08A4D2D4> self, u32 key, u32 context)) {
    GT_FRAME(0x10u);
    return replace_font_entry(game, self->font_list, key, context);
}

GT_FUNCTION(0x08A4D2F0u, func_08A4D2F0, Void, (Game &game, Ptr<Object_08A4D2F0> self, Ptr<u8> name)) {
    erase_by_name(game, self->font_list, name);
}

GT_FUNCTION(0x08A4D2F8u, func_08A4D2F8, Word, (Game &game, Ptr<Object_08A4D2F8> self)) {
    return flush_fonts(game, self->font_list);
}

GT_FUNCTION(0x08A4D300u, func_08A4D300, Word, (Game &game, Ptr<Object_08A4D300> self)) {
    return signal_member_waiter_if_pending(game, self->member);
}

// Static init/fini entry: registers only for (1, 0xFFFF).
GT_FUNCTION(0x08A4D3E0u, initialize_static_module, Word, (Game &game, u32 initialize, u32 priority)) {
    if (initialize != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    return init_module_from_path(game, &g_font_module, text_08CAF140);
}

// 0x08A4D420 (a0 = the object): resets its default fields: ints -1 at +0x3C and 0xFF000000 at +0x40 and +0x44; floats 1.0 at +0x20, +0x24, +0x7C and
// +0x80; 640.0 at +0x8, +0x18, +0x50; 480.0 at +0xC, +0x1C, +0x54; zero at the other float and word slots listed in the asm; and the flag word at
// +0x58 (its byte 0 cleared, bits 8-9 and 13 and 15 cleared, 0x1C00 set), which it answers.
GT_FUNCTION(0x08A4D420u, reset_font_singleton_defaults, Void, (Game &game, Ptr<Object_08A4CD1C> object)) {
    const float zero = 0.0f;
    const float one = 1.0f;
    const float width = 640.0f;
    const float height = 480.0f;
    object->f3C = 0xFFFFFFFFu;
    object->f44 = 0xFF000000u;
    object->f80 = one;
    object->f0 = zero;
    object->f4 = zero;
    object->f8 = width;
    object->fC = height;
    object->f10 = zero;
    object->f14 = zero;
    object->f18 = width;
    object->f1C = height;
    object->f20 = one;
    object->f24 = one;
    for (u32 off = 0x28u; off <= 0x38u; off += 4u) put_float(game, object + off, zero);
    object->f40 = 0xFF000000u;
    for (u32 off = 0x5Cu; off <= 0x68u; off += 4u) put_float(game, object + off, zero);
    for (u32 off = 0x6Cu; off <= 0x78u; off += 4u) put(game, object + off, 0u);
    object->f7C = one;
    for (u32 off = 0x84u; off <= 0x90u; off += 4u) put(game, object + off, 0u);
    object->f94 = 0u;
    object->buffer = 0u;
    put8(game, object + 0x58u, 0u);
    u32 flags = object->flags;
    flags &= ~(0x3u << 8u);
    flags |= 0x1C00u;
    flags &= ~(1u << 13u);
    flags &= ~(1u << 15u);
    object->flags = flags;
    object->f50 = width;
    object->f4C = zero;
    object->f54 = height;
    object->f9C = 0u;
    object->fA0 = zero;
    object->record_table = 0u;
    object->f48 = zero;
}

// select_entry_with_scale(dest = a0, text = a1): scans a zero-terminated string for '*' items. dest[0x20] / dest[0x24] start as 1.0f; each '*' is followed by a number (parse_decimal_number(p, &n, p, 100) parses it into a stack word, default 100) and optionally ',' and a second number
// (default: the first); the two numbers times 0.01f (cvt.s.w then mul.s) become dest[0x20] and dest[0x24]; the scan goes on after the last number. Afterwards the text up to the first '*' (copied by gt_libc_memcpy into the stack buffer sp+8 and terminated there) goes to
// select_entry_by_name_2(dest, buffer); text with no '*' goes to it whole; a prefix of 0x3F or more bytes is dropped and v0 = 0. a1 == 0 returns at once with v0 untouched.
// Branches the routes do not take (from `tools.decomp_gate coverage`, checked against the asm by hand): a1 == 0; EVERY '*' path (the loop only ever saw text without '*': `c != '*'` was never false, so the number parsing, the ',' pair, the 0.01f scale stores, the prefix copy through gt_libc_memcpy and the 0x3F-byte limit never ran) -
// weakest proof of the batch. The only compared path is: dest[0x20] = dest[0x24] = 1.0f, scan to the terminator, select_entry_by_name_2(dest, text).
GT_FUNCTION(0x08A4D57Cu, select_entry_with_scale, Void, (Game &game, Ptr<Object_08A4CDD8> dest, Ptr<Object_08A4D57C_1> text)) {
    if (text == 0u) return;
    GT_FRAME(0x80u);
    GT_LOCAL(Object_08A4CD7C_1, local_0, 0u);
    GT_LOCAL(Object_08A4CD7C_1, local_4, 4u);
    const float scale = std::bit_cast<float>(0x3C23D70Au);
    dest->x_scale = 1.0f;
    dest->y_scale = 1.0f;
    Ptr<Object_08A4D57C_1> first_star = 0u;  // s0
    Ptr<Object_08A4D57C_1> p = text;         // v1
    for (;;) {
        const u32 c = static_cast<u32>(static_cast<s32>(static_cast<s8>(p->f0)));
        const Ptr<Object_08A4D57C_1> next = p + 1u;  // a2
        if (c == 0u) break;
        if (c != 0x2Au) {
            p = next;
            continue;
        }
        local_0.f0 = 100u;
        if (first_star == 0u) first_star = p;  // movz in the jal's delay slot
        Ptr<Object_08A4D57C_1> position = parse_decimal_number(game, next, &local_0);
        u32 parsed_x = local_0.f0;
        local_4.f0 = parsed_x;
        if (static_cast<u32>(static_cast<s32>(static_cast<s8>(position->f0))) == 0x2Cu) {
            position = parse_decimal_number(game, position + 1u, &local_4);
            parsed_x = local_0.f0;
        }
        const float x = hot::psp_mul(static_cast<float>(signed_of(parsed_x)), scale);
        const float y = hot::psp_mul(static_cast<float>(signed_of(local_4.f0)), scale);
        dest->x_scale = x;
        dest->y_scale = y;
        p = position;
    }
    if (first_star == 0u) {
        select_entry_by_name_2(game, dest, address_of(text->f0));
        return;
    }
    const u32 length = first_star - text;
    if (!(signed_of(length) < 0x3F)) {
        return;
    }
    const u32 buffer = frame.at(8u);
    gt_libc_memcpy(game, buffer, address_of(text->f0), length);
    put8(game, buffer + length, 0u);  // the delay slot of the jal below
    select_entry_by_name_2(game, dest, buffer);
}

// Sets two floats and clears flag bit 8.
GT_FUNCTION(0x08A4D720u, func_08A4D720, Void, (Game &game, Ptr<Object_08A4D720> self, float value, float position_y)) {
    const u32 flags = self->flags & ~0x100u;
    self->f28 = value;
    self->flags = flags;
    self->position_y = position_y;
}

// set_position_2(this, a, b): +0x28 = a, +0x2C = the float at +0x24 × 11.5 + b, clearing bit 8 of +0x58.
GT_FUNCTION(0x08A4D738u, set_position_2, Void, (Game &game, Ptr<Object_08A4CDD8> self, float value, float position_y)) {
    const float scaled = hot::psp_mul(self->y_scale, 11.5f) + position_y;
    const u32 flags = self->flags & ~0x100u;
    self->f28 = value;
    self->flags = flags;
    self->y_position = scaled;
}

// measure_text_height(this, a) -> the height lay_out_text(this, a, 0, 0, 1) measures into +0x28 (this's +0x3C kept),
// 0 for hidden items (+0x58 bit 9).
GT_FUNCTION(0x08A4DA48u, measure_text_height, Float, (Game &game, Ptr<Object_08A4CDD8> self, u32 text)) {
    if ((self->flags & 512u) != 0u) {
        return 0.0f;
    }
    const u32 kept = self->colour;
    self->f28 = 0.0f;
    {
        GT_FRAME(0x10u);
        (void)lay_out_text(game, self, text, 0u, 0u, 1u);
    }
    const float result = self->f28;
    self->colour = kept;
    return result;
}

// lay_out_text_with_value(renderer, a, extra): lay_out_text(renderer, a, 0, 0, 0) with `extra` in +0x6C
// for the duration of the call.
GT_FUNCTION(0x08A4DB18u, lay_out_text_with_value, Void, (Game &game, Ptr<Object_08A4CDD8> renderer, Ptr<Object_0880D054_2> held, u32 value)) {
    renderer->f6C = value;
    {
        GT_FRAME(0x10u);
        (void)lay_out_text(game, renderer, address_of(held->buffer[0u]), 0u, 0u, 0u);
    }
    renderer->f6C = 0u;
}

// reset_font_singleton_defaults with other constants:
GT_FUNCTION(0x08A4DBA4u, reset_default_fields_returning_flags, Word, (Game &game, Ptr<Object_08A4DBA4> object)) {
    const float zero = 0.0f;
    const float one = 1.0f;
    const float width = 640.0f;
    const float height = 480.0f;
    object->first_colour = 0xFFFFFFFFu;
    object->third_colour = 0xFF000000u;
    object->f80 = one;
    object->f0 = zero;
    object->f4 = zero;
    object->f8 = width;
    object->fC = height;
    object->f10 = zero;
    object->f14 = zero;
    object->f18 = width;
    object->f1C = height;
    object->f20 = one;
    object->f24 = one;
    for (u32 off = 0x28u; off <= 0x38u; off += 4u) put_float(game, object + off, zero);
    object->second_colour = 0xFF000000u;
    for (u32 off = 0x5Cu; off <= 0x68u; off += 4u) put_float(game, object + off, zero);
    for (u32 off = 0x6Cu; off <= 0x78u; off += 4u) put(game, object + off, 0u);
    object->f7C = one;
    for (u32 off = 0x84u; off <= 0x90u; off += 4u) put(game, object + off, 0u);
    object->f94 = 0u;
    object->f98 = 0u;
    put8(game, object + 0x58u, 0u);
    u32 flags = object->flags;
    flags &= ~(0x3u << 8u);
    flags |= 0x1C00u;
    flags &= ~(1u << 13u);
    flags &= ~(1u << 15u);
    object->flags = flags;
    object->f50 = width;
    object->f4C = zero;
    object->f54 = height;
    object->f9C = 0u;
    object->fA0 = zero;
    object->fA4 = 0u;
    object->f48 = zero;
    return flags;
}

GT_FUNCTION(0x08A4DD0Cu, func_08A4DD0C, Float, (Game &game, Ptr<Object_08A4DC8C> self)) {
    const Ptr<Object_08A4DD0C_answer> answer = self->answer;
    u32 value = answer->f1C;
    value = u16_at(game, value + 0xCu);
    return static_cast<float>(static_cast<s32>(value));
}

GT_FUNCTION(0x08A4DD24u, func_08A4DD24, Float, (Game &game, Ptr<Object_08A4DC8C> self)) {
    const Ptr<Object_08A4DD0C_answer> answer = self->answer;
    u32 value = answer->f1C;
    value = u16_at(game, value + 0xEu);
    return static_cast<float>(static_cast<s32>(value));
}

GT_FUNCTION(0x08A4DF18u, func_08A4DF18, Word, (Game &game, Ptr<Object_08A4DE78> self)) {
    self->method_table = methods_08CD1EF8;
    return gt_libc_sink_destroy(game, address_of(self->method_table));
}

GT_FUNCTION(0x08A4DF28u, Class_08CD1EF8_destroy, Word, (Game &game, Ptr<Object_08A4DE78> self)) {
    self->method_table = methods_08CD1EF8;
    return gt_libc_sink_destroy(game, address_of(self->method_table));
}

GT_FUNCTION(0x08A4DF38u, Class_08CD1EF8_destroy_and_free, Void, (Game &game, Ptr<Object_08A4DE78> self)) {
    self->method_table = methods_08CD1EF8;
    {
        GT_FRAME(0x10u);
        gt_libc_sink_destroy(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

// word(self) read before 0x08B1AC1C and again after it; the difference goes to *out (v1), v0 the callee's.
GT_FUNCTION(0x08A4DF6Cu, read_code_point_with_length, Word, (Game &game, Ptr<Object_08A4DF6C> self, Ptr<Object_08A4DF6C_1> out)) {
    GT_FRAME(0x10u);
    const Ptr<u8> before = self->cursor;
    const u32 result = read_utf8_code_point(game, self);
    const u32 difference = self->cursor - before;
    out->position = difference;
    return result;
}

// Orders two halfword ranges: -1 before, 1 after, 0 overlapping.
GT_FUNCTION(0x08A4F4A8u, compare_halfword_ranges, Word, (Game &game, Ptr<Object_08A4F4A8> left, Ptr<Object_08A4F4A8_1> right)) {
    const s32 left_end = static_cast<s32>(left->end) - 1;
    const s32 right_start = static_cast<s32>(right->f0);
    s32 order = -1;
    if (!(left_end < right_start)) {
        const s32 right_end = static_cast<s32>(right->end) - 1;
        const s32 left_start = static_cast<s32>(left->start);
        order = right_end < left_start ? 1 : 0;
    }
    return static_cast<u32>(order);
}

// 0x08A4F51C (a0 = a small id): a 6-byte record is built on the stack: half at +0 = a0, half at +2 = a0 + 1, half at +4 =
// the half at 0x08CDF640 (the word at 0x08CDF63C is stored over the first four bytes before the halves), and it goes to
// 0x08B77C14(sp, 0x08CDF570, word(0x08CDF56C), 6, 0x08A4F4A8). v0 = 1 when that answered non-zero, else 0.
GT_FUNCTION(0x08A4F51Cu, is_in_range_table, Word, (Game &game, u32 id)) {
    GT_FRAME(0x20u);
    const u32 table = g_range_table;
    const u32 extra = g_range_table_extra;
    const u32 other = g_character_range_count;
    put(game, frame.at(0u), table);
    put16(game, frame.at(4u), extra);
    put16(game, frame.at(2u), id + 1u);
    put16(game, frame.at(0u), id);
    const u32 result = gt_libc_bsearch(game, frame.at(0u), &g_character_range_table, other, 6u, 0x08A4F4A8u);
    return result != 0u ? 1u : 0u;
}

// Sums, over the entries of the table at 0x08CDF572 (six bytes each, count word at 0x08CDF56C), the difference between each halfword and the one before it.
GT_FUNCTION(0x08A4F580u, sum_range_lengths, Word, (Game &game)) {
    const s32 count = static_cast<s32>(g_character_range_count);
    u32 sum = 0u;
    for (s32 i = 0; i < count; ++i) {
        const Ptr<u16> entry = data_range_length_table + static_cast<u32>(i) * 6u;
        const u32 current = *entry;
        const u32 previous = u16_at(game, entry - 2u);
        sum += current - previous;
    }
    return sum;
}

GT_FUNCTION(0x08A4F6ECu, free_owned_arrays, Void, (Game &game, Ptr<Object_08A4F6EC> self)) {
    u32 next;
    {
        GT_FRAME(0x10u);
        const u32 first = self->first_array;
        if (first != 0u) operator_delete_array(game, first);
        next = self->next;
    }
    if (next != 0u) gt_libc_free(game, next);
}

GT_FUNCTION(0x08A4F73Cu, func_08A4F73C, Word, (Game &game, Ptr<Object_08A4F73C> self, Ptr<Object_08A4EE1C_1> object)) {
    const u32 answer = object->f2;
    const u32 value = self->fC;
    return value + (answer << 3);
}

// 0x08A4F784 (a0 = descriptor, a1 = command block, a2 = 16-bit selector): 0x08A4F5C0 answers a 48-bit key (v0 and v1), the
// import platform::font_get_char_info fills the record at frame+0x20, the descriptor's table of `count`-byte entries gets entry `key high` cleared,
// platform::font_get_char_glyph_image_clip is issued, and the record's bytes are stored in the 8-byte slot `key high` of the descriptor's second table.
// v0 = the record's word at +0x30 (frame+0x50), v1 = the slot.
GT_FUNCTION(0x08A4F784u, cache_glyph_image, Void, (Game &game, Ptr<Object_08A4F76C> descriptor, u32 block, u32 selector)) {
    GT_FRAME(0x90u);
    GT_LOCAL(u16, local_4, 4u);
    const u32 masked = selector & 0xFFFFu;
    const u64 key = convert_character_code(game, selector);
    put16(game, frame.at(0x64u), static_cast<u32>(key >> 32));
    const u32 key_tail = u16_at(game, frame.at(0x64u));
    put(game, frame.at(0u), static_cast<u32>(key));
    put(game, frame.at(0x60u), static_cast<u32>(key));
    local_4 = key_tail;
    platform::font_get_char_info(game, block, masked, frame.at(0x20u));

    const u32 entries = descriptor->entries;
    const u32 entry_size = descriptor->entry_size;
    const u32 index = u16_at(game, frame.at(2u));
    const u32 flags = descriptor->flags;
    const u32 kind = descriptor->kind;
    put16(game, frame.at(0x16u), kind);
    const Ptr<u8> entry = entries + index * entry_size;
    put(game, frame.at(0x1Cu), entry);
    put16(game, frame.at(0x18u), flags >> 1);  // ext 1..7 of a byte
    put16(game, frame.at(0x14u), flags);
    put(game, frame.at(8u), 0u);
    put16(game, frame.at(0x1Au), 0u);
    put(game, frame.at(0xCu), 0u);
    put(game, frame.at(0x10u), 0u);
    gt_libc_memset(game, entry, 0u, entry_size);
    const u32 flags_after = descriptor->flags;
    const u32 kind_after = descriptor->kind;
    platform::font_get_char_glyph_image_clip(game, block, masked, frame.at(8u), 0, 0, flags_after, kind_after);

    const Ptr<Object_08A4F784_slot> slot = descriptor->slots + (index << 3);
    slot->f0 = word(game, frame.at(0x28u));
    slot->f1 = word(game, frame.at(0x2Cu));
    slot->f2 = word(game, frame.at(0x20u));
    slot->f3 = word(game, frame.at(0x24u));
    const u32 answer = word(game, frame.at(0x50u));
    slot->f6 = masked;
    slot->f4 = answer;
    high_word_before(game, slot);
}

// 0x08A4FB80 (a0 = object): looks up a record, fills the four bytes at +4..+7 and the half at +0x12; v0 = 1 on
// success, 0 when either lookup fails.
GT_FUNCTION(0x08A4FB80u, load_font_metrics, Word, (Game &game, Ptr<Object_08A4F76C> self, u32 handle, u32 option)) {
    GT_FRAME(0x120u);
    const u32 sp = frame.at(0u);
    const u32 found = open_font_2(game, self, handle, option);
    if (found == 0u) {
        return 0u;
    }
    const u32 rejected = platform::font_get_font_info(game, found, sp);
    if (rejected != 0u) {
        return 0u;
    }
    func_08A4F76C(game, self, found);
    const u32 trunc0 = truncated_word(float_at(game, sp + 0x30u));
    const float negated = -float_at(game, sp + 0x34u);
    const u32 half50 = u16_at(game, sp + 0x50u);
    const u32 trunc1 = truncated_word(negated);
    const u32 byte52 = u16_at(game, sp + 0x52u);
    u32 aligned = half50 & 0xFFu;
    const u32 misaligned = aligned & 3u;
    self->f6 = static_cast<u8>(trunc0 + 1u);
    self->kind = static_cast<u8>(byte52);
    self->flags = static_cast<u8>(half50);
    self->f7 = static_cast<u8>(trunc1 + 1u);
    if (misaligned != 0u) {
        do {
            aligned = (aligned + 1u) & 0xFFu;
        } while ((aligned & 3u) != 0u);
        self->flags = static_cast<u8>(aligned);
    }
    const u32 width = self->kind;
    const u32 packed = (((aligned >> 1) * width) + 0xFu) & ~0xFu;
    self->entry_size = static_cast<u16>(packed);
    return 1u;
}

// func_08A4FCBC (a0 = object, a1 read by String_construct_characters): String_construct_characters(object, a1, &frame[0]) fills object+0 and the
// bytes / words at +4..+0xC are cleared; then sum_range_lengths() takes no argument and returns a total that becomes the
// half at +0x10 (the half at +0x12 is zeroed) and stays in v0.
GT_FUNCTION(0x08A4FCBCu, func_08A4FCBC, Word, (Game &game, Ptr<Object_08A4FCBC> self, u32 inherited)) {
    GT_FRAME(0x20u);
    String_construct_characters(game, pointer_cast<Object_08B93CD8>(self), inherited, frame.at(0u));
    self->f4 = 0u;
    self->f5 = 0u;
    self->f6 = 0u;
    self->f7 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    const u32 total = sum_range_lengths(game);
    self->total = total;
    self->f12 = 0u;
    return total;
}

// The name string of an error or status code.
GT_FUNCTION(0x08A4FDB0u, get_status_name, Word, (Game &, u32 status_code)) {
    u32 name;
    switch (status_code) {
    case 0x00000000u: name = text_08CAF21C; break;
    case 0x80460001u: name = text_08CAF230; break;
    case 0x80460002u: name = text_08CAF248; break;
    case 0x80460003u: name = text_08CAF25C; break;
    case 0x80460004u: name = text_08CAF270; break;
    case 0x80460005u: name = text_08CAF284; break;
    case 0x80460006u: name = text_08CAF29C; break;
    case 0x80460007u: name = text_08CAF2B4; break;
    case 0x80460008u: name = text_08CAF2CC; break;
    case 0x80460009u: name = text_08CAF2E4; break;
    case 0x8046000Au: name = text_08CAF300; break;
    case 0x8046000Bu: name = text_08CAF31C; break;
    case 0x8046000Cu: name = text_08CAF33C; break;
    case 0x8046000Du: name = text_08CAF354; break;
    case 0x8046000Eu: name = text_08CAF36C; break;
    case 0x8046FFFFu: name = text_08CAF1FC; break;
    default: name = text_08CAF214; break;
    }
    return name;
}

// func_08837498 with other constants:
GT_FUNCTION(0x08A4FF18u, func_08A4FF18, Word, (Game &game, u32, u32 size)) {
    return static_cast<u32>(gt_libc_malloc(game, size));
}

GT_FUNCTION(0x08A4FF20u, func_08A4FF20, Void, (Game &game, u32, u32 ptr)) {
    gt_libc_free(game, ptr);
}

// Runs the lookup into a result record and returns a new three-word node from it, or an error code.
GT_FUNCTION(0x08A4FF28u, create_node_from_file, Word, (Game &game, u32, u32 query, Ptr<u32> status)) {
    GT_FRAME(0x90u);
    request_file_with_zero_pair_2(game, frame.at(0x40u), query, 1u);
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) put(game, frame.at(offset), word(game, frame.at(0x40u + offset)));
    if (word(game, frame.at(0x0u)) != 0u) {
        *status = 0x80460005u;
        return 0u;
    }
    const Ptr<Object_08A4FF28_result> node = static_cast<u32>(operator_new(game, 0xCu));
    node->f0 = 0u;
    node->f8 = 0u;
    node->f4 = 0u;
    node->f0 = word(game, frame.at(0x20u));
    node->f8 = word(game, frame.at(0x10u));
    *status = 0u;
    return node;
}

} // namespace gt::game
