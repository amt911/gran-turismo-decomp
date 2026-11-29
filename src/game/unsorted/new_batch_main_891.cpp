// New batch main-891 (base-constructor thunks and two vtable-store constructors). Structured C from tools.disasm.
// Every function here is 16 instructions: save the frame, run the base-class constructor with the class name at
// 0x08CF6ED8, pop the frame, and either tail-call the derived constructor body with the caller's own name argument
// or write the two vtable words and return. Draft only: nothing here is verified until the gate covers it.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_891 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using gt::GuestResult;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result;
}

// The base-ctor trampoline: `jal base_ctor` with a1 = the class name, s1 = this and s0 = the caller's a1 in the
// call's delay slot; after the call this frame is popped and the derived body runs as a tail call with the
// caller's own name argument. `class_name` is 0x08CF6ED8 everywhere except func_089D8B78, which passes a1 on.
void base_ctor_then_tail(Runtime &rt, AllegrexContext &ctx, u32 base_ctor, u32 tail, u32 class_name) {
    const u32 self = ctx.gpr[4];
    const u32 name = ctx.gpr[5];
    u32 result;
    {
        GuestFrame frame(ctx, 0x10u);
        result = call(rt, ctx, base_ctor, {self, class_name});
    }
    ctx.gpr[2] = result;
    tail_call(ctx, tail, {self, name});
}

void func_089A6B74(Runtime &rt, AllegrexContext &ctx) { base_ctor_then_tail(rt, ctx, 0x08A76AB4u, 0x089A6A88u, 0x08CF6ED8u); }
void func_089B390C(Runtime &rt, AllegrexContext &ctx) { base_ctor_then_tail(rt, ctx, 0x08A013D0u, 0x089B3744u, 0x08CF6ED8u); }
void func_089B4B84(Runtime &rt, AllegrexContext &ctx) { base_ctor_then_tail(rt, ctx, 0x089E119Cu, 0x089B4AD8u, 0x08CF6ED8u); }
void func_089B4BC4(Runtime &rt, AllegrexContext &ctx) { base_ctor_then_tail(rt, ctx, 0x089E119Cu, 0x089B4AD8u, 0x08CF6ED8u); }
void func_089B5558(Runtime &rt, AllegrexContext &ctx) { base_ctor_then_tail(rt, ctx, 0x089FFC94u, 0x089B544Cu, 0x08CF6ED8u); }
void func_089B96A0(Runtime &rt, AllegrexContext &ctx) { base_ctor_then_tail(rt, ctx, 0x089BAC44u, 0x089B95B4u, 0x08CF6ED8u); }
void func_089BB4C4(Runtime &rt, AllegrexContext &ctx) { base_ctor_then_tail(rt, ctx, 0x08A7C0D8u, 0x089BB2FCu, 0x08CF6ED8u); }
void func_089C2310(Runtime &rt, AllegrexContext &ctx) { base_ctor_then_tail(rt, ctx, 0x08A0FD20u, 0x089C218Cu, 0x08CF6ED8u); }
void func_089D5270(Runtime &rt, AllegrexContext &ctx) { base_ctor_then_tail(rt, ctx, 0x089D5E8Cu, 0x089D5184u, 0x08CF6ED8u); }
void func_089D5870(Runtime &rt, AllegrexContext &ctx) { base_ctor_then_tail(rt, ctx, 0x089D5E8Cu, 0x089D55E4u, 0x08CF6ED8u); }
void func_089D5E34(Runtime &rt, AllegrexContext &ctx) { base_ctor_then_tail(rt, ctx, 0x08965854u, 0x089D5D48u, 0x08CF6ED8u); }
// 0x089D8B78: no class-name constant — the base constructor and the tail call both get the caller's a1.
void func_089DB3F4(Runtime &rt, AllegrexContext &ctx) { base_ctor_then_tail(rt, ctx, 0x08969190u, 0x089DB308u, 0x08CF6ED8u); }
void func_089E1144(Runtime &rt, AllegrexContext &ctx) { base_ctor_then_tail(rt, ctx, 0x08A0815Cu, 0x089E1058u, 0x08CF6ED8u); }

// 0x089B9EE4 (a0 = this, a1 = name): 0x089FD978(this, name), then a1 is stored at +0x1C and the vtable at +0
// (v0 = that vtable); v1 stays the callee's.
void func_089B9EE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 name = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    call_result(rt, ctx, 0x089FD978u, {self, name});
    put(rt, self + 0x1Cu, name);
    ctx.gpr[2] = 0x08CBC990u;
    put(rt, self, 0x08CBC990u);
}

// 0x089B5008 (a0 = this, a1 kept for the callee): 0x089FF16C(this, a1); then v0 = the vtable 0x08CCAE88 stored
// at +0, v1 = 0x08CCB068 stored at +0x38, and the word at +0x9C is cleared.
void func_089B5008(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x089FF16Cu, {self, ctx.gpr[5]});
    ctx.gpr[2] = 0x08CCAE88u;
    ctx.gpr[3] = 0x08CCB068u;
    put(rt, self, 0x08CCAE88u);
    put(rt, self + 0x38u, 0x08CCB068u);
    put(rt, self + 0x9Cu, 0u);
}

// 0x089ECFE0 (a0 = this): a1 = 0, 0x08993DEC(this, 0); then the vtable 0x08CC8EA0 goes to +0x38 and 0x08CC8C48
// to +0, with v0 = 0x08CC8EA0 and v1 = 0x08CC8C48.
void func_089ECFE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[5] = 0u;
    call(rt, ctx, 0x08993DECu, {self, 0u});
    ctx.gpr[2] = 0x08CC8EA0u;
    ctx.gpr[3] = 0x08CC8C48u;
    put(rt, self + 0x38u, 0x08CC8EA0u);
    put(rt, self, 0x08CC8C48u);
}
} // namespace
} // namespace new_batch_main_891
} // namespace gt::game

#define NEW891(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_891::name, gt::ReturnKind::kind)
NEW891(0x089A6B74u, func_089A6B74, Word);
NEW891(0x089B390Cu, func_089B390C, Word);
NEW891(0x089B4B84u, func_089B4B84, Word);
NEW891(0x089B4BC4u, func_089B4BC4, Word);
NEW891(0x089B5008u, func_089B5008, Word);
NEW891(0x089B5558u, func_089B5558, Word);
NEW891(0x089B96A0u, func_089B96A0, Word);
NEW891(0x089B9EE4u, func_089B9EE4, Word);
NEW891(0x089BB4C4u, func_089BB4C4, Word);
NEW891(0x089C2310u, func_089C2310, Word);
NEW891(0x089D5270u, func_089D5270, Word);
NEW891(0x089D5870u, func_089D5870, Word);
NEW891(0x089D5E34u, func_089D5E34, Word);
NEW891(0x089DB3F4u, func_089DB3F4, Word);
NEW891(0x089E1144u, func_089E1144, Word);
NEW891(0x089ECFE0u, func_089ECFE0, Word);
