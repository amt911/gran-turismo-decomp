// Structured rewrites of functions from 08B5C3F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C95.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/game/stream_failure.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Copies the shared pointer word at `source` into `destination` and takes a reference on it (0x08B6085C(value, 1)).
GT_FUNCTION(0x08B5C3F0u, copy_shared_pointer, Word, (Game &game, Ptr<Object_08B5C3F0> destination, Ptr<Object_08B5C3F0_1> source)) {
    GT_FRAME(0x10u);
    const u32 value = source->f0;
    destination->shared_pointer = value;
    return func_08B6085C(game, value, 1u);
}

// Copies the shared pointer word at `source` into `destination` and takes a reference on it (0x08B6085C(value, 1)).
GT_FUNCTION(0x08B5C450u, copy_shared_reference, Word, (Game &game, Ptr<Object_08B5C450> destination, Ptr<Object_08B5C450> source)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B5CC1C> value = source->shared_reference;
    destination->shared_reference = value;
    return func_08B6085C(game, pointer_cast<Object_08B60804>(value), 1u);
}

// Copy constructor of a table (self, source, field_0): two arrays of `count` shared pointers (source +4 and +0xC), each
// non-null entry retained, then a block of up to six strings (source +0x10) duplicated until the first null one.
GT_FUNCTION(0x08B5CE18u, construct_table_copy, Word, (Game &game, Ptr<Object_08B5CE18> self, Ptr<Object_08B5CE18_1> source, u32 field_0)) {
    GT_FRAME(0x20u);
    const OnException nothing_leaves([&] { func_08B6459C(game); });
    u32 count = source->count;
    self->f0 = field_0;
    self->f4 = 0u;
    self->count = count;
    self->fC = 0u;
    self->slots = 0u;
    const OnException cleanup([&] { release_buffers_and_table(game, pointer_cast<Object_08B5CC1C>(self)); });
    for (const u32 array_offset : {4u, 0xCu}) {
        const u32 array = static_cast<u32>(operator_new_array(game, count * 4u));
        count = self->count;
        put(game, self + array_offset, array);
        if (count == 0u) continue;
        u32 index = 0u;
        do {
            const Ptr<Object_08B5CE18_entry> entry = word(game, word(game, source + array_offset) + index * 4u);
            put(game, word(game, self + array_offset) + index * 4u, entry);
            if (entry != 0u) {
                func_08B6085C(game, address_of(entry->reference_count), 1u);
                count = self->count;
            }
            ++index;
        } while (index < count);
    }
    const u32 block = static_cast<u32>(operator_new_array(game, 0x18u));
    u32 result = block;
    self->slots = block;
    for (u32 offset = 0u; offset != 0x18u; offset += 4u) put(game, block + offset, 0u);
    for (u32 offset = 0u; offset != 0x18u; offset += 4u) {
        const Ptr<Object_08B5CE18_slot> slot = source->f10 + offset;
        const u32 text = slot->f0;
        if (text == 0u) return slot;
        // a1 still holds the zeroing loop's bound on the first round.
        const u32 length = offset == 0u ? gt_libc_strlen(game, text) : gt_libc_strlen(game, text);
        const u32 size = length + 1u;
        const Ptr<Object_08B5CE18_destination> destination = self->slots + offset;
        destination->f0 = static_cast<u32>(operator_new_array(game, size));
        const Ptr<Object_08B5CE18_to_slot> to_slot = self->slots + offset;
        const Ptr<u8> from = word(game, source->f10 + offset);
        result = gt_libc_memcpy(game, to_slot->destination, from, size);
    }
    return result;
}

// Releases the reference in `handle`: when 0x08B60804(*handle, -1) answers 1 and the target is not null, it is destroyed
// (0x08B5CC1C) and freed (tail call to 0x08B64654).
GT_FUNCTION(0x08B5D34Cu, release_reference_3, Void, (Game &game, Ptr<Object_08B5C450> handle)) {
    u32 target;
    {
        GT_FRAME(0x10u);
        target = handle->shared_reference;
        if (exchange_and_add(game, pointer_cast<Object_08B60804>(Ptr<Object_08B5CC1C>(target)), 0xFFFFFFFFu) != 1u || target == 0u) return;
        release_buffers_and_table(game, target);
    }
    operator_delete(game, target);
}

// Tail call of 0x08B601D0(1, 0xFFFF).
GT_FUNCTION(0x08B6055Cu, func_08B6055C, Word, (Game &game)) {
    return increment_twelve_counters(game, 1u, 0xFFFFu);
}

