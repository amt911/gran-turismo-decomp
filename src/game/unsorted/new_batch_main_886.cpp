// New batch (main session 886): the "member forwarder" family — a0 is the outer object and the callee takes one of its
// members — plus small call-and-return / call-and-retrieve wrappers. Structured C from tools.disasm.
// Every function here is a wrapper: the frame size is the prologue's addiu, v0 carries the callee's answer unless the
// listed body overrides it, and the tail calls pop the frame before jumping (the addiu sits in the delay slot).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_886 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }

// 0x0885F390 (a0 = outer object): v0 = func_08866970(the word at +0).
void func_0885F390(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = call_set(rt, ctx, 0x08866970u, {word(rt, ctx.gpr[4])});
}
// 0x0885F7F0: v0 = func_0885F77C(the word at +0), the same load in the jal delay slot.
void func_0885F7F0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = call_set(rt, ctx, 0x0885F77Cu, {word(rt, ctx.gpr[4]), ctx.gpr[5]});
}
// 0x088669DC: v0 = func_088669D4(the word at +0).
void func_088669DC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = call_set(rt, ctx, 0x088669D4u, {word(rt, ctx.gpr[4])});
}
// 0x08866B24: v0 = func_08866960(the word at +0).
void func_08866B24(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = call_set(rt, ctx, 0x08866960u, {word(rt, ctx.gpr[4])});
}
// 0x0886724C: v0 = func_08867150(the word at +0).
void func_0886724C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = call_set(rt, ctx, 0x08867150u, {word(rt, ctx.gpr[4]), ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], ctx.gpr[8]});
}
// 0x088981FC: a0 + 0x20 (addiu in the jal delay slot) is the callee's object; v0 = func_088977E4(a0 + 0x20).
void func_088981FC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = call_set(rt, ctx, 0x088977E4u, {ctx.gpr[4] + 0x20u, ctx.gpr[5]});
}
// 0x089280BC: the frame base goes in a1 (addu in the jal delay slot) as the callee's output buffer; v0 = its answer.
void func_089280BC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[2] = call_set(rt, ctx, 0x089279B4u, {ctx.gpr[4], frame.at(0u)});
}
// 0x089C6760: the frame base goes in a3 (addu in the jal delay slot); v0 = func_089C6610(a0, a1, a2, sp).
// 0x0886B6D0 (a0 = object): v0 = the word at +0 of func_08B1FE38(the word at +4).
void func_0886B6D0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 found = call_set(rt, ctx, 0x08B1FE38u, {word(rt, ctx.gpr[4] + 4u), ctx.gpr[5]});
    ctx.gpr[2] = word(rt, found);
}
// 0x088CB454: func_088CB430(a0, 0) with a1 zeroed in the delay slot; v0 = sltu(zero, answer), a 0/1 flag.
void func_088CB454(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 answer = call_set(rt, ctx, 0x088CB430u, {ctx.gpr[4], 0u});
    ctx.gpr[2] = answer != 0u ? 1u : 0u;
}
// 0x089306BC: func_089305CC(a0, a1, sp) fills the frame's first word; v0 = that word.
void func_089306BC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    call_set(rt, ctx, 0x089305CCu, {ctx.gpr[4], ctx.gpr[5], frame.at(0u)});
    ctx.gpr[2] = word(rt, frame.at(0u));
}
// 0x08930DB8: func_08930D20(a0, a1, sp) fills the frame; v0 = the signed half at sp + 0x10.
void func_08930DB8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    call_set(rt, ctx, 0x08930D20u, {ctx.gpr[4], ctx.gpr[5], frame.at(0u)});
    ctx.gpr[2] = static_cast<u32>(signed_half(rt, frame.at(0x10u)));
}
// 0x089BB270: a0 = func_089BB23C(a0), then a tail call into func_089C4FD4 with it (sp popped in the j delay slot).
void func_089BB270(Runtime &rt, AllegrexContext &ctx) {
    u32 first;
    {
        GuestFrame frame(ctx, 0x10u);
        first = call_set(rt, ctx, 0x089BB23Cu, {ctx.gpr[4]});
    }
    ctx.gpr[2] = first;
    tail_call(ctx, 0x089C4FD4u, {first});
}
// 0x089F9FC8: the same shape, tail call into func_089F9C6C.
void func_089F9FC8(Runtime &rt, AllegrexContext &ctx) {
    u32 first;
    {
        GuestFrame frame(ctx, 0x10u);
        first = call_set(rt, ctx, 0x089F9F7Cu, {ctx.gpr[4]});
    }
    ctx.gpr[2] = first;
    tail_call(ctx, 0x089F9C6Cu, {first});
}
// 0x089F9FE8: the same, tail call into func_089F9CA8.
void func_089F9FE8(Runtime &rt, AllegrexContext &ctx) {
    u32 first;
    {
        GuestFrame frame(ctx, 0x10u);
        first = call_set(rt, ctx, 0x089F9F7Cu, {ctx.gpr[4]});
    }
    ctx.gpr[2] = first;
    tail_call(ctx, 0x089F9CA8u, {first});
}
// 0x08874FC4 (a0 = object, a1 = third argument): v0 = func_08874C04(the word at +0xC, the word at +8, a1); the a2 copy
// happens before a1 is overwritten.
// 0x08890BA4: v0 = wsbw(the word at +0 of func_08890B44(a0, 1)) — the byte-reversed word, the wsbw in the jr delay slot.
void func_08890BA4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 found = call_set(rt, ctx, 0x08890B44u, {ctx.gpr[4], 1u});
    ctx.gpr[2] = __builtin_bswap32(word(rt, found));
}
// 0x089551BC: the callee answers an object; v1 = its word at +0x34, v0 = its word at +0x30.
void func_089551BC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 found = call_set(rt, ctx, 0x0893C780u, {ctx.gpr[4], ctx.gpr[5]});
    ctx.gpr[3] = word(rt, found + 0x34u);
    ctx.gpr[2] = word(rt, found + 0x30u);
}
// 0x089FAF78: v0 = (func_089FAEEC(a0) ^ 1) & 0xFF — the xori then the andi.
void func_089FAF78(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 answer = call_set(rt, ctx, 0x089FAEECu, {ctx.gpr[4], ctx.gpr[5]});
    ctx.gpr[2] = (answer ^ 1u) & 0xFFu;
}
// 0x08A0B240: the same shape over func_08A0B1A4.
void func_08A0B240(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 answer = call_set(rt, ctx, 0x08A0B1A4u, {ctx.gpr[4], ctx.gpr[5]});
    ctx.gpr[2] = (answer ^ 1u) & 0xFFu;
}
// 0x088E49A0 (a0 = outer object): the word at +0 is the object, its vtable's slot 0x30 answers (a jalr with a0 kept).
void func_088E49A0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = word(rt, ctx.gpr[4]);
    const u32 vtable = word(rt, self);
    call_indirect(rt, ctx, word(rt, vtable + 0x30u), {self});
}
// 0x088EB388: the word at +0x538 is the object, its vtable's slot 0xB4 answers.
void func_088EB388(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = word(rt, ctx.gpr[4] + 0x538u);
    const u32 vtable = word(rt, self);
    call_indirect(rt, ctx, word(rt, vtable + 0xB4u), {self});
}
// 0x088FDD40: the callee answers an object; v1 = wsbw(its word at +0xC) and f0 = that word as a float (mtc1 in the
// jr delay slot); v0 keeps the callee's answer.
// 0x089179F8 (a0 = table, a1 = index): the callee takes the word at 4 * a1 + 8; f0 = the float at +0x7C of its answer.
void func_089179F8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 entry = ctx.gpr[4] + (ctx.gpr[5] << 2);
    const u32 found = call_set(rt, ctx, 0x08927E44u, {word(rt, entry + 8u)});
    ctx.gpr[2] = found;
    ctx.fpr[0] = float_at(rt, found + 0x7Cu);
}
// func_089179F8 with other constants:
void func_08917A30(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 entry = ctx.gpr[4] + (ctx.gpr[5] << 2);
    const u32 found = call_set(rt, ctx, 0x08927E44u, {word(rt, entry + 8u)});
    ctx.gpr[2] = found;
    ctx.fpr[0] = float_at(rt, found + 0x80u);
}
// 0x089BAC80: a0 = func_089BAC4C(a0), tail call into func_089C4DD8.
void func_089BAC80(Runtime &rt, AllegrexContext &ctx) {
    u32 first;
    {
        GuestFrame frame(ctx, 0x10u);
        first = call_set(rt, ctx, 0x089BAC4Cu, {ctx.gpr[4]});
    }
    ctx.gpr[2] = first;
    tail_call(ctx, 0x089C4DD8u, {first});
}
// 0x088D6E2C (a2 = flag): s0 = a2 & 0xFF (the andi in the jal delay slot) goes on as the second argument of the tail
// call, after the callee's answer as the first.
void func_088D6E2C(Runtime &rt, AllegrexContext &ctx) {
    u32 first;
    const u32 flag = ctx.gpr[6] & 0xFFu;
    {
        GuestFrame frame(ctx, 0x10u);
        first = call_set(rt, ctx, 0x088D9B9Cu, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6]});
    }
    ctx.gpr[2] = first;
    tail_call(ctx, 0x088E862Cu, {first, flag});
}
// 0x08936C58 (a0 = object): s0 keeps a0 across the callee, whose answer becomes the tail call's second argument.
void func_08936C58(Runtime &rt, AllegrexContext &ctx) {
    u32 first;
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        first = call_set(rt, ctx, 0x0893641Cu, {self, ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
    }
    ctx.gpr[2] = first;
    tail_call(ctx, 0x08936A00u, {self, first});
}
// 0x089ECF70 (a0 = object, a2 = its argument): a1 = a2 for the callee; v0 = the caller's a0 (kept in s0).
void func_089ECF70(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call_set(rt, ctx, 0x08B88F44u, {self, ctx.gpr[6]});
    ctx.gpr[2] = self;
}
// 0x0885E298 (a1 = the second argument, kept in s0): v0 = func_088C97B4(func_088CA548(a0, a1), s0).
void func_0885E298(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 saved = ctx.gpr[5];
    const u32 first = call_set(rt, ctx, 0x088CA548u, {ctx.gpr[4], saved});
    ctx.gpr[2] = call_set(rt, ctx, 0x088C97B4u, {first, saved});
}
// 0x0885F1F0 (a0 = outer object, f12 = value): the value goes to +0x4630 of the word at +0 before the call (swc1 in the
// jal delay slot) and to +8 of the callee's answer after it; f20 only holds it across the call and is restored.
void func_0885F1F0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 object = word(rt, ctx.gpr[4]);
    const float value = ctx.fpr[12];
    put_float(rt, object + 0x4630u, value);
    const u32 found = call_set(rt, ctx, 0x0885F0B8u, {ctx.gpr[4]});
    put_float(rt, found + 8u, value);
    ctx.gpr[2] = found;
}
} // namespace
} // namespace new_batch_main_886
} // namespace gt::game

