// Structured rewrites of functions from 08A9FE54 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A9FE54 {

using namespace gt::game::structured;

// a1 = destination pair: calls 0x08AA1DE8 with the frame as a1 (a0 kept), then stores the resulting two words at *a1.
void func_08AA1EAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08AA1DE8u, {argument(ctx, 0), frame.at(0u)});
    const u32 low = word(rt, frame.at(0u));
    const u32 high = word(rt, frame.at(4u));
    put(rt, out, low);
    put(rt, out + 4u, high);
    give_pair(ctx, low, high);
}

// self = a0, holder = a1: calls (*holder)->vtable[0xC](self, *holder) and returns self; a null *holder is reported first.
void func_08AA27A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, argument(ctx, 1));
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB2B50u});
    call_virtual(rt, ctx, object, 0xCu, {self, object});
    give(ctx, self);
}

// a0 = holder: calls (*a0)->vtable[0x48](*a0) and leaves its result; a null object is reported first.
void func_08AA2964(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0));
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB2B50u});
    call_virtual(rt, ctx, object, 0x48u, {object});
}

// self = a0: registers getters and named values on self's object at +0 and returns self.
void func_08AA5944(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    Saved saved(rt, ctx, frame, {{16u, 0x30u}, {17u, 0x34u}, {18u, 0x38u}, {31u, 0x3Cu}});
    call(rt, ctx, 0x08A69B3Cu, {frame.at(0u), 0x08CB2E2Cu});
    const u32 block = call(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
    call(rt, ctx, 0x08A7E914u, {block, frame.at(0u)});
    put(rt, frame.at(4u), block);
    call(rt, ctx, 0x08A76AB4u, {self, frame.at(4u)});
    call(rt, ctx, 0x08A69D68u, {frame.at(0u)});
    const auto object_of_self = [&]() {
        const u32 object = word(rt, self);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB2E30u});
        return object;
    };
    const auto getter = [&](u32 address) {
        const u32 object = object_of_self();
        const u32 value = call(rt, ctx, address, {});
        call(rt, ctx, 0x08A7CC30u, {object, value});
    };
    const auto built = [&](u32 builder, u32 temporary) {
        const u32 object = object_of_self();
        call(rt, ctx, builder, {temporary});
        call(rt, ctx, 0x08A7CE50u, {object, temporary});
        call(rt, ctx, guest::holder_destroy, {temporary});
    };
    const auto named = [&](u32 temporary, u32 number, u32 name) {
        const u32 object = object_of_self();
        call(rt, ctx, guest::new_integer_object, {temporary, number});
        call(rt, ctx, 0x08B86E98u, {object, name, temporary});
        call(rt, ctx, guest::holder_destroy, {temporary});
    };
    getter(0x08A88C04u);
    getter(0x08A6ACA8u);
    built(0x08AA4468u, frame.at(0x28u));
    built(0x08AB6AD0u, frame.at(0x24u));
    named(frame.at(0x20u), 1u, 0x08CB2E38u);
    named(frame.at(0x1Cu), 2u, 0x08CB2E40u);
    named(frame.at(0x18u), 6u, 0x08CB2E48u);
    named(frame.at(0x14u), 0u, 0x08CB2E50u);
    named(frame.at(0x10u), 4u, 0x08CB2E58u);
    named(frame.at(0xCu), 2u, 0x08CB2E5Cu);
    named(frame.at(8u), 1u, 0x08CB2E64u);
    getter(0x08AB2AA4u);
    getter(0x08A68CD4u);
    getter(0x08AB5E50u);
    getter(0x08AB5454u);
    const u32 object = object_of_self();
    call(rt, ctx, 0x08BE6098u, {object, 0x08CB2E68u, 0x08AA593Cu, 0x08AA593Cu});
    give(ctx, self);
}

