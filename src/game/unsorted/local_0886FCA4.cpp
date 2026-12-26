// Functions that share the helpers of this file.
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 release_holder(Game &game, u32 holder, u32 value) {
    return call_pointer(game, word(game, word(game, holder)), {holder, value}).v0;
}

// clamp_step (also in batch 63): `limits` holds the bounds (+8 lower, +12 upper) and the words +0 / +4 added to the value; *p becomes 0 for a zero
// *p, else *p + (word +0 or +4 chosen by comparing *p, unsigned, with the bounds); the result is v0.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): *p != 0 with the upper bound +12 equal to 0 (the word +4 nonzero: the lower
// bound +8 is loaded in the delay slot of the bne and the compares go on as with +12 set; the word +4 zero: *p = word +0 + *p, v0 the same, the lw / addu sitting in the
// j's delay slot) and a lower bound at or above the upper one (sltu of *p with the lower bound, then word +4 when it holds, else word +0), as for func_08C4045C of batch 63.
void clamp_step_void(Game &game, u32 limits, u32 p) {
    const u32 x = word(game, p);
    u32 result = 0u;
    if (x != 0u) {
        const u32 upper = word(game, limits + 12u);
        u32 lower = 0u;
        bool bounded = true;
        if (upper != 0u) {
            lower = word(game, limits + 8u);
        } else if (word(game, limits + 4u) != 0u) {
            lower = word(game, limits + 8u);
        } else {
            bounded = false;
            result = word(game, limits) + x;
        }
        if (bounded) {
            u32 base;
            if (lower < upper) base = x < upper ? word(game, limits) : word(game, limits + 4u);
            else base = x < lower ? word(game, limits + 4u) : word(game, limits);
            result = base + x;
        }
    }
    put(game, p, result);
}

} // namespace

// func_0886FCA4 / func_0887172C (value at this + 0xC, holder at this + 0x10) and func_0887AD7C / func_0887C644 (value at this + 4, holder at this + 8): see release_and_reset.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null holder (no call, the words stay; the final table store and v0 are the same); a set holder is taken.
GT_FUNCTION(0x0886FCA4u, func_0886FCA4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBF868u);
    const u32 holder = word(game, self + 0xCu + 4u);
    if (holder != 0u) {
        {
            Frame frame(game, 0x10u);
            (void)release_holder(game, holder, word(game, self + 0xCu));
        }
        put(game, self + 0xCu, 0u);
        put(game, self + 0xCu + 4u, 0u);
    }
    put(game, self, 0x08CBF428u);
    return 0x08CBF428u;
}

GT_FUNCTION(0x0887172Cu, func_0887172C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBF9A0u);
    const u32 holder = word(game, self + 0xCu + 4u);
    if (holder != 0u) {
        {
            Frame frame(game, 0x10u);
            (void)release_holder(game, holder, word(game, self + 0xCu));
        }
        put(game, self + 0xCu, 0u);
        put(game, self + 0xCu + 4u, 0u);
    }
    put(game, self, 0x08CBF428u);
    return 0x08CBF428u;
}

GT_FUNCTION(0x0887AD7Cu, func_0887AD7C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBFDA8u);
    const u32 holder = word(game, self + 4u + 4u);
    if (holder != 0u) {
        {
            Frame frame(game, 0x10u);
            (void)release_holder(game, holder, word(game, self + 4u));
        }
        put(game, self + 4u, 0u);
        put(game, self + 4u + 4u, 0u);
    }
    put(game, self, 0x08CBFDE8u);
    return 0x08CBFDE8u;
}

GT_FUNCTION(0x0887C644u, func_0887C644, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBFE88u);
    const u32 holder = word(game, self + 4u + 4u);
    if (holder != 0u) {
        {
            Frame frame(game, 0x10u);
            (void)release_holder(game, holder, word(game, self + 4u));
        }
        put(game, self + 4u, 0u);
        put(game, self + 4u + 4u, 0u);
    }
    put(game, self, 0x08CBFEB0u);
    return 0x08CBFEB0u;
}

// func_0890AFC0(this): when the holder this[1] is set, vtable[0](holder, this[0]) and both words cleared. v0 = the call's result (untouched without a holder).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null holder (the beqz skips the call and both clears; v0 untouched).
GT_FUNCTION(0x0890AFC0u, func_0890AFC0, Void, (Game &game, u32 self)) {
    const u32 holder = word(game, self + 4u);
    if (holder == 0u) return;
    {
        Frame frame(game, 0x10u);
        (void)(release_holder(game, holder, word(game, self)));
    }
    put(game, self, 0u);
    put(game, self + 4u, 0u);
}

// func_08AD0700(this): func_08B1A3F4(this + 0x368); then, for a set holder this[0x364 / 4], vtable[0](holder, this[0x360 / 4]) and both words cleared; tail call of func_08B0C808(this + 0x248).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a set holder (the routes see only a null one: the virtual call vtable[0](holder, this[0x360 / 4]) and the two clears are checked against the asm only).
GT_FUNCTION(0x08AD0700u, func_08AD0700, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_08B1A3F4(game, self + 0x368u);
        const u32 holder = word(game, self + 0x364u);
        if (holder != 0u) {
            (void)(release_holder(game, holder, word(game, self + 0x360u)));
            put(game, self + 0x364u, 0u);
            put(game, self + 0x360u, 0u);
        }
    }
    func_08B0C808(game, self + 0x248u);
}

// func_08BDAF18(a0, this): nothing when this is null; else (for a set holder this[1]) vtable[0](holder, this[0]) and both words cleared, then operator delete(this) (tail call).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null this (returns, v0 untouched), a null holder (the call and both clears are skipped, then operator delete(this)); the routes always pass a set holder.
GT_FUNCTION(0x08BDAF18u, func_08BDAF18, Void, (Game &game, u32, u32 self)) {
    if (self == 0u) return;
    const u32 holder = word(game, self + 4u);
    if (holder != 0u) {
        {
            Frame frame(game, 0x10u);
            (void)(release_holder(game, holder, word(game, self)));
        }
        put(game, self + 4u, 0u);
        put(game, self, 0u);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C4100Cu, func_08C4100C, Void, (Game &game, u32 limits, u32 p)) {
    clamp_step_void(game, limits, p);
}

GT_FUNCTION(0x08C41074u, func_08C41074, Void, (Game &game, u32 limits, u32 p)) {
    clamp_step_void(game, limits, p);
}

GT_FUNCTION(0x08C411D4u, func_08C411D4, Void, (Game &game, u32 limits, u32 p)) {
    clamp_step_void(game, limits, p);
}

GT_FUNCTION(0x08C41444u, func_08C41444, Void, (Game &game, u32 limits, u32 p)) {
    clamp_step_void(game, limits, p);
}

GT_FUNCTION(0x08C4199Cu, func_08C4199C, Void, (Game &game, u32 limits, u32 p)) {
    clamp_step_void(game, limits, p);
}

} // namespace gt::game
