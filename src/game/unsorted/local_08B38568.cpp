// Functions that share the helpers of this file.
#include "gt/globals/08C95.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CD9.hpp"
#include "gt/globals/08CDA.hpp"
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void string_push_back(Game &game, u32 out, u32 character) {
    u32 data = word(game, out);
    u32 size = word(game, data - 0xCu);
    const u32 grown = size + 1u;
    if (word(game, data - 0x8u) < grown || signed_of(word(game, data - 4u)) > 0) {
        reserve_string_capacity_2(game, out, grown);
        data = word(game, out);
        size = word(game, data - 0xCu);
    }
    put8(game, data + size, static_cast<u8>(character));
    const u32 terminator = g_text_terminator;
    const u32 base = word(game, out);
    put(game, base - 0xCu, grown);
    put(game, base - 4u, 0u);
    put8(game, base + grown, static_cast<u8>(terminator));
}

u32 call_own_slot(Game &game, u32 object, u32 offset) {
    const u32 table = word(game, object);
    const u32 function = word(game, table + offset);
    return call_pointer(game, function, {object}).v0;
}

void vector_push_pair(Game &game, u32 vector, u32 first, u32 second, u32 scratch) {
    put(game, scratch, first);
    put(game, scratch + 4u, second);
    const u32 end = word(game, vector + 4u);
    if (end == word(game, vector + 8u)) {
        insert_into_vector(game, vector, end, scratch);
        return;
    }
    if (end != 0u) {
        put(game, end, first);
        put(game, end + 4u, second);
        put(game, vector + 4u, word(game, vector + 4u) + 8u);
    } else {
        put(game, vector + 4u, 8u);
    }
}

void release_slot(Game &game, u32 slot) {
    const u32 object = word(game, slot);
    if (object == 0u) return;
    const u32 count = word(game, object + 4u) - 1u;
    put(game, object + 4u, count);
    if (count == 0u) call_own_slot(game, object, 0x4u);
}

void acquire_slot(Game &game, u32 slot) {
    const u32 object = word(game, slot);
    if (object != 0u) put(game, object + 4u, word(game, object + 4u) + 1u);
}

} // namespace

// 0x08B38568 (a0 = object, a1 = source): builds the object's function table. The frame's two temporaries (sp+0 and
// sp+8, each {vtable, intrusive pointer}) and the third at sp+0x18 are set up, 08B39804(sp+8, sp+0x10, source) fills
// them, and a null sp+0xC takes the 08B3A3D0(0x08CB5568) error path with v0 = 0. Otherwise the table at object+4 gets
// (08B37B44(sp+8) + 2) zeroed words, object+8 / +0xC are two 08B37B34(object) answers handed to 08B38160, the sp+0xC
// pointer moves to sp+4's object with an acquire after its release, sp+0's object takes its vtable 0x08CDA8F8 and
// releases sp+4, and the 0x10-byte result is allocated: +0xC = 08B3D4B8(object), +8 = the entry count of the
// object+0x14 list (16 bytes each), +4 = 8-byte records (word = the entry's +0xC, byte +4 = the entry's +8, the
// entry's +9 cleared). Both temporaries are released through their vtable 0x08CDA8F8 and v0 = the result.
GT_FUNCTION(0x08B38568u, build_tables_from_source, Word, (Game &game, Ptr<Object_08B37B34> self, Ptr<u8> source)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_20, 0x20u);

    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(0x10u), self->f0);
    put(game, frame.at(0x1Cu), methods_08CDA8E8);
    put(game, frame.at(0x18u), 0u);
    local_20 = 0u;
    parse_alternation_into_owner(game, frame.at(0x8u), frame.at(0x10u), pointer_cast<Object_08B39804_2>(source));
    if (local_C == 0u) {
        forward_variadic_arguments(game, text_08CB5568);
        put(game, frame.at(0x8u), methods_08CDA8F8);
        release_slot(game, address_of(local_C));
        put(game, frame.at(0x1Cu), methods_08CDA8F8);
        release_slot(game, address_of(local_20));
        return 0u;
    }
    const u32 words = get_node_list_size(game, frame.at(0x8u)) + 2u;
    self->entries = static_cast<u32>(operator_new_array(game, words << 2));
    if (static_cast<s32>(words) > 0) {
        for (u32 index = 0u; index < words; ++index) self->entries[index].head = 0u;
    }
    self->bit_index = func_08B37B34(game, self);
    const u32 second = func_08B37B34(game, self);
    self->string_bit_index = second;
    build_state_graph(game, self, frame.at(0x8u), self->bit_index, second);

    local_0 = methods_08CDA908;
    local_4 = 0u;  // 088B38654: the first temporary's pointer is emptied
    release_slot(game, address_of(local_C));
    local_C = local_4;
    acquire_slot(game, address_of(local_C));
    local_0 = methods_08CDA8F8;
    release_slot(game, address_of(local_4));

    const u32 result = rebuild_listener_table_index(game, self);
    clear_entries_2(game, self);
    const Ptr<Object_08B376F4> made = static_cast<u32>(operator_new(game, 0x10u));
    Class_08CDA8D8_construct_2(game, made);
    const Ptr<Object_08C5086C> list = address_of(self->list);
    made->fC = result;
    made->count = static_cast<u32>(static_cast<s32>(list->end - list->begin) >> 4);
    const s32 entries = static_cast<s32>(list->end - list->begin) >> 4;
    if (entries != 0) {
        const Ptr<Object_08B379E0_buckets> records = static_cast<u32>(operator_new_array(game, static_cast<u32>(entries) << 3));
        for (u32 index = 0u; index < static_cast<u32>(entries); ++index) {
            records[index].f0 = 0u;
            records[index].f4 = 0u;
        }
        made->buckets = records;
        for (u32 index = 0u; index < static_cast<u32>(entries); ++index) {
            const Ptr<Object_08C50744> from = list->begin + index * 0x10u;
            const Ptr<Object_08B379E0_buckets> to = made->buckets + index * 8u;
            to->f4 = from->f8;
            to->f0 = from->fC;
            from->f9 = 0u;
        }
    }
    put(game, frame.at(0x8u), methods_08CDA8F8);
    release_slot(game, address_of(local_C));
    put(game, frame.at(0x1Cu), methods_08CDA8F8);
    release_slot(game, address_of(local_20));
    return made;
}

