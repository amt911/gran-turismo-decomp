// Structured rewrites of functions from 08936268 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CF2.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/0883.hpp"
#include "gt/types/0893.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08936268 {

using namespace gt::game::structured;

namespace {

// Copies `count` words from `from` to `to`, lowest address first.
static void copy_words_755(Game &game, u32 from, u32 to, u32 count) {
    for (u32 i = 0u; i < count; ++i) put(game, to + i * 4u, word(game, from + i * 4u));
}

} // namespace

} // namespace st_08936268
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08936268;

// Forwards the signed byte at object+0x10 to 0x08936238 with the object, unless the byte is -1 (then answers 0).
GT_FUNCTION(0x08936268u, get_selected_color_name, Word, (Game &game, Ptr<Object_08936238> object)) {
    const s32 value = object->color_name;
    if (value == -1) return 0u;
    return get_entry_fourth_string(game, object, static_cast<u32>(value));
}

// Calls virtual +4 of the object held in the global at 0x08CF298C (when there is one) and clears that global.
GT_FUNCTION(0x089363BCu, destroy_global_object, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_089363BC_global> global = pointer_cast<Object_089363BC_global>(&g_specdb_instance);
    const Ptr<Object_0883A3D4_result> object = global->f0;
    Ptr<Object_0883A3D4_result> result = object;
    if (object != 0u) {
        const Ptr<Object_089363BC_vtable> vtable = object->method_table;
        low_word_before(game, vtable);
        result = call_address(game, vtable->destroy_method, {object}).v0;
    }
    global->f0 = 0u;
    return result;
}

// Passes entry `index` (from_656C) of the pointer table at owner+0x8C to 0x08938018, or answers 0 when the entry is null.
GT_FUNCTION(0x0893651Cu, find_string_in_table, Word, (Game &game, Ptr<Object_089364AC> owner, u32 key, u32 from_656C)) {
    const Ptr<Object_08937DE8> object = owner->first_table[from_656C];
    if (object == 0u) return 0u;
    return find_string_by_key(game, object, key);
}

// Calls 0x08938CB4(entry `index` (a2) of the table at owner+0x13C, key, destination), or answers 0 when the entry is null.
GT_FUNCTION(0x08936544u, load_resource_from_indexed_table, Word, (Game &game, Ptr<Object_089364AC> owner, u32 key, u32 index, Ptr<Object_0880D054_2> destination)) {
    const Ptr<Object_089382B0> object = owner->second_table[index];
    if (object == 0u) {
        return 0u;
    }
    return load_resource_by_key(game, object, key, destination);
}

// 1 when entry `index` (a2, below 0x2C) of the table at owner+0x13C is set and 0x08938684 on it does not return -1, else 0.
GT_FUNCTION(0x08936894u, has_key_in_table, Word, (Game &game, Ptr<Object_089364AC> owner, u32 key, u32 index)) {
    GT_FRAME(0x10u);
    if (index < 0x2Cu) {
        const Ptr<Object_089382B0> object = owner->second_table[index];
        if (object != 0u) {
            const u32 found = find_index_by_key(game, object, key);
            return found + 1u != 0u ? 1u : 0u;
        }
    }
    return 0u;
}

// Loads the 15-word header of attribute into `object`: block at +4, its word +0x10 at +8. For a 'BDTG' block it also sets up the object
// and returns object+8, otherwise -1.
GT_FUNCTION(0x08938BECu, load_gtdb_record, Word, (Game &game, Ptr<Object_089382B0> object, u32 attribute)) {
    GT_FRAME(0x90u);
    request_file_record(game, frame.at(0x40u), attribute);
    copy_words_755(game, frame.at(0x40u), frame.at(0u), 15u);
    const Ptr<Object_08938AA4_1> block = word(game, frame.at(0x20u));
    const Ptr<Object_08938B0C_3> field_10 = word(game, frame.at(0x10u));
    object->f4 = block;
    object->records = field_10;
    if (block->magic != 0x42445447u) {
        return 0xFFFFFFFFu;
    }
    set_data_pointers(game, object, block);
    const Ptr<Object_08938AA4_1> header = object->f4;
    allocate_entry_buffer(game, address_of(object->f28), header->data_size, 3u);
    return object->records;
}

