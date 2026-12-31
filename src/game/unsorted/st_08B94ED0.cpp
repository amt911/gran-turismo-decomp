// Structured rewrites of functions from 08B94ED0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC0.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B94ED0 {

using namespace gt::game::structured;

namespace {

// The shared body of every empty string (length, capacity, count; the text follows at +0xC).
static constexpr u32 kEmptyStringRep_139 = data_shared_empty_cell;

// Drops one use of the string whose text is at `data`; the last use frees its body. The empty body is never counted.
static void release_string_139(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 rep = data - 0xCu;
    if (rep == kEmptyStringRep_139) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B93554u, {rep, scratch});
}

} // namespace

} // namespace st_08B94ED0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B94ED0;

// String reserve: (pointer to the text pointer, wanted capacity). Unless the body already has that capacity and is not
// shared, clones it with 0x08B94288 (capacity at least the length), releases the old body and stores the new text.
GT_FUNCTION(0x08B951FCu, reserve_string_capacity, Void, (Game &game, Ptr<Object_08B951FC> string, u32 capacity)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 data = string->f0;
    const Ptr<Object_08B854DC> rep = data - 0xCu;
    if (rep->capacity == capacity) {
        const s32 shares = signed_of(rep->reference_count);
        if (shares <= 0) {
            return;
        }
    }
    const u32 length = word(game, data - 0xCu);
    if (capacity < length) capacity = length;
    const u32 clone = assign_string_at_offset(game, rep, address_of(local_0), capacity - length);
    const u32 old_data = string->f0;
    release_string_139(game.rt, game.ctx, old_data, address_of(local_0));
    string->f0 = clone;
}

// String append: (destination, source), both pointers to a text pointer. Reserves first when the text does not fit or
// the destination body is shared. Returns the destination.
GT_FUNCTION(0x08B953B4u, append_string_reserving_capacity, Void, (Game &game, Ptr<Object_0886C798> string, Ptr<Object_08B953B4_1> source)) {
    GT_FRAME(0x20u);
    Ptr<u8> text = source->text;
    const u32 added = word(game, text - 0xCu);
    if (added != 0u) {
        u32 data = string->text;
        const u32 total = added + word(game, data - 0xCu);
        if (word(game, data - 8u) < total || s32_at(game, data - 4u) > 0) {
            reserve_string_capacity(game, pointer_cast<Object_08B951FC>(string), total);
            text = source->text;
            data = string->text;
        }
        const Ptr<Object_0880D054_2> end = data + word(game, data - 0xCu);
        if (added == 1u) end->buffer[0u] = *text;
        else gt_libc_memcpy(game, end, text, added);
        const u32 placed = string->text;
        put(game, placed - 4u, 0u);
        put(game, placed - 0xCu, total);
        put8(game, placed + total, g_counted_string_terminator);
    }
}

// Constructs a string at a0 holding the C string a1 followed by the string a2 (pointer to a text pointer). Returns a0.
GT_FUNCTION(0x08B95484u, construct_concatenated_string, Void, (Game &game, Ptr<Object_0886C798> string, Ptr<u8> prefix, Ptr<Object_08B953B4_1> suffix)) {
    GT_FRAME(0x20u);
    const u32 prefix_length = gt_libc_strlen(game, prefix);
    string->text = kEmptyStringRep_139 + 0xCu;
    const u32 suffix_length = word(game, suffix->text - 0xCu);
    reserve_string_capacity(game, pointer_cast<Object_08B951FC>(string), prefix_length + suffix_length);
    append_chars(game, pointer_cast<Object_08B952A8>(string), prefix, prefix_length);
    append_string_reserving_capacity(game, string, suffix);
}

