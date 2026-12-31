// Structured rewrites of functions from 08874338 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C89.hpp"
#include "gt/globals/08C9F.hpp"
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08874338 {

using namespace gt::game::structured;

namespace {

// Drops a counted string by its data pointer: unless its header (data - 0xC) is the shared empty one, the count at data - 4 is
// decremented and, with none left, the header is freed.
static void release_string_311(Runtime &rt, AllegrexContext &ctx, u32 data, u32 empty_header, u32 spare) {
    const u32 header = data - 0xCu;
    if (header == empty_header) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B93554u, {header, spare});
}

// Fills a new record: first vtable, two empty strings, four zero words and flag bytes, then the final vtable with bit 16 of
// the flags cleared.
static void init_record_311(Runtime &rt, u32 record, u32 base_vtable, u32 final_vtable) {
    const u32 empty_text = table_shared_text;
    put(rt, record, base_vtable);
    put(rt, record + 4u, 0u);
    put(rt, record + 8u, 0u);
    for (u32 i = 0u; i < 2u; ++i) put(rt, record + 0xCu + i * 4u, empty_text);
    for (u32 i = 0u; i < 4u; ++i) put(rt, record + 0x14u + i * 4u, 0u);
    put8(rt, record + 0x24u, 0u);
    put8(rt, record + 0x25u, 0u);
    const u32 flags = word(rt, record + 0x24u);
    put(rt, record, final_vtable);
    put(rt, record + 0x24u, with_bit_field(flags, 0u, 16u, 1u));
}

} // namespace

} // namespace st_08874338
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08874338;

// Constructor of the object (a0): two shared pointers, at +0xC and +0x14, to new records of 0x28 and 0x68 bytes; 0x08B8E380
// is told about each one.
GT_FUNCTION(0x08874338u, func_08874338, Void, (Game &game, Ptr<Object_08874338> self)) {
    Ptr<Object_08874338_second_slot> second_slot = 0u;
    Ptr<Object_08B973D0> second = 0u;
    {
        GT_FRAME(0x20u);
        self->f0 = 0u;
        self->f4 = 0u;
        self->f8 = 0u;

        const Ptr<Object_08B97374> first = static_cast<u32>(operator_new(game, 0x28u));
        init_record_311(game, first, methods_08CBFC50, methods_08CBFC10);
        self->fC = first;
        const Ptr<Object_08B977B8> first_block = static_cast<u32>(operator_new(game, 0x10u));
        first_block->method_table = methods_08CBFC90;
        first_block->f4 = 1u;
        first_block->child = first;
        first_block->f8 = 1u;
        self->first_block = first_block;
        ignore_variadic_arguments(game, self + 0x10u, first, first, 1u);

        second = static_cast<u32>(operator_new(game, 0x68u));
        init_record_311(game, second, methods_08CBFB30, methods_08CBFAF0);
        second_slot = address_of(self->second_slot);
        second_slot->f0 = second;
        const Ptr<Object_08B977DC> second_block = static_cast<u32>(operator_new(game, 0x10u));
        second_block->f4 = 1u;
        second_block->method_table = methods_08CBFBB0;
        second_block->f8 = 1u;
        second_block->child = second;
        second_slot->second_block = second_block;
    }
    ignore_variadic_arguments(game, second_slot + 4u, second, second, 1u);
}

// Destroys the object *self points to: releases its five shared pointers at +0x830 from the last to the first, then its
// members and the object itself.
GT_FUNCTION(0x08875138u, destroy_owner_subobject, Void, (Game &game, Ptr<Object_08875138> self)) {
    const Ptr<Object_08875138_object> object = self->subobject;
    const u32 first_pair = object + 0x830u;
    if (object == 0u) return;
    {
        GT_FRAME(0x20u);
        if (first_pair != 0u) {
            for (u32 pair = object + 0x858u; pair != first_pair;) {
                pair -= 8u;
                release_block(game, Ptr<Object_08875138_pair>(pair)->f4);
            }
        }
        func_0887BEB0(game, address_of(object->f814));
        func_08AD0574(game);
        destroy_object_and_release_holder(game, address_of(object->f10));
    }
    operator_delete(game, object);
}

