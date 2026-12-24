// Structured rewrites of functions from 08A0761C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A0761C {

using namespace gt::game::structured;

// Sets bit 4 of the word at self+0x1A0 to whether the floats at self+0x16C and self+0x18C are both 1.0f.
// Returns the updated word.
void func_08A0761C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const bool both = float_at(rt, self + 0x16Cu) == 1.0f && float_at(rt, self + 0x18Cu) == 1.0f;
    const u32 flags = with_bit_field(word(rt, self + 0x1A0u), both ? 1u : 0u, 4u, 1u);
    put(rt, self + 0x1A0u, flags);
    give(ctx, flags);
}

// self: if the object returned by 0x08C12FF8 has a non-zero field at +0x14, return;
// otherwise tail-call 0x0896BA38(self).
void func_08A08EF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = call(rt, ctx, 0x08C12FF8u);
        if (word(rt, object + 0x14u) != 0u) return;
    }
    tail_call(ctx, 0x0896BA38u, {self});
}

// Tail-calls 0x08A08F7C with the object stored at global 0x08CF5E44.
void func_08A09268(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A08F7Cu, {word(rt, 0x08CF5E44u)});
}

// self: stores 1.0f at self+0, +4, +8, +0xC and -1 at self+0x10, then jumps to 0x08A0B09C.
void func_08A0B0CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    put_float(rt, self, 1.0f);
    put_float(rt, self + 4u, 1.0f);
    put_float(rt, self + 8u, 1.0f);
    put_float(rt, self + 0xCu, 1.0f);
    put(rt, self + 0x10u, 0xFFFFFFFFu);
    tail_call(ctx, 0x08A0B09Cu, {self});
}

// self: stores 1.0f at self+0, +4, +8, +0xC and -1 at self+0x10, then jumps to 0x08A0B09C.
void func_08A0B0F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    put_float(rt, self, 1.0f);
    put_float(rt, self + 4u, 1.0f);
    put_float(rt, self + 8u, 1.0f);
    put_float(rt, self + 0xCu, 1.0f);
    put(rt, self + 0x10u, 0xFFFFFFFFu);
    tail_call(ctx, 0x08A0B09Cu, {self});
}

// Tail-calls 0x08A0BADC(1, 0xFFFF).
void func_08A0BB2C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A0BADC, {1u, 0xFFFFu});
}

// Tail-calls 0x08A0BF5C with the object stored at global 0x08CF5FD8.
void func_08A0C054(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A0BF5Cu, {word(rt, 0x08CF5FD8u)});
}

// Tail-calls 0x08A0C124(1, 0xFFFF).
void func_08A0C174(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A0C124u, {1u, 0xFFFFu});
}

// Tail-calls 0x08A0C338 with the object stored at global 0x08CF5FF4.
void func_08A0C418(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A0C338u, {word(rt, 0x08CF5FF4u)});
}

// Tail-calls 0x08A0C580(1, 0xFFFF).
void func_08A0C5D0(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A0C580u, {1u, 0xFFFFu});
}

// Tail-calls 0x08A0C794 with the object stored at global 0x08CF6010.
void func_08A0C874(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A0C794u, {word(rt, 0x08CF6010u)});
}

} // namespace st_08A0761C
} // namespace gt::game

GT_DECOMP(0x08A0761Cu, gt::game::st_08A0761C::func_08A0761C, gt::ReturnKind::Word);
GT_DECOMP(0x08A08EF8u, gt::game::st_08A0761C::func_08A08EF8, gt::ReturnKind::Word);
GT_DECOMP(0x08A09268u, gt::game::st_08A0761C::func_08A09268, gt::ReturnKind::Word);
GT_DECOMP(0x08A0B0CCu, gt::game::st_08A0761C::func_08A0B0CC, gt::ReturnKind::Word);
GT_DECOMP(0x08A0B0F0u, gt::game::st_08A0761C::func_08A0B0F0, gt::ReturnKind::Word);
GT_DECOMP(0x08A0BB2Cu, gt::game::st_08A0761C::func_08A0BB2C, gt::ReturnKind::Word);
GT_DECOMP(0x08A0C054u, gt::game::st_08A0761C::func_08A0C054, gt::ReturnKind::Word);
GT_DECOMP(0x08A0C174u, gt::game::st_08A0761C::func_08A0C174, gt::ReturnKind::Word);
GT_DECOMP(0x08A0C418u, gt::game::st_08A0761C::func_08A0C418, gt::ReturnKind::Word);
GT_DECOMP(0x08A0C5D0u, gt::game::st_08A0761C::func_08A0C5D0, gt::ReturnKind::Word);
GT_DECOMP(0x08A0C874u, gt::game::st_08A0761C::func_08A0C874, gt::ReturnKind::Word);
