// New batch 522 (main session): functions the gate could not run with useful inputs, restarted from their old drafts
// (c187d23, 7622c87) and re-read from `tools.disasm`. Shapes: assert-then-tail-call on a member, lock/call/unlock
// getters, "walk a global list and call a virtual per node" loops, the frame-guard singleton accessors, and the
// vtable-store-then-destroy constructors. No names: none has evidence. DRAFT ONLY: the gate has not run yet.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_522_p7 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; v0 afterwards holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// 0x0886BD00 (a0 = object, a1 = record): 0x0887D364(word(a0+4) + 0x88, word(a1) + 0x64), then a tail call of
// 0x08B1FC48 with the reloaded word(a0+4) and a1. v0 is the tail call's.

// 0x088A627C (a0 = object): when the byte at +0x4CC of the object word(a0) is set, clears it and calls 0x088A5A0C; then
// 0x088A61A4(object) and the byte is set again on the object word(a0) reads afterwards. v0 = 1.

// 0x0892A37C (a0 = target, a1 = source): *a0 = word(a1); 0x0892A1F4(a0 + 4, word(a1 + 4)); the word(a1 + 8) is read
// after that call and handed to the tail call 0x0892A2C0(a0 + 0x10, it).

// 0x08978574 (a0 = object): the number of links in the two rings at a0 + 0x18C and a0 + 0x184, added. v0 = the sum.

// 0x089894E4 (a0 = object, a1): the object at +0x1E0 is null-checked (assert 0x08CA39B4), then a tail call of
// 0x089CC7A8(object, a1).

// 0x089B1CC8 (a0 = object, a1, a2): 0x089B1874(object, object + 0x30, a1, a2); tail 0x089AFA10(object, object + 0x30,
// object + 0x18).

// 0x089B1FCC (a0 = object, a1): 0x089B1874(object, object + 0x30, 0, a1); the same tail call.

// 0x089C6B90 (a0 = object): vtable 0x08CCD190 stored at +0, 0x08AFB0F8(object + 0x188), 0x089AE074(object), then a tail
// call of 0x08A5BC54(object, 0x260, 4).

// 0x08A13654 (a0 = object, a1 = byte): lock object + 0x10, store a1 & 0xFF at +0x1F6, tail call the unlock
// 0x08B34B24(object + 0x10).

// 0x08AA95A0 (a0 = object, a1 = byte): the object at +4 is null-checked (assert 0x08CB30B0), then a tail call of
// 0x08C312F4(object, a1 & 0xFF).

// 0x08ACC0F4 (a0 = holder): 0x08ACC0EC(holder); when the object at +4 exists, its vtable[0] is called with
// (object, word(holder)) and both slots are cleared. v0 is the first call's when there is no object.

// 0x08ACC5DC (a0 = object): lock object + 0x60, 0x08C7B180 asks for a value, unlock; v0 = (value < 1).

// 0x08ACC6BC: byte-identical body to 0x08ACC0F4 with 0x08ACC6B4 in place of 0x08ACC0EC.
void func_08ACC6BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08ACC6B4u, {self});
    const u32 object = word(rt, self + 4u);
    if (object == 0u) return;
    const u32 target = word(rt, word(rt, object));
    call_indirect(rt, ctx, target, {object, word(rt, self)});
    put(rt, self, 0u);
    put(rt, self + 4u, 0u);
}

// 0x08ACD4A8 (a0 unused, a1 = object): lock a1 + 0x84, store the byte 1 at a1 + 0xE2, unlock, then a tail call of
// 0x08B28C44(a1 + 0x58).

// 0x08ACD86C: the same with the lock at a1 + 0x80, the byte at a1 + 0xCA and the tail argument a1 + 0x54.
void func_08ACD86C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 handle = object + 0x80u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B344E0u, {handle});
        rt.memory().store8(object + 0xCAu, 1u);
        call(rt, ctx, 0x08B3457Cu, {handle});
    }
    tail_call(ctx, 0x08B28C44u, {object + 0x54u});
}

