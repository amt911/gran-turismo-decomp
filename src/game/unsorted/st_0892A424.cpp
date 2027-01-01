// Structured rewrites of functions from 0892A424 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088A.hpp"
#include "gt/types/0892.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Sets up an object: word +0 cleared, the member at +4 built by 0x0892A414, then tail call to 0x0892A3E4 with the member at +0x10.
static void init_two_members_334(Game &game, u32 object) {
    {
        GT_FRAME(0x10u);
        put(game, object, 0u);
        func_0892A414(game, object + 4u);
    }
    func_0892A3E4(game, object + 0x10u);
}

// Constructor of the object in a0: word +0 cleared, then its members at +4 and +0x10 are set up.
GT_FUNCTION(0x0892A424u, construct_record_prototype, Void, (Game &game, Ptr<Object_0892A424> object)) {
    init_two_members_334(game, object);
}

// Constructor of the object in a0: word +0 cleared, then its members at +4 and +0x10 are set up.
GT_FUNCTION(0x0892A5B4u, func_0892A5B4, Void, (Game &game, Ptr<Object_0892A424> object)) {
    init_two_members_334(game, object);
}

// a0 = range {begin, end} of byte pairs (key, id), a1 = lookup source, a2 = destination: for every pair, what 0x08B21410
// finds for the id is stored under the key with 0x0892AB78.
GT_FUNCTION(0x0892AD90u, apply_changes_from_pairs, Void, (Game &game, Ptr<Object_0892AD90> range, u32 source, Ptr<Object_0892A7F0_3> destination)) {
    GT_FRAME(0x20u);
    Ptr<Object_0892AD90_cursor> cursor = range->begin;
    u32 end = range->end;
    while (cursor != end) {
        const u32 id = cursor->id;
        const u32 key = cursor->key;
        const u32 value = is_bit_set_2(game, source, id);
        apply_selected_change(game, destination, key, value);
        end = range->end;
        ++cursor;
    }
}

// a0 = range {begin, end} of 2-byte entries, a1 = lookup source: returns the answer for id 0x35, with bit 3 for id 0x38,
// bit 1 if an entry of type 6 finds id 0x36 and bit 2 if an entry of type 0xB finds id 0x39.
GT_FUNCTION(0x0892B0A0u, collect_bit_flags, Word, (Game &game, Ptr<Object_0892B0A0> range, u32 source)) {
    GT_FRAME(0x20u);
    u32 flags = is_bit_set_2(game, source, 0x35u);
    const u32 extra = is_bit_set_2(game, source, 0x38u);
    Ptr<Object_0892B0A0_cursor> cursor = range->begin;
    u32 end = range->end;
    if (extra != 0u) flags |= 0x8u;
    while (end != cursor) {
        const u32 type = cursor->command;
        if (type == 6u) {
            const u32 found = is_bit_set_2(game, source, 0x36u);
            end = range->end;
            if (found != 0u) flags |= 0x2u;
        } else if (type == 0xBu) {
            const u32 found = is_bit_set_2(game, source, 0x39u);
            end = range->end;
            if (found != 0u) flags |= 0x4u;
        }
        ++cursor;
    }
    return flags;
}

// a0 = object, a1 = value, a2 = input record: reacts to the newly set button bits (record +0x24) and, when the repeat
// count (record +0x34, plus bit 7, minus bit 8) is not zero, ends in 0x0892B558(value, 0x0892B7E0(object), count).
GT_FUNCTION(0x0892B7E8u, handle_button_input, Void, (Game &game, Ptr<Object_0892B758> object, Ptr<Object_0892991C> value, Ptr<Object_0892991C> input)) {
    u32 kind;
    u32 count;
    {
        GT_FRAME(0x20u);
        const u32 previous = object->previous_input;
        const u32 held = input->held;
        const u32 pressed = held & ~previous;
        const u32 toggle = bit_field(pressed, 4u, 1u);
        object->pressed_bit5 = bit_field(pressed, 5u, 1u);
        object->pressed_bit6 = bit_field(pressed, 6u, 1u);
        object->previous_input = held;
        object->toggle_flag = toggle;
        if (toggle != 0u) advance_cursor(game, object, 0xFFFFFFFFu);
        if (object->pressed_bit5 != 0u) advance_cursor(game, object, 1u);
        if (object->pressed_bit6 != 0u) func_0892B7D0(game, object);
        count = input->count + bit_field(pressed, 7u, 1u) - bit_field(pressed, 8u, 1u);
        const bool moved = count != 0u;
        object->moved = moved ? 1u : 0u;
        if (func_0892B768(game, object) == 0u || !moved) return;
        kind = func_0892B7E0(game, object);
    }
    fill_record_bytes(game, value, kind, count);
}