// Deleting destructor of the object a1 (null is ignored): releases the member at +0x78, the strings at +0x134 and +0x130,
// then the members at +0x90 and +0x64, the base, and the memory.
GT_FUNCTION(0x08B958E8u, Class_08CBF810_destroy_and_free, Void, (Game &game, Ptr<u32>, Ptr<Object_08872150> object)) {
    GT_FRAME(0x20u);
    if (object == 0u) return;
    const Ptr<Object_08872150> member = object->f78;
    if (member != 0u) {
        call_virtual(game, member, 0x2Cu, {member});
        object->f78 = 0u;
    }
    release_string_139(game.rt, game.ctx, object->second_string, frame.at(1u));
    release_string_139(game.rt, game.ctx, object->first_string, frame.at(0u));
    object->method_table = methods_08CD71E8;
    func_08AF484C(game, address_of(object->method_table));
    Class_08CBF868_destroy(game, object + 0x64u);
    Class_08CBFA00_destroy(game, object);
    operator_delete(game, object);
}

// Reverse character search: (pointer to a text pointer, character, start position). Returns the last index at or before
// the start where the character is, or -1.
GT_FUNCTION(0x08B99550u, find_last_char, Word, (Game &game, Ptr<Object_089F09EC_1> text, u32 character, u32 start)) {
    const Ptr<Object_0880D054_2> characters = text->string_data;
    const u32 length = word(game, characters - 0xCu);
    const s32 wanted = static_cast<s8>(character);
    if (length != 0u) {
        u32 last = length - 1u;
        if (start < last) last = start;
        for (u32 index = last; index != 0xFFFFFFFFu; --index) {
            if (s8_at(game, characters + index) == wanted) {
                return index;
            }
        }
    }
    return 0xFFFFFFFFu;
}

// Vector of words {begin, end, capacity end}: inserts *value (a2) before position (a1), doubling the storage when full.
GT_FUNCTION(0x08B9A5C4u, insert_word_into_growing_vector, Void, (Game &game, Ptr<Object_08B9A5C4> vector, Ptr<Object_08B9A5C4_1> position, Ptr<Object_08B9A5C4_2> value)) {
    GT_FRAME(0x40u);
    const Ptr<Object_08B9A5C4_cursor> end = vector->end;
    if (end != vector->capacity) {
        Ptr<Object_08B9A5C4_cursor> cursor = end;
        if (end != 0u) {
            end->f0 = word(game, end - 4u);
            cursor = vector->end;
        }
        const u32 last = cursor - 4u;
        vector->end = cursor + 4u;
        const u32 bytes = (last - position) & ~3u;
        const u32 inserted = value->float_bits;
        gt_libc_memmove(game, cursor - bytes, pointer_cast<u8>(position), bytes);
        position->f0 = inserted;
        return;
    }
    const u32 size = static_cast<u32>(signed_of(end - vector->begin) >> 2);
    if (size == 0x3FFFFFFFu) throw_length_error(game, text_08CA0058);
    u32 bytes = 4u;  // one element for an empty vector
    if (size != 0u) {
        const u32 count = size * 2u;
        bytes = count < size ? 0xFFFFFFFCu : count * 4u;
    }
    const Ptr<u32> block = static_cast<u32>(gt_libc_malloc(game, bytes));
    const Ptr<Object_08B9A5C4_middle> middle = copy_words_skipping_null(game, vector->begin, position, block);
    if (middle != 0u) middle->f0 = value->float_bits;
    const Ptr<Object_08B9A5C4_cursor> new_end = copy_words_skipping_null(game, address_of(position->f0), vector->end, address_of(middle->f4));
    func_08B9A584(game, vector->begin, vector->end);
    const Ptr<u32> old_begin = vector->begin;
    if (old_begin != 0u) gt_libc_free(game, old_begin);
    vector->capacity = block + bytes;
    vector->end = new_end;
    vector->begin = block;
}

// One-time initialiser behind the guard byte 0x08D75680: fills in the object of 0x08B9BCB8 and hands it to 0x08B18DFC.
GT_FUNCTION(0x08B9E3B8u, register_static_object_once, Void, (Game &game)) {
    const Ptr<s8> guard = table_static_object_registration_guard;
    {
        GT_FRAME(0x10u);
        if (*guard != 0) {
            return;
        }
        if (static_cast<u32>(cxa_guard_acquire(game, guard)) == 0u) return;
        const u32 field_30 = static_cast<u32>(func_08B9E208(game));
        const Ptr<Object_08B9E3B8_object> object = static_cast<u32>(get_global_list_record(game));
        const u32 field_2C = func_08B9BDE0(game);
        object->f30 = field_30;
        object->f8 = text_08CA0148;
        object->f2C = field_2C;
        const u32 instance = static_cast<u32>(get_global_list_record(game));
        append_to_global_list(game, instance);
    }
    cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
}

