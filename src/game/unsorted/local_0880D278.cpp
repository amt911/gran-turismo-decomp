// Functions that share the helpers of this file.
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
    if (static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, header);
}

// Shared by 0x0896F1BC and 0x0896F3B4 (they differ only in the text 0x08CA2B00 / 0x08CA2B10): when bit 2 of the word at +0x60 is
// set, an object (frame+0x14) is looked up for `text` by 0x08A7BFD0; its vtable slot 0xCC runs with (object, an empty list
// frame+0x18, 2, a block of two lists frame+0x1C) after the two argument words are appended to the block, and when the list at
// frame+0x18 is non-empty its first object's slot 0x3C answers; every list is closed. v0 = that answer, else 0.
u32 query_object(Game &game, u32 self, u32 first_word, u32 second_word, u32 text) {
    Frame frame(game, 0x50u);
    u32 result = 0u;
    if ((word(game, self + 0x60u) & 4u) == 0u) {
        return 0u;
    }
    const u32 found = frame.at(0x14);
    func_08A76AA0(game, found);
    func_08A69B3C(game, frame.at(0x10), text);
    func_08A7BFD0(game, self, found, frame.at(0x10));
    func_08A69D68(game, frame.at(0x10));
    if (word(game, found) == 0u) {
        gt_core_holder_destroy(game, found);
        return 0u;
    }
    const u32 empty_list = frame.at(0x18);
    func_08A76AA0(game, empty_list);
    const u32 block = frame.at(0x1C);
    for (u32 cell = block; cell != frame.at(0x24); cell += 4u) func_08A76AA0(game, cell);
    put(game, frame.at(0x8), first_word);
    func_08A76AAC(game, frame.at(0xC), frame.at(0x8));
    if (block != frame.at(0xC)) gt_core_holder_reset(game, block, word(game, frame.at(0xC)));
    gt_core_holder_destroy(game, frame.at(0xC));
    put(game, frame.at(0x0), second_word);
    func_08A76AAC(game, frame.at(0x4), frame.at(0x0));
    if (frame.at(0x20) != frame.at(0x4)) gt_core_holder_reset(game, frame.at(0x20), word(game, frame.at(0x4)));
    gt_core_holder_destroy(game, frame.at(0x4));
    const u32 object = word(game, found);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 method = word(game, word(game, object) + 0xCCu);
    call_address(game, method, {object, empty_list, 2u, block});
    const u32 head = word(game, empty_list);
    const bool answered = head != 0u;
    if (answered) result = call_virtual(game, head, 0x3Cu, {head}).v0;
    for (u32 cell = frame.at(0x24) - 4u;; cell -= 4u) {
        gt_core_holder_destroy(game, cell);
        if (cell == block) break;
    }
    gt_core_holder_destroy(game, empty_list);
    gt_core_holder_destroy(game, found);
    return answered ? result : 0u;
}

} // namespace

// 0x0880D278 (a0 = out block, a2 = count, a3 = pointer to an object pointer): with count > 0 the object's vtable slot 0xC builds a
// string at frame+0x14 from the object; its last character picks the empty representation (a '/') or a new copy (frame+0xC, built
// from the text 0x08C985CC); both counted strings are released and the object's member at +0xE8 is given the string. v0 = 1 then
// (0 for count <= 0), passed to 0x08A85B1C, which fills frame+4; that block goes to a0 and is closed.
GT_FUNCTION(0x0880D278u, MSceneFace_setPreviewPath, Word, (Game &game, u32 out, u32 a1, s32 count, Ptr<Object_0880D278_3> pointer)) {
    u32 answer = 0u;
    Frame frame(game, 0x40u);
    constexpr u32 kEmpty = 0x08D74FD0u;
    const u32 scope = frame.at(0x10);
    const u32 text = frame.at(0x14);
    answer = 0u;
    if (count > 0) {
        func_0880B8F8(game, scope, a1);
        const u32 object = pointer->f0;
        if (object == 0u) gt_core_null_object_check(game);
        call_virtual(game, object, 0xCu, {text, object});
        u32 data = word(game, text);
        const u32 length = word(game, data - 0xCu);
        const u32 last = length - 1u;
        if (!(last < length)) func_08B5AEDC(game, 0x08C985B8u);
        Ptr<s8> character_at = data + last;
        if (static_cast<s32>(word(game, data - 0xCu + 8u)) >= 0) {
            func_08B88FF8(game, text);
            data = word(game, text);
            character_at = data + last;
        }
        const u32 character = static_cast<u32>(*character_at);
        u32 copy_slot = frame.at(0xC);
        if (character == 0x2Fu) {
            // keeps the shared empty representation in place of a copy
        } else {
            func_08B85EB8(game, frame.at(0x8), 0x08C985CCu, frame.at(0x3));
            func_08B89124(game, copy_slot, text, frame.at(0x8));
            func_08B855E0(game, text, copy_slot);
            release_string(game, word(game, frame.at(0xC)), kEmpty, frame.at(0x2));
            release_string(game, word(game, frame.at(0x8)), kEmpty, frame.at(0x1));
        }
        Ptr<Object_0880D278_holder> holder = word(game, frame.at(0x10));
        if (holder == 0u) gt_core_null_object_check(game);
        func_0880B774(game, holder->fE8, text);
        release_string(game, word(game, text), kEmpty, frame.at(0x0));
        gt_core_holder_destroy(game, scope);
        answer = 1u;
    }
    const u32 result_block = frame.at(0x4);
    adhoc_new_integer_object(game, result_block, answer);
    if (out != result_block) gt_core_holder_reset(game, out, word(game, frame.at(0x4)));
    return gt_core_holder_destroy(game, result_block);
}

// 0x0896F1BC: the query with the text 0x08CA2B00.
GT_FUNCTION(0x0896F1BCu, func_0896F1BC, Word, (Game &game, Ptr<Object_08968668> self, u32 first_word, Ptr<Object_0896F1BC_2> second_word)) {
    return query_object(game, self, first_word, second_word, 0x08CA2B00u);
}

// 0x0896F3B4: the query with the text 0x08CA2B10.
GT_FUNCTION(0x0896F3B4u, func_0896F3B4, Word, (Game &game, Ptr<Object_08968668> self, u32 first_word, u32 second_word)) {
    return query_object(game, self, first_word, second_word, 0x08CA2B10u);
}

} // namespace gt::game
