// Functions that share the helpers of this file.
#include "gt/globals/08C97.hpp"
#include "gt/globals/08CA6.hpp"
#include "gt/globals/08CA7.hpp"
#include "gt/globals/08CA9.hpp"
#include "gt/globals/08CB0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// The functions of one vector instantiation that its fill-insert calls, and its layout.
struct FillInsertRow {
    void (*construct)(Game &game, u32 copy, u32 value);
    void (*move_tail)(Game &game, u32 first, u32 last, u32 dest_end);
    void (*fill)(Game &game, u32 first, u32 last, u32 value);
    void (*fill_uninitialized)(Game &game, u32 at, u32 count, u32 value);
    void (*copy_uninitialized)(Game &game, u32 first, u32 last, u32 dest);
    u32 (*copy_to_block)(Game &game, u32 first, u32 last, u32 dest);
    void (*fill_block)(Game &game, u32 at, u32 count, u32 value);
    void (*destroy_range)(Game &game, u32 first, u32 last, u32 scratch);
    void (*destroy_temp)(Game &game, u32 copy);  // null: the element needs none
    void (*assign)(Game &game, u32 to, u32 from);
    u32 message;
    u32 shift;  // log2 of the element size
    u32 align;  // 0: the block comes from allocate_memory, otherwise from memalign
    u32 frame_bytes;
    u32 count_at;
    u32 copy_at;
    u32 size_at;  // the stack frame and where count, the copy and the old size sit
};

// Assignment of an element that is a holder: nothing when it is assigned to itself.
void assign_holder(Game &game, u32 to, u32 from) {
    if (to != from) gt_core_holder_reset(game, to, word(game, from));
}

// The part of fill-insert that moves the vector to a larger block.
void fill_insert_grow(Game &game, const FillInsertRow &row, const Frame &frame, u32 vector, u32 position, u32 value) {
    // count lives in the frame, where every callee can reach it: it is read again after each call.
    const u32 count_slot = frame.at(row.count_at);
    const u32 end = word(game, vector + 4u);
    const u32 size = static_cast<u32>(signed_of(end - word(game, vector)) >> row.shift);
    put(game, frame.at(row.size_at), size);
    const u32 count = word(game, count_slot);
    if ((0xFFFFFFFFu >> row.shift) - size < count) throw_length_error(game, row.message);
    const u32 sum = size + word(game, size < count ? count_slot : frame.at(row.size_at));
    const u32 bytes = sum < size ? 0u - (1u << row.shift) : sum << row.shift;
    const u32 block = row.align != 0u ? static_cast<u32>(gt_libc_memalign(game, row.align, bytes)) : allocate_memory(game, bytes, 4u);
    const u32 first = row.copy_to_block(game, word(game, vector), position, block);
    row.fill_block(game, first, word(game, count_slot), value);
    const u32 last = row.copy_to_block(game, position, word(game, vector + 4u), (word(game, count_slot) << row.shift) + first);
    row.destroy_range(game, word(game, vector), word(game, vector + 4u), frame.at(0u));
    const u32 old_begin = word(game, vector);
    if (old_begin != 0u) {
        if (row.align == 0u) {
            free_memory(game, old_begin);
        } else {
            gt_libc_free(game, old_begin);
        }
    }
    put(game, vector + 8u, block + bytes);
    put(game, vector + 4u, last);
    put(game, vector, block);
}

// std::vector's fill-insert: puts `count` copies of the element at `value` before `position`.
void fill_insert(Game &game, const FillInsertRow &row, u32 vector, u32 position, u32 count, u32 value) {
    Frame frame(game, row.frame_bytes);
    put(game, frame.at(row.count_at), count);
    if (count == 0u) return;
    const u32 size = 1u << row.shift;
    const u32 room = static_cast<u32>(signed_of(word(game, vector + 8u) - word(game, vector + 4u)) >> row.shift);
    if (room < count) {
        fill_insert_grow(game, row, frame, vector, position, value);
        return;
    }
    const u32 copy = frame.at(row.copy_at);
    row.construct(game, copy, value);
    const u32 end = word(game, vector + 4u);
    u32 tail = static_cast<u32>(signed_of(end - position) >> row.shift);
    u32 added = word(game, frame.at(row.count_at));
    if (added < tail) {
        row.move_tail(game, end - (added << row.shift), end, end);
        added = word(game, frame.at(row.count_at));
        put(game, vector + 4u, word(game, vector + 4u) + (added << row.shift));
        u32 from = end - (added << row.shift);
        tail = static_cast<u32>(signed_of(from - position) >> row.shift);
        if (signed_of(tail) > 0) {
            u32 to = end;
            for (u32 done = 0u; done != tail; ++done) {
                to -= size;
                from -= size;
                row.assign(game, to, from);
            }
            added = word(game, frame.at(row.count_at));
        }
        row.fill(game, position, position + (added << row.shift), copy);
    } else {
        row.fill_uninitialized(game, end, added - tail, copy);
        added = word(game, frame.at(row.count_at));
        const u32 new_end = word(game, vector + 4u) + ((added - tail) << row.shift);
        put(game, vector + 4u, new_end);
        row.copy_uninitialized(game, position, end, new_end);
        put(game, vector + 4u, word(game, vector + 4u) + (tail << row.shift));
        row.fill(game, position, end, copy);
    }
    if (row.destroy_temp != nullptr) row.destroy_temp(game, copy);
}

} // namespace

