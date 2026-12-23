// Structured rewrites of functions from 08B973E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B973E0 {

using namespace gt::game::structured;

// Returns the value cached at +0x48 of `self`, or else tail-calls the virtual method at slot +0x20.
void func_08B973E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 cached = word(rt, self + 0x48u);
    give(ctx, cached);
    if (cached != 0u) return;
    const u32 table = word(rt, self);
    const u32 method = word(rt, table + 0x20u);
    give(ctx, method);
    tail_call(ctx, method, {self});
}

// Destructor of an object holding four refcounted handles (+0x28, +0x20, +0x14, +0xC): sets vtable 0x08CC2F78, releases
// them, then tail-calls the base destructor 0x08B64654(self).
void func_08B989A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CC2F78u);
        release_block(rt, ctx, word(rt, self + 0x28u));
        release_block(rt, ctx, word(rt, self + 0x20u));
        release_block(rt, ctx, word(rt, self + 0x14u));
        release_block(rt, ctx, word(rt, self + 0xCu));
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// Builds a 0x68-byte object from two shared handles stored at self+0 and self+4: allocates an inner 0x2C-byte object,
// two small holders, a copied pair of handles and a callback holder; destroys the temporaries at the end.
void func_08B99268(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 inner = call(rt, ctx, 0x08B62344u, {0x2Cu});
    call(rt, ctx, 0x088B11D4u, {inner});
    put(rt, inner, 0x08CBFBC8u);
    put(rt, frame.at(8u), inner);
    const u32 first = call(rt, ctx, 0x08B62344u, {0x10u});
    put(rt, first, 0x08CBFBE0u);
    put(rt, first + 4u, 1u);
    put(rt, first + 8u, 1u);
    put(rt, first + 0xCu, inner);
    put(rt, frame.at(0xCu), first);
    call(rt, ctx, 0x08B8E380u, {frame.at(0xCu), inner, inner, 1u});
    const u32 holder = word(rt, self + 4u);
    const u32 pointer = word(rt, self);
    put(rt, frame.at(0x14u), holder);
    put(rt, frame.at(0x10u), pointer);
    retain_block(rt, ctx, holder);
    const u32 second = call(rt, ctx, 0x08B62344u, {0x68u});
    call(rt, ctx, 0x088B0418u, {second, frame.at(0x10u), frame.at(8u)});
    put(rt, frame.at(0u), second);
    const u32 third = call(rt, ctx, 0x08B62344u, {0x10u});
    put(rt, third + 4u, 1u);
    put(rt, third + 0xCu, second);
    put(rt, third, 0x08CBFBF8u);
    put(rt, third + 8u, 1u);
    put(rt, frame.at(4u), third);
    call(rt, ctx, 0x08B97820u, {frame.at(4u), second == 0u ? 0u : second + 0x20u, second, 1u});
    call(rt, ctx, 0x088B0C18u, {word(rt, frame.at(0u))});
    release_block(rt, ctx, word(rt, frame.at(4u)));
    release_block(rt, ctx, word(rt, frame.at(0x14u)));
    release_block(rt, ctx, word(rt, frame.at(0xCu)));
}

// Destructor of an object holding four refcounted handles (+0x28, +0x20, +0x14, +0xC): sets vtable 0x08CC2F78, releases
// them, then tail-calls the base destructor 0x08B64654(self).
void func_08B99618(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CC2F78u);
        release_block(rt, ctx, word(rt, self + 0x28u));
        release_block(rt, ctx, word(rt, self + 0x20u));
        release_block(rt, ctx, word(rt, self + 0x14u));
        release_block(rt, ctx, word(rt, self + 0xCu));
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// Allocates a 0x14-byte object (0x08B62344) with vtable 0x08CC0DF8, copies words +8, +4, +0xC and the byte at +0x10 of
// `source` into it and returns it.
void func_08B9EB34(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x14u});
    put(rt, object, 0x08CC0DF8u);
    const u32 word8 = word(rt, source + 8u);
    const u32 word4 = word(rt, source + 4u);
    const u32 wordC = word(rt, source + 0xCu);
    put(rt, object + 8u, word8);
    put(rt, object + 4u, word4);
    put(rt, object + 0xCu, wordC);
    put8(rt, object + 0x10u, u8_at(rt, source + 0x10u));
}

// Allocates a 0x14-byte object (0x08B62344) with vtable 0x08CC0C28, copies words +0x10, +4, +8 and +0xC of `source`
// into it and returns it.
void func_08B9EC60(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x14u});
    put(rt, object, 0x08CC0C28u);
    const u32 word10 = word(rt, source + 0x10u);
    const u32 word4 = word(rt, source + 4u);
    const u32 word8 = word(rt, source + 8u);
    const u32 wordC = word(rt, source + 0xCu);
    put(rt, object + 0x10u, word10);
    put(rt, object + 4u, word4);
    put(rt, object + 8u, word8);
    put(rt, object + 0xCu, wordC);
}

