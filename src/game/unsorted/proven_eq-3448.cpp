// New batch main-session 3448 (for the equivalence proof). Twenty 16-instruction shapes, structured C from tools.disasm.
// Each one: a frame of 0x10, one call to a guest helper with (a0, 0x08CF6ED8) whose result is dropped, then a tail call of
// the next function with (a0, a1). s0/s1 hold a1/a0 across the call and are restored, so they are not touched here.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3448 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The shared shape: the first call gets (self, 0x08CF6ED8) and its v0 is kept for the exit; then `tail` runs with (self, other).
void call_then_tail(Runtime &rt, AllegrexContext &ctx, u32 first_call, u32 tail) {
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, first_call, {self, 0x08CF6ED8u});
    }
    tail_call(ctx, tail, {self, other});
}

// 0x089ED234: call 0x08993BF4(a0, 0x08CF6ED8); tail 0x089ED128(a0, a1).
void func_089ED234(Runtime &rt, AllegrexContext &ctx) { call_then_tail(rt, ctx, 0x08993BF4u, 0x089ED128u); }
// 0x08A08268: call 0x08969190(a0, 0x08CF6ED8); tail 0x08A0817C(a0, a1).
void func_08A08268(Runtime &rt, AllegrexContext &ctx) { call_then_tail(rt, ctx, 0x08969190u, 0x08A0817Cu); }
// 0x089C3A94: call 0x08965854(a0, 0x08CF6ED8); tail 0x089C3928(a0, a1).
void func_089C3A94(Runtime &rt, AllegrexContext &ctx) { call_then_tail(rt, ctx, 0x08965854u, 0x089C3928u); }
// 0x08A8C298: call 0x08A76AB4(a0, 0x08CF6ED8); tail 0x08A8C1EC(a0, a1).
void func_08A8C298(Runtime &rt, AllegrexContext &ctx) { call_then_tail(rt, ctx, 0x08A76AB4u, 0x08A8C1ECu); }
// 0x08AB62AC: call 0x08A70EC8(a0, 0x08CF6ED8); tail 0x08AB6130(a0, a1).
void func_08AB62AC(Runtime &rt, AllegrexContext &ctx) { call_then_tail(rt, ctx, 0x08A70EC8u, 0x08AB6130u); }
// 0x0899BAC4: call 0x08973D98(a0, 0x08CF6ED8); tail 0x0899B9D8(a0, a1).
void func_0899BAC4(Runtime &rt, AllegrexContext &ctx) { call_then_tail(rt, ctx, 0x08973D98u, 0x0899B9D8u); }
// 0x08A59318: call 0x08A52AB0(a0, 0x08CF6ED8); tail 0x08A5926C(a0, a1).
void func_08A59318(Runtime &rt, AllegrexContext &ctx) { call_then_tail(rt, ctx, 0x08A52AB0u, 0x08A5926Cu); }
// 0x08A39B30: call 0x08A76AB4(a0, 0x08CF6ED8); tail 0x08A39A44(a0, a1).
void func_08A39B30(Runtime &rt, AllegrexContext &ctx) { call_then_tail(rt, ctx, 0x08A76AB4u, 0x08A39A44u); }
// 0x089D8B38: call 0x08A0FD20(a0, 0x08CF6ED8); tail 0x089D8A8C(a0, a1).
void func_089D8B38(Runtime &rt, AllegrexContext &ctx) { call_then_tail(rt, ctx, 0x08A0FD20u, 0x089D8A8Cu); }
// 0x08A52350: call 0x08A52AB0(a0, 0x08CF6ED8); tail 0x08A52264(a0, a1).
void func_08A52350(Runtime &rt, AllegrexContext &ctx) { call_then_tail(rt, ctx, 0x08A52AB0u, 0x08A52264u); }
// 0x08A70378: call 0x08A76AB4(a0, 0x08CF6ED8); tail 0x08A7028C(a0, a1).
void func_08A70378(Runtime &rt, AllegrexContext &ctx) { call_then_tail(rt, ctx, 0x08A76AB4u, 0x08A7028Cu); }
// 0x089D8B78: call 0x08A0FD20(a0, 0x08CF6ED8); tail 0x089D8A8C(a0, a1).
void func_089D8B78(Runtime &rt, AllegrexContext &ctx) { call_then_tail(rt, ctx, 0x08A0FD20u, 0x089D8A8Cu); }
// 0x08A58B78: call 0x08A52AB0(a0, 0x08CF6ED8); tail 0x08A58A8C(a0, a1).
void func_08A58B78(Runtime &rt, AllegrexContext &ctx) { call_then_tail(rt, ctx, 0x08A52AB0u, 0x08A58A8Cu); }
// 0x0897DBDC: call 0x08A76AB4(a0, 0x08CF6ED8); tail 0x0897DAA4(a0, a1).
void func_0897DBDC(Runtime &rt, AllegrexContext &ctx) { call_then_tail(rt, ctx, 0x08A76AB4u, 0x0897DAA4u); }
// 0x08835C18: call 0x08A76AB4(a0, 0x08CF6ED8); tail 0x08835B2C(a0, a1).
void func_08835C18(Runtime &rt, AllegrexContext &ctx) { call_then_tail(rt, ctx, 0x08A76AB4u, 0x08835B2Cu); }
// 0x089FFC3C: call 0x08A0FD20(a0, 0x08CF6ED8); tail 0x089FF4A0(a0, a1).
void func_089FFC3C(Runtime &rt, AllegrexContext &ctx) { call_then_tail(rt, ctx, 0x08A0FD20u, 0x089FF4A0u); }
// 0x089FDC4C: call 0x08A76AB4(a0, 0x08CF6ED8); tail 0x089FDAD0(a0, a1).
void func_089FDC4C(Runtime &rt, AllegrexContext &ctx) { call_then_tail(rt, ctx, 0x08A76AB4u, 0x089FDAD0u); }
// 0x08838FFC: call 0x08A76AB4(a0, 0x08CF6ED8); tail 0x08838F10(a0, a1).
void func_08838FFC(Runtime &rt, AllegrexContext &ctx) { call_then_tail(rt, ctx, 0x08A76AB4u, 0x08838F10u); }
// 0x08AABCCC: call 0x08A52AB0(a0, 0x08CF6ED8); tail 0x08AABBE0(a0, a1).
void func_08AABCCC(Runtime &rt, AllegrexContext &ctx) { call_then_tail(rt, ctx, 0x08A52AB0u, 0x08AABBE0u); }
// 0x08A0BD2C: call 0x08965854(a0, 0x08CF6ED8); tail 0x08A0BB58(a0, a1).
void func_08A0BD2C(Runtime &rt, AllegrexContext &ctx) { call_then_tail(rt, ctx, 0x08965854u, 0x08A0BB58u); }

} // namespace
} // namespace new_batch_main_3448
} // namespace gt::game

