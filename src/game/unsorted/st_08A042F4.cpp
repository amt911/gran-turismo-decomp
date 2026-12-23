// Structured rewrites of functions from 08A042F4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A042F4 {

using namespace gt::game::structured;

namespace {

// Element `index` of the 96-byte element table at object+0xA8, where index is the word at +0xA4; with the byte at +0x8C set it
// counts from the end of the virtual +0x1C8 count instead.
static u32 current_element_577(Runtime &rt, AllegrexContext &ctx, u32 object) {
    GuestFrame frame(ctx, 0x10u);
    u32 index;
    if (u8_at(rt, object + 0x8Cu) != 0u) {
        const u32 count = call_virtual(rt, ctx, object, 0x1C8u, {object});
        index = count - word(rt, object + 0xA4u) - 1u;
    } else {
        index = word(rt, object + 0xA4u);
    }
    return word(rt, object + 0xA8u) + index * 96u;
}

// Unless `target` is null or 0x089660E8 answers non-zero for it (result 0), runs the virtual `slot` of `target` as a tail
// call with (target, a1, a0).
static void forward_to_target_577(Runtime &rt, AllegrexContext &ctx, u32 slot) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 target = argument(ctx, 2);
    u32 function;
    {
        GuestFrame frame(ctx, 0x10u);
        if (target == 0u || call(rt, ctx, 0x089660E8u, {target}) != 0u) {
            give(ctx, 0u);
            return;
        }
        function = word(rt, word(rt, target) + slot);
    }
    give(ctx, function);
    tail_call(ctx, function, {target, source, self});
}

} // namespace

// Allocates 0x40 bytes, constructs an object there from `source`, and hands a pointer to that pointer to 0x08A76AB4 with `out`.
void func_08A042F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x40u, 4u});
    call(rt, ctx, 0x08A03BB8u, {object, source});
    put(rt, frame.at(0u), object);
    call(rt, ctx, 0x08A76AB4u, {out, frame.at(0u)});
}

// Address of the field at +0x40 of the current 96-byte element of `object`.
void func_08A04F44(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, current_element_577(rt, ctx, argument(ctx, 0)) + 0x40u);
}

// Calls 0x089D8A60 on `out` with the data at 0x08CF6ED8, then goes on to 0x08A05058(out, source).
void func_08A05104(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x089D8A60u, {out, 0x08CF6ED8u});
    }
    tail_call(ctx, 0x08A05058u, {out, source});
}

// Address of the field at +0x20 of the current 96-byte element of `object`.
void func_08A051A4(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, current_element_577(rt, ctx, argument(ctx, 0)) + 0x20u);
}

// Runs the virtual +0x1B8 of `object` with -1 as its argument.
void func_08A06E9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 vtable = word(rt, object);
    give(ctx, vtable);
    tail_call(ctx, word(rt, vtable + 0x1B8u), {object, 0xFFFFFFFFu});
}

// Destructor of `object`: resets its vtables, destroys the member at +0x10C, frees the buffers of the vectors at +0x100,
// +0xF4 and +0xE8, then runs 0x0896BC0C on the object.
void func_08A08A38(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, object, 0x08CBC288u);
    put(rt, object + 0x38u, 0x08CBC4C0u);
    give(ctx, 0x08CBC4C0u);
    call(rt, ctx, 0x089F9B74u, {object + 0x10Cu});

    call(rt, ctx, 0x08C12060u, {word(rt, object + 0x100u), word(rt, object + 0x104u), frame.at(2u)});
    const u32 buffer = word(rt, object + 0x100u);
    give(ctx, buffer);
    if (buffer != 0u) call(rt, ctx, guest::free, {buffer});

    call(rt, ctx, 0x08BEEA84u, {word(rt, object + 0xF4u), word(rt, object + 0xF8u), frame.at(1u)});
    const u32 second = word(rt, object + 0xF4u);
    const u32 second_bytes = (word(rt, object + 0xFCu) - second) & ~3u;
    give(ctx, second);
    if (second != 0u) call(rt, ctx, 0x08A5BC54u, {second, second_bytes, 4u});

    call(rt, ctx, 0x08BEEA84u, {word(rt, object + 0xE8u), word(rt, object + 0xECu), frame.at(0u)});
    const u32 first = word(rt, object + 0xE8u);
    const u32 first_bytes = (word(rt, object + 0xF0u) - first) & ~3u;
    give(ctx, first);
    if (first != 0u) call(rt, ctx, 0x08A5BC54u, {first, first_bytes, 4u});

    call(rt, ctx, 0x0896BC0Cu, {object});
}

