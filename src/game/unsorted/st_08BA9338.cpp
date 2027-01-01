// Structured rewrites of functions from 08BA9338 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Copy-constructs the shared pointers (8 bytes each) of [first, last) at `destination`; a null cursor only skips its source.
// Returns the destination cursor past the last one.
GT_FUNCTION(0x08BA9338u, copy_construct_retaining_pointers, Void, (Game &game, Ptr<Object_08BA9338> value, u32 last, Ptr<Object_08BA9338_2> cursor)) {
    for (Ptr<Object_08BA9338> source = value; source != last; ++source, ++cursor) {
        if (cursor == 0u) continue;
        cursor->f0 = source->f0;
        const u32 block = source->block;
        cursor->block = block;
        retain_block(game, block);
    }
}

// Fills the 0xAC-byte rows of [first, end) from one value (a2): its first 0xA4 bytes and the word at +0xA8.
// Returns the value's word at +0xA0 when any row was written.
GT_FUNCTION(0x08BAA70Cu, fill_record_rows_from_value, Void, (Game &game, Ptr<Object_08BAA70C> first, Ptr<Object_08BAA4E0_1> end, Ptr<Object_08BAA70C_2> value)) {
    for (Ptr<Object_08BAA70C> row = first; row != end; ++row) {
        for (u32 offset = 0u; offset < 0xA0u; offset += 0x10u) {
            const u32 word0 = word(game, value + offset);
            const u32 word1 = word(game, value + offset + 4u);
            const u32 word2 = word(game, value + offset + 8u);
            const u32 word3 = word(game, value + offset + 0xCu);
            put(game, row + offset, word0);
            put(game, row + offset + 4u, word1);
            put(game, row + offset + 8u, word2);
            put(game, row + offset + 0xCu, word3);
        }
        const u32 field_A0 = value->fA0;
        row->fA0 = field_A0;
        row->fA8 = value->fA8;
    }
}

// Copy-constructs the 0xAC-byte objects of [first, last) at `destination` (vtable 0x08CC3528 at +0xA4); a null slot only
// skips its source. Either side may be unaligned. Returns the destination cursor past the last one.
GT_FUNCTION(0x08BAABC8u, copy_record_range_unaligned, Void, (Game &game, Ptr<Object_08BAABC8> position, Ptr<Object_08BAA4E0_1> last, Ptr<Object_08BAABC8_2> slot)) {
    for (Ptr<Object_08BAABC8> source = position; source != last; ++source, ++slot) {
        if (slot == 0u) continue;
        for (u32 offset = 0u; offset < 0xA0u; offset += 0x10u) {
            const u32 word0 = word(game, source + offset);
            const u32 word1 = word(game, source + offset + 4u);
            const u32 word2 = word(game, source + offset + 8u);
            const u32 word3 = word(game, source + offset + 0xCu);
            put_unaligned(game, slot + offset, word0);
            put_unaligned(game, slot + offset + 4u, word1);
            put_unaligned(game, slot + offset + 8u, word2);
            put_unaligned(game, slot + offset + 0xCu, word3);
        }
        put_unaligned(game, slot + 0xA0u, source->fA0);
        const u32 field_A8 = source->fA8;
        slot->fA4 = methods_08CC3528;
        slot->fA8 = field_A8;
    }
}

// Adds the result of 0x08894D88 to the signed byte at a1.
GT_FUNCTION(0x08BABCBCu, add_packed_value_to_byte, Void, (Game &game, Ptr<Object_08894B70> self, Ptr<s8> target)) {
    GT_FRAME(0x10u);
    const s32 value = *target;
    const u32 amount = read_packed_halfword(game, self);
    *target = static_cast<u32>(value) + amount;
}

// Adds the result of 0x08894D88 to the signed byte at a1 (same code as 0x08BABCBC).
GT_FUNCTION(0x08BABCF4u, add_packed_value_to_byte_2, Void, (Game &game, Ptr<Object_08894B70> self, Ptr<s8> target)) {
    GT_FRAME(0x10u);
    const s32 value = *target;
    const u32 amount = read_packed_halfword(game, self);
    *target = static_cast<u32>(value) + amount;
}

