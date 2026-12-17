// New batch main-3452 (draft for the equivalence proof, tools.equiv). Phase A functions, structured C from tools.disasm.
// Every body keeps the original's calls (targets, argument registers, order), its memory writes and its v0 on every exit.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3452 {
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
void func_08A8522C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = 0x08CBEA58u;
        put(rt, self, 0x08CBEA58u);
        const u32 member = word(rt, self + 0x14u);
        if (member != 0u) {
            call_indirect(rt, ctx, word(rt, word(rt, member) + 4u), {member});
        }
    }
    tail_call(ctx, 0x08A780B0u, {self});
}

// 0x08A66D6C (a0 = object): byte +4 = 0x24, *object = 0x08CD2E30, the word at +4 keeps only its low byte; calls 0x08A75D04(object + 8),
// then word +0x14 = 0. v0 = the call's result.
void func_08A66D6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 result;
    {
        GuestFrame frame(ctx, 0x10u);
        rt.memory().store8(self + 4u, 0x24u);
        const u32 flags = static_cast<std::uint8_t>(word(rt, self + 4u));  // ins: keeps the low byte, clears bits 8..31
        put(rt, self, 0x08CD2E30u);
        put(rt, self + 4u, flags);
        result = call(rt, ctx, 0x08A75D04u, {self + 8u});
        put(rt, self + 0x14u, 0u);
    }
    ctx.gpr[2] = result;
}

// 0x08938260 (a0, a1, a2): a3 = the result of 0x08B35F60(a1); tail call 0x08938088(a0, a1, a2, a3).
void func_08938260(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    u32 result;
    {
        GuestFrame frame(ctx, 0x10u);
        result = call(rt, ctx, 0x08B35F60u, {second});
    }
    tail_call(ctx, 0x08938088u, {self, second, third, result});
}

// 0x08B10C24 (a0 = object, a1): 0x08B34888(object + 0x14); 0x08B10A7C(object, a1); tail call 0x08B34B24(object + 0x14).
void func_08B10C24(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    const u32 member = self + 0x14u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B34888u, {member});
        call(rt, ctx, 0x08B10A7C, {self, value});
    }
    tail_call(ctx, 0x08B34B24u, {member});
}

// 0x08A13E20 (a0 = object): block = 0x08A5BC20(0x7C0, 4); second = 0x08A12C54(block); the word `second` is stored at the frame's
// bottom and 0x089C15F4(object, sp) returns v0.

// 0x08935044 (a0 = object): 0x08934F78(*object, *(object + 4)); then copies the table at 0x08CF2968's words +0xC0..+0xCC into
// object +0x58..+0x64; tail call 0x0893388C(word +0xC8, word +0xCC, table).
void func_08935044(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 table;
    u32 first;
    u32 second;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08934F78u, {word(rt, self), word(rt, self + 4u)});
        table = word(rt, 0x08CF2968u);
        ctx.gpr[2] = word(rt, table + 0xC0u);
        ctx.gpr[3] = word(rt, table + 0xC4u);
        put(rt, self + 0x58u, ctx.gpr[2]);
        put(rt, self + 0x5Cu, ctx.gpr[3]);
        first = word(rt, table + 0xC8u);
        second = word(rt, table + 0xCCu);
        put(rt, self + 0x60u, first);
        put(rt, self + 0x64u, second);
    }
    tail_call(ctx, 0x0893388Cu, {first, second, table});
}

// 0x088E494C (a0 = object): v0 = 1 when the virtual at +0x34 answers nonzero and the byte at +0x525 of the word at object is nonzero;
// otherwise 0.
void func_088E494C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = word(rt, self);
        const u32 answer = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x34u), {object});
        if (answer != 0u && rt.memory().load8(word(rt, self) + 0x525u) != 0u) result = 1u;
    }
    ctx.gpr[4] = result;
    ctx.gpr[2] = result;
}

// 0x089BFD4C (a0 = object): *object = 0x08CCA568, +0x38 = 0x08CCA7A8; calls 0x08B28DC4(object + 0x2B0), 0x08A5B9EC(object + 0x264),
// 0x08A19DD4(object + 0x22C); tail call 0x089E2430(object).

// 0x0886A7B0 (a0 = object): sub = object + 0x4238; 0x0886BFC0(sub); word +0x4240 = 0x08CBF6E8; 0x0886D88C(sub); 0x08B28DC4(object + 0x4210);
// tail call 0x08875138(object + 8).

// 0x08B0D120 (no arguments): walks the list at 0x08D7734C; each item's virtual at +0x3C must answer nonzero for every item; v0 = 1 when
// all answer nonzero (or the list is empty), else the first 0 answer.

// 0x08B0D414 (no arguments): the same walk as 0x08B0D120 over the list at 0x08D7734C, with the virtual at +0x1C.

// 0x08A75AE0 (a0 = object): 0x08C24F04(word +0, word +4, sp); begin = word +0; end = word +8; when begin != 0, 0x08A5BC54(begin,
// (end - begin) rounded down to 4 (arithmetic shifts), 4). v0 = begin unless that call runs.

} // namespace
} // namespace new_batch_main_3452
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3452::name, gt::ReturnKind::kind)
NEWM(0x08A8522Cu, func_08A8522C, Word);
NEWM(0x08A66D6Cu, func_08A66D6C, Word);
NEWM(0x08938260u, func_08938260, Word);
NEWM(0x08B10C24u, func_08B10C24, Word);
NEWM(0x08935044u, func_08935044, Word);
NEWM(0x088E494Cu, func_088E494C, Word);