// Constructor of `object`: base 0x0896BDF8, its vtables, three empty vectors, the member at +0x10C and the default values
// of the blocks from +0x11C to +0x1A0.
void func_08A08D14(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x0896BDF8u, {object});
    put(rt, object, 0x08CBC288u);
    put(rt, object + 0x38u, 0x08CBC4C0u);
    put(rt, object + 0xF0u, 0u);
    put(rt, object + 0xECu, 0u);
    put(rt, object + 0xFCu, 0u);
    put(rt, object + 0xF8u, 0u);
    put(rt, object + 0xE8u, 0u);
    put(rt, object + 0xF4u, 0u);
    put(rt, object + 0x100u, 0u);
    put(rt, object + 0x108u, 0u);
    put(rt, object + 0x104u, 0u);
    give(ctx, 0x08CBC4C0u);
    call(rt, ctx, 0x089FA09Cu, {object + 0x10Cu, object + 0xF4u, object + 0x100u});

    put(rt, object + 0x11Cu, 0u);
    put(rt, object + 0x120u, 0u);
    put_float(rt, object + 0x130u, 1.0f);
    put(rt, object + 0x140u, 0xFFFFFFFFu);
    put_float(rt, object + 0x134u, 1.0f);
    put_float(rt, object + 0x138u, 1.0f);
    put(rt, object + 0x13Cu, 0u);
    put(rt, object + 0x150u, 0u);
    put(rt, object + 0x154u, 0u);
    put(rt, object + 0x158u, 0u);
    put_float(rt, object + 0x160u, 0.5f);
    put_float(rt, object + 0x168u, 0.5f);
    put_float(rt, object + 0x16Cu, 1.0f);
    put(rt, object + 0x170u, 0xFFFFFFFFu);
    put_float(rt, object + 0x164u, 0.5f);
    put(rt, object + 0x180u, 0u);
    put(rt, object + 0x190u, 0xFFFFFFFFu);
    put(rt, object + 0x184u, 0u);
    put(rt, object + 0x188u, 0u);
    put(rt, object + 0x18Cu, 0u);
    const u32 flags = word(rt, object + 0x1A0u) & ~0xFFu;
    put(rt, object + 0x1A0u, flags);
    give(ctx, flags);
}

// Forwards (a0, a1) to the virtual +0x1F8 of the object in a2, as (a2, a1, a0); 0 when a2 is null or refused.
void func_08A0BA5C(Runtime &rt, AllegrexContext &ctx) {
    forward_to_target_577(rt, ctx, 0x1F8u);
}

// Forwards (a0, a1) to the virtual +0x1E0 of the object in a2, as (a2, a1, a0); 0 when a2 is null or refused.
void func_08A0C0A4(Runtime &rt, AllegrexContext &ctx) {
    forward_to_target_577(rt, ctx, 0x1E0u);
}

// Forwards (a0, a1) to the virtual +0x1DC of the object in a2, as (a2, a1, a0); 0 when a2 is null or refused.
void func_08A0C500(Runtime &rt, AllegrexContext &ctx) {
    forward_to_target_577(rt, ctx, 0x1DCu);
}

// Hands a1, a2, a3 and t0 to four setters of `object`, the last one as a tail call.
void func_08A0D51C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 fourth = argument(ctx, 4);
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08A0D4B0u, {object, first});
        call(rt, ctx, 0x08A0D4D4u, {object, second});
        call(rt, ctx, 0x08A0D4F8u, {object, third});
    }
    tail_call(ctx, 0x08A0D024u, {object, fourth});
}

// Constructor of `object`: base 0x08A76ACC, its vtable, 1.0 at +0x18 and zeros at +0x14, +0x1C and +0x1D.
void func_08A0E888(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A76ACCu, {object});
    put(rt, object, 0x08CC6BD0u);
    put_float(rt, object + 0x18u, 1.0f);
    put8(rt, object + 0x1Du, 0u);
    put(rt, object + 0x14u, 0u);
    put8(rt, object + 0x1Cu, 0u);
    give(ctx, 0x08CC6BD0u);
}

} // namespace st_08A042F4
} // namespace gt::game

GT_DECOMP(0x08A042F4u, gt::game::st_08A042F4::func_08A042F4, gt::ReturnKind::Word);
GT_DECOMP(0x08A04F44u, gt::game::st_08A042F4::func_08A04F44, gt::ReturnKind::Word);
GT_DECOMP(0x08A05104u, gt::game::st_08A042F4::func_08A05104, gt::ReturnKind::Void);
GT_DECOMP(0x08A051A4u, gt::game::st_08A042F4::func_08A051A4, gt::ReturnKind::Word);
GT_DECOMP(0x08A06E9Cu, gt::game::st_08A042F4::func_08A06E9C, gt::ReturnKind::Word);
GT_DECOMP(0x08A08A38u, gt::game::st_08A042F4::func_08A08A38, gt::ReturnKind::Word);
GT_DECOMP(0x08A08D14u, gt::game::st_08A042F4::func_08A08D14, gt::ReturnKind::Word);
GT_DECOMP(0x08A0BA5Cu, gt::game::st_08A042F4::func_08A0BA5C, gt::ReturnKind::Word);
GT_DECOMP(0x08A0C0A4u, gt::game::st_08A042F4::func_08A0C0A4, gt::ReturnKind::Word);
GT_DECOMP(0x08A0C500u, gt::game::st_08A042F4::func_08A0C500, gt::ReturnKind::Word);
GT_DECOMP(0x08A0D51Cu, gt::game::st_08A042F4::func_08A0D51C, gt::ReturnKind::Word);
GT_DECOMP(0x08A0E888u, gt::game::st_08A042F4::func_08A0E888, gt::ReturnKind::Word);
