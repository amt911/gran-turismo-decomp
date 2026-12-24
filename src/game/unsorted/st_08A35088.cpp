// Structured rewrites of functions from 08A35088 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A35088 {

using namespace gt::game::structured;

// Releases the member at +0x1C of `self` (0x08A35088), asserts it is non-null, then tail-calls 0x08A3A66C(member, second).
void func_08A350C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    u32 member;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A35088u, {self});
        member = word(rt, self + 0x1Cu);
        if (member == 0u) call(rt, ctx, guest::null_object_check, {0x08CACEC8u});
    }
    tail_call(ctx, 0x08A3A66Cu, {member, second});
}

// `self` (a0) has a member at +0x18 (asserted non-null): runs 0x08A3A73C(member, a1, 0) and then tail-calls
// 0x08A3A5BC(member, a2, a3, t0 & 0xFF) with the incoming f12 unchanged.
void func_08A3523C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 fourth = argument(ctx, 4) & 0xFFu;
    u32 member;
    {
        GuestFrame frame(ctx, 0x30u);
        const u32 target = word(rt, self + 0x18u);
        if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CACEC8u});
        call(rt, ctx, 0x08A3A73Cu, {target, first, 0u});
        member = word(rt, self + 0x18u);
        if (member == 0u) call(rt, ctx, guest::null_object_check, {0x08CACEC8u});
    }
    tail_call(ctx, 0x08A3A5BCu, {member, second, third, fourth});
}

// Destructor of `self`: sets vtable 0x08CCE588, runs the base destructor 0x08A35114, releases the three holders at
// +0x1C, +0x18 and +0x14, then tail-calls 0x08A780B0(self).
void func_08A357FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CCE588u);
        call(rt, ctx, 0x08A35114u, {self});
        call(rt, ctx, guest::holder_destroy, {self + 0x1Cu});
        call(rt, ctx, guest::holder_destroy, {self + 0x18u});
        call(rt, ctx, guest::holder_destroy, {self + 0x14u});
    }
    tail_call(ctx, 0x08A780B0u, {self});
}

// Destructor of `self`, identical to 08A357FC: vtable 0x08CCE588, base destructor 0x08A35114, the holders at +0x1C,
// +0x18 and +0x14 released, then tail-call 0x08A780B0(self).
void func_08A35848(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CCE588u);
        call(rt, ctx, 0x08A35114u, {self});
        call(rt, ctx, guest::holder_destroy, {self + 0x1Cu});
        call(rt, ctx, guest::holder_destroy, {self + 0x18u});
        call(rt, ctx, guest::holder_destroy, {self + 0x14u});
    }
    tail_call(ctx, 0x08A780B0u, {self});
}

// (holder, owner, left, right): looks up the entry for word(left)/word(right) in owner + 0x14 with 0x08B488BC and
// hands it (or word(right) when there is none) to 0x08B85EB8(holder, value, scratch); returns `holder`.
void func_08A3713C(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    const u32 left = argument(ctx, 2);
    const u32 right = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 entry = call(rt, ctx, 0x08B488BCu, {owner + 0x14u, word(rt, left), word(rt, right)});
    if (entry != 0u) {
        call(rt, ctx, 0x08B85EB8u, {holder, entry, frame.at(0x1u)});
    } else {
        call(rt, ctx, 0x08B85EB8u, {holder, word(rt, right), frame.at(0u)});
    }
    give(ctx, holder);
}

// (self, holder, count, object): with a positive count 0x08A85940(&entry, object) gives an entry whose virtual +0x3C is
// asked, and 0x08A38038(&element, holder) gives an element that receives the answer at +0x14 (0x08B1ED7C); both
// temporaries are released. Otherwise the element's word at +0x9D8 goes into a new integer object (0x08A85B1C) that
// `self` receives (holder_reset) and that is released. 0x08A38524 closes the frame in both cases.
void func_08A38418(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 object = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    if (count > 0) {
        call(rt, ctx, 0x08A85940u, {frame.at(0xCu), object});
        const u32 entry = word(rt, frame.at(0xCu));
        if (entry == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD294u});
        const u32 answer = call_virtual(rt, ctx, entry, 0x3Cu, {entry});
        call(rt, ctx, guest::holder_destroy, {frame.at(0xCu)});
        call(rt, ctx, 0x08A38038u, {frame.at(0x8u), holder});
        const u32 element = word(rt, frame.at(0x8u));
        if (element == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD29Cu});
        call(rt, ctx, 0x08B1ED7Cu, {element + 0x14u, answer});
        call(rt, ctx, guest::holder_destroy, {frame.at(0x8u)});
    } else {
        call(rt, ctx, 0x08A38038u, {frame.at(0x4u), holder});
        const u32 element = word(rt, frame.at(0x4u));
        if (element == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD29Cu});
        const u32 value = word(rt, element + 0x9D8u);
        put(rt, frame.at(0x10u), value);
        call(rt, ctx, guest::holder_destroy, {frame.at(0x4u)});
        call(rt, ctx, guest::new_integer_object, {frame.at(0u), word(rt, frame.at(0x10u))});
        if (self != frame.at(0u)) call(rt, ctx, guest::holder_reset, {self, word(rt, frame.at(0u))});
        call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    }
    call(rt, ctx, 0x08A38524u, {frame.at(0u)});
}

