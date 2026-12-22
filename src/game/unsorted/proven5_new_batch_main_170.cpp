// New batch, main session 170: 30 short functions, written by hand as structured C from `tools.disasm`. All of them are
// leaves: a handful of loads on the object they receive, then either a `j` to another guest function (a tail call) or a
// `jr $ra` with the result in v0/v1. Nothing allocates a frame and nothing calls an import, so the synthetic generator can
// compare them on its own inputs — the input shapes it needs are drafted in /tmp/claude-1000/shapes_main170.txt.
//
// The asm sets v0 in most of these before the jump (`lw v0, 0(a0)`, the vtable load, the virtual-base offset, the `lui`
// constant it stores), and v0 is part of what a call leaves behind, so each of those sets ctx.gpr[2] before the
// `tail_call`: a callee that never writes v0 still hands the original's value on. Where the asm does not write v0, this
// code does not either.
//
// Most of these addresses had a register-level (`G[n]`) draft in an older hot_batch file, left unregistered for "no
// comparable synthetic case yet"; this file is the structured-C rewrite and the registration a gate has to confirm or drop.
// No names: none of them has evidence.
//
// 0x0893389C / 0x089338B0 return a pair of words (`lw v0, ...; jr $ra; lw v1, ...`), so they are registered DoubleWord.
// 0x0885F43C is an 8-byte entry point: `j 0x0885F430` with `lw a0, 0(a0)` in the delay slot. tools.disasm prints the four
// instructions that follow it as part of its body because the function table has no entry for them; they belong to the next
// function (0x0885F444 onwards), and 0x0885F430 is a different function that the jump re-enters.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_170_p5 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// The session/global the two 0x089338xx getters read their object from (a pointer word in .data).
constexpr u32 kSession = 0x08CF2968u;

// 0x0886006C / 0x088E46DC / 0x088E4704: `lw a0, 0(a0); lw v0, 0(a0); lw t9, slot(v0); jr t9` — the virtual at `slot` of the
// vtable `*(*a0)`, called with the object as a0; v0 is the vtable word at the jump, t9 the target.
void deref_virtual_tail(Runtime &rt, AllegrexContext &ctx, u32 slot) {
    const u32 object = word(rt, ctx.gpr[4]);
    const u32 vtable = word(rt, object);
    const u32 target = word(rt, vtable + slot);
    ctx.gpr[2] = vtable;
    ctx.gpr[25] = target;
    tail_call(ctx, target, {object});
}

// 0x088E43A8 / 0x088E444C: the same dispatch through slot of the vtable, but the asm keeps the vtable in v1 and the target
// in v0 (`lw v1, 0(a0); lw v0, slot(v1); addu t9, v0, zero`); `mask_second_argument` is the `andi a1, a1, 0xFF` of the first.
void virtual_tail_keeping_vtable(Runtime &rt, AllegrexContext &ctx, u32 slot, bool mask_second_argument) {
    const u32 object = word(rt, ctx.gpr[4]);
    const u32 vtable = word(rt, object);
    const u32 target = word(rt, vtable + slot);
    ctx.gpr[3] = vtable;
    ctx.gpr[2] = target;
    ctx.gpr[25] = target;
    tail_call(ctx, target, {object, mask_second_argument ? (ctx.gpr[5] & 0xFFu) : ctx.gpr[5]});
}

// 0x08C78724 and the four 0x08C798xx / 0x08C79Exx twins: `lw v0, 0(a0); lw v0, -0xC(v0); addu a0, a0, v0` — a virtual-base
// adjustment, this += the offset at *(*(this) - 0xC), then the tail call; v0 keeps the offset.
void adjust_and_jump(Runtime &rt, AllegrexContext &ctx, u32 target) {
    const u32 self = ctx.gpr[4];
    const u32 offset = word(rt, word(rt, self) - 0xCu);
    ctx.gpr[2] = offset;
    tail_call(ctx, target, {self + offset});
}

// 0x08C76264: v0 = *(a0) (the data pointer of the holder), a1 = a1 - v0 (the position inside the data), a2 = a2 - a1;
// then 0x08C75FF8(a0, position, count, a3, t0).
void relative_tail(Runtime &rt, AllegrexContext &ctx, u32 target) {
    const u32 data = word(rt, ctx.gpr[4]);
    const u32 position = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    ctx.gpr[2] = data;
    tail_call(ctx, target, {ctx.gpr[4], position - data, count - position, ctx.gpr[7], ctx.gpr[8]});
}

