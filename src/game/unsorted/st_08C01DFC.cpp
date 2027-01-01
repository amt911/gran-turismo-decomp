// Structured rewrites of functions from 08C01DFC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA9.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C01DFC {

using namespace gt::game::structured;

namespace {

// Drops one use of the reference-counted string whose characters are at `text` (header 0xC bytes before them; the static
// empty one at 0x08D74FD0 is never freed). `scratch` is a stack slot for the deallocation.
static void release_string_441(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    give(ctx, &g_empty_string_sentinel);
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_08C01DFC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C01DFC;

// Erases the bytes [first, last) of the buffer whose end is at buffer+4: moves the tail down, runs 0x08C01DDC on what is left over and returns first.
GT_FUNCTION(0x08C01DFCu, erase_byte_range, Void, (Game &game, Ptr<Object_088219F8> buffer, Ptr<u8> first, Ptr<u8> last)) {
    GT_FRAME(0x30u);
    const u32 removed = last - first;
    const u32 tail = buffer->end - last;
    gt_libc_memmove(game, first, last, tail);
    do_nothing_2(game, address_of(first[tail]), buffer->end);
    buffer->end = buffer->end - removed;
}

// Calls two member-function pointers of the entry (+0x14/+0x18, then +0x1C/+0x20) starting at the object *source, formats the
// float the second returns into a temporary string (0x08B8C5AC) and assigns it to destination. The fifth argument goes through 0x08AA2A30.
GT_FUNCTION(0x08C054C4u, Class_08CCF5C8_get_indexed_float, Word, (Game &game, Ptr<Object_08C054C4> entry, u32 destination, Ptr<Object_08C054C4_2> source, u32, u32 key)) {
    GT_FRAME(0x30u);
    const u32 converted = get_held_integer(game, key);
    const u32 adjust = entry->adjust;
    const u32 base = source->base;
    const u32 member = entry->member;
    const Ptr<Object_08C054C4_object> object = base + static_cast<u32>(signed_of(adjust) >> 1);
    u32 function = member;
    if ((adjust & 1u) != 0u) {
        const Ptr<Object_08C054C4_slot> slot = object->method_table + member;
        function = slot->f0;
    }
    const u32 owner = call_address(game, function, {object, adjust, member, function}).v0;

    const u32 next_adjust = entry->next_adjust;
    const Ptr<Object_08C054C4_next_object> next_object = owner + static_cast<u32>(signed_of(next_adjust) >> 1);
    u32 next_function;
    if ((next_adjust & 1u) != 0u) {
        const u32 offset = entry->offset;
        next_function = word(game, next_object->method_table + offset);
    } else {
        next_function = entry->offset;
    }
    low_word_before(game, next_function);
    const float value = call_pointer(game, next_function, {next_object, converted}).f0;

    GT_LOCAL(u32, text, 0u);
    assign_float_value(game, address_of(text), value);
    if (destination != address_of(text)) gt_core_holder_reset(game, destination, text);
    return gt_core_holder_destroy(game, &text);
}

// Calls two member-function pointers of the entry (+0x14/+0x18, then +0x1C/+0x20) starting at object `base`, turns the second
// result into a value at `result` (0x08B88F44) and returns `result`.
GT_FUNCTION(0x08C0632Cu, Class_08CCF460_get_chained_member_string, Word, (Game &game, u32 result, Ptr<Object_08C0632C_1> entry, u32 base)) {
    GT_FRAME(0x10u);
    const u32 adjust = entry->f18;
    const Ptr<Object_08C0632C_object> object = base + static_cast<u32>(signed_of(adjust) >> 1);
    const u32 member = entry->member;
    u32 function = member;
    if ((adjust & 1u) != 0u) function = word(game, object->method_table + member);
    const u32 owner = call_pointer(game, function, {object, member}).v0;

    const u32 next_adjust = entry->f20;
    const Ptr<Object_08C0632C_next_object> next_object = owner + static_cast<u32>(signed_of(next_adjust) >> 1);
    u32 next_function;
    if ((next_adjust & 1u) != 0u) {
        const u32 offset = entry->f1C;
        next_function = word(game, next_object->f0 + offset);
    } else {
        next_function = entry->f1C;
    }
    const Ptr<u32> value = call_pointer(game, next_function, {next_object, owner}).v0;
    String_copy(game, result, value);
    return result;
}

// Calls 0x089641C4(element, extra) for each 16-byte element of [first, end).
GT_FUNCTION(0x08C06634u, fill_vector4_range, Void, (Game &game, u32 first, u32 end, u32 extra)) {
    GT_FRAME(0x10u);
    for (u32 element = first; element != end; element += 0x10u) Vector4_assign(game, element, extra);
}

// Destructor: sets the vtable 0x08CCFC90, destroys the members at +0x30 and +0x20, runs 0x089D6684 and ends in 0x08B64654.
GT_FUNCTION(0x08C0C2C4u, Class_08CCFC90_destroy_and_free, Void, (Game &game, Ptr<Object_089F7908> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CCFC90;
        destroy_range_and_free(game, self + 0x30u);
        destroy_range_and_free(game, self + 0x20u);
        func_089D6684(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

// Builds a temporary from block+4 (0x089FA424), then calls two member-function pointers of the entry (+0x14/+0x18, then
// +0x1C/+0x20) starting at the object *source; the second gets the 0x08AA2A30 result of the block and the temporary.
GT_FUNCTION(0x08C0C518u, Class_08CCFD40_invoke_setter_with_color, Void, (Game &game, Ptr<Object_08C0C3EC> entry, u32, Ptr<Object_08C0C518_2> source, u32, Ptr<Object_08C0C518_4> block)) {
    GT_FRAME(0x30u);
    const u32 converted = get_held_integer(game, block);
    GT_LOCAL(Object_089F9D80, text, 0u);
    construct_from_color_values(game, &text, address_of(block->color));
    const u32 first_adjust = entry->first_adjust;
    const u32 base = source->base;
    const u32 first_member = entry->first_member;
    const Ptr<Object_08C0C518_object> first_object = base + static_cast<u32>(signed_of(first_adjust) >> 1);
    u32 first_function = first_member;
    if ((first_adjust & 1u) != 0u) {
        const Ptr<Object_08C0C518_slot> slot = first_object->f0 + first_member;
        first_function = slot->first_function;
    }
    const u32 owner = call_address(game, first_function, {first_object, first_adjust, first_member, first_function}).v0;

    const u32 second_adjust = entry->second_adjust;
    const Ptr<Object_08C0C518_next_object> second_object = owner + static_cast<u32>(signed_of(second_adjust) >> 1);
    u32 second_function;
    if ((second_adjust & 1u) != 0u) {
        const u32 table_offset = entry->table_offset;
        second_function = word(game, second_object->f0 + table_offset);
    } else {
        second_function = entry->table_offset;
    }
    call_pointer(game, second_function, {second_object, converted, address_of(text)});
    destroy_range_and_free(game, pointer_cast<Object_089F9B34>(&text));
}

// Calls 0x08C0E654(element, skipped) for every 12-byte element of [first, end) except `skipped`.
GT_FUNCTION(0x08C0E814u, fill_vector_range, Void, (Game &game, Ptr<Object_08C0DCF0> first, Ptr<Object_08C0DCF0> end, u32 skipped)) {
    GT_FRAME(0x10u);
    if (first == end) return;
    for (Ptr<Object_08C0DCF0> element = first; element != end; ++element) {
        if (element != skipped) {
            assign_element_vector(game, element, skipped);
        }
    }
}

// Calls two member-function pointers of the entry (+0x14/+0x18, then +0x1C/+0x20) starting at the object *source, converts the
// second result to a string and then to a second one (0x08B88F44, 0x08BE9EEC), assigns that to destination and frees both.
GT_FUNCTION(0x08C0FC84u, Class_08CCFE20_get_bound_string, Void, (Game &game, Ptr<Object_08C0FC84> accessor_entry, u32 destination_holder, Ptr<Object_08C0FC84_2> source_pointer)) {
    const Ptr<Object_08C0FC84> entry = accessor_entry;
    const u32 destination = destination_holder;
    const Ptr<Object_08C0FC84_2> source = source_pointer;
    GT_FRAME(0x20u);
    const u32 adjust = entry->f18;
    const u32 base = source->base;
    const u32 member = entry->f14;
    const Ptr<Object_08C0FC84_object> object = base + static_cast<u32>(signed_of(adjust) >> 1);
    u32 function = member;
    if ((adjust & 1u) != 0u) function = word(game, object->base + member);
    const u32 owner = call_pointer(game, function, {object, member, base}).v0;

    const u32 next_adjust = entry->next_adjust;
    u32 next_function;
    if ((next_adjust & 1u) != 0u) {
        const Ptr<Object_08C0FC84_adjusted> adjusted = owner + static_cast<u32>(signed_of(next_adjust) >> 1);
        const u32 table = adjusted->f0;
        next_function = word(game, table + entry->next_function_offset);
    } else {
        next_function = entry->next_function_offset;
    }
    const u32 next_object = owner + static_cast<u32>(signed_of(next_adjust) >> 1);
    const Ptr<u32> value = call_address(game, next_function, {next_object, next_adjust, owner}).v0;

    GT_LOCAL(u32, text, 4u);
    GT_LOCAL(u32, name, 8u);
    String_copy(game, pointer_cast<Object_08B88F44>(&text), value);
    assign_string_value(game, address_of(name), &text);
    const u32 characters = name;
    if (destination != address_of(name)) gt_core_holder_reset(game, destination, characters);
    gt_core_holder_destroy(game, &name);
    release_string_441(game.rt, game.ctx, text, frame.at(0u));
}

// Calls 0x089FB570(element, extra) for each 16-byte element of [first, end).
GT_FUNCTION(0x08C1222Cu, fill_element_range, Void, (Game &game, Ptr<Object_089F9B34> first, u32 end, Ptr<Object_089F7BD4_1> extra)) {
    GT_FRAME(0x10u);
    for (u32 element = first; element != end; element += 0x10u) assign_element_vector_and_word(game, element, extra);
}

// std::vector<float> (begin, end, capacity end at +0/+4/+8): inserts *value at position, doubling the storage when it is full.
GT_FUNCTION(0x08C13880u, insert_float_into_vector, Void, (Game &game, Ptr<Object_08C13880> vector, Ptr<Object_08BEF140> position, Ptr<float> value)) {
    GT_FRAME(0x40u);
    Ptr<Object_08A09824_end> end = vector->end;
    const u32 capacity_end = vector->capacity;
    if (end != capacity_end) {
        if (end != 0u) {
            end->f0 = float_at(game, end - 4u);
            end = vector->end;
        }
        vector->end = end + 4u;
        const u32 moved_bytes = (end - 4u - position) & ~3u;
        const float inserted = *value;
        gt_libc_memmove(game, end - moved_bytes, pointer_cast<u8>(position), moved_bytes);
        position->f0 = inserted;
        return;
    }
    u32 size = static_cast<u32>(signed_of(end - vector->begin) >> 2);
    if (size == 0x3FFFFFFFu) size = static_cast<u32>(throw_length_error(game, text_08CA91F0));
    u32 new_bytes = 4u;
    if (size != 0u) {
        const u32 doubled = size * 2u;
        const bool overflow = doubled < size;
        new_bytes = overflow ? 0xFFFFFFFCu : doubled * 4u;
    }
    const Ptr<Object_08BEF140> storage = allocate_memory(game, new_bytes, 4u);
    const Ptr<Object_08C13880_gap> gap = copy_float_range_for_push_back(game, address_of(vector->begin->f0), position, storage);
    if (gap != 0u) gap->f0 = *value;
    const Ptr<Object_08A09824_end> new_end = copy_float_range_for_push_back(game, address_of(position->f0), vector->end, address_of(gap->f4));
    func_08BEF140(game, vector->begin, vector->end);
    const Ptr<Object_08BEF140> old_storage = vector->begin;
    if (old_storage != 0u) free_memory(game, old_storage);
    vector->capacity = storage + new_bytes;
    vector->end = new_end;
    vector->begin = storage;
}

// Destroys and frees the 0x10-byte object given as the second argument (0x08B5C094, weak release of +0xC, string at +8);
// returns its first word as it was on entry.
GT_FUNCTION(0x08C18DDCu, destroy_and_free_node_2, Void, (Game &game, u32, Ptr<Object_08C18DDC_1> object)) {
    GT_FRAME(0x20u);
    func_08B5C094(game, pointer_cast<Object_08B5C094>(object));
    const u32 owned = object->key;
    if (owned != 0u) gt_core_object_release_weak(game, owned);
    release_string_441(game.rt, game.ctx, object->string, frame.at(0u));
    free_memory(game, object);
}

// Allocates a 0x14-byte object, initialises it with 0x08C1A5EC from the word at +0xC of the argument and 0.0f, and returns it.
GT_FUNCTION(0x08C1A62Cu, Class_08CD1D40_create_from_member_with_zero_float, Word, (Game &game, Ptr<Object_08C1A1E4> self)) {
    GT_FRAME(0x10u);
    const u32 source = self->member;
    const Ptr<Object_08C1A5EC> object = static_cast<u32>(operator_new(game, 0x14u));
    Class_08CD1D58_construct(game, object, source, 0.0f);
    return object;
}

} // namespace gt::game