// Destroys the object *self points to: releases its five shared pointers at +0x830 from the last to the first, then its
// members and the object itself.
GT_FUNCTION(0x08875234u, func_08875234, Void, (Game &game, Ptr<Object_08875234> self)) {
    const Ptr<Object_08875234_object> object = self->f0;
    const u32 first_pair = object + 0x830u;
    if (object == 0u) return;
    {
        GT_FRAME(0x20u);
        if (first_pair != 0u) {
            for (u32 pair = object + 0x858u; pair != first_pair;) {
                pair -= 8u;
                release_block(game, Ptr<Object_08875234_pair>(pair)->f4);
            }
        }
        func_0887BEB0(game, address_of(object->f814));
        func_08AD0574(game);
        destroy_object_and_release_holder(game, address_of(object->f10));
    }
    operator_delete(game, object);
}

// Makes an object with 0x0886A9A0(a1, 3) and sets its option bits (+0x10) and flag word (+0xC) from the bytes mode_option and extra_option and
// three comparisons of the string t0. Returns the object.
GT_FUNCTION(0x08875418u, configure_child_from_options, Void, (Game &game, Ptr<Object_08875418>, Ptr<Object_08875418_1> source, u32 mode_option, u32 extra_option, Ptr<u8> text)) {
    const u32 first_option = mode_option & 0xFFu;
    const u32 second_option = extra_option & 0xFFu;
    GT_FRAME(0x20u);
    const Ptr<Object_08875418_object> object = get_child(game, pointer_cast<Object_0886A9A0>(source), 3u);
    if (object != 0u) {
        const bool first_match = static_cast<u32>(libc_strcasecmp(game, text, text_08C9FF70)) == 0u;
        u32 options = object->options;
        options = with_bit_field(options, first_option, 0u, 1u);
        options = with_bit_field(options, second_option, 1u, 1u);
        options = with_bit_field(options, first_match ? 1u : 0u, 2u, 1u);
        object->options = options;
        const u32 second_result = static_cast<u32>(libc_strcasecmp(game, text, text_08C9FF78));
        const u32 third_result = static_cast<u32>(libc_strcasecmp(game, text, text_08C9FF80));
        u32 flags = 0x80u;
        if (first_option != 0u) {
            if (second_result == 0u) flags = 0x92u;
            else if (third_result == 0u) flags = 0x10080u;
            else flags = 0x89u;
        }
        if (second_option != 0u) flags |= 9u;
        if (first_match) flags |= 8u;
        object->flags = flags;
    }
}

// Fills the a3 words at a1: each one is 0x08B77BFC of the next item 0x08AB856C reads from a2.
GT_FUNCTION(0x08875658u, read_values_from_tokens, Void, (Game &game, u32, Ptr<u32> slot, Ptr<Object_088755E4_2> reader, s32 count)) {
    GT_FRAME(0x20u);
    if (count <= 0) return;
    for (s32 index = 0; index != count; ++index) {
        const Ptr<s8> item = Tokenizer_next_word(game, reader);
        *slot = func_08B77BFC(game, item);
        ++slot;
    }
}

