// New batch main-3454 (draft for the formal equivalence proof, tools.equiv). Phase A functions, structured C from tools.disasm.
// Three shapes:
//  - 3 functions (frame 0x20): five calls through the frame; the first two write the stack pair (sp, sp+4) that the rest read;
//    v0 is the last call's result.
//  - 16 functions (frame 0x10): s0 = *a1; zero gives 0; finder(a0..a3) gives t; the check of (s0, t) gives 0 or 1; on 1 the
//    apply call gets a0 and *a1 and the answer is 1.
//  - 1 function (frame 0x10): index = call(a0..a3); the entry is a0 + index * 16; index 0xFF gives 0; otherwise the entry's +0xC
//    word is set to a2, a worker runs and v0 is the entry's +8 word.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3454_p3 {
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

// Frame 0x20: the stack pair (sp, sp+4) is filled by the first two callees and read by the others. Arguments are the a0..a3
// registers as the asm holds them at each call; v0 is the last call's result.
void stack_pair_chain(Runtime &rt, AllegrexContext &ctx, u32 first, u32 second) {
    GuestFrame frame(ctx, 0x20u);
    const u32 a0 = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    const u32 sp = ctx.gpr[29];
    const u32 pair = sp + 4u;
    call(rt, ctx, first, {sp, a1, a2, a3});
    call(rt, ctx, second, {pair, sp, a2, a3});
    call(rt, ctx, 0x08A7C5C8u, {a0, pair, a2, a3});
    call(rt, ctx, 0x08A5B9ECu, {pair, pair, a2, a3});
    call(rt, ctx, 0x08A69D68u, {sp, pair, a2, a3});
}

