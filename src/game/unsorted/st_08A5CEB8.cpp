// Structured rewrites of functions from 08A5CEB8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A5CEB8 {

using namespace gt::game::structured;

// When 0x08A5BBD4 accepts the arguments, 0x08A5CD48 builds a temporary string from them, 0x08B097A4 consumes its text and
// the string's reference is released. self is a0; a1-a3 and t0 are passed on.
void func_08A5CEB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    const u32 fourth = argument(ctx, 3);
    const u32 fifth = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    if (call(rt, ctx, 0x08A5BBD4u, {self, second, third, fourth, fifth}) == 0u) return;
    call(rt, ctx, 0x08A5CD48u, {frame.at(4u), self, second, third, fourth, fifth});
    call(rt, ctx, 0x08B097A4u, {word(rt, frame.at(4u)), 1u});
    const u32 text = word(rt, frame.at(4u));
    const u32 header = text - 0xCu;
    give(ctx, 0x08D74FD0u);  // the header of the shared empty string, which is never released
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
}

// Destructor: installs the vtable 0x08CD2578, drops the weak reference at +0x10, clears the queue at +0x0C and the base,
// then tail-calls 0x08A5BC54(self, 0x14, 4).
void func_08A5D544(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 block = word(rt, self + 0x10u);
        put(rt, self, 0x08CD2578u);
        give(ctx, 0x08CD2578u);
        if (block != 0u) call(rt, ctx, guest::object_release_weak, {block});
        call(rt, ctx, 0x08A69D68u, {self + 0xCu});
        call(rt, ctx, 0x08A5BB5Cu, {self});
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x14u, 4u});
}

// Assignment of other to self: 0x08A781D4 assigns the base part, then the two words at +0x18 and +0x1C are copied.
// Returns self.
void func_08A5D888(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (self != other) {
        call(rt, ctx, 0x08A781D4u, {self, other});
        const u32 low = word(rt, other + 0x18u);
        const u32 high = word(rt, other + 0x1Cu);
        put(rt, self + 0x18u, low);
        put(rt, self + 0x1Cu, high);
    }
    give(ctx, self);
}

// Calls 0x08A76AB4(out, 0x08CF6ED8), then tail-calls 0x08A5DC48(out, source).
void func_08A5DCF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A76AB4u, {out, 0x08CF6ED8u});
    }
    tail_call(ctx, 0x08A5DC48u, {out, source});
}

