// Hot batch 61: more functions with branches or loops that the four pad routes reach (call probe as in batches 57-60). As in
// batch 60, each function's comment lists the branches the compared cases of the fast gate do not take (found with
// `tools.decomp_gate coverage`); those were compared against the asm by hand, reading the branch TARGET (a value set in a
// delay slot is the result only if the target does not overwrite it). Their classes aren't known yet, so they keep their
// addresses as names. Written from the asm; the generated code was only a reading aid.

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>

namespace gt::game {
namespace hot_batch_61 {
namespace {

using namespace gt::game::hot;

constexpr std::uint32_t kAssignHolder = 0x08A61584u;  // (dest *holder, source *holder)
constexpr std::uint32_t kHolderDestroy = 0x08A5B9ECu; // gt::core::holder_destroy
constexpr std::uint32_t kFree = 0x08A5BC54u;          // (object, size, alignment)
constexpr std::uint32_t kNil = 0x08A76AA0u;           // (holder *out): out = the global nil (src/game/adhoc/array.cpp)

} // namespace

// func_08B17308(this): when the byte +0x19DD is set, the words +0x19F0 and +0x19EC are cleared, func_08B28C74(this + 0x1984) and
// func_08B28C44(this + 0x1900) run and the byte is cleared; v0 = the last call's result, or 0 when the byte was clear.
void func_08B17308(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    ctx.gpr[2] = rt.memory().load8(self + 6621u);
    if (ctx.gpr[2] == 0u) return;
    GuestFrame frame(ctx, 0x10u);
    put(rt, self + 6640u, 0u);
    put(rt, self + 6636u, 0u);
    (void)call_guest(rt, ctx, 0x08B28C74u, {self + 6532u});
    ctx.gpr[2] = call_guest(rt, ctx, 0x08B28C44u, {self + 6400u});
    rt.memory().store8(self + 6621u, 0u);
}

} // namespace hot_batch_61
} // namespace gt::game

#define HOT61(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_61::name, gt::ReturnKind::kind)
// func_08B17308 is written but not registered: compared 0 in every fast run (no route calls it from outside its generated unit).
// HOT61(0x08B17308u, func_08B17308, Word);
#undef HOT61