// Fills the 15-word structure at `output` (a0) with what 0x08B10204 builds from attribute, and returns `output`.
GT_FUNCTION(0x08938DC8u, request_file_record, Void, (Game &game, u32 output, u32 attribute)) {
    GT_FRAME(0x50u);
    request_file_with_zero_pair_2(game, frame.at(0u), attribute, 1u);
    copy_words_755(game, frame.at(0u), output, 15u);
}

// Reads a 15-word record of the list owner (a1) with 0x08B0EC60; when its word +0x14 is 0 and `limit` (a3) is not below
// its word +0x10, calls 0x08B10170 for `output` (a2) and returns `output`, else 0.
GT_FUNCTION(0x08939044u, load_file_if_fits, Word, (Game &game, u32, u32 owner, u32 output, u32 limit)) {
    GT_FRAME(0x120u);
    GT_LOCAL(Object_08B10170, local_C0, 0xC0u);
    get_file_status(game, frame.at(0x80u), owner);
    copy_words_755(game, frame.at(0x80u), frame.at(0u), 15u);
    if (word(game, frame.at(0x14u)) != 0u || limit < word(game, frame.at(0x10u))) {
        return 0u;
    }
    build_file_record_with_empty_ranges(game, &local_C0, owner, output, limit, 1u);
    copy_words_755(game, address_of(local_C0), frame.at(0x40u), 15u);
    return output;
}

// Reads a 15-word record of a1; when its first word is 0, clears object+0x1C, calls 0x08B7BB6C(object+0x20, a1) and
// returns 1, else 0.
GT_FUNCTION(0x089395C0u, set_path_if_status_ok, Word, (Game &game, Ptr<Object_089395C0> object, u32 source)) {
    GT_FRAME(0xE0u);
    reset_fields_and_records(game, frame.at(0x40u));
    get_file_status(game, frame.at(0x80u), source);
    copy_words_755(game, frame.at(0x80u), frame.at(0u), 15u);
    copy_words_755(game, frame.at(0u), frame.at(0x40u), 15u);
    if (word(game, frame.at(0x40u)) != 0u) {
        return 0u;
    }
    object->f1C = 0u;
    libc_strcpy(game, object + 0x20u, source);
    return 1u;
}

// Address of element `index` (a1): the base at object+0x18, plus 8, plus index times the element size at (object+4)+0x18.
GT_FUNCTION(0x089396D8u, get_reader_element_address, Word, (Game &game, Ptr<Object_089382B0> object, u32 index)) {
    const Ptr<Object_08938AA4_1> info = object->f4;
    const Ptr<Object_089382B0_row> base = object->rows;
    return word(game, info + 0x18u) * index + 8u + base;
}

// Sets the section pointers of a view (a0) from the data at view+4: entries (8 bytes each when data+8 is 1, else 16, count at
// data+0x14), then the areas after them; returns the last one.
GT_FUNCTION(0x08939AE8u, set_section_pointers, Void, (Game &game, Ptr<Object_08938E50> view)) {
    const Ptr<Object_08938F18_member> data = view->f4;
    const Ptr<Object_08938EF0_answer> entries = address_of(data->entries);
    view->entries = entries;
    // Read again for every pointer: the stores to the view come in between.
    const auto entries_end = [&] {
        const u32 size = data->f8 == 1u ? 8u : 16u;
        return entries + data->entry_index * size;
    };
    view->entries_end = entries_end();
    view->f10 = entries_end() + 8u;
    view->f14 = entries_end() + 0x208u;
    const Ptr<u32> end = entries_end();
    const u32 last = end + *end;
    view->last = last;
}

// Increments the counter whose address 0x0893A104 returns, saturating at 0x7FFFFFFF.
GT_FUNCTION(0x0893A13Cu, increment_entry_counter, Void, (Game &game, Ptr<Object_08939F4C> table, u32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0893A13C_counter> counter = get_element_at_offset_four(game, table, index);
    const u32 value = counter->count;
    if (value != 0x7FFFFFFFu) counter->count = value + 1u;
}

} // namespace gt::game
