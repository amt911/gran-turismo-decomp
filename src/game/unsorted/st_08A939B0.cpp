// Structured rewrites of functions from 08A939B0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Dispatches the virtual at +0x11C of self's vtable with (self, other), then sets the member
// at self+0x1C to other's pointer with 0x08A5BAD8 when it differs, marks +0x14 = 0 and +0x18 = 1.
GT_FUNCTION(0x08A93CC8u, func_08A93CC8, Word, (Game &game, u32 self, u32 other)) {
    Frame frame(game, 0x10u);
    Saved saved(game.rt, game.ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    call_address(game, word(game, word(game, self) + 0x11Cu), {self, other});
    const u32 member = self + 0x1Cu;
    if (member != other) gt_core_holder_reset(game, member, word(game, other));
    put(game, self + 0x14u, 0u);
    put(game, self + 0x18u, 1u);
    return 1u;
}

// Runs the base constructor 0x08A76ACC(self, value), stores the low byte of value at
// self+0x14, sets the vtable at self to 0x08CD21A8; returns the vtable address.
GT_FUNCTION(0x08A95A6Cu, func_08A95A6C, Word, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x10u);
    Saved saved(game.rt, game.ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    func_08A76ACC(game, self);
    put8(game, self + 0x14u, value);
    put(game, self, 0x08CD21A8u);
    return 0x08CD21A8u;
}

// Reads the signed byte at self+0x14, increments it in place, builds an integer holder on the
// stack with 0x08A85B1C(holder, count), copies it into `out` with 0x08A5BAD8 unless `out` is
// the holder, and destroys the holder with 0x08A5B9EC.
GT_FUNCTION(0x08A96B50u, func_08A96B50, Word, (Game &game, u32 self, u32 out)) {
    Frame frame(game, 0x20u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 count = static_cast<u32>(s8_at(game, self + 0x14u));
    put8(game, self + 0x14u, count + 1u);
    adhoc_new_integer_object(game, frame.at(0u), count);
    if (out != frame.at(0u)) gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Calls the callback stored at self+0x14 with (a1, a2, a3, t0) if it is set; tail call.
GT_FUNCTION(0x08A9718Cu, func_08A9718C, Void, (Game &game, u32 self, u32 a1, u32 a2, u32 a3, u32 a4)) {
    const u32 callback = word(game, self + 0x14u);
    if (callback != 0u) call_address(game, callback, {a1, a2, a3, a4});
}

// Calls the callback stored at self+0x14 with (a1, a2, a3) if it is set; tail call.
GT_FUNCTION(0x08A97260u, func_08A97260, Void, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    const u32 callback = word(game, self + 0x14u);
    if (callback != 0u) call_address(game, callback, {a1, a2, a3});
}

// Runs the base constructor 0x08A76ACC(self, value), stores the low byte of value at
// self+0x14, sets the vtable at self to 0x08CBCC00; returns the vtable address.
GT_FUNCTION(0x08A9737Cu, func_08A9737C, Word, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x10u);
    Saved saved(game.rt, game.ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    func_08A76ACC(game, self);
    put8(game, self + 0x14u, value);
    put(game, self, 0x08CBCC00u);
    return 0x08CBCC00u;
}

// Calls 0x08A5D5A0(self, a1), then sets the vtable at self to 0x08CD4730; returns the vtable address.
GT_FUNCTION(0x08A98250u, func_08A98250, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    Saved saved(game.rt, game.ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    func_08A5D5A0(game, self, a1);
    put(game, self, 0x08CD4730u);
    return 0x08CD4730u;
}

// Container (a0) and an object (a1) holding a range at +0x14: an empty range builds an empty
// value with 0x08A76AA0(container); otherwise builds the last element with 0x08A76ABC(temp, end-4),
// steps the range end back, drops it with 0x08A5B9EC, assigns it with 0x08A76ABC(container, temp)
// and drops the temporary. Returns the container.
GT_FUNCTION(0x08A983F0u, func_08A983F0, Void, (Game &game, u32 self, u32 a1)) {
    const u32 range = a1 + 0x14u;
    Frame frame(game, 0x20u);
    Saved saved(game.rt, game.ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x18u}});
    if (word(game, range) == word(game, range + 4u)) {
        func_08A76AA0(game, self);
    } else {
        func_08A76ABC(game, frame.at(0u), word(game, range + 4u) - 4u);
        const u32 last = word(game, range + 4u) - 4u;
        put(game, range + 4u, last);
        gt_core_holder_destroy(game, last);
        func_08A76ABC(game, self, frame.at(0u));
        gt_core_holder_destroy(game, frame.at(0u));
    }
}

// Builds a slot with 0x08A76AAC(&slot, a1) on the stack, calls 0x08AA7464(self, last, &slot), drops the slot with 0x08A5B9EC and returns self.
GT_FUNCTION(0x08A984F8u, func_08A984F8, Word, (Game &game, u32 self, u32 a1, u32 last)) {
    Frame frame(game, 0x20u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
    const u32 slot = frame.at(0x4u);
    put(game, frame.at(0u), a1);
    func_08A76AAC(game, slot, frame.at(0u));
    func_08AA7464(game, self, last, slot);
    gt_core_holder_destroy(game, slot);
    return self;
}

// Installs the vtable 0x08CB7108, prepares the vector at self+0x14 with 0x08B856B0(base, size, sp),
// releases its buffer with 0x08A5BC54(base, byte size, 4) when the base is nonzero, then 0x08A780B0(self).
GT_FUNCTION(0x08A9893Cu, func_08A9893C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    Saved saved(game.rt, game.ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x18u}});
    const u32 range = self + 0x14u;
    put(game, self, 0x08CB7108u);
    func_08B856B0(game, word(game, range), word(game, range + 4u), frame.at(0u));
    const u32 base = word(game, self + 0x14u);
    if (base != 0u) func_08A5BC54(game, base);
    return func_08A780B0(game, self);
}

// Installs the vtable 0x08CB7108, prepares the vector at self+0x14 with 0x08B856B0(base, size, sp),
// releases its buffer with 0x08A5BC54(base, byte size, 4) when the base is nonzero, then 0x08A780B0(self).
GT_FUNCTION(0x08A989B4u, func_08A989B4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    Saved saved(game.rt, game.ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x18u}});
    const u32 range = self + 0x14u;
    put(game, self, 0x08CB7108u);
    func_08B856B0(game, word(game, range), word(game, range + 4u), frame.at(0u));
    const u32 base = word(game, self + 0x14u);
    if (base != 0u) func_08A5BC54(game, base);
    return func_08A780B0(game, self);
}

} // namespace gt::game
