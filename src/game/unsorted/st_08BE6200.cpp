// Structured rewrites of functions from 08BE6200 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BE6200 {

using namespace gt::game::structured;

// Copies the object at `source` into the field at `object + 0x140`: runs 0x089641C4 on the destination
// first and copies the word at +0x10 when the source differs from the destination.
void func_08BE6200(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = argument(ctx, 0) + 0x140u;
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (source != slot) {
        call(rt, ctx, 0x089641C4u, {slot});
        const u32 value = word(rt, source + 0x10u);
        put(rt, slot + 0x10u, value);
    }
}

// Copies `count` 0x28-byte records from `source` into the array at `dest` (a null dest skips the copy, the pointer
// still advances); each record gets the vtable 0x08CCE6E0 at +0 and the fields +4/+8 and floats +0xC..+0x24.
// v1 = last word at +8 (or the incoming v1), v0 = the final dest, or 0x08CD0000 when count is 0.
void func_08BE6C50(Runtime &rt, AllegrexContext &ctx) {
    u32 dest = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    u32 value0 = 0x08CD0000u;
    u32 value1 = argument(ctx, 3);
    if (count == 0u) {
        give_pair(ctx, value0, value1);
        return;
    }
    u32 copied = 0u;
    do {
        copied += 1u;
        if (dest != 0u) {
            // asm also leaves f0..f4 = rec_20, rec_24, rec_14, rec_18, rec_1c; not part of the compared result
            const float rec_0c = float_at(rt, source + 0xCu);
            const float rec_10 = float_at(rt, source + 0x10u);
            value0 = word(rt, source + 4u);
            value1 = word(rt, source + 8u);
            const float rec_14 = float_at(rt, source + 0x14u);
            const float rec_18 = float_at(rt, source + 0x18u);
            const float rec_1c = float_at(rt, source + 0x1Cu);
            put(rt, dest + 4u, value0);
            put(rt, dest + 8u, value1);
            put_float(rt, dest + 0xCu, rec_0c);
            put_float(rt, dest + 0x10u, rec_10);
            put_float(rt, dest + 0x14u, rec_14);
            put_float(rt, dest + 0x18u, rec_18);
            put_float(rt, dest + 0x1Cu, rec_1c);
            const float rec_20 = float_at(rt, source + 0x20u);
            const float rec_24 = float_at(rt, source + 0x24u);
            put(rt, dest, 0x08CCE6E0u);
            put_float(rt, dest + 0x20u, rec_20);
            put_float(rt, dest + 0x24u, rec_24);
        }
        dest += 0x28u;
    } while (count != copied);
    give_pair(ctx, value0, value1);
}

// Sets the object's vtable to 0x08CC9628, releases the weak pointer at +0x24 if any, then tail-calls 0x08965A3C(object).
void func_08BE73DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 member = word(rt, object + 0x24u);
        put(rt, object, 0x08CC9628u);
        if (member != 0u) call(rt, ctx, 0x08A5B930u, {member});
    }
    tail_call(ctx, 0x08965A3Cu, {object});
}

// Deleting destructor: vtable 0x08CCBA90, destroys the members at +0x3C and +0x38, the vector at +0x2C (elements via
// 0x08B856B0, storage freed when non-null), runs 0x08974124 and frees the object (0x48 bytes, 4).
void func_08BE764C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, object, 0x08CCBA90u);
    call(rt, ctx, 0x08A5B9ECu, {object + 0x3Cu});
    call(rt, ctx, 0x08A5B9ECu, {object + 0x38u});
    call(rt, ctx, 0x08B856B0u, {word(rt, object + 0x2Cu), word(rt, object + 0x30u), frame.at(0u)});
    const u32 storage = word(rt, object + 0x2Cu);
    const u32 end = word(rt, object + 0x34u);
    const u32 size = static_cast<u32>(static_cast<s32>(end - storage) >> 2) << 2;
    if (storage != 0u) call(rt, ctx, 0x08A5BC54u, {storage, size, 4u});
    call(rt, ctx, 0x08974124u, {object});
    call(rt, ctx, 0x08A5BC54u, {object, 0x48u, 4u});
}

