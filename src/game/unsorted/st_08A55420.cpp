// Structured rewrites of functions from 08A55420 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (self, source, other): builds a 16-byte handle on the stack from the value in `other` (+0x1C, or through the handle at
// +0x18) and the count at source+0x38, hands it to self through 0x08A76ABC, releases it and returns self.
GT_FUNCTION(0x08A55420u, func_08A55420, Word, (Game &game, u32 self, u32 source, u32 other)) {
    Frame frame(game, 0x20u);
    u32 count = word(game, source + 0x38u);
    u32 value = 0u;
    if (count != 0u) {
        value = word(game, other + 0x1Cu);
        if (value == 0u) {
            const u32 handle = word(game, other + 0x18u);
            if (handle == 0u) {
                gt_core_null_object_check(game);
                count = word(game, source + 0x38u);
            }
            value = word(game, handle + 0xCu);
        }
    }
    func_08A950D0(game, frame.at(0u), value, count, 0x10u);
    func_08A76ABC(game, self, frame.at(0u));
    gt_core_holder_destroy(game, frame.at(0u));
    return self;
}

// (self, arg1, arg2): tail-calls the handler in self+0x14's method at vtable+0x144 with (handler, self, arg1, arg2).
GT_FUNCTION(0x08A565C0u, func_08A565C0, Void, (Game &game, u32 self, u32 arg1, u32 arg2)) {
    const u32 object = word(game, self + 0x14u);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 vtable = word(game, object);
    call_address(game, word(game, vtable + 0x144u), {object, self, arg1, arg2});
}

// (self, arg1, arg2): tail-calls the handler in self+0x14's method at vtable+0x134 with (handler, self, arg1, arg2).
GT_FUNCTION(0x08A5670Cu, func_08A5670C, Word, (Game &game, u32 self, u32 arg1, u32 arg2)) {
    const u32 object = word(game, self + 0x14u);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 vtable = word(game, object);
    return call_address(game, word(game, vtable + 0x134u), {object, self, arg1, arg2}).v0;
}

// (object, slot): when the handler at object+0x14 answers non-zero at vtable+0x164, fills a stack record from the object in
// `slot` (vtable+0x5C), passes it to 0x08A566A8 and releases it; returns 1 if 0x08A566A8 answered non-zero, else 0.
GT_FUNCTION(0x08A56DDCu, func_08A56DDC, Word, (Game &game, u32 object, u32 slot)) {
    Frame frame(game, 0x20u);
    const u32 handler = word(game, object + 0x14u);
    if (handler == 0u) gt_core_null_object_check(game);
    const u32 probe = call_virtual(game, handler, 0x164u, {handler}).v0;
    if (probe == 0u) {
        return 0u;
    }
    const u32 second = word(game, slot);
    if (second == 0u) gt_core_null_object_check(game);
    call_virtual(game, second, 0x5Cu, {frame.at(0u), second});
    const u32 answered = func_08A566A8(game, object, frame.at(0u));
    func_08A69D68(game, frame.at(0u));
    return answered != 0u ? 1u : 0u;
}

// (self): if self's virtual at +0x28 answers non-zero, wraps self into a stack record and returns the result of the
// wrapped object's virtual at +0x40; otherwise returns 0x08A76DC8(self)'s 64-bit result.
GT_FUNCTION(0x08A57264u, func_08A57264, DoubleWord, (Game &game, u32 self)) {
    u32 result = 0u;
    u32 result_high = 0u;
    {
        Frame frame(game, 0x20u);
        const u32 found = call_virtual(game, self, 0x28u, {self}).v0;
        if (found != 0u) {
            func_08A56884(game, frame.at(0u), self);
            const u32 wrapped = word(game, frame.at(0u));
            if (wrapped == 0u) gt_core_null_object_check(game);
            const GuestResult both = call_virtual(game, wrapped, 0x40u, {wrapped});
            result = both.v0;
            result_high = both.v1;
            gt_core_holder_destroy(game, frame.at(0u));
        } else {
            const u64 both_2 = func_08A76DC8(game);
            result = static_cast<u32>(both_2);
            result_high = static_cast<u32>(both_2 >> 32);
        }
    }
    return pair(result, result_high);
}

