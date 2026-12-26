// Main-session batch 1577: 30 functions of one shape, drafted from tools.disasm (no old draft existed for these addresses).
// Shape (all 30): record = *a1; if record == 0 return 0. found = probe(a0, a1); if func_08A76F20(record, found) == 0 return 0;
// otherwise func_08A5BAD8(a0, *a1) is called (result dropped) and the function returns 1. The asm ends with `j epilogue` whose
// delay slot sets v0 = 1, so it is a plain return here. The probe differs per address (first jal target).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1577 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The shared body. `probe` is the first callee; it gets the incoming a0 and a1 unchanged.
void probe_then_act(Runtime &rt, AllegrexContext &ctx, u32 probe) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    const u32 record = word(rt, arg);
    u32 result = 0u;
    if (record != 0u) {
        const u32 found = call(rt, ctx, probe, {self, arg});
        if (call(rt, ctx, 0x08A76F20u, {record, found}) != 0u) {
            call(rt, ctx, 0x08A5BAD8u, {self, word(rt, arg)});
            result = 1u;
        }
    }
    ctx.gpr[2] = result;
}

} // namespace
} // namespace new_batch_main_1577
} // namespace gt::game

#define NEW3(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1577::name, gt::ReturnKind::kind)
