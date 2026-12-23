// Structured rewrites of functions from 08920470 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08920470 {

using namespace gt::game::structured;

// (a0 = object, a1 = record, a2 = a3): checks the record with 0x089261BC(object, record, a3, a3); when that answers
// nonzero, releases the string at record + 0x5C8 and tail-calls 0x089281E4(object->field_1E0, 0); otherwise copies
// 0x1D0 bytes from the table's +0x10 to object + 0x10, clears the byte at +0x1FC5 when it is 1 and returns 1.
void func_08920470(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 record_arg = argument(ctx, 1);
    const u32 fourth = argument(ctx, 3);
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
        call(rt, ctx, 0x089261BCu, {self, record_arg, fourth, fourth});
        if (given(ctx) != 0u) {
            call(rt, ctx, 0x08918298u, {word(rt, record_arg + 0x5C8u), 0u, 0u, 0u});
            tail = true;
        } else {
            const u32 record = word(rt, self + 0x1E0u);
            const u32 table = word(rt, record + 0x1FB4u);
            const u32 end = table + 0x1E0u;
            u32 from = table + 0x10u;
            u32 to = self + 0x10u;
            do {
                const u32 w0 = word(rt, from);
                const u32 w1 = word(rt, from + 4u);
                const u32 w2 = word(rt, from + 8u);
                const u32 w3 = word(rt, from + 0xCu);
                put(rt, to, w0);
                put(rt, to + 4u, w1);
                put(rt, to + 8u, w2);
                put(rt, to + 0xCu, w3);
                from += 0x10u;
                to += 0x10u;
            } while (from != end);
            const u32 flag = u8_at(rt, record + 0x1FC5u);
            if (flag == 1u) put8(rt, record + 0x1FC5u, 0u);
            give(ctx, 1u);
        }
    }
    if (tail) {
        tail_call(ctx, 0x089281E4u, {word(rt, self + 0x1E0u), 0u});
    }
}

// Constructor (a0 = object, a1 = word, a2 = word): runs the base constructor 0x08925FE4(object, a1), installs the
// vtable 0x08CC5F20, stores a2 at +8 and tail-calls 0x089211A0(object).
void func_08921218(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        call(rt, ctx, 0x08925FE4u, {self, second});
        put(rt, self, 0x08CC5F20u);
        put(rt, self + 8u, third);
        give(ctx, 0x08CC5F20u);
    }
    tail_call(ctx, 0x089211A0u, {self});
}

// Constructor (a0 = object, a1 = word, a2 = word): runs the base constructor 0x08925FE4(object, a1), installs the
// vtable 0x08CC5F40, stores a2 at +8 and tail-calls 0x0892125C(object).
void func_08921290(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        call(rt, ctx, 0x08925FE4u, {self, second});
        put(rt, self, 0x08CC5F40u);
        put(rt, self + 8u, third);
        give(ctx, 0x08CC5F40u);
    }
    tail_call(ctx, 0x0892125Cu, {self});
}

// Same constructor as 0x08921290: base 0x08925FE4(object, a1), vtable 0x08CC5F40, a2 at +8, tail call 0x0892125C(object).
void func_089212D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        call(rt, ctx, 0x08925FE4u, {self, second});
        put(rt, self, 0x08CC5F40u);
        put(rt, self + 8u, third);
        give(ctx, 0x08CC5F40u);
    }
    tail_call(ctx, 0x0892125Cu, {self});
}

// Constructor (a0 = object, a2 = word, a3 = flag byte): base 0x08925FE4(object), vtable 0x08CC6000, a2 at +8, zeroed
// words at +0xC..+0x28, the flag at +0x35, zero byte at +0x34 and floats 5.0 at +0x2C and 50.0 at +0x30; returns the vtable.
void func_0892145C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 word_arg = argument(ctx, 2);
    const u32 flag = argument(ctx, 3) & 0xFFu;
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{31u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    call(rt, ctx, 0x08925FE4u, {self});
    put(rt, self, 0x08CC6000u);
    put(rt, self + 8u, word_arg);
    put(rt, self + 0xCu, 0u);
    put(rt, self + 0x10u, 0u);
    put(rt, self + 0x14u, 0u);
    put(rt, self + 0x18u, 0u);
    put(rt, self + 0x1Cu, 0u);
    put(rt, self + 0x20u, 0u);
    put(rt, self + 0x24u, 0u);
    put(rt, self + 0x28u, 0u);
    put8(rt, self + 0x35u, flag);
    put_float(rt, self + 0x2Cu, 5.0f);
    put_float(rt, self + 0x30u, 50.0f);
    put8(rt, self + 0x34u, 0u);
    give(ctx, 0x08CC6000u);
}

// (a0 = object): tail-calls the virtual slot +0x44 of the object's vtable with the same arguments.
void func_089260C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 table = word(rt, object);
    tail_call(ctx, word(rt, table + 0x44u), {object, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3)});
}

