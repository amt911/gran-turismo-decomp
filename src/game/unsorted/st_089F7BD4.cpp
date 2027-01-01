// Structured rewrites of functions from 089F7BD4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC7.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089F7BD4 {

using namespace gt::game::structured;

namespace {

// Drops one use of the counted string whose characters are at `text` (count at text-4, header at text-0xC); the shared empty
// header 0x08D74FD0 is not counted. v0 is that address, or what the last call left.
static void release_text_354(Runtime &rt, AllegrexContext &ctx, u32 text, u32 sink) {
    const u32 header = text - 0xCu;
    give(ctx, &g_empty_string_sentinel);
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, sink});
}

} // namespace

} // namespace st_089F7BD4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089F7BD4;

// Calls 0x089FB570(element + 0x20, value) for each 64-byte element of the array at object+0xA8; the count comes from virtual +0x1C8.
GT_FUNCTION(0x089F7BD4u, set_all_start_values_2, Void, (Game &game, Ptr<Object_089F7BD4> object, Ptr<Object_089F7BD4_1> value)) {
    GT_FRAME(0x10u);
    for (s32 index = 0; index < signed_of(call_virtual(game, object, 0x1C8u, {object, value}).v0); ++index) {
        assign_element_vector_and_word(game, object->fA8 + static_cast<u32>(index) * 64u + 0x20u, value);
    }
}

// Calls 0x089FB570(element + 0x30, value) for each 64-byte element of the array at object+0xA8; the count comes from virtual +0x1C8.
GT_FUNCTION(0x089F7C44u, set_all_end_values_2, Void, (Game &game, Ptr<Object_089F7C44> object, Ptr<Object_089F7BD4_1> value)) {
    GT_FRAME(0x10u);
    for (s32 index = 0; index < signed_of(call_virtual(game, object, 0x1C8u, {object, value}).v0); ++index) {
        assign_element_vector_and_word(game, object->fA8 + static_cast<u32>(index) * 64u + 0x30u, value);
    }
}

// One-time setup, guarded by the byte at 0x08CF5B18, of the three-word block at 0x08CF5B20; returns that block.
GT_FUNCTION(0x089F9BFCu, get_static_three_words, Word, (Game &game)) {
    const Ptr<s8> guard = table_static_three_words_is_ready;
    const Ptr<Object_08C0E874> block = &g_static_three_words_table;
    GT_FRAME(0x10u);
    if (*guard == 0 && static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
        block->capacity_end = 0u;
        block->end = 0u;
        block->begin = 0u;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
        libc_atexit(game, 0x089F9D1Cu);
    }
    return block;
}

