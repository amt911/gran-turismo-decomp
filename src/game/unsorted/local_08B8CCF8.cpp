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
    assign_float_value(game, address_of(local_0), value);
    if (target != address_of(local_0)) gt_core_holder_reset(game, target, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace

// Sets the holder `target` to the float that the member pointers of `self` give for the object in `holder_slot`.
GT_FUNCTION(0x08B8CCF8u, Class_08CBE938_set_float_from_member, Word, (Game &game, Ptr<Object_08B8CCF8> self, u32 target, u32 holder_slot)) {
    return call_member_float(game, self, target, holder_slot);
}

// Sets the holder `target` to the float that the member pointers of `self` give for the object in `holder_slot`.
GT_FUNCTION(0x08BEAFC0u, Class_08CCDCD8_set_float_from_member, Word, (Game &game, Ptr<Object_08B8CCF8> self, u32 target, u32 holder_slot)) {
    return call_member_float(game, self, target, holder_slot);
}

// Sets the holder `target` to the float that the member pointers of `self` give for the object in `holder_slot`.
GT_FUNCTION(0x08BF06B8u, Class_08CCE258_set_holder_from_member_float, Word, (Game &game, Ptr<Object_08B8CCF8> self, u32 target, u32 holder_slot)) {
    return call_member_float(game, self, target, holder_slot);
}

// Sets the holder `target` to the float that the member pointers of `self` give for the object in `holder_slot`.
GT_FUNCTION(0x08BF2584u, Class_08CCE408_set_holder_from_member_float, Word, (Game &game, Ptr<Object_08B8CCF8> self, u32 target, u32 holder_slot)) {
    return call_member_float(game, self, target, holder_slot);
}

// Sets the holder `target` to the float that the member pointers of `self` give for the object in `holder_slot`.
GT_FUNCTION(0x08BFBD4Cu, Class_08CCECD8_set_holder_from_member_float, Word, (Game &game, Ptr<Object_08B8CCF8> self, u32 target, u32 holder_slot)) {
    return call_member_float(game, self, target, holder_slot);
}

// Sets the holder `target` to the float that the member pointers of `self` give for the object in `holder_slot`.
GT_FUNCTION(0x08BFC4F8u, Class_08CCEBB8_set_holder_from_member_float, Word, (Game &game, Ptr<Object_08B8CCF8> self, u32 target, u32 holder_slot)) {
    return call_member_float(game, self, target, holder_slot);
}

// Sets the holder `target` to the float that the member pointers of `self` give for the object in `holder_slot`.
GT_FUNCTION(0x08C00544u, Class_08CCF080_set_holder_from_member_float, Word, (Game &game, Ptr<Object_08B8CCF8> self, u32 target, u32 holder_slot)) {
    return call_member_float(game, self, target, holder_slot);
}

// Sets the holder `target` to the float that the member pointers of `self` give for the object in `holder_slot`.
GT_FUNCTION(0x08C03B28u, Class_08CCF3B0_set_holder_from_member_float, Word, (Game &game, Ptr<Object_08B8CCF8> self, u32 target, u32 holder_slot)) {
    return call_member_float(game, self, target, holder_slot);
}

// Sets the holder `target` to the float that the member pointers of `self` give for the object in `holder_slot`.
GT_FUNCTION(0x08C05858u, Class_08CCF538_set_holder_from_member_float, Word, (Game &game, Ptr<Object_08B8CCF8> self, u32 target, u32 holder_slot)) {
    return call_member_float(game, self, target, holder_slot);
}

// Sets the holder `target` to the float that the member pointers of `self` give for the object in `holder_slot`.
GT_FUNCTION(0x08C075FCu, Class_08CCF6E8_get_member_float, Word, (Game &game, Ptr<Object_08B8CCF8> self, u32 target, u32 holder_slot)) {
    return call_member_float(game, self, target, holder_slot);
}

// Sets the holder `target` to the float that the member pointers of `self` give for the object in `holder_slot`.
GT_FUNCTION(0x08C0888Cu, Class_08CCF868_get_member_float, Word, (Game &game, Ptr<Object_08B8CCF8> self, u32 target, u32 holder_slot)) {
    return call_member_float(game, self, target, holder_slot);
}

// Sets the holder `target` to the float that the member pointers of `self` give for the object in `holder_slot`.
GT_FUNCTION(0x08C0A0ECu, Class_08CCF9A0_set_holder_from_member_float, Word, (Game &game, Ptr<Object_08B8CCF8> self, u32 target, u32 holder_slot)) {
    return call_member_float(game, self, target, holder_slot);
}

// Sets the holder `target` to the float that the member pointers of `self` give for the object in `holder_slot`.
GT_FUNCTION(0x08C0BE00u, Class_08CCFBB8_set_holder_from_member_float, Word, (Game &game, Ptr<Object_08B8CCF8> self, u32 target, u32 holder_slot)) {
    return call_member_float(game, self, target, holder_slot);
}

// Sets the holder `target` to the float that the member pointers of `self` give for the object in `holder_slot`.
GT_FUNCTION(0x08C10424u, Class_08CCFF40_set_float_from_member, Word, (Game &game, Ptr<Object_08B8CCF8> self, u32 target, u32 holder_slot)) {
    return call_member_float(game, self, target, holder_slot);
}

// Sets the holder `target` to the float that the member pointers of `self` give for the object in `holder_slot`.
GT_FUNCTION(0x08C10578u, Class_08CCFEF8_set_float_from_member, Word, (Game &game, Ptr<Object_08B8CCF8> self, u32 target, u32 holder_slot)) {
    return call_member_float(game, self, target, holder_slot);
}

// Sets the holder `target` to the float that the member pointers of `self` give for the object in `holder_slot`.
GT_FUNCTION(0x08C13380u, Class_08CD0110_set_float_from_member, Word, (Game &game, Ptr<Object_08B8CCF8> self, u32 target, u32 holder_slot)) {
    return call_member_float(game, self, target, holder_slot);
}

// Sets the holder `target` to the float that the member pointers of `self` give for the object in `holder_slot`.
GT_FUNCTION(0x08C14168u, Class_08CD01A0_set_float_from_member, Word, (Game &game, Ptr<Object_08B8CCF8> self, u32 target, u32 holder_slot)) {
    return call_member_float(game, self, target, holder_slot);
}

// Sets the holder `target` to the float that the member pointers of `self` give for the object in `holder_slot`.
GT_FUNCTION(0x08C3A274u, Class_08CD5D58_set_float_from_member, Word, (Game &game, Ptr<Object_08B8CCF8> self, u32 target, u32 holder_slot)) {
    return call_member_float(game, self, target, holder_slot);
}

} // namespace gt::game
