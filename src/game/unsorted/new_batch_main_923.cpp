// Main-session batch 923: functions re-drafted from old batches 3/4 (commits c187d234 / 7622c870) after they were
// skipped or mismatched in the gate. Structured C from `tools.disasm`; every exit path leaves v0 as the asm does.
// Before registering: run the four audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_923 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// ---- 0x088A627C: when the byte at *(this) + 0x4CC is set, clear it (the clear sits in the call's delay slot, so it
// happens before 0x088A5A0C runs) and call 0x088A5A0C(this); 0x088A61A4(this); then set the byte on the object *this
// reads afterwards. v0 = 1 on every path. ----

// ---- 0x0892A37C: *this = *(a1); 0x0892A1F4(this + 4, *(a1 + 4)); tail 0x0892A2C0(this + 0x10, *(a1 + 8)). The three
// source words are read before the call (the second one in its delay slot). ----

// ---- 0x08978574: number of links in the two rings at this + 0x18C and this + 0x184, added. Each iteration counts one
// link before testing it (the increment sits in the branch's delay slot), so a ring whose head points at itself counts
// zero. v0 = count(0x184 ring) + count(0x18C ring). ----

// ---- 0x089894E4: obj = this->+0x1E0 (a null one trips the assert at 0x08A5BB7C with 0x08CA39B4); tail
// 0x089CC7A8(obj, a1). ----

// ---- 0x089B1CC8: 0x089B1874(this, this + 0x30, a1, a2); tail 0x089AFA10(this, this + 0x30, this + 0x18). ----

// ---- 0x089B1FCC: 0x089B1874(this, this + 0x30, 0, a1); tail 0x089AFA10(this, this + 0x30, this + 0x18). ----

// ---- 0x089C6B90: vtable 0x08CCD190 stored at *this before the first call; 0x08AFB0F8(this + 0x188);
// 0x089AE074(this); tail 0x08A5BC54(this, 0x260, 4). ----

// ---- 0x08A13654: 0x08B34888(this + 0x10); this->+0x1F6 = a1 & 0xFF (stored between the two calls); tail
// 0x08B34B24(this + 0x10). ----
void func_08A13654(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 byte = ctx.gpr[5] & 0xFFu;
    const u32 block = self + 0x10u;
    call(rt, ctx, 0x08B34888u, {block});
    rt.memory().store8(self + 0x1F6u, static_cast<std::uint8_t>(byte));
    tail_call(ctx, 0x08B34B24u, {block});
}

// ---- 0x08A27460: value = 0x08B0DA60(this); 0x08A97A6C(&local, value) fills the guard the smart pointer needs; when
// this is not the local, 0x08A5BAD8(this, word(local)) assigns it; 0x08A5B9EC(&local) releases the guard. ----

// ---- 0x08A274A8: the same guard shape, getter 0x08B0D790 and converter 0x08A85B1C. ----

// ---- 0x08A274F0: the same guard shape, getter 0x08B0D510 and converter 0x08A85B1C. ----

// ---- 0x08A4C7B8: the same guard shape, getter 0x08B35444 and converter 0x08A5FA8C. ----

// ---- 0x08AA8F88: obj = this->+4 (a null one trips the assert at 0x08A5BB7C with 0x08CB30B0); tail
// 0x08C313AC(obj, a1). ----

// ---- 0x08AA90B8: the same member/assert shape, tail 0x08C3138C(obj, a1). ----
void func_08AA90B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 4u);
    const u32 arg = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB30B0u});
    }
    tail_call(ctx, 0x08C3138Cu, {object, arg});
}

// ---- 0x08AA93A8: the same shape, tail 0x08C31324(obj, a1). ----
void func_08AA93A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 4u);
    const u32 arg = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB30B0u});
    }
    tail_call(ctx, 0x08C31324u, {object, arg});
}

