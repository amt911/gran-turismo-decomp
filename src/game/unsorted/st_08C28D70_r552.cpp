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
GT_FUNCTION(0x08C2E514u, func_08C2E514, Void, (Game &game, Ptr<Object_08808608> a0, Ptr<u32> a1, u32 a2)) {
    const Ptr<Object_08808608> first = a0;
    const Ptr<u32> middle = a1;
    const u32 last = a2;
    if (first == middle) return;
    if (last == middle) {
        return;
    }
    Frame frame(game, 0x60u);
    const s32 total = static_cast<s32>(last - first) >> 2;
    const s32 k = static_cast<s32>(middle - first) >> 2;
    const s32 l = total - k;
    put(game, frame.at(0x1Cu), static_cast<u32>(k));
    put(game, frame.at(0x18u), static_cast<u32>(l));
    if (k == l) {
        func_08C2E14C(game, first, middle, middle);
        return;
    }
    const s32 divisor = static_cast<s32>(func_08BF8BD4(game, static_cast<u32>(total), static_cast<u32>(k)));
    if (divisor <= 0) return;
    const u32 step = static_cast<u32>(k) * 4u;
    const u32 other_step = static_cast<u32>(l) * 4u;
    const bool forwards = k < l;
    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(0x10u), last - step);
    put(game, frame.at(0x20u), forwards ? 1u : 0u);
    u32 cursor = first;
    u32 forward_limit = first + other_step;
    do {
        func_08A76ABC(game, frame.at(0u), cursor);
        Ptr<Object_08808608> resting = cursor;
        if (forwards) {
            const s32 cycles = l / divisor;
            if (cycles > 0) {
                Ptr<Object_08808608> p = cursor;
                for (s32 j = 0; j != cycles; ++j) {
                    if (p > forward_limit) {
                        const Ptr<Object_08808608> back = p - other_step;
                        if (back != p) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(p), back->f0[0u]);
                        p = back;
                    }
                    const Ptr<Object_08808608> next = p + step;
                    if (next != p) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(p), next->f0[0u]);
                    p = next;
                }
                resting = p;
            }
        } else {
            const s32 cycles = k / divisor - 1;
            if (cycles > 0) {
                Ptr<Object_08808608> p = cursor;
                for (s32 j = 0; j != cycles; ++j) {
                    const u32 limit = word(game, frame.at(0x10u));
                    if (p < limit) {
                        const Ptr<Object_08808608> next = p + step;
                        if (p != next) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(p), next->f0[0u]);
                        p = next;
                    }
                    const Ptr<Object_08808608> back = p - other_step;
                    if (p != back) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(p), back->f0[0u]);
                    p = back;
                }
                resting = p;
            }
        }
        if (resting != frame.at(0u)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(resting), word(game, frame.at(0u)));
        const u32 cycle = word(game, frame.at(0x14u)) + 1u;
        cursor += 4u;
        put(game, frame.at(0x14u), cycle);
        gt_core_holder_destroy(game, frame.at(0u));
        forward_limit += 4u;
    } while (static_cast<u32>(divisor) != word(game, frame.at(0x14u)));
}

} // namespace gt::game
