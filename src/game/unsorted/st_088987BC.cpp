// Structured rewrites of functions from 088987BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088987BC {

using namespace gt::game::structured;

// Calls the member object at +0x40's virtual slot 0x28; returns 0 (leaving v0 as the null member) when there is none.
void func_088987BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0x40u);
    give(ctx, object);
    if (object == 0u) return;
    const u32 vtable = word(rt, object);
    give(ctx, vtable);
    const u32 method = word(rt, vtable + 0x28u);
    tail_call(ctx, method, {object});
}

// Calls the member object at +0x40's virtual slot 0x2C; returns 0 (leaving v0 as the null member) when there is none.
void func_088987E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0x40u);
    give(ctx, object);
    if (object == 0u) return;
    const u32 vtable = word(rt, object);
    give(ctx, vtable);
    const u32 method = word(rt, vtable + 0x2Cu);
    tail_call(ctx, method, {object});
}

// Constructor: base 0x088F946C, vtable 0x08CC20A8, two allocated members at +0x30 (0x10 bytes) and +0x38 (0x14 bytes); returns the second.
void func_08898DB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x088F946Cu, {self});
    put(rt, self, 0x08CC20A8u);
    put(rt, self + 0x30u, 0u);
    put(rt, self + 0x34u, 0u);
    put(rt, self + 0x38u, 0u);
    put(rt, self + 0x3Cu, 0u);
    put(rt, self + 0x40u, 0u);
    const u32 first = call(rt, ctx, 0x08B62344u, {0x10u});
    put(rt, first, 0x08CC2220u);
    put(rt, first + 0xCu, self);
    put(rt, first + 4u, 0u);
    put(rt, first + 8u, 0u);
    put(rt, self + 0x30u, first);
    const u32 second = call(rt, ctx, 0x08B62344u, {0x14u});
    put(rt, second, 0x08CC32D0u);
    put(rt, second + 4u, 0x08CC3300u);
    put(rt, second + 8u, 0x08CC3318u);
    put(rt, second + 0xCu, 0x08CC332Cu);
    put(rt, second + 0x10u, 0u);
    put(rt, self + 0x38u, second);
    give(ctx, second);
}

// Constructor: base 0x088F8884, member at +0x20 built by 0x08897B8C, vtable 0x08CC2190, zero byte at +0x50; returns the vtable.
void func_08898F30(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x088F8884u, {self});
    put(rt, self, 0x08CC2020u);
    call(rt, ctx, 0x08897B8Cu, {self + 0x20u});
    put(rt, self, 0x08CC2190u);
    put8(rt, self + 0x50u, 0u);
    give(ctx, 0x08CC2190u);
}

// Sets the member at +0xB88 to value; when it differs and value is non-zero, rebuilds +0xB8C and +0xB90 with 0x08AF94CC.
void func_08899AB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 current = word(rt, object + 0xB88u);
    give(ctx, current);
    if (current == value) return;
    if (value != 0u) {
        put(rt, object + 0xB8Cu, call(rt, ctx, 0x08AF94CCu, {value, 0x08CA0880u}));
        put(rt, object + 0xB90u, call(rt, ctx, 0x08AF94CCu, {value, 0x08CA088Cu}));
    }
    put(rt, object + 0xB88u, value);
}

// Updates the flag byte at +0xB09 (and +0xB08) from a scaled float comparison through the object at self->+0x20's holder;
// returns the byte at +0xB09, or 0.
void func_0889A19C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    const float scale = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    if (u8_at(rt, self + 0x8ECu) != 0u) {
        give(ctx, 0u);
        return;
    }
    if (flag != 0u && u8_at(rt, self + 0xB08u) != 0u) {
        give(ctx, u8_at(rt, self + 0xB09u));
        return;
    }
    const u32 leading = word(rt, self + 0x20u);
    const u32 holder = leading != 0u ? word(rt, leading + 8u) : 0u;
    const u32 block = word(rt, holder + 0x30u);
    if (block == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 node = leading != 0u ? word(rt, leading + 8u) : 0u;
    if (signed_of(u16_at(rt, node + 0x10u)) < 6) {
        give(ctx, 0u);
        return;
    }
    const u32 deep = leading != 0u ? word(rt, leading + 8u) : 0u;
    if (word(rt, deep + 0x30u) + 0xF0u == 0u) {
        give(ctx, 0u);
        return;
    }
    const float first = call_float(rt, ctx, 0x08B54288u, {block + 4u});
    const float scaled = psp_mul(psp_mul(psp_mul(first, float_at(rt, block)), float_at(rt, 0x08CE2FE0u)), scale);
    const u32 result = scaled < 1.0f ? 1u : 0u;
    put8(rt, self + 0xB09u, result);
    if (flag != 0u) put8(rt, self + 0xB08u, 1u);
    give(ctx, u8_at(rt, self + 0xB09u));
}

// Releases the shared pointer at this->+4: drops the strong count, disposes on zero, drops the weak count, destroys on zero.
void func_0889A4F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 shared = word(rt, self + 4u);
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        if (shared == 0u) return;
        if (!count_down(rt, ctx, shared + 4u)) return;
        call_virtual(rt, ctx, shared, 8u, {shared});
        if (!count_down(rt, ctx, shared + 8u)) return;
        target = word(rt, word(rt, shared) + 0xCu);
    }
    tail_call(ctx, target, {shared});
}

} // namespace st_088987BC
} // namespace gt::game

GT_DECOMP(0x088987BCu, gt::game::st_088987BC::func_088987BC, gt::ReturnKind::Word);
GT_DECOMP(0x088987E0u, gt::game::st_088987BC::func_088987E0, gt::ReturnKind::Word);
GT_DECOMP(0x08898DB4u, gt::game::st_088987BC::func_08898DB4, gt::ReturnKind::Word);
GT_DECOMP(0x08898F30u, gt::game::st_088987BC::func_08898F30, gt::ReturnKind::Word);
GT_DECOMP(0x08899AB0u, gt::game::st_088987BC::func_08899AB0, gt::ReturnKind::Word);
GT_DECOMP(0x0889A19Cu, gt::game::st_088987BC::func_0889A19C, gt::ReturnKind::Word);
GT_DECOMP_NESTED(0x0889A4F0u, gt::game::st_088987BC::func_0889A4F0, gt::ReturnKind::Word);
