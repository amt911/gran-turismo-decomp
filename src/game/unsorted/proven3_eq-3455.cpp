// New batch main-3455 (20 functions, one shape). Structured C from tools.disasm, for the formal proof (tools.equiv).
// Shape: slot = a1; object = *slot; if object == 0 return 0; found = find(a0, a1) (both as they came in);
// if check(object, found) == 0 return 0; apply(a0, *slot) (slot reloaded); return 1.
// find differs per function; check (func_08A76F20) and apply (func_08A5BAD8) are the same for all 20.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3455_p3 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

constexpr u32 kCheck = 0x08A76F20u;
constexpr u32 kApply = 0x08A5BAD8u;

void find_check_apply(Runtime &rt, AllegrexContext &ctx, u32 find) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 slot = ctx.gpr[5];
    const u32 object = word(rt, slot);
    if (object == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 found = call(rt, ctx, find, {self, slot});
    if (call(rt, ctx, kCheck, {object, found}) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    call(rt, ctx, kApply, {self, word(rt, slot)});
    ctx.gpr[2] = 1u;
}

} // namespace

void func_08A20B90(Runtime &rt, AllegrexContext &ctx) { find_check_apply(rt, ctx, 0x08A20820u); }
void func_089F23A0(Runtime &rt, AllegrexContext &ctx) { find_check_apply(rt, ctx, 0x089F1724u); }
void func_089A0BD0(Runtime &rt, AllegrexContext &ctx) { find_check_apply(rt, ctx, 0x089A06D8u); }
void func_088353E0(Runtime &rt, AllegrexContext &ctx) { find_check_apply(rt, ctx, 0x088350ACu); }
void func_089B4C04(Runtime &rt, AllegrexContext &ctx) { find_check_apply(rt, ctx, 0x089B4800u); }
void func_08A0FC08(Runtime &rt, AllegrexContext &ctx) { find_check_apply(rt, ctx, 0x08A0F048u); }
void func_089FF434(Runtime &rt, AllegrexContext &ctx) { find_check_apply(rt, ctx, 0x089FF134u); }
void func_089CAC88(Runtime &rt, AllegrexContext &ctx) { find_check_apply(rt, ctx, 0x089CA6CCu); }
void func_08A334CC(Runtime &rt, AllegrexContext &ctx) { find_check_apply(rt, ctx, 0x08A330D8u); }
void func_089D5CDC(Runtime &rt, AllegrexContext &ctx) { find_check_apply(rt, ctx, 0x089D5B6Cu); }
void func_0884D4E4(Runtime &rt, AllegrexContext &ctx) { find_check_apply(rt, ctx, 0x0884D3D0u); }
void func_089B9548(Runtime &rt, AllegrexContext &ctx) { find_check_apply(rt, ctx, 0x089B92B0u); }
void func_08A9855C(Runtime &rt, AllegrexContext &ctx) { find_check_apply(rt, ctx, 0x08A9833Cu); }
void func_08A1D58C(Runtime &rt, AllegrexContext &ctx) { find_check_apply(rt, ctx, 0x08A1CADCu); }
void func_08A70DB0(Runtime &rt, AllegrexContext &ctx) { find_check_apply(rt, ctx, 0x08A70C50u); }
void func_08A2E5F4(Runtime &rt, AllegrexContext &ctx) { find_check_apply(rt, ctx, 0x08A2DDACu); }
void func_08A5DE0C(Runtime &rt, AllegrexContext &ctx) { find_check_apply(rt, ctx, 0x08A5D718u); }
void func_08A0D6B8(Runtime &rt, AllegrexContext &ctx) { find_check_apply(rt, ctx, 0x08A0CF8Cu); }
void func_08A8AEF0(Runtime &rt, AllegrexContext &ctx) { find_check_apply(rt, ctx, 0x08A8A800u); }

} // namespace new_batch_main_3455_p3
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3455_p3::name, gt::ReturnKind::kind)
NEWM(0x08A20B90u, func_08A20B90, Word);
NEWM(0x089F23A0u, func_089F23A0, Word);
NEWM(0x089A0BD0u, func_089A0BD0, Word);
NEWM(0x088353E0u, func_088353E0, Word);
NEWM(0x089B4C04u, func_089B4C04, Word);
NEWM(0x08A0FC08u, func_08A0FC08, Word);
NEWM(0x089FF434u, func_089FF434, Word);
NEWM(0x089CAC88u, func_089CAC88, Word);
NEWM(0x08A334CCu, func_08A334CC, Word);
NEWM(0x089D5CDCu, func_089D5CDC, Word);
NEWM(0x0884D4E4u, func_0884D4E4, Word);
NEWM(0x089B9548u, func_089B9548, Word);
NEWM(0x08A9855Cu, func_08A9855C, Word);
NEWM(0x08A1D58Cu, func_08A1D58C, Word);
NEWM(0x08A70DB0u, func_08A70DB0, Word);
NEWM(0x08A2E5F4u, func_08A2E5F4, Word);
NEWM(0x08A5DE0Cu, func_08A5DE0C, Word);
NEWM(0x08A0D6B8u, func_08A0D6B8, Word);
NEWM(0x08A8AEF0u, func_08A8AEF0, Word);