// Calls 0x08961EF0 with the arguments rotated, the callback 0x0889B6B0 and, on the stack, a copy of the shared pointer in
// `pair`; the copy is released afterwards.
GT_FUNCTION(0x08BAC9ECu, queue_load_job_with_callback, Void, (Game &game, u32 target, Ptr<Object_0889C2C0_2> source, u32 name, u32 first_value, u32 second_value, u32 third_value, u32 fourth_value, Ptr<Object_08BAC9EC_7> pair)) {
    Frame frame(game, 0x30u);
    const u32 block = pair->f4;
    put(game, frame.at(0x10u), pair->f0);
    put(game, frame.at(0x14u), block);
    retain_block(game, block);
    put(game, frame.at(0u), frame.at(0x10u));
    queue_load_job(game, source, name, first_value, second_value, 0x0889B6B0u, target, third_value, fourth_value);
    release_block(game, word(game, frame.at(0x14u)));
}

// Destructor: destroys the four 0xC-byte members ending at +0x144 and the four 0x1C-byte members ending at +0x114, last
// first, and leaves the base vtables.
GT_FUNCTION(0x08BAE598u, Class_08CC2CB8_destroy, Void, (Game &game, Ptr<Object_08899D84> self)) {
    GT_FRAME(0x20u);
    self->method_table = pointer_cast<Object_08899D84_0>(methods_08CC2CB8);
    self->secondary_method_table = methods_08CC2DDC;
    const Ptr<Object_088A4D18_v1> small_members = self + 0x114u;
    if (small_members != 0u) {
        u32 member = self + 0x144u;
        for (u32 left = 4u; left != 0u; --left) {
            member -= 0xCu;
            call_virtual(game, member, 0u, {member});
        }
    }
    const u32 large_members = self + 0xA4u;
    if (large_members != 0u) {
        u32 member = small_members;
        for (u32 left = 4u; left != 0u; --left) {
            member -= 0x1Cu;
            call_virtual(game, member, 0u, {member});
        }
    }
    self->method_table = pointer_cast<Object_08899D84_0>(methods_08CBF428);
    self->secondary_method_table = methods_08CC16A0;
}

// Runs the member function stored at +0x28..+0x34 of a0 while holding the shared block at +0x2C; then, unless the flags (and
// a1's word at +0xA8) say otherwise, shuts down the object at +8.
GT_FUNCTION(0x08BAF270u, run_callback_and_shut_down, Void, (Game &game, Ptr<Object_088AFBA4> self, Ptr<Object_08BAF270_1> state)) {
    Ptr<Object_08BAF064_block> keeper = 0u;
    {
        GT_FRAME(0x10u);
        keeper = self->block;
        retain_block(game, keeper);
        const u32 selector = self->selector;
        self->shutdown_flag = 1u;
        self->voice_active = 0u;
        const u32 base = self->base;
        const Ptr<Object_08BAF270_adjusted> adjusted = base + static_cast<u32>(signed_of(selector) >> 1);
        u32 method = 0u;
        if ((selector & 1u) != 0u)
            method = word(game, adjusted->f0 + self->method_offset);
        else
            method = self->method_offset;
        call_pointer(game, method, {adjusted, selector, base});

        if ((state->fA8 != 0u || self->fD == 0u) && self->voice_active == 0u) {
            const Ptr<Object_08AC0248_1> object = self->child;
            call_virtual(game, object, 0xCu, {object, 0u});
            clear_child_four_words(game, self);
            self->child = 0u;
        }

        if (keeper == 0u || !count_down(game, keeper + 4u)) return;
        call_virtual(game, keeper, 8u, {keeper});
        if (!count_down(game, keeper + 8u)) return;
    }
    call_address(game, word(game, word(game, keeper) + 0xCu), {keeper});
}

// Runs the member function stored at +0x28..+0x34 of a0 while holding the shared block at +0x2C. Returns the word the call
// left at +0x1C (cleared before it).
GT_FUNCTION(0x08BAF588u, invoke_method_and_get_result, Word, (Game &game, Ptr<Object_08BAF588> self)) {
    GT_FRAME(0x10u);
    const u32 keeper = self->keeper;
    retain_block(game, keeper);
    const u32 selector = self->selector;
    self->fE = 0u;
    self->f1C = 0u;
    const u32 base = self->base;
    const Ptr<Object_08BAF588_adjusted> adjusted = base + static_cast<u32>(signed_of(selector) >> 1);
    u32 method = 0u;
    if ((selector & 1u) != 0u)
        method = word(game, adjusted->f0 + self->method_offset);
    else
        method = self->method_offset;
    call_pointer(game, method, {adjusted, selector, base});
    const u32 result = self->f1C;
    release_block(game, keeper);
    return result;
}