#define NEW886(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_886::name, gt::ReturnKind::kind)
NEW886(0x0885E298u, func_0885E298, Word);
NEW886(0x0885F1F0u, func_0885F1F0, Word);
NEW886(0x0885F390u, func_0885F390, Word);
NEW886(0x0885F7F0u, func_0885F7F0, Word);
NEW886(0x088669DCu, func_088669DC, Word);
NEW886(0x08866B24u, func_08866B24, Word);
NEW886(0x0886724Cu, func_0886724C, Word);
NEW886(0x0886B6D0u, func_0886B6D0, Word);
NEW886(0x08890BA4u, func_08890BA4, Word);
NEW886(0x088981FCu, func_088981FC, Word);
NEW886(0x088CB454u, func_088CB454, Word);
NEW886(0x088D6E2Cu, func_088D6E2C, Word);
NEW886(0x088E49A0u, func_088E49A0, Word);
NEW886(0x088EB388u, func_088EB388, Word);
NEW886(0x089179F8u, func_089179F8, Float);
NEW886(0x08917A30u, func_08917A30, Float);
NEW886(0x089280BCu, func_089280BC, Word);
NEW886(0x089306BCu, func_089306BC, Word);
NEW886(0x08930DB8u, func_08930DB8, Word);
NEW886(0x08936C58u, func_08936C58, Word);
NEW886(0x089551BCu, func_089551BC, Word);
NEW886(0x089BAC80u, func_089BAC80, Word);
NEW886(0x089BB270u, func_089BB270, Word);
NEW886(0x089ECF70u, func_089ECF70, Word);
NEW886(0x089F9FC8u, func_089F9FC8, Word);
NEW886(0x089F9FE8u, func_089F9FE8, Word);
NEW886(0x089FAF78u, func_089FAF78, Word);
NEW886(0x08A0B240u, func_08A0B240, Word);