// Constructor of `self`: 0x08A76ACC initialises the object, vtable 0x08CCB088 is set, 1.0f goes at +0x18 and -1.0f at
// +0x40, the remaining fields are cleared and the 32 words from +0x50 are zeroed. v0 ends at the last word written.
void func_08A38A70(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self, 0x08CCB088u);
    put_float(rt, self + 0x18u, 1.0f);
    put(rt, self + 0x14u, 0u);
    put(rt, self + 0x1Cu, 0u);
    put(rt, self + 0x20u, 0u);
    put(rt, self + 0x24u, 0u);
    put(rt, self + 0x28u, 0u);
    put(rt, self + 0x2Cu, 0u);
    put(rt, self + 0x38u, 0u);
    put(rt, self + 0x3Cu, 0u);
    put(rt, self + 0x48u, 0u);
    put(rt, self + 0x4Cu, 0u);
    put_float(rt, self + 0x40u, -1.0f);
    put(rt, self + 0x30u, 0u);
    put(rt, self + 0xD0u, 0u);
    put(rt, self + 0xD4u, 0u);
    u32 field = self;
    for (u32 index = 0u; index < 0x20u; ++index) {
        put(rt, field + 0x50u, 0u);
        field += 4u;
    }
    give(ctx, field);
}

// (out, key): 0x08A39AF0 fills the holder at `out` from `key`; the object's +0x124 mutex is locked (heap_lock), the
// three words at +0x18, +0x1C and +0x20 are cleared, the mutex is unlocked (heap_unlock) and the holder is destroyed.
void func_08A39B70(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A39AF0u, {frame.at(0u), key});
    const u32 object = word(rt, frame.at(0u));
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD480u});
    call(rt, ctx, guest::heap_lock, {object + 0x124u});
    put(rt, object + 0x1Cu, 0u);
    put(rt, object + 0x18u, 0u);
    put(rt, object + 0x20u, 0u);
    call(rt, ctx, guest::heap_unlock, {object + 0x124u});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// When `self` has a member at +0x14 and none at +0x18 yet: starts 0x08ABC990(member, - , word(+0x1C), float(+0x20),
// byte(+0x24)) and stores its result at +0x18, then clears the byte at +0x2C. Returns the member's word when it exists
// and the member at +0x18 already does, or the word at +0x18 left by the call; with no member at +0x14 v0 is left alone.
void func_08A3A348(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 member = word(rt, self + 0x14u);
    if (member == 0u) return;
    const u32 existing = word(rt, self + 0x18u);
    if (existing != 0u) {
        give(ctx, existing);
        return;
    }
    const u32 handle = call(rt, ctx, 0x08ABC990u, {member, argument(ctx, 1), word(rt, self + 0x1Cu), u8_at(rt, self + 0x24u)},
                            {float_at(rt, self + 0x20u)});
    put(rt, self + 0x18u, handle);
    put8(rt, self + 0x2Cu, 0u);
}

} // namespace st_08A35088
} // namespace gt::game

GT_DECOMP(0x08A350C4u, gt::game::st_08A35088::func_08A350C4, gt::ReturnKind::Word);
GT_DECOMP(0x08A3523Cu, gt::game::st_08A35088::func_08A3523C, gt::ReturnKind::Word);
GT_DECOMP(0x08A357FCu, gt::game::st_08A35088::func_08A357FC, gt::ReturnKind::Word);
GT_DECOMP(0x08A35848u, gt::game::st_08A35088::func_08A35848, gt::ReturnKind::Word);
GT_DECOMP(0x08A3713Cu, gt::game::st_08A35088::func_08A3713C, gt::ReturnKind::Word);
GT_DECOMP(0x08A38418u, gt::game::st_08A35088::func_08A38418, gt::ReturnKind::Word);
GT_DECOMP(0x08A38A70u, gt::game::st_08A35088::func_08A38A70, gt::ReturnKind::Word);
GT_DECOMP(0x08A39B70u, gt::game::st_08A35088::func_08A39B70, gt::ReturnKind::Word);
GT_DECOMP(0x08A3A348u, gt::game::st_08A35088::func_08A3A348, gt::ReturnKind::Word);
