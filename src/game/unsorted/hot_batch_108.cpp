// Hot batch 108: functions of 15-22 instructions the 11-route gate reaches, written by hand from `tools.disasm`; role
// words describe access shapes, none is a game name.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>

namespace gt::game {
namespace hot_batch_108 {
namespace {

using namespace gt::game::hot;

inline void take(psprecomp::AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the next instruction sees, and a callee that sets
// no v0 hands the previous one on to the code after it (the caller's own v0 is what call_guest starts the callee with).
inline GuestResult call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
inline std::uint32_t call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
inline void put8(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee does not take stays as the caller had it.
inline std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments);
}




// ---- functions ----





// A virtual call `object->slot(object, ...)`: the vtable read as `lw v1, 0(object); lw v0, slot(v1); jalr v0`.
std::uint32_t call_virtual_at(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object,
                              std::uint32_t slot, std::initializer_list<std::uint32_t> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments);
}

// func_08A87CD8 / func_08A449B8(this, a1): func_08A76AB4(this, 0x08CF6ED8), then func_08A87C28 / func_08A447A0(this, a1).
void prepare_then(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const std::uint32_t self = ctx.gpr[4], second = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call_set(rt, ctx, 0x08A76AB4u, {self, 0x08CF6ED8u});
    }
    tail_call(ctx, target, {self, second});
}
// The shape of func_0880F1A8 / func_0880F27C: a holder from func_0880F0C0(&h) (a null one reports through
// func_08A5BB7C(0x08C986F4)), a body on h->+0xE8, then func_08A5B9EC(&h) releases the holder.
std::uint32_t held_object(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t holder) {
    (void)call_set(rt, ctx, 0x0880F0C0u, {holder});
    const std::uint32_t object = word(rt, holder);
    ctx.gpr[4] = 0x08C986F4u;
    if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08C986F4u});
    return object;
}
}  // namespace
}  // namespace hot_batch_108
}  // namespace gt::game

#define HOT108(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_108::name, gt::ReturnKind::kind)

// HOT108REGS
// HOT108(0x088B13CCu, func_088B13CC, Word);  // batch 108: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT108(0x08918B48u, func_08918B48, Word);  // batch 108: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
// HOT108(0x088D2C30u, func_088D2C30, Word);  // batch 108: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
