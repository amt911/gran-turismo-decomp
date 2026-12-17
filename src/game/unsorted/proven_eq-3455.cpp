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
namespace new_batch_main_3455 {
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

void func_08996438(Runtime &rt, AllegrexContext &ctx) { find_check_apply(rt, ctx, 0x08995C78u); }

} // namespace new_batch_main_3455
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3455::name, gt::ReturnKind::kind)
NEWM(0x08996438u, func_08996438, Word);
