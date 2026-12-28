// Structured rewrites of functions from 08A57CB0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08A5.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Variant dispatch (self, -, kind, source): when kind == 1, fetches a target handle into frame+0, asks the object [source] for its
// virtual +0x3C value, builds the pair (target, value) in frame+4, stores it into `self` through 0x08A5BAD8 and destroys both slots.
GT_FUNCTION(0x08A57CB0u, adhoc_init_254118_getElement, Word, (Game &game, u32 self, u32 a1, u32 kind, Ptr<Object_08A57CB0_3> source)) {
    {
        Frame frame(game, 0x30u);
        if (kind == 1u) {
            const u32 slot = frame.at(4u);
            func_08A57854(game, frame.at(0u), a1);
            const Ptr<Object_08A56504_1> target = word(game, frame.at(0u));
            if (target == 0u) gt_core_null_object_check(game);
            const u32 object = source->f0;
            if (object == 0u) gt_core_null_object_check(game);
            const u32 value = call_virtual(game, object, 0x3Cu, {object}).v0;
            func_08A56784(game, slot, target, value);
            if (self != slot) gt_core_holder_reset(game, self, word(game, slot));
            gt_core_holder_destroy(game, slot);
            return gt_core_holder_destroy(game, frame.at(0u));
        }
    }
    return 1u;
}

// Stores the object [replacement] into the holder `source`: the slot is at source+0x1C or, when empty, at [word(source+0x18)+0xC];
// the incoming object is retained, the previous one released and the slot overwritten. v0 is the incoming object.
GT_FUNCTION(0x08A58E68u, func_08A58E68, Word, (Game &game, Ptr<Object_08A58DEC>, Ptr<Object_08A58E68_1> source, Ptr<Object_08A58E68_2> replacement)) {
    u32 result = 0u;
    Ptr<Object_08A58E68_object> object = source->f1C;
    {
        Frame frame(game, 0x10u);
        if (object == 0u) {
            const Ptr<Object_08A58E68_holder> holder = source->f18;
            if (holder == 0u) gt_core_null_object_check(game);
            object = holder->fC;
        }
        const u32 incoming = replacement->f0;
        const u32 previous = object->f0;
        result = incoming;
        if (incoming != 0u) result = gt_core_object_retain(game, incoming);
        if (previous != 0u) result = gt_core_object_release(game, previous);
        object->f0 = incoming;
    }
    return result;
}

// Allocates a 0x14-byte object with 0x08B62344, installs vtable 0x08CD22B8, constructs the members at +4 and +8 (the second with
// the argument passed in a frame slot) and clears +0xC and +0x10. Returns the new object.
GT_FUNCTION(0x08A5A764u, func_08A5A764, Word, (Game &game, Ptr<Object_08A56884>, u32 size_arg)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08C1E594> object = static_cast<u32>(func_08B62344(game, 0x14u));
    object->f0 = 0x08CD1F30u;
    func_08A76AA0(game, object + 4u);
    object->f0 = 0x08CD22B8u;
    put(game, frame.at(0u), size_arg);
    func_08A76AAC(game, object + 8u, frame.at(0u));
    put8(game, object + 0xCu, 0u);
    put(game, object + 0x10u, 0u);
    return object;
}

// Varargs register-save prologue: spills a1-a3 and t0-t3 into the caller's frame slots sp+4..sp+0x1C.
GT_FUNCTION(0x08A5BD0Cu, func_08A5BD0C, Void, (Game &game, u32, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0x04u), a1);
    put(game, frame.at(0x08u), a2);
    put(game, frame.at(0x0Cu), a3);
    put(game, frame.at(0x10u), a4);
    put(game, frame.at(0x14u), a5);
    put(game, frame.at(0x18u), a6);
    put(game, frame.at(0x1Cu), a7);
}

// Varargs register-save prologue: spills a2-a3 and t0-t3 into the caller's frame slots sp+8..sp+0x1C.
GT_FUNCTION(0x08A5BD34u, func_08A5BD34, Void, (Game &game, u32, u32, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0x08u), a2);
    put(game, frame.at(0x0Cu), a3);
    put(game, frame.at(0x10u), a4);
    put(game, frame.at(0x14u), a5);
    put(game, frame.at(0x18u), a6);
    put(game, frame.at(0x1Cu), a7);
}

// Constructor (self, value, ...): stores the variadic words a2-t3 in the frame, runs the base constructor 0x08A5CB28, sets the
// vtable 0x08D74FDC and builds the frame block with 0x08A9E138, 0x08A9E20C and 0x08A9E848. Returns self.
GT_FUNCTION(0x08A5CCA8u, func_08A5CCA8, Word, (Game &game, Ptr<u32> self, u32 value, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7)) {
    Frame frame(game, 0x60u);
    const u32 sp = frame.at(0u);
    const u32 args = frame.at(0x48u);
    const u32 block = frame.at(4u);
    put(game, frame.at(0x48u), a2);
    put(game, frame.at(0x4Cu), a3);
    put(game, frame.at(0x50u), a4);
    put(game, frame.at(0x54u), a5);
    put(game, frame.at(0x58u), a6);
    put(game, frame.at(0x5Cu), a7);
    func_08A5CB28(game);
    *self = 0x08D74FDCu;
    func_08A9E138(game, block, self);
    put(game, sp, args);
    func_08A9E20C(game, block, value, args);
    put(game, block, 0x08CD48E0u);
    func_08A9E848(game, block);
    return self;
}

// Converts the 64-bit integer at record+0x18/+0x1C to a float: when 0x08B6EE4C(low, high, 0, 0) is positive it converts directly
// with 0x08B6EF68, otherwise it halves the value keeping the low bit as a sticky bit, converts and doubles the float. Result in f0.
GT_FUNCTION(0x08A5D950u, func_08A5D950, Float, (Game &game, Ptr<Object_08A5D750> record)) {
    const Ptr<Object_08808608> low = record->f18;
    const u32 high = record->f1C;
    Frame frame(game, 0x10u);
    const s32 sign = signed_of(func_08B6EE4C(game, low, high, 0u, 0u));
    if (sign > 0) {
        return func_08B6EF68(game, low, high);
    } else {
        const u32 shifted_low = (low >> 1u) | (high << 31u);
        const u32 shifted_high = high >> 1u;
        const float half = func_08B6EF68(game, (low & 1u) | shifted_low, shifted_high);
        return half + half;
    }
}

} // namespace gt::game
