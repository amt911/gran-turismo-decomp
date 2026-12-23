// Structured rewrites of functions from 08BA5748 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BA5748 {

using namespace gt::game::structured;

// Reinitialises the object at a0: installs the 0x08CC1488 vtable, rebuilds the part at +0x50 through 08B9A574 (a2 = a stack
// slot), frees a non-null +0x50 with guest::free, then sets the 0x08CC1238 vtable and finishes with 08B64654.
void func_08BA5748(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, object, 0x08CC1488u);
    call(rt, ctx, 0x08B9A574u, {word(rt, object + 0x50u), word(rt, object + 0x54u), frame.at(0u)});
    const u32 inner = word(rt, object + 0x50u);
    if (inner != 0u) call(rt, ctx, guest::free, {inner});
    put(rt, object, 0x08CC1238u);
    call(rt, ctx, 0x08B64654u, {object});
}

// When bit 0 of the halfword at object+0xE is clear, calls 0x08AF802C(object) and tail-calls a2(first, result); otherwise returns.
void func_08BA5FA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 target = argument(ctx, 2);
    const u32 flag = u16_at(rt, object + 0xEu) & 1u;
    if (flag != 0u) {
        give(ctx, flag);
        return;
    }
    u32 result;
    {
        GuestFrame frame(ctx, 0x10u);
        result = call(rt, ctx, 0x08AF802Cu, {object});
    }
    tail_call(ctx, target, {first, result});
}

// When bit 0 of the halfword at object+0xE is set, returns the word at object+0x68; otherwise calls 0x08AF802C(object), then
// callback(result), and tail-calls 0x08AF7FF8(object, callback result).
void func_08BA6000(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 callback = argument(ctx, 1);
    if ((u16_at(rt, object + 0xEu) & 1u) != 0u) {
        give(ctx, word(rt, object + 0x68u));
        return;
    }
    u32 result;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 inner = call(rt, ctx, 0x08AF802Cu, {object});
        result = call(rt, ctx, callback, {inner});
    }
    tail_call(ctx, 0x08AF7FF8u, {object, result});
}

// Destroys the object at a0: 0x08CC1918 vtable, clears the records before +0x4C down to +0x28 through 08BA76B8 and frees
// each held pointer with guest::free, releases the node at +0x1C, calls 08B8E5D8(+8, +0xC, sp), frees +8, then sets the
// 0x08CBF518 vtable and calls 08B64654.
void func_08BA7990(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    put(rt, self, 0x08CC1918u);
    u32 node = self + 0x40u;
    while (node != self + 0x28u) {
        call(rt, ctx, 0x08BA76B8u, {word(rt, node), word(rt, node + 4u), frame.at(1u)});
        const u32 held = word(rt, node);
        if (held != 0u) call(rt, ctx, guest::free, {held});
        node -= 0xCu;
    }
    const u32 element = word(rt, self + 0x1Cu);
    put(rt, self, 0x08CC18E0u);
    if (element != 0u) release_block(rt, ctx, element);
    call(rt, ctx, 0x08B8E5D8u, {word(rt, self + 8u), word(rt, self + 0xCu), frame.at(0u)});
    const u32 member = word(rt, self + 8u);
    if (member != 0u) call(rt, ctx, guest::free, {member});
    put(rt, self, 0x08CBF518u);
    call(rt, ctx, 0x08B64654u, {self});
}

// Destroys the object at a0: 0x08CC18E0 vtable, releases the node at +0x1C, calls 08B8E5D8(+8, +0xC, sp), frees +8 if set,
// sets the 0x08CBF518 vtable and calls 08B64654(object).
void func_08BA8B74(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 child = word(rt, self + 0x1Cu);
    put(rt, self, 0x08CC18E0u);
    if (child != 0u) release_block(rt, ctx, child);
    call(rt, ctx, 0x08B8E5D8u, {word(rt, self + 8u), word(rt, self + 0xCu), frame.at(0u)});
    const u32 owned = word(rt, self + 8u);
    if (owned != 0u) call(rt, ctx, guest::free, {owned});
    put(rt, self, 0x08CBF518u);
    call(rt, ctx, 0x08B64654u, {self});
}

