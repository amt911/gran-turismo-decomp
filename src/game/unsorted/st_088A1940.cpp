// Structured rewrites of functions from 088A1940 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088A1940 {

using namespace gt::game::structured;

// Tail call to 0x0894DAD0 with the object stored at this+0x54 and the second argument (a2) as the new a1.
void func_088A1940(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0x54u);
    tail_call(ctx, 0x0894DAD0u, {object, argument(ctx, 2)});
}

// Tail call to 0x088A258C with the object stored at this+0x3C and a2 cleared to 0.
void func_088A26D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0x3Cu);
    tail_call(ctx, 0x088A258Cu, {object, argument(ctx, 1), argument(ctx, 2)});
}

// Calls 0x088A26E0 with this, a1 and a pointer to a small struct on the stack: a2 (count?) at +4, zero bytes at +8/+9 and 0 at +0.
void func_088A2898(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(4u), argument(ctx, 2));
    put8(rt, frame.at(8u), 0u);
    put8(rt, frame.at(9u), 0u);
    const u32 record = frame.at(0u);
    put(rt, record, 0u);
    call(rt, ctx, 0x088A26E0u, {argument(ctx, 0), argument(ctx, 1), record});
}

// Destructor of the object at a0: sets vtable 0x08CC27E8, frees the byte array at +0xC (0x08B61FC0), destroys the object at
// +8 through virtual slot 4, destroys the items at +4 from the last to the first through virtual slot 0, frees the item
// block (0x08B61FC0), and sets vtable 0x08CC2990 (returned in v0).
void func_088A2FA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{18u, 8u}, {31u, 0xCu}, {17u, 4u}, {16u, 0u}});
    put(rt, self, 0x08CC27E8u);
    const u32 bytes = word(rt, self + 0xCu);
    if (bytes != 0u) call(rt, ctx, 0x08B61FC0u, {bytes});
    const u32 member = word(rt, self + 8u);
    if (member != 0u) call_virtual(rt, ctx, member, 4u, {member});
    const u32 head = word(rt, self + 4u);
    if (head != 0u) {
        const u32 count = word(rt, head - 4u);
        const u32 end = head + count * 0x7Cu;
        u32 item = end - 0x7Cu;
        if (head != end) {
            for (;;) {
                call_virtual(rt, ctx, item, 0u, {item});
                if (word(rt, self + 4u) == item) break;
                item -= 0x7Cu;
            }
        }
        call(rt, ctx, 0x08B61FC0u, {item - 4u});
    }
    put(rt, self, 0x08CC2990u);
    give(ctx, 0x08CC2990u);
}

// Returns 0x088AB5B4(this+0x1E4, other+0x1E4) when this+0x1E4 is set (the other value is 0 if a1 is null), otherwise 0.
void func_088A36C0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 mine = word(rt, argument(ctx, 0) + 0x1E4u);
    u32 result = 0u;
    if (mine != 0u) {
        const u32 other = argument(ctx, 1) != 0u ? word(rt, argument(ctx, 1) + 0x1E4u) : 0u;
        result = call(rt, ctx, 0x088AB5B4u, {mine, other});
    }
    give(ctx, result);
}

// Resets the part at this+0x270 (0x088AB024, 0x088AA698), clears this+0x18 and returns 1.
void func_088A3750(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0u}, {17u, 4u}, {31u, 8u}});
    const u32 part = self + 0x270u;
    call(rt, ctx, 0x088AB024u, {part});
    call(rt, ctx, 0x088AA698u, {part});
    put(rt, self + 0x18u, 0u);
    give(ctx, 1u);
}

// Returns the float from the object at this+0x18 via 0x08945F2C, or -1.0f when there is none.
void func_088A3B60(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0x18u);
    give_float(ctx, -1.0f);
    give(ctx, object);
    if (object != 0u) tail_call(ctx, 0x08945F2Cu, {object});
}

// Forwards to 0x089444F8(object at this+0x18, a1, a2, a3) when it exists; otherwise stores 0 at *a2 and *a3 and returns 0.
void func_088A3BAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0x18u);
    if (object != 0u) {
        give(ctx, object);
        tail_call(ctx, 0x089444F8u, {object, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3)});
        return;
    }
    give(ctx, 0u);
    put(rt, argument(ctx, 3), 0u);
    put(rt, argument(ctx, 2), 0u);
}

// Returns the sign bit of the signed byte at +0x2F of 0x0893C780(object at this+0x18), or 0 when there is no object.
void func_088A3E80(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 member = word(rt, argument(ctx, 0) + 0x18u);
    u32 result = 0u;
    if (member != 0u) {
        const u32 object = call(rt, ctx, 0x0893C780u, {member});
        result = static_cast<u32>(s8_at(rt, object + 0x2Fu)) >> 31;
    }
    give(ctx, result);
}

// Forwards to 0x08955AD0(object at this+0x18, 0.0f) when it exists, otherwise returns the null object value (v0 = 0).
void func_088A3EF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0x18u);
    give(ctx, object);
    if (object != 0u) tail_call(ctx, 0x08955AD0u, {object});
}

} // namespace st_088A1940
} // namespace gt::game

GT_DECOMP(0x088A1940u, gt::game::st_088A1940::func_088A1940, gt::ReturnKind::Word);
GT_DECOMP(0x088A26D4u, gt::game::st_088A1940::func_088A26D4, gt::ReturnKind::Word);
GT_DECOMP(0x088A2898u, gt::game::st_088A1940::func_088A2898, gt::ReturnKind::Word);
GT_DECOMP(0x088A2FA4u, gt::game::st_088A1940::func_088A2FA4, gt::ReturnKind::Word);
GT_DECOMP(0x088A36C0u, gt::game::st_088A1940::func_088A36C0, gt::ReturnKind::Word);
GT_DECOMP(0x088A3750u, gt::game::st_088A1940::func_088A3750, gt::ReturnKind::Word);
GT_DECOMP(0x088A3B60u, gt::game::st_088A1940::func_088A3B60, gt::ReturnKind::Float);
GT_DECOMP(0x088A3BACu, gt::game::st_088A1940::func_088A3BAC, gt::ReturnKind::Word);
GT_DECOMP(0x088A3E80u, gt::game::st_088A1940::func_088A3E80, gt::ReturnKind::Word);
GT_DECOMP(0x088A3EF0u, gt::game::st_088A1940::func_088A3EF0, gt::ReturnKind::Word);
