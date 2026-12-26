// Structured rewrites of functions from 08A5CEB8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// When 0x08A5BBD4 accepts the arguments, 0x08A5CD48 builds a temporary string from them, 0x08B097A4 consumes its text and
// the string's reference is released. self is a0; a1-a3 and t0 are passed on.
GT_FUNCTION(0x08A5CEB8u, func_08A5CEB8, Void, (Game &game, u32 self, u32 second, u32 third, u32 fourth, u32 fifth)) {
    Frame frame(game, 0x30u);
    if (func_08A5BBD4(game) == 0u) return;
    func_08A5CD48(game, frame.at(4u), self, second, third, fourth, fifth);
    func_08B097A4(game, word(game, frame.at(4u)), 1u);
    const u32 text = word(game, frame.at(4u));
    const u32 header = text - 0xCu;
      // the header of the shared empty string, which is never released
    if (header == 0x08D74FD0u) return;
    if (signed_of(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) <= 0) {
        func_08B8542C(game, header);
    }
}

// Destructor: installs the vtable 0x08CD2578, drops the weak reference at +0x10, clears the queue at +0x0C and the base,
// then tail-calls 0x08A5BC54(self, 0x14, 4).
GT_FUNCTION(0x08A5D544u, func_08A5D544, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 block = word(game, self + 0x10u);
        put(game, self, 0x08CD2578u);
        if (block != 0u) gt_core_object_release_weak(game, block);
        func_08A69D68(game, self + 0xCu);
        func_08A5BB5C(game, self);
    }
    func_08A5BC54(game, self);
}

// Assignment of other to self: 0x08A781D4 assigns the base part, then the two words at +0x18 and +0x1C are copied.
// Returns self.
GT_FUNCTION(0x08A5D888u, func_08A5D888, Word, (Game &game, u32 self, u32 other)) {
    Frame frame(game, 0x10u);
    if (self != other) {
        func_08A781D4(game, self, other);
        const u32 low = word(game, other + 0x18u);
        const u32 high = word(game, other + 0x1Cu);
        put(game, self + 0x18u, low);
        put(game, self + 0x1Cu, high);
    }
    return self;
}

// Calls 0x08A76AB4(out, 0x08CF6ED8), then tail-calls 0x08A5DC48(out, source).
GT_FUNCTION(0x08A5DCF8u, func_08A5DCF8, Void, (Game &game, u32 out, u32 source)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, out, 0x08CF6ED8u);
    }
    func_08A5DC48(game, out, source);
}

// Asks the object held at *holder (a2) for a 64-bit value (virtual +0x50), boxes it in a temporary and copies that into
// out (a0) with 0x08A76ABC. Returns out.
GT_FUNCTION(0x08A5DF58u, func_08A5DF58, Word, (Game &game, u32 out, u32, u32 holder)) {
    Frame frame(game, 0x20u);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult both = call_virtual(game, object, 0x50u, {object});
    const u32 low = both.v0;
    const u32 high = both.v1;
    adhoc_new_long_object(game, frame.at(0u), 0u, low, high);
    func_08A76ABC(game, out, frame.at(0u));
    gt_core_holder_destroy(game, frame.at(0u));
    return out;
}

