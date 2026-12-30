// Structured rewrites of functions from 08C28D70 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Gcd-cycle rotate of the 4-byte reference-counted elements in [first, last) about middle; first == middle returns with
// v0 untouched, last == middle returns last - first. Swaps go through 0x08A5BAD8, the temporary is copied by
// 0x08A76ABC and destroyed by 0x08A5B9EC.
GT_FUNCTION(0x08C2E514u, rotate_holder_range, Void, (Game &game, Ptr<u32> first, Ptr<u32> middle, u32 last)) {
    if (first == middle) return;
    if (last == middle) {
        return;
    }
    GT_FRAME(0x60u);
    const s32 total = static_cast<s32>(last - first) >> 2;
    const s32 left_count = static_cast<s32>(middle - first) >> 2;
    const s32 right_count = total - left_count;
    put(game, frame.at(0x1Cu), static_cast<u32>(left_count));
    put(game, frame.at(0x18u), static_cast<u32>(right_count));
    if (left_count == right_count) {
        swap_holder_ranges(game, first, middle, middle);
        return;
    }
    const s32 divisor = static_cast<s32>(compute_gcd(game, static_cast<u32>(total), static_cast<u32>(left_count)));
    if (divisor <= 0) return;
    const u32 left_bytes = static_cast<u32>(left_count) * 4u;
    const u32 right_bytes = static_cast<u32>(right_count) * 4u;
    const bool forwards = left_count < right_count;
    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(0x10u), last - left_bytes);
    put(game, frame.at(0x20u), forwards ? 1u : 0u);
    u32 cycle_start = first;
    u32 forward_limit = first + right_bytes;
    do {
        Holder_copy_3(game, frame.at(0u), cycle_start);
        Ptr<u32> hole = cycle_start;
        if (forwards) {
            const s32 steps = right_count / divisor;
            if (steps > 0) {
                Ptr<u32> current = cycle_start;
                for (s32 step = 0; step != steps; ++step) {
                    if (current > forward_limit) {
                        const Ptr<u32> back = current - right_bytes;
                        if (back != current) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(current), *back);
                        current = back;
                    }
                    const Ptr<u32> next = current + left_bytes;
                    if (next != current) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(current), *next);
                    current = next;
                }
                hole = current;
            }
        } else {
            const s32 steps = left_count / divisor - 1;
            if (steps > 0) {
                Ptr<u32> current = cycle_start;
                for (s32 step = 0; step != steps; ++step) {
                    const u32 backward_limit = word(game, frame.at(0x10u));
                    if (current < backward_limit) {
                        const Ptr<u32> next = current + left_bytes;
                        if (current != next) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(current), *next);
                        current = next;
                    }
                    const Ptr<u32> back = current - right_bytes;
                    if (current != back) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(current), *back);
                    current = back;
                }
                hole = current;
            }
        }
        if (hole != frame.at(0u)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(hole), word(game, frame.at(0u)));
        const u32 cycles_done = word(game, frame.at(0x14u)) + 1u;
        cycle_start += 4u;
        put(game, frame.at(0x14u), cycles_done);
        gt_core_holder_destroy(game, frame.at(0u));
        forward_limit += 4u;
    } while (static_cast<u32>(divisor) != word(game, frame.at(0x14u)));
}

} // namespace gt::game
