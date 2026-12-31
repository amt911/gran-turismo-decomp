// Structured rewrites of functions from 08BEBF8C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA4.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BEBF8C {

using namespace gt::game::structured;

namespace {

// The byte size of a vector's storage from its begin and end, in whole words (`subu`, `sra 2`, `sll 2`).
static u32 storage_bytes_439(u32 begin, u32 end) { return static_cast<u32>(signed_of(end - begin) >> 2) << 2; }

} // namespace

} // namespace st_08BEBF8C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BEBF8C;

// Calls the two tagged targets of the holder's pairs (+0x14/+0x18 and +0x1C/+0x20): an odd tag calls the word the argument
// points at, an even one calls the base; the first answer is the second call's argument. Copies the second answer's two words
// to self and returns self.
GT_FUNCTION(0x08BEBF8Cu, Class_08CCDA98_copy_member_chain_result, Word, (Game &game, Ptr<Object_08BEBF8C> self, Ptr<Object_08BEBF8C_1> holder, u32 base)) {
    GT_FRAME(0x10u);
    const u32 first_tag = holder->first_tag;
    const u32 first_base = holder->first_base;
    const Ptr<Object_08BEBF8C_first_argument> first_argument = base + static_cast<u32>(signed_of(first_tag) >> 1);
    u32 first_target = first_base;
    if ((first_tag & 1u) != 0u) first_target = word(game, first_argument->method_table + first_base);
    const u32 first = call_pointer(game, first_target, {first_argument, first_base}).v0;
    const u32 second_tag = holder->second_tag;
    const u32 second_base = holder->second_base;
    const Ptr<Object_08BEBF8C_second_argument> second_argument = first + static_cast<u32>(signed_of(second_tag) >> 1);
    u32 second_target = second_base;
    if ((second_tag & 1u) != 0u) second_target = word(game, second_argument->method_table + second_base);
    const Ptr<Object_08BEBF8C_second> second = call_pointer(game, second_target, {second_argument, first}).v0;
    const u32 second_first_word = second->f0;
    self->f0 = second_first_word;
    self->f4 = second->f4;
    return self;
}

// Destroys the 12-byte object at a1: 0x08B5C094 on it, holder_destroy on object + 8, then 0x08A5BC54 frees the block
// (alignment 4). Returns the object's first word, read before the calls.
GT_FUNCTION(0x08BEDE24u, destroy_holder_node, Void, (Game &game, u32, Ptr<Object_08BEDE24_1> object)) {
    GT_FRAME(0x10u);
    func_08B5C094(game, pointer_cast<Object_08B5C094>(object));
    gt_core_holder_destroy(game, address_of(object->element_holder));
    free_memory(game, object);
}

// Walks the circular list whose head is `head` (links at +0). A node whose owner (+8) answers isInstanceOf(owner, key) with
// a non-zero value is destroyed: 0x08B5C094 on the node, holder_destroy on node + 8, and 0x08A5BC54 frees it. A null owner
// first calls null_object_check with the class name 0x08CA2F7C. An empty list returns with v0 as it was.
GT_FUNCTION(0x08BEE778u, destroy_nodes_of_class, Void, (Game &game, Ptr<Object_089FD5AC> head, u32 key)) {
    GT_FRAME(0x20u);
    Ptr<Object_08BEDE24_1> node = head->head;
    if (node == head) return;
    do {
        const Ptr<Object_089FD6E0_1> owner = node->element_holder;
        const Ptr<Object_08BEDE24_1> next = node->next;
        if (owner == 0u) gt_core_null_object_check(game);
        if (gt_game_isInstanceOf(game, owner, key) != 0u) {
            func_08B5C094(game, pointer_cast<Object_08B5C094>(node));
            gt_core_holder_destroy(game, address_of(node->element_holder));
            free_memory(game, node);
        }
        node = next;
    } while (node != head);
}

// Builds the string `out` from `text` and `other`: out gets the header 0x08D74FD0 + 0xC, 0x08B864EC reserves text's length plus
// other's representation length (the word before its data), 0x08BEED1C appends text and 0x08B89054 appends other. Returns out.
GT_FUNCTION(0x08BEEED0u, concatenate_text_and_string, Void, (Game &game, Ptr<u32> out, Ptr<u8> text, Ptr<Object_0897F1D8_1> other)) {
    GT_FRAME(0x20u);
    const u32 length = gt_libc_strlen(game, text);
    *out = pointer_cast<u32>(&g_empty_string_table);
    const Ptr<u8> other_data = other->text_data;
    const u32 total = length + word(game, other_data - 0xCu);
    reserve_byte_string_capacity(game, pointer_cast<u32>(out), total);
    String_append_text(game, pointer_cast<Object_08BEED1C>(out), text, length);
    append_byte_string_in_place(game, pointer_cast<Object_08B89054>(out), pointer_cast<Object_08B89054_1>(other));
}

// Copies the first 0x24 bytes of `source` (nine words) into each record of the array at a0 (0x24 bytes apart), `count` records
// in all; a null record is skipped. After a copy v0 is source + 0x20, as the asm leaves it; with count 0 v0 is not touched.
GT_FUNCTION(0x08BF0EF0u, fill_new_block_records, Void, (Game &game, Ptr<u32> records, u32 count, Ptr<u32> source)) {
    if (count == 0u) return;
    u32 record = records;
    u32 index = 0u;
    do {
        if (record != 0u) {
            for (u32 k = 0u; k < 9u; ++k) put(game, record + 4u * k, source[k]);
        }
        ++index;
        record += 0x24u;
    } while (index != count);
}

