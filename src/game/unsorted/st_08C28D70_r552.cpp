// Structured rewrites of functions from 08C28D70 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C28D70_r552 {

using namespace gt::game::structured;

// Gcd-cycle rotate of the 4-byte reference-counted elements in [first, last) about middle; first == middle returns with
// v0 untouched, last == middle returns last - first. Swaps go through 0x08A5BAD8, the temporary is copied by
// 0x08A76ABC and destroyed by 0x08A5B9EC.
void func_08C2E514(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0), middle = argument(ctx, 1), last = argument(ctx, 2);
    if (first == middle) return;
    if (last == middle) {
        give(ctx, last - first);
        return;
    }
    GuestFrame frame(ctx, 0x60u);
    const s32 total = static_cast<s32>(last - first) >> 2;
    const s32 k = static_cast<s32>(middle - first) >> 2;
    const s32 l = total - k;
    put(rt, frame.at(0x1Cu), static_cast<u32>(k));
    put(rt, frame.at(0x18u), static_cast<u32>(l));
    if (k == l) {
        call(rt, ctx, 0x08C2E14Cu, {first, middle, middle});
        return;
    }
    const s32 divisor = static_cast<s32>(call(rt, ctx, 0x08BF8BD4u, {static_cast<u32>(total), static_cast<u32>(k)}));
    if (divisor <= 0) return;
    const u32 step = static_cast<u32>(k) * 4u, other_step = static_cast<u32>(l) * 4u;
    const bool forwards = k < l;
    put(rt, frame.at(0x14u), 0u);
    put(rt, frame.at(0x10u), last - step);
    put(rt, frame.at(0x20u), forwards ? 1u : 0u);
    u32 cursor = first, forward_limit = first + other_step;
    do {
        call(rt, ctx, 0x08A76ABCu, {frame.at(0u), cursor});
        u32 resting = cursor;
        if (forwards) {
            const s32 cycles = l / divisor;
            if (cycles > 0) {
                u32 p = cursor;
                for (s32 j = 0; j != cycles; ++j) {
                    if (p > forward_limit) {
                        const u32 back = p - other_step;
                        if (back != p) call(rt, ctx, 0x08A5BAD8u, {p, word(rt, back)});
                        p = back;
                    }
                    const u32 next = p + step;
                    if (next != p) call(rt, ctx, 0x08A5BAD8u, {p, word(rt, next)});
                    p = next;
                }
                resting = p;
            }
        } else {
            const s32 cycles = k / divisor - 1;
            if (cycles > 0) {
                u32 p = cursor;
                for (s32 j = 0; j != cycles; ++j) {
                    const u32 limit = word(rt, frame.at(0x10u));
                    if (p < limit) {
                        const u32 next = p + step;
                        if (p != next) call(rt, ctx, 0x08A5BAD8u, {p, word(rt, next)});
                        p = next;
                    }
                    const u32 back = p - other_step;
                    if (p != back) call(rt, ctx, 0x08A5BAD8u, {p, word(rt, back)});
                    p = back;
                }
                resting = p;
            }
        }
        if (resting != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {resting, word(rt, frame.at(0u))});
        const u32 cycle = word(rt, frame.at(0x14u)) + 1u;
        cursor += 4u;
        put(rt, frame.at(0x14u), cycle);
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
        forward_limit += 4u;
    } while (static_cast<u32>(divisor) != word(rt, frame.at(0x14u)));
}

} // namespace st_08C28D70_r552
} // namespace gt::game

GT_DECOMP(0x08C2E514u, gt::game::st_08C28D70_r552::func_08C2E514, gt::ReturnKind::Word);
