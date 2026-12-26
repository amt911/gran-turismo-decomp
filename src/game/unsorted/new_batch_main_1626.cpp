// Main-session batch 1626: drafted functions (structured C from tools.disasm). Draft only, unverified: the gate decides.
// 0x08984608: constructor-shaped init of the object at a0 (vtable word, sub-objects through 0x08964224 / 0x0896418C, a
//   0x20-byte allocation through 0x08A5BC20 whose pointers are stored in the object).
// 0x08A14D94: a list insert/lookup pass on a0 (asserts through 0x08A5BB7C when a pointer is null; the list sentinel is 0x08D74FD0).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1626 {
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
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// 0x08A14D94 (a0 = list owner, a1 = key): the sentinel 0x08D74FD0 ends the list at +0x10D / +0x18 / +0x104 of the owner.
// v0 on exit = the last callee's v0.

}  // namespace
}  // namespace new_batch_main_1626
}  // namespace gt::game

#define NEW1626(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1626::name, gt::ReturnKind::kind)