// 0x08B38E74 (a0 = text state): takes the first token from 08B38938; '^' picks the "true" flag and reads the next
// token, ']' is the invalid-start error message 0x08CB55CC, and end of text the 0x08CB55B0 one. Otherwise a 0x18-byte
// result (vtable 0x08CD93D8, +0x14 = the flag) is allocated and the loop reads a token: a plain token pushes
// {previous, previous}; '-' followed by ']' pushes {previous, previous} and {0x2D, 0x2D} and ends the parse; '-' followed
// by anything else pushes {previous, token} and reads on. A ']' token ends the parse, end of text errors through the
// result's slot 4. Success releases the owner at text state +0x10, stores the result at +0x10 and returns 0 (v0 = v1 = 0).
GT_FUNCTION(0x08B38E74u, parse_character_class, Word, (Game &game, Ptr<Object_08B388FC> text)) {
    GT_FRAME(0x40u);

    u32 previous = get_next_escaped_char(game, text);
    if (previous == 0xFFFFFFFFu) {
        {
            const u32 answer = report_pattern_error(game, text_08CB55B0);
            return answer;
        }
    }
    u32 flag = 1u;  // s3: 1 unless the text starts with '^'
    if (previous == 0x5Eu) {
        flag = 0u;
        previous = get_next_escaped_char(game, text);
        if (previous == 0xFFFFFFFFu) {
            {
                const u32 answer = report_pattern_error(game, text_08CB55B0);
                return answer;
            }
        }
    }
    if (previous == 0x5Du) {  // ']'
        {
            const u32 answer = report_pattern_error(game, text_08CB55CC);
            return answer;
        }
    }
    const Ptr<Object_08C4F1B4> made = static_cast<u32>(operator_new(game, 0x18u));
    const Ptr<Object_08B38E74_vector> vector = address_of(made->f8);
    made->method_table = pointer_cast<Object_08C4F1B4_0>(methods_08CD93D8);
    made->reference_count = 0u;
    put(game, made + 8u, 0u);
    made->f8.f4 = 0u;
    made->f8.f8 = 0u;
    made->f14 = flag;
    if (previous == 0xFFFFFFFFu) {  // unreachable, the branch exists in the original: 08B38F18
        call_own_slot(game, made, 0x4u);
        {
            const u32 answer = report_pattern_error(game, text_08CB55B0);
            return answer;
        }
    }
    for (;;) {
        u32 current = get_next_escaped_char(game, text);
        if (current == 0xFFFFFFFFu) {  // 08B39090
            call_own_slot(game, made, 0x4u);
            {
                const u32 answer = report_pattern_error(game, text_08CB55B0);
                return answer;
            }
        }
        if (current != 0x2Du) {  // not '-'
            vector_push_pair(game, vector, previous, previous, frame.at(0x0u));
        } else {
            const u32 after = get_next_escaped_char(game, text);
            if (after == 0xFFFFFFFFu) {  // 08B390B4, through the result's slot 4
                call_own_slot(game, made, 0x4u);
                {
                    const u32 answer = report_pattern_error(game, text_08CB55B0);
                    return answer;
                }
            }
            if (after == 0x5Du) {  // ']': the second pair closes the parse
                vector_push_pair(game, vector, previous, previous, frame.at(0x18u));
                vector_push_pair(game, vector, 0x2Du, 0x2Du, frame.at(0x10u));
                break;  // 08B38FD0 / 08B38FE0 go straight to the success path 08B390DC
            }
            vector_push_pair(game, vector, previous, after, frame.at(0x8u));
            current = get_next_escaped_char(game, text);  // 08B39024
        }
        if (current == 0x5Du) break;
        if (current == 0xFFFFFFFFu) {
            call_own_slot(game, made, 0x4u);
            {
                const u32 answer = report_pattern_error(game, text_08CB55B0);
                return answer;
            }
        }
        previous = current;
    }
    // success path 08B390DC
    const Ptr<Object_08B39484_1> slot = address_of(text->slot);
    const Ptr<Object_08C4F1B4> old = slot->member;
    if (old != 0u) {
        const u32 count = old->reference_count - 1u;
        old->reference_count = count;
        if (count == 0u) call_own_slot(game, old, 0x4u);
    }
    slot->member = made;
    made->reference_count += 1u;
    return 0u;
}

