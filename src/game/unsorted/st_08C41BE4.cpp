// Structured rewrites of functions from 08C41BE4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08CD9.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C41BE4 {

using namespace gt::game::structured;

namespace {

// The text of the 0x10-byte element at `dest` becomes a copy of the one at `source` ({bytes +0, length +4}); whatever `dest`
// held is not freed. Returns the length.
static u32 assign_text_447(Runtime &rt, AllegrexContext &ctx, u32 dest, u32 source) {
    const u32 length = word(rt, source + 4u);
    put(rt, dest, 0u);
    put(rt, dest + 4u, length);
    if (signed_of(length) > 0) {
        put(rt, dest, call(rt, ctx, 0x08B6461Cu, {length}));
        for (s32 i = 0; i < s32_at(rt, dest + 4u); ++i) put8(rt, word(rt, dest) + i, u8_at(rt, word(rt, source) + i));
    }
    return length;
}
// The two flag bytes (+8, +9) and the word (+0xC) of such an element.
static void copy_fields_447(Runtime &rt, u32 dest, u32 source) {
    const u32 value = word(rt, source + 0xCu);
    const u32 first_flag = u8_at(rt, source + 8u);
    const u32 second_flag = u8_at(rt, source + 9u);
    put(rt, dest + 0xCu, value);
    put8(rt, dest + 8u, first_flag);
    put8(rt, dest + 9u, second_flag);
}
// Drops the counted string whose characters are at `text` (its header is 0xC before them), unless it is the shared empty one.
static void release_text_447(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    give(ctx, text);
    const u32 header = text - 0xCu;
    if (header == &g_empty_string_rep) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08C74884u, {header, scratch});
}

} // namespace

} // namespace st_08C41BE4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C41BE4;

// Runs 0x08C4130C(object), then for each of the `count` words of *array calls 0x08C412A4(object, slot) and
// 0x08AF98C0(word, object). Does nothing more when *array is null.
GT_FUNCTION(0x08C41BE4u, advance_and_process_pointed_words, Void, (Game &game, Ptr<Object_08AF7460_1> object, Ptr<Object_08C4130C_1> array, u32 count)) {
    GT_FRAME(0x20u);
    advance_array_base_in_range(game, object, array);
    if (array->f0 == 0u) return;
    for (u32 i = 0u; i != count; ++i) {
        func_08C412A4(game, object, address_of(array->f0[i]));
        const u32 element = array->f0[i];
        func_08AF98C0(game, element, object);
    }
}

// Returns the static object at 0x08D7728C, building it (and registering it with 0x08B64494) the first time its guard allows.
GT_FUNCTION(0x08C44884u, func_08C44884, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<s8> guard = pointer_cast<s8>(&g_guard_11_is_ready);
    const Ptr<Object_08C44884_result> object = &g_shared_result_object;
    if (*guard == 0 && static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
        object->f8 = data_08CD7988;
        object->f4 = data_08D77298;
        object->f0 = 0u;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
    }
    return object;
}

// Erases the 16-bit item at `at` from the array whose end pointer is array+4, moving the items after it down. Returns `at`.
GT_FUNCTION(0x08C46DDCu, erase_halfword_at, Void, (Game &game, Ptr<Object_089AFA10_2> value, Ptr<Object_08C46DDC_1> erase_position)) {
    const Ptr<Object_089AFA10_2> array = value;
    const Ptr<Object_08C46DDC_1> at = erase_position;
    GT_FRAME(0x10u);
    const Ptr<u8> next = address_of(at->f2);
    Ptr<Object_08C46F94_1> end = array->end;
    if (next != end) {
        gt_libc_memmove(game, address_of(at->f0), next, end - next);
        end = array->end;
    }
    array->end = end - 2u;
}

// Sorts the 16-bit values [first, last) with the two-word comparator: 0x08C49038 sorts up to the first 16, then
// 0x08C48FC4 inserts each of the others.
GT_FUNCTION(0x08C49140u, final_insertion_sort_indices, Void, (Game &game, Ptr<Object_08C49038> first, Ptr<Object_08C46E38_1> last, Ptr<Object_08C49140_2> comparator)) {
    GT_FRAME(0x20u);
    const bool short_range = (signed_of(last - first) >> 1) < 0x11;
    const u32 comparator_second = comparator->f4;
    const u32 comparator_first = comparator->f0;
    put(game, frame.at(0xCu), comparator_second);
    put(game, frame.at(8u), comparator_first);
    if (short_range) {
        insertion_sort_indices_by_key(game, first, last, frame.at(8u));
        return;
    }
    u32 cursor = first + 0x20u;
    insertion_sort_indices_by_key(game, first, cursor, frame.at(8u));
    const u32 second_again = word(game, frame.at(0xCu));
    put(game, frame.at(0u), comparator_first);
    put(game, frame.at(4u), second_again);
    while (cursor != last) {
        const Ptr<Object_08C46E38_1> current = cursor;
        cursor += 2u;
        insert_index_sorted_by_key(game, pointer_cast<u16>(current), static_cast<u32>(s16_at(game, current)), frame.at(0u));
    }
}

