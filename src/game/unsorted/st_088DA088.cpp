// Structured rewrites of functions from 088DA088 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/shared.hpp"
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
GT_FUNCTION(0x088DA088u, func_088DA088, Void, (Game &game, Ptr<Object_088DA088> self)) {
    const u32 inner = self->f5CC;
    if (inner == 0u) return;
    call_slot(game, inner, 0x48u, {inner});
}

// func_088DA288(self): compares the 64-bit pair at self+0xA8/+0xAC with 0x088D9C70(self); a non-zero pair that is smaller
// answers 1, anything else (or a zero pair) answers 0.
GT_FUNCTION(0x088DA288u, func_088DA288, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    const u32 low = self->fA8;
    const u32 high = self->fAC;
    if ((low | high) == 0u) {
        return 0u;
    }
    const u64 now = func_088D9C70(game, self);
    const bool smaller = high < static_cast<u32>(now >> 32) || (high == static_cast<u32>(now >> 32) && low < static_cast<u32>(now));
    return smaller ? 1u : 0u;
}

// func_088DA3EC(self): when self->+0x640 is set, answers 0x088E672C(inner, 0); otherwise 1.
GT_FUNCTION(0x088DA3ECu, func_088DA3EC, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088DE24C_2> inner = self->f5E8.f28.f2C.f4;
    if (inner == 0u) {
        return 1u;
    }
    return func_088E672C(game, inner, 0u);
}

// func_088DA4B8(self) -> 64-bit pair: the words at self->+0x130 + 0x20 and +0x24.
GT_FUNCTION(0x088DA4B8u, func_088DA4B8, DoubleWord, (Game &game, Ptr<Object_088DA4B8> self)) {
    const Ptr<Object_088DA4B8_inner> inner = self->f130;
    return pair(inner->f20, inner->f24);
}

// func_088DAF90(self): -1 unless self->+0x14 is set and the byte at self+0x1E is non-zero; then 0x088FE620(inner).
GT_FUNCTION(0x088DAF90u, func_088DAF90, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 key)) {
    const Ptr<Object_088CEF14_4> inner = word(game, self + 0x14u);
    if (inner == 0u) {
        return 0xFFFFFFFFu;
    }
    if (u8_at(game, self + 0x1Eu) == 0u) {
        return 0xFFFFFFFFu;
    }
    return func_088FE620(game, inner, key);
}

// func_088DB09C(self) -> 64-bit pair: the words at self->+0x130 + 0x40 and +0x44.
GT_FUNCTION(0x088DB09Cu, func_088DB09C, DoubleWord, (Game &game, Ptr<Object_088DB09C> self)) {
    const Ptr<Object_088DB09C_inner> inner = self->f130;
    return pair(inner->f40, inner->f44);
}

// func_088DB958(self): when self->+0x640 is set, tail-calls 0x088E6548(inner); otherwise answers the field (0).
GT_FUNCTION(0x088DB958u, func_088DB958, Word, (Game &game, Ptr<Object_088DB958> self)) {
    const Ptr<Object_088DE24C_2> inner = self->f640;
    if (inner == 0u) return inner;
    return func_088E6548(game, inner);
}

// func_088DB974(self): when self->+0x640 is set, tail-calls 0x088E4380(inner); otherwise answers the field (0).
GT_FUNCTION(0x088DB974u, func_088DB974, Void, (Game &game, Ptr<Object_08865F04_2> self)) {
    const Ptr<Object_088DE24C_2> inner = self->f5E8.f28.f2C.f4;
    if (inner == 0u) return;
    func_088E4380(game, inner);
}

// func_088DC32C(self, flag, force): a clear flag or a null self->+0x640 answers 1. Otherwise waits while 0x088E4AA8(inner)
// is 0, delivering 0x088E4A20's answer (when it succeeds, through the virtual +0x70 of the object at self+0x148 and
// 0x088E49D0) or yielding to 0x08B1A844 / 0x08B2E2B8(1000); a failed wait answers 0. Stores 0x088D9C70(self)'s pair at
// self->+0x130 + 0x48/+0x4C; unless `force` is set, waits until the inner byte +0 is 0xFF. Then sends the pair from
// 0x088D5E80(self+4) to 0x088E6A9C(inner, 0, pair), sets the byte at self+0x5B5 and answers 1.
GT_FUNCTION(0x088DC32Cu, func_088DC32C, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 flag_word, u32 force_word)) {
    const u32 flag = flag_word & 0xFFu;
    const bool force = (force_word & 0xFFu) != 0u;
    GT_FRAME(0x10u);
    if (flag == 0u) {
        return 1u;
    }
    if (self->f5E8.f28.f2C.f4 == 0u) {
        return 1u;
    }
    while (func_088E4AA8(game, self->f5E8.f28.f2C.f4) == 0u) {
        if (func_088E4A20(game, self->f5E8.f28.f2C.f4) == 0u) {
            const Ptr<Object_08891080_2> object = word(game, self + 0x148u);
            const Ptr<Object_088DE24C_2> queue = self->f5E8.f28.f2C.f4;
            const u32 blocker = call_pointer(game, object->f0->f70, {object}).v0;
            func_088E49D0(game, queue, blocker);
            self->f5BC = 0u;
            return 0u;
        }
        if (func_08B1A844(game) != 0u) {
            return 0u;
        }
        sleep_microseconds(game, 0x3E8u);
    }
    const Ptr<Object_088DC180> target = word(game, self + 0x130u);
    const u64 done = func_088D9C70(game, self);
    target->f48 = static_cast<u32>(done);
    target->f4C = static_cast<u32>(done >> 32);
    if (!force) {
        while (u8_at(game, word(game, self + 0x130u)) == 0xFFu) {
            if (func_088E4A20(game, self->f5E8.f28.f2C.f4) == 0u) {
                return 0u;
            }
            if (func_08B1A844(game) != 0u) {
                return 0u;
            }
            sleep_microseconds(game, 0x3E8u);
        }
    }
    const Ptr<Object_088DE24C_2> queue = self->f5E8.f28.f2C.f4;
    const u64 view = func_088D5E80(game, address_of(self->f4[0u]));
    func_088E6A9C(game, queue, 0u, static_cast<u32>(view), static_cast<u32>(view >> 32));
    self->f5B5 = 1u;
    return 1u;
}

} // namespace gt::game
