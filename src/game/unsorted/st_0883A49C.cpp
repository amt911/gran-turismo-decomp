// Structured rewrites of functions from 0883A49C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0883A49C {

using namespace gt::game::structured;

// One-shot shutdown: if the global flag at 0x08CE2C20 is set, calls 0x08930908 and 0x08930910 and clears the flag.
// v0 is the flag byte (unchanged when clear; 0x08930910's result when set).
void func_0883A49C(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kFlag = 0x08CE2C20u;
    GuestFrame frame(ctx, 0x10u);
    const u32 flag = u8_at(rt, kFlag);
    if (flag != 0u) {
        call(rt, ctx, 0x08930908u, {});
        call(rt, ctx, 0x08930910u, {});
        put8(rt, kFlag, 0u);
    } else {
        give(ctx, flag);
    }
}

// destination (a0) is a holder slot, count (a1) a positive count, key (a2) a lookup key: builds an integer object for the
// price of `key` (through 0x0883B848 and guest::get_car_sell_price) and moves it into the destination holder.
void func_0883D988(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 key = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    if (count > 0) {
        const u64 pair = call_wide(rt, ctx, 0x0883B848u, {key, static_cast<u32>(count)});
        const u32 value = call(rt, ctx, guest::get_car_sell_price, {static_cast<u32>(pair), static_cast<u32>(pair >> 32)});
        call(rt, ctx, guest::new_integer_object, {frame.at(0u), value});
        if (destination != frame.at(0u)) call(rt, ctx, guest::holder_reset, {destination, word(rt, frame.at(0u))});
        call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    }
}

// Copy-constructs `out` (a0) from `source` (a1) with the 0x08CF6ED8 constructor and then tail-calls 0x08841808(out, source).
void func_088418B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A76AB4u, {out, 0x08CF6ED8u});
    tail_call(ctx, 0x08841808u, {out, source});
}

// Sets the vtable of self (a0) to 0x08CBD678, destroys and clears the owned object at self+0x18 (passing the word at
// self+0x14), then tail-calls 0x08A780B0(self). v0 is 0x08CBD678 when there was nothing to destroy.
void func_08845A78(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 result = 0x08CBD678u;
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CBD678u);
        const u32 owned = word(rt, self + 0x18u);
        if (owned != 0u) {
            result = call_pointer(rt, ctx, word(rt, word(rt, owned)), {owned, word(rt, self + 0x14u)});
            put(rt, self + 0x18u, 0u);
            put(rt, self + 0x14u, 0u);
        }
    }
    give(ctx, result);
    tail_call(ctx, 0x08A780B0u, {self});
}

// self (a0), holder (a1) a pointer to an object pointer: builds a name object (0x08C9D04C) and calls the object's
// virtual +0x9C with it (sp+0x18); if the type the result reports (virtual +0x3C) equals 0x088D47E4, builds a second
// name (0x08C9D054), calls +0x9C again (sp+0x1C) and passes its virtual +0xDC(0) to 0x088D5588 on 0x08846E50(self).
void func_0884C244(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9CB80u});
    const u32 fill = word(rt, word(rt, object) + 0x9Cu);
    call(rt, ctx, 0x08A69B3Cu, {frame.at(8u), 0x08C9D04Cu});
    const u32 created = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    call(rt, ctx, 0x08A76ACCu, {created});
    put(rt, created, 0x08CB6B88u);
    call(rt, ctx, 0x08A6972Cu, {created + 0x14u, frame.at(8u)});
    put(rt, frame.at(0xCu), created);
    call(rt, ctx, 0x08A76AB4u, {frame.at(0x14u), frame.at(0xCu)});
    call(rt, ctx, 0x08A69D68u, {frame.at(8u)});
    call_pointer(rt, ctx, fill, {frame.at(0x18u), object, frame.at(0x14u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(0x14u)});
    const u32 type_holder = word(rt, frame.at(0x18u));
    if (type_holder == 0u) call(rt, ctx, guest::null_object_check, {0x08C9CB80u});
    const u32 type = call_virtual(rt, ctx, type_holder, 0x3Cu, {type_holder});
    const u32 expected = call(rt, ctx, 0x088D47E4u, {});
    if (type == expected) {
        const u32 second = word(rt, holder);
        if (second == 0u) call(rt, ctx, guest::null_object_check, {0x08C9CB80u});
        const u32 fill2 = word(rt, word(rt, second) + 0x9Cu);
        call(rt, ctx, 0x08A69B3Cu, {frame.at(0u), 0x08C9D054u});
        const u32 created2 = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
        call(rt, ctx, 0x08A76ACCu, {created2});
        put(rt, created2, 0x08CB6B88u);
        call(rt, ctx, 0x08A6972Cu, {created2 + 0x14u, frame.at(0u)});
        put(rt, frame.at(4u), created2);
        call(rt, ctx, 0x08A76AB4u, {frame.at(0x10u), frame.at(4u)});
        call(rt, ctx, 0x08A69D68u, {frame.at(0u)});
        call_pointer(rt, ctx, fill2, {frame.at(0x1Cu), second, frame.at(0x10u)});
        call(rt, ctx, guest::holder_destroy, {frame.at(0x10u)});
        const u32 destination = call(rt, ctx, 0x08846E50u, {self});
        const u32 source_holder = word(rt, frame.at(0x1Cu));
        if (source_holder == 0u) call(rt, ctx, guest::null_object_check, {0x08C9CB80u});
        const u32 source = call_virtual(rt, ctx, source_holder, 0xDCu, {source_holder, 0u});
        call(rt, ctx, 0x088D5588u, {destination, source});
        call(rt, ctx, guest::holder_destroy, {frame.at(0x1Cu)});
    }
    call(rt, ctx, guest::holder_destroy, {frame.at(0x18u)});
}

