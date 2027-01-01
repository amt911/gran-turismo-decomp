// Functions that share the helpers of this file.
#include "gt/globals/08C9F.hpp"
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Appends `count` characters at `chars` to the string (length at text-0xC, capacity -8, shares -4), making room first when it
// is too small or shared. `chars` may point into the string itself.
GT_FUNCTION(0x08B952A8u, append_chars, Void, (Game &game, Ptr<Object_08B952A8> string, Ptr<u8> chars, u32 count)) {
    GT_FRAME(0x20u);
    if (count == 0u) return;
    u32 text = string->text;
    u32 length = word(game, text - 0xCu);
    u32 capacity;
    if (0x3FFFFFFCu - length < count) {
        // The call throws. Should it return, the original goes on with what it leaves in the registers.
        const GuestResult report = call_address(game, 0x08B5ADDCu, {text_08C9F710, length, count});
        length = report.a1;
        capacity = report.v0;
        text = report.v1;
    } else {
        capacity = word(game, text - 8u);
    }
    const u32 total = count + length;
    if (capacity < total || s32_at(game, text - 4u) > 0) {
        if (chars < text || text + length < chars) {
            reserve_string_capacity(game, pointer_cast<Object_08B951FC>(string), total);
            text = string->text;
        } else {
            const u32 offset = chars - text;
            reserve_string_capacity(game, pointer_cast<Object_08B951FC>(string), total);
            text = string->text;
            chars = text + offset;
        }
    }
    const Ptr<Object_0880D054_2> end = text + word(game, text - 0xCu);
    if (count == 1u) {
        end->buffer[0u] = *chars;
    } else {
        gt_libc_memcpy(game, end, chars, count);
    }
    text = string->text;
    put(game, text - 4u, 0u);
    put(game, text - 0xCu, total);
    put8(game, text + total, g_counted_string_terminator);
}

// Reserves room for `count` 4-byte elements in the vector {begin, end, capacity end}; more than 0x3FFFFFFF raises an error.
// When it has to grow, it moves the elements to a new block and frees the old one.
GT_FUNCTION(0x08C219C4u, reserve_word_vector_capacity, Void, (Game &game, Ptr<Object_08C219C4> vector, u32 count)) {
    GT_FRAME(0x30u);
    Ptr<Object_08C219C4> pointer = vector;
    if (0x3FFFFFFFu < count) {
        const GuestResult report = call_address(game, 0x08B5ADDCu, {text_08CB02C0, count});
        count = report.a1;
        pointer = pointer_cast<Object_08C219C4>(text_08CB02C0);
    }
    const u32 begin = pointer->f0;
    const u32 capacity = static_cast<u32>(signed_of(pointer->capacity - begin) >> 2);
    if (capacity >= count) return;
    const u32 end = pointer->end;
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
    const u32 bytes = count * 4u;
    const u32 fresh = allocate_memory(game, bytes, 4u);
    copy_construct_holder_symbols(game, begin, end, fresh);
    destroy_holder_range(game, vector->f0, vector->end, frame.at(0x1u));
    const u32 old = vector->f0;
    if (old != 0u) free_memory(game, old);
    vector->capacity = fresh + bytes;
    vector->end = fresh + size * 4u;
    vector->f0 = fresh;
}

// Reserves room for `wanted` 16-byte elements in the vector {begin, end, capacity end}. More than 0x0FFFFFFF raises the
// length error.
GT_FUNCTION(0x08C4F32Cu, reserve_16_byte_element_capacity, Void, (Game &game, Ptr<Object_08C4F32C> vector, u32 wanted)) {
    GT_FRAME(0x30u);
    Ptr<Object_08C4F32C> pointer = vector;
    if (0x0FFFFFFFu < wanted) {
        const GuestResult report = call_address(game, 0x08B5ADDCu, {text_08CB538C, wanted});
        wanted = report.a1;
        pointer = pointer_cast<Object_08C4F32C>(text_08CB538C);
    }
    const u32 capacity_end = pointer->f8;
    const Ptr<Object_08C4F218> begin = pointer->begin;
    if (static_cast<u32>(signed_of(capacity_end - begin) >> 4) >= wanted) return;
    const u32 end = pointer->f4;
    const s32 size = signed_of(end - begin) >> 4;
    Ptr<Object_08C4F218> storage = 0u;
    u32 bytes = 0u;
    if (wanted != 0u) {
        bytes = wanted * 16u;
        storage = static_cast<u32>(gt_libc_malloc(game, bytes));
    }
    copy_buffer_records(game, begin, end, storage);
    delete_arrays_in_range(game, vector->begin, vector->f4);
    const Ptr<Object_08C4F218> old_storage = vector->begin;
    const u32 used = static_cast<u32>(size) * 16u;
    if (old_storage != 0u) gt_libc_free(game, old_storage);
    vector->f8 = storage + bytes;
    vector->f4 = storage + used;
    vector->begin = storage;
}

} // namespace gt::game