// Copies the input stream buffer to the output stream buffer until end of input, a short write or a refused character.
// Returns the number of characters copied.
GT_FUNCTION(0x08B6065Cu, copy_stream_buffer, Word, (Game &game, Ptr<Object_08B6065C> input, Ptr<Object_08B6065C_1> output)) {
    constexpr u32 kEof = 0xFFFFFFFFu;
    GT_FRAME(0x20u);
    u32 copied = 0u;
    u32 current;
    if (input->current < input->end) {
        current = input->current->character;
    } else {
        current = call_virtual(game, input, 0x24u, {input}).v0;
    }
    while (current != kEof) {
        const u32 end = input->end;
        const Ptr<Object_08B6065C_following> next = input->current;
        const u32 available = end - next;
        if (available >= 2u) {
            const u32 written = call_virtual(game, output, 0x30u, {output, next, available}).v0;
            input->current = input->current + written;
            copied += written;
            if (written < available) break;
            current = call_virtual(game, input, 0x24u, {input}).v0;
            continue;
        }
        u32 stored;
        const Ptr<Object_08B6065C_position> position = output->position;
        if (position < output->end) {
            position->character = current;
            stored = current & 0xFFu;
            output->position = output->position + 1u;
        } else {
            stored = call_virtual(game, output, 0x34u, {output, current & 0xFFu}).v0;
        }
        if (stored == kEof) break;
        const Ptr<Object_08B6065C_following> taken_from = input->current;
        const bool buffered = taken_from < input->end;
        ++copied;
        u32 consumed;
        if (buffered) {
            consumed = taken_from->character;
            input->current = taken_from + 1u;
        } else {
            consumed = call_virtual(game, input, 0x28u, {input, stored}).v0;
        }
        if (consumed == kEof) break;
        const Ptr<Object_08B6065C_following> following = input->current;
        if (following < input->end) {
            current = following->character;
        } else {
            current = call_virtual(game, input, 0x24u, {input, 0xFFFFFFFFu}).v0;
        }
    }
    return copied;
}

// Calls 0x08B7BB64(left, right) and reduces its signed result to (result >> 30) | (result != 0).
GT_FUNCTION(0x08B60864u, compare_strings_sign, Word, (Game &game, u32, Ptr<u8> left, Ptr<u8> right)) {
    GT_FRAME(0x10u);
    const u32 result = func_08B7BB64(game, left, right);
    return static_cast<u32>(signed_of(result) >> 30) | (result != 0u ? 1u : 0u);
}

// Creates the object at self +8 when missing (0x68 bytes, vtable 0x08CDBAD8), then fills it with its default separators,
// names and the two character tables. Returns 0x08CB5988.
GT_FUNCTION(0x08B60DB8u, initialize_number_punctuation, Word, (Game &game, Ptr<Object_08B60DB8> self)) {
    GT_FRAME(0x10u);
    Ptr<Object_08C595BC> object = self->number_punctuation;
    if (object == 0u) {
        object = static_cast<u32>(operator_new(game, 0x68u));
        object->f24 = 0u;
        object->f25 = 0u;
        object->method_table = methods_08CDBAD8;
        object->f4 = 0u;
        object->f8 = 0u;
        object->fC = 0u;
        object->f10 = 0u;
        object->f14 = 0u;
        object->f18 = 0u;
        object->f1C = 0u;
        object->f20 = 0u;
        object->owns_buffers = 0u;
        self->number_punctuation = object;
    }
    object->f24 = 0x2Eu;
    const Ptr<Object_08C595BC> stored = self->number_punctuation;
    object->f8 = data_number_punctuation;
    stored->f25 = 0x2Cu;
    object->fC = 0u;
    object->f10 = 0u;
    for (u32 i = 0u; i != 0x24u; ++i) {
        const Ptr<u8> from = g_number_punctuation_source + i;
        const Ptr<Object_08C595BC> target = self->number_punctuation;
        target->f26[i] = *from;
    }
    for (u32 i = 0u; i != 0x1Au; ++i) {
        const Ptr<u8> from = g_number_punctuation + i;
        const Ptr<Object_08C595BC> target = self->number_punctuation;
        target->f4A[i] = *from;
    }
    const Ptr<Object_08C595BC> filled = self->number_punctuation;
    filled->f14 = text_08CB5980;
    filled->f20 = 5u;
    filled->f18 = 4u;
    filled->f1C = text_08CB5988;
    return text_08CB5988;
}

// (state, value): when 0x08B61534(state) is idle and value is set, waits on 0x08B61974(state) (retrying while the error word
// of 0x08B77D40 reads 4) and publishes value at state +0 with a zero byte at +4. Returns state on success, else 0.
GT_FUNCTION(0x08B6197Cu, attach_stream, Word, (Game &game, Ptr<Object_08B61974> state, Ptr<Object_08B6197C_1> value)) {
    GT_FRAME(0x10u);
    if (func_08B61534(game, pointer_cast<u32>(state)) != 0u || value == 0u) {
        return 0u;
    }
    const Ptr<u32> error = get_thread_record(game);
    *error = 0u;
    while (func_08B61974(game, state) != 0u) {
        if (*Ptr<u32>{get_thread_record(game)} != 4u) {
            return 0u;
        }
    }
    state->stream = value;
    state->f4 = 0u;
    return state;
}

} // namespace gt::game