// 0x08C76214 / 0x08C76228 / 0x08C7623C / 0x08C76250: the same, and t0 = t0 - a3 (the source length relative to the source
// object's own base), so the tail call gets five arguments.
void relative_tail_with_length(Runtime &rt, AllegrexContext &ctx, u32 target) {
    const u32 data = word(rt, ctx.gpr[4]);
    const u32 position = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    const u32 source = ctx.gpr[7];
    const u32 source_length = ctx.gpr[8];
    ctx.gpr[2] = data;
    tail_call(ctx, target, {ctx.gpr[4], position - data, count - position, source, source_length - source});
}

// 0x08C7506C: like 0x08C76264 but the fifth argument is the signed byte of t0 (`seb t0, t0`), not a subtraction.
void relative_tail_with_signed_length(Runtime &rt, AllegrexContext &ctx, u32 target) {
    const u32 data = word(rt, ctx.gpr[4]);
    const u32 position = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    const s32 length = static_cast<std::int8_t>(ctx.gpr[8] & 0xFFu);
    ctx.gpr[2] = data;
    tail_call(ctx, target, {ctx.gpr[4], position - data, count - position, ctx.gpr[7], static_cast<u32>(length)});
}

// 0x08ACFFC4 / 0x08AD414C: the vtable word (a `lui`/`addiu` pair) goes to *(a0) in the delay slot of the jump to the base
// destructor, which is entered with the object untouched. v0 stays the constant.
void store_vtable_then_jump(Runtime &rt, AllegrexContext &ctx, u32 vtable, u32 target) {
    put(rt, ctx.gpr[4], vtable);
    ctx.gpr[2] = vtable;
    tail_call(ctx, target, {ctx.gpr[4]});
}

// 0x08C78738: `addiu a0, a0, -8`, then 0x08C78744(a0 - 8) — a second-base adjustment with nothing loaded (the offset
// member at -0xC of the first base is not read here). v0 is not written.

// 0x088A5CC0 (a0 = a holder): v0 = *a0; a0 = *(v0 + 0x4C8) + 0x690; tail call 0x08944AAC(a0).
void func_088A5CC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = word(rt, ctx.gpr[4]);
    ctx.gpr[2] = holder;
    tail_call(ctx, 0x08944AACu, {word(rt, holder + 0x4C8u) + 0x690u});
}

// 0x08A1C1E0: drops a0 and shifts the arguments down — 0x08B2D61C(a1, a2, a3). Nothing is read or written.

// 0x08ACFFC4: v0 = 0x08CD6B88 (its vtable) is stored at *a0, then the base destructor 0x08AC0194 runs on the object.

// 0x08AD414C: the same shape with vtable 0x08CD6DA8 and base destructor 0x08AD4430.
void func_08AD414C(Runtime &rt, AllegrexContext &ctx) { store_vtable_then_jump(rt, ctx, 0x08CD6DA8u, 0x08AD4430u); }

// 0x08C76264: the replace of count bytes at a1 (an address inside the data of the holder a0) with t0 bytes of a3.
void func_08C76264(Runtime &rt, AllegrexContext &ctx) { relative_tail(rt, ctx, 0x08C75FF8u); }

// 0x0885EA48 (a0 = a holder): v0 = *a0; a0 = *(v0 + 0x5AC); a2 = a3 = -1; tail call 0x088DA2F4(object, a1, -1, -1).

// 0x0885F43C (a0 = a holder): re-enters 0x0885F430 with a0 = *a0 (an 8-byte entry, see the header).

// 0x0886006C (a0 = a holder): the virtual at slot 0x20 of the object's vtable, called with the object.

// 0x088E46DC: the same dispatch through slot 0x80.

// 0x088E4704: the same dispatch through slot 0x88.

// 0x0893389C: v0 = the word at +0xC0 and v1 = the word at +0xC4 of the object the global pointer 0x08CF2968 holds.

// 0x089338B0: the same pair, at +0xC8 and +0xCC.
void func_089338B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 session = word(rt, kSession);
    ctx.gpr[2] = word(rt, session + 0xC8u);
    ctx.gpr[3] = word(rt, session + 0xCCu);
}

// 0x08B1C3E4 (a0, a1): 0x08B1C590(0x08D68A50, a1, a0, a1) — the constant goes to a0, a2 takes the original a0 and a3 the
// original a1.