// (a0 = object, f12 = float; returns f0 = a scaled float): polls 0x08B1ED60 / 0x08B1EFF8 to get a level; when the byte at
// 0x08CF28AC is set the result is the object's +4 float times 0.00390625. Otherwise the word at +0x2C counts to 2 (then
// resets); on the reset with a level above 0.836 the poll runs again and the +8 float becomes its answer times 256.0, and
// f12 above 1.0 sets +8 to 256.0. Then 0x08926564(object) runs with f12 = (+8) - (+4), +4 grows by (+0xC times the
// constant at 0x08CDDD68), and the result is the new +4 times 0.00390625.
void func_08926D84(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float requested = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    put_float(rt, frame.at(0x10u), float_at(rt, frame.at(0x10u)));  // the prologue spills f20 here
    call(rt, ctx, 0x08B1ED60u, {0x08CF28A8u});
    const GuestResult polled = call_full(rt, ctx, 0x08B1EFF8u, {given(ctx)});
    const float level = polled.f0;
    give_float(ctx, level);  // the poll's answer stays in f0
    if (u8_at(rt, 0x08CF28ACu) != 0u) {
        give_float(ctx, float_at(rt, self + 4u) * float_of(0x3B800000u));
        return;
    }
    const u32 counter = word(rt, self + 0x2Cu);
    const bool loud = float_of(0x3F55F92Du) < level;
    if (signed_of(counter) < 2) {
        put(rt, self + 0x2Cu, counter + 1u);
    } else {
        put(rt, self + 0x2Cu, 0u);
        if (loud) {
            call(rt, ctx, 0x08B1ED60u, {0x08CF28A8u});
            const float fresh = call_float(rt, ctx, 0x08B1EFF8u, {given(ctx)});
            put_float(rt, self + 8u, psp_mul(fresh, float_of(0x43800000u)));
        }
    }
    if (1.0f < requested) put_float(rt, self + 8u, float_of(0x43800000u));
    const float top = float_at(rt, self + 8u);
    const float base = float_at(rt, self + 4u);
    const GuestResult consulted = call_full(rt, ctx, 0x08926564u, {self}, {top - base});
    give_float(ctx, consulted.f0);  // 0x08926564 leaves f0 for the final product's compare
    const float increment = float_at(rt, self + 0xCu) * float_at(rt, 0x08CDDD68u);
    const float total = float_at(rt, self + 4u) + increment;
    put_float(rt, self + 4u, total);
    give_float(ctx, psp_mul(total, float_of(0x3B800000u)));
}

// 0x089277B4() answers an object; tail-calls its virtual slot +8 with the object.
void func_089277BC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{31u, 0x0u}});
    call(rt, ctx, 0x089277B4u);
    const u32 object = given(ctx);
    const u32 table = word(rt, object);
    tail_call(ctx, word(rt, table + 8u), {object});
}

// 0x089277B4() answers an object; tail-calls its virtual slot +0x2C with the object.
void func_089279E0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{31u, 0x0u}});
    call(rt, ctx, 0x089277B4u);
    const u32 object = given(ctx);
    const u32 table = word(rt, object);
    tail_call(ctx, word(rt, table + 0x2Cu), {object});
}

// (a0 = this, a1 = source): 0x08927A0C(source, this) copies the source in, then 0x08B507B8(this, ...) finishes with the
// a1 the first callee left and the caller's a2/a3; returns this.
void func_08927A88(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    const u32 fourth = argument(ctx, 3);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    call(rt, ctx, 0x08927A0Cu, {source, self});
    call_full(rt, ctx, 0x08B507B8u, {self, 0u, third, fourth});
    give(ctx, self);
}

// (a0-a3 passed through, f12 and f13 = two floats): 0x08927120(a0-a3, f12, f13) answers an object; its vtable slot +0x38
// is tail-called with the object and the same two floats.
void func_08927B84(Runtime &rt, AllegrexContext &ctx) {
    const u32 arg0 = argument(ctx, 0);
    const u32 arg1 = argument(ctx, 1);
    const u32 arg2 = argument(ctx, 2);
    const u32 arg3 = argument(ctx, 3);
    const float first = float_argument(ctx, 0);
    const float second = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{31u, 0x0u}});
    put_float(rt, frame.at(0x10u), float_at(rt, frame.at(0x10u)));
    put_float(rt, frame.at(0x14u), float_at(rt, frame.at(0x14u)));
    const GuestResult found = call_full(rt, ctx, 0x08927120u, {arg0, arg1, arg2, arg3}, {first, second});
    const u32 table = word(rt, found.v0);
    tail_call(ctx, word(rt, table + 0x38u), {found.v0, found.a1});
}

} // namespace st_08920470
} // namespace gt::game

GT_DECOMP(0x08920470u, gt::game::st_08920470::func_08920470, gt::ReturnKind::Word);
GT_DECOMP(0x08921218u, gt::game::st_08920470::func_08921218, gt::ReturnKind::Word);
GT_DECOMP(0x08921290u, gt::game::st_08920470::func_08921290, gt::ReturnKind::Word);
GT_DECOMP(0x089212D4u, gt::game::st_08920470::func_089212D4, gt::ReturnKind::Word);
GT_DECOMP(0x0892145Cu, gt::game::st_08920470::func_0892145C, gt::ReturnKind::Word);
GT_DECOMP(0x089260C8u, gt::game::st_08920470::func_089260C8, gt::ReturnKind::Word);
GT_DECOMP(0x08926D84u, gt::game::st_08920470::func_08926D84, gt::ReturnKind::Float);
GT_DECOMP(0x089277BCu, gt::game::st_08920470::func_089277BC, gt::ReturnKind::Word);
GT_DECOMP(0x089279E0u, gt::game::st_08920470::func_089279E0, gt::ReturnKind::Word);
GT_DECOMP(0x08927A88u, gt::game::st_08920470::func_08927A88, gt::ReturnKind::Word);
GT_DECOMP(0x08927B84u, gt::game::st_08920470::func_08927B84, gt::ReturnKind::Word);
