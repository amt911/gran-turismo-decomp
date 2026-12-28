// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Resolves an object through the member-function pointer at self+0x14/+0x18 applied to *holder_slot, asks it for a float through the
// member-function pointer at self+0x1C/+0x20, wraps the float in a temporary holder and assigns that holder to target.
u32 call_member_float(Game &game, u32 self, u32 target, u32 holder_slot) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 adjustment = word(game, self + 0x18u);
    const u32 holder = word(game, holder_slot);
    u32 function = word(game, self + 0x14u);
    const u32 member = function;
    const u32 object = holder + static_cast<u32>(signed_of(adjustment) >> 1);
    if ((adjustment & 1u) != 0u) function = word(game, word(game, object) + member);
    high_word_before(game, adjustment & 1u);
    const u32 resolved = call_pointer(game, function, {object, member, holder, adjustment}).v0;
    const u32 second = word(game, self + 0x20u);
    const u32 half = static_cast<u32>(signed_of(second) >> 1);
    const u32 receiver = resolved + half;
    u32 getter = 0u;
    u32 high = half;
    if ((second & 1u) != 0u) {
        high = word(game, self + 0x1Cu);
        getter = word(game, word(game, receiver) + high);
    } else {
        getter = word(game, self + 0x1Cu);
    }
    high_word_before(game, high);
    const float value = call_pointer(game, getter, {receiver, resolved}).f0;
    func_08B8C5AC(game, address_of(local_0), value);
    if (target != address_of(local_0)) gt_core_holder_reset(game, target, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace

// Sets the holder `target` to the float that the member pointers of `self` give for the object in `holder_slot`.
GT_FUNCTION(0x08B8CCF8u, func_08B8CCF8, Word, (Game &game, Ptr<Object_08B8CCF8> self, u32 target, u32 holder_slot)) {
    return call_member_float(game, self, target, holder_slot);
}

// Sets the holder `target` to the float that the member pointers of `self` give for the object in `holder_slot`.
GT_FUNCTION(0x08BEAFC0u, func_08BEAFC0, Word, (Game &game, Ptr<Object_08B8CCF8> self, u32 target, u32 holder_slot)) {
    return call_member_float(game, self, target, holder_slot);
}

// Sets the holder `target` to the float that the member pointers of `self` give for the object in `holder_slot`.
GT_FUNCTION(0x08BF06B8u, func_08BF06B8, Word, (Game &game, Ptr<Object_08B8CCF8> self, u32 target, u32 holder_slot)) {
    return call_member_float(game, self, target, holder_slot);
}

// Sets the holder `target` to the float that the member pointers of `self` give for the object in `holder_slot`.
GT_FUNCTION(0x08BF2584u, func_08BF2584, Word, (Game &game, Ptr<Object_08B8CCF8> self, u32 target, u32 holder_slot)) {
    return call_member_float(game, self, target, holder_slot);
}

// Sets the holder `target` to the float that the member pointers of `self` give for the object in `holder_slot`.
GT_FUNCTION(0x08BFBD4Cu, func_08BFBD4C, Word, (Game &game, Ptr<Object_08B8CCF8> self, u32 target, u32 holder_slot)) {
    return call_member_float(game, self, target, holder_slot);
}

// Sets the holder `target` to the float that the member pointers of `self` give for the object in `holder_slot`.
GT_FUNCTION(0x08BFC4F8u, func_08BFC4F8, Word, (Game &game, Ptr<Object_08B8CCF8> self, u32 target, u32 holder_slot)) {
    return call_member_float(game, self, target, holder_slot);
}

// Sets the holder `target` to the float that the member pointers of `self` give for the object in `holder_slot`.
GT_FUNCTION(0x08C00544u, func_08C00544, Word, (Game &game, Ptr<Object_08B8CCF8> self, u32 target, u32 holder_slot)) {
    return call_member_float(game, self, target, holder_slot);
}

// Sets the holder `target` to the float that the member pointers of `self` give for the object in `holder_slot`.
GT_FUNCTION(0x08C03B28u, func_08C03B28, Word, (Game &game, Ptr<Object_08B8CCF8> self, u32 target, u32 holder_slot)) {
    return call_member_float(game, self, target, holder_slot);
}

// Sets the holder `target` to the float that the member pointers of `self` give for the object in `holder_slot`.
GT_FUNCTION(0x08C05858u, func_08C05858, Word, (Game &game, Ptr<Object_08B8CCF8> self, u32 target, u32 holder_slot)) {
    return call_member_float(game, self, target, holder_slot);
}

// Sets the holder `target` to the float that the member pointers of `self` give for the object in `holder_slot`.
GT_FUNCTION(0x08C075FCu, func_08C075FC, Word, (Game &game, Ptr<Object_08B8CCF8> self, u32 target, u32 holder_slot)) {
    return call_member_float(game, self, target, holder_slot);
}

// Sets the holder `target` to the float that the member pointers of `self` give for the object in `holder_slot`.
GT_FUNCTION(0x08C0888Cu, func_08C0888C, Word, (Game &game, Ptr<Object_08B8CCF8> self, u32 target, u32 holder_slot)) {
    return call_member_float(game, self, target, holder_slot);
}

// Sets the holder `target` to the float that the member pointers of `self` give for the object in `holder_slot`.
GT_FUNCTION(0x08C0A0ECu, func_08C0A0EC, Word, (Game &game, Ptr<Object_08B8CCF8> self, u32 target, u32 holder_slot)) {
    return call_member_float(game, self, target, holder_slot);
}

// Sets the holder `target` to the float that the member pointers of `self` give for the object in `holder_slot`.
GT_FUNCTION(0x08C0BE00u, func_08C0BE00, Word, (Game &game, Ptr<Object_08B8CCF8> self, u32 target, u32 holder_slot)) {
    return call_member_float(game, self, target, holder_slot);
}

// Sets the holder `target` to the float that the member pointers of `self` give for the object in `holder_slot`.
GT_FUNCTION(0x08C10424u, func_08C10424, Word, (Game &game, Ptr<Object_08B8CCF8> self, u32 target, u32 holder_slot)) {
    return call_member_float(game, self, target, holder_slot);
}

// Sets the holder `target` to the float that the member pointers of `self` give for the object in `holder_slot`.
GT_FUNCTION(0x08C10578u, func_08C10578, Word, (Game &game, Ptr<Object_08B8CCF8> self, u32 target, u32 holder_slot)) {
    return call_member_float(game, self, target, holder_slot);
}

// Sets the holder `target` to the float that the member pointers of `self` give for the object in `holder_slot`.
GT_FUNCTION(0x08C13380u, func_08C13380, Word, (Game &game, Ptr<Object_08B8CCF8> self, u32 target, u32 holder_slot)) {
    return call_member_float(game, self, target, holder_slot);
}

// Sets the holder `target` to the float that the member pointers of `self` give for the object in `holder_slot`.
GT_FUNCTION(0x08C14168u, func_08C14168, Word, (Game &game, Ptr<Object_08B8CCF8> self, u32 target, u32 holder_slot)) {
    return call_member_float(game, self, target, holder_slot);
}

// Sets the holder `target` to the float that the member pointers of `self` give for the object in `holder_slot`.
GT_FUNCTION(0x08C3A274u, func_08C3A274, Word, (Game &game, Ptr<Object_08B8CCF8> self, u32 target, u32 holder_slot)) {
    return call_member_float(game, self, target, holder_slot);
}

} // namespace gt::game
