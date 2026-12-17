// New batch main-3452 (draft for the equivalence proof, tools.equiv). Phase A functions, structured C from tools.disasm.
// Every body keeps the original's calls (targets, argument registers, order), its memory writes and its v0 on every exit.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3452_p3 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// 0x08A8522C (a0 = object): *object = 0x08CBEA58; when the word at +0x14 (member) exists, calls its virtual at +4 with member; then tail
// call 0x08A780B0 with object. v0 is the vtable word when no call is made.

// 0x08A66D6C (a0 = object): byte +4 = 0x24, *object = 0x08CD2E30, the word at +4 keeps only its low byte; calls 0x08A75D04(object + 8),
// then word +0x14 = 0. v0 = the call's result.

// 0x08938260 (a0, a1, a2): a3 = the result of 0x08B35F60(a1); tail call 0x08938088(a0, a1, a2, a3).

// 0x08B10C24 (a0 = object, a1): 0x08B34888(object + 0x14); 0x08B10A7C(object, a1); tail call 0x08B34B24(object + 0x14).

// 0x08A13E20 (a0 = object): block = 0x08A5BC20(0x7C0, 4); second = 0x08A12C54(block); the word `second` is stored at the frame's
// bottom and 0x089C15F4(object, sp) returns v0.

// 0x08935044 (a0 = object): 0x08934F78(*object, *(object + 4)); then copies the table at 0x08CF2968's words +0xC0..+0xCC into
// object +0x58..+0x64; tail call 0x0893388C(word +0xC8, word +0xCC, table).

// 0x088E494C (a0 = object): v0 = 1 when the virtual at +0x34 answers nonzero and the byte at +0x525 of the word at object is nonzero;
// otherwise 0.

// 0x089BFD4C (a0 = object): *object = 0x08CCA568, +0x38 = 0x08CCA7A8; calls 0x08B28DC4(object + 0x2B0), 0x08A5B9EC(object + 0x264),
// 0x08A19DD4(object + 0x22C); tail call 0x089E2430(object).
void func_089BFD4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CCA568u);
        put(rt, self + 0x38u, 0x08CCA7A8u);
        call(rt, ctx, 0x08B28DC4u, {self + 0x2B0u});
        call(rt, ctx, 0x08A5B9ECu, {self + 0x264u});
        call(rt, ctx, 0x08A19DD4u, {self + 0x22Cu});
    }
    tail_call(ctx, 0x089E2430u, {self});
}

// 0x0886A7B0 (a0 = object): sub = object + 0x4238; 0x0886BFC0(sub); word +0x4240 = 0x08CBF6E8; 0x0886D88C(sub); 0x08B28DC4(object + 0x4210);
// tail call 0x08875138(object + 8).
void func_0886A7B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 sub = self + 0x4238u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x0886BFC0u, {sub});
        put(rt, self + 0x4240u, 0x08CBF6E8u);
        call(rt, ctx, 0x0886D88Cu, {sub});
        call(rt, ctx, 0x08B28DC4u, {self + 0x4210u});
    }
    tail_call(ctx, 0x08875138u, {self + 8u});
}

// 0x08B0D120 (no arguments): walks the list at 0x08D7734C; each item's virtual at +0x3C must answer nonzero for every item; v0 = 1 when
// all answer nonzero (or the list is empty), else the first 0 answer.

// 0x08B0D414 (no arguments): the same walk as 0x08B0D120 over the list at 0x08D7734C, with the virtual at +0x1C.

// 0x08A75AE0 (a0 = object): 0x08C24F04(word +0, word +4, sp); begin = word +0; end = word +8; when begin != 0, 0x08A5BC54(begin,
// (end - begin) rounded down to 4 (arithmetic shifts), 4). v0 = begin unless that call runs.
void func_08A75AE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 out = ctx.gpr[29];
        call(rt, ctx, 0x08C24F04u, {word(rt, self), word(rt, self + 4u), out});
        const u32 begin = word(rt, self);
        ctx.gpr[2] = begin;
        const u32 end = word(rt, self + 8u);
        const u32 size = static_cast<u32>(static_cast<s32>(end - begin) >> 2) << 2;
        if (begin != 0u) call(rt, ctx, 0x08A5BC54u, {begin, size, 4u});
    }
}

} // namespace
} // namespace new_batch_main_3452_p3
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3452_p3::name, gt::ReturnKind::kind)
NEWM(0x089BFD4Cu, func_089BFD4C, Word);
NEWM(0x0886A7B0u, func_0886A7B0, Word);
NEWM(0x08A75AE0u, func_08A75AE0, Word);
