// New batch main-3463 (draft, for proof). Structured C from tools.disasm; each body follows its asm path by path.
// Verified later by tools.equiv (formal proof against the original asm), not by a route.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3463_p5 {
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
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
u32 unsigned_byte(Runtime &rt, u32 a) { return static_cast<std::uint8_t>(rt.memory().load8(a)); }

// func_08985E1C (204 bytes): quoted-string writer. Emits '"', then each byte of the string object
// at *a1 (length at -0xC) with '"' and '\' escaped, then '"'. Tail-calls the last emit.

// func_08B4211C (232 bytes): teardown of the object at a0: two sub-objects, the 0xB0 owner (two virtual
// calls, then a release), a pending slot at 0x930, then a tail call to func_08B3457C with a0 = self + 0x12C.

}  // namespace
}  // namespace new_batch_main_3463_p5
}  // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3463_p5::name, gt::ReturnKind::kind)
