// Structured rewrites of functions from 08C3EBD8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C3EBD8 {

using namespace gt::game::structured;

namespace {

// True when the function-local static behind `guard` still has to be built: the byte is clear and 0x08B6441C acquired it.
static bool needs_construction_206(Runtime &rt, AllegrexContext &ctx, u32 guard) {
    return u8_at(rt, guard) == 0u && call(rt, ctx, 0x08B6441Cu, {guard}) != 0u;
}

// Fills the 12-byte static {0, link, vtable} and releases its guard.
static void build_static_206(Runtime &rt, AllegrexContext &ctx, u32 object, u32 vtable, u32 link, u32 guard) {
    put(rt, object + 8u, vtable);
    put(rt, object + 4u, link);
    put(rt, object, 0u);
    call(rt, ctx, 0x08B64494u, {guard, link});
}

// The chain of three function-local statics shared by 0x08C44B58 and 0x08C44CD8, each depending on the one before.
static void init_statics_206(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    if (needs_construction_206(rt, ctx, &g_guard_8_is_ready)) {
        if (needs_construction_206(rt, ctx, &g_linked_type_info_is_ready_b)) {
            if (needs_construction_206(rt, ctx, &g_linked_type_info_is_ready_c)) {
                build_static_206(rt, ctx, &g_linked_type_info_leaf, data_08CD7988, data_08D772A8, &g_linked_type_info_is_ready_c);
            }
            put(rt, &g_linked_type_info_node, &g_linked_type_info_leaf);
            call(rt, ctx, 0x08B64494u, {&g_linked_type_info_is_ready_b});
        }
        if (needs_construction_206(rt, ctx, &g_linked_type_info_is_ready_a)) {
            build_static_206(rt, ctx, &g_08D772AC, data_08CD7988, &g_linked_type_info_node, &g_linked_type_info_is_ready_a);
        }
        put(rt, &g_linked_type_info_node_3, &g_08D772AC);
        call(rt, ctx, 0x08B64494u, {&g_guard_8_is_ready});
    }
    if (needs_construction_206(rt, ctx, &g_guard_7_is_ready)) {
        build_static_206(rt, ctx, &g_linked_type_info_leaf_3, data_08CD7994, &g_linked_type_info_node_3, &g_guard_7_is_ready);
    }
    give(ctx, &g_linked_type_info_leaf_3);
}

// Copies one 0x54-byte vector element, word by word.
static void copy_element_206(Runtime &rt, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0x54u; offset += 4u) put(rt, to + offset, word(rt, from + offset));
}

// The float sort key of record `index` in a table of 240-byte records: the `column`-th float from +0x98.
static float record_key_206(Runtime &rt, u32 records, s32 index, u32 column) {
    return float_at(rt, records + static_cast<u32>(index) * 240u + column * 4u + 0x98u);
}

} // namespace

} // namespace st_08C3EBD8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C3EBD8;

// Inserts the 8-byte element *value before `position` in the vector {begin, end, capacity end} of 8-byte elements,
// doubling the storage when it is full.
GT_FUNCTION(0x08C3EBD8u, insert_eight_byte_element, Word, (Game &game, Ptr<Object_08AF10C4> vector, Ptr<Object_08C3EB40_1> position, Ptr<Object_08C3EBD8_2> value)) {
    GT_FRAME(0x30u);
    Ptr<Object_08C3EB40_1> end = pointer_cast<Object_08C3EB40_1>(vector->end);
    if (end != vector->capacity) {
        if (end != 0u) {
            const u32 high = word(game, end - 4u);
            const u32 low = word(game, end - 8u);
            end->weight = high;
            end->f0 = low;
            end = pointer_cast<Object_08C3EB40_1>(vector->end);
        }
        u32 to = end - 8u;
        u32 result = to - position;
        vector->end = end + 8u;
        const s32 moves = signed_of(to - position) >> 3;
        const u32 first_word = value->f0;
        const u32 second_word = value->weight;
        u32 from = to;
        for (s32 i = 0; i < moves; ++i) {
            from -= 8u;
            const u32 low = Ptr<Object_08C3EBD8_from>(from)->f0;
            const u32 high = Ptr<Object_08C3EBD8_from>(from)->f4;
            Ptr<Object_08C3EBD8_from>(to)->f0 = low;
            Ptr<Object_08C3EBD8_from>(to)->f4 = high;
            to -= 8u;
            result = low;
        }
        position->f0 = first_word;
        position->weight = second_word;
        return result;
    }
    const Ptr<Object_08BD319C> begin = pointer_cast<Object_08BD319C>(vector->begin);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 3);
    if (size == 0x1FFFFFFFu) throw_length_error(game, text_08CB4A90);
    u32 bytes = 8u;
    if (size != 0u) {
        const u32 doubled = size * 2u;
        bytes = doubled < size ? 0xFFFFFFF8u : doubled * 8u;
    }
    Ptr<Object_08BD319C> block = 0u;
    Ptr<Object_08BD319C> old_begin = begin;
    if (bytes != 0u) {
        block = static_cast<u32>(gt_libc_malloc(game, bytes));
        old_begin = pointer_cast<Object_08BD319C>(vector->begin);
    }
    const Ptr<Object_08C3EBD8_slot> slot = copy_eight_byte_elements(game, old_begin, position, block);
    if (slot != 0u) {
        const u32 high = value->weight;
        const u32 low = value->f0;
        slot->high = high;
        slot->low = low;
    }
    const Ptr<Object_08C3EB40_1> new_end = copy_eight_byte_elements(game, pointer_cast<Object_08BD319C>(position), pointer_cast<Object_08C3EB40_1>(vector->end),
        address_of(slot->f8));
    func_08BD319C(game, pointer_cast<Object_08BD319C>(vector->begin), vector->end);
    const Ptr<Object_08BD319C> stale = pointer_cast<Object_08BD319C>(vector->begin);
    if (stale != 0u) gt_libc_free(game, stale);
    vector->capacity = block + bytes;
    vector->end = pointer_cast<Object_08C3E840_1>(new_end);
    vector->begin = pointer_cast<Object_08C3E8DC>(block);
    return block + bytes;
}