// Reads ';'-ended lines and runs on the object (a0) the member function each one names. Returns 1 at an empty or comment
// line and 0 at a name 0x08875330 does not know.
GT_FUNCTION(0x08875AD8u, run_script_commands, Word, (Game &game, u32 object, u32 stream)) {
    GT_FRAME(0x860u);
    const u32 reader = frame.at(0x4u);
    GT_LOCAL(Object_08AB85F0, text, 0x14u);
    const u32 line = frame.at(0x24u);
    enum class Outcome { stop, unknown, handled };
    Tokenizer_start(game, reader, stream);
    put8(game, line, 0u);
    u32 empty_header;
    u32 result;
    for (;;) {
        for (;;) {
            const u32 piece = get_next_token(game, reader, 1u);
            if (piece == 0u) break;
            append_c_string_at_end(game, line, piece);
            append_c_string_at_end(game, line, data_script_command_suffix);
            if (s8_at(game, reader + 0xCu) == ';') break;
        }
        if (s8_at(game, line) == 0) {
            empty_header = data_shared_empty_cell;
            result = 1u;
            break;
        }
        Tokenizer_start(game, &text, line);
        const Ptr<u8> name = Tokenizer_next_word(game, pointer_cast<Object_088755E4_2>(&text));
        const s32 lead = s8(*name);
        Outcome outcome = Outcome::stop;
        if (lead != 0 && lead != '\n' && lead != '#') {
            const Ptr<Object_08875330_result> member = find_member_function_by_name(game, object, name);
            outcome = Outcome::unknown;
            if (member != 0u) {
                const u32 value = func_08AB8594(game, pointer_cast<Object_08AB8594>(&text));
                const u32 encoded = member->encoded;
                const Ptr<Object_08875AD8_adjusted> adjusted = object + static_cast<u32>(signed_of(encoded) >> 1);
                u32 target;
                if ((encoded & 1u) != 0u) {
                    const u32 table = adjusted->table;
                    target = word(game, table + member->target);
                } else {
                    target = member->target;
                }
                call_pointer(game, target, {adjusted, value != 0u ? value : data_08C891EC.address, encoded});
                outcome = Outcome::handled;
            }
        }
        empty_header = g_empty_script_header;
        release_string_311(game.rt, game.ctx, text.f0, empty_header, frame.at(1u));
        if (outcome != Outcome::handled) {
            result = outcome == Outcome::stop ? 1u : 0u;
            break;
        }
        put8(game, line, 0u);
    }
    release_string_311(game.rt, game.ctx, word(game, reader), empty_header, frame.at(0u));
    return result;
}

// Passes each non-empty item of a reader, with the byte byte_word, to 0x0890B0F4 on what 0x08875878(a0, 0) returns.
GT_FUNCTION(0x088762F8u, set_named_bits_from_list, Void, (Game &game, Ptr<Object_08875878> object, u32 text, u32 byte_word)) {
    const u32 byte = byte_word & 0xFFu;
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08AB85F0, reader, 4u);
    Tokenizer_start(game, &reader, text);
    Ptr<s8> item = Tokenizer_next_word(game, pointer_cast<Object_088755E4_2>(&reader));
    const Ptr<Object_0890B0F4> target = resolve_target_from_bound_object(game, object);
    if (target != 0u) {
        while (item != 0u && *item != 0) {
            set_named_bit(game, target, item, byte);
            item = Tokenizer_next_word(game, pointer_cast<Object_088755E4_2>(&reader));
        }
    }
    const u32 data = reader.f0;
    release_string_311(game.rt, game.ctx, data, data_shared_empty_cell, frame.at(0u));
}

// Reads one number and two optional strings (an empty one becomes null) and passes them to 0x0886B1AC with the first word of
// the object (a0).
GT_FUNCTION(0x08876BACu, parse_and_invoke_callback, Void, (Game &game, Ptr<Object_08876BAC> self, u32 text)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08AB85F0, reader, 4u);
    Tokenizer_start(game, &reader, text);
    const Ptr<s8> number_text = Tokenizer_next_word(game, pointer_cast<Object_088755E4_2>(&reader));
    const u32 number = func_08B77BFC(game, number_text);
    Ptr<s8> first_text = Tokenizer_next_word(game, pointer_cast<Object_088755E4_2>(&reader));
    Ptr<s8> second_text = Tokenizer_next_word(game, pointer_cast<Object_088755E4_2>(&reader));
    if (first_text != 0u && *first_text == 0) first_text = 0u;
    if (second_text != 0u && *second_text == 0) second_text = 0u;
    invoke_callback_with_bound_argument(game, self->bound_argument, number, first_text, second_text);
    const u32 data = reader.f0;
    release_string_311(game.rt, game.ctx, data, data_shared_empty_cell, frame.at(0u));
}