// Destroys the object at a0: 0x08CC1918 vtable, clears the records before +0x4C down to +0x28 through 08BA76B8 and frees
// each held pointer with guest::free, releases the node at +0x1C, calls 08B8E5D8(+8, +0xC, sp), frees +8, then sets the
// 0x08CBF518 vtable and returns it in v0.
void func_08BA8C48(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    put(rt, self, 0x08CC1918u);
    u32 node = self + 0x40u;
    while (node != self + 0x28u) {
        call(rt, ctx, 0x08BA76B8u, {word(rt, node), word(rt, node + 4u), frame.at(1u)});
        const u32 held = word(rt, node);
        if (held != 0u) call(rt, ctx, guest::free, {held});
        node -= 0xCu;
    }
    const u32 element = word(rt, self + 0x1Cu);
    put(rt, self, 0x08CC18E0u);
    if (element != 0u) release_block(rt, ctx, element);
    call(rt, ctx, 0x08B8E5D8u, {word(rt, self + 8u), word(rt, self + 0xCu), frame.at(0u)});
    const u32 member = word(rt, self + 8u);
    if (member != 0u) call(rt, ctx, guest::free, {member});
    put(rt, self, 0x08CBF518u);
    give(ctx, 0x08CBF518u);
}

// Stores a, b, c and the two words pointed to by t0 into self[0..4]; returns self.
void func_08BAA464(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 pair = argument(ctx, 4);
    const u32 low = word(rt, pair);
    const u32 high = word(rt, pair + 4u);
    put(rt, self, argument(ctx, 1));
    put(rt, self + 4u, argument(ctx, 2));
    put(rt, self + 8u, argument(ctx, 3));
    put(rt, self + 16u, high);
    put(rt, self + 12u, low);
    give(ctx, self);
}

// Stores a, b, c and the two words pointed to by t0 into self[0..4]; returns self.
void func_08BAA488(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 pair = argument(ctx, 4);
    const u32 low = word(rt, pair);
    const u32 high = word(rt, pair + 4u);
    put(rt, self, argument(ctx, 1));
    put(rt, self + 4u, argument(ctx, 2));
    put(rt, self + 8u, argument(ctx, 3));
    put(rt, self + 16u, high);
    put(rt, self + 12u, low);
    give(ctx, self);
}

// Copies records of 0xAC bytes from source up to the end at self+4 into destination, calls 08BAAD78 with the end cursor and
// self+4, lowers self+4 by the aligned moved byte count, and returns the original destination (a1).
void func_08BAAD9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const s32 records = static_cast<s32>((static_cast<s32>(word(rt, self + 4u)) - static_cast<s32>(source)) >> 2) * 0x2FA0BE83;
    u32 to = destination;
    u32 from = source;
    for (s32 i = 0; i < records; ++i) {
        for (u32 k = 0u; k < 0xA0u; k += 4u) put(rt, to + k, word(rt, from + k));
        put(rt, to + 0xA0u, word(rt, from + 0xA0u));
        put(rt, to + 0xA8u, word(rt, from + 0xA8u));
        from += 0xACu;
        to += 0xACu;
    }
    call(rt, ctx, 0x08BAAD78u, {to, word(rt, self + 4u)});
    put(rt, self + 4u, word(rt, self + 4u) - ((source - destination) & ~3u));
    give(ctx, destination);
}

// Copies four floats through the pointers a1..t0 into destination[0..3]; v0 is left as the last loaded float (f0 bit 0x8).
void func_08BAC0D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    put(rt, destination, word(rt, argument(ctx, 1)));
    put(rt, destination + 4u, word(rt, argument(ctx, 2)));
    put(rt, destination + 8u, word(rt, argument(ctx, 3)));
    put(rt, destination + 0xCu, word(rt, argument(ctx, 4)));
    give(ctx, 0x08u);
}

} // namespace st_08BA5748
} // namespace gt::game

GT_DECOMP(0x08BA5748u, gt::game::st_08BA5748::func_08BA5748, gt::ReturnKind::Word);
GT_DECOMP(0x08BA5FA0u, gt::game::st_08BA5748::func_08BA5FA0, gt::ReturnKind::Word);
GT_DECOMP(0x08BA6000u, gt::game::st_08BA5748::func_08BA6000, gt::ReturnKind::Word);
GT_DECOMP(0x08BA7990u, gt::game::st_08BA5748::func_08BA7990, gt::ReturnKind::Word);
GT_DECOMP(0x08BA8B74u, gt::game::st_08BA5748::func_08BA8B74, gt::ReturnKind::Word);
GT_DECOMP(0x08BA8C48u, gt::game::st_08BA5748::func_08BA8C48, gt::ReturnKind::Word);
GT_DECOMP(0x08BAA464u, gt::game::st_08BA5748::func_08BAA464, gt::ReturnKind::Word);
GT_DECOMP(0x08BAA488u, gt::game::st_08BA5748::func_08BAA488, gt::ReturnKind::Word);
GT_DECOMP(0x08BAAD9Cu, gt::game::st_08BA5748::func_08BAAD9C, gt::ReturnKind::Word);
GT_DECOMP(0x08BAC0D0u, gt::game::st_08BA5748::func_08BAC0D0, gt::ReturnKind::Void);
