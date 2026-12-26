// Structured rewrites of functions from 08BFA3E0 on, in address order (each was a register-style body before; same address, same behaviour).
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
GT_FUNCTION(0x08C36114u, func_08C36114, Void, (Game &game, u32 heap, u32 start, u32 count, u32 input, u32)) {
    Frame frame(game, 0x50u);
    put(game, frame.at(0x10u), start);
    put(game, frame.at(0x14u), input);
    u32 hole = start;
    u32 child = start * 2u + 2u;
    while (signed_of(child) < signed_of(count)) {
        const u32 right = heap + child * 12u;
        const u32 left_index = child - 1u;
        const u32 left = heap + left_index * 12u;
        u32 right_string = word(game, right + 4u);
        if (right_string == 0u) gt_core_null_object_check(game);
        const u32 left_string = word(game, left + 4u);
        if (left_string == 0u) gt_core_null_object_check(game);
        const s32 right_length = s32_at(game, right_string + 0x14u);
        const s32 left_length = s32_at(game, left_string + 0x14u);
        u32 chosen_index = left_index;
        u32 chosen = left;
        u32 value;
        if (right_length < left_length) {
            value = word(game, left);
        } else {
            const u32 right_again = word(game, right + 4u);
            if (right_again == 0u) gt_core_null_object_check(game);
            const u32 left_again = word(game, left + 4u);
            if (left_again == 0u) gt_core_null_object_check(game);
            const s32 right_again_length = s32_at(game, right_again + 0x14u);
            const s32 left_again_length = s32_at(game, left_again + 0x14u);
            if (left_again_length < right_again_length) {
                value = word(game, right);
                chosen_index = child;
                chosen = right;
            } else {
                const u32 right_value = word(game, right);
                const u32 left_value = word(game, left);
                if (signed_of(gt_libc_strcmp(game, right_value, left_value)) < 0) {
                    value = left_value;
                } else {
                    value = right_value;
                    chosen_index = child;
                    chosen = right;
                }
            }
        }
        const u32 target = heap + hole * 12u;
        put(game, target, value);
        if (target + 4u != chosen + 4u) gt_core_holder_reset(game, target + 4u, word(game, chosen + 4u));
        put8(game, target + 8u, u8_at(game, chosen + 8u));
        hole = chosen_index;
        child = chosen_index * 2u + 2u;
    }
    if (count == child) {
        const u32 last_index = child - 1u;
        const u32 last = heap + last_index * 12u;
        const u32 target = heap + hole * 12u;
        put(game, target, word(game, last));
        if (target + 4u != last + 4u) gt_core_holder_reset(game, target + 4u, word(game, last + 4u));
        put8(game, target + 8u, u8_at(game, last + 8u));
        hole = last_index;
    }
    // The element is read again from its stack slot around the calls.
    const u32 element = word(game, frame.at(0x14u));
    const u32 copy = frame.at(0u);
    const u32 copy_string = frame.at(4u);
    put(game, frame.at(0u), word(game, element));
    func_08AAE214(game, copy_string, element + 4u);
    const u32 element_again = word(game, frame.at(0x14u));
    const u32 top = word(game, frame.at(0x10u));
    put8(game, frame.at(8u), u8_at(game, element_again + 8u));
    func_08C35F34(game, heap, hole, top, copy, copy_string);
    gt_core_holder_destroy(game, copy_string);
}

} // namespace gt::game
