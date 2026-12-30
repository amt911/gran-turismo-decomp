// Functions that share the helpers of this file.
#include "gt/globals/08C98.hpp"
#include "gt/globals/08CA2.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/0880.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_string(Game &game, u32 data, u32 empty, u32 slot) {
    const u32 header = data - 0xCu;
    if (header == empty) return;
    if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, header);
}

// Shared by 0x0896F1BC and 0x0896F3B4 (they differ only in the text 0x08CA2B00 / 0x08CA2B10): when bit 2 of the word at +0x60 is
// set, an object (frame+0x14) is looked up for `text` by 0x08A7BFD0; its vtable slot 0xCC runs with (object, an empty list
// frame+0x18, 2, a block of two lists frame+0x1C) after the two argument words are appended to the block, and when the list at
// frame+0x18 is non-empty its first object's slot 0x3C answers; every list is closed. v0 = that answer, else 0.
u32 query_object(Game &game, u32 self, u32 first_word, u32 second_word, u32 text) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(Object_08A69B3C, local_10, 0x10u);
    GT_LOCAL(Object_08A5BAD8, local_20, 0x20u);
    u32 result = 0u;
    if ((word(game, self + 0x60u) & 4u) == 0u) {
        return 0u;
    }
    GT_LOCAL(u32, found, 0x14u);
    Holder_make_empty(game, address_of(found));
    Symbol_from_text(game, &local_10, text);
    lookup_named_value_by_key(game, self, address_of(found), address_of(local_10));
    Symbol_release(game, &local_10.symbol);
    if (found == 0u) {
        gt_core_holder_destroy(game, &found);
        return 0u;
    }
    GT_LOCAL(u32, empty_list, 0x18u);
    Holder_make_empty(game, address_of(empty_list));
    const u32 block = frame.at(0x1C);
    for (u32 cell = block; cell != frame.at(0x24); cell += 4u) Holder_make_empty(game, cell);
    local_8 = first_word;
    Holder_copy_2(game, address_of(local_C), address_of(local_8));
    if (block != address_of(local_C)) gt_core_holder_reset(game, block, local_C);
    gt_core_holder_destroy(game, &local_C);
    local_0 = second_word;
    Holder_copy_2(game, address_of(local_4), address_of(local_0));
    if (address_of(local_20) != address_of(local_4)) gt_core_holder_reset(game, &local_20, local_4);
    gt_core_holder_destroy(game, &local_4);
    const u32 object = found;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 method = word(game, word(game, object) + 0xCCu);
    call_address(game, method, {object, address_of(empty_list), 2u, block});
    const u32 head = empty_list;
    const bool answered = head != 0u;
    if (answered) result = call_virtual(game, head, 0x3Cu, {head}).v0;
    for (u32 cell = frame.at(0x24) - 4u;; cell -= 4u) {
        gt_core_holder_destroy(game, cell);
        if (cell == block) break;
    }
    gt_core_holder_destroy(game, &empty_list);
    gt_core_holder_destroy(game, &found);
    return answered ? result : 0u;
}

} // namespace

// 0x0880D278 (a0 = out block, a2 = count, a3 = pointer to an object pointer): with count > 0 the object's vtable slot 0xC builds a
// string at frame+0x14 from the object; its last character picks the empty representation (a '/') or a new copy (frame+0xC, built
// from the text 0x08C985CC); both counted strings are released and the object's member at +0xE8 is given the string. v0 = 1 then
// (0 for count <= 0), passed to 0x08A85B1C, which fills frame+4; that block goes to a0 and is closed.
GT_FUNCTION(0x0880D278u, MSceneFace_setPreviewPath, Word, (Game &game, u32 out, u32 source, s32 count, Ptr<Object_0880D278_3> pointer)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_8, 8u);
    constexpr u32 kEmpty = &g_empty_string_sentinel;
    GT_LOCAL(u32, scope, 0x10u);
    GT_LOCAL(u32, text, 0x14u);
    u32 answer = 0u;
    if (count > 0) {
        mSceneFace_holder_from_2(game, address_of(scope), source);
        const u32 object = pointer->f0;
        if (object == 0u) gt_core_null_object_check(game);
        call_virtual(game, object, 0xCu, {address_of(text), object});
        u32 data = text;
        const u32 length = word(game, data - 0xCu);
        const u32 last = length - 1u;
        if (!(last < length)) func_08B5AEDC(game, text_08C985B8);
        Ptr<s8> character_at = data + last;
        if (static_cast<s32>(word(game, data - 0xCu + 8u)) >= 0) {
            String_leak_hard(game, &text);
            data = text;
            character_at = data + last;
        }
        const u32 character = static_cast<u32>(*character_at);
        u32 copy_slot = frame.at(0xC);
        if (character == 0x2Fu) {
            // keeps the shared empty representation in place of a copy
        } else {
            String_from_text(game, pointer_cast<Object_08B85EB8>(&local_8), table_preview_path_text, frame.at(0x3));
            concatenate_strings(game, copy_slot, &text, &local_8);
            String_assign(game, &text, copy_slot);
            release_string(game, word(game, frame.at(0xC)), kEmpty, frame.at(0x2));
            release_string(game, local_8, kEmpty, frame.at(0x1));
        }
        Ptr<Object_0880D278_holder> holder = scope;
        if (holder == 0u) gt_core_null_object_check(game);
        func_0880B774(game, holder->fE8, pointer_cast<Object_0880B774_1>(&text));
        release_string(game, text, kEmpty, frame.at(0x0));
        gt_core_holder_destroy(game, &scope);
        answer = 1u;
    }
    GT_LOCAL(u32, result_block, 4u);
    adhoc_new_integer_object(game, address_of(result_block), answer);
    if (out != address_of(result_block)) gt_core_holder_reset(game, out, result_block);
    return gt_core_holder_destroy(game, &result_block);
}

// 0x0896F1BC: the query with the text 0x08CA2B00.
GT_FUNCTION(0x0896F1BCu, mWidget_query_root_window_event, Word, (Game &game, Ptr<Object_08968668> self, u32 first_word, Ptr<Object_0896F1BC_2> second_word)) {
    return query_object(game, self, first_word, second_word, text_08CA2B00);
}

// 0x0896F3B4: the query with the text 0x08CA2B10.
GT_FUNCTION(0x0896F3B4u, func_0896F3B4, Word, (Game &game, Ptr<Object_08968668> self, u32 first_word, u32 second_word)) {
    return query_object(game, self, first_word, second_word, text_08CA2B10);
}

} // namespace gt::game
