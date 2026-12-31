// Functions from 08874000 on, in address order.
#include "gt/globals/08C89.hpp"
#include "gt/globals/08C9F.hpp"
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x08874258: *a0 = 0x08CBFA98 (before the call); 0x088740A8(word(a0+0xC), a1); then a non-null word(a0+0x10)
// gets its slot 0 called with (obj, word(a0+0xC)), and a0+0xC and a0+0x10 are cleared; *a0 = 0x08CBF428; v0 = 0x08CBF428.
GT_FUNCTION(0x08874258u, destroy_record_holder_pair, Word, (Game &game, Ptr<Object_0886FA90> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CBFA98;
    clear_record_holders(game, self->record_holder);
    const Ptr<Object_08870FBC_second_obj> inner = self->second_obj;
    if (inner != 0u) {
        const Ptr<u32> vtable = inner->method_table;
        call_pointer(game, *vtable, {inner, self->record_holder});
        self->record_holder = 0u;
        self->second_obj = 0u;
    }
    self->method_table = methods_08CBF428;
    return methods_08CBF428;
}

// Constructs a 0x28-byte object with two embedded tables, a 0x68-byte object and a 0x10-byte node, then tail-calls 08B8E380.
GT_FUNCTION(0x0887465Cu, func_0887465C, Void, (Game &game, Ptr<Object_0887465C> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0887465C_s3> first_holder = address_of(self->first_holder);

    self->f0 = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    const Ptr<Object_08B97374> first = static_cast<u32>(operator_new(game, 0x28u));
    first->method_table = pointer_cast<Object_08B977B8_table>(methods_08CBFC50);
    const u32 shared_value = table_shared_text;
    first->f4 = 0u;
    first->f8 = 0u;
    first->fC = shared_value;
    first->f10 = shared_value;
    for (u32 offset = 0x14u; offset <= 0x20u; offset += 8u) {
        put(game, first + offset, 0u);
        put(game, first + offset + 0x4u, 0u);
    }
    put8(game, first + 0x24u, 0u);
    put8(game, first + 0x25u, 0u);
    first->method_table = pointer_cast<Object_08B977B8_table>(methods_08CBFC10);
    first->flags &= ~0x10000u;
    first_holder->f0 = first;  // delay slot of the allocation below
    const Ptr<Object_08B977B8> first_node = static_cast<u32>(operator_new(game, 0x10u));
    first_node->method_table = methods_08CBFC90;
    first_node->f4 = 1u;
    first_node->child = first;
    first_node->f8 = 1u;
    first_holder->first_node = first_node;  // delay slot of the call below
    ignore_variadic_arguments(game, self + 0x10u, first, first, 1u);

    const Ptr<Object_08B973D0> second = static_cast<u32>(operator_new(game, 0x68u));
    second->method_table = pointer_cast<Object_08B973E0_table>(methods_08CBFB30);
    second->f4 = 0u;
    second->f8 = 0u;
    second->fC = shared_value;
    second->f10 = shared_value;
    for (u32 offset = 0x14u; offset <= 0x20u; offset += 8u) {
        put(game, second + offset, 0u);
        put(game, second + offset + 0x4u, 0u);
    }
    put8(game, second + 0x24u, 0u);
    put8(game, second + 0x25u, 0u);
    second->method_table = pointer_cast<Object_08B973E0_table>(methods_08CBFAF0);
    second->flags &= ~0x10000u;
    const u32 second_holder = self + 0x18u;
    self->f14 = second;  // delay slot of the allocation below
    const Ptr<Object_08B977DC> second_node = static_cast<u32>(operator_new(game, 0x10u));
    second_node->f4 = 1u;
    second_node->method_table = methods_08CBFBB0;
    second_node->f8 = 1u;
    second_node->child = second;
    self->second_node = second_node;
    frame.close();
    ignore_variadic_arguments(game, second_holder, second, second, 1u);
}

// 0x08874820 (a0 = object, a1 = key, a2 = spec string): when bit 0 of the halfword +0x26 of the record at a0 + 0xC is set, build a fresh 0x28-byte holder (vtable 0x08CBFC10) with its 16-byte reference block, swap it into the shared
// pointer at a0 + 0xC (releasing the old block: strong then weak count, virtual +8 / +0xC when they reach zero), then split the
// spec "prefix:body%tail" at its last ':' and last '%', and fill the record at +0xC: flags |= 0x10000, +8 = 0x0886B0A4(key),
// +4 = 0x0886B0C8(key, 0), kind byte +0x24 (1, or 2 with a tail), and the two names through 0x08B35F60 / 0x08B945C4 at
// +0xC / +0x10. Finishes with 0x08B98FB8(a0 + 0xC) and 0x0886BC14(key); v0 = 1.
GT_FUNCTION(0x08874820u, set_source_from_spec, Word, (Game &game, Ptr<Object_088737EC> self, Ptr<Object_0886AF24> key, Ptr<u8> spec)) {
    GT_FRAME(0x240u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<Object_08B98FB8> shared = address_of(self->first_record);
    const u32 prefix_buffer = frame.at(8u);
    const u32 tail_buffer = frame.at(0x28u);
    const u32 body_buffer = frame.at(0x48u);
    if ((shared->holder->f26 & 1u) != 0u) {
        const Ptr<Object_08B97374> holder = static_cast<u32>(operator_new(game, 0x28u));
        holder->method_table = pointer_cast<Object_08B977B8_table>(methods_08CBFC50);
        holder->f4 = 0u;
        holder->f8 = 0u;
        holder->fC = table_shared_text;
        holder->f10 = table_shared_text;
        for (u32 i = 0u; i < 2u; ++i) {
            holder->f14[i].f0 = 0u;
            holder->f14[i].f4 = 0u;
        }
        put8(game, holder + 0x24u, 0u);
        put8(game, holder + 0x25u, 0u);
        holder->method_table = pointer_cast<Object_08B977B8_table>(methods_08CBFC10);
        holder->flags &= ~(1u << 16);
        local_0 = holder;
        const Ptr<Object_08B977B8> block = static_cast<u32>(operator_new(game, 0x10u));
        block->method_table = methods_08CBFC90;
        block->f4 = 1u;
        block->child = holder;
        block->f8 = 1u;
        local_4 = block;
        ignore_variadic_arguments(game, address_of(local_4), holder, holder, 1u);
        const Ptr<Object_08874820_new_holder> new_holder = local_0;
        const Ptr<Object_08874820_new_holder> old_holder = shared->holder;
        const Ptr<Object_08874820_new_block> new_block = local_4;
        const Ptr<Object_08874820_new_block> old_block = shared->block;
        local_0 = old_holder;
        shared->holder = new_holder;
        shared->block = new_block;
        local_4 = old_block;
        if (old_block != 0u) {
            const u32 strong = old_block->strong_count;
            old_block->strong_count = strong - 1u;
            if (strong == 1u) {
                call_virtual(game, old_block, 8u, {old_block});
                const u32 weak = old_block->weak_count;
                old_block->weak_count = weak - 1u;
                if (weak == 1u) call_virtual(game, old_block, 0xCu, {old_block});
            }
        }
    }
    put8(game, body_buffer, 0u);
    put8(game, tail_buffer, 0u);
    put8(game, prefix_buffer, 0u);
    s32 colon = -1;
    s32 percent = -1;
    s32 body_start = 0;
    s32 middle = 0;
    if (*spec != 0u) {
        s32 index = 0;
        u32 ch = *spec;
        do {
            const s32 signed_char = static_cast<s8>(ch);
            if (signed_char == 0x3A) colon = index;
            if (signed_char == 0x25) percent = index;
            ++index;
            ch = spec[index];
        } while (ch != 0u);
        const s32 length = index;
        if (colon >= 0) {
            gt_libc_memcpy(game, prefix_buffer, spec, static_cast<u32>(colon));
            put8(game, frame.at(8u + static_cast<u32>(colon)), 0u);
            body_start = colon + 1;
        } else {
            colon = 0;
            body_start = 0;
        }
        const s32 skipped = body_start;
        if (percent < 0) {
            middle = length - skipped;
        } else {
            const s32 tail_length = length - percent - 1;
            gt_libc_memcpy(game, tail_buffer, address_of(spec[percent + 1u]), static_cast<u32>(tail_length));
            put8(game, frame.at(0x28u + static_cast<u32>(tail_length)), 0u);
            middle = percent - skipped;
        }
    }
    gt_libc_memcpy(game, body_buffer, address_of(spec[body_start]), static_cast<u32>(middle));
    put8(game, frame.at(0x48u + static_cast<u32>(middle)), 0u);
    Ptr<u8> second_name = 0u;
    if (gt_libc_strcmp(game, prefix_buffer, text_08C9F99C) == 0u) {
        const u32 first_buffer = frame.at(0x108u);
        gt_libc_sprintf(game, first_buffer, text_08C9F9A4, body_buffer);
        const u32 found = func_0886AF64(game, key);
        spec = first_buffer;
        if (found != 0u) {
            const u32 second_buffer = frame.at(0x188u);
            gt_libc_sprintf(game, second_buffer, text_08C9F9B8, body_buffer);
            second_name = second_buffer;
        }
    }
    const Ptr<Object_08873ADC_node> record_holder = pointer_cast<Object_08873ADC_node>(self->first_record.holder);
    record_holder->flags |= 0x10000u;
    // The record pointer is reloaded in each call's delay slot, so the stores go to the pointer read before the call.
    const Ptr<Object_08873ADC_node> handle_holder = pointer_cast<Object_08873ADC_node>(self->first_record.holder);
    const u32 handle = func_0886B0A4(game, key);
    handle_holder->handle = handle;
    const Ptr<Object_08873ADC_node> index_holder = pointer_cast<Object_08873ADC_node>(self->first_record.holder);
    const u32 index_value = func_0886B0C8(game, key);
    index_holder->index = index_value;
    const Ptr<Object_08873ADC_node> record = pointer_cast<Object_08873ADC_node>(self->first_record.holder);
    if (second_name != 0u) {
        put8(game, record + 0x24u, 2u);
        const u32 size = gt_libc_strlen(game, second_name);
        assign_chars_2(game, address_of(record->second_name), second_name, size);
        const u32 size_two = gt_libc_strlen(game, spec);
        assign_chars_2(game, record + 0x10u, spec, size_two);
    } else {
        put8(game, record + 0x24u, 1u);
        const u32 size = gt_libc_strlen(game, spec);
        assign_chars_2(game, address_of(record->second_name), spec, size);
    }
    create_object_from_shared_source(game, shared);
    // The last callee's v1 and f0 are the exit values (v0 is then set to 1), so keep them.
    increment_held_first_counter(game, key);
    return 1u;
}

// 0x08874BE0 (a0 = object, spec): calls 0x08874820(*(object+0xC), *(object+8), spec); returns its v0.
GT_FUNCTION(0x08874BE0u, set_source_from_spec_3, Word, (Game &game, Ptr<Object_0886AAA4_1> object, u32 spec)) {
    GT_FRAME(0x10u);
    return set_source_from_spec(game, pointer_cast<Object_088737EC>(object->target), object->source, spec);
}

// 0x08874FC4 (a0 = object, path): calls 0x08874C04(*(object+0xC), *(object+8), path); returns its v0.
GT_FUNCTION(0x08874FC4u, set_source_from_path, Word, (Game &game, Ptr<Object_08874FC4> object, u32 path)) {
    GT_FRAME(0x10u);
    return set_source_from_spec_2(game, object->fC, object->f8, path);
}

// create_and_store_object (a0 = out, a1 = value): operator_new(0x858) allocates the block, construct_stored_object(block, a1) stores the
// value in it, and the block is written to *out afterwards; v0 is the constructor's answer.
GT_FUNCTION(0x08874FE8u, create_and_store_object, Word, (Game &game, Ptr<Object_08874FE8> out, u32 value)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088765D4> block = static_cast<u32>(operator_new(game, 0x858u));
    const u32 result = construct_stored_object(game, block, value);
    out->created_object = block;
    return result;
}

// 0x08875038 (a0 = a word to store the new object in, a1 = its argument): 0x08B62344(0x858) creates it,
// 0x088765D4(it, a1) fills it, and the word at *a0 takes it. v0 = the fill's result.
GT_FUNCTION(0x08875038u, construct_new_into_slot, Void, (Game &game, Ptr<Object_08875038> out, Ptr<Object_0886AF24> argument_value)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088765D4> created = static_cast<u32>(operator_new(game, 0x858u));
    construct_stored_object(game, created, argument_value);
    out->created_object = created;
}

GT_FUNCTION(0x08875088u, func_08875088, Void, (Game &game, Ptr<Object_08875088> self, float step)) {
    pop_last_table_entry(game, self->f0, step);
}

// load_then_call rows
GT_FUNCTION(0x08875090u, is_either_check_true_for_held, Word, (Game &game, Ptr<Object_08875088> channel)) {
    const Ptr<Object_08875974> object = channel->f0;
    GT_FRAME(0x10u);
    return is_either_check_true(game, object);
}

GT_FUNCTION(0x088750ACu, run_commands_and_notify_2, Word, (Game &game, Ptr<Object_08875088> self, Ptr<u8> a1)) {
    const Ptr<Object_08875974> object = self->f0;
    GT_FRAME(0x10u);
    return run_commands_and_notify(game, object, a1);
}

GT_FUNCTION(0x088750C8u, set_held_slot_source, Word, (Game &game, Ptr<Object_08875088> self, Ptr<u8> text)) {
    const Ptr<Object_08875974> object = self->f0;
    GT_FRAME(0x10u);
    return set_slot_source_from_spec(game, object, text);
}

// 0x088750E4 (self = pointer to the argument): 0x08875CD0(*self); v0 = its result.
GT_FUNCTION(0x088750E4u, run_next_script_line_2, Word, (Game &game, Ptr<Object_088750E4> self)) {
    GT_FRAME(0x10u);
    return run_next_script_line(game, self->script);
}

GT_FUNCTION(0x08875100u, func_08875100, Word, (Game &game, u32 self)) {
    return func_08875508(game);
}

GT_FUNCTION(0x08875108u, func_08875108, Void, (Game &game, Ptr<Object_08875088> self, Ptr<Object_08875108_1> value)) {
    const Ptr<Object_08875974> inner = self->f0;
    inner->f4 = value;
}

GT_FUNCTION(0x08875114u, func_08875114, Word, (Game &game, Ptr<Object_08875114> self, u32 value)) {
    const Ptr<Object_08869F08_result> inner = self->inner;
    inner->f8 = value;
    return inner;
}

GT_FUNCTION(0x08875120u, func_08875120, Word, (Game &game, Ptr<Object_08875120> self)) {
    return func_08875514(game, self->f0);
}

GT_FUNCTION(0x08875128u, func_08875128, Word, (Game &game, Ptr<Object_08875128> self)) {
    return func_0887551C(game, self->f0);
}

GT_FUNCTION(0x08875130u, func_08875130, Word, (Game &game, Ptr<Object_08875130> self)) {
    return func_08875524(game, self->f0);
}

GT_FUNCTION(0x08875508u, func_08875508, Word, (Game &)) {
    return &g_member_function_record;
}

GT_FUNCTION(0x08875514u, func_08875514, Word, (Game &, u32 self)) {
    return self + 16u;
}

GT_FUNCTION(0x0887551Cu, func_0887551C, Word, (Game &, u32 self)) {
    return self + 992u;
}

GT_FUNCTION(0x08875524u, func_08875524, Word, (Game &, Ptr<Object_08875524> self)) {
    return self + 2068u;
}

GT_FUNCTION(0x0887552Cu, is_text_either_match, Word, (Game &game, u32, Ptr<u8> text)) {
    GT_FRAME(0x10u);
    u32 result = 1u;
    if (static_cast<u32>(libc_strcasecmp(game, text, text_08C9FF84)) != 0u) result = gt_libc_strcmp(game, text, table_alternate_match_text) == 0u ? 1u : 0u;
    return result;
}

// 0x088755E4 (a1 = out, a2 = argument, a3 = count): for each of the count entries, 0x08AB856C(a2) feeds 0x08B77BF4, whose
// pair goes to 0x08B71EC8, and the f0 it leaves is stored at out[i].
GT_FUNCTION(0x088755E4u, parse_float_list, Void, (Game &game, u32, Ptr<float> out, Ptr<Object_088755E4_2> argument_value, u32 count)) {
    GT_FRAME(0x20u);
    if (static_cast<s32>(count) <= 0) return;
    u32 index = 0u;
    do {
        const Ptr<u8> value = Tokenizer_next_word(game, argument_value);
        const u64 both = func_08B77BF4(game, value);
        const u32 pair_value = static_cast<u32>(both);
        const float answer = double_to_float(game, pair_value, static_cast<u32>(both >> 32));
        ++index;
        *out = answer;
        ++out;
    } while (count != index);
}

GT_FUNCTION(0x088756C0u, func_088756C0, Void, (Game &)) {
}

GT_FUNCTION(0x088756C8u, Class_08CBFCF8_call_held_function_plus_one, Word, (Game &game, Ptr<Object_088756C8> self)) {
    u32 answer_2 = 0u;
    const Ptr<Object_088756C8_kept_v1> inner = self->method_table;
    GT_FRAME(0x10u);
    low_word_before(game, word(game, inner + 0x20u));
    const u32 answer = word(game, inner + 0x20u);
    {
        u32 target = answer;
        const GuestResult result = call_pointer(game, target, {self});
        answer_2 = result.v0;
    }
    return answer_2 + 1u;
}

// 0x088757B0 (owner = an object, qualifier_argument = a value): examines 0x088756F0(owner, 0x08C9FF90, qualifier_argument); a nonzero answer goes to
// 0x0886A9A0(answer, 2) as a tail call, zero is returned.
GT_FUNCTION(0x088757B0u, find_named_child_two, Word, (Game &game, Ptr<Object_088756F0> owner, Ptr<u8> qualifier_argument)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    u32 found;
    {
        found = (result = find_by_name_and_qualifier(game, owner, text_08C9FF90, qualifier_argument));
    }
    if (found != 0u) { frame.close(); return get_child(game, found, 2u); }
    return result;
}

GT_FUNCTION(0x08875870u, func_08875870, Word, (Game &game, Ptr<Object_08875870> self)) {
    return func_0886AF30(game, self->f0);
}

GT_FUNCTION(0x08875974u, is_either_check_true, Word, (Game &game, Ptr<Object_08875974> self)) {
    GT_FRAME(0x10u);
    u32 result = 1u;
    if (func_0886BAEC(game, pointer_cast<Object_0886B120>(self->f0)) == 0u)
        result = func_0886B120(game, pointer_cast<Object_0886B120>(self->f0)) != 0u ? 1u : 0u;
    return result;
}

// Terminates the text buffer and replaces its line breaks by zeros.
GT_FUNCTION(0x088759BCu, Class_08CBFCE0_split_buffer_into_lines, Void, (Game &game, Ptr<Object_088759BC> self)) {
    const Ptr<s8> buffer = self->buffer;
    if (buffer == 0u) return;
    put8(game, buffer + self->offset, 0u);
    const u32 end = buffer + self->offset;
    for (u32 at = buffer; at != end; ++at) {
        const s32 letter = *Ptr<s8>{at};
        if (letter == 10 || letter == 13) *Ptr<s8>{at} = 0u;
    }
}

// 0x08875A18: a0 = the owner, a1 = an input, a2 = an output; a three-word result is copied through 0x0886AFA8; the
// temporary is released through the header word.
GT_FUNCTION(0x08875A18u, parse_float_list_for_owner, Void, (Game &game, Ptr<Object_08875A18> self, u32 input, u32 output)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08AB85F0, slot, 4u);
    GT_LOCAL(float, record, 0x14u);
    Tokenizer_start(game, &slot, input);
    parse_float_list(game, self, &record, pointer_cast<Object_088755E4_2>(&slot), 4u);
    if (static_cast<s32>(slot.count) >= 3) {
        func_0886AFA8(game, self->owner_id);
        func_0887C914(game);
    }
    const u32 header = slot.f0;
    const u32 block = header - 0xCu;
    if (block != data_shared_empty_cell) {
        const s32 r = static_cast<s32>(exchange_and_add(game, header - 4u, 0xFFFFFFFFu));
        if (r <= 0) (void)free_memory_3(game, block);
    }
}

// 0x08875CD0 (a0 = the owner): 0x08B796C4(owner)'s word at +4 is formatted into a 0x400-byte buffer with 0x08B78180,
// its length comes from 0x08B35F60 and, while the cursor stays inside the buffer, the trailing bytes below 0x21 are
// zeroed walking back from the end; 0x08875AD8(owner, buffer) then gets it (v0 = its answer).
GT_FUNCTION(0x08875CD0u, run_next_script_line, Word, (Game &game, u32 owner)) {
    GT_FRAME(0x410u);
    const Ptr<Object_08875CD0_source> source = libc_reent(game);
    const u32 base = frame.at(0u);
    read_line_for_script(game, base, 0x400u, source->script);
    const u32 length = gt_libc_strlen(game, base);
    u32 cursor = base + length;
    if (*Ptr<s8>{cursor} < 0x21) {
        while (base < cursor) {
            *Ptr<s8>{cursor} = 0u;
            cursor -= 1u;
            if (!(*Ptr<s8>{cursor} < 0x21)) break;
        }
    }
    return run_script_commands(game, owner, base);
}

// 0x08875D60 (a0 = object): v0 = 0x08875AD8(a0); when the object at +4 exists its virtual at +8 (a0 = it) runs.
GT_FUNCTION(0x08875D60u, run_commands_and_notify, Word, (Game &game, Ptr<Object_08875974> self, Ptr<u8> a1)) {
    GT_FRAME(0x10u);
    const u32 answer = run_script_commands(game, self, a1);
    const Ptr<Object_08875108_1> object = self->f4;
    if (object != 0u) call_pointer(game, object->method_table->f8, {object});
    return answer;
}

// 0x088763E8 (self = a0): clears self +0..+0x28, then five times allocates a 0x38-byte object (links at +0xC/+0x10 =
// 0x08D752A4, flag bit 16 of +0x24 cleared, +0x30 = 0x08D752A4 and 0x08CBFCF8 as its final vtable) and a 0x10-byte counter
// for it, moves both into self + 4 + 8 * i and releases what was there (the words at +4 and +8 count down, a count reaching
// one runs the object's virtual slots 0x8 and 0xC). v0 = 5.
GT_FUNCTION(0x088763E8u, reset_five_shared_entries, Word, (Game &game, Ptr<Object_088763E8> self)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    self->f0 = 0u;
    for (u32 i = 0u; i < 5u; ++i) {
        self->f4[i].f0 = 0u;
        self->f4[i].f4 = 0u;
    }
    Ptr<Object_088763E8_slot> slot = self + 4u;
    for (u32 step = 0u; step != 5u; ++step, ++slot) {
        const Ptr<Object_088756C8> object = static_cast<u32>(operator_new(game, 0x38u));
        object->method_table = pointer_cast<Object_088756C8_kept_v1>(methods_08CBFD38);
        object->f4 = 0u;
        object->f8 = 0u;
        object->fC = table_shared_text;
        object->f10 = table_shared_text;
        object->f14 = 0u;
        object->f18 = 0u;
        object->f1C = 0u;
        object->f20 = 0u;
        put8(game, object + 0x24u, 0u);
        put8(game, object + 0x25u, 0u);
        object->flags &= ~0x10000u;
        object->method_table = pointer_cast<Object_088756C8_kept_v1>(methods_08CBFCF8);
        object->f30 = table_shared_text;
        local_0 = object;
        const Ptr<Object_08B995F4> counter = static_cast<u32>(operator_new(game, 0x10u));
        counter->method_table = methods_08CBFD78;
        counter->f4 = 1u;
        counter->f8 = 1u;
        counter->child = object;
        put(game, frame.at(4u), counter);
        ignore_variadic_arguments(game, frame.at(4u), object, object);
        const Ptr<Object_088763E8_held> held = slot->held;
        const u32 kept = local_0;
        const u32 here = slot->f0;
        const u32 fresh = word(game, frame.at(4u));
        local_0 = here;
        slot->f0 = kept;
        slot->held = fresh;
        put(game, frame.at(4u), held);
        if (held != 0u) {
            const u32 old = held->f4;
            held->f4 = old - 1u;
            if (old == 1u) {
                call_pointer(game, held->method_table->f8, {held});
                const u32 old2 = held->f8;
                held->f8 = old2 - 1u;
                if (old2 == 1u) call_pointer(game, held->method_table->fC, {held});
            }
        }
    }
    return 5u;
}

GT_FUNCTION(0x088765D4u, construct_stored_object, Word, (Game &game, Ptr<Object_088765D4> self, u32 value)) {
    {
        GT_FRAME(0x10u);
        self->f0 = value;
        self->f4 = 0u;
        self->f8 = 0u;
        reset_members(game, address_of(self->members));
        set_default_settings_3(game, address_of(self->settings));
        Class_08CBFE58_construct(game, address_of(self->f814));
    }
    return reset_five_shared_entries(game, address_of(self->shared_entries));
}

// 0x08876850 (a0 = owner object whose slot table sits at +0x82C, a1 = text): splits the text at its last ':' and '%', and
// when the head is the marker string at 0x08CA0010 builds the two label buffers and fills the current slot's entry with them.
// v0 = 1 on the filled path, 0 when the slot table is full, the entry is flagged, or the head is another string.
GT_FUNCTION(0x08876850u, set_slot_source_from_spec, Word, (Game &game, Ptr<Object_08875974> self, Ptr<u8> text)) {
    GT_FRAME(0x230u);
    const Ptr<Object_08875F1C_entries> state = address_of(self->entries);
    const u32 index = state->count;
    if (index == 5u) {
        return 0u;
    }
    const Ptr<Object_08876850_object> object = word(game, state + index * 8u + 4u);
    if (((object->flags) & 1u) != 0u) {
        return 0u;
    }
    const u32 head = frame.at(0x00u);
    const u32 tail = frame.at(0x20u);
    const u32 middle = frame.at(0x40u);
    put8(game, middle, 0u);
    put8(game, tail, 0u);
    put8(game, head, 0u);
    u32 middle_len = 0u;
    u32 after_colon = 0u;
    s32 colon = -1;
    s32 percent = -1;
    u32 start = 0u;
    s8 c = static_cast<s8>(static_cast<u8>(*text));
    if (c != 0) {
        colon = -1;
        percent = -1;
        u32 length = 0u;
        for (;;) {
            if (c == 0x3A) {
                colon = static_cast<s32>(length);
            } else if (c == 0x25) {
                percent = static_cast<s32>(length);
            }
            length += 1u;
            c = static_cast<s8>(static_cast<u8>(text[length]));
            if (c == 0) break;
        }
        if (colon >= 0) {
            gt_libc_memcpy(game, head, text, static_cast<u32>(colon));
            after_colon = static_cast<u32>(colon) + 1u;
            put8(game, head + static_cast<u32>(colon), 0u);
            start = after_colon;
        }
        middle_len = length - start;
        if (percent >= 0) {
            const u32 tail_len = length - static_cast<u32>(percent) - 1u;
            gt_libc_memcpy(game, tail, address_of(text[percent + 1u]), tail_len);
            put8(game, tail + tail_len, 0u);
            middle_len = static_cast<u32>(percent) - start;
        }
    }
    gt_libc_memcpy(game, middle, address_of(text[after_colon]), middle_len);
    put8(game, middle + middle_len, 0u);
    Ptr<u8> second = 0u;
    Ptr<u8> label = text; // s2: the whole text, unless the head is the one 0x08CA0010 names
    if (gt_libc_strcmp(game, head, text_08CA0010) == 0u) {
        const u32 first_buffer = frame.at(0x100u);
        gt_libc_sprintf(game, first_buffer, text_08CA0018, middle);
        label = first_buffer;
        if (func_0886AF64(game, self->f0) != 0u) {
            const u32 second_buffer = frame.at(0x180u);
            gt_libc_sprintf(game, second_buffer, text_08CA002C, middle);
            second = second_buffer;
        }
    }
    const u32 slot_index = state->count;
    const Ptr<Object_08875F1C_entries> entry = state + slot_index * 8u;
    const Ptr<Object_08876850_first_target> first_target = entry->f4.f0;  // the entry is read again after each call
    first_target->flags |= 0x10000u;
    const Ptr<Object_0886AF24> owner = self->f0;
    const Ptr<Object_08876850_first_target> second_target = entry->f4.f0;
    second_target->f8 = func_0886B0A4(game, owner);
    const Ptr<Object_0886AF24> owner_again = self->f0;
    const Ptr<Object_08876850_first_target> third_target = entry->f4.f0;
    third_target->f4 = func_0886B0C8(game, owner_again);
    const Ptr<Object_08876850_first_target> target = entry->f4.f0;
    if (second != 0u) {
        put8(game, target + 0x24u, 2u);
        const u32 second_len = gt_libc_strlen(game, second);
        assign_chars_2(game, address_of(target->text), second, second_len);
        const u32 label_len = gt_libc_strlen(game, label);
        assign_chars_2(game, target + 0x10u, label, label_len);
    } else {
        put8(game, target + 0x24u, 1u);
        const u32 label_len = gt_libc_strlen(game, label);
        assign_chars_2(game, address_of(target->text), label, label_len);
    }
    put(game, entry->f4.f0 + 0x34u, self->f4);
    const u32 text_len = gt_libc_strlen(game, label);
    assign_chars_2(game, entry->f4.f0 + 0x30u, label, text_len);
    const u32 slash = find_last_char(game, entry->f4.f0 + 0x30u, 0x2Fu, 0xFFFFFFFFu);
    if (slash != 0xFFFFFFFFu) resize_with_character(game, entry->f4.f0 + 0x30u, slash + 1u, 0u);
    construct_objects_from_shared_source(game, address_of(entry->f4));
    increment_held_second_counter(game, self->f0);
    increment_held_first_counter(game, self->f0);
    return 1u;
}

// func_08A8DB8C with other constants:
GT_FUNCTION(0x08876B74u, func_08876B74, Void, (Game &game, Ptr<Object_08875878> object, u32 text)) {
    set_named_bits_from_list(game, object, text, 0x1u);
}

// func_08B52550 with other constants:
GT_FUNCTION(0x08876B7Cu, func_08876B7C, Void, (Game &game, Ptr<Object_08875878> object, u32 text)) {
    set_named_bits_from_list(game, object, text, 0u);
}

GT_FUNCTION(0x08876B84u, func_08876B84, Word, (Game &game, Ptr<Object_08876B84> self)) {
    return func_0886B1A0(game, self->f0);
}

// Looks up the object for the key at self and passes it on.
GT_FUNCTION(0x08876B8Cu, copy_target_default_record, Word, (Game &game, Ptr<Object_08876B8C> self)) {
    Ptr<Object_0887CFC0> object = 0u;
    {
        GT_FRAME(0x10u);
        object = func_0886AFA8(game, self->target_id);
    }
    return copy_default_record(game, object);
}

GT_FUNCTION(0x08877724u, set_item_flag_and_string, Void, (Game &game, Ptr<Object_088756F0> factory, u32 text)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08AB85F0, first_slot, 4u);
    Tokenizer_start(game, &first_slot, text);
    const Ptr<u8> first_key = Tokenizer_next_word(game, pointer_cast<Object_088755E4_2>(&first_slot));
    const u32 attached = parse_text_or_one(game, factory, first_key);
    const u32 second_key = Tokenizer_next_word(game, pointer_cast<Object_088755E4_2>(&first_slot));
    const Ptr<Object_08872150> found = find_named_child_two(game, factory, text_08CA0074);
    if (found != 0u) set_item_flag_and_name(game, found, attached, second_key);
    const u32 holder = first_slot.f0;
    const u32 block = holder - 0xCu;
    if (block != data_shared_empty_cell) {
        const u32 status = exchange_and_add(game, holder - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(status) <= 0) free_memory_3(game, block);
    }
}

// set_item_enabled_and_path on its own (the asm differs from the shared key_lookup above): the 0x088755B4 result is kept in s2 by the
// delay slot of the second 0x08AB856C call and is the found-path's text; the release uses holder - 4 (the beq's delay slot),
// the sentinel path leaves v0 = 0x08D75298 and v1 = holder, and the release calls' v0/v1 are the callees'.
GT_FUNCTION(0x088778A4u, set_item_enabled_and_path, Void, (Game &game, Ptr<Object_088756F0> factory, u32 text)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08AB85F0, first_slot, 4u);
    Tokenizer_start(game, &first_slot, text);
    const Ptr<u8> first_key = Tokenizer_next_word(game, pointer_cast<Object_088755E4_2>(&first_slot));
    const u32 stored = parse_text_or_one(game, factory, first_key);
    const u32 second_key = Tokenizer_next_word(game, pointer_cast<Object_088755E4_2>(&first_slot));
    const Ptr<Object_08872150> found = find_named_child_two(game, factory, text_08CA0074);
    if (found != 0u) set_enabled_and_path(game, found, stored, second_key);
    const u32 holder = first_slot.f0;
    const u32 block = holder - 0xCu;
    if (block != data_shared_empty_cell) {
        const u32 status = exchange_and_add(game, holder - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(status) <= 0) free_memory_3(game, block);
    }
}