// Lower bound of the string *key in the sorted range [first, end) of pointers to records that start with a name pointer.
// The fourth argument is only kept in the frame.
GT_FUNCTION(0x08C40A80u, lower_bound_by_name, Word, (Game &game, Ptr<Object_08C40A80> first, Ptr<u32> end, Ptr<Object_08C40A80_2> key_address, u32 flag)) {
    s32 count = signed_of(end - first) >> 2;
    GT_FRAME(0x30u);
    GT_LOCAL(u8, local_0, 0u);
    local_0 = flag;
    if (count > 0) {
        const Ptr<u8> key = key_address->key;
        do {
            const s32 half = count >> 1;
            const u32 middle = first + static_cast<u32>(half) * 4u;
            const Ptr<Object_08C40A80_record> record = word(game, middle);
            const s32 order = signed_of(gt_libc_strcmp(game, record->f0, key));
            const s32 rest = count - half;
            count = half;
            if (order < 0) {
                first = middle + 4u;
                count = rest - 1;
            }
        } while (count > 0);
    }
    return first;
}

// Equal range of the string *key in the sorted 8-byte entries [first, end) (name pointer first): returns the lower bound
// (v0) and the upper bound (v1). The fourth argument is only kept in the frame.
GT_FUNCTION(0x08C42424u, find_string_equal_range, DoubleWord, (Game &game, Ptr<Object_08C42398> first, Ptr<Object_08C4230C_1> end, Ptr<Object_08C4230C_2> key_address, u32 flag)) {
    s32 count = signed_of(end - first) >> 3;
    GT_FRAME(0x50u);
    GT_LOCAL(u8, local_10, 0x10u);
    local_10 = flag;
    if (count > 0) {
        const Ptr<u8> key = key_address->key;
        do {
            const s32 half = count >> 1;
            const u32 middle = first + static_cast<u32>(half) * 8u;
            const Ptr<u8> name = word(game, middle);
            if (signed_of(gt_libc_strcmp(game, name, key)) < 0) {
                first = middle + 8u;
                count = count - half - 1;
            } else if (signed_of(gt_libc_strcmp(game, key, name)) < 0) {
                count = half;
            } else {
                const u32 lower = find_lower_bound_of_string_records(game, first, middle, key_address, name);
                const u32 upper = find_upper_bound_by_string_3(game, middle + 8u, address_of(first->string_entries[count]), key_address, lower);
                return pair(lower, upper);
            }
        } while (count > 0);
    }
    return pair(first, first);
}

// Insertion sort of the s16 record indices in [first, end) by ascending float key; `order` is {key column, pointer to the
// record table pointer}.
GT_FUNCTION(0x08C49038u, insertion_sort_indices_by_key, Void, (Game &game, Ptr<Object_08C49038> first, Ptr<Object_08C46E38_1> end, Ptr<Object_08C49038_2> order)) {
    GT_FRAME(0x40u);
    const u32 column = order->column;
    const Ptr<Object_08C49038_table> table = order->table;
    if (end == first || first + 2u == end) return;
    Ptr<Object_08C49038_cursor> cursor = address_of(first->cursor);
    do {
        const s32 index = s16(cursor->index[0u]);
        const s32 front = first->front_key[0u];
        const u32 records = table->records;
        const float key = record_key_206(game, records, index, column);
        const float front_key = record_key_206(game, records, front, column);
        const u32 bytes = (cursor - first) & ~1u;
        const Ptr<Object_08C49038_cursor> next = cursor + 2u;
        if (key < front_key) {
            cursor = next;
            gt_libc_memmove(game, next - bytes, pointer_cast<u8>(first), bytes);
            first->front_key[0u] = static_cast<u32>(index);
        } else {
            const Ptr<u16> hole = address_of(cursor->index[0u]);
            ++cursor;
            put(game, frame.at(0u), column);
            put(game, frame.at(4u), table);
            insert_index_sorted_by_key(game, hole, static_cast<u32>(index), frame.at(0u));
        }
    } while (end != cursor);
}

// Sifts the s16 record index `value` up the max-heap at `first`, from `hole` towards `top`; `order` (fifth argument) is
// {key column, pointer to the record table pointer}.
GT_FUNCTION(0x08C4929Cu, push_heap_index, Void, (Game &game, Ptr<s16> first, s32 hole, s32 top, u32 value_word, Ptr<Object_08C4929C_4> order)) {
    const s32 value = static_cast<s16>(value_word);
    s32 parent = signed_of(static_cast<u32>(hole) - 1u) / 2;
    const u32 column = order->f0;
    const Ptr<Object_08C4929C_table> table = order->table;
    if (!(top < hole)) {
        first[hole] = static_cast<u32>(value);
        return;
    }
    do {
        const s32 element = first[parent];
        const u32 records = table->records;
        const float parent_key = record_key_206(game, records, element, column);
        const float value_key = record_key_206(game, records, value, column);
        const s32 grandparent = signed_of(static_cast<u32>(parent) - 1u) / 2;
        if (value_key <= parent_key) {
            first[hole] = static_cast<u32>(value);
            return;
        }
        first[hole] = static_cast<u32>(element);
        hole = parent;
        parent = grandparent;
    } while (top < hole);
    first[hole] = static_cast<u32>(value);
}

} // namespace gt::game