// 0x08B1C47C: 0x08B1C590(0x08D68A70, a1, -5, -1) — only the first argument is built here.
void func_08B1C47C(Runtime &, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B1C590u, {0x08D68A70u, ctx.gpr[5], 0xFFFFFFFBu, 0xFFFFFFFFu});
}
// func_08B1C47C with other constants:
void func_08AB9610(Runtime &, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B1C820u, {0x08CFF9F0u, ctx.gpr[5], 0xFFFFFFFFu, 0xFFFFFFFFu});
}

// 0x08C7506C: the replace with a signed-byte source length (see relative_tail_with_signed_length), through 0x08C74FAC.
void func_08C7506C(Runtime &rt, AllegrexContext &ctx) { relative_tail_with_signed_length(rt, ctx, 0x08C74FACu); }

// 0x08C76214: the five-argument replace through 0x08C75FF8.

// 0x08C76228: an identical body to 0x08C76214.

// 0x08C7623C: an identical body to 0x08C76214.
void func_08C7623C(Runtime &rt, AllegrexContext &ctx) { relative_tail_with_length(rt, ctx, 0x08C75FF8u); }

// 0x08C76250: an identical body to 0x08C76214.

// 0x08C78724 (a0 = an object of a virtual base): tail call 0x08C78744(this + *(*(this) - 0xC)).
void func_08C78724(Runtime &rt, AllegrexContext &ctx) { adjust_and_jump(rt, ctx, 0x08C78744u); }

// 0x08C79814: the same adjustment, tail call 0x08C79828.
void func_08C79814(Runtime &rt, AllegrexContext &ctx) { adjust_and_jump(rt, ctx, 0x08C79828u); }

// 0x08C798E8: the same adjustment, tail call 0x08C798FC.

// 0x08C79EC4: the same adjustment, tail call 0x08C79ED8.
void func_08C79EC4(Runtime &rt, AllegrexContext &ctx) { adjust_and_jump(rt, ctx, 0x08C79ED8u); }

// 0x08C79F90: the same adjustment, tail call 0x08C79FA4.

// 0x088E43A8 (a0 = a holder, a1 = a value): the virtual at slot 0x18 with a0 = the object and a1 truncated to a byte.

// 0x088E444C: the same dispatch through slot 0x20, a1 untouched.

// 0x0892A58C (a0 = a destination record, a1 = a source record): the halfword at a1 + 0 goes to a0 + 0, then
// 0x0892A454(a0 + 4, *(a1 + 4)); v0 is the original a0 and v1 the halfword.

// 0x08ACC8C0 (a0 = a holder, a1 = a word, a2 = another): 0x08ACC704(*a0, 0, a1, a2, 0) — a1 is the mode, cleared.
void func_08ACC8C0(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08ACC704u, {word(rt, ctx.gpr[4]), 0u, ctx.gpr[5], ctx.gpr[6], 0u});
}

// 0x08ACC8D8: 0x08ACC704(*a0, 1, a1, 0, a2) — the same call with the mode set and the fourth argument cleared.
void func_08ACC8D8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08ACC704u, {word(rt, ctx.gpr[4]), 1u, ctx.gpr[5], 0u, ctx.gpr[6]});
}

} // namespace
} // namespace new_batch_main_170_p5
} // namespace gt::game

#define NEW_MAIN170(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_170_p5::name, gt::ReturnKind::kind)
NEW_MAIN170(0x088A5CC0u, func_088A5CC0, Word);
NEW_MAIN170(0x089338B0u, func_089338B0, DoubleWord);
NEW_MAIN170(0x08ACC8C0u, func_08ACC8C0, Word);
NEW_MAIN170(0x08ACC8D8u, func_08ACC8D8, Word);
NEW_MAIN170(0x08AD414Cu, func_08AD414C, Word);
NEW_MAIN170(0x08B1C47Cu, func_08B1C47C, Word);
NEW_MAIN170(0x08AB9610u, func_08AB9610, Word);
NEW_MAIN170(0x08C7506Cu, func_08C7506C, Word);
NEW_MAIN170(0x08C7623Cu, func_08C7623C, Word);
NEW_MAIN170(0x08C76264u, func_08C76264, Word);
NEW_MAIN170(0x08C78724u, func_08C78724, Word);
NEW_MAIN170(0x08C79814u, func_08C79814, Word);
NEW_MAIN170(0x08C79EC4u, func_08C79EC4, Word);