// Fills `count` consecutive 0x18-byte records starting at `dest` with a copy of the one at `source`; a null slot is skipped.
GT_FUNCTION(0x08C4AEACu, fill_24_byte_records, Void, (Game &game, u32 slot, u32 value, Ptr<u32> copy)) {
    const u32 count = value;
    const Ptr<u32> source = copy;
    for (u32 done = 0u; done != count; ++done, slot += 0x18u) {
        if (slot == 0u) continue;
        u32 words[6];
        for (u32 i = 0u; i < 6u; ++i) words[i] = source[i];
        for (u32 i = 0u; i < 6u; ++i) put(game, slot + 4u * i, words[i]);
    }
}

// Erases [dest, source) from the array of 16-bit pairs whose end pointer is array+4: copies the pairs from `source` down to
// `dest`, calls 0x08C4B164 on what is left over and moves the end back. Returns `dest`.
GT_FUNCTION(0x08C4B174u, erase_halfword_pairs, Void, (Game &game, Ptr<Object_089E8408_current> array, Ptr<Object_08C4B164> dest, Ptr<Object_08C4B014> source)) {
    GT_FRAME(0x20u);
    const s32 pairs = signed_of(array->f0[1u] - source) >> 2;
    Ptr<Object_08C4B164> out = dest;
    Ptr<Object_08C4B014> in = source;
    for (s32 i = 0; i < pairs; ++i, ++in, ++out) {
        const u32 first_half = in->first_half;
        const u32 second_half = in->second_half;
        out->first_half = first_half;
        out->second_half = second_half;
    }
    func_08C4B164(game, out, array->f0[1u]);
    const Ptr<Object_08C4B014> end = array->f0[1u];
    array->f0[1u] = end - ((source - dest) & ~3u);
}

// Destroys the tree from `node` on: for each node along +8, the subtree at +0xC is destroyed, the strings at +0x14 and +0x10
// are released and the node goes to 0x08B64654.
GT_FUNCTION(0x08C4E874u, destroy_string_tree_subtree, Void, (Game &game, Ptr<Object_08C4E874> allocator, Ptr<Object_08C4E874_1> node)) {
    GT_FRAME(0x30u);
    while (node != 0u) {
        destroy_string_tree_subtree(game, allocator, node->child);
        const Ptr<Object_08C4E874_1> next = node->next;
        release_text_447(game.rt, game.ctx, node->f14, frame.at(1u));
        release_text_447(game.rt, game.ctx, node->first_text_id, frame.at(0u));
        operator_delete(game, node);
        node = next;
    }
}

// Destructor of the object (vtable 0x08CD93D8): 0x08C4F124 clears its contents (+8, +0xC), the block at +8 is freed, the
// vtable becomes the base's (0x08CD9428) and the object goes to 0x08B64654.
GT_FUNCTION(0x08C4F1B4u, Class_08CD93D8_destroy_and_free, Void, (Game &game, Ptr<Object_08C4F1B4> object)) {
    GT_FRAME(0x20u);
    const u32 block = word(game, object + 8u);
    const u32 field_0c = object->f8.f4;
    object->method_table = pointer_cast<Object_08C4F1B4_0>(methods_08CD93D8);
    func_08C4F124(game, block, field_0c);
    const u32 left = word(game, object + 8u);
    if (left != 0u) gt_libc_free(game, left);
    object->method_table = pointer_cast<Object_08C4F1B4_0>(methods_08CD9428);
    operator_delete(game, object);
}