// Clones the 0x20-byte object at `source` into a new block from 0x08B62344(0x20) with vtable 0x08CC05F8; fields +4..+0x1C
// are copied and the new block is returned in v0.
void func_08B9ED30(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 copy = call(rt, ctx, 0x08B62344u, {0x20u});
    put(rt, copy, 0x08CC05F8u);
    for (u32 offset = 4u; offset <= 0x1Cu; offset += 4u) put(rt, copy + offset, word(rt, source + offset));
}

// Clones the 0x20-byte object at `source` into a new block from 0x08B62344(0x20) with vtable 0x08CC0308; fields +4..+0x1C
// are copied and the new block is returned in v0.
void func_08B9ED9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 copy = call(rt, ctx, 0x08B62344u, {0x20u});
    put(rt, copy, 0x08CC0308u);
    for (u32 offset = 4u; offset <= 0x1Cu; offset += 4u) put(rt, copy + offset, word(rt, source + offset));
}

// Allocates a 0x14-byte holder (0x08B62344) with vtable 0x08CC0DF8 for the three words and byte at +0xC of `source`,
// swaps it into *slot and tail-calls the vtable +4 destructor of the old holder if there was one.
void func_08B9EFE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    u32 old = 0u;
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = call(rt, ctx, 0x08B62344u, {0x14u});
        put(rt, object, 0x08CC0DF8u);
        const u32 first = word(rt, source);
        const u32 second = word(rt, source + 4u);
        const u32 third = word(rt, source + 8u);
        put(rt, object + 4u, first);
        put(rt, object + 8u, second);
        put(rt, object + 0xCu, third);
        put8(rt, object + 0x10u, u8_at(rt, source + 0xCu));
        old = word(rt, slot);
        put(rt, slot, object);
        if (old != 0u) {
            target = word(rt, word(rt, old) + 4u);
        }
    }
    if (old != 0u) tail_call(ctx, target, {old});
}

// Allocates a 0x14-byte holder (0x08B62344) with vtable 0x08CC0C28 for the four words at `source`, swaps it into *slot
// and tail-calls the vtable +4 destructor of the old holder if there was one.
void func_08B9F138(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    u32 old = 0u;
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = call(rt, ctx, 0x08B62344u, {0x14u});
        put(rt, object, 0x08CC0C28u);
        const u32 first = word(rt, source);
        const u32 second = word(rt, source + 4u);
        const u32 fourth = word(rt, source + 0xCu);
        const u32 third = word(rt, source + 8u);
        put(rt, object + 8u, second);
        put(rt, object + 4u, first);
        put(rt, object + 0xCu, third);
        put(rt, object + 0x10u, fourth);
        old = word(rt, slot);
        put(rt, slot, object);
        if (old != 0u) {
            target = word(rt, word(rt, old) + 4u);
        }
    }
    if (old != 0u) tail_call(ctx, target, {old});
}

// Sets the vtable of `self` to 0x08CC1488, calls 0x08B9A574(self+0x50, self+0x54, stack buffer), frees the word at +0x50
// if nonzero (0x08B35254) and finally sets vtable 0x08CC1238, also returned in v0.
void func_08BA56EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 first = word(rt, self + 0x50u);
    const u32 second = word(rt, self + 0x54u);
    put(rt, self, 0x08CC1488u);
    call(rt, ctx, 0x08B9A574u, {first, second, frame.at(0u)});
    const u32 owned = word(rt, self + 0x50u);
    if (owned != 0u) call(rt, ctx, 0x08B35254u, {owned});
    put(rt, self, 0x08CC1238u);
    give(ctx, 0x08CC1238u);
}

} // namespace st_08B973E0
} // namespace gt::game

GT_DECOMP(0x08B973E0u, gt::game::st_08B973E0::func_08B973E0, gt::ReturnKind::Word);
GT_DECOMP(0x08B989A8u, gt::game::st_08B973E0::func_08B989A8, gt::ReturnKind::Word);
GT_DECOMP(0x08B99268u, gt::game::st_08B973E0::func_08B99268, gt::ReturnKind::Word);
GT_DECOMP(0x08B99618u, gt::game::st_08B973E0::func_08B99618, gt::ReturnKind::Word);
GT_DECOMP(0x08B9EB34u, gt::game::st_08B973E0::func_08B9EB34, gt::ReturnKind::Word);
GT_DECOMP(0x08B9EC60u, gt::game::st_08B973E0::func_08B9EC60, gt::ReturnKind::Word);
GT_DECOMP(0x08B9ED30u, gt::game::st_08B973E0::func_08B9ED30, gt::ReturnKind::Word);
GT_DECOMP(0x08B9ED9Cu, gt::game::st_08B973E0::func_08B9ED9C, gt::ReturnKind::Word);
GT_DECOMP(0x08B9EFE8u, gt::game::st_08B973E0::func_08B9EFE8, gt::ReturnKind::Word);
GT_DECOMP(0x08B9F138u, gt::game::st_08B973E0::func_08B9F138, gt::ReturnKind::Word);
GT_DECOMP(0x08BA56ECu, gt::game::st_08B973E0::func_08BA56EC, gt::ReturnKind::Word);
