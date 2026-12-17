// New batch main-3447 (draft for the equivalence proof). Phase A functions, structured C from tools.disasm.
// Shape of all 20 functions: a 16-instruction frame saves a0 (s1) and a1 (s0); the first call is F(a0, 0x08CF6ED8) with
// the constant in the lui/addiu pair; the frame is popped and the function tail-calls G(a0, a1) with the original arguments.
// v0 is the first call's result on the way out.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3447 {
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

// s0 and s1 as the caller had them; the epilogue restores both before the tail call.
struct SavedPair {
    AllegrexContext &ctx;
    u32 s0;
    u32 s1;
    explicit SavedPair(AllegrexContext &c) : ctx(c), s0(c.gpr[16]), s1(c.gpr[17]) {}
    ~SavedPair() {
        ctx.gpr[16] = s0;
        ctx.gpr[17] = s1;
    }
};

// v0 = F(a0, 0x08CF6ED8); then G(a0, a1) with the entry values of a0 and a1.
void call_then_tail_pair(Runtime &rt, AllegrexContext &ctx, u32 first_call, u32 tail) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    u32 result;
    {
        SavedPair saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = argument;
        ctx.gpr[17] = self;
        result = call(rt, ctx, first_call, {self, 0x08CF6ED8u});
    }
    ctx.gpr[2] = result;
    tail_call(ctx, tail, {self, argument});
}

void func_088588AC(Runtime &rt, AllegrexContext &ctx) { call_then_tail_pair(rt, ctx, 0x08A76AB4u, 0x08858784u); }
void func_088180BC(Runtime &rt, AllegrexContext &ctx) { call_then_tail_pair(rt, ctx, 0x08A76AB4u, 0x08817F20u); }
void func_0880D8BC(Runtime &rt, AllegrexContext &ctx) { call_then_tail_pair(rt, ctx, 0x08969190u, 0x0880D7B0u); }
void func_089898DC(Runtime &rt, AllegrexContext &ctx) { call_then_tail_pair(rt, ctx, 0x08969190u, 0x08989620u); }
void func_088448E4(Runtime &rt, AllegrexContext &ctx) { call_then_tail_pair(rt, ctx, 0x08A76AB4u, 0x0884473Cu); }
void func_088418F4(Runtime &rt, AllegrexContext &ctx) { call_then_tail_pair(rt, ctx, 0x08A76AB4u, 0x08841808u); }
void func_08974918(Runtime &rt, AllegrexContext &ctx) { call_then_tail_pair(rt, ctx, 0x089D8A60u, 0x0897482Cu); }
void func_08A8911C(Runtime &rt, AllegrexContext &ctx) { call_then_tail_pair(rt, ctx, 0x08A71E10u, 0x08A89030u); }
void func_08A81134(Runtime &rt, AllegrexContext &ctx) { call_then_tail_pair(rt, ctx, 0x08A76AB4u, 0x08A81048u); }
void func_089FE938(Runtime &rt, AllegrexContext &ctx) { call_then_tail_pair(rt, ctx, 0x08A0D868u, 0x089FE788u); }
void func_08A97960(Runtime &rt, AllegrexContext &ctx) { call_then_tail_pair(rt, ctx, 0x08A76AB4u, 0x08A977E4u); }
void func_08AB5968(Runtime &rt, AllegrexContext &ctx) { call_then_tail_pair(rt, ctx, 0x08A7026Cu, 0x08AB56F8u); }
void func_08A5A174(Runtime &rt, AllegrexContext &ctx) { call_then_tail_pair(rt, ctx, 0x08A52AB0u, 0x08A5A0C8u); }
void func_08A5F980(Runtime &rt, AllegrexContext &ctx) { call_then_tail_pair(rt, ctx, 0x08A76AB4u, 0x08A5F800u); }
void func_08AAC194(Runtime &rt, AllegrexContext &ctx) { call_then_tail_pair(rt, ctx, 0x08A52AB0u, 0x08AAC0A8u); }
void func_089C59E8(Runtime &rt, AllegrexContext &ctx) { call_then_tail_pair(rt, ctx, 0x08977ADCu, 0x089C593Cu); }
void func_08A3AA10(Runtime &rt, AllegrexContext &ctx) { call_then_tail_pair(rt, ctx, 0x08A76AB4u, 0x08A3A924u); }
void func_089BA224(Runtime &rt, AllegrexContext &ctx) { call_then_tail_pair(rt, ctx, 0x089FDAB0u, 0x089BA138u); }
void func_089D5230(Runtime &rt, AllegrexContext &ctx) { call_then_tail_pair(rt, ctx, 0x089D5E8Cu, 0x089D5184u); }
void func_08A55A30(Runtime &rt, AllegrexContext &ctx) { call_then_tail_pair(rt, ctx, 0x08A52AB0u, 0x08A55984u); }

}  // namespace
}  // namespace new_batch_main_3447
}  // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3447::name, gt::ReturnKind::kind)
NEWM(0x088588ACu, func_088588AC, Word);
NEWM(0x088180BCu, func_088180BC, Word);
NEWM(0x0880D8BCu, func_0880D8BC, Word);
NEWM(0x089898DCu, func_089898DC, Word);
NEWM(0x088448E4u, func_088448E4, Word);
NEWM(0x088418F4u, func_088418F4, Word);
NEWM(0x08974918u, func_08974918, Word);
NEWM(0x08A8911Cu, func_08A8911C, Word);
NEWM(0x08A81134u, func_08A81134, Word);
NEWM(0x089FE938u, func_089FE938, Word);
NEWM(0x08A97960u, func_08A97960, Word);
NEWM(0x08AB5968u, func_08AB5968, Word);
NEWM(0x08A5A174u, func_08A5A174, Word);
NEWM(0x08A5F980u, func_08A5F980, Word);
NEWM(0x08AAC194u, func_08AAC194, Word);
NEWM(0x089C59E8u, func_089C59E8, Word);
NEWM(0x08A3AA10u, func_08A3AA10, Word);
NEWM(0x089BA224u, func_089BA224, Word);
NEWM(0x089D5230u, func_089D5230, Word);
NEWM(0x08A55A30u, func_08A55A30, Word);