// Erases the elements from `from` to the end of the vector at a0 (8-byte elements, end at +4): the ones after `from` move down
// to `to`, 0x08BF1070 is called with the new end, the old end and a frame slot, and the end drops by (from - to) rounded down
// to 8. Returns to.
GT_FUNCTION(0x08BF1080u, erase_float_pairs, Void, (Game &game, Ptr<Object_089E8408_current> vector, Ptr<Object_08BF1070> to, Ptr<Object_08BF1080_2> from)) {
    GT_FRAME(0x20u);
    const s32 count = signed_of(vector->f0[1u] - from) >> 3;
    Ptr<Object_08BF1070> out = to;
    if (count > 0) {
        Ptr<Object_08BF1080_2> source = from;
        for (s32 index = 0; index < count; ++index) {
            bits(out->f0) = source->f0;
            bits(out->f4) = source->f4;
            ++source;
            ++out;
        }
    }
    func_08BF1070(game, out, vector->f0[1u]);
    vector->f0[1u] -= ((from - to) & ~7u);
}

// Inserts the pair at a2 (two words) before the pair at slot a1 in the vector at a0 = {begin, end, capacity}. With room, the pairs
// from the slot up move one place and the end grows by a pair. Without room the storage grows: 0x08B35840 gives the new block,
// 0x08BF114C copies the pairs before the slot, the pair goes in, 0x08BF114C copies the pairs after it, the old block is freed
// when it was not empty, and the vector takes the new begin, end and capacity. Returns v0 as the asm leaves it.
GT_FUNCTION(0x08BF15D4u, insert_float_pair, Void, (Game &game, Ptr<Object_08BF15D4> vector, Ptr<Object_08BF15D4_1> slot, Ptr<Object_08BF15D4_2> pair)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08BF15D4_end> end = vector->end;
    const u32 capacity = vector->capacity;
    if (end != capacity) {
        if (end != 0u) {
            end->f0 = word(game, end - 8u);
            end->f4 = word(game, end - 4u);
        }
        vector->end = end + 8u;
        const u32 pair_low = pair->f0;
        const u32 pair_high = pair->f4;
        const s32 shift = signed_of(end - 8u - slot) >> 3;
        if (shift > 0) {
            u32 from = end - 0x10u;
            u32 to = end - 8u;
            for (s32 index = 0; index < shift; ++index) {
                Ptr<Object_08BF15D4_to>(to)->f0 = Ptr<Object_08BF15D4_from>(from)->f0;
                Ptr<Object_08BF15D4_to>(to)->f4 = Ptr<Object_08BF15D4_from>(from)->f4;
                from -= 8u;
                to -= 8u;
            }
        }
        slot->f4 = pair_high;
        slot->f0 = pair_low;
        return;
    }
    u32 count = static_cast<u32>(signed_of(end - vector->begin) >> 3);
    if (count == 0x1FFFFFFFu) count = static_cast<u32>(throw_length_error(game, text_08CA43E0));
    u32 bytes = 8u;
    if (count != 0u) {
        const u32 doubled = count << 1;
        bytes = doubled < count ? 0xFFFFFFF8u : doubled << 3;
    }
    const Ptr<Object_08BF1070> storage = static_cast<u32>(gt_libc_memalign(game, 0x10u, bytes));
    const Ptr<Object_08BF15D4_position> position = copy_float_pairs_for_insertion(game, pointer_cast<Object_08BF114C>(vector->begin), slot, storage);
    if (position != 0u) {
        position->f0 = pair->f0;
        position->f4 = pair->f4;
    }
    const Ptr<Object_08BF15D4_end> moved_end = copy_float_pairs_for_insertion(game, pointer_cast<Object_08BF114C>(slot), vector->end, address_of(position->f8));
    func_08BF1070(game, vector->begin, vector->end);
    const Ptr<Object_08BF1070> old_begin = vector->begin;
    if (old_begin != 0u) gt_libc_free(game, old_begin);
    const u32 new_capacity = storage + bytes;
    vector->capacity = new_capacity;
    vector->end = moved_end;
    vector->begin = storage;
}

// Looks up the two indexed targets of the lookup object `self` through the words of `source` and calls the second with the
// conversion of t0. Its float answer is formatted into the frame's text by 0x08B8C5AC; the text is assigned to `destination`
// (holder_reset) unless it already is the destination, and then destroyed (holder_destroy). Returns that call's v0.
GT_FUNCTION(0x08BF4728u, Class_08CCE730_get_indexed_float, Word, (Game &game, Ptr<Object_08BF4728> self, u32 destination, Ptr<Object_08BF4728_2> source, u32, u32 unconverted_value)) {
    GT_FRAME(0x30u);
    const u32 converted = get_held_integer(game, unconverted_value);
    const u32 base = source->f0;
    const u32 first_tag = self->first_tag;
    const u32 first_base = self->first_base;
    const Ptr<Object_08BF4728_first_argument> first_argument = base + static_cast<u32>(signed_of(first_tag) >> 1);
    u32 first_target = first_base;
    if ((first_tag & 1u) != 0u) first_target = word(game, first_argument->method_table + first_base);
    const u32 first = call_address(game, first_target, {first_argument, first_tag, first_base, first_target}).v0;
    const u32 second_tag = self->second_tag;
    const u32 second_base = self->second_base;
    const Ptr<Object_08BF4728_second_argument> second_argument = first + static_cast<u32>(signed_of(second_tag) >> 1);
    u32 second_target = second_base;
    if ((second_tag & 1u) != 0u) second_target = word(game, second_argument->method_table + second_base);
    low_word_before(game, second_target);
    const float picked = call_pointer(game, second_target, {second_argument, converted}).f0;
    GT_LOCAL(u32, text, 0u);
    assign_float_value(game, address_of(text), picked);
    if (destination != address_of(text)) gt_core_holder_reset(game, destination, text);
    return gt_core_holder_destroy(game, &text);
}

} // namespace gt::game