// Inserts a copy of `source` before `position` in the vector (begin, end, capacity) of 0x10-byte elements
// {text bytes +0, length +4, flags +8 / +9, word +0xC}; a full vector moves to a block of twice the elements.
GT_FUNCTION(0x08C5086Cu, insert_text_record, Void, (Game &game, Ptr<Object_08C5086C> header, Ptr<Object_08C5086C_1> insert_position, Ptr<Object_08C5086C_2> source_element)) {
    const Ptr<Object_08C5086C> vector = header;
    const Ptr<Object_08C5086C_1> position = insert_position;
    const Ptr<Object_08C5086C_2> source = source_element;
    GT_FRAME(0x40u);
    Ptr<Object_08C50744_1> end = vector->end;
    if (end == vector->capacity) {
        const u32 elements = static_cast<u32>(signed_of(end - vector->begin) >> 4);
        if (elements == 0x0FFFFFFFu) throw_length_error(game, text_08CB5550);
        u32 size = 0x10u;
        if (elements != 0u) {
            const u32 doubled = elements * 2u;
            size = doubled < elements ? 0xFFFFFFF0u : doubled * 0x10u;
        }
        const Ptr<Object_08C50744> block = static_cast<u32>(gt_libc_malloc(game, size));
        const Ptr<Object_08C5086C_inserted> inserted = uninitialized_copy_records_2(game, vector->begin, position, block);
        if (inserted != 0u) {
            inserted->f4 = 0u;
            assign_text_447(game.rt, game.ctx, inserted, source);
            copy_fields_447(game, inserted, source);
        }
        const u32 new_end =
            uninitialized_copy_records_2(game, pointer_cast<Object_08C50744>(position), vector->end, address_of(inserted->f10));
        delete_record_arrays(game, vector->begin, vector->end);
        const Ptr<Object_08C50744> old_block = vector->begin;
        if (old_block != 0u) gt_libc_free(game, old_block);
        vector->capacity = block + size;
        vector->end = new_end;
        vector->begin = block;
        return;
    }

    // Room left: the last element is duplicated past the end.
    if (end != 0u) {
        const u32 last = end - 0x10u;
        end->f4 = 0u;
        assign_text_447(game.rt, game.ctx, end, last);
        copy_fields_447(game, end, last);
        end = vector->end;
    }
    ++end;
    vector->end = end;

    // `source` may be one of the elements about to move, so it is copied aside first.
    const u32 copy = frame.at(4u);
    if (signed_of(assign_text_447(game.rt, game.ctx, copy, source)) > 0) end = vector->end;
    const u32 first_flag = source->f8;
    const u32 value = source->fC;
    const u32 second_flag = source->f9;
    const s32 moves = signed_of(end - 0x20u - position) >> 4;
    put8(game, copy + 8u, first_flag);
    put8(game, copy + 9u, second_flag);
    put(game, copy + 0xCu, value);

    if (moves > 0) {
        u32 target = end - 0x20u;
        for (s32 done = 0; done != moves; ++done, target -= 0x10u) {
            const u32 from = target - 0x10u;
            const u32 old_text = Ptr<Object_08C5086C_target>(target)->f0;
            if (old_text != 0u) operator_delete_array(game, old_text);
            assign_text_447(game.rt, game.ctx, target, from);
            copy_fields_447(game, target, from);
        }
    }

    if (position != copy) {
        const u32 old_text = position->old_text;
        if (old_text != 0u) operator_delete_array(game, old_text);
        assign_text_447(game.rt, game.ctx, position, copy);
    }
    const u32 copy_first_flag = u8_at(game, copy + 8u);
    const u32 copy_value = word(game, copy + 0xCu);
    const u32 copy_text = word(game, copy);
    position->f8 = copy_first_flag;
    const u32 copy_second_flag = u8_at(game, copy + 9u);
    position->spare_value = copy_value;
    position->f9 = copy_second_flag;
    if (copy_text != 0u) operator_delete_array(game, copy_text);
}

// Destructor, the same as 0x08C4F1B4: clears the contents, frees the block at +8, sets the base vtable and hands the object
// to 0x08B64654.
GT_FUNCTION(0x08C50E40u, Class_08CDA938_destroy_and_free, Void, (Game &game, Ptr<Object_08C50E40> object)) {
    GT_FRAME(0x20u);
    const u32 block = object->block.f0;
    const Ptr<Object_08C4F48C_1> field_0c = pointer_cast<Object_08C4F48C_1>(object->block.f4);
    object->method_table = pointer_cast<Object_08C50E40_0>(methods_08CD93D8);
    func_08C4F124(game, block, field_0c);
    const u32 left = object->block.f0;
    if (left != 0u) gt_libc_free(game, left);
    object->method_table = pointer_cast<Object_08C50E40_0>(methods_08CD9428);
    operator_delete(game, object);
}

} // namespace gt::game