// Builds the object a0 from a new 0x20-byte block of default settings (1.0, 0.9, 1000.0, 1.0, 200.0). Returns a0.
GT_FUNCTION(0x08BA23ECu, Class_08CC02D8_create_default_settings_handle, Word, (Game &game, Ptr<Object_08B9BD70> object)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08BA23EC_block> block = static_cast<u32>(operator_new(game, 0x20u));
    func_08BA2360(game);
    block->f0 = 1.0f;
    func_08BA22D4(game);
    block->f4 = 0.9f;
    func_08BA21E4(game);
    block->f8 = 1000.0f;
    func_08BA20F4(game);
    block->fC = 1.0f;
    func_08BA2004(game);
    block->f10 = 0u;
    func_08BA1F14(game);
    block->f14 = 200.0f;
    func_08BA1E24(game);
    block->f18 = 0u;
    block->f1C = 0u;
    object->f0 = 0u;
    object->f4 = 0u;
    object->f8 = 0u;
    func_08B9DC50(game, object, block, 0u);
    object->f8 = 1u;
    return object;
}

// Constructs the eight 0x74-byte records at a0, then the guarded static object 0x08D75DC0 (guard byte 0x08D75640).
GT_FUNCTION(0x08BA3718u, construct_records_and_static_entry, Void, (Game &game, Ptr<Object_08BA3718> records)) {
    const Ptr<s8> guard = table_static_entry_guard;
    {
        GT_FRAME(0x10u);
        for (u32 i = 0u; i < 8u; ++i) {
            func_08BA3678(game);
            func_08BA35D8(game);
            func_08BA34D4(game);
            func_08BA33D0(game);
            func_08BA32CC(game);
            func_08BA31C8(game);
            func_08BA30D8(game);
            func_08BA2FE8(game);
            func_08BA2EF8(game);
            func_08BA2E08(game);
            func_08BA2D18(game);
        }
        if (*guard != 0) {
            return;
        }
        if (static_cast<u32>(cxa_guard_acquire(game, guard)) == 0u) return;
        const Ptr<Object_08B9B1D4> object = &g_08D75DC0;
        Class_08CC0BA8_construct(game, object, text_08CA02E4, 0x3Cu);
        object->f10 = 8u;
        object->method_table = methods_08CC0B80;
        init_eight_record_entry(game);
    }
    cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
}

// Builds the object a0 from a new 0x3F0-byte block of default settings, constructing each member of the block in turn.
// Returns a0.
GT_FUNCTION(0x08BA388Cu, Class_08CC01D0_construct, Word, (Game &game, Ptr<Object_08B9BD70> object)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08BA388C_block> block = static_cast<u32>(operator_new(game, 0x3F0u));
    func_08BA0210(game);
    func_08BA0140(game);
    func_08BA1C34(game);
    func_08BA2360(game);
    block->f4 = 1.0f;
    func_08BA22D4(game);
    block->f8 = 0.9f;
    func_08BA21E4(game);
    block->fC = 1000.0f;
    func_08BA20F4(game);
    block->f10 = 1.0f;
    func_08BA2004(game);
    block->f14 = 0u;
    func_08BA1F14(game);
    block->f18 = 200.0f;
    func_08BA1E24(game);
    block->f1C = 0u;
    func_08BA1BA8(game);
    func_08BA1704(game);
    func_08BA1678(game);
    block->f30 = 100.0f;
    func_08BA1588(game);
    block->f34 = 1000.0f;
    func_08BA1498(game);
    block->f38 = 0u;
    func_08BA1AB8(game);
    construct_records_and_static_entry(game, block + 0x3Cu);
    func_08B9FE44(game);
    func_08BA1964(game);
    block->f3EC = 0u;
    object->f0 = 0u;
    object->f4 = 0u;
    object->f8 = 0u;
    construct_default_settings_handle(game, object, block, 0u);
    object->f8 = 1u;
    return object;
}

} // namespace gt::game