// (self): like 08A57264 with the wrapped object's virtual at +0x50 and 0x08A76DEC(self) on the zero path.
GT_FUNCTION(0x08A574A8u, func_08A574A8, DoubleWord, (Game &game, u32 self)) {
    u32 result = 0u;
    u32 result_high = 0u;
    {
        Frame frame(game, 0x20u);
        const u32 found = call_virtual(game, self, 0x28u, {self}).v0;
        if (found != 0u) {
            func_08A56884(game, frame.at(0u), self);
            const u32 wrapped = word(game, frame.at(0u));
            if (wrapped == 0u) gt_core_null_object_check(game);
            const GuestResult both = call_virtual(game, wrapped, 0x50u, {wrapped});
            result = both.v0;
            result_high = both.v1;
            gt_core_holder_destroy(game, frame.at(0u));
        } else {
            const u64 both_2 = func_08A76DEC(game);
            result = static_cast<u32>(both_2);
            result_high = static_cast<u32>(both_2 >> 32);
        }
    }
    return pair(result, result_high);
}

// (self): if self's virtual at +0x28 answers non-zero, wraps self and returns the wrapped object's virtual at +0x54 as a
// float; otherwise returns 0x08A76DF8(self)'s float.
GT_FUNCTION(0x08A57548u, func_08A57548, Float, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    float result = 0.0f;
    const u32 found = call_virtual(game, self, 0x28u, {self}).v0;
    if (found == 0u) {
        result = func_08A76DF8(game);
    } else {
        func_08A56884(game, frame.at(0u), self);
        const u32 record = word(game, frame.at(0u));
        if (record == 0u) gt_core_null_object_check(game);
        result = call_pointer(game, word(game, word(game, record) + 0x54u), {record}).f0;
        gt_core_holder_destroy(game, frame.at(0u));
    }
    return result;
}

// (self, first, second, third): runs 0x08A76ACC(self), sets self's vtable to 0x08CB7730, stores first and second through
// 0x08A52A98 at self+0x14 and 0x08A56010 at self+0x18, and third at self+0x1C.
GT_FUNCTION(0x08A57714u, func_08A57714, Void, (Game &game, u32 self, u32 first, u32 second, u32 third)) {
    Frame frame(game, 0x20u);
    func_08A76ACC(game, self);
    put(game, self, 0x08CB7730u);
    func_08A52A98(game, self + 0x14u, first);
    func_08A56010(game, self + 0x18u, second);
    put(game, self + 0x1Cu, third);
}

// (self, -, mode, extra): returns 2; when mode is 2, fetches a handle with 0x08A57854, calls the object at word(extra)'s
// virtual +0x3C, passes handle, that result and extra+4 to 0x08A5670C and releases the handle.
GT_FUNCTION(0x08A57894u, adhoc_init_254118_setElement, Word, (Game &game, u32, u32 a1, u32 mode, u32 extra)) {
    Frame frame(game, 0x20u);
    if (mode == 2u) {
        func_08A57854(game, frame.at(0u), a1);
        const u32 handle = word(game, frame.at(0u));
        if (handle == 0u) gt_core_null_object_check(game);
        const u32 object = word(game, extra);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 answer_2 = call_virtual(game, object, 0x3Cu, {object}).v0;
        const u32 answer = answer_2;
        func_08A5670C(game, handle, answer, extra + 4u);
        return gt_core_holder_destroy(game, frame.at(0u));
    }
    return 2u;
}

// (self, -, mode, argument_slot): returns 1; when mode is 1, fetches a holder with 0x08A57854, calls the object at
// word(argument_slot)'s virtual +0x5C into a stack record, copies it to self through 0x08A56630 and drops the temporaries.
GT_FUNCTION(0x08A57BD4u, adhoc_init_254118_getMember, Word, (Game &game, u32 self, u32 a1, u32 mode, u32 argument_slot)) {
    Frame frame(game, 0x30u);
    if (mode != 1u) return 1u;
    func_08A57854(game, frame.at(4u), a1);
    const u32 holder = word(game, frame.at(4u));
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 node = word(game, argument_slot);
    if (node == 0u) gt_core_null_object_check(game);
    call_virtual(game, node, 0x5Cu, {frame.at(0u), node});
    func_08A56630(game, frame.at(8u), holder, frame.at(0u));
    if (self != frame.at(8u)) gt_core_holder_reset(game, self, word(game, frame.at(8u)));
    gt_core_holder_destroy(game, frame.at(8u));
    func_08A69D68(game, frame.at(0u));
    return gt_core_holder_destroy(game, frame.at(4u));
}

} // namespace gt::game