// ---- 0x08AA9438: the same shape, tail 0x08C24C48(obj, a1). ----
void func_08AA9438(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 4u);
    const u32 arg = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB30B0u});
    }
    tail_call(ctx, 0x08C24C48u, {object, arg});
}

// ---- 0x08AA95A0: the same shape, tail 0x08C312F4(obj, a1 & 0xFF). ----
void func_08AA95A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 4u);
    const u32 arg = ctx.gpr[5] & 0xFFu;
    {
        GuestFrame frame(ctx, 0x10u);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB30B0u});
    }
    tail_call(ctx, 0x08C312F4u, {object, arg});
}

// ---- 0x08ACB500: 0x08ACB4F8(this); when this->+4 exists, call its vtable word 0 with (object, *this) and clear both
// words. The null path leaves v0 = the first call's result, as the original's untouched v0. ----

// ---- 0x08ACC0F4: the same body with 0x08ACC0EC as the first call. ----

// ---- 0x08ACC5DC: 0x08B34888(this + 0x60); value = 0x08C7B180(this + 0x60); 0x08B34B24(this + 0x60);
// v0 = (value < 1) unsigned. ----

// ---- 0x08ACC6BC: the same body as 0x08ACB500 with 0x08ACC6B4 as the first call. ----

// ---- 0x08ACD4A8: 0x08B344E0(a1 + 0x84); a1->+0xE2 = 1 (in the second call's delay slot); 0x08B3457C(a1 + 0x84);
// tail 0x08B28C44(a1 + 0x58). ----

// ---- 0x08ACD86C: the same shape at +0x80 / +0xCA, tail 0x08B28C44(a1 + 0x54). ----

// ---- 0x08B094AC: clears 0x08D4744C (the clear sits in the branch delay slot, so it happens before the release) and
// then 0x08D47448, releasing each non-null object. v0 = 0x08B35254's result. ----

// ---- 0x08B2D2CC: r = 0x08C7A828(a0, 0x03416102, &tmp = 0, 4, 0, 0); when r < 0 the word at 0x08D68CF8 becomes 7;
// v0 = r. ----

// ---- 0x08B32598: a constructor in two steps — vtable 0x08CDA730 stored at *this in the first call's delay slot, the
// base at +0x18, then vtable 0x08CDA7A8 and a tail call with the object. ----

// ---- 0x08B33294: when the global 0x08D691D8's +8 word exists, flag +0xC (in the first call's delay slot), release it
// twice and clear the slot. The early path leaves v0 = the `lui` half of 0x08D691D8 (0x08D70000), as the original. ----

// ---- 0x08B590D0: resets the graphics library's state — 0x08C7AC48(0), then 0x08C7AC20(word(0x08D6CE00 + 0x34), 0) when
// that word exists, and the word is cleared; the early path leaves v0 = that word (zero). ----

// ---- 0x08B64188: releases every node of the global list 0x08CE1F30 (the payload word at +0 goes to 0x08C7AAB8, the
// next node is read at +4 after the call) and clears the head. With no node the original returns without touching v0. ----

// ---- 0x08C754BC (a0, a1, a2 = a holder of the container, a3 = a count, t0 = a limit): the container's size lives at
// word(a2)[-0xC]; when it is below the count the original reports through 0x08B5AEDC and does not return. Otherwise the
// tail call gets the container advanced by the count and min(limit, size - count) — the `movz` keeps t0 unless the
// limit is at least the remaining size. ----

} // namespace
} // namespace new_batch_main_923
} // namespace gt::game

#define NEWMAIN923(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_923::name, gt::ReturnKind::kind)
NEWMAIN923(0x08A13654u, func_08A13654, Word);
NEWMAIN923(0x08AA90B8u, func_08AA90B8, Word);
NEWMAIN923(0x08AA93A8u, func_08AA93A8, Word);
NEWMAIN923(0x08AA9438u, func_08AA9438, Word);
NEWMAIN923(0x08AA95A0u, func_08AA95A0, Word);