// a0 = object, value = count (signed byte): stores the count at +0, allocates blocks of count * 576 bytes (+4, +8) and of
// count bytes (+0xC, +0x10) with 0x08B6461C, and fills the two byte blocks with 0xFF.
GT_FUNCTION(0x0892BF7Cu, allocate_counted_buffers, Void, (Game &game, Ptr<Object_088A3710_1> object, u32 value)) {
    const s32 count = static_cast<s8>(value);
    GT_FRAME(0x10u);
    object->count = static_cast<u32>(count);
    u32 block = static_cast<u32>(operator_new_array(game, static_cast<u32>(count) * 576u));
    s32 stored = object->count;
    object->f4 = block;
    block = static_cast<u32>(operator_new_array(game, static_cast<u32>(stored) * 576u));
    stored = object->count;
    object->f8 = block;
    block = static_cast<u32>(operator_new_array(game, static_cast<u32>(stored)));
    stored = object->count;
    object->fC = block;
    block = static_cast<u32>(operator_new_array(game, static_cast<u32>(stored)));
    stored = object->count;
    object->f10 = block;
    if (stored <= 0) return;
    s32 index = 0;
    do {
        object->fC[index] = 0xFFu;
        object->f10[index] = 0xFFu;
        ++index;
    } while (index < object->count);
}

// a0 = table, a1 = key: counts the entries whose value (from their 64-bit id) equals the key, stopping at the first
// larger one (unsigned).
GT_FUNCTION(0x0892F8A4u, count_entries_with_rank, Word, (Game &game, Ptr<Object_0892C4B8_1> table, u32 key)) {
    GT_FRAME(0x20u);
    u32 matches = 0u;
    const s32 total = signed_of(func_0892F868(game, table));
    if (total > 0) {
        s32 index = 0;
        do {
            const u64 id = func_0892F878(game, table, static_cast<u32>(index));
            const u32 database = SpecDB_instance(game);
            const u32 value = func_0893656C(game, database, 0u, static_cast<u32>(id), static_cast<u32>(id >> 32));
            if (value == key) {
                ++matches;
            } else if (key < value) {
                break;
            }
            ++index;
        } while (index != total);
    }
    return matches;
}

// a0, a1 = the low and high words of a 64-bit id: asks 0x08936578 of the object from 0x089363FC about it. Leaves 0x28 in v1.
GT_FUNCTION(0x08930244u, query_database_by_id, DoubleWord, (Game &game, u32 id_low, u32 id_high)) {
    GT_FRAME(0x10u);
    const u32 database = SpecDB_instance(game);
    const u32 answer = func_08936578(game, database, 0u, id_low, id_high);
    return pair(answer, 0x28u);
}

// Forwards (a0, a1, a2) to 0x089310A0 with the code 0x23 in front.
GT_FUNCTION(0x0893116Cu, func_0893116C, Word, (Game &game, u32 first, u32 second, u32 third)) {
    return copy_table_string(game, 0x23u, first, second, third);
}

// Forwards (a0, a1, a2) to 0x089310A0 with the code 0x26 in front.
GT_FUNCTION(0x08931184u, func_08931184, Word, (Game &game, u32 first, u32 second, u32 third)) {
    return copy_table_string(game, 0x26u, first, second, third);
}

// Forwards (a0, a1, a2) to 0x089310A0 with the code 0x22 in front.
GT_FUNCTION(0x089311B4u, func_089311B4, Word, (Game &game, u32 first, u32 second, u32 third)) {
    return copy_table_string(game, 0x22u, first, second, third);
}

} // namespace gt::game