// Sets the object's vtable to 0x08CC9628, releases the weak pointer at +0x24 if any, then tail-calls 0x08965A3C(object).
void func_08BE8B34(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 member = word(rt, object + 0x24u);
        put(rt, object, 0x08CC9628u);
        if (member != 0u) call(rt, ctx, 0x08A5B930u, {member});
    }
    tail_call(ctx, 0x08965A3Cu, {object});
}

// Sets the object's vtable to 0x08CC9628, releases the weak pointer at +0x24 if any, then tail-calls 0x08965A3C(object).
void func_08BE8BCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 member = word(rt, object + 0x24u);
        put(rt, object, 0x08CC9628u);
        if (member != 0u) call(rt, ctx, 0x08A5B930u, {member});
    }
    tail_call(ctx, 0x08965A3Cu, {object});
}

// Stores the float argument f12 in a stack slot and calls 0x08966E24(a0, 0, &slot).
void func_08BE8E4C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put_float(rt, frame.at(0u), float_argument(ctx, 0));
    call(rt, ctx, 0x08966E24u, {argument(ctx, 0), 0u, frame.at(0u)});
}

// Calls 0x0896A860(a0, 0, &slot) and returns the float it left in the slot.
void func_08BE93A4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x0896A860u, {argument(ctx, 0), 0u, frame.at(0u)});
    give_float(ctx, float_at(rt, frame.at(0u)));
}

// Calls 0x0896A860(a0, &slot, 0) and returns the float it left in the slot.
void func_08BE93C8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x0896A860u, {argument(ctx, 0), frame.at(0u), 0u});
    give_float(ctx, float_at(rt, frame.at(0u)));
}

// Fills the float array [first, end) with the float at *source; v0 = the final `first`.
void func_08BEF068(Runtime &rt, AllegrexContext &ctx) {
    u32 first = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    const float value = float_at(rt, argument(ctx, 2));
    give_float(ctx, value);
    if (end == first) return;
    do {
        put_float(rt, first, value);
        first += 4u;
        give(ctx, first);
    } while (end != first);
}

// Copies the float array [first, end) to `dest` when dest is non-null; v0 = dest + 4 * count, v1 = the source end read.
void func_08BEF0BC(Runtime &rt, AllegrexContext &ctx) {
    u32 source = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    u32 dest = argument(ctx, 2);
    give(ctx, dest);
    if (source == end) return;
    do {
        const u32 next_source = source + 4u;
        if (dest != 0u) {
            const float value = float_at(rt, source);
            give_float(ctx, value);
            put_float(rt, dest, value);
        }
        source = next_source;
        give(ctx, dest + 4u);
        dest += 4u;
    } while (source != end);
}

} // namespace st_08BE6200
} // namespace gt::game

GT_DECOMP(0x08BE6200u, gt::game::st_08BE6200::func_08BE6200, gt::ReturnKind::Word);
GT_DECOMP(0x08BE6C50u, gt::game::st_08BE6200::func_08BE6C50, gt::ReturnKind::Word);
GT_DECOMP(0x08BE73DCu, gt::game::st_08BE6200::func_08BE73DC, gt::ReturnKind::Word);
GT_DECOMP(0x08BE764Cu, gt::game::st_08BE6200::func_08BE764C, gt::ReturnKind::Word);
GT_DECOMP(0x08BE8B34u, gt::game::st_08BE6200::func_08BE8B34, gt::ReturnKind::Word);
GT_DECOMP(0x08BE8BCCu, gt::game::st_08BE6200::func_08BE8BCC, gt::ReturnKind::Word);
GT_DECOMP(0x08BE8E4Cu, gt::game::st_08BE6200::func_08BE8E4C, gt::ReturnKind::Word);
GT_DECOMP(0x08BE93A4u, gt::game::st_08BE6200::func_08BE93A4, gt::ReturnKind::Float);
GT_DECOMP(0x08BE93C8u, gt::game::st_08BE6200::func_08BE93C8, gt::ReturnKind::Float);
GT_DECOMP(0x08BEF068u, gt::game::st_08BE6200::func_08BEF068, gt::ReturnKind::Word);
GT_DECOMP(0x08BEF0BCu, gt::game::st_08BE6200::func_08BEF0BC, gt::ReturnKind::Word);