// Asks the object held at *holder (a2) for a 64-bit value (virtual +0x50), boxes it in a temporary and copies that into
// out (a0) with 0x08A76ABC. Returns out.
void func_08A5DF58(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB0080u});
    const u32 low = call_virtual(rt, ctx, object, 0x50u, {object});
    const u32 high = given_high(ctx);
    call(rt, ctx, guest::new_long_object, {frame.at(0u), 0u, low, high});
    call(rt, ctx, 0x08A76ABCu, {out, frame.at(0u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    give(ctx, out);
}

// Stores into the holder (a1) a new boolean object that says whether the 64-bit value at +0x18 of object (a0) is zero.
void func_08A5EA7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 high = word(rt, object + 0x1Cu);
    const u32 low = word(rt, object + 0x18u);
    call(rt, ctx, guest::new_bool_object, {frame.at(0u), (low | high) == 0u ? 1u : 0u});
    if (holder != frame.at(0u)) call(rt, ctx, guest::holder_reset, {holder, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Pre-decrement of the 64-bit counter at +0x18 of object (a0): the holder (a1) gets a new long object with the new value.
void func_08A5EBCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 low = word(rt, object + 0x18u);
    const u32 high = word(rt, object + 0x1Cu);
    const u32 next_low = low - 1u;
    const u32 carry = next_low < low ? 1u : 0u;  // of low + 0xFFFFFFFF
    const u32 next_high = carry + (high - 1u);
    put(rt, object + 0x18u, next_low);
    put(rt, object + 0x1Cu, next_high);
    call(rt, ctx, guest::new_long_object, {frame.at(0u), carry, next_low, next_high});
    if (holder != frame.at(0u)) call(rt, ctx, guest::holder_reset, {holder, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Post-decrement of the 64-bit counter at +0x18 of object (a0): the holder (a1) gets a new long object with the old value.
void func_08A5EC90(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 low = word(rt, object + 0x18u);
    const u32 high = word(rt, object + 0x1Cu);
    const u32 next_low = low - 1u;
    const u32 carry = next_low < low ? 1u : 0u;  // of low + 0xFFFFFFFF
    put(rt, object + 0x18u, next_low);
    put(rt, object + 0x1Cu, carry + (high - 1u));
    call(rt, ctx, guest::new_long_object, {frame.at(0u), carry, low, high});
    if (holder != frame.at(0u)) call(rt, ctx, guest::holder_reset, {holder, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// The holder (a1) gets a new long object with the bitwise NOT of the 64-bit value at +0x18 of object (a0).
void func_08A5F054(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 low = word(rt, object + 0x18u);
    const u32 high = word(rt, object + 0x1Cu);
    call(rt, ctx, guest::new_long_object, {frame.at(0u), holder, ~low, ~high});
    if (holder != frame.at(0u)) call(rt, ctx, guest::holder_reset, {holder, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Reset of self: 0x08A77FF8 on the base, the holder at +0x14 gets what 0x08A61BC0 makes from 0x08CF6ED8, and the list at
// +0x18 is cleared and linked back to itself.
void func_08A60E5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = self + 0x14u;
    const u32 list = self + 0x18u;
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A77FF8u, {self});
    call(rt, ctx, 0x08A61BC0u, {frame.at(0u), 0x08CF6ED8u});
    if (holder != frame.at(0u)) call(rt, ctx, guest::holder_reset, {holder, word(rt, frame.at(0u))});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    call(rt, ctx, 0x08C1F510u, {list});
    put(rt, self + 0x18u, list);
    put(rt, list + 4u, list);
}

// 0x08A60D90 fills a temporary holder from a1; 0x08A60BF4 looks up a holder through its object, and self (a0) takes that
// holder's object unless it is self already.
void func_08A60FB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A60D90u, {frame.at(0u), source});
    const u32 object = word(rt, frame.at(0u));
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB01D8u});
    const u32 found = call(rt, ctx, 0x08A60BF4u, {object});
    if (found != self) call(rt, ctx, guest::holder_reset, {self, word(rt, found)});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Destructor: installs the vtable 0x08CD2468, clears the list at +0x18, destroys the holder at +0x14 and tail-calls
// 0x08A780B0(self).
void func_08A61280(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CD2468u);
        give(ctx, 0x08CD2468u);
        call(rt, ctx, 0x08C1F510u, {self + 0x18u});
        call(rt, ctx, guest::holder_destroy, {self + 0x14u});
    }
    tail_call(ctx, 0x08A780B0u, {self});
}

} // namespace st_08A5CEB8
} // namespace gt::game

GT_DECOMP(0x08A5CEB8u, gt::game::st_08A5CEB8::func_08A5CEB8, gt::ReturnKind::Word);
GT_DECOMP(0x08A5D544u, gt::game::st_08A5CEB8::func_08A5D544, gt::ReturnKind::Word);
GT_DECOMP(0x08A5D888u, gt::game::st_08A5CEB8::func_08A5D888, gt::ReturnKind::Word);
GT_DECOMP(0x08A5DCF8u, gt::game::st_08A5CEB8::func_08A5DCF8, gt::ReturnKind::Void);
GT_DECOMP(0x08A5DF58u, gt::game::st_08A5CEB8::func_08A5DF58, gt::ReturnKind::Word);
GT_DECOMP(0x08A5EA7Cu, gt::game::st_08A5CEB8::func_08A5EA7C, gt::ReturnKind::Word);
GT_DECOMP(0x08A5EBCCu, gt::game::st_08A5CEB8::func_08A5EBCC, gt::ReturnKind::Word);
GT_DECOMP(0x08A5EC90u, gt::game::st_08A5CEB8::func_08A5EC90, gt::ReturnKind::Word);
GT_DECOMP(0x08A5F054u, gt::game::st_08A5CEB8::func_08A5F054, gt::ReturnKind::Word);
GT_DECOMP(0x08A60E5Cu, gt::game::st_08A5CEB8::func_08A60E5C, gt::ReturnKind::Word);
GT_DECOMP(0x08A60FB0u, gt::game::st_08A5CEB8::func_08A60FB0, gt::ReturnKind::Word);
GT_DECOMP(0x08A61280u, gt::game::st_08A5CEB8::func_08A61280, gt::ReturnKind::Word);