// Returns the address of the 12-byte element `index` of the table that 0x089F9BFC hands out.
GT_FUNCTION(0x089F9CA8u, get_twelve_byte_entry_address, Word, (Game &game, u32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08C0E874> table = get_static_three_words(game);
    return table->begin + index * 12u;
}

// Builds the object with a 0x20-byte buffer (begin, next, end, -1 at +0xC), fills it through 0x08BE6028 with four 1.0 floats,
// then, unless the buffer is `source`, copies `source` into it with 0x089641C4 and the word at +0x10.
GT_FUNCTION(0x089F9D80u, construct_from_single_record, Void, (Game &game, Ptr<Object_089F9D80> object, Ptr<Object_089F9D80_1> source)) {
    GT_FRAME(0x50u);
    object->f0 = 0u;
    object->f4 = 0u;
    object->f8 = 0u;
    const Ptr<Object_08BE6028> buffer = static_cast<u32>(gt_libc_memalign(game, 0x10u, 0x20u));
    object->f0 = buffer;
    object->f4 = buffer;
    object->f8 = buffer + 0x20u;
    put_float(game, frame.at(0x10u), 1.0f);
    put_float(game, frame.at(0x1Cu), 1.0f);
    put_float(game, frame.at(0x18u), 1.0f);
    put_float(game, frame.at(0x14u), 1.0f);
    put(game, frame.at(0x20u), 0xFFFFFFFFu);
    fill_32byte_vec4_records(game, buffer, 1u, frame.at(0x10u));
    const Ptr<Object_08BE6028> begin = object->f0;
    object->fC = 0xFFFFFFFFu;
    object->f4 = begin + 0x20u;
    if (begin != source) {
        Vector4_assign(game, begin, source);
        begin->entries[0u].f10 = source->f10;
    }
}

// One-time setup, guarded by the byte at 0x08CF5B10, of the record at 0x08CF5B2C; returns that record.
GT_FUNCTION(0x089F9E54u, get_static_tree, Word, (Game &game)) {
    const Ptr<s8> guard = table_static_tree_is_ready;
    const Ptr<Object_0896BF44> record = &g_static_string_tree;
    GT_FRAME(0x10u);
    if (*guard == 0 && static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
        record->string_tree.rightmost.f0 = &g_string_tree_sentinel;
        record->string_tree.entry.f0 = 0u;
        record->string_tree.node_colour = 0u;
        record->string_tree.parent.root = 0u;
        record->string_tree.leftmost.leftmost = &g_string_tree_sentinel;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
        libc_atexit(game, 0x089F9E44u);
    }
    return record;
}

// Compares two objects: if 0x089FAEC0 is negative for both, 0x08A0B1A4 compares what 0x089F9B24 gives for each; otherwise
// returns whether the first's 0x089FAEC0 value equals the second's.
GT_FUNCTION(0x089FAEECu, compare_single_or_cached_values, Word, (Game &game, Ptr<Object_089F9B24> left, Ptr<Object_089F9B24> right)) {
    GT_FRAME(0x10u);
    const u32 left_value = get_single_or_cached_value(game, left);
    if (signed_of(left_value) < 0 && signed_of(get_single_or_cached_value(game, right)) < 0) {
        const u32 left_key = func_089F9B24(game, left);
        const u32 right_key = func_089F9B24(game, right);
        return are_record_ranges_equal(game, left_key, right_key);
    }
    const u32 right_value = get_single_or_cached_value(game, right);
    return left_value == right_value ? 1u : 0u;
}

// Passes what 0x089F9F7C gives for the second argument on to 0x089FB25C for the object.
GT_FUNCTION(0x089FB344u, set_entry_index_by_key, Void, (Game &game, Ptr<Object_089FB25C> object, u32 source)) {
    u32 value;
    {
        GT_FRAME(0x10u);
        value = get_keyed_tree_node_word(game, source);
    }
    set_entry_index(game, object, value);
}

// (index, source, end): erases table element `index` up to `end` (0x08C0E654), then converts the string made from `source`
// with 0x08C0DEF8 and releases that string.
GT_FUNCTION(0x089FB48Cu, register_named_entries_2, Void, (Game &game, u32 index, Ptr<u32> source, u32 end)) {
    GT_FRAME(0x50u);
    const Ptr<Object_08C0E874> table = get_static_three_words(game);
    const Ptr<Object_08C0DCF0> element = table->begin + index * 12u;
    if (element != end) assign_element_vector(game, element, end);
    const Ptr<Object_0896BF44> object = get_static_tree(game);
    String_copy(game, frame.at(0xCu), source);
    put(game, frame.at(0x10u), index);  // fifth argument
    const u64 answer = insert_string_key_2(game, object, frame.at(0xCu));
    const u32 text = word(game, frame.at(0xCu));
    put(game, frame.at(0x24u), static_cast<u32>(answer >> 32));
    put(game, frame.at(4u), static_cast<u32>(answer));
    put(game, frame.at(0x20u), static_cast<u32>(answer));
    put8(game, frame.at(8u), static_cast<u32>(answer >> 32));
    release_text_354(game.rt, game.ctx, text, frame.at(0u));
}

// Walks from `key` through 0x08968A38 until 0x08A00448(object, key) accepts one, then hands it to 0x0896726C.
GT_FUNCTION(0x089FBB78u, find_accepted_node_get_flags, Void, (Game &game, Ptr<mFBox> object, Ptr<Object_08808D54> key, u32 first_extra, u32 second_extra)) {
    bool found = false;
    {
        GT_FRAME(0x20u);
        while (key != 0u) {
            if (are_both_checks_passed(game, pointer_cast<Object_08965BE0>(object), pointer_cast<Object_08965BE0>(key)) != 0u) {
                found = true;
                break;
            }
            key = func_08968A38(game, key);
        }
    }
    if (found) get_start_flags(game, key, first_extra, second_extra);
}

// Constructor of (object, source): base 0x089BB804, two vtables, members at +0x64 and +0x68, then 0x089FCA70 with a
// temporary string made from `source`, which is released.
GT_FUNCTION(0x089FCD60u, mExternalNode_construct, Void, (Game &game, Ptr<Object_08808D54> object, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    mNode_construct(game, pointer_cast<mNode>(object));
    object->method_table = pointer_cast<Object_0880FA20_table>(methods_of_mExternalNode);
    put(game, object + 0x38u, methods_08CC79A4);
    String_from_text(game, object + 0x64u, source, frame.at(2u));
    func_08A5D414(game, object + 0x68u, &g_empty_holder);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&local_4), source, frame.at(1u));
    func_089FCA70(game, object, &local_4);
    release_text_354(game.rt, game.ctx, local_4, frame.at(0u));
}

// Only for mode (a2) 1: gets a handle with 0x089FCC58(&handle, a1), asks the source held at a3 for a string (virtual +0xC),
// applies it to the handle with 0x089FCA70, then releases the string and the handle.
GT_FUNCTION(0x089FD0D8u, apply_string_argument, Word, (Game &game, u32, u32 context, u32 mode, Ptr<Object_089FD0D8_3> holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    if (mode != 1u) return 1u;
    mExternalNode_holder_from_2(game, address_of(local_8), context);
    const Ptr<Object_08808D54> handle = local_8;
    if (handle == 0u) gt_core_null_object_check(game);
    const u32 source = holder->f0;
    if (source == 0u) gt_core_null_object_check(game);
    call_virtual(game, source, 0xCu, {address_of(local_4), source});
    func_089FCA70(game, handle, &local_4);
    release_text_354(game.rt, game.ctx, local_4, frame.at(0u));
    return gt_core_holder_destroy(game, &local_8);
}

} // namespace gt::game
