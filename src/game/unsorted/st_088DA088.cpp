// Structured rewrites of functions from 088DA088 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// func_088DA088(self): if self->+0x5CC is null, answer it (0); otherwise tail-call its virtual slot +0x48 with the object.
GT_FUNCTION(0x088DA088u, func_088DA088, Void, (Game &game, u32 self)) {
    const u32 inner = word(game, self + 0x5CCu);
    if (inner == 0u) return;
    call_address(game, word(game, word(game, inner) + 0x48u), {inner});
}

// func_088DA288(self): compares the 64-bit pair at self+0xA8/+0xAC with 0x088D9C70(self); a non-zero pair that is smaller
// answers 1, anything else (or a zero pair) answers 0.
GT_FUNCTION(0x088DA288u, func_088DA288, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 low = word(game, self + 0xA8u);
    const u32 high = word(game, self + 0xACu);
    if ((low | high) == 0u) {
        return 0u;
    }
    const u64 now = func_088D9C70(game, self);
    const bool smaller = high < static_cast<u32>(now >> 32) || (high == static_cast<u32>(now >> 32) && low < static_cast<u32>(now));
    return smaller ? 1u : 0u;
}

// func_088DA3EC(self): when self->+0x640 is set, answers 0x088E672C(inner, 0); otherwise 1.
GT_FUNCTION(0x088DA3ECu, func_088DA3EC, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 inner = word(game, self + 0x640u);
    if (inner == 0u) {
        return 1u;
    }
    return func_088E672C(game, inner, 0u);
}

// func_088DA4B8(self) -> 64-bit pair: the words at self->+0x130 + 0x20 and +0x24.
GT_FUNCTION(0x088DA4B8u, func_088DA4B8, DoubleWord, (Game &game, u32 self)) {
    const u32 inner = word(game, self + 0x130u);
    return pair(word(game, inner + 0x20u), word(game, inner + 0x24u));
}

// func_088DAF90(self): -1 unless self->+0x14 is set and the byte at self+0x1E is non-zero; then 0x088FE620(inner).
GT_FUNCTION(0x088DAF90u, func_088DAF90, Word, (Game &game, u32 self, u32 a1)) {
    const u32 inner = word(game, self + 0x14u);
    if (inner == 0u) {
        return 0xFFFFFFFFu;
    }
    if (u8_at(game, self + 0x1Eu) == 0u) {
        return 0xFFFFFFFFu;
    }
    return func_088FE620(game, inner, a1);
}

// func_088DB09C(self) -> 64-bit pair: the words at self->+0x130 + 0x40 and +0x44.
GT_FUNCTION(0x088DB09Cu, func_088DB09C, DoubleWord, (Game &game, u32 self)) {
    const u32 inner = word(game, self + 0x130u);
    return pair(word(game, inner + 0x40u), word(game, inner + 0x44u));
}

// func_088DB958(self): when self->+0x640 is set, tail-calls 0x088E6548(inner); otherwise answers the field (0).
GT_FUNCTION(0x088DB958u, func_088DB958, Word, (Game &game, u32 self)) {
    const u32 inner = word(game, self + 0x640u);
    if (inner == 0u) return inner;
    return func_088E6548(game, inner);
}

// func_088DB974(self): when self->+0x640 is set, tail-calls 0x088E4380(inner); otherwise answers the field (0).
GT_FUNCTION(0x088DB974u, func_088DB974, Void, (Game &game, u32 self)) {
    const u32 inner = word(game, self + 0x640u);
    if (inner == 0u) return;
    func_088E4380(game, inner);
}

// func_088DC32C(self, flag, force): a clear flag or a null self->+0x640 answers 1. Otherwise waits while 0x088E4AA8(inner)
// is 0, delivering 0x088E4A20's answer (when it succeeds, through the virtual +0x70 of the object at self+0x148 and
// 0x088E49D0) or yielding to 0x08B1A844 / 0x08B2E2B8(1000); a failed wait answers 0. Stores 0x088D9C70(self)'s pair at
// self->+0x130 + 0x48/+0x4C; unless `force` is set, waits until the inner byte +0 is 0xFF. Then sends the pair from
// 0x088D5E80(self+4) to 0x088E6A9C(inner, 0, pair), sets the byte at self+0x5B5 and answers 1.
GT_FUNCTION(0x088DC32Cu, func_088DC32C, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    const u32 flag = a1 & 0xFFu;
    const bool force = (a2 & 0xFFu) != 0u;
    Frame frame(game, 0x10u);
    if (flag == 0u) {
        return 1u;
    }
    if (word(game, self + 0x640u) == 0u) {
        return 1u;
    }
    while (func_088E4AA8(game, word(game, self + 0x640u)) == 0u) {
        if (func_088E4A20(game, word(game, self + 0x640u)) == 0u) {
            const u32 object = word(game, self + 0x148u);
            const u32 queue = word(game, self + 0x640u);
            const u32 blocker = call_pointer(game, word(game, word(game, object) + 0x70u), {object}).v0;
            func_088E49D0(game, queue, blocker);
            put8(game, self + 0x5BCu, 0u);
            return 0u;
        }
        if (func_08B1A844(game) != 0u) {
            return 0u;
        }
        func_08B2E2B8(game, 0x3E8u);
    }
    const u32 target = word(game, self + 0x130u);
    const u64 done = func_088D9C70(game, self);
    put(game, target + 0x48u, static_cast<u32>(done));
    put(game, target + 0x4Cu, static_cast<u32>(done >> 32));
    if (!force) {
        while (u8_at(game, word(game, self + 0x130u)) == 0xFFu) {
            if (func_088E4A20(game, word(game, self + 0x640u)) == 0u) {
                return 0u;
            }
            if (func_08B1A844(game) != 0u) {
                return 0u;
            }
            func_08B2E2B8(game, 0x3E8u);
        }
    }
    const u32 queue = word(game, self + 0x640u);
    const u64 view = func_088D5E80(game, self + 4u);
    func_088E6A9C(game, queue, 0u, static_cast<u32>(view), static_cast<u32>(view >> 32));
    put8(game, self + 0x5B5u, 1u);
    return 1u;
}

} // namespace gt::game