// 0x08B094AC: releases the object in 0x08D4744C (its slot is cleared first) and the one in 0x08D47448, clearing both.
// v0 = the 0x08B35254 call's.
void func_08B094AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = word(rt, 0x08D4744Cu);
    GuestFrame frame(ctx, 0x10u);
    put(rt, 0x08D4744Cu, 0u);
    ctx.gpr[2] = 0x08D40000u;  // `lui` of the slots: kept when the release writes no v0
    if (first != 0u) call(rt, ctx, 0x08B1B99Cu, {first});
    ctx.gpr[2] = call(rt, ctx, 0x08B35254u, {word(rt, 0x08D47448u)});
    put(rt, 0x08D47448u, 0u);
}

// 0x08B2D2CC (a0): 0x08C7A828(a0, 0x03416102, &out = 0, 4, 0, 0); a negative answer sets the word at 0x08D68CF8 to 7.
// v0 = the call's result.

// 0x08B32598 (a0 = object): constructor — vtable 0x08CDA730, the base at 0x08B3252C, 0x08B31918(object + 0x18), vtable
// 0x08CDA7A8, then a tail call of 0x08B64654(object).

// 0x08B33294: when the word at 0x08D691D8 + 8 exists, flag +0xC, release it twice (the second call reads the slot
// again) and clear it. v0 = 0x00090000 on the empty path, the last call's result otherwise.

// 0x08B64188: releases word(node) for every node of the list 0x08CE1F30 (next at +4), then clears the head.
void func_08B64188(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 node = word(rt, 0x08CE1F30u);
    while (node != 0u) {
        call(rt, ctx, 0x08C7AAB8u, {word(rt, node)});
        node = word(rt, node + 4u);
    }
    put(rt, 0x08CE1F30u, 0u);
}

// 0x0880AE0C: the singleton accessor — 0x0880AD24 fills the frame guard, its word is the object (assert 0x08C98334),
// 0x0880AA94 acts on the word at +0xE8, 0x08A5B9EC releases the guard. v0 = the last call's.

// 0x08A3DA14: the same accessor with 0x08A3D8B0 / 0x08CAD8CC / 0x08A3D718 and the member at +0x14.

// 0x088B160C (a0 = object, a1 = value): the block {0x08CC3050, 5, a1} goes on the frame and is passed to the virtual
// at +0x30 of word(a0)'s vtable, with a1 = word(a0 + 4). v0 = the virtual's.

// 0x08A139E4 (a0 = object): lock object + 0x10, read the byte at +0x782, unlock; v0 = the byte.

// 0x08A35114 (a0 = object): 0x08A34E98(object, 0), 0x08A35088(object), then a tail call of 0x08A3A6FC with the word at
// +0x1C (read after both calls; a null one trips the assert 0x08CACEC8 first).

// 0x08ABA360: for every node of the list 0x08CFFA24 (next at +8), the virtual at +0x10 of the vtable of node[0] is called
// with that object in a0. v0 = the last call's.

// 0x08ABA3AC: the same over 0x08CFFA28 (next at +4) with the virtual at +0x14.

// 0x08ABCDE0: the same over 0x08D77190 (object at +4, next at +0) with the virtual at +8, then a tail call of 0x08ABB298.

// 0x08ACAC0C (a0 = object): 0x08ACA30C(object, frame, 0x40) fills a 0x40-byte block; when that did not fail it goes on to
// 0x08ACAA20(object, frame, object, 8, object + 0x220). v0 is the failed read's result on the early exit.

// 0x08ACBBA8 (a0 = object): lock object + 0xA8, 0x08C7B1E8 asks for a value, unlock; v0 = the negation of its sign bit.
void func_08ACBBA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = ctx.gpr[4] + 0xA8u;
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B34888u, {handle});
    const u32 value = call(rt, ctx, 0x08C7B1E8u, {handle});
    const u32 sign = value >> 31u;
    call(rt, ctx, 0x08B34B24u, {handle});
    ctx.gpr[2] = sign ^ 1u;
}

} // namespace
} // namespace new_batch_main_522_p7
} // namespace gt::game

#define NEW522(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_522_p7::name, gt::ReturnKind::kind)
NEW522(0x08ACBBA8u, func_08ACBBA8, Word);
NEW522(0x08ACC6BCu, func_08ACC6BC, Word);
NEW522(0x08ACD86Cu, func_08ACD86C, Word);
NEW522(0x08B094ACu, func_08B094AC, Word);
NEW522(0x08B64188u, func_08B64188, Word);