// Inserts a node for *value (a3: string, then a counted pointer) into the tree at a0, next to `position` (a2); a1 forces
// the left side, else the strings decide. Returns the new node.
GT_FUNCTION(0x08BAF828u, insert_tree_node_by_string_2, Word, (Game &game, Ptr<Object_08BAF828> tree, u32 force_left, Ptr<Object_08BAF828_2> position, Ptr<Object_08BAF828_3> value)) {
    GT_FRAME(0x30u);
    const u32 header = tree + 4u;
    u32 insert_left = 1u;
    if (force_left == 0u && position != header) {
        const Ptr<Object_08838DA8_1> text = value->text.f0;
        const Ptr<Object_08838DA8_1> other = position->key;
        const u32 length = word(game, text - 0xCu);
        const u32 other_length = word(game, other - 0xCu);
        s32 order = signed_of(
            gt_libc_memcmp(game, text, other, other_length < length ? other_length : length));
        if (order == 0) order = signed_of(length - other_length);
        if (order >= 0) insert_left = 0u;
    }
    const Ptr<Object_08BAF828_result> node = static_cast<u32>(gt_libc_malloc(game, 0x1Cu));
    const Ptr<Object_088B0AA0> entry = address_of(node->entry);
    if (entry != 0u) {
        copy_construct_string(game, entry, address_of(value->text));
        const u32 block = value->text.capacity;
        const u32 pointer = value->text.end;
        node->entry.capacity = block;
        node->entry.end = pointer;
        if (block != 0u) count_up(game, block + 8u);
    }
    tree_insert_and_rebalance(game, insert_left, pointer_cast<Object_08B5F2B8_1>(node), pointer_cast<Object_08B5F2B8_1>(position), header);
    tree->node_count += 1u;
    return node;
}

// Inserts *value (a2) before `position` (a1) in the vector of words at a0 {begin, end, capacity}, growing it when full.
GT_FUNCTION(0x08BB13D4u, insert_word_with_malloc_growth, Void, (Game &game, Ptr<Object_08BB13D4> vector, Ptr<Object_08BB13D4_1> position, Ptr<Object_08BB13D4_2> value)) {
    GT_FRAME(0x30u);
    Ptr<Object_08BB1314_1> end = vector->end;
    if (end != vector->capacity) {
        if (end != 0u) {
            end->f0 = word(game, end - 4u);
            end = vector->end;
        }
        const u32 moved = (end - 4u - position) & ~3u;
        vector->end = end + 4u;
        const u32 inserted = value->f0;
        gt_libc_memmove(game, end - moved, pointer_cast<u8>(position), moved);
        position->f0 = inserted;
        return;
    }
    const u32 size = static_cast<u32>(signed_of(end - vector->begin) >> 2);
    if (size == 0x3FFFFFFFu) throw_length_error(game, text_08CA0A30);
    u32 bytes = 4u;
    bool allocate = true;
    if (size != 0u) {
        const u32 doubled = size * 2u;
        if (doubled < size) {
            bytes = 0xFFFFFFFCu;
        } else {
            bytes = doubled * 4u;
            allocate = doubled != 0u;
        }
    }
    u32 block = 0u;
    if (allocate) block = static_cast<u32>(gt_libc_malloc(game, bytes));
    const Ptr<Object_08BB13D4_slot> slot = copy_words_for_vector_insert(game, vector->begin, position, block);
    if (slot != 0u) slot->f0 = value->f0;
    const Ptr<Object_08BB1314_1> new_end = copy_words_for_vector_insert(game, position, vector->end, slot + 4u);
    func_08BB1314(game, vector->begin, vector->end);
    const u32 old_begin = vector->begin;
    if (old_begin != 0u) gt_libc_free(game, old_begin);
    vector->capacity = block + bytes;
    vector->end = new_end;
    vector->begin = block;
}

} // namespace gt::game
