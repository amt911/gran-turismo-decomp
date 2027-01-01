// Structured rewrites of functions from 08BFA3E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08C3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Heap sift-down over 12-byte elements { value, string holder, flag byte }, then 0x08C35F34 sifts a copy of *a3 up.
// a0 = heap array, a1 = hole index, a2 = element count, a3 = the element being placed.
GT_FUNCTION(0x08C36114u, sift_down_heap_record, Void, (Game &game, Ptr<Object_08C35F34> heap, u32 start, u32 count, u32 input, u32)) {
    GT_FRAME(0x50u);
    put(game, frame.at(0x10u), start);
    put(game, frame.at(0x14u), input);
    u32 hole = start;
    u32 child = start * 2u + 2u;
    while (signed_of(child) < signed_of(count)) {
        const Ptr<Object_08C35F34> right = heap + child * 12u;
        const u32 left_index = child - 1u;
        const Ptr<Object_08C35F34> left = heap + left_index * 12u;
        Ptr<Object_08C36114_left_again> right_string = right->string_holder;
        if (right_string == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08C36114_left_again> left_string = left->string_holder;
        if (left_string == 0u) gt_core_null_object_check(game);
        const s32 right_length = signed_of(right_string->length);
        const s32 left_length = signed_of(left_string->length);
        u32 chosen_index = left_index;
        Ptr<Object_08C35F34> chosen = left;
        u32 value;
        if (right_length < left_length) {
            value = left->f0;
        } else {
            const Ptr<Object_08C36114_left_again> right_again = right->string_holder;
            if (right_again == 0u) gt_core_null_object_check(game);
            const Ptr<Object_08C36114_left_again> left_again = left->string_holder;
            if (left_again == 0u) gt_core_null_object_check(game);
            const s32 right_again_length = signed_of(right_again->length);
            const s32 left_again_length = signed_of(left_again->length);
            if (left_again_length < right_again_length) {
                value = right->f0;
                chosen_index = child;
                chosen = right;
            } else {
                const Ptr<u8> right_value = right->f0;
                const Ptr<u8> left_value = left->f0;
                if (signed_of(gt_libc_strcmp(game, right_value, left_value)) < 0) {
                    value = left_value;
                } else {
                    value = right_value;
                    chosen_index = child;
                    chosen = right;
                }
            }
        }
        const Ptr<Object_08C35F34> target = heap + hole * 12u;
        target->f0 = value;
        if (target + 4u != chosen + 4u) gt_core_holder_reset(game, target + 4u, chosen->string_holder);
        put8(game, target + 8u, u8_at(game, chosen + 8u));
        hole = chosen_index;
        child = chosen_index * 2u + 2u;
    }
    if (count == child) {
        const u32 last_index = child - 1u;
        const Ptr<Object_08C35F34> last = heap + last_index * 12u;
        const Ptr<Object_08C35F34> target = heap + hole * 12u;
        target->f0 = last->f0;
        if (target + 4u != last + 4u) gt_core_holder_reset(game, target + 4u, last->string_holder);
        put8(game, target + 8u, u8_at(game, last + 8u));
        hole = last_index;
    }
    // The element is read again from its stack slot around the calls.
    const Ptr<Object_08C36114_element> element = word(game, frame.at(0x14u));
    const u32 copy = frame.at(0u);
    const u32 copy_string = frame.at(4u);
    put(game, frame.at(0u), element->f0);
    func_08AAE214(game, copy_string, address_of(element->f4));
    const Ptr<Object_08C36114_element_again> element_again = word(game, frame.at(0x14u));
    const u32 top = word(game, frame.at(0x10u));
    put8(game, frame.at(8u), element_again->f8);
    sift_up_heap_record(game, heap, hole, top, copy, copy_string);
    gt_core_holder_destroy(game, copy_string);
}

} // namespace gt::game
