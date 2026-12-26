// Structured rewrites of functions from 08B398CC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B398CC {

using namespace gt::game::structured;

namespace {

// Copy-and-swap of the handle pair at `slot` (new payload at +4) with the held payload at `held_at`: the old payload
// loses a reference (slot +4 of its vtable runs at zero), the new one gains one and is stored, then 08C50CCC destroys `slot`.
static void swap_handle(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 held_at) {
    const u32 old = word(rt, held_at);
    if (old != 0u) {
        const u32 left = word(rt, old + 4u) - 1u;
        put(rt, old + 4u, left);
        if (left == 0u) call_virtual(rt, ctx, old, 4u, {old});
    }
    const u32 fresh = word(rt, slot + 4u);
    if (fresh != 0u) {
        put(rt, held_at, fresh);
        put(rt, fresh + 4u, word(rt, fresh + 4u) + 1u);
    }
    call(rt, ctx, 0x08C50CCCu, {slot});
}

} // namespace

} // namespace st_08B398CC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B398CC;

// (self): when word +0x58 is set calls 0x08B2CE7C(word +0x5C, that word); then when word +4 is set tail-calls
// 0x08B2CE7C(word +0x5C, that word); otherwise returns word +4.
GT_FUNCTION(0x08B3E5F8u, func_08B3E5F8, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 first = word(game, self + 0x58u);
    if (first != 0u) func_08B2CE7C(game, word(game, self + 0x5Cu), first);
    const u32 second = word(game, self + 4u);
    if (second != 0u) {
        const u32 owner = word(game, self + 0x5Cu);
        frame.close();
        func_08B2CE7C(game, owner, second);
        return;
    }
}

// (self): tail-calls 0x08B79A88(word +0x58, word +4, word +0xC), returns self.
GT_FUNCTION(0x08B3E65Cu, func_08B3E65C, Void, (Game &game, u32 self)) {
    gt_libc_memcpy(game, word(game, self + 0x58u), word(game, self + 4u), word(game, self + 0xCu));
}

// (self): returns 1 when guest::memcmp(word +4, word +0x58, word +0xC) is non-zero, else 0.
GT_FUNCTION(0x08B3E6BCu, func_08B3E6BC, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 compared = gt_libc_memcmp(game, word(game, self + 4u), word(game, self + 0x58u), word(game, self + 0xCu));
    return compared != 0u ? 1u : 0u;
}

// (self): calls 0x08B3FA98(self + 0x12) then tail-calls 0x08B3E788(self).
GT_FUNCTION(0x08B3F478u, func_08B3F478, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_08B3FA98(game, self + 0x12u);
    }
    func_08B3E788(game, self);
}

// (self): compares the 6-byte key at self+0x10 with an all-zero key on the frame; returns 1 when guest::memcmp reports a
// difference, 0 when the keys are equal.
GT_FUNCTION(0x08B3F910u, func_08B3F910, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 key_at = frame.at(0u);
    put(game, key_at, 0u);
    put16(game, key_at + 4u, 0u);
    const u32 compared = gt_libc_memcmp(game, self + 0x10u, key_at, 6u);
    return compared != 0u ? 1u : 0u;
}

// (self, argument, raw): calls 0x08B3F838(self, argument, raw), then 0x08B3FA3C(self, raw & 0xFFFF), then tail-calls
// 0x08B3F7A8(self, 2).
GT_FUNCTION(0x08B3FF44u, func_08B3FF44, Void, (Game &game, u32 self, u32 second, u32 raw)) {
    const u32 masked = raw & 0xFFFFu;
    {
        Frame frame(game, 0x10u);
        func_08B3F838(game, self);
        func_08B3FA3C(game, self, masked);
    }
    func_08B3F7A8(game, self);
}

// (self): resets the state record: -1 at +0x93C and +0xC0, zeroes the fields between, calls 0x08B3EAE4(self + 0x154),
// memsets +0x454, +0x654 (0x200 bytes) and +0x854 (0x80 bytes) to zero, clears +0x8D8, then tail-calls 0x08B3EBFC(self + 0x8DC).
GT_FUNCTION(0x08B3FF98u, func_08B3FF98, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self + 0x93Cu, 0xFFFFFFFFu);
        for (u32 k = 0u; k < 8u; ++k) put(game, self + 0x910u + k * 4u, 0u);
        put(game, self + 0xC0u, 0xFFFFFFFFu);
        put8(game, self + 0xADu, 0u);
        put(game, self + 0xB0u, 0u);
        put16(game, self + 0xB4u, 0u);
        for (u32 k = 0u; k < 5u; ++k) put8(game, self + 0xB6u + k, 0u);
        put(game, self + 0xBCu, 0u);
        put(game, self + 0xC4u, 0u);
        put(game, self + 0x930u, 0u);
        put16(game, self + 0x934u, 0u);
        put8(game, self + 0x936u, 0u);
        put16(game, self + 0x938u, 0u);
        put(game, self + 0x940u, 0u);
        put(game, self + 0x944u, 0u);
        put(game, self + 0x988u, 0u);
        put(game, self + 0x98Cu, 0u);
        func_08B3EAE4(game, self + 0x154u);
        gt_libc_memset(game, self + 0x454u, 0u, 0x200u);
        gt_libc_memset(game, self + 0x654u, 0u, 0x200u);
        gt_libc_memset(game, self + 0x854u, 0u, 0x80u);
        put(game, self + 0x8D8u, 0u);
    }
    return func_08B3EBFC(game, self + 0x8DCu);
}

// (self): calls 0x08B40238(self) and stores the low byte of its result at self + 0xB6; returns that result.
GT_FUNCTION(0x08B402ACu, func_08B402AC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 result = func_08B40238(game, self);
    put8(game, self + 0xB6u, result);
}

} // namespace gt::game
