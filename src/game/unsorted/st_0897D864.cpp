// Structured rewrites of functions from 0897D864 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0897D864 {

using namespace gt::game::structured;

// Tail call to 0x0897D814 with a0 = 1, a1 = 0xFFFF; no arguments of its own.
void func_0897D864(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x0897D814u, {1u, 0xFFFFu});
}

// Tail call to 0x0897E0AC with a0 = *(0x08CF40BC); v0 = 0x08CF0000 before the jump.
void func_0897E21C(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = 0x08CF0000u;
    const u32 value = word(rt, table + 0x40BCu);
    give(ctx, table);
    tail_call(ctx, 0x0897E0ACu, {value});
}

// (a0 = object): returns 1 when float_at(a0 + 0x20C) * 0.9f < float_at(a0 + 0x208), else 0.
void func_0897E39C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float scaled = float_at(rt, self + 0x20Cu) * 0.9f;
    const float limit = float_at(rt, self + 0x208u);
    give(ctx, scaled < limit ? 1u : 0u);
}

// Calls 0x089BD4DC and, when the result is non-null, tail-calls 0x089A2BF8(result, 0); returns otherwise.
void func_0897E3D0(Runtime &rt, AllegrexContext &ctx) {
    u32 result;
    {
        GuestFrame frame(ctx, 0x10u);
        result = call(rt, ctx, 0x089BD4DCu);
    }
    if (result != 0u) tail_call(ctx, 0x089A2BF8u, {result, 0u});
}

// Tail call to 0x0897E594 with a0 = 1, a1 = 0xFFFF; no arguments of its own.
void func_0897E68C(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x0897E594u, {1u, 0xFFFFu});
}

// Tail call to 0x0897E594 with a0 = 0, a1 = 0xFFFF; no arguments of its own.
void func_0897E698(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x0897E594u, {0u, 0xFFFFu});
}

// Tail call to 0x0897EBCC with a0 = *(0x08CF40E8); v0 = 0x08CF0000 before the jump.
void func_0897F128(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = 0x08CF0000u;
    const u32 value = word(rt, table + 0x40E8u);
    give(ctx, table);
    tail_call(ctx, 0x0897EBCCu, {value});
}

// (a0 = object): calls 0x08BEEFA0(); if the word at result + 0x14 is zero, tail-calls 0x0896BA38(object).
void func_0897FC48(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 field_14;
    {
        GuestFrame frame(ctx, 0x10u);
        field_14 = word(rt, call(rt, ctx, 0x08BEEFA0u) + 0x14u);
    }
    if (field_14 == 0u) tail_call(ctx, 0x0896BA38u, {self});
}

// (a0 = object): returns f0 = (float_at(a0 + 0xA0) + 21.0f) * float_at(a0 + 0xC0).
void func_089833AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float base = float_at(rt, self + 0xA0u);
    const float scale = float_at(rt, self + 0xC0u);
    give_float(ctx, psp_mul(base + 21.0f, scale));
}

// Tail call to 0x089834A4 with a0 = 1, a1 = 0xFFFF; no arguments of its own.
void func_08983A0C(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x089834A4u, {1u, 0xFFFFu});
}

// (a0 = object): calls 0x08BEF7E8(); if the word at result + 0x14 is zero, tail-calls 0x0897D66C(object).
void func_089842D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 field_14;
    {
        GuestFrame frame(ctx, 0x10u);
        field_14 = word(rt, call(rt, ctx, 0x08BEF7E8u) + 0x14u);
    }
    if (field_14 == 0u) tail_call(ctx, 0x0897D66Cu, {self});
}

// (a0 = self, a1 = stream): reads a text (string) from the stream through its virtual +8 (vtable = *stream), drops the
// temporary text, and stores at self + 0x70 the float 1.0f when the text word at frame+4 is zero, else 0.0f.
void func_0898564C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(4u);
    const u32 text_object = frame.at(8u);
    const u32 data = frame.at(0xCu);
    const u32 vtable = word(rt, stream);
    const u32 reader = word(rt, vtable + 8u);
    put(rt, data, 0x08D74FD0u + 0xCu);
    put(rt, frame.at(0x10u), 0xFFFFFFFFu);
    put(rt, frame.at(0x14u), text);
    put(rt, text_object, 0x08CCD978u);
    call_pointer(rt, ctx, reader, {stream, text_object});
    const u32 payload = word(rt, data);
    put(rt, text_object, 0x08CCD990u);
    const u32 owner = payload - 0xCu;
    if (owner != 0x08D74FD0u) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {payload - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {owner, frame.at(0u)});
        }
    }
    const u32 flag = word(rt, text);
    give(ctx, flag);
    give_float(ctx, flag == 0u ? 1.0f : 0.0f);
    put_float(rt, self + 0x70u, flag == 0u ? 1.0f : 0.0f);
}

} // namespace st_0897D864
} // namespace gt::game

GT_DECOMP(0x0897D864u, gt::game::st_0897D864::func_0897D864, gt::ReturnKind::Word);
GT_DECOMP(0x0897E21Cu, gt::game::st_0897D864::func_0897E21C, gt::ReturnKind::Word);
GT_DECOMP(0x0897E39Cu, gt::game::st_0897D864::func_0897E39C, gt::ReturnKind::Word);
GT_DECOMP(0x0897E3D0u, gt::game::st_0897D864::func_0897E3D0, gt::ReturnKind::Word);
GT_DECOMP(0x0897E68Cu, gt::game::st_0897D864::func_0897E68C, gt::ReturnKind::Word);
GT_DECOMP(0x0897E698u, gt::game::st_0897D864::func_0897E698, gt::ReturnKind::Word);
GT_DECOMP(0x0897F128u, gt::game::st_0897D864::func_0897F128, gt::ReturnKind::Word);
GT_DECOMP(0x0897FC48u, gt::game::st_0897D864::func_0897FC48, gt::ReturnKind::Word);
GT_DECOMP(0x089833ACu, gt::game::st_0897D864::func_089833AC, gt::ReturnKind::Float);
GT_DECOMP(0x08983A0Cu, gt::game::st_0897D864::func_08983A0C, gt::ReturnKind::Word);
GT_DECOMP(0x089842D4u, gt::game::st_0897D864::func_089842D4, gt::ReturnKind::Word);
GT_DECOMP(0x0898564Cu, gt::game::st_0897D864::func_0898564C, gt::ReturnKind::Word);
