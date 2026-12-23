// Structured rewrites of functions from 08A7C550 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A7C550 {

using namespace gt::game::structured;

// When the object pointer at *holder is set: 0x08A76AA0 builds a temporary smart pointer, the object's virtual +0x20 gets it
// with `extra` (a2), and the temporary is destroyed. a1 = holder, a2 = extra.
void func_08A7C550(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 1);
    const u32 extra = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = frame.at(0u);
    if (word(rt, holder) == 0u) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x08A76AA0u, {slot, holder, extra});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1358u});
    call_virtual(rt, ctx, object, 0x20u, {object, slot, extra});
    call(rt, ctx, guest::holder_destroy, {slot});
}

// Builds a temporary smart pointer with 0x08A91A38 (a1, a2), passes it to 0x08A7C5C8 of `self` (a0) and destroys it.
void func_08A7CB20(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = frame.at(0u);
    call(rt, ctx, 0x08A91A38u, {slot, argument(ctx, 1), argument(ctx, 2)});
    call(rt, ctx, 0x08A7C5C8u, {self, slot});
    call(rt, ctx, guest::holder_destroy, {slot});
}

// Gets a value from the object at *holder (a1) with 0x08A7BCC0, wraps it in a temporary smart pointer (0x08A91A38), passes
// that to 0x08A7C5C8 of `self` (a0) and destroys it.
void func_08A7CCB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = frame.at(0u);
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1368u});
    const u32 value = call(rt, ctx, 0x08A7BCC0u, {object});
    call(rt, ctx, 0x08A91A38u, {slot, value, holder});
    call(rt, ctx, 0x08A7C5C8u, {self, slot});
    call(rt, ctx, guest::holder_destroy, {slot});
}

// Allocates a 0x38-byte element, initialises it from 0x08CF6FDC, wraps it in a temporary smart pointer and stores that
// into the smart pointer `self` (a0).
void func_08A7FCD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 element_slot = frame.at(0u);
    const u32 temporary = frame.at(4u);
    const u32 element = call(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
    call(rt, ctx, 0x08A7E914u, {element, 0x08CF6FDCu});
    put(rt, element_slot, element);
    call(rt, ctx, 0x08A76AB4u, {temporary, element_slot});
    if (self != temporary) call(rt, ctx, guest::holder_reset, {self, word(rt, temporary)});
    call(rt, ctx, guest::holder_destroy, {temporary});
}

// Constructor: base 0x08A76ACC(self, a1), vtable 0x08CCFA70, member +0x14 from a1, then member +0x18 from a2 (tail call).
void func_08A80550(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A76ACCu, {self, first, second});
        put(rt, self, 0x08CCFA70u);
        give(ctx, 0x08CCFA70u);
        call(rt, ctx, 0x08A76ABCu, {self + 0x14u, first});
    }
    tail_call(ctx, 0x08A802CCu, {self + 0x18u, second});
}

// Constructor like 0x08A80550, but the member at +0x18 is built by 0x08A802BC from a stack slot holding a2.
void func_08A80608(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = frame.at(0u);
    call(rt, ctx, 0x08A76ACCu, {self, first, second});
    put(rt, self, 0x08CCFA70u);
    give(ctx, 0x08CCFA70u);
    call(rt, ctx, 0x08A76ABCu, {self + 0x14u, first});
    put(rt, slot, second);
    call(rt, ctx, 0x08A802BCu, {self + 0x18u, slot});
}

// Destructor of `self` (a0): sets vtable 0x08CB8798, destroys the members at +0x30 and +0x2C, releases the one at +0x14
// (0x08C28648) and tail-calls 0x08A780B0.
void func_08A8123C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CB8798u);
        give(ctx, 0x08CB8798u);
        call(rt, ctx, guest::holder_destroy, {self + 0x30u});
        call(rt, ctx, guest::holder_destroy, {self + 0x2Cu});
        call(rt, ctx, 0x08C28648u, {self + 0x14u, word(rt, self + 0x1Cu)});
    }
    tail_call(ctx, 0x08A780B0u, {self});
}

// Makes a boolean object that is true when the words at +0x18 and +0x1C of `object` (a0) are both zero, and stores it into
// the smart pointer `result` (a1).
void func_08A83C20(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 result = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = frame.at(0u);
    const u32 high = word(rt, object + 0x1Cu);
    const u32 bits = word(rt, object + 0x18u) | high;
    give(ctx, bits);
    call(rt, ctx, guest::new_bool_object, {slot, bits == 0u ? 1u : 0u});
    if (result != slot) call(rt, ctx, guest::holder_reset, {result, word(rt, slot)});
    call(rt, ctx, guest::holder_destroy, {slot});
}

