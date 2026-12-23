// Structured rewrites of functions from 08BB9460 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BB9460 {

using namespace gt::game::structured;

// Releases one reference held at object+0x10; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
void func_08BB9460(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    const u32 count = word(rt, object + 0x10u) - 1u;
    put(rt, object + 0x10u, count);
    if (count == 0xFFFFFFFFu) {
        tail_call(ctx, 0x08B64654u, {object});
        return;
    }
    give(ctx, count);
}

// Clears the byte at self+0x14 and the word at self+8.
void func_08BBA564(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    put8(rt, self + 0x14u, 0u);
    put(rt, self + 0x8u, 0u);
}

// Destructor for the object at a0: sets vtable 0x08CC3F38, releases the owner at +0xC via its first vtable slot, clears the
// pair at +8, and sets vtable 0x08CBF518.
void func_08BBB0DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    put(rt, object, 0x08CC3F38u);
    const u32 owner = word(rt, object + 0xCu);
    if (owner != 0u) {
        const u32 vtable = word(rt, owner);
        call_pointer(rt, ctx, word(rt, vtable), {owner, word(rt, object + 0x8u)});
        put(rt, object + 0x8u, 0u);
        put(rt, object + 0xCu, 0u);
    }
    put(rt, object, 0x08CBF518u);
    give(ctx, 0x08CBF518u);
}

// Computes out = v / sqrt(0x08BBBEC4(v)) by calling 0x08BBBECC(out, v, &scale) with scale = 1/sqrt.
void func_08BBBEF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 v = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x18u}});
    const float root = call_float(rt, ctx, 0x08BBBEC4u, {v});
    const float scale = 1.0f / std::sqrt(root);
    put_float(rt, frame.at(0u), scale);
    call(rt, ctx, 0x08BBBECCu, {out, v, frame.at(0u)});
}

// Looks up table[index] in the table at 0x08CE1248.
void func_08BBC044(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = argument(ctx, 0);
    give(ctx, word(rt, 0x08CE1248u + index * 4u));
}

// Releases one reference held at object+8; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
void func_08BBC0F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    const u32 count = word(rt, object + 0x8u) - 1u;
    put(rt, object + 0x8u, count);
    if (count == 0xFFFFFFFFu) {
        tail_call(ctx, 0x08B64654u, {object});
        return;
    }
    give(ctx, count);
}

// Releases one reference held at object+8; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
void func_08BBC140(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    const u32 count = word(rt, object + 0x8u) - 1u;
    put(rt, object + 0x8u, count);
    if (count == 0xFFFFFFFFu) {
        tail_call(ctx, 0x08B64654u, {object});
        return;
    }
    give(ctx, count);
}

// Releases one reference held at object+4; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
void func_08BBC18C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    const u32 count = word(rt, object + 0x4u) - 1u;
    put(rt, object + 0x4u, count);
    if (count == 0xFFFFFFFFu) {
        tail_call(ctx, 0x08B64654u, {object});
        return;
    }
    give(ctx, count);
}

// Releases one reference held at object+4; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
void func_08BBC1D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    const u32 count = word(rt, object + 0x4u) - 1u;
    put(rt, object + 0x4u, count);
    if (count == 0xFFFFFFFFu) {
        tail_call(ctx, 0x08B64654u, {object});
        return;
    }
    give(ctx, count);
}

// Releases one reference held at object+4; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
void func_08BBC214(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    const u32 count = word(rt, object + 0x4u) - 1u;
    put(rt, object + 0x4u, count);
    if (count == 0xFFFFFFFFu) {
        tail_call(ctx, 0x08B64654u, {object});
        return;
    }
    give(ctx, count);
}

// Releases one reference held at object+4; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
void func_08BBC258(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    const u32 count = word(rt, object + 0x4u) - 1u;
    put(rt, object + 0x4u, count);
    if (count == 0xFFFFFFFFu) {
        tail_call(ctx, 0x08B64654u, {object});
        return;
    }
    give(ctx, count);
}

// Releases one reference held at object+4; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
void func_08BBC29C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    const u32 count = word(rt, object + 0x4u) - 1u;
    put(rt, object + 0x4u, count);
    if (count == 0xFFFFFFFFu) {
        tail_call(ctx, 0x08B64654u, {object});
        return;
    }
    give(ctx, count);
}

} // namespace st_08BB9460
} // namespace gt::game

GT_DECOMP(0x08BB9460u, gt::game::st_08BB9460::func_08BB9460, gt::ReturnKind::Word);
GT_DECOMP(0x08BBA564u, gt::game::st_08BB9460::func_08BBA564, gt::ReturnKind::Void);
GT_DECOMP(0x08BBB0DCu, gt::game::st_08BB9460::func_08BBB0DC, gt::ReturnKind::Word);
GT_DECOMP(0x08BBBEF8u, gt::game::st_08BB9460::func_08BBBEF8, gt::ReturnKind::Word);
GT_DECOMP(0x08BBC044u, gt::game::st_08BB9460::func_08BBC044, gt::ReturnKind::Word);
GT_DECOMP(0x08BBC0F4u, gt::game::st_08BB9460::func_08BBC0F4, gt::ReturnKind::Word);
GT_DECOMP(0x08BBC140u, gt::game::st_08BB9460::func_08BBC140, gt::ReturnKind::Word);
GT_DECOMP(0x08BBC18Cu, gt::game::st_08BB9460::func_08BBC18C, gt::ReturnKind::Word);
GT_DECOMP(0x08BBC1D0u, gt::game::st_08BB9460::func_08BBC1D0, gt::ReturnKind::Word);
GT_DECOMP(0x08BBC214u, gt::game::st_08BB9460::func_08BBC214, gt::ReturnKind::Word);
GT_DECOMP(0x08BBC258u, gt::game::st_08BB9460::func_08BBC258, gt::ReturnKind::Word);
GT_DECOMP(0x08BBC29Cu, gt::game::st_08BB9460::func_08BBC29C, gt::ReturnKind::Word);