// 0x08877CCC (a0 = an object): builds a value on the frame (0x08AB85F0 / 0x08AB856C), hands it to 0x08875584, hands the answer of 0x08875584
// and the one of 0x0886AFA8 to 0x0887CB3C, then, unless the frame's first word minus 0xC is the sentinel 0x08D75298,
// 0x08B60804 decides whether 0x08B93554 runs; v0 is the sentinel when the check is skipped.
GT_FUNCTION(0x08877CCCu, parse_and_apply_number, Void, (Game &game, Ptr<Object_08877CCC> self, u32 source_text)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08AB85F0, scratch, 4u);
    Tokenizer_start(game, &scratch, source_text);
    const Ptr<u8> built = Tokenizer_next_word(game, pointer_cast<Object_088755E4_2>(&scratch));
    const u32 registered = parse_text_or_zero(game, self, built);
    const Ptr<Object_08877CCC_answer> answer = func_0886AFA8(game, self->answer_id);
    func_0887CB3C(game, address_of(answer->f4), registered);
    const u32 node = scratch.f0 - 0xCu;
    if (node == data_shared_empty_cell) {
        return;
    }
    const s32 order = static_cast<s32>(exchange_and_add(game, scratch.f0 - 4u, 0xFFFFFFFFu));
    if (order <= 0) free_memory_3(game, node);
}

} // namespace gt::game