// Constructor: 0x08A76ACC(self, a1, a2, a3); sets vtable 0x08CBD348, +0x18 = a2, +0x1C = a3, half +0x20 = t0, half +0x22 = 0.
void func_0884C52C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 fourth = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A76ACCu, {self, first, second, third});
    put(rt, self, 0x08CBD348u);
    put(rt, self + 0x18u, second);
    put(rt, self + 0x1Cu, third);
    put16(rt, self + 0x20u, fourth);
    put16(rt, self + 0x22u, 0u);
    give(ctx, 0x08CBD348u);
}

// Constructor: 0x08A76ACC(self); sets vtable 0x08CBD348, +0x18 = a2, +0x1C = a3, half +0x20 = t0, half +0x22 = t1.
void func_0884C5F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 fourth = argument(ctx, 4);
    const u32 fifth = argument(ctx, 5);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A76ACCu, {self});
    put16(rt, self + 0x22u, fifth);
    put(rt, self, 0x08CBD348u);
    put(rt, self + 0x18u, second);
    put(rt, self + 0x1Cu, third);
    put16(rt, self + 0x20u, fourth);
    give(ctx, 0x08CBD348u);
}

// Allocates a 0x28-byte record, fills it with 0x0884C590(record, a1, a2, a3, t0), stores it in the stack word and hands
// that word to 0x08A76AB4(object, &word).
void func_0884CB98(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 fourth = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    const u32 record = call(rt, ctx, 0x08A5BC20u, {0x28u, 4u});
    call(rt, ctx, 0x0884C590u, {record, argument(ctx, 1), second, third, fourth});
    put(rt, frame.at(0u), record);
    call(rt, ctx, 0x08A76AB4u, {object, frame.at(0u)});
}

// a0 and a1 (a slot) go to 0x0884D3D8 to get a container; the object in the slot (assert 0x08C9D158 when null) gives
// its virtual +0xDC(object, 0), and the pair (container, that value) is tail-called to 0x088972BC.
void func_0884D550(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 slot = argument(ctx, 1);
    u32 container;
    u32 value;
    {
        GuestFrame frame(ctx, 0x10u);
        container = call(rt, ctx, 0x0884D3D8u, {first, slot});
        const u32 object = word(rt, slot);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D158u});
        value = call_virtual(rt, ctx, object, 0xDCu, {object, 0u});
    }
    tail_call(ctx, 0x088972BCu, {container, value});
}

// Copy-constructs `out` (a0) from `source` (a1) with the 0x08CF6ED8 constructor and then tail-calls 0x08858784(out, source).
void func_08858830(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A76AB4u, {out, 0x08CF6ED8u});
    tail_call(ctx, 0x08858784u, {out, source});
}

// Locks the member at self+8 (guest::heap_lock), calls 0x088619A8(word(self+4), vtable+0x7C, +0x80, +0x84, and the word at
// vtable+0x88 when the byte at vtable+0x19 is set, else 0), unlocks the member and returns that call's result.
void func_0885BDA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 member = self + 8u;
    call(rt, ctx, guest::heap_lock, {member});
    const u32 vtable = word(rt, self);
    const u32 fifth = u8_at(rt, vtable + 0x19u) != 0u ? word(rt, vtable + 0x88u) : 0u;
    const u32 result = call(rt, ctx, 0x088619A8u, {word(rt, self + 4u), word(rt, vtable + 0x7Cu), word(rt, vtable + 0x80u),
                                                     word(rt, vtable + 0x84u), fifth});
    call(rt, ctx, guest::heap_unlock, {member});
    give(ctx, result);
}

} // namespace st_0883A49C
} // namespace gt::game

GT_DECOMP(0x0883A49Cu, gt::game::st_0883A49C::func_0883A49C, gt::ReturnKind::Word);
GT_DECOMP(0x0883D988u, gt::game::st_0883A49C::func_0883D988, gt::ReturnKind::Word);
GT_DECOMP(0x088418B4u, gt::game::st_0883A49C::func_088418B4, gt::ReturnKind::Void);
GT_DECOMP(0x08845A78u, gt::game::st_0883A49C::func_08845A78, gt::ReturnKind::Word);
GT_DECOMP(0x0884C244u, gt::game::st_0883A49C::func_0884C244, gt::ReturnKind::Word);
GT_DECOMP(0x0884C52Cu, gt::game::st_0883A49C::func_0884C52C, gt::ReturnKind::Word);
GT_DECOMP(0x0884C5F4u, gt::game::st_0883A49C::func_0884C5F4, gt::ReturnKind::Word);
GT_DECOMP(0x0884CB98u, gt::game::st_0883A49C::func_0884CB98, gt::ReturnKind::Word);
GT_DECOMP(0x0884D550u, gt::game::st_0883A49C::func_0884D550, gt::ReturnKind::Word);
GT_DECOMP(0x08858830u, gt::game::st_0883A49C::func_08858830, gt::ReturnKind::Void);
GT_DECOMP(0x0885BDA8u, gt::game::st_0883A49C::func_0885BDA8, gt::ReturnKind::Word);
