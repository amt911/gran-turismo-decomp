// Structured rewrites of functions from 08985DD4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08985DD4 {

using namespace gt::game::structured;

// Tail call 0x089EC820 with the caller's second argument moved to a2 and a1 = 0x08CA38E0 (a0 is kept).
void func_08985DD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    tail_call(ctx, 0x089EC820u, {first, 0x08CA38E0u, second});
}

// Tail call 0x089890C8 with (1, 0xFFFF).
void func_08989258(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089890C8u, {1u, 0xFFFFu});
}

// Tail call 0x08989B34 with the word at 0x08CF42F4; v0 holds 0x08CF0000 at entry.
void func_0898A0C0(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08989B34u, {word(rt, 0x08CF42F4u)});
}

// Tail call 0x0898DABC with (1, 0xFFFF).
void func_0898DB4C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0898DABCu, {1u, 0xFFFFu});
}

// (out, -, count, source): count > 0 copies source's object float into the holder's field block at +0x130 (+0xBC, +0x40,
// flag +0xC4 = 1); otherwise appends the holder's float (+0x1EC) as a text object to `out`.
void func_0898F454(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 count = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (signed_of(count) > 0) {
        const u32 handle = frame.at(0u);
        call(rt, ctx, 0x0898E170u, {handle});
        const u32 holder = word(rt, handle);
        if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3CB8u});
        const u32 object = word(rt, source);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3C7Cu});
        const u32 object_class = word(rt, object);
        const float value = call_float(rt, ctx, word(rt, object_class + 0x54u), {object});
        const u32 fields = holder + 0x130u;
        put8(rt, fields + 0xC4u, 1u);
        put_float(rt, fields + 0xBCu, value);
        put_float(rt, fields + 0x40u, value);
        call(rt, ctx, guest::holder_destroy, {handle});
        return;
    }
    const u32 handle = frame.at(4u);
    call(rt, ctx, 0x0898E170u, {handle});
    const u32 holder = word(rt, handle);
    if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08CA3CB8u});
    const float value = float_at(rt, holder + 0x1ECu);
    const u32 text = frame.at(8u);
    call_float(rt, ctx, guest::new_float_object, {text}, {value});
    const u32 made = word(rt, text);
    if (out != text) call(rt, ctx, guest::holder_reset, {out, made});
    call(rt, ctx, guest::holder_destroy, {text});
    call(rt, ctx, guest::holder_destroy, {handle});
}

// Tail call 0x08990190 with the word at 0x08CF4370; v0 holds 0x08CF0000 at entry.
void func_089905C0(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08990190u, {word(rt, 0x08CF4370u)});
}

// (self): constructor; calls 0x08994FD4(self), installs the vtables and fills the fields, including an array of 0x80
// pointers to 0x08D74FD0 + 0xC at +0x228, then sets bit 0x40000 in the flags at +0xE0 (v1 = flags, v0 = 1).
void func_08990FFC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = argument(ctx, 0);
    call(rt, ctx, 0x08994FD4u, {self});
    put(rt, self, 0x08CCC840u);
    put(rt, self + 0x38u, 0x08CCCA9Cu);
    call(rt, ctx, 0x08A399C0u, {self + 0x12Cu, 0x08CF6ED8u});
    const u32 sub = self + 0x130u;
    call(rt, ctx, 0x08984824u, {sub});
    put(rt, self + 0x220u, 0u);
    put(rt, self + 0x224u, 0u);
    for (u32 index = 0u; index != 0x80u; ++index) put(rt, self + 0x228u + index * 4u, 0x08D74FDCu);
    put(rt, self + 0x4A8u, 0u);
    put(rt, self + 0x4ACu, 0u);
    put(rt, self + 0x4B0u, 0u);
    put(rt, self + 0x4B4u, 1u);
    put(rt, self + 0x4B8u, 0u);
    put(rt, self + 0x4BCu, 0u);
    put8(rt, self + 0x4C0u, 0u);
    put8(rt, sub + 0xC4u, 1u);
    put8(rt, sub + 0x38u, 0u);
    put(rt, sub + 0x3Cu, 0u);
    put8(rt, sub + 0x36u, 1u);
    put(rt, self + 0x120u, 1u);
    const u32 flags = word(rt, self + 0xE0u) | 0x40000u;
    put(rt, self + 0xE0u, flags);
    give(ctx, 1u);
}

// Tail call 0x089916E8 with (1, 0xFFFF).
void func_08991738(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089916E8u, {1u, 0xFFFFu});
}

// Tail call 0x08991794 with the word at 0x08CF4390; v0 holds 0x08CF0000 at entry.
void func_0899185C(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08991794u, {word(rt, 0x08CF4390u)});
}

} // namespace st_08985DD4
} // namespace gt::game

GT_DECOMP(0x08985DD4u, gt::game::st_08985DD4::func_08985DD4, gt::ReturnKind::Word);
GT_DECOMP(0x08989258u, gt::game::st_08985DD4::func_08989258, gt::ReturnKind::Word);
GT_DECOMP(0x0898A0C0u, gt::game::st_08985DD4::func_0898A0C0, gt::ReturnKind::Word);
GT_DECOMP(0x0898DB4Cu, gt::game::st_08985DD4::func_0898DB4C, gt::ReturnKind::Word);
GT_DECOMP(0x0898F454u, gt::game::st_08985DD4::func_0898F454, gt::ReturnKind::Word);
GT_DECOMP(0x089905C0u, gt::game::st_08985DD4::func_089905C0, gt::ReturnKind::Word);
GT_DECOMP(0x08990FFCu, gt::game::st_08985DD4::func_08990FFC, gt::ReturnKind::Word);
GT_DECOMP(0x08991738u, gt::game::st_08985DD4::func_08991738, gt::ReturnKind::Word);
GT_DECOMP(0x0899185Cu, gt::game::st_08985DD4::func_0899185C, gt::ReturnKind::Word);