// 0x08B5C4B0 (a0 = output string wrapper, a1 = record): writes the shared empty string to out[0] and builds
// "name0=value0;name1=value1;..." from the six-entry name table *(*(record)+0x10) and the static name list at
// *(0x08C95ED8). A null first name appends a single '*' at the current size instead; a zero second name appends the
// first name alone; the loop compares the table's adjacent names and, when all five pairs match, appends the first
// name alone too. Every append is 0x08C75AF8(out, text, length) after 0x08B35F60(text). v0 = out on every path.
GT_FUNCTION(0x08B5C4B0u, build_name_value_string, Word, (Game &game, Ptr<Object_08B5C4B0> out, Ptr<Object_08B5C4B0_1> record)) {
    GT_FRAME(0x30u);

    const Ptr<Object_08B5C4B0_descriptor> descriptor = record->f0;
    const Ptr<Object_08B5C4B0_entry> names = descriptor->names;
    out->f0 = pointer_cast<u8>(table_shared_empty_string);  // the shared empty string's data (its header starts at 0x08D77498)
    const Ptr<u8> first = names->first_name[0u];
    if (first == 0u) {
        func_08C74FAC(game, out, 0u, g_empty_string_rep, 1u, 0x2Au);
        return out;
    }
    bool differing = false;
    u32 matched = 0u;
    if (word(game, names + 4u) != 0u) {
        Ptr<Object_08B5C4B0_entry> entry = names;
        for (;;) {
            const u32 compared = gt_libc_strcmp(game, entry->first_name[0u], word(game, entry + 4u));
            ++matched;
            if (compared != 0u) {
                differing = true;
                break;
            }
            if (matched == 5u) break;
            ++entry;
        }
    }
    if (!differing) {
        const u32 length = gt_libc_strlen(game, first);
        assign_characters(game, pointer_cast<u32>(out), first, length);
        return out;
    }
    reserve_string_capacity_2(game, pointer_cast<Object_08C75840>(out), 0x80u);
    const Ptr<Object_08B5C4B0_static_names> static_names = g_static_names;
    {
        const u32 name = static_names->name;
        const u32 length = gt_libc_strlen(game, name);
        func_08C75AF8(game, out, name, length);
    }
    string_push_back(game, out, 0x3Du);  // '='
    {
        const Ptr<u8> value = record->f0->names->first_name[0u];
        const u32 length = gt_libc_strlen(game, value);
        func_08C75AF8(game, out, value, length);
    }
    for (u32 offset = 4u; offset != 0x18u; offset += 4u) {
        string_push_back(game, out, 0x3Bu);  // ';'
        const u32 name = word(game, g_static_names + offset);
        const u32 length = gt_libc_strlen(game, name);
        func_08C75AF8(game, out, name, length);
        string_push_back(game, out, 0x3Du);  // '='
        const u32 value = word(game, record->f0->names + offset);
        const u32 value_length = gt_libc_strlen(game, value);
        func_08C75AF8(game, out, value, value_length);
    }
    return out;
}

} // namespace gt::game