// vector fill-insert for elements of 4 bytes: `count` copies of the element at `value` go before `position`.
GT_FUNCTION(0x08B85F30u, fill_insert_holder_copies, Void, (Game &game, Ptr<Object_089E8408_current> vector, u32 position, u32 count, Ptr<u32> value)) {
    static const FillInsertRow row{
        [](Game &game, u32 copy, u32 value) { Holder_copy_3(game, copy, value); },
        copy_construct_holder_symbols,
        with_words<fill_holder_range>,
        with_words<fill_with_holder_copies>,
        copy_construct_holder_range,
        with_words<copy_construct_u32_holders>,
        construct_holder_copies,
        with_words<destroy_holder_range>,
        [](Game &game, u32 copy) { gt_core_holder_destroy(game, copy); },
        assign_holder,
        text_08C97BD8, 2u, 0x0u, 0x40u, 0x10u, 0x8u, 0xCu};
    fill_insert(game, row, vector, position, count, value);
}

// vector fill-insert for elements of 4 bytes: `count` copies of the element at `value` go before `position`.
GT_FUNCTION(0x08C02A4Cu, fill_insert_holders, Void, (Game &game, Ptr<Object_089E8408_current> vector, Ptr<Object_08BF0C9C_1> position, u32 count, u32 value)) {
    static const FillInsertRow row{
        func_08A1A718,
        func_08C02658,
        with_words<fill_holder_range_2>,
        construct_n_copies_2,
        copy_construct_holder_range_2,
        func_08C026FC,
        construct_n_copies,
        with_words<destroy_listbox_vector_holders>,
        [](Game &game, u32 copy) { gt_core_holder_destroy(game, copy); },
        assign_holder,
        text_08CA69C4, 2u, 0x0u, 0x40u, 0x10u, 0x8u, 0xCu};
    fill_insert(game, row, vector, position, count, value);
}

// vector fill-insert for elements of 16 bytes: `count` copies of the element at `value` go before `position`.
GT_FUNCTION(0x08C0729Cu, fill_insert_vec4, Void, (Game &game, Ptr<Object_089E8408_current> vector, u32 position, u32 count, u32 value)) {
    static const FillInsertRow row{
        copy_vec4_over_default_2,
        copy_construct_vec4_range,
        fill_vector4_range,
        construct_vector4_copies_2,
        copy_construct_vec4_range_3,
        copy_vector4_range,
        construct_vector4_copies,
        [](Game &game, u32 first, u32 last, u32) { func_08C06684(game, first, last); },
        nullptr,
        [](Game &game, u32 to, u32 from) { Vector4_assign(game, to, from); },
        text_08CA75D0, 4u, 0x10u, 0x50u, 0x20u, 0x10u, 0x8u};
    fill_insert(game, row, vector, position, count, value);
}

// vector fill-insert for elements of 16 bytes: `count` copies of the element at `value` go before `position`.
GT_FUNCTION(0x08C12BDCu, fill_insert_16_byte_elements, Void, (Game &game, Ptr<Object_089E8408_current> vector, Ptr<Object_08BF0C9C_1> position, u32 count, u32 value)) {
    static const FillInsertRow row{
        with_words<copy_color_array_storage>,
        with_words<func_08C124BC>,
        with_words<fill_element_range>,
        construct_element_copies_2,
        with_words<func_08C12458>,
        copy_16_byte_element_range,
        construct_element_copies,
        [](Game &game, u32 first, u32 last, u32) { destroy_element_range_2(game, first, last); },
        with_words<destroy_range_and_free>,
        [](Game &game, u32 to, u32 from) { assign_element_vector_and_word(game, to, from); },
        text_08CA9108, 4u, 0x10u, 0x50u, 0x20u, 0xCu, 0x8u};
    fill_insert(game, row, vector, position, count, value);
}

// vector fill-insert for elements of 4 bytes: `count` copies of the element at `value` go before `position`.
GT_FUNCTION(0x08C254A8u, insert_symbol_copies, Void, (Game &game, Ptr<Object_089E8408_current> vector, u32 position, u32 count, Ptr<u32> value)) {
    static const FillInsertRow row{
        [](Game &game, u32 copy, u32 value) { Symbol_copy(game, copy, value); },
        with_words<copy_construct_symbols_2>,
        with_words<assign_reference_to_range>,
        with_words<fill_construct_symbols_2>,
        with_words<copy_construct_symbols>,
        with_words<copy_symbol_elements>,
        fill_construct_symbols,
        [](Game &game, u32 first, u32 last, u32) { release_symbol_range(game, first, last); },
        with_words<Symbol_release>,
        [](Game &game, u32 to, u32 from) { assign_reference_2(game, to, from); },
        text_08CB0DD4, 2u, 0x0u, 0x40u, 0x10u, 0x8u, 0xCu};
    fill_insert(game, row, vector, position, count, value);
}

} // namespace gt::game
