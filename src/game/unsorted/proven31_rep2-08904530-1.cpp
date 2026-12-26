// Main-session batch 3590: functions no route reaches, structured C from tools.disasm, to be verified by proof
// (tools.equiv). Memory accesses keep the original's order: the pointers may alias the stack locals.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3590_p31 {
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
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, std::initializer_list<float>{});
    ctx.gpr[2] = result.v0;
    ctx.fpr[0] = result.f0;
    return result.f0;
}
void copy_word(Runtime &rt, u32 to, u32 from) { put(rt, to, word(rt, from)); }

// A call whose v1 and f0 reach func_08904530's own exits (nothing after the call writes them).
u32 call_keeping_results(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, std::initializer_list<float>{});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// Fills four 4-float corner values (sp+0..0x3F) by bilinear interpolation of four source corners over the rectangle
// `rect` divided by the widget's size, when the widget's kind is 4; then draws through the target's vtable +0x10C.

} // namespace
} // namespace new_batch_main_3590_p31
} // namespace gt::game

#define NEW3590(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3590_p31::name, gt::ReturnKind::kind)
