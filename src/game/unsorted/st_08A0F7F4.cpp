// Structured rewrites of functions from 08A0F7F4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A0F7F4 {

using namespace gt::game::structured;

// Forwards to 0x08A0F5D4 with the constants (0, 0xFFFF).
void func_08A0F7F4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A0F5D4u, {0u, 0xFFFFu});
}

// Calls 0x08C149AC on object; unless the result has a non-zero word at +0x14, tail-calls 0x089BCC58 with object.
void func_08A10154(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 found = call(rt, ctx, 0x08C149ACu, {object});
        if (word(rt, found + 0x14u) != 0u) return;
    }
    tail_call(ctx, 0x089BCC58u, {object});
}

// Sets bit 19 of the flags at object+0x60; if bit 18 was set, clears it and tail-calls 0x08A10A88 with object and the
// child at +0x74 (0 unless the child has a non-zero word at +4).
void func_08A10C54(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 flags = word(rt, object + 0x60u) | 0x80000u;
    const u32 cleared = flags & ~0x40000u;
    put(rt, object + 0x60u, flags);
    give(ctx, flags);
    if ((flags & 0x40000u) == 0u) return;
    u32 child = word(rt, object + 0x74u);
    put(rt, object + 0x60u, cleared);
    if (child != 0u) {
        const u32 state = word(rt, child + 4u);
        give(ctx, state);
        if (state == 0u) child = 0u;
    }
    tail_call(ctx, 0x08A10A88u, {object, child, object, cleared});
}

// Forwards to 0x08A11180 with the word of the global at 0x08CF6140.
void func_08A11700(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A11180u, {word(rt, 0x08CF6140u)});
}

// Forwards to 0x08A117B0 with the constants (1, 0xFFFF).
void func_08A11800(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A117B0u, {1u, 0xFFFFu});
}

// Forwards to 0x08A11D04 with the word of the global at 0x08CF61EC.
void func_08A11DFC(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A11D04u, {word(rt, 0x08CF61ECu)});
}

// Forwards to 0x08A11FA4 with the constants (1, 0xFFFF).
void func_08A11FF4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A11FA4u, {1u, 0xFFFFu});
}

// Forwards to 0x08A123E8 with the word of the global at 0x08CF620C.
void func_08A124F0(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A123E8u, {word(rt, 0x08CF620Cu)});
}

// Calls 0x08B6F518 with the 64-bit unsigned product record.field_0C * 1000000 (low, high), record.field_10 and 0.
void func_08A12944(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 field_0C = word(rt, record + 0xCu);
    const u64 product = static_cast<u64>(field_0C) * 1000000u;
    const u32 field_10 = word(rt, record + 0x10u);
    give(ctx, field_0C);
    call(rt, ctx, 0x08B6F518u, {static_cast<u32>(product), static_cast<u32>(product >> 32), field_10, 0u});
}

// Forwards to 0x08ACCC80 with the member at object+0x240 and 0.
void func_08A12C28(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08ACCC80u, {argument(ctx, 0) + 0x240u, 0u});
}

// Forwards to 0x08ACCC8C with the member at object+0x240 and 0.
void func_08A12C34(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08ACCC8Cu, {argument(ctx, 0) + 0x240u, 0u});
}

// Forwards to 0x08A1425C with the constants (1, 0xFFFF).
void func_08A142AC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A1425Cu, {1u, 0xFFFFu});
}

} // namespace st_08A0F7F4
} // namespace gt::game

GT_DECOMP(0x08A0F7F4u, gt::game::st_08A0F7F4::func_08A0F7F4, gt::ReturnKind::Word);
GT_DECOMP(0x08A10154u, gt::game::st_08A0F7F4::func_08A10154, gt::ReturnKind::Word);
GT_DECOMP(0x08A10C54u, gt::game::st_08A0F7F4::func_08A10C54, gt::ReturnKind::Void);
GT_DECOMP(0x08A11700u, gt::game::st_08A0F7F4::func_08A11700, gt::ReturnKind::Word);
GT_DECOMP(0x08A11800u, gt::game::st_08A0F7F4::func_08A11800, gt::ReturnKind::Word);
GT_DECOMP(0x08A11DFCu, gt::game::st_08A0F7F4::func_08A11DFC, gt::ReturnKind::Word);
GT_DECOMP(0x08A11FF4u, gt::game::st_08A0F7F4::func_08A11FF4, gt::ReturnKind::Word);
GT_DECOMP(0x08A124F0u, gt::game::st_08A0F7F4::func_08A124F0, gt::ReturnKind::Word);
GT_DECOMP(0x08A12944u, gt::game::st_08A0F7F4::func_08A12944, gt::ReturnKind::Word);
GT_DECOMP(0x08A12C28u, gt::game::st_08A0F7F4::func_08A12C28, gt::ReturnKind::Word);
GT_DECOMP(0x08A12C34u, gt::game::st_08A0F7F4::func_08A12C34, gt::ReturnKind::Word);
GT_DECOMP(0x08A142ACu, gt::game::st_08A0F7F4::func_08A142AC, gt::ReturnKind::Word);
