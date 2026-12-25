// Structured rewrites of functions from 08A4EE1C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A4EE1C {

using namespace gt::game::structured;

// Address of an element in the table at a0+8: index is the halfword at a1+2, element size the halfword at a0+0x12.
void func_08A4F750(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 base = word(rt, table + 8u);
    const u32 index = u16_at(rt, key + 2u);
    const u32 size = u16_at(rt, table + 0x12u);
    give(ctx, base + index * size);
}

// Passes a1, when it is not null, to 0x08C7AC80.
void func_08A4F76C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    if (object != 0u) tail_call(ctx, 0x08C7AC80u, {object});
}

// Sets up the object a0 from a1 (0x08B93CD8), clears its bytes +4..+7 and words +8, +0xC, and stores 0x08A4F580's result at +0x10.
void func_08A4FD08(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B93CD8u, {self, source, frame.at(0u)});
    put8(rt, self + 4u, 0u);
    put8(rt, self + 5u, 0u);
    put8(rt, self + 6u, 0u);
    put8(rt, self + 7u, 0u);
    put(rt, self + 8u, 0u);
    put(rt, self + 0xCu, 0u);
    const u32 value = call(rt, ctx, 0x08A4F580u);
    put16(rt, self + 0x10u, value);
    put16(rt, self + 0x12u, 0u);
}

// Destroys the holder a1: frees the block it points to, then passes the holder to 0x08B64654. Error 0x80460006 when a1 is null.
void func_08A4FFF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    give(ctx, 0x80460006u);
    if (holder == 0u) return;
    call(rt, ctx, guest::free, {word(rt, holder), holder});
    call(rt, ctx, 0x08B64654u, {holder});
    give(ctx, 0u);
}

// Destroys the object a1: 0x08B0C778, then its virtual function at +4. Error 0x80460006 when a1 is null.
void func_08A50198(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    give(ctx, 0x80460006u);
    if (object == 0u) return;
    call(rt, ctx, 0x08B0C778u, {object, object});
    call_virtual(rt, ctx, object, 4u, {object});
    give(ctx, 0u);
}

// Forwards to 0x08A50FCC with the member at a0+0xC, if there is one.
void func_08A503C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = word(rt, argument(ctx, 0) + 0xCu);
    give(ctx, member);
    if (member != 0u) tail_call(ctx, 0x08A50FCCu, {member});
}

// Forwards to 0x08A50F50 with the member at a0+0xC, if there is one.
void func_08A503E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = word(rt, argument(ctx, 0) + 0xCu);
    give(ctx, member);
    if (member != 0u) tail_call(ctx, 0x08A50F50u, {member});
}

// Writes the two size bytes of the font a0 to the words a2 and a3: from the link at +0xC (bytes +8, +9) when the halfword at a1+4
// is set, else from the link at +0x10 (bytes +4, +5); a missing link falls back to bytes +4, +5 of the one at +8.
void func_08A50634(Runtime &rt, AllegrexContext &ctx) {
    const u32 font = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 first_out = argument(ctx, 2);
    const u32 second_out = argument(ctx, 3);
    const bool wide = u16_at(rt, key + 4u) != 0u;
    const u32 slot = font + (wide ? 0xCu : 0x10u);
    const u32 offset = wide ? 8u : 4u;
    const u32 link = word(rt, slot);
    if (link != 0u) {
        put(rt, first_out, u8_at(rt, link + offset));
        const u32 second = u8_at(rt, word(rt, slot) + offset + 1u);
        put(rt, second_out, second);
        give(ctx, second);
        return;
    }
    put(rt, first_out, u8_at(rt, word(rt, font + 8u) + 4u));
    const u32 fallback = word(rt, font + 8u);
    put(rt, second_out, u8_at(rt, fallback + 5u));
    give(ctx, fallback);
}

// Draws the sprite a0 over the quad (f12..f15) with the whole texture: coordinates (0, 0) to (1, 1) for 0x08A50CF4.
void func_08A50EA8(Runtime &rt, AllegrexContext &ctx) {
    call(rt, ctx, 0x08A50CF4u, {argument(ctx, 0)},
         {float_argument(ctx, 0), float_argument(ctx, 1), float_argument(ctx, 2), float_argument(ctx, 3), 0.0f, 0.0f, 1.0f, 1.0f});
}

// Consumes the pending flag at a0+0x5D: when set, clears it and forwards to 0x08B28C74 with the member at +0x30.
void func_08A50F50(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 pending = u8_at(rt, self + 0x5Du);
    give(ctx, pending);
    if (pending == 0u) return;
    put8(rt, self + 0x5Du, 0u);
    tail_call(ctx, 0x08B28C74u, {self + 0x30u});
}

// Calls 0x08A50F70 with the fixed arguments 1 and 0xFFFF.
void func_08A50FB4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A50F70u, {1u, 0xFFFFu});
}

} // namespace st_08A4EE1C
} // namespace gt::game

GT_DECOMP(0x08A4F750u, gt::game::st_08A4EE1C::func_08A4F750, gt::ReturnKind::Word);
GT_DECOMP(0x08A4F76Cu, gt::game::st_08A4EE1C::func_08A4F76C, gt::ReturnKind::Word);
GT_DECOMP(0x08A4FD08u, gt::game::st_08A4EE1C::func_08A4FD08, gt::ReturnKind::Word);
GT_DECOMP(0x08A4FFF8u, gt::game::st_08A4EE1C::func_08A4FFF8, gt::ReturnKind::Word);
GT_DECOMP(0x08A50198u, gt::game::st_08A4EE1C::func_08A50198, gt::ReturnKind::Word);
GT_DECOMP(0x08A503C8u, gt::game::st_08A4EE1C::func_08A503C8, gt::ReturnKind::Word);
GT_DECOMP(0x08A503E4u, gt::game::st_08A4EE1C::func_08A503E4, gt::ReturnKind::Word);
GT_DECOMP(0x08A50634u, gt::game::st_08A4EE1C::func_08A50634, gt::ReturnKind::Word);
GT_DECOMP(0x08A50EA8u, gt::game::st_08A4EE1C::func_08A50EA8, gt::ReturnKind::Word);
GT_DECOMP(0x08A50F50u, gt::game::st_08A4EE1C::func_08A50F50, gt::ReturnKind::Word);
GT_DECOMP(0x08A50FB4u, gt::game::st_08A4EE1C::func_08A50FB4, gt::ReturnKind::Word);