#define NEW(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3448::name, gt::ReturnKind::kind)
NEW(0x089ED234u, func_089ED234, Word);
NEW(0x08A08268u, func_08A08268, Word);
NEW(0x089C3A94u, func_089C3A94, Word);
NEW(0x08A8C298u, func_08A8C298, Word);
NEW(0x08AB62ACu, func_08AB62AC, Word);
NEW(0x0899BAC4u, func_0899BAC4, Word);
NEW(0x08A59318u, func_08A59318, Word);
NEW(0x08A39B30u, func_08A39B30, Word);
NEW(0x089D8B38u, func_089D8B38, Word);
NEW(0x08A52350u, func_08A52350, Word);
NEW(0x08A70378u, func_08A70378, Word);
NEW(0x089D8B78u, func_089D8B78, Word);
NEW(0x08A58B78u, func_08A58B78, Word);
NEW(0x0897DBDCu, func_0897DBDC, Word);
NEW(0x08835C18u, func_08835C18, Word);
NEW(0x089FFC3Cu, func_089FFC3C, Word);
NEW(0x089FDC4Cu, func_089FDC4C, Word);
NEW(0x08838FFCu, func_08838FFC, Word);
NEW(0x08AABCCCu, func_08AABCCC, Word);
NEW(0x08A0BD2Cu, func_08A0BD2C, Word);