// If the reader holds text and 0x088756F0 / 0x088757B0 find the entry on the object (a0), calls 0x088723DC on it with 0 or 4
// depending on a string comparison.
GT_FUNCTION(0x08876EC0u, set_named_child_mode, Void, (Game &game, Ptr<Object_088756F0> self, u32 source_text)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08AB85F0, reader, 4u);
    Tokenizer_start(game, &reader, source_text);
    const Ptr<u8> text = Tokenizer_next_word(game, pointer_cast<Object_088755E4_2>(&reader));
    if (s32_at(game, address_of(reader.count)) > 0 && find_by_name_and_qualifier(game, self, text_08CA0070, text_08CA0074) != 0u) {
        const Ptr<Object_088723DC> entry = find_named_child_two(game, self, text_08CA0074);
        if (entry != 0u) {
            const u32 differs = static_cast<u32>(libc_strcasecmp(game, text, text_08CA007C));
            func_088723DC(game, entry, differs != 0u ? 0u : 4u);
        }
    }
    const u32 data = reader.f0;
    release_string_311(game.rt, game.ctx, data, data_shared_empty_cell, frame.at(0u));
}

// Reads a number and two 3-float vectors for the object (a0); with a long enough text the second vector goes from degrees to
// radians and 0x088726B8 gets both, with the number, on the object's entry.
GT_FUNCTION(0x08877090u, set_item_view_from_text, Void, (Game &game, Ptr<Object_088756F0> object, u32 text)) {
    GT_FRAME(0x60u);
    GT_LOCAL(Object_088726B8_1, position, 4u);
    const u32 angles = frame.at(0x10u);
    GT_LOCAL(Object_08AB85F0, reader, 0x1Cu);
    Tokenizer_start(game, &reader, text);
    parse_float_list(game, object, pointer_cast<float>(&position), pointer_cast<Object_088755E4_2>(&reader), 3u);
    parse_float_list(game, object, angles, pointer_cast<Object_088755E4_2>(&reader), 3u);
    const Ptr<u8> number_text = Tokenizer_next_word(game, pointer_cast<Object_088755E4_2>(&reader));
    const u64 parsed = func_08B77BF4(game, number_text);
    const float number =
        double_to_float(game, static_cast<u32>(parsed), static_cast<u32>(parsed >> 32));
    if (s32_at(game, address_of(reader.count)) >= 7) {
        const u32 entry = find_named_child_two(game, object, text_08CA0074);
        if (entry != 0u) {
            const float radians_per_degree = float_of(0x3C8EFA35u);
            for (u32 i = 0u; i < 3u; ++i) {
                const Ptr<float> angle = angles + i * 4u;
                *angle *= radians_per_degree;
            }
            set_position_target_and_up(game, entry, &position, angles, number);
        }
    }
    const u32 data = reader.f0;
    release_string_311(game.rt, game.ctx, data, data_shared_empty_cell, frame.at(0u));
}

// Reads four floats for the object (a0) and, with a long enough text, sends the first, third and fourth to the object's entry
// through 0x08AF4458, 0x08AF4468 and 0x08AF4470.
GT_FUNCTION(0x08877658u, set_item_three_values, Void, (Game &game, Ptr<Object_088756F0> self, u32 text)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08AB85F0, reader, 4u);
    const u32 values = frame.at(0x14u);
    Tokenizer_start(game, &reader, text);
    parse_float_list(game, self, values, pointer_cast<Object_088755E4_2>(&reader), 4u);
    if (s32_at(game, address_of(reader.count)) >= 4) {
        const u32 entry = find_named_child_two(game, self, text_08CA0074);
        if (entry != 0u) {
            const u32 target = entry + 0xCu;
            func_08AF4458(game, target, float_at(game, values));
            func_08AF4468(game, target, float_at(game, values + 8u));
            func_08AF4470(game, target, float_at(game, values + 0xCu));
        }
    }
    const u32 data = reader.f0;
    release_string_311(game.rt, game.ctx, data, data_shared_empty_cell, frame.at(0u));
}

} // namespace gt::game