// Decrements the 64-bit count at +0x18 of `object` (a0), has 0x08A83160 build a value for the new count and stores it into
// the smart pointer `result` (a1).
void func_08A83D70(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 result = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = frame.at(0u);
    const u32 low = word(rt, object + 0x18u), high = word(rt, object + 0x1Cu);
    const u32 next_low = low - 1u;
    const u32 carry = next_low < low ? 1u : 0u;
    const u32 next_high = carry + (high - 1u);
    put(rt, object + 0x18u, next_low);
    put(rt, object + 0x1Cu, next_high);
    give(ctx, low);
    call(rt, ctx, 0x08A83160u, {slot, carry, next_low, next_high});
    if (result != slot) call(rt, ctx, guest::holder_reset, {result, word(rt, slot)});
    call(rt, ctx, guest::holder_destroy, {slot});
}

// As 0x08A83D70, but 0x08A83160 gets the count from before the decrement.
void func_08A83E34(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 result = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = frame.at(0u);
    const u32 low = word(rt, object + 0x18u), high = word(rt, object + 0x1Cu);
    const u32 next_low = low - 1u;
    const u32 carry = next_low < low ? 1u : 0u;
    put(rt, object + 0x18u, next_low);
    put(rt, object + 0x1Cu, carry + (high - 1u));
    give(ctx, next_low);
    call(rt, ctx, 0x08A83160u, {slot, carry, low, high});
    if (result != slot) call(rt, ctx, guest::holder_reset, {result, word(rt, slot)});
    call(rt, ctx, guest::holder_destroy, {slot});
}

// Constructor: base 0x08A5CFB8(self, a1), vtable 0x08CD2648, member +0x18 from a2, then member +0x1C from a3 (tail call).
void func_08A845C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 base_argument = argument(ctx, 1);
    const u32 first = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A5CFB8u, {self, base_argument, first, second});
        put(rt, self, 0x08CD2648u);
        give(ctx, 0x08CD2648u);
        call(rt, ctx, 0x08A76ABCu, {self + 0x18u, first});
    }
    tail_call(ctx, 0x08A76ABCu, {self + 0x1Cu, second});
}

// Asks the object at self+0x14 (virtual +8); if it answers non-zero, calls its virtual +0xC and then tail-calls the
// virtual +0xC0 of `self` (a0) with a1.
void func_08A853D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 member = word(rt, self + 0x14u);
        if (call_virtual(rt, ctx, member, 8u, {member, value}) == 0u) return;
        const u32 reloaded = word(rt, self + 0x14u);
        call_virtual(rt, ctx, reloaded, 0xCu, {reloaded});
        target = word(rt, word(rt, self) + 0xC0u);
    }
    tail_call(ctx, target, {self, value});
}

} // namespace st_08A7C550
} // namespace gt::game

GT_DECOMP(0x08A7C550u, gt::game::st_08A7C550::func_08A7C550, gt::ReturnKind::Word);
GT_DECOMP(0x08A7CB20u, gt::game::st_08A7C550::func_08A7CB20, gt::ReturnKind::Word);
GT_DECOMP(0x08A7CCB8u, gt::game::st_08A7C550::func_08A7CCB8, gt::ReturnKind::Word);
GT_DECOMP(0x08A7FCD0u, gt::game::st_08A7C550::func_08A7FCD0, gt::ReturnKind::Word);
GT_DECOMP(0x08A80550u, gt::game::st_08A7C550::func_08A80550, gt::ReturnKind::Word);
GT_DECOMP(0x08A80608u, gt::game::st_08A7C550::func_08A80608, gt::ReturnKind::Word);
GT_DECOMP(0x08A8123Cu, gt::game::st_08A7C550::func_08A8123C, gt::ReturnKind::Word);
GT_DECOMP(0x08A83C20u, gt::game::st_08A7C550::func_08A83C20, gt::ReturnKind::Word);
GT_DECOMP(0x08A83D70u, gt::game::st_08A7C550::func_08A83D70, gt::ReturnKind::Word);
GT_DECOMP(0x08A83E34u, gt::game::st_08A7C550::func_08A83E34, gt::ReturnKind::Word);
GT_DECOMP(0x08A845C8u, gt::game::st_08A7C550::func_08A845C8, gt::ReturnKind::Word);
GT_DECOMP(0x08A853D0u, gt::game::st_08A7C550::func_08A853D0, gt::ReturnKind::Word);