// a0, a1 = byte value: calls 0x08AA5D2C(a0, &byte, 1) and returns its result.
void func_08AA5D90(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put8(rt, frame.at(0u), argument(ctx, 1));
    call(rt, ctx, 0x08AA5D2Cu, {argument(ctx, 0), frame.at(0u), 1u});
}

// self = a0, half = a1: calls 0x08AA5DB4(self, half & 0xFFFF) and returns self.
void func_08AA602C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08AA5DB4u, {self, argument(ctx, 1) & 0xFFFFu});
    give(ctx, self);
}

// kind = a0 (format letter), holder = a1 (pointer to object), destination = a2: converts the object's value to the type
// named by kind and passes it to 0x08BEED1C(destination, bytes, size); returns that call's result.
void func_08AA72CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 kind = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    const u32 destination = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    u32 low = 0u;
    u32 high = 0u;
    const u32 object = word(rt, holder);
    if (object != 0u) {
        call_virtual(rt, ctx, object, 0x50u, {object});
        low = given(ctx);
        high = given_high(ctx);
    }
    u32 size = 0u;
    if (kind - 'B' < 0x32u) {
        switch (kind) {
        case 'B':
        case 'b':
            size = 1u;
            break;
        case 'S':
        case 's':
            size = 2u;
            break;
        case 'I':
        case 'i':
            size = 4u;
            break;
        case 'L':
        case 'l':
            size = 8u;
            break;
        case 'F':
        case 'f': {
            size = 4u;
            u32 bits = 0u;
            const u32 floating = word(rt, holder);
            if (floating != 0u) bits = bits_of(call_float(rt, ctx, word(rt, word(rt, floating) + 0x54u), {floating}));
            low = bits;
            high = 0u;
            break;
        }
        case 'D':
        case 'd': {
            size = 8u;
            u32 value_low = 0u;
            u32 value_high = 0u;
            const u32 wide = word(rt, holder);
            if (wide != 0u) {
                const u32 target = word(rt, word(rt, wide) + 0x58u);
                call_pointer(rt, ctx, target, {wide, target});
                value_low = given(ctx);
                value_high = given_high(ctx);
            }
            low = value_low;
            high = value_high;
            break;
        }
        default:
            break;
        }
    }
    for (u32 index = 0u; index != size; ++index) {
        const u32 shift = (kind >= 'a' ? index : size - 1u - index) * 8u;
        const u32 byte = shift >= 32u ? high >> (shift - 32u)
                                      : (low >> shift) | (shift == 0u ? 0u : high << (32u - shift));
        put8(rt, frame.at(index), byte);
    }
    call(rt, ctx, 0x08BEED1Cu, {destination, frame.at(0u), size});
}

// No arguments: tail-calls 0x08AA8E00(1, 0xFFFF).
void func_08AA8F10(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08AA8E00u, {1u, 0xFFFFu});
}

} // namespace st_08A9FE54
} // namespace gt::game

GT_DECOMP(0x08AA1EACu, gt::game::st_08A9FE54::func_08AA1EAC, gt::ReturnKind::Word);
GT_DECOMP(0x08AA27A4u, gt::game::st_08A9FE54::func_08AA27A4, gt::ReturnKind::Word);
GT_DECOMP(0x08AA2964u, gt::game::st_08A9FE54::func_08AA2964, gt::ReturnKind::Word);
GT_DECOMP(0x08AA5944u, gt::game::st_08A9FE54::func_08AA5944, gt::ReturnKind::Word);
GT_DECOMP(0x08AA5D90u, gt::game::st_08A9FE54::func_08AA5D90, gt::ReturnKind::Word);
GT_DECOMP(0x08AA602Cu, gt::game::st_08A9FE54::func_08AA602C, gt::ReturnKind::Word);
GT_DECOMP(0x08AA72CCu, gt::game::st_08A9FE54::func_08AA72CC, gt::ReturnKind::Word);
GT_DECOMP(0x08AA8F10u, gt::game::st_08A9FE54::func_08AA8F10, gt::ReturnKind::Word);
