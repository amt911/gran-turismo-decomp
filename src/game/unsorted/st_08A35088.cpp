// Structured rewrites of functions from 08A35088 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Releases the member at +0x1C of `self` (0x08A35088), asserts it is non-null, then tail-calls 0x08A3A66C(member, second).
GT_FUNCTION(0x08A350C4u, func_08A350C4, Void, (Game &game, u32 self, u32 second)) {
    u32 member;
    {
        Frame frame(game, 0x10u);
        func_08A35088(game, self);
        member = word(game, self + 0x1Cu);
        if (member == 0u) gt_core_null_object_check(game);
    }
    func_08A3A66C(game, member, second);
}

// `self` (a0) has a member at +0x18 (asserted non-null): runs 0x08A3A73C(member, a1, 0) and then tail-calls
// 0x08A3A5BC(member, a2, a3, t0 & 0xFF) with the incoming f12 unchanged.
GT_FUNCTION(0x08A3523Cu, func_08A3523C, Void, (Game &game, u32 self, u32 first, u32 second, u32 third, u32 a4, float f0)) {
    const u32 fourth = a4 & 0xFFu;
    u32 member;
    {
        Frame frame(game, 0x30u);
        const u32 target = word(game, self + 0x18u);
        if (target == 0u) gt_core_null_object_check(game);
        func_08A3A73C(game, target, first, 0u);
        member = word(game, self + 0x18u);
        if (member == 0u) gt_core_null_object_check(game);
    }
    func_08A3A5BC(game, member, second, third, fourth, f0);
}

// Destructor of `self`: sets vtable 0x08CCE588, runs the base destructor 0x08A35114, releases the three holders at
// +0x1C, +0x18 and +0x14, then tail-calls 0x08A780B0(self).
GT_FUNCTION(0x08A357FCu, func_08A357FC, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CCE588u);
        func_08A35114(game, self);
        gt_core_holder_destroy(game, self + 0x1Cu);
        gt_core_holder_destroy(game, self + 0x18u);
        gt_core_holder_destroy(game, self + 0x14u);
    }
    return func_08A780B0(game, self);
}

// Destructor of `self`, identical to 08A357FC: vtable 0x08CCE588, base destructor 0x08A35114, the holders at +0x1C,
// +0x18 and +0x14 released, then tail-call 0x08A780B0(self).
GT_FUNCTION(0x08A35848u, func_08A35848, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CCE588u);
        func_08A35114(game, self);
        gt_core_holder_destroy(game, self + 0x1Cu);
        gt_core_holder_destroy(game, self + 0x18u);
        gt_core_holder_destroy(game, self + 0x14u);
    }
    return func_08A780B0(game, self);
}

// (holder, owner, left, right): looks up the entry for word(left)/word(right) in owner + 0x14 with 0x08B488BC and
// hands it (or word(right) when there is none) to 0x08B85EB8(holder, value, scratch); returns `holder`.
GT_FUNCTION(0x08A3713Cu, func_08A3713C, Void, (Game &game, u32 holder, u32 owner, u32 left, u32 right)) {
    Frame frame(game, 0x20u);
    const u32 entry = func_08B488BC(game, owner + 0x14u, word(game, left), word(game, right));
    if (entry != 0u) {
        func_08B85EB8(game, holder, entry, frame.at(0x1u));
    } else {
        func_08B85EB8(game, holder, word(game, right), frame.at(0u));
    }
}

// Constructor of `self`: 0x08A76ACC initialises the object, vtable 0x08CCB088 is set, 1.0f goes at +0x18 and -1.0f at
// +0x40, the remaining fields are cleared and the 32 words from +0x50 are zeroed. v0 ends at the last word written.
GT_FUNCTION(0x08A38A70u, func_08A38A70, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, self);
    put(game, self, 0x08CCB088u);
    put_float(game, self + 0x18u, 1.0f);
    put(game, self + 0x14u, 0u);
    put(game, self + 0x1Cu, 0u);
    put(game, self + 0x20u, 0u);
    put(game, self + 0x24u, 0u);
    put(game, self + 0x28u, 0u);
    put(game, self + 0x2Cu, 0u);
    put(game, self + 0x38u, 0u);
    put(game, self + 0x3Cu, 0u);
    put(game, self + 0x48u, 0u);
    put(game, self + 0x4Cu, 0u);
    put_float(game, self + 0x40u, -1.0f);
    put(game, self + 0x30u, 0u);
    put(game, self + 0xD0u, 0u);
    put(game, self + 0xD4u, 0u);
    u32 field = self;
    for (u32 index = 0u; index < 0x20u; ++index) {
        put(game, field + 0x50u, 0u);
        field += 4u;
    }
}

// (out, key): 0x08A39AF0 fills the holder at `out` from `key`; the object's +0x124 mutex is locked (heap_lock), the
// three words at +0x18, +0x1C and +0x20 are cleared, the mutex is unlocked (heap_unlock) and the holder is destroyed.
GT_FUNCTION(0x08A39B70u, MPipe_clear, Word, (Game &game, u32, u32 key)) {
    Frame frame(game, 0x20u);
    func_08A39AF0(game, frame.at(0u), key);
    const u32 object = word(game, frame.at(0u));
    if (object == 0u) gt_core_null_object_check(game);
    gt_libc_page_heap_heap_lock(game, object + 0x124u);
    put(game, object + 0x1Cu, 0u);
    put(game, object + 0x18u, 0u);
    put(game, object + 0x20u, 0u);
    gt_libc_page_heap_heap_unlock(game, object + 0x124u);
    return gt_core_holder_destroy(game, frame.at(0u));
}

// When `self` has a member at +0x14 and none at +0x18 yet: starts 0x08ABC990(member, - , word(+0x1C), float(+0x20),
// byte(+0x24)) and stores its result at +0x18, then clears the byte at +0x2C. Returns the member's word when it exists
// and the member at +0x18 already does, or the word at +0x18 left by the call; with no member at +0x14 v0 is left alone.
GT_FUNCTION(0x08A3A348u, func_08A3A348, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 member = word(game, self + 0x14u);
    if (member == 0u) return;
    const u32 existing = word(game, self + 0x18u);
    if (existing != 0u) {
        return;
    }
    const u32 handle = func_08ABC990(game, member, a1, word(game, self + 0x1Cu), u8_at(game, self + 0x24u), float_at(game, self + 0x20u));
    put(game, self + 0x18u, handle);
    put8(game, self + 0x2Cu, 0u);
}

} // namespace gt::game