// Frame 0x10: s0 = *a1; 0 gives 0. t = finder(a0..a3); check(s0, t) == 0 gives 0. Else apply(a0, *a1, a2, a3) and the answer is 1.
void finder_check_apply(Runtime &rt, AllegrexContext &ctx, u32 finder) {
    GuestFrame frame(ctx, 0x10u);
    const u32 a0 = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    const u32 s0 = word(rt, a1);
    if (s0 == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 t = call(rt, ctx, finder, {a0, a1, a2, a3});
    if (call(rt, ctx, 0x08A76F20u, {s0, t, a2, a3}) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    call(rt, ctx, 0x08A5BAD8u, {a0, word(rt, a1), a2, a3});
    ctx.gpr[2] = 1u;
}

// Frame 0x10: index = worker(a0..a3); the entry is a0 + index * 16. Index 0xFF gives 0. Otherwise the entry's +0xC word is a2,
// the worker runs on (a0, a0 + 0x204, 3, index) and v0 is the entry's +8 word.
void indexed_entry(Runtime &rt, AllegrexContext &ctx, u32 worker) {
    GuestFrame frame(ctx, 0x10u);
    const u32 a0 = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    const u32 index = call(rt, ctx, worker, {a0, a1, a2, a3});
    const u32 entry = a0 + (index << 4);
    u32 result = 0u;
    if (index != 0xFFu) {
        put(rt, entry + 0xCu, a2);
        call(rt, ctx, 0x08B59B7Cu, {a0, a0 + 0x204u, 3u, index});
        result = word(rt, entry + 8u);
    }
    ctx.gpr[2] = result;
}

void func_08A7C910(Runtime &rt, AllegrexContext &ctx) { stack_pair_chain(rt, ctx, 0x08A69654u, 0x08A74A4Cu); }
void func_08A7C97C(Runtime &rt, AllegrexContext &ctx) { stack_pair_chain(rt, ctx, 0x08A69B3Cu, 0x08A74F00u); }
void func_08A7C9E8(Runtime &rt, AllegrexContext &ctx) { stack_pair_chain(rt, ctx, 0x08A69B3Cu, 0x08A74A4Cu); }

void func_089C2120(Runtime &rt, AllegrexContext &ctx) { finder_check_apply(rt, ctx, 0x089C16F4u); }
void func_08841934(Runtime &rt, AllegrexContext &ctx) { finder_check_apply(rt, ctx, 0x08841774u); }
void func_08A699A0(Runtime &rt, AllegrexContext &ctx) { finder_check_apply(rt, ctx, 0x08A69590u); }
void func_08A221A4(Runtime &rt, AllegrexContext &ctx) { finder_check_apply(rt, ctx, 0x08A21E34u); }
void func_08A5F9C0(Runtime &rt, AllegrexContext &ctx) { finder_check_apply(rt, ctx, 0x08A5F380u); }
void func_089D89E8(Runtime &rt, AllegrexContext &ctx) { finder_check_apply(rt, ctx, 0x089D8380u); }
void func_08A1C1F8(Runtime &rt, AllegrexContext &ctx) { finder_check_apply(rt, ctx, 0x08A1C0BCu); }
void func_08A87208(Runtime &rt, AllegrexContext &ctx) { finder_check_apply(rt, ctx, 0x08A86D8Cu); }
void func_08845A0C(Runtime &rt, AllegrexContext &ctx) { finder_check_apply(rt, ctx, 0x08845790u); }
void func_08A9BA28(Runtime &rt, AllegrexContext &ctx) { finder_check_apply(rt, ctx, 0x08A9B7A4u); }
void func_08A80A34(Runtime &rt, AllegrexContext &ctx) { finder_check_apply(rt, ctx, 0x08A803D4u); }
void func_089E5A44(Runtime &rt, AllegrexContext &ctx) { finder_check_apply(rt, ctx, 0x089E4D54u); }
void func_089F6A7C(Runtime &rt, AllegrexContext &ctx) { finder_check_apply(rt, ctx, 0x089F60F0u); }
void func_08A56ABC(Runtime &rt, AllegrexContext &ctx) { finder_check_apply(rt, ctx, 0x08A561A0u); }
void func_08A8A34C(Runtime &rt, AllegrexContext &ctx) { finder_check_apply(rt, ctx, 0x08A8A178u); }
void func_08A2A364(Runtime &rt, AllegrexContext &ctx) { finder_check_apply(rt, ctx, 0x08A2A14Cu); }

void func_08B5A204(Runtime &rt, AllegrexContext &ctx) { indexed_entry(rt, ctx, 0x08B5A018u); }

} // namespace
} // namespace new_batch_main_3454_p3
} // namespace gt::game

#define NEW3(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3454_p3::name, gt::ReturnKind::kind)
NEW3(0x08A7C910u, func_08A7C910, Word);
NEW3(0x089C2120u, func_089C2120, Word);
NEW3(0x08841934u, func_08841934, Word);
NEW3(0x08A7C97Cu, func_08A7C97C, Word);
NEW3(0x08A699A0u, func_08A699A0, Word);
NEW3(0x08A221A4u, func_08A221A4, Word);
NEW3(0x08A5F9C0u, func_08A5F9C0, Word);
NEW3(0x089D89E8u, func_089D89E8, Word);
NEW3(0x08A7C9E8u, func_08A7C9E8, Word);
NEW3(0x08A1C1F8u, func_08A1C1F8, Word);
NEW3(0x08B5A204u, func_08B5A204, Word);
NEW3(0x08A87208u, func_08A87208, Word);
NEW3(0x08845A0Cu, func_08845A0C, Word);
NEW3(0x08A9BA28u, func_08A9BA28, Word);
NEW3(0x08A80A34u, func_08A80A34, Word);
NEW3(0x089E5A44u, func_089E5A44, Word);
NEW3(0x089F6A7Cu, func_089F6A7C, Word);
NEW3(0x08A56ABCu, func_08A56ABC, Word);
NEW3(0x08A8A34Cu, func_08A8A34C, Word);
NEW3(0x08A2A364u, func_08A2A364, Word);
