// Structured rewrites of functions from 08C05DAC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/08C2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C05DAC {

using namespace gt::game::structured;

namespace {

// The code address of a member function pointer {function, adjust} on `object`: with the low bit of adjust set, `function` is
// an offset into the table at +0 of the adjusted object.
static u32 member_function_r551(Runtime &rt, u32 object, u32 adjust, u32 function) {
    const u32 target = object + static_cast<u32>(signed_of(adjust) >> 1);
    if ((adjust & 1u) != 0u) return word(rt, word(rt, target) + function);
    return function;
}

} // namespace

} // namespace st_08C05DAC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C05DAC;

// Calls the member at self+0x14/+0x18 on holder[0] + (adjust >> 1), then the member at self+0x1C/+0x20 on its answer, which
// writes a temporary string; builds a holder from it, assigns that to `output` and releases both. a0 = self, a1 = output, a2 = holder.
GT_FUNCTION(0x08C05DACu, Class_08CCF4A8_get_bound_string, Void, (Game &game, Ptr<Object_08C04620> self, u32 output, Ptr<Object_08C05DAC_2> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const u32 adjust = self->adjust;
    const u32 object = holder->f0;
    const u32 function = self->function;
    const u32 receiver = object + static_cast<u32>(signed_of(adjust) >> 1);
    const u32 answer = call_pointer(game, member_function_r551(game, object, adjust, function), {receiver, function, object}).v0;
    const u32 second_adjust = self->second_adjust;
    const u32 second_target = member_function_r551(game, answer, second_adjust, self->second_function);
    const u32 second_receiver = answer + static_cast<u32>(signed_of(second_adjust) >> 1);
    call_pointer(game, second_target, {address_of(local_4), second_receiver, answer});
    assign_string_value(game, address_of(local_8), &local_4);
    if (output != address_of(local_8)) gt_core_holder_reset(game, output, local_8);
    gt_core_holder_destroy(game, &local_8);
    const u32 text = local_4;
    const u32 header = text - 0xCu;
    if (header == &g_empty_string_sentinel) {  // the shared empty string is not counted
        return;
    }
    if (signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) {
        String_free_block(game, header);
    }
}

// Inserts a copy of the 0xC-byte value at position in the vector {begin, end, capacity end}, doubling the storage when full.
// a0 = vector, a1 = position, a2 = value.
GT_FUNCTION(0x08C1FC90u, insert_twelve_byte_record, Word, (Game &game, Ptr<Object_08A61C58_1> vector, Ptr<Object_08C1FC40> position, Ptr<Object_08C1FC90_2> value)) {
    GT_FRAME(0x30u);
    Ptr<Object_08C1FC40> end = vector->end;
    if (end != vector->capacity) {
        if (end != 0u) {
            const u32 third = word(game, end - 4u);
            const u32 second = word(game, end - 8u);
            const u32 first = word(game, end - 0xCu);
            end->records[0u].f8 = third;
            end->records[0u].f0 = first;
            end->records[0u].f4 = second;
            end = vector->end;
        }
        const Ptr<Object_08C1FC90_destination> last = end - 0xCu;
        // Exact division by 12: a shift, then the inverse of 3 modulo 2^32 (not the same as / 12 for a stray position).
        const s32 moves = signed_of(static_cast<u32>(signed_of(last - position) >> 2) * 0xAAAAAAABu);
        vector->end = end + 0xCu;
        const u32 third = value->f8;
        const u32 first = value->f0;
        const u32 second = value->f4;
        if (moves > 0) {
            Ptr<Object_08C1FC90_destination> destination = last;
            for (s32 i = 0; i < moves; ++i) {
                const Ptr<Object_08C1FC90_destination> source = destination - 0xCu;
                const u32 moved_first = source->f0;
                const u32 moved_second = source->f4;
                const u32 moved_third = source->f8;
                destination->f0 = moved_first;
                destination->f4 = moved_second;
                destination->f8 = moved_third;
                destination = source;
            }
        }
        position->records[0u].f4 = second;
        position->records[0u].f0 = first;
        position->records[0u].f8 = third;
        return first;
    }

    u32 size = static_cast<u32>(signed_of(end - vector->begin) >> 2) * 0xAAAAAAABu;
    if (size == 0x15555555u) size = static_cast<u32>(throw_length_error(game, text_08CB026C));
    const u32 capacity = size == 0u ? 1u : size * 2u;
    const u32 bytes = size != 0u && capacity < size ? 0xFFFFFFFCu : capacity * 12u;
    const Ptr<Object_08C1FC40> storage = allocate_memory(game, bytes, 4u);
    const Ptr<Object_08C1FC90_slot> slot = copy_twelve_byte_records(game, vector->begin, position, storage);
    if (slot != 0u) {
        const u32 third = value->f8;
        const u32 first = value->f0;
        const u32 second = value->f4;
        slot->f8 = third;
        slot->f0 = first;
        slot->f4 = second;
    }
    const Ptr<Object_08C1FC40> new_end = copy_twelve_byte_records(game, position, vector->end, address_of(slot->fC));
    func_08C1FC40(game, vector->begin, vector->end);
    const Ptr<Object_08C1FC40> begin = vector->begin;
    if (begin != 0u) free_memory(game, begin);
    vector->capacity = storage + bytes;
    vector->end = new_end;
    vector->begin = storage;
    return storage + bytes;
}

// Builds a 0x24-byte object for `owner` (second argument), copies into it the two words of `range` (third) and of `pair`
// (fourth), wraps it in a holder and hands that holder to the first argument.
GT_FUNCTION(0x08C28418u, register_method_object_property, Word, (Game &game, Ptr<Object_08808D54> self, u32 owner, Ptr<Object_08C28418_2> range, Ptr<Object_08C28418_3> pair)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A7C5C8_1, local_4, 4u);
    const u32 range_second = range->range_second;
    const u32 range_first = range->f0;
    const u32 pair_first = pair->f0;
    const u32 pair_second = pair->f4;
    const Ptr<Object_08C28218> object = allocate_memory(game, 0x24u, 4u);
    Class_08CD4120_construct(game, address_of(object->method_table), owner);
    object->method_table = methods_08CD4180;
    object->range_second = range_second;
    object->range_first = range_first;
    object->pair_second = pair_second;
    object->pair_first = pair_first;
    local_0 = object;
    // a3 still holds the upper half of the address 0x08B867AC the original compares against.
    func_08A5D414(game, &local_4.value_holder, address_of(local_0));
    call_method_with_resolved_value(game, self, &local_4);
    return gt_core_holder_destroy(game, &local_4.value_holder);
}

} // namespace gt::game