// Stores into the holder (a1) a new boolean object that says whether the 64-bit value at +0x18 of object (a0) is zero.
GT_FUNCTION(0x08A5EA7Cu, func_08A5EA7C, Word, (Game &game, u32 object, u32 holder)) {
    Frame frame(game, 0x20u);
    const u32 high = word(game, object + 0x1Cu);
    const u32 low = word(game, object + 0x18u);
    adhoc_new_bool_object(game, frame.at(0u), (low | high) == 0u ? 1u : 0u);
    if (holder != frame.at(0u)) gt_core_holder_reset(game, holder, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Pre-decrement of the 64-bit counter at +0x18 of object (a0): the holder (a1) gets a new long object with the new value.
GT_FUNCTION(0x08A5EBCCu, func_08A5EBCC, Word, (Game &game, u32 object, u32 holder)) {
    Frame frame(game, 0x20u);
    const u32 low = word(game, object + 0x18u);
    const u32 high = word(game, object + 0x1Cu);
    const u32 next_low = low - 1u;
    const u32 carry = next_low < low ? 1u : 0u;  // of low + 0xFFFFFFFF
    const u32 next_high = carry + (high - 1u);
    put(game, object + 0x18u, next_low);
    put(game, object + 0x1Cu, next_high);
    adhoc_new_long_object(game, frame.at(0u), carry, next_low, next_high);
    if (holder != frame.at(0u)) gt_core_holder_reset(game, holder, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Post-decrement of the 64-bit counter at +0x18 of object (a0): the holder (a1) gets a new long object with the old value.
GT_FUNCTION(0x08A5EC90u, func_08A5EC90, Word, (Game &game, u32 object, u32 holder)) {
    Frame frame(game, 0x20u);
    const u32 low = word(game, object + 0x18u);
    const u32 high = word(game, object + 0x1Cu);
    const u32 next_low = low - 1u;
    const u32 carry = next_low < low ? 1u : 0u;  // of low + 0xFFFFFFFF
    put(game, object + 0x18u, next_low);
    put(game, object + 0x1Cu, carry + (high - 1u));
    adhoc_new_long_object(game, frame.at(0u), carry, low, high);
    if (holder != frame.at(0u)) gt_core_holder_reset(game, holder, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// The holder (a1) gets a new long object with the bitwise NOT of the 64-bit value at +0x18 of object (a0).
GT_FUNCTION(0x08A5F054u, func_08A5F054, Word, (Game &game, u32 object, u32 holder)) {
    Frame frame(game, 0x20u);
    const u32 low = word(game, object + 0x18u);
    const u32 high = word(game, object + 0x1Cu);
    adhoc_new_long_object(game, frame.at(0u), holder, ~low, ~high);
    if (holder != frame.at(0u)) gt_core_holder_reset(game, holder, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Reset of self: 0x08A77FF8 on the base, the holder at +0x14 gets what 0x08A61BC0 makes from 0x08CF6ED8, and the list at
// +0x18 is cleared and linked back to itself.
GT_FUNCTION(0x08A60E5Cu, func_08A60E5C, Void, (Game &game, u32 self)) {
    const u32 holder = self + 0x14u;
    const u32 list = self + 0x18u;
    Frame frame(game, 0x20u);
    func_08A77FF8(game, self);
    func_08A61BC0(game, frame.at(0u), 0x08CF6ED8u);
    if (holder != frame.at(0u)) gt_core_holder_reset(game, holder, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
    func_08C1F510(game, list);
    put(game, self + 0x18u, list);
    put(game, list + 4u, list);
}

// 0x08A60D90 fills a temporary holder from a1; 0x08A60BF4 looks up a holder through its object, and self (a0) takes that
// holder's object unless it is self already.
GT_FUNCTION(0x08A60FB0u, adhoc_init_25D310_getCurrent, Word, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x20u);
    func_08A60D90(game, frame.at(0u), source);
    const u32 object = word(game, frame.at(0u));
    if (object == 0u) gt_core_null_object_check(game);
    const u32 found = func_08A60BF4(game, object);
    if (found != self) gt_core_holder_reset(game, self, word(game, found));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Destructor: installs the vtable 0x08CD2468, clears the list at +0x18, destroys the holder at +0x14 and tail-calls
// 0x08A780B0(self).
GT_FUNCTION(0x08A61280u, func_08A61280, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CD2468u);
        func_08C1F510(game, self + 0x18u);
        gt_core_holder_destroy(game, self + 0x14u);
    }
    return func_08A780B0(game, self);
}

} // namespace gt::game
