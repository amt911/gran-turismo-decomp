// Functions that share the helpers of this file.
#include "gt/globals/08CA8.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void element_copy_value(Game &game, u32 dest, u32 source) {
    const u32 first = word(game, source + 4u);
    const u32 second = word(game, source + 8u);
    const float f0 = float_at(game, source + 0xCu);
    const float f1 = float_at(game, source + 0x10u);
    const float f2 = float_at(game, source + 0x14u);
    const float f3 = float_at(game, source + 0x18u);
    const float f4 = float_at(game, source + 0x1Cu);
    put(game, dest + 4u, first);
    put(game, dest + 8u, second);
    put_float(game, dest + 0xCu, f0);
    put_float(game, dest + 0x10u, f1);
    put_float(game, dest + 0x14u, f2);
    put_float(game, dest + 0x18u, f3);
    put_float(game, dest + 0x1Cu, f4);
}

} // namespace

GT_FUNCTION(0x08C0D100u, insert_record, Void, (Game &game, Ptr<Object_08BE5A78> vector, Ptr<Object_089F7908> position, Ptr<Object_08BE5988> value)) {
    constexpr u32 kElementLimit = 0x3FFFFFFu;
    constexpr u32 kElementSize = 0x40u;
    constexpr u32 kElementVtable = methods_08CCFC90;
    GT_FRAME(0x80u);
    GT_LOCAL(Object_089F7BD4_1, local_24, 0x24u);
    GT_LOCAL(Object_089F9B34, local_34, 0x34u);
    Ptr<Object_089F7908> end = pointer_cast<Object_089F7908>(vector->end);
    if (end == vector->capacity) {
        // Full: 2 * size elements (0x40 bytes when empty), the element at position, then the tail.
        const Ptr<Object_08BE5988> begin = pointer_cast<Object_08BE5988>(vector->begin);
        s32 size = static_cast<s32>(end - begin) >> 6;
        if (static_cast<u32>(size) == kElementLimit) {
            // std::__throw_length_error("vector::_M_insert_aux"): does not return.
            throw_length_error(game, text_08CA85BC);
            return;
        }
        u32 bytes;
        if (size == 0) {
            bytes = kElementSize;
        } else {
            const u32 doubled = static_cast<u32>(size) << 1;
            bytes = doubled < static_cast<u32>(size) ? 0u - kElementSize : doubled << 6;
        }
        const Ptr<Object_08BE5988> fresh = allocate_memory(game, bytes, 4u);
        const Ptr<Object_08C0D100_constructed> constructed = copy_entry_range_3(game, pointer_cast<Object_08BE7828>(vector->begin), position, fresh);
        if (constructed != 0u) {
            element_copy_value(game, constructed, value);
            constructed->f0 = kElementVtable;  // delay slot of the first call
            copy_color_array_storage(game, address_of(constructed->color_array), address_of(value->f20));
            copy_color_array_storage(game, constructed + 0x30u, value + 0x30u);
        }
        const Ptr<Object_089F7908> end_stale = pointer_cast<Object_089F7908>(vector->end);
        const Ptr<Object_089F7908> copied_to = copy_entry_range_3(game, pointer_cast<Object_08BE7828>(position), end_stale, constructed + kElementSize);
        const Ptr<Object_08BE5988> begin_again = pointer_cast<Object_08BE5988>(vector->begin);
        destroy_64_byte_elements(game, begin_again, vector->end, frame.at(0u));
        const Ptr<Object_08BE5988> begin_final = pointer_cast<Object_08BE5988>(vector->begin);
        if (begin_final != 0u) {
            free_memory(game, begin_final);
        }
        const Ptr<Object_0897434C> new_end = fresh + bytes;
        vector->capacity = new_end;
        vector->end = pointer_cast<Object_08BECEAC_2>(copied_to);
        vector->begin = pointer_cast<Object_089A0774>(fresh);
        return;
    }
    if (end != 0u) {
        // Move the last element into the slot being appended, so the insert has a hole to shift into.
        const Ptr<Object_08C0D100_last> last = end - kElementSize;
        element_copy_value(game, end, last);
        end->method_table = kElementVtable;  // delay slot of the first call
        copy_color_array_storage(game, end + 0x20u, address_of(last->f20));
        copy_color_array_storage(game, end + 0x30u, last + 0x30u);
        end = pointer_cast<Object_089F7908>(vector->end);
    }
    vector->end = end + kElementSize;
    // The value's own copy on the frame: vtable at +4, its body from +8, members at +0x24 / +0x34.
    put(game, frame.at(4u), kElementVtable);
    put(game, frame.at(8u), value->f4);
    put(game, frame.at(0xCu), value->f8);
    for (u32 index = 0u; index < 5u; ++index)
        put_float(game, frame.at(0x10u + 4u * index), value->fC[index]);
    copy_color_array_storage(game, pointer_cast<Object_089F9B34>(&local_24), address_of(value->f20));
    copy_color_array_storage(game, &local_34, value + 0x30u);
    const Ptr<Object_089F7908> new_end = pointer_cast<Object_089F7908>(vector->end);
    const u32 hole = new_end - 2u * kElementSize;
    const s32 moves = static_cast<s32>(hole - position) >> 6;
    for (s32 index = 0; index < moves; ++index) {
        const Ptr<Object_08C0D100_target> target = hole - static_cast<u32>(index) * kElementSize;
        const Ptr<Object_08C0D100_source> source = hole - (static_cast<u32>(index) + 1u) * kElementSize;
        element_copy_value(game, target, source);
        assign_element_vector_and_word(game, address_of(target->f20), address_of(source->f20));
        assign_element_vector_and_word(game, target + 0x30u, address_of(source->f30));
    }
    position->fC = float_at(game, frame.at(0x10u));
    position->f10 = float_at(game, frame.at(0x14u));
    position->f4 = word(game, frame.at(8u));
    position->f14 = float_at(game, frame.at(0x18u));
    position->f18 = float_at(game, frame.at(0x1Cu));
    position->f1C = float_at(game, frame.at(0x20u));
    position->f8 = word(game, frame.at(0xCu));
    assign_element_vector_and_word(game, position + 0x20u, &local_24);
    assign_element_vector_and_word(game, position + 0x30u, pointer_cast<Object_089F7BD4_1>(&local_34));
    put(game, frame.at(4u), kElementVtable);
    destroy_range_and_free(game, &local_34);
    destroy_range_and_free(game, pointer_cast<Object_089F9B34>(&local_24));
    func_089D6684(game, frame.at(4u));
}

} // namespace gt::game
